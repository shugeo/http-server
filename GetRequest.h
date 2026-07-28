//
// Created by george on 27.07.26.
//

#ifndef __HTTP__SERVER__GET_REQUEST__H__
#define __HTTP__SERVER__GET_REQUEST__H__
#include "IHttpRequest.h"

namespace http {
    class GetRequest: public virtual IHttpRequest {
        public:
        explicit GetRequest(std::string const& documentRoot, std::string const &request);
        virtual ~GetRequest();
        [[nodiscard]] std::string getMethodName() const final { return "GET"; };
        [[nodiscard]] ERequestMethod method() const final { return kGet; };
        std::string response() override;
    private:
        std::string mRequest;
        std::string mDocumentRoot;
    };
} // http

#endif //__HTTP__SERVER__GET_REQUEST__H__
