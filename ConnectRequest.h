//
// Created by george on 28.07.26.
//

#ifndef __HTTP__SERVER__CONNECT_REQUEST_H__
#define __HTTP__SERVER__CONNECT_REQUEST_H__

#include "IHttpRequest.h"

namespace http {
    class ConnectRequest: public IHttpRequest {
    public:
        explicit ConnectRequest(std::string const& documentRoot, std::string const& requestText);
        ~ConnectRequest() override = default;
        std::string response() override;
        [[nodiscard]] std::string getMethodName() const override { return "CONNECT"; }
        [[nodiscard]] ERequestMethod method() const final { return kConnect; }
    private:
        std::string mRequestText;
        std::string mDocumentRoot;
    };
} // http

#endif //__HTTP__SERVER__CONNECT_REQUEST_H__
