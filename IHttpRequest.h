//
// Created by george on 27.07.26.
//

#ifndef __HTTP__SERVER__I_HTTP_REQUEST__H__
#define __HTTP__SERVER__I_HTTP_REQUEST__H__
#include <string>

namespace http {
    class IHttpRequest {
    public:
        enum ERequestMethod {
            kGet = 0,
            kPost,
            kHead,
            kPut,
            kConnect,
            kOptions,
            kDelete,
            kTrace
        };

        IHttpRequest();
        virtual ~IHttpRequest();
        virtual std::string response() = 0;
        [[nodiscard]] virtual std::string getMethodName() const = 0;
        [[nodiscard]] virtual ERequestMethod method() const = 0;
    };
} // http

#endif //__HTTP__SERVER__I_HTTP_REQUEST__H__
