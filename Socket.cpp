//
// Created by george on 25.06.26.
//

#include <unistd.h>
#include <iostream>
#include <stdexcept>
#include <string>

#include <openssl/err.h>
#include <openssl/ssl.h>

#include "Socket.h"

namespace http {
    Socket::Socket():
        mSocket(INVALID_SOCKET),
        mSocketAddress(),
        mSocketAddressLength(0),
        mSslHandle(nullptr)
    {
        mSocket = ::socket(AF_INET, SOCK_STREAM, 0);
        if (mSocket < 0)
        {
            throw std::runtime_error("Cannot create socket");
        }
    }

    Socket::Socket(Socket&& other) noexcept:
        Socket(other.mSocket, other.mSocketAddress, other.mSocketAddressLength, other.mSslHandle)
    {
        other.mSocket = INVALID_SOCKET;
        other.mSocketAddressLength = 0;
        other.mSslHandle = nullptr;
    }

    Socket::Socket(int socket, sockaddr_in const& socketAddress, unsigned int socketAddressLength, void* sslHandle) noexcept:
        mSocket(socket),
        mSocketAddress(socketAddress),
        mSocketAddressLength(socketAddressLength),
        mSslHandle(sslHandle)
    {
    }

    Socket::operator sockaddr* () {
        return reinterpret_cast<sockaddr*>(&mSocketAddress);
    }

    Socket::~Socket() {
        close();
    }
    void Socket::bindToAddress(std::string const& address, int port) {
        mSocketAddress.sin_family = AF_INET;
        mSocketAddress.sin_addr.s_addr = inet_addr(address.c_str());
        mSocketAddress.sin_port = htons(port);

        if (int err = bind(mSocket, (sockaddr *)&mSocketAddress, sizeof(mSocketAddress)) < 0)
        {
            throw std::runtime_error("Cannot connect socket to address (error " + std::to_string(err) + ")");
        }
        mIPAddress = address;
        mPort = port;
    }

    int Socket::listen(int backlog) {
        if (isValid()) {
            return ::listen(mSocket, backlog);
        }
        return -1;
    }

    static void validate(SSL* ssl, int err, std::string const& errMsg) {
        if (err != 1) {
            std::cerr << "SSL error: " << err << ": " << errMsg << ": Failure." << std::endl;
            std::cerr << "SSL error number: " << SSL_get_error(ssl, err);
        }
        else {
            std::cout << errMsg << ": Success" << std::endl;
        }
    }

    Socket Socket::accept(void* sslContext) noexcept{
        SSL* sslHandle = nullptr;
        sockaddr_in saddress;
        socklen_t saddress_length = sizeof(saddress);
        int acceptedSocket = ::accept(mSocket, (sockaddr *)&saddress, (socklen_t*)&saddress_length);

        if ((acceptedSocket >= 0) && (sslContext != nullptr)) {
            sslHandle = SSL_new(static_cast<SSL_CTX*>(sslContext));
            if (sslHandle != nullptr) {
                validate(static_cast<SSL*>(sslHandle), SSL_set_fd(static_cast<SSL*>(sslHandle), acceptedSocket), "Set FD socket");
                validate(static_cast<SSL*>(sslHandle), SSL_accept(static_cast<SSL*>(sslHandle)), "SSL Accept");
            }
        }
        return acceptedSocket < 0? Socket(): Socket(acceptedSocket, saddress, saddress_length, sslHandle);
    }
    ssize_t Socket::receive(std::string& request) {
        if (isValid()) {
            request.resize(kBufferSize);
            ssize_t readBytes = mSslHandle != nullptr ?
                SSL_read(static_cast<SSL*>(mSslHandle), request.data(), kBufferSize) :
                ::recv(mSocket, request.data(), kBufferSize, 0);
            if (readBytes > 0) {
                request.resize(readBytes);
            }
            return readBytes;
        }
        return -1L;
    }

    ssize_t Socket::send(std::string const& buffer) {
        if (isValid()) {
            return mSslHandle != nullptr?
                SSL_write(static_cast<SSL*>(mSslHandle), buffer.c_str(), buffer.size()) :
                ::send(mSocket, buffer.c_str(), buffer.size(), 0);
        }
        return -1L;
    }

    void Socket::close(void) {
        if (isValid()) {
            if (mSslHandle != nullptr) {
                SSL_free(static_cast<SSL*>(mSslHandle));
                mSslHandle = nullptr;
            }
            ::close(mSocket);
        }
    }

} // http