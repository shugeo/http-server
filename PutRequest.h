//
// Created by george on 28.07.26.
//

#ifndef __HTTP__SERVER__PUT_REQUEST__H__
#define __HTTP__SERVER__PUT_REQUEST__H__
#include "IHttpRequest.h"

namespace http {
    class PutRequest: public IHttpRequest {
        public:
        PutRequest(std::string const& documentRoot, std::string const& requestText);
        ~PutRequest() override = default;
        [[nodiscard]] std::string getMethodName() const override { return "PUT"; };
        [[nodiscard]] ERequestMethod method() const override { return ERequestMethod::kPut; }
        std::string response() override;
    private:
        std::string mDocumentRoot;
        std::string mRequestText;
    };
} // http

#endif //__HTTP__SERVER__PUT_REQUEST__H__
