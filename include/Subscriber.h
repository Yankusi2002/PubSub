
#pragma once

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h> 
#include <iostream>


class Subscriber {
    public:
        Subscriber();
        ~Subscriber();

        void connectToPublisher(const std::string& ip_address, uint16_t port);
        void receiveMessage();
    private: 
        int socket_ = -1;
        struct sockaddr_in address_{};
        const std::string ip_address_  = "" ; 
};