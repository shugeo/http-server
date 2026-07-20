#include <iostream>
#include <stdexcept>
#include "Config.h"
#include "http_server.h"

// main routine:
// load config;
// run server;
// finalize config;
int main(int argc, char** argv)
{
    if (argc == 2)
        config::Config::initialize(argv[1]);
    else
        config::Config::initialize("/etc/http/server.yaml");

    http::Server::process();
    config::Config::finalize();
    return 0;
}