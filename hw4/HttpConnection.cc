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

#include "HttpConnection.h"

#include <stdint.h>

#include <map>
#include <string>
#include <vector>

#include <boost/algorithm/string.hpp>
#include <boost/lexical_cast.hpp>

#include "HttpRequest.h"
#include "HttpUtils.h"

using std::map;
using std::string;
using std::vector;

namespace hw4 {

static const char* kHeaderEnd = "\r\n\r\n";
static const int kHeaderEndLen = 4;
static const int kBufSize = 4096;  // bytes to read at a time from socket

bool HttpConnection::GetNextRequest(HttpRequest* const request) {
  // Use WrappedRead from HttpUtils.cc to read bytes from the socket into the
  // private buffer_ variable. Keep reading until:
  // 1. The connection drops
  // 2. You see a "\r\n\r\n" indicating the end of the request header.
  //
  // Hint: Try and read in a large amount of bytes each time you call
  // WrappedRead.
  //
  // After reading a complete request header, use ParseRequest() to create an
  // HttpRequest and save it to the output parameter request.
  //
  // Important note: Clients may send back-to-back requests on the same socket.
  // This means WrappedRead may also end up reading more than one request.
  // Make sure to save anything you read after "\r\n\r\n" in buffer_ for the
  // next time the caller invokes GetNextRequest()!

  // STEP 1:
  if (request == nullptr) {
    return false;
  }

  size_t pos = buffer_.find(kHeaderEnd);
  while (pos == string::npos) {  // Keep reading from the socket
    unsigned char buf[kBufSize];
    int bytes_read = WrappedRead(fd_, buf, sizeof(buf));
    if (bytes_read <= 0) {
      return false;  // Connection dropped or unrecoverable read error
    }
    buffer_.append(reinterpret_cast<const char*>(buf), bytes_read);
    pos = buffer_.find(kHeaderEnd);  // Check for complete request header now
  }

  // Extract the complete request and
  // keep any remaining bytes in the buffer for subsequent pipelined requests
  string raw_request = buffer_.substr(0, pos + kHeaderEndLen);
  buffer_ = buffer_.substr(pos + kHeaderEndLen);
  *request = ParseRequest(raw_request);
  return true;
}

bool HttpConnection::WriteResponse(const HttpResponse& response) const {
  // We use a reinterpret_cast<> to cast between unrelated pointer types, and
  // a static_cast<> to perform a conversion from an unsigned type to its
  // corresponding signed one.
  string str = response.GenerateResponseString();
  int res = WrappedWrite(fd_,
                         reinterpret_cast<const unsigned char*>(str.c_str()),
                         str.length());

  if (res != static_cast<int>(str.length())) {
    return false;
  }
  return true;
}

HttpRequest HttpConnection::ParseRequest(const string& request) const {
  HttpRequest req("/");  // by default, get "/".

  // Plan for STEP 2:
  // 1. Split the request into different lines (split on "\r\n").
  // 2. Extract the URI from the first line and store it using req.set_uri().
  // 3. For the rest of the lines in the request, track the header name and
  //    value and store them using req.AddHeader().
  //
  // Hint: Take a look at HttpRequest.h for details about the HTTP header
  // format that you need to parse.
  //
  // You'll probably want to look up boost functions for:
  // - Splitting a string into lines on a "\r\n" delimiter
  // - Trimming whitespace from the end of a string
  // - Converting a string to lowercase.
  //
  // Note: If a header is malformed, skip that line.

  // STEP 2:
  vector<string> lines;
  boost::iter_split(lines, request, boost::algorithm::first_finder("\r\n"));
  if (lines.empty()) {
    return req;
  }

  // Parse the request line like "GET /foo/bar HTTP/1.1"
  vector<string> first_line;
  boost::trim(lines[0]);
  boost::split(first_line, lines[0], boost::is_any_of(" \t"),
      boost::token_compress_on);  // Split on and compress whitespace
  if (first_line.size() >= 2) {
    req.set_uri(first_line[1]);  // The second token is the URI
  }

  // Parse remaining header lines: "Header-Name: Header-Value"
  for (size_t i = 1; i < lines.size(); i++) {
    if (lines[i].empty()) {
      continue;
    }
    size_t colon_pos = lines[i].find(':');

    if (colon_pos != string::npos && colon_pos != 0) {
      string header_name = lines[i].substr(0, colon_pos);
      string header_val = lines[i].substr(colon_pos + 1);
      boost::trim(header_name);
      boost::trim(header_val);
      boost::to_lower(header_name);

      if (!header_name.empty()) {
        req.AddHeader(header_name, header_val);
      }
    }
  }
  return req;
}

}  // namespace hw4
