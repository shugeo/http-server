//
// Created by george on 28.07.26.
//

#ifndef __HTTP__SERVER__DELETE_REQUEST__H__
#define __HTTP__SERVER__DELETE_REQUEST__H__
#include "IHttpRequest.h"

namespace http {
    class DeleteRequest: public IHttpRequest {
    public:
        DeleteRequest(std::string const& documentRoot, std::string const& requestText);
        ~DeleteRequest() override = default;
        std::string response() override;
        [[nodiscard]] std::string getMethodName() const final { return "DELETE"; };
        [[nodiscard]] ERequestMethod method() const final { return kDelete; };
    private:
        std::string mRequestText;
        std::string mDocumentRoot;
    };
} // http

#endif //__HTTP__SERVER__DELETE_REQUEST__H__
