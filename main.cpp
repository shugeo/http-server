#include <iostream>
#include <stdexcept>

#include "http_server.h"

int main()
{
    try {
        http::Server server = http::Server("/home/www", "0.0.0.0", 8080);
        server.run();
    }
    catch (std::exception& e) {
        std::cerr << "There is a problem: " << e.what() << std::endl;
        return 1;
    }
    catch (...) {
        std::cerr << "Critical error. Exiting..." << std::endl;
        return 2;
    }

    return 0;
}