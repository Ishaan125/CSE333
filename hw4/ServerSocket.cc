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

#include "ServerSocket.h"

#include <arpa/inet.h>   // for inet_ntop()
#include <errno.h>       // for errno, used by strerror()
#include <netdb.h>       // for getaddrinfo()
#include <stdio.h>       // for snprintf()
#include <string.h>      // for memset, strerror()
#include <sys/socket.h>  // for socket(), getaddrinfo(), etc.
#include <sys/types.h>   // for socket(), getaddrinfo(), etc.
#include <unistd.h>      // for close(), fcntl()

#include <iostream>      // for std::cerr, etc.

extern "C" {
#include "libhw1/CSE333.h"
}

using std::string;

namespace hw4 {

const int kListenBacklog = 10;  // The maximum number of pending connections

ServerSocket::ServerSocket(uint16_t port) {
  port_ = port;
  listen_sock_fd_ = -1;
}

ServerSocket::~ServerSocket() {
  // Close the listening socket if it is open. The rest of this class uses -1
  // to indicate that the socket is closed.
  if (listen_sock_fd_ != -1) {
    close(listen_sock_fd_);
  }
  listen_sock_fd_ = -1;
}

bool ServerSocket::BindAndListen(int ai_family, int* const listen_fd) {
  // Use "getaddrinfo," "socket," "bind," and "listen" to
  // create a listening socket on port port_.  Return the
  // listening socket through the output parameter "listen_fd"
  // and set the ServerSocket data member "listen_sock_fd_"

  // STEP 1:
  if (listen_fd == nullptr || (ai_family != AF_INET &&
      ai_family != AF_INET6 && ai_family != AF_UNSPEC)) {
    std::cerr << "Listen: Invalid input parameters." << std::endl;
    return false;
  }
  *listen_fd = -1;  // Initialize to -1 to indicate failure

  struct addrinfo hints;
  memset(&hints, 0, sizeof(hints));  // Zero out hints struct
  hints.ai_family = ai_family;  // Use the specified address family
  hints.ai_socktype = SOCK_STREAM;  // TCP stream sockets
  hints.ai_flags = AI_PASSIVE | AI_V4MAPPED | AI_ALL;  // For server socket

  struct addrinfo* res = nullptr;
  int ret_val = getaddrinfo(nullptr, std::to_string(port_).c_str(),
      &hints, &res);
  if (ret_val != 0 || res == nullptr) {
    if (res != nullptr) {
      freeaddrinfo(res);
    }
    std::cerr << "Listen: getaddrinfo failed" << std::endl;
    return false;
  }

  // Try each address returned until we successfully create a listening socket
  for (struct addrinfo* r = res; r != nullptr; r = r->ai_next) {
    *listen_fd = socket(r->ai_family, r->ai_socktype, r->ai_protocol);
    if (*listen_fd < 0) {
      continue;
    }

    int optval = 1;  // Set SO_REUSEADDR to allow reuse of the address
    setsockopt(*listen_fd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));

    if (bind(*listen_fd, r->ai_addr, r->ai_addrlen) < 0 ||
        listen(*listen_fd, kListenBacklog) < 0) {
      close(*listen_fd);
      *listen_fd = -1;
      continue;
    }
    listen_sock_fd_ = *listen_fd;
    sock_family_ = r->ai_family;
    break;
  }

  freeaddrinfo(res);
  if (*listen_fd < 0) {
    std::cerr << "Listen: unable to create listening socket" << std::endl;
  }
  return *listen_fd >= 0;
}

bool ServerSocket::Accept(int* const accepted_fd,
                          string* const client_addr,
                          uint16_t* const client_port,
                          string* const client_dns_name,
                          string* const server_addr,
                          string* const server_dns_name) const {
  // STEP 2:

  if (listen_sock_fd_ == -1 || accepted_fd == nullptr ||
      client_addr == nullptr || client_port == nullptr ||
      client_dns_name == nullptr ||
      server_addr == nullptr || server_dns_name == nullptr) {
    std::cerr << "Accept: Invalid input parameters." << std::endl;
    return false;
  }

  // Accept a new connection on the listening socket
  struct sockaddr_storage client_sockaddr;
  socklen_t client_sockaddr_len;
  while (true) {  // retry loop for accept()
    client_sockaddr_len = sizeof(client_sockaddr);
    *accepted_fd = accept(listen_sock_fd_,
        reinterpret_cast<struct sockaddr*>(&client_sockaddr),
        &client_sockaddr_len);
    if (*accepted_fd < 0) {
      if (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK) {
        continue;
      }
      std::cerr << "Accept: accept failed" << std::endl;
      return false;
    }
    break;
  }

  // Get the client address and port
  char c_addr_buf[INET6_ADDRSTRLEN];
  if (client_sockaddr.ss_family == AF_INET) {
    auto* v4 = reinterpret_cast<struct sockaddr_in*>(&client_sockaddr);
    inet_ntop(AF_INET, &(v4->sin_addr), c_addr_buf, INET6_ADDRSTRLEN);
    *client_port = ntohs(v4->sin_port);
  } else if (client_sockaddr.ss_family == AF_INET6) {
    auto* v6 = reinterpret_cast<struct sockaddr_in6*>(&client_sockaddr);
    inet_ntop(AF_INET6, &(v6->sin6_addr), c_addr_buf, INET6_ADDRSTRLEN);
    *client_port = ntohs(v6->sin6_port);
  } else {
    close(*accepted_fd);
    *accepted_fd = -1;
    return false;
  }
  *client_addr = c_addr_buf;

  // Get the client DNS name
  char c_dns_buf[NI_MAXHOST];
  if (getnameinfo(reinterpret_cast<struct sockaddr*>(&client_sockaddr),
      client_sockaddr_len, c_dns_buf, NI_MAXHOST, nullptr, 0, 0) == 0) {
    *client_dns_name = c_dns_buf;
  } else {
    *client_dns_name = *client_addr;
  }

  // Get the server address and DNS name
  struct sockaddr_storage server_sockaddr;
  socklen_t server_sockaddr_len = sizeof(server_sockaddr);
  if (getsockname(*accepted_fd,
      reinterpret_cast<struct sockaddr*>(&server_sockaddr),
      &server_sockaddr_len) < 0) {
    close(*accepted_fd);
    *accepted_fd = -1;
    return false;
  }

  // Get the server address
  char s_addr_buf[INET6_ADDRSTRLEN];
  if (server_sockaddr.ss_family == AF_INET) {
    auto* v4 = reinterpret_cast<struct sockaddr_in*>(&server_sockaddr);
    inet_ntop(AF_INET, &(v4->sin_addr), s_addr_buf, INET6_ADDRSTRLEN);
  } else if (server_sockaddr.ss_family == AF_INET6) {
    auto* v6 = reinterpret_cast<struct sockaddr_in6*>(&server_sockaddr);
    inet_ntop(AF_INET6, &(v6->sin6_addr), s_addr_buf, INET6_ADDRSTRLEN);
  } else {
    close(*accepted_fd);
    *accepted_fd = -1;
    return false;
  }
  *server_addr = s_addr_buf;

  // Get the server DNS name
  char s_dns_buf[NI_MAXHOST];
  if (getnameinfo(reinterpret_cast<struct sockaddr*>(&server_sockaddr),
      server_sockaddr_len, s_dns_buf, NI_MAXHOST, nullptr, 0, 0) == 0) {
    *server_dns_name = s_dns_buf;
  } else {
    *server_dns_name = *server_addr;
  }

  return true;
}

}  // namespace hw4
