#include "SocketUtil.h"

#include <unistd.h>

#include <cstring>
#include <iostream>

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

  struct addrinfo* res = nullptr;
  int ret_val = getaddrinfo(name, nullptr, &hints, &res);
  if (ret_val != 0 || res == nullptr) {
    if (res != nullptr) {
      freeaddrinfo(res);
    }
    cerr << "LookupName: getaddrinfo failed" << endl;
    return false;
  }

  std::memcpy(ret_addr, res->ai_addr, res->ai_addrlen);
  *ret_addrlen = res->ai_addrlen;

  if (ret_addr->ss_family == AF_INET) {
    reinterpret_cast<struct sockaddr_in*>(ret_addr)->sin_port = htons(port);
  } else if (ret_addr->ss_family == AF_INET6) {
    reinterpret_cast<struct sockaddr_in6*>(ret_addr)->sin6_port = htons(port);
  } else {
    cerr << "LookupName: Unsupported address family" << endl;
    freeaddrinfo(res);
    return false;
  }

  freeaddrinfo(res);
  return true;
}

bool Connect(const struct sockaddr_storage& addr,
             const size_t& addrlen,
             int* ret_fd) {
  int sock_fd = socket(addr.ss_family, SOCK_STREAM, 0);
  if (sock_fd < 0) {
    cerr << "Connect: socket failed" << endl;
    return false;
  } 
  int res = connect(sock_fd, reinterpret_cast<const struct sockaddr*>(&addr), addrlen);
  if (res < 0) {
    cerr << "Connect: connect failed" << endl;
    close(sock_fd);
    return false;
  }
  *ret_fd = sock_fd;
  return true;
}

int WrappedRead(int fd, unsigned char* buf, int readlen) {
  // TODO: fill in this function

}

int WrappedWrite(int fd, unsigned char* buf, int writelen) {
  // TODO: fill in this function

}
