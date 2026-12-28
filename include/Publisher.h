#pragma once

#include <iostream>
#include <cstdlib>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>


class Publisher  {
    public: 
        Publisher();
        ~Publisher();

        int acceptConnection(int socket, struct sockaddr_in* addr, socklen_t* addrlen);
        void publish(const std::string& message);   

    private:
        const std::string ip_address_  = "127.0.0.1";
        struct sockaddr_in address_{};
        const int port_ = 8080;
        int listen_socket_ = -1;
        std::vector<int> sockets_ = {};

};
