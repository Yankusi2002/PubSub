#include "Subscriber.h"


Subscriber::Subscriber() {
    /// Create Socket on Subscriber initialization
    socket_ = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_ < 0) {
        std::cerr << "Error creating socket" << std::endl;
        throw std::runtime_error("Failed to create socket");
    }
}

Subscriber::~Subscriber() {
    /// Close socket when Subscriber is destroyed
    if (socket_ >= 0) {
        if (close(socket_) < 0) {
            std::runtime_error("Error closing socket");
        }
        shutdown(socket_, SHUT_RDWR);
    }
}

void Subscriber::connectToPublisher(const std::string& ip_address, uint16_t port) {
    /// Connect to Publisher
    address_.sin_family = AF_INET;
    in_port_t port_network_order = htons(port);
    address_.sin_port = port_network_order;
    in_addr_t addr = inet_addr(ip_address.c_str());
    address_.sin_addr.s_addr = addr;

    int success = connect(socket_, (struct sockaddr*) &address_, sizeof(address_));
    if (success < 0) {
        std::cerr << "Error connecting to publisher" << std::endl;
        throw std::runtime_error("Failed to connect to publisher");
    }
}

void Subscriber::receiveMessage() {
    /// Receive message from Publisher
    char buffer[1024] = {0};
    int bytes_received = recv(socket_, buffer, sizeof(buffer), 0);
    if (bytes_received < 0) {
        std::cerr << "Error receiving message" << std::endl;
        throw std::runtime_error("Failed to receive message");
    }
    std::cout << "Received message: " << buffer << std::endl;
}