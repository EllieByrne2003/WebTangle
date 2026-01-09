#pragma once

#include <string>
#include <memory>

#include "../requests/request.hpp"
#include "../responses/responses.hpp"

namespace WT {
    class Mapping {
    private:
        const std::string url;
        const std::string method;

    protected:

    public:
        Mapping(const std::string &url, const std::string &method);
        ~Mapping();

        // TODO we should check for partial matches, priority of matches and take a request object reference instead
        bool match_request(const std::string &url, const std::string &method);

        // TODO this should take a response object reference
        virtual std::unique_ptr<Response> handle_request(const Request &request) = 0;
    };

    class FileMapping : public Mapping {
    private:
        std::string filepath;

    protected:

    public:
        FileMapping(const std::string &url, const std::string &filepath);
        ~FileMapping();

        virtual std::unique_ptr<Response> handle_request(const Request &request) override;
    };
}