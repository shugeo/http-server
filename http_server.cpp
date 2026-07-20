#include <csignal>
#include <fstream>
#include <http_server.h>

#include <iostream>
#include <sstream>
#include <unistd.h>
#include <string>
#include <thread>
#include <queue>

#include "Config.h"
#include "Socket.h"

namespace {
    const int BUFFER_SIZE = 30720;
}

namespace applicationLog
{
    void log(const std::string &message)
    {
        std::cout << message << std::endl;
    }

    void exitWithError(const std::string &errorMessage)
    {
        log("ERROR: " + errorMessage);
        exit(1);
    }
}

namespace http
{
    static bool gDone = false;

    void doneRoutine(int signum) {
        if (signum == SIGINT || signum == SIGQUIT || signum == SIGTERM) {
            gDone = true;
            std::cout << "All done. Quiting..." << std::endl;
        }
        else {
            std::cerr << "Unknown signal " << signum << std::endl;
            gDone = true;
        }
    }

    Server::Server(std::string documentRoot, std::string ipAddress, int port) :
        mDocumentRoot(documentRoot),
        mIPAddress(ipAddress),
        mSocket(),
        mIncomingMessage(),
        mServerMessage("<!DOCTYPE html><html lang=\"en\"><body><h1> 404 </h1><p> The page you requested does not exist</p></body></html>")
    {
        mSocket.bindToAddress(ipAddress, port);

        if (start() != 0)
        {
            std::ostringstream ss;
            ss << "Failed to start server with PORT: " << port;
            applicationLog::log(ss.str());
        }
    }

    Server::~Server()
    {
        stop();
    }

    int Server::start()
    {
        if (!mSocket.isValid())
        {
            applicationLog::exitWithError("Cannot create socket");
            return 1;
        }

        return 0;
    }

    void Server::stop()
    {
        mSocket.close();
        exit(0);
    }

    void Server::run()
    {
        if (mSocket.listen(20) < 0)
        {
            applicationLog::exitWithError("Socket listen failed");
        }
        std::queue<std::thread> tasks;
        std::ostringstream ss;
        ss << "\n*** Listening on ADDRESS: " << mSocket.ipAddress() << " PORT: " << mSocket.port() << " ***\n\n";
        applicationLog::log(ss.str());

        int bytesReceived;

        while (true)
        {
            applicationLog::log("====== Waiting for a new connection ======\n\n\n");
            Socket workSocket = mSocket.accept();
            // TODO: here should be processing thread get from thread pool. And if all threads are already
            // occupied, 501 response should be generated instead
            std::thread t([this](Socket socket)->void
            {
                std::string request;
                auto bytesCounter = socket.receive(request);
                if (bytesCounter < 0)
                {
                    applicationLog::exitWithError("Failed to read bytes from client socket connection");
                }

                std::ostringstream ss;
                ss << "------ Received Request from client ------\n\n";
                ss << "Request size: " << bytesCounter << ":" << request.size() << "\n";
                ss << request;;
                applicationLog::log(ss.str());
                std::string response = this->makeResponse(request);
                bytesCounter = socket.send(response);
                std::cout << "Response is ==> " << response << std::endl;

                if (bytesCounter != response.size()) {
                    applicationLog::log("Error sending response to client");
                }
                socket.close();
            }, std::move(workSocket));
            t.detach();

        }
    }

    std::string Server::makeResponse(std::string const& request) {
        if (request.rfind("GET", 0) == 0) {
            std::string htmlFile = mDocumentRoot + "/index.html";
            std::string response;
            std::cout << "Requested page is " << htmlFile << std::endl;
            std::ifstream ifs(htmlFile.c_str(),std::ios::in | std::ios::binary | std::ios::ate);
            if (!ifs.is_open()) {
                std::ostringstream ss;
                std::string notFoundFile = mDocumentRoot + "/404.html";
                std::ifstream nff(notFoundFile.c_str(),std::ios::binary | std::ios::ate);
                auto nffSize = nff.tellg();
                nff.seekg(0, std::ios::beg);

                ss << "HTTP/1.1 404 NotFound\nContent-Type: text/html\nContent-Length: " << nffSize << "\n\n"
                   << nff.rdbuf();

                return ss.str();
            }
            auto fileSize = ifs.tellg();
            ifs.seekg(0, std::ios::beg);

            std::ostringstream ss;
            ss << "HTTP/1.1 200 OK\nContent-Type: text/html\nContent-Length: " << fileSize << "\n\n"
               << ifs.rdbuf();

            return ss.str();
        }
        std::ostringstream ss;
        ss << "HTTP/1.1 400 BadRequest\n\n";

        return ss.str();
    }

    void Server::process() {
        gDone = false;
        signal(SIGINT, doneRoutine);
        signal(SIGTERM, doneRoutine);

        for (size_t id = 0; id < config::Config::get()->serverCount(); id++) {
            std::thread server([](size_t id) {
                config::ServerNode serverConfig = config::Config::get()->server(id);
                std::string serverIP("0.0.0.0");
                if (serverConfig.ip != "*") {
                    serverIP = serverConfig.ip;
                }
                Server server(serverConfig.documentRoot, serverIP, serverConfig.port);
                server.run();
            }, id);
            server.detach();
            config::Config::get()->general().capacity--;
        }
        /* main loop */
        while (!gDone) {
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        }
        std::cout << "\nDone!" << std::endl;
    }
} // namespace http