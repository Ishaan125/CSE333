// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include "SocketUtil.h"

#include <sys/socket.h>
#include <unistd.h>

#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

static const int kBufSize = 4096;

// Create a listening socket, accept a connection from a client,
// and write all the data the client sends to stdout.
int main(int argc, char* argv[]) {
  // The server takes only the port number as an argument.
  if (argc != 2) {
    std::cerr << "Usage: " << argv[0] << " <port>" << std::endl;
    return EXIT_FAILURE;
  }

  // Reject values outside the valid TCP/UDP port range.
  try {
    int port_number = std::stoi(argv[1]);
    if (port_number < 1 || port_number > 65535) {
      throw std::out_of_range("port");
    }
  } catch (const std::exception&) {
    std::cerr << "Invalid port: " << argv[1] << std::endl;
    return EXIT_FAILURE;
  }

  int sock_family = AF_UNSPEC;
  int listen_fd = Listen(argv[1], &sock_family);
  if (listen_fd < 0) {
    return EXIT_FAILURE;
  }

  // Wait for one client to connect.
  int client_fd = accept(listen_fd, nullptr, nullptr);
  if (client_fd < 0) {
    std::cerr << "Unable to accept client connection" << std::endl;
    close(listen_fd);
    return EXIT_FAILURE;
  }

  unsigned char buf[kBufSize];
  // Forward each chunk until the client closes the connection.
  while (true) {
    int bytes_read = WrappedRead(client_fd, buf, kBufSize);
    if (bytes_read < 0) {
      std::cerr << "Unable to read from client" << std::endl;
      close(client_fd);
      close(listen_fd);
      return EXIT_FAILURE;
    }
    if (bytes_read == 0) {
      break;  // The client has closed its connection.
    }

    int bytes_written = WrappedWrite(STDOUT_FILENO, buf, bytes_read);
    if (bytes_written != bytes_read) {
      std::cerr << "Unable to write client data to stdout" << std::endl;
      close(client_fd);
      close(listen_fd);
      return EXIT_FAILURE;
    }
  }

  // Close both sockets after the transfer is complete.
  close(client_fd);
  close(listen_fd);
  return EXIT_SUCCESS;
}
