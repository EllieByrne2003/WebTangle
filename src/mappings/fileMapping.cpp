#include "mappings.hpp"
#include <memory>
using namespace WT;


FileMapping::FileMapping(const std::string &url, const std::string &filepath) : Mapping(url, "GET"), filepath(filepath) {

}

FileMapping::~FileMapping() {

}

std::unique_ptr<Response> FileMapping::handle_request(const Request &request) {
    
    
    return std::unique_ptr<Response>(nullptr);
}