#include "Publisher.h"


Publisher::Publisher() {
    /// Create Socket on Publisher initialization
    listen_socket_ = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket_ < 0) {
        std::cerr << "Error creating socket" << std::endl;
        throw std::runtime_error("Failed to create socket");
    }
    /// Bind the socket
    address_.sin_family = AF_INET;
    /// Convert Port from uint16_t to network byte order
    in_port_t port = htons(port_);
    address_.sin_port = port;
    in_addr_t addr = inet_addr(ip_address_.c_str());
    address_.sin_addr.s_addr = addr;
    int success = ::bind(listen_socket_, (struct sockaddr*) &address_, sizeof(address_));
    if (success < 0)  {
        std::cerr << "Error binding socket" << std::endl;
        throw std::runtime_error("Failed to bind socket");
    }

    /// Start listening on the socket
    success = listen(listen_socket_, 5); // or SHOMAXCONN for maximum connections of the system
    if (success < 0) {
        std::cerr << "Error listening on socket" << std::endl;
        throw std::runtime_error("Failed to listen on socket");
    }

    
    
}

Publisher::~Publisher() {
    /// Close listen socket 
    if (listen_socket_ >= 0) {
        /// Shutdown socket when Publisher is destroyed
        if (close(listen_socket_) < 0) {
            std::runtime_error("Error closing socket");
        }
        shutdown(listen_socket_, SHUT_RDWR);
    }
   /// Close all connected sockets
    for(auto socket : sockets_) {
        if (socket >= 0) {
            if (close(socket) < 0) {
                std::runtime_error("Error closing socket");
            }
            shutdown(socket, SHUT_RDWR);
        }
    }
}



int Publisher::acceptConnection( struct sockaddr_in* addr, socklen_t* addrlen) {
    int new_socket = accept(listen_socket_, (struct sockaddr*) addr, addrlen);
    if (new_socket < 0) {
        std::cerr << "Error accepting connection" << std::endl;
        throw std::runtime_error("Failed to accept connection");
    }
    sockets_.push_back(new_socket);
    return new_socket;
}

void Publisher::publish(const std::string& message) {
    /// Send message to all connected sockets
    for (auto socket : sockets_) {
        if (socket >= 0) {
            ssize_t bytes_sent = send(socket, message.c_str(), message.size(), 0);
            if (bytes_sent < 0) {
                std::cerr << "Error sending message to socket " << socket << std::endl;
                throw std::runtime_error("Failed to send message");
            }
        }
    }
}