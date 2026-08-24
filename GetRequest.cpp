//
// Created by george on 27.07.26.
//

#include "GetRequest.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <filesystem>

namespace http {
    GetRequest::~GetRequest() {}
    GetRequest::GetRequest(std::string const& documentRoot, std::string const& request):
        mRequest(request),
        mDocumentRoot(documentRoot)
    {
    }

    std::string GetRequest::response() {
        std::stringstream ss(mRequest);
        std::string requestMethod;
        std::string requestURI;
        ss >> requestMethod;
        ss >> requestURI;

        if (requestURI == "/")
            requestURI = "/index.html";

        std::filesystem::path path(mDocumentRoot + requestURI);
        if (std::filesystem::exists(path)) {
            std::ifstream ifs(mDocumentRoot + requestURI, std::ios::in | std::ios::ate);

            if (!ifs.is_open()) {
                ss << "HTTP/1.1 500 Internal Error\n\n\n";
                return ss.str();
            }

            auto fileSize = ifs.tellg();
            ifs.seekg(0, std::ios::beg);

            std::ostringstream oss;
            oss << "HTTP/1.1 200 OK\n"
                << "Content-Type: text/html\n"
                << "Content-Length: " << fileSize << "\n\n"
                << ifs.rdbuf();

            return oss.str();
        }

        std::ostringstream oss;
        std::string notFoundFile = mDocumentRoot + "/404.html";
        std::ifstream nff(notFoundFile.c_str(),std::ios::binary | std::ios::ate);
        auto nffSize = nff.tellg();
        nff.seekg(0, std::ios::beg);

        oss << "HTTP/1.1 404 Not Found\n"
            << "Content-Type: text/html\n"
            << "Content-Length: " << nffSize << "\n\n"
            << nff.rdbuf();

        return oss.str();
    }
} // http