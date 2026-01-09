#pragma once

#include <thread>

namespace WT {
    class Server {
    private:
        bool running;
        int serverFD;

        std::thread listener;

        void listen_thread();

    protected:
    
    public:
        // TODO this should be private and use a static function to create
        Server(const int port);
        ~Server();
    
        int add_page(const char *url_pattern, const char *filepath);
        int set_page(const char *url_pattern, const char *filepath);
        int remove_page(const char *url_pattern);
    };
}