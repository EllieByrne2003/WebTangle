#pragma once

#include <map>
#include <string>

namespace WT {
    // enum Method {
    //     GET,
    //     POST,
    //     PUT,
    //     HEAD,
    //     OPTIONS,
    //     PATCH,
    //     TRACE,
    //     CONNECT,

    //     UNKNOWN
    // };

    struct Request {
    private:
        char *request = nullptr;
        int requestSize = 0;

    public:
        const int clientFD;
        std::string method;
        std::string url;
        std::string version;
        std::map<std::string, std::string> headers;
        std::map<std::string, std::string> params;
        char *body; // Body can be of binary type, contained int request

        Request(const int clientFD);
        ~Request();

        // Delete copy constructor/assignment
        Request(const Request &) = delete;
        Request & operator=(const Request &) = delete;

        // Move constructor/assignment
        Request(Request &&other) noexcept;
        Request & operator=(const Request &&other) noexcept;

        bool has_header(const std::string &key) const;
        const std::string & get_header(const std::string &key) const;

        bool has_param(const std::string &key) const;
        const std::string & get_param(const std::string &key) const;
    };
}