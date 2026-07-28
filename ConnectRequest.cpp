//
// Created by george on 28.07.26.
//

#include "ConnectRequest.h"
#include <sstream>

namespace http {
    ConnectRequest::ConnectRequest(std::string const& documentRoot, std::string const& requestText)
        :
        mDocumentRoot(documentRoot),
        mRequestText(requestText)
    {}

    std::string ConnectRequest::response() {
        std::ostringstream oss;
        oss << "HTTP/1.1 200 OK\r\n\r\n";

        return oss.str();
    }

} // http