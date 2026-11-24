// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include "SocketUtil.h"

#include <unistd.h>

#include <cstring>
#include <iostream>
#include <cerrno>
#include <string>

using std::cerr;
using std::endl;

bool LookupName(char* name,
                unsigned short port,
                struct sockaddr_storage* ret_addr,
                size_t* ret_addrlen) {
  if (name == nullptr || ret_addr == nullptr || ret_addrlen == nullptr) {
    cerr << "LookupName: Invalid input parameters." << endl;
    return false;
  }

  struct addrinfo hints;
  std::memset(&hints, 0, sizeof(hints));  // Zero out hints struct
  hints.ai_family = AF_UNSPEC;  // Allow IPv4 or IPv6
  hints.ai_socktype = SOCK_STREAM;  // TCP stream sockets

  struct addrinfo* res = nullptr;  // Pointer to hold the result of getaddrinfo
  std::string port_str = std::to_string(port);
  int ret_val = getaddrinfo(name, port_str.c_str(), &hints, &res);
  if (ret_val != 0 || res == nullptr) {
    if (res != nullptr) {
      freeaddrinfo(res);
    }
    cerr << "LookupName: getaddrinfo failed" << endl;
    return false;
  }

  std::memset(ret_addr, 0, sizeof(*ret_addr));
  std::memcpy(ret_addr, res->ai_addr, res->ai_addrlen);  // Copy first result
  *ret_addrlen = res->ai_addrlen;

  freeaddrinfo(res);
  return true;
}

bool Connect(const struct sockaddr_storage& addr,
             const size_t& addrlen,
             int* ret_fd) {
  if (ret_fd == nullptr) {
    cerr << "Connect: invalid ret_fd" << endl;
    return false;
  }
  int sock_fd = socket(addr.ss_family, SOCK_STREAM, 0);  // Create a TCP socket
  if (sock_fd < 0) {
    cerr << "Connect: socket failed" << endl;
    return false;
  }
  // Attempt to connect to the host
  int res = connect(sock_fd,
    reinterpret_cast<const struct sockaddr*>(&addr), addrlen);
  if (res < 0) {
    cerr << "Connect: connect failed" << endl;
    close(sock_fd);
    return false;
  }
  *ret_fd = sock_fd;
  return true;
}

int WrappedRead(int fd, unsigned char* buf, int readlen) {
  if (buf == nullptr || readlen < 0) {
    cerr << "WrappedRead: Invalid input parameters." << endl;
    return -1;
  }
  int total_read = 0;
  while (total_read < readlen) {
    int res = read(fd, buf + total_read, readlen - total_read);
    if (res == 0) {
      break;  // EOF reached
    }
    if (res < 0) {
      if (errno == EINTR || errno == EAGAIN) {
        continue;  // Recoverable error; retry
      }
      return -1;
    }
    total_read += res;
  }
  return total_read;
}

int WrappedWrite(int fd, unsigned char* buf, int writelen) {
  if (buf == nullptr || writelen < 0) {
    cerr << "WrappedWrite: Invalid input parameters." << endl;
    return -1;
  }
  int total_written = 0;
  while (total_written < writelen) {
    int res = write(fd, buf + total_written, writelen - total_written);
    if (res <= 0) {
      if (res < 0 && (errno == EINTR || errno == EAGAIN)) {
        continue;  // Recoverable error; retry
      }
      return -1;
    }
    total_written += res;
  }
  return total_written;
}
