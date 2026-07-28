//
// Created by george on 28.07.26.
//

#ifndef __HTTP__SERVER__HEAD_REQUEST__H__
#define __HTTP__SERVER__HEAD_REQUEST__H__
#include "IHttpRequest.h"

namespace http {
    class HeadRequest: public IHttpRequest {
    public:
        HeadRequest(std::string const& documentRoot, std::string const& requestText);
        ~HeadRequest() override = default;
        std::string response() override;
        [[nodiscard]] std::string getMethodName() const override { return "HEAD"; };
        [[nodiscard]] ERequestMethod method() const override { return kHead; };
    private:
        std::string mRequestText;
        std::string mDocumentRoot;
    };
} // http

#endif //__HTTP__SERVER__HEAD_REQUEST__H__
