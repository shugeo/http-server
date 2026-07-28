//
// Created by george on 28.07.26.
//

#include "HeadRequest.h"
#include <sstream>
#include <fstream>

namespace http {
    HeadRequest::HeadRequest(std::string const& documentRoot, std::string const& requestText) :
        mDocumentRoot(documentRoot),
        mRequestText(requestText)
    {}

    std::string HeadRequest::response() {
        std::stringstream ss(mRequestText);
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

            ss << "HTTP/1.1 404 NotFound\nContent-Type: text/html\nContent-Length: " << nffSize << "\n\n";

            return ss.str();
        }

        auto fileSize = ifs.tellg();
        ifs.seekg(0, std::ios::beg);

        std::ostringstream oss;
        oss << "HTTP/1.1 200 OK\nContent-Type: text/html\nContent-Length: " << fileSize << "\n\n";

        return oss.str();
    }

} // http