//
// Created by george on 28.07.26.
//

#ifndef __HTTP__SERVER__OPTIONS_REQUEST__H__
#define __HTTP__SERVER__OPTIONS_REQUEST__H__
#include "IHttpRequest.h"

namespace http {
    class OptionsRequest: public IHttpRequest {
    public:
        explicit OptionsRequest(std::string const& documentRoot, const std::string& requestText);
        ~OptionsRequest() override = default;
        std::string response() override;
        std::string getMethodName() const final { return "OPTIONS"; }
        ERequestMethod method() const final { return kOptions; }
    private:
        std::string mDocumentRoot;
        std::string mRequestText;
    };
} // http

#endif //HTTP_SERVER_OPTIONSREQUEST_H
