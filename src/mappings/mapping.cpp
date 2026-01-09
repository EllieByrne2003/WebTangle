#include "mappings.hpp"
using namespace WT;


Mapping::Mapping(const std::string &url, const std::string &method) : url(url), method(method) {

}

Mapping::~Mapping() {

}

bool Mapping::match_request(const std::string &url, const std::string &method) {
    return (this->url == url) && (this->method == method);
}