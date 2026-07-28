//
// Created by george on 28.07.26.
//

#ifndef __HTTP__SERVER__POST_REQUEST__H__
#define __HTTP__SERVER__POST_REQUEST__H__
#include "IHttpRequest.h"

namespace http {
    class PostRequest: public IHttpRequest {
    public:
        PostRequest(std::string const& documentRoot, const std::string& requestText);
        ~PostRequest() override = default;
        std::string response() override;
        std::string getMethodName() const final { return "POST"; };
        ERequestMethod method() const override { return ERequestMethod::kPost; }

    private:
        std::string mDocumentRoot;
        std::string mRequestText;
    };
} // http

#endif //__HTTP__SERVER__POST_REQUEST__H__
