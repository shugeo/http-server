#include <csignal>
#include <fstream>
#include <http_server.h>

#include <iostream>
#include <sstream>
#include <unistd.h>
#include <string>
#include <thread>
#include <queue>
#include <openssl/err.h>
#include <openssl/ssl.h>

#include "Config.h"
#include "Socket.h"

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

    Server::Server(std::string documentRoot, std::string ipAddress, int port, std::string const& sslCert, std::string const& sslKey, std::string const& sslPassword) :
        mDocumentRoot(documentRoot),
        mIPAddress(ipAddress),
        mPort(port),
        mSocket(),
        mIncomingMessage(),
        mServerMessage("<!DOCTYPE html><html lang=\"en\"><body><h1> 404 </h1><p> The page you requested does not exist</p></body></html>"),
        mSslContext(nullptr)
    {
        mSocket.bindToAddress(ipAddress, port);

        if (start() != 0)
        {
            std::ostringstream ss;
            ss << "Failed to start server with PORT: " << port;
            applicationLog::log(ss.str());
        }
        if (sslCert != "") {
            const SSL_METHOD* method = TLS_server_method();
            mSslContext = SSL_CTX_new(method);
            if (!mSslContext) {
                    ERR_print_errors_fp(stderr);
                    throw std::runtime_error("Cannot create TLS context for TLS Server method.");
            }
            //// paths of our SSL Certs
            if (sslPassword != "") {
                // set password for key here as callback data to context
                SSL_CTX_set_default_passwd_cb_userdata(reinterpret_cast<SSL_CTX*>(mSslContext), const_cast<char *>(sslPassword.c_str()));
            }
            auto err = SSL_CTX_use_certificate_chain_file(reinterpret_cast<SSL_CTX*>(mSslContext), sslCert.c_str());
            std::cout << "Set certificate file: " << sslCert << " with status " << std::boolalpha << (err == 1)<< std::endl;

            err = SSL_CTX_use_PrivateKey_file(reinterpret_cast<SSL_CTX*>(mSslContext), sslKey.c_str(), SSL_FILETYPE_PEM);
            std::cout << "Set key file: " << sslKey << " with status " << std::boolalpha << (err == 1)<< std::endl;

            SSL_CTX_set_options(reinterpret_cast<SSL_CTX *>(mSslContext), SSL_OP_NO_SSLv2 | SSL_OP_NO_SSLv3 | SSL_OP_NO_TLSv1 | SSL_OP_NO_TLSv1_1);
            SSL_CTX_set_min_proto_version(reinterpret_cast<SSL_CTX *>(mSslContext), TLS1_2_VERSION);

#ifdef SSL_CTX_set_ecdh_auto
            SSL_CTX_set_ecdh_auto(reinterpret_cast<SSL_CTX *>(mSslContext), 1);
#else
            {
                EC_KEY *ec_key = EC_KEY_new_by_curve_name(NID_X9_62_prime256v1);
                if (ec_key) {
                    SSL_CTX_set_tmp_ecdh(reinterpret_cast<SSL_CTX *>(mSslContext), ec_key);
                    EC_KEY_free(ec_key);
                }
            }
#endif
            SSL_CTX_set_cipher_list(reinterpret_cast<SSL_CTX *>(mSslContext), "ECDHE-ECDSA-AES256-GCM-SHA384:ECDHE-RSA-AES256-GCM-SHA384:ECDHE-ECDSA-AES128-GCM-SHA256:ECDHE-RSA-AES128-GCM-SHA256:HIGH:!aNULL:!eNULL:!MD5:!RC4");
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
        SSL* ssl = nullptr;

        if (mSslContext) {
            ssl = SSL_new(reinterpret_cast<SSL_CTX *>(mSslContext));
            std::cout << "The server " << mDocumentRoot << " " << mIPAddress << ":" << mPort << " is started with SSL support " << std::endl;
        }

        while (true)
        {
            applicationLog::log("====== Waiting for a new connection ======\n\n\n");
            Socket workSocket = mSocket.accept();

            if (ssl) {
                SSL_set_fd(ssl, workSocket.socket());
            }

            // TODO: here should be processing thread get from thread pool. And if all threads are already
            // occupied, 501 response should be generated instead
            std::thread t([this](Socket socket, SSL* sslHandle)->void
            {
                std::string request;
                size_t bytesCounter = 0;
                if (sslHandle == nullptr) {
                    std::cout << "Client connected with plain request." << std::endl;
                    bytesCounter = socket.receive(request);
                    if (bytesCounter < 0)
                    {
                        applicationLog::exitWithError("Failed to read bytes from client socket connection");
                    }
                }
                else {
                    SSL_accept(sslHandle);
                    request.resize(30720);
                    bytesCounter = SSL_read(sslHandle, request.data(), request.size());
                    if (bytesCounter == 0) {
                        std::cout << "Client disconnected without request given." << std::endl;
                        return;
                    }
                    request.resize(bytesCounter);
                    std::cout << "SSL request: " << request << std::endl;
                    std::cout << "-------------------------------------------------------------------" << std::endl;
                }
                std::ostringstream ss;
                ss << "------ Received Request from client ------\n\n";
                ss << "Request size: " << bytesCounter << ":" << request.size() << "\n";
                ss << request;;
                applicationLog::log(ss.str());
                std::string response = this->makeResponse(request);
                if (sslHandle) {
                    bytesCounter = SSL_write(sslHandle, response.data(), response.size());
                }
                else {
                    bytesCounter = socket.send(response);
                }
                std::cout << "Response is ==> " << response << std::endl;

                if (bytesCounter != response.size()) {
                    applicationLog::log("Error sending response to client");
                }
                socket.close();
            }, std::move(workSocket), ssl);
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
                Server server(serverConfig.documentRoot, serverIP, serverConfig.port, serverConfig.sslCert, serverConfig.sslKey, serverConfig.sslPassword);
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