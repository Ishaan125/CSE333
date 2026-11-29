// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include "SocketUtil.h"

#include <unistd.h>
#include <netdb.h>

#include <cerrno>
#include <cstring>
#include <iostream>

using std::cerr;
using std::endl;

static const int kListenBacklog = 10;

int Listen(char* portnum, int* sock_family) {
  if (portnum == nullptr || sock_family == nullptr) {
    cerr << "Listen: Invalid input parameters." << endl;
    return -1;
  }

  struct addrinfo hints;
  std::memset(&hints, 0, sizeof(hints));  // Zero out hints struct
  hints.ai_family = AF_UNSPEC;  // Allow IPv4 or IPv6
  hints.ai_socktype = SOCK_STREAM;  // TCP stream sockets
  hints.ai_flags = AI_PASSIVE;  // For server socket

  struct addrinfo* res = nullptr;
  int ret_val = getaddrinfo(nullptr, portnum, &hints, &res);
  if (ret_val != 0 || res == nullptr) {
    if (res != nullptr) {
      freeaddrinfo(res);
    }
    cerr << "Listen: getaddrinfo failed" << endl;
    return -1;
  }

  int listen_fd = -1;
  // Try each address returned until we successfully create a listening socket
  for (struct addrinfo* r = res; r != nullptr; r = r->ai_next) {
    listen_fd = socket(r->ai_family, r->ai_socktype, r->ai_protocol);
    if (listen_fd < 0) {
      continue;
    }

    if (bind(listen_fd, r->ai_addr, r->ai_addrlen) < 0 ||
      listen(listen_fd, kListenBacklog) < 0) {
      close(listen_fd);
      listen_fd = -1;
      continue;
    }

    *sock_family = r->ai_family;
    break;
  }

  freeaddrinfo(res);
  if (listen_fd < 0) {
    cerr << "Listen: unable to create listening socket" << endl;
  }
  return listen_fd;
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
