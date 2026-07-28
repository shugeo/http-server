//
// Created by george on 27.07.26.
//

#include "GetRequest.h"
#include <iostream>
#include <sstream>
#include <fstream>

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

        std::ifstream ifs(mDocumentRoot + requestURI, std::ios::in | std::ios::ate);

        if (!ifs.is_open()) {
            std::ostringstream oss;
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

        std::ostringstream oss;
        oss << "HTTP/1.1 200 OK\nContent-Type: text/html\nContent-Length: " << fileSize << "\n\n"
           << ifs.rdbuf();

        return oss.str();
    }
} // http