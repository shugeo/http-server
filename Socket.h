//
// Created by george on 25.06.26.
//

#ifndef HTTP_SERVER_SOCKET_H
#define HTTP_SERVER_SOCKET_H

#include <sys/socket.h>
#include <arpa/inet.h>

#define INVALID_SOCKET (-1)

namespace http {
    class Socket {
    public:
        Socket();
        Socket(int socket, sockaddr_in const& socketAddress, unsigned int socketAddressLength, void* sslHandle = nullptr) noexcept;
        Socket(Socket const& other) = delete;
        Socket(Socket&& other) noexcept;

        virtual ~Socket();

        [[nodiscard]] bool isValid() const { return mSocket != INVALID_SOCKET; }
        void bindToAddress(std::string const& address, int port);
        Socket accept(void* sslContext = nullptr) noexcept;
        int listen(int backlog);
        operator sockaddr* ();
        ssize_t receive(std::string& buffer);
        ssize_t send(std::string const& buffer);
        void close(void);
        [[nodiscard]] unsigned int port(void) const { return mPort; }
        [[nodiscard]] std::string ipAddress(void) const { return mIPAddress; }
        [[nodiscard]] int socket(void) const { return mSocket; }
        [[nodiscard]] bool isSecure(void) const { return mSslHandle != nullptr; }
    private:
        int mSocket;
        struct sockaddr_in mSocketAddress;
        unsigned int mSocketAddressLength;
        std::string mIPAddress;
        unsigned int mPort;
        void* mSslHandle;

        enum {
            kBufferSize = 30720
        };
    };
} // http

#endif //HTTP_SERVER_SOCKET_H
