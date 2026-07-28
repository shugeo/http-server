//
// Created by george on 28.07.26.
//

#include <sstream>

#include "PutRequest.h"

namespace http {
    PutRequest::PutRequest(std::string const& documentRoot, std::string const& requestText)
        : mDocumentRoot(documentRoot),
          mRequestText(requestText)
    {}

    std::string PutRequest::response() {
        std::ostringstream os;
        os << "HTTP/1.0 200 OK\r\n";
        os << "Content-Type: text/plain\r\n\r\n";
        return os.str();
    }

} // http