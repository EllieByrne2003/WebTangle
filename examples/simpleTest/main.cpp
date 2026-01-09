#include <iostream>
#include <unistd.h>
#include <wt/server.hpp>

int main() {
    WT::Server server(8080);

    sleep(10);
    std::cout << "End" << std::endl;
}