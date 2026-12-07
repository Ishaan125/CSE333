/*
 * Copyright ©2026 Justin Hsia. All rights reserved.
 * Permission is hereby granted to students registered for University of
 * Washington CSE 333 for use solely during Autumn Quarter 2026 for
 * purposes of the course. No other use, copying, distribution, or
 * modification is permitted without prior written consent. Copyrights
 * for third-party components of this work must be honored. Instructors
 * interested in reusing these course materials should contact the
 * authors.
 *
 * Generating code using AI (e.g., chatbot, agent) is forbidden for 333
 * assignments. Reach out to the course staff if you have any questions!
 */

#include "HttpServer.h"

#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include <boost/algorithm/string.hpp>

#include "FileReader.h"
#include "HttpConnection.h"
#include "HttpRequest.h"
#include "HttpUtils.h"
#include "libhw3/QueryProcessor.h"

using std::cerr;
using std::cout;
using std::endl;
using std::list;
using std::map;
using std::string;
using std::stringstream;
using std::unique_ptr;

namespace hw4 {
///////////////////////////////////////////////////////////////////////////////
// Constants, internal helper functions
///////////////////////////////////////////////////////////////////////////////
// static
const int HttpServer::kNumThreads = 8;

static const char* kThreegleStr =
  "<html><head><title>333gle</title></head>\n"
  "<body>\n"
  "<center style=\"font-size:500%;\">\n"
  "<span style=\"position:relative;bottom:-0.33em;color:orange;\">3</span>"
    "<span style=\"color:red;\">3</span>"
    "<span style=\"color:gold;\">3</span>"
    "<span style=\"color:blue;\">g</span>"
    "<span style=\"color:green;\">l</span>"
    "<span style=\"color:red;\">e</span>\n"
  "</center>\n"
  "<p>\n"
  "<div style=\"height:20px;\"></div>\n"
  "<center>\n"
  "<form action=\"/query\" method=\"get\">\n"
  "<input type=\"text\" size=30 name=\"terms\" />\n"
  "<input type=\"submit\" value=\"Search\" />\n"
  "</form>\n"
  "</center><p>\n";

// This is the function that worker threads invoke to process new client
// connections.
static void HttpServer_ThrFn(ThreadPool::Task* t);

// Given a request, produce a response.
static HttpResponse ProcessRequest(const HttpRequest& req,
                                   const string& base_dir,
                                   const list<string>& indices);

// Process a file request.
static HttpResponse ProcessFileRequest(const string& uri,
                                       const string& base_dir);

// Process a query request.
static HttpResponse ProcessQueryRequest(const string& uri,
                                        const list<string>& indices,
                                        const string& base_dir);

// Returns true if 's' starts with 'prefix'.
static bool StringStartsWith(const string& s, const string& prefix);

///////////////////////////////////////////////////////////////////////////////
// HttpServer
///////////////////////////////////////////////////////////////////////////////
bool HttpServer::Run(void) {
  // Create the server listening socket.
  int listen_fd;
  cout << "  creating and binding the listening socket..." << endl;
  if (!socket_.BindAndListen(AF_INET6, &listen_fd)) {
    cerr << endl << "Couldn't bind to the listening socket." << endl;
    return false;
  }

  // Spin, accepting connections and dispatching them.  Use a
  // threadpool to dispatch connections into their own thread.
  tp_.reset(new ThreadPool(kNumThreads));
  cout << "  accepting connections..." << endl << endl;
  while (!IsShuttingDown()) {
    // If the HST is successfully added to the thread pool, its task function
    // will eventually run and delete it. We must delete it if dispatch fails.
    HttpServerTask* hst = new HttpServerTask(HttpServer_ThrFn, this);
    hst->base_dir = static_file_dir_path_;
    hst->indices = &indices_;

    if (!socket_.Accept(&hst->client_fd,
                        &hst->c_addr,
                        &hst->c_port,
                        &hst->c_dns,
                        &hst->s_addr,
                        &hst->s_dns)) {
      // The accept failed for some reason, so quit out of the server.  This
      // can happen when the `kill` command is used to shut down the server
      // instead of the more graceful /quitquitquit handler.
      delete hst;
      break;
    }

    // The accept succeeded; dispatch it to the workers.
    if (!tp_->Dispatch(hst)) {
      delete hst;
      break;
    }
  }
  return true;
}

void HttpServer::BeginShutdown() {
  Verify333(pthread_mutex_lock(&lock_) == 0);
  shutting_down_ = true;
  tp_->BeginShutdown();
  Verify333(pthread_mutex_unlock(&lock_) == 0);
}

bool HttpServer::IsShuttingDown() {
  bool ret_val;
  Verify333(pthread_mutex_lock(&lock_) == 0);
  ret_val = shutting_down_;
  Verify333(pthread_mutex_unlock(&lock_) == 0);
  return ret_val;
}

///////////////////////////////////////////////////////////////////////////////
// Internal helper functions
///////////////////////////////////////////////////////////////////////////////
static void HttpServer_ThrFn(ThreadPool::Task* t) {
  // Cast back to the HttpServerTask containing the new client's information.
  // Because this object was created as an HttpServerTask, a static_cast<> is
  // appropriate here.
  //
  // Note that, per the ThreadPool::Task API, it is the job of this function
  // to clean up the dynamically-allocated task object.
  unique_ptr<HttpServerTask> hst(static_cast<HttpServerTask*>(t));
  cout << "  client " << hst->c_dns << ":" << hst->c_port << " "
       << "(IP address " << hst->c_addr << ")" << " connected." << endl;

  // Read in the next request, process it, and write the response.

  // Use the HttpConnection class to read and process the next HTTP request
  // from our current client, then write out our response.  Recall that
  // multiple HTTP requests can be sent on the same TCP connection; we
  // need to keep the connection alive until the client sends a
  // "Connection: close\r\n" header; it is only after we finish processing
  // their request that we can shut down the connection and exit
  // this function.

  // STEP 1:
  HttpRequest rq;
  HttpConnection hc(hst->client_fd);
  while (!hst->server_->IsShuttingDown()) {
    if (!hc.GetNextRequest(&rq)) {
      break;  // Connection dropped or unrecoverable error
    }
    // If the client requested the server to shut down, do so.
    if (StringStartsWith(rq.uri(), "/quitquitquit")) {
      hst->server_->BeginShutdown();
      break;
    }
    HttpResponse resp = ProcessRequest(rq, hst->base_dir, *hst->indices);
    if (!hc.WriteResponse(resp)) {
      break;  // Connection dropped or unrecoverable error
    }
    if (StringStartsWith(rq.GetHeaderValue("connection"), "close")) {
      break;  // Client requested that we close the connection
    }
  }
}

static HttpResponse ProcessRequest(const HttpRequest& req,
                                   const string& base_dir,
                                   const list<string>& indices) {
  // Is the user asking for a static file?
  if (StringStartsWith(req.uri(), "/static/")) {
    return ProcessFileRequest(req.uri(), base_dir);
  }

  // The user must be asking for a query.
  return ProcessQueryRequest(req.uri(), indices, base_dir);
}

static HttpResponse ProcessFileRequest(const string& uri,
                                       const string& base_dir) {
  // The response we'll build up.
  HttpResponse ret;

  // Steps to follow:
  // 1. Use the URLParser class to figure out what file name
  //    the user is asking for. Note that we identify a request
  //    as a file request if the URI starts with '/static/'
  //
  // 2. Use the FileReader class to read the file into memory
  //
  // 3. Add the file content to the response body with AppendToBody().
  //
  // 4. Depending on the file name suffix, set the response
  //    Content-type header as appropriate, e.g.,:
  //      --> for ".html" or ".htm", set to "text/html"
  //      --> for ".jpeg" or ".jpg", set to "image/jpeg"
  //      --> for ".png", set to "image/png"
  //      etc.
  //    You should support the file types mentioned above,
  //    as well as ".txt", ".js", ".css", ".xml", ".gif",
  //    and any other extensions to get bikeapalooza
  //    to match the solution server.
  //
  // Be sure to set the response code, protocol, and message
  // in the HttpResponse as well.
  string file_name = "";

  // STEP 2:
  URLParser parser;
  parser.Parse(uri);
  string path = parser.path();

  // Strip the leading prefix (len 8)
  if (StringStartsWith(path, "/static/")) {
    file_name = path.substr(8);
  }

  // Construct the full filesystem path
  string full_path = base_dir;
  if (!full_path.empty() && full_path.back() != '/') {
    full_path += '/';
  }
  full_path += file_name;

  // Verify the resolved path stays inside base_dir
  if (IsPathSafe(base_dir, full_path)) {
    FileReader reader(base_dir, file_name);
    string file_contents;
    if (reader.ReadFile(&file_contents)) {
      ret.set_protocol("HTTP/1.1");
      ret.set_response_code(200);
      ret.set_message("OK");
      ret.AppendToBody(file_contents);

      // Determine Content-Type from file suffix
      string content_type = "application/octet-stream";  // default
      size_t dot_pos = file_name.rfind('.');
      if (dot_pos != string::npos) {
        string ext = file_name.substr(dot_pos);
        ext = boost::algorithm::to_lower_copy(ext);
        if (ext == ".html" || ext == ".htm") {
          content_type = "text/html";
        } else if (ext == ".jpeg" || ext == ".jpg") {
          content_type = "image/jpeg";
        } else if (ext == ".png") {
          content_type = "image/png";
        } else if (ext == ".gif") {
          content_type = "image/gif";
        } else if (ext == ".css") {
          content_type = "text/css";
        } else if (ext == ".js") {
          content_type = "text/javascript";
        } else if (ext == ".txt") {
          content_type = "text/plain";
        } else if (ext == ".xml") {
          content_type = "text/xml";
        } else if (ext == ".ico") {
          content_type = "image/x-icon";
        } else if (ext == ".svg") {
          content_type = "image/svg+xml";
        }
      }
      ret.set_content_type(content_type);
      return ret;
    }
  }

  // If you couldn't find the file, return an HTTP 404 error.
  ret.set_protocol("HTTP/1.1");
  ret.set_response_code(404);
  ret.set_message("Not Found");
  ret.AppendToBody("<html><body>Couldn't find file \""
                   + EscapeHtml(file_name)
                   + "\"</body></html>\n");
  return ret;
}

static HttpResponse ProcessQueryRequest(const string& uri,
                                        const list<string>& indices,
                                        const string& base_dir) {
  // The response we're building up.
  HttpResponse ret;

  // Your job here is to figure out how to present the user with
  // the same query interface as our solution_binaries/http333d server.
  // A couple of notes:
  //
  // 1. The 333gle logo and search box/button should be present on the site.
  //
  // 2. If the user had previously typed in a search query, you also need
  //    to display the search results.
  //
  // 3. Use URLParser to parse the URI and extract search terms from a
  //    typed-in query. Convert the terms to lowercase.
  //
  // 4. Initialize and use hw3::QueryProcessor to process queries with the
  //    search indices.
  //
  // 5. With your results, try figuring out how to hyperlink results to file
  //    contents, like in solution_binaries/http333d. (Hint: Look into HTML
  //    tags!)

  // STEP 3:
  ret.set_protocol("HTTP/1.1");
  ret.set_response_code(200);
  ret.set_message("OK");
  ret.set_content_type("text/html");

  ret.AppendToBody(kThreegleStr);  // Start with the 333gle logo and search box

  // Parse the URI to check for a terms query parameter
  URLParser parser;
  parser.Parse(uri);
  std::map<string, string> args = parser.args();
  std::map<string, string>::const_iterator it = args.find("terms");

  if (it != args.end() && !it->second.empty()) {
    string raw_query = it->second;
    boost::trim(raw_query);

    if (!raw_query.empty()) {
      // Split the query into lowercase words for QueryProcessor
      string lower_query = boost::algorithm::to_lower_copy(raw_query);
      std::vector<string> query_terms;
      boost::split(query_terms, lower_query, boost::is_any_of(" "),
        boost::token_compress_on);

      // Query the indices
      hw3::QueryProcessor qp(indices);
      std::vector<hw3::QueryProcessor::QueryResult> results =
          qp.ProcessQuery(query_terms);

      // Escape raw_query before echoing it into HTML to prevent XSS attacks
      string safe_query = EscapeHtml(raw_query);

      if (results.empty()) {
        ret.AppendToBody("<p><br>\nNo results found for <b>" + safe_query +
          "</b>\n<p>\n\n");
      } else {
        ret.AppendToBody("<p><br>\n" + std::to_string(results.size()) +
                         (results.size() == 1 ? " result" : " results") +
                         " found for <b>" + safe_query + "</b>\n<p>\n\n");
        ret.AppendToBody("<ul>\n");

        // Ensure base_dir ends with / when stripping it to build /static/ URLs
        string prefix = base_dir;
        if (!prefix.empty() && prefix.back() != '/') {
          prefix += '/';
        }

        for (const auto& res : results) {
          string doc_name = res.document_name;
          string href = doc_name;
          if (StringStartsWith(doc_name, prefix)) {
            href = "/static/" + doc_name.substr(prefix.length());
          } else if (StringStartsWith(doc_name, base_dir)) {
            string rel = doc_name.substr(base_dir.length());
            if (!rel.empty() && rel[0] == '/') {
              rel = rel.substr(1);
            }
            href = "/static/" + rel;
          }

          ret.AppendToBody(" <li> <a href=\"" + href + "\">" +
                           EscapeHtml(doc_name) + "</a> [" +
                           std::to_string(res.rank) + "]<br>\n");
        }
        ret.AppendToBody("</ul>\n");
      }
    }
  }

  ret.AppendToBody("</body>\n</html>\n");
  return ret;
}

static bool StringStartsWith(const string& s, const string& prefix) {
  return s.substr(0, prefix.size()) == prefix;
}

}  // namespace hw4
