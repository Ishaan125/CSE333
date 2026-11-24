// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include "SocketUtil.h"

#include <arpa/inet.h>
#include <fcntl.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

static const int kBufSize = 4096;

// Open a local file, open a socket to a remote process,
// and send the file to other process.
int main(int argc, char* argv[]) {
  if (argc != 4) {
    std::cerr << "Usage: " << argv[0] << " <hostname> <port> <filename>"
              << std::endl;
    return EXIT_FAILURE;
  }
  uint16_t port;
  try {
    int port_number = std::stoi(argv[2]);
    if (port_number < 1 || port_number > 65535) {
      throw std::out_of_range("port");
    }
    port = static_cast<uint16_t>(port_number);
  } catch (const std::exception&) {
    std::cerr << "Invalid port: " << argv[2] << std::endl;
    return EXIT_FAILURE;
  }

  struct sockaddr_storage addr;
  size_t addrlen = 0;
  if (LookupName(argv[1], port, &addr, &addrlen)) {
    int file_fd = open(argv[3], O_RDONLY);
    if (file_fd < 0) {
      std::cerr << "Unable to open file: " << argv[3] << std::endl;
      return EXIT_FAILURE;
    }

    int sock_fd = -1;
    if (!Connect(addr, addrlen, &sock_fd)) {
      close(file_fd);
      return EXIT_FAILURE;
    }
    unsigned char buf[kBufSize];
    while (true) {  // keep trying to read and write
      int bytes_read = WrappedRead(file_fd, buf, kBufSize);  // fill buf
      if (bytes_read < 0) {
        std::cerr << "Unable to read file: " << argv[3] << std::endl;
        close(file_fd);
        close(sock_fd);
        return EXIT_FAILURE;
      }
      if (bytes_read == 0) {
        break;  // EOF
      }

      int bytes_written = WrappedWrite(sock_fd, buf, bytes_read);  // to socket
      if (bytes_written != bytes_read) {
        std::cerr << "Unable to send file to remote process" << std::endl;
        close(file_fd);
        close(sock_fd);
        return EXIT_FAILURE;
      }
    }

    close(file_fd);
    close(sock_fd);
    return EXIT_SUCCESS;
  }
  return EXIT_FAILURE;
}
