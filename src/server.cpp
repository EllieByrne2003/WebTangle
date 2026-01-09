#include "server.hpp"
#include "requests/request.hpp"
#include <thread>
using namespace WT;

#include <iostream>

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <poll.h>

void Server::listen_thread() {
    struct pollfd pfd;
    pfd.fd = serverFD;
    pfd.events = POLLIN;

    while(running)
    {
        // 1 second timeout
        int p = poll(&pfd, 1, 1000);
        
        if( p < 0) {
            // TODO error logging
            continue;
        } else if(p == 0) {
            // Timeout ocurred, try again
            continue;
        }

        const int clientFD = accept(serverFD, nullptr, nullptr);
        if(clientFD < 0) {
            continue;
        }

        Request request(clientFD);

        std::cout << request.method << std::endl;
        std::cout << std::endl;
    }

}

Server::Server(const int port) {
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = INADDR_ANY;

    // Create socket
    serverFD = socket(AF_INET, SOCK_STREAM, 0);
    if(serverFD == 0)
    {
    }

    // Bind socket
    if(bind(serverFD, (struct sockaddr *) &address, sizeof(address)) != 0)
    {
        close(serverFD);
        // return -2;
    }

    // Set listen
    // TODO how big should the max queue be for listen?
    if(listen(serverFD, 32) != 0)
    {
        close(serverFD);
        // return -3;
    }

    running = true;

    // Create listener thread
    listener = std::thread(&Server::listen_thread, this);
}

Server::~Server() {
    running = false;
    listener.join();
}

    
int Server::add_page(const char *url_pattern, const char *filepath) {
    return 0;
}

int Server::set_page(const char *url_pattern, const char *filepath) {
    return 0;
}

int Server::remove_page(const char *url_pattern) {
    return 0;
}