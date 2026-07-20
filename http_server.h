#ifndef _HTTP_SERVER_H__
#define _HTTP_SERVER_H__

#include <sys/socket.h>
#include <arpa/inet.h>
#include <string>

#include "Socket.h"

namespace http
{

    class Server
    {
    public:
        Server() = delete;
        Server(Server const&) = delete;
        Server& operator=(Server const&) = delete;

        explicit Server(std::string documentRoot, std::string ipAddress, int port);

        ~Server();
        void run();
        static void process();
    private:
        std::string mDocumentRoot;
        std::string mIPAddress;
        Socket mSocket;
        long mIncomingMessage;
        std::string mServerMessage;

        int start();
        void stop();
        std::string makeResponse(std::string const& request);
        void reply();
    };

} // namespace http

#endif