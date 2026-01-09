#include "request.hpp"
#include <string>
using namespace WT;

#include <sys/socket.h>
#include <algorithm>
#include <string_view>
#include <iostream>

// TODO move define elsewhere
// Should be const here but part of server info elsewhere
const int maxRequestSize = 4096;

// TODO change this request creation
// This should be a function returning a pointer to a request
// Constructor should be private

Request::Request(const int clientFD) : clientFD(clientFD) {
    request = new char[maxRequestSize + 1];

    const int bytesRecieved = recv(clientFD, request, maxRequestSize + 1, 0);

    // TODO do better check
    if(bytesRecieved <= 0) {
        // TODO nothing read
        delete[] request;
        request = nullptr;
        return;
    }

    requestSize = bytesRecieved;
    request[requestSize] = '\0';


    std::string_view view(request, requestSize);
    view.remove_prefix(view.find_first_not_of(" \t\n\v\f\r"));

    // Get method
    const int methodLength = view.find(" ");
    method = view.substr(0, methodLength);
    view.remove_prefix(methodLength + 1);

    // Get url
    const int urlLength = view.find(" ");
    url = view.substr(0, urlLength);
    view.remove_prefix(urlLength + 1);

    // Get params
    // TODO implement this, may need new types

    // Get version
    const int versionLength = view.find("\r\n");
    version = view.substr(0, versionLength);
    view.remove_prefix(versionLength + 2);

    // Get headers
    while(true) {
        const int headerLength = view.find("\r\n");
        std::string_view header(view.substr(0, headerLength));
        view.remove_prefix(headerLength + 2);

        // A header of length 0 means we passed the last one
        if(headerLength <= 0) {
            break;
        }

        const int nameLength = header.find(":");
        const std::string name(header.substr(0, nameLength));

        header.remove_prefix(nameLength + 1);
        header.remove_prefix(view.find_first_not_of(" \t\n\v\f\r"));

        const std::string value(header.substr(0, header.size()));

        headers[name] = value;
    }

    // Get body
    body = request + (requestSize - view.size());
}

Request::~Request() {
    free(request);
}