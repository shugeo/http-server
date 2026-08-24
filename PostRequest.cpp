//
// Created by george on 28.07.26.
//

#include "PostRequest.h"
#include <vector>
#include <memory>
#include <sstream>
#include <string>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <algorithm>

namespace http {
    PostRequest::PostRequest(std::string const &documentRoot, const std::string &requestText)
        : mDocumentRoot(documentRoot),
          mRequestText(requestText)
    {
    }

    std::string PostRequest::response() {
        std::unordered_map<std::string, std::string> header;
        std::vector<std::string> contextType{"application/x-www-form-urlencoded", "application/json", "multipart/form-data", "text/plain"};
        std::stringstream ss(mRequestText);
        std::string padding;
        std::string uri;
        std::string host;
        std::string contentType;
        int contentLength;

        ss >> padding;
        ss >> uri;
        ss >> padding;
        do {
            std::getline(ss, padding);
            auto pos = padding.find(": ");
            if (pos != std::string::npos) {
                // split line with pair ": "
                header[padding.substr(0, pos)] = padding.substr(pos + 2);
            }
        }
        while (padding != "");

        auto it = std::find(contextType.begin(), contextType.end(), header["Content-Type"]);
        std::ostringstream oss;

        if (it == contextType.end()) {
            // Content-Type is missing or unknown
            std::cerr << "Cannot process content type: " << header["Content-Type"] << std::endl;
            oss << "HTTP/1.1 500 Internal Error\n\n\n";
            return oss.str();
        }
        //ss.rdbuf() currently is body for POST request. Depends on Content-Type it can be pairs name=value&...; json file; form data or even plain text;
        // this body need to forward to uri executable

        oss << "HTTP/1.1 200 OK\n";

        oss << "Content-Type: " << header["Content-Type"] << "\n";
        oss << "Content-Length: " << header["Content-Length"] << "\n\n";

        return oss.str();
    }
} // http