//
// Created by george on 28.07.26.
//

#include "PostRequest.h"
#include <array>
#include <memory>
#include <sstream>
#include <string>
#include <fstream>

namespace http {
    PostRequest::PostRequest(std::string const &documentRoot, const std::string &requestText)
        : mDocumentRoot(documentRoot),
          mRequestText(requestText)
    {
    }

    std::string PostRequest::response() {
        std::array<std::string, 4> contextType = {"application/x-www-form-urlencoded", "application/json", "multipart/form-data", "text/plain"};
        std::stringstream ss(mRequestText);
        std::string padding;
        std::string uri;
        std::string host;
        std::string contentType;
        int contentLength;

        ss >> padding;
        ss >> uri;
        ss >> padding;
        ss >> padding;
        if (padding == "Host:") {
            ss >> host;
        }
        else if (padding == "Content-Type:") {
            ss >> contentType;
        }
        ssize_t outputSize = 0;
        std::ostringstream oss;
        oss << "HTTP/1.1 200 OK\n";
        oss << "Content-Type: " << contentType << "\n";
        oss <<"Content-Length: " << outputSize << "\n\n";

        return oss.str();
    }
} // http