//
// Created by george on 28.07.26.
//

#include <sstream>
#include <fstream>

#include "PutRequest.h"

namespace http {
    PutRequest::PutRequest(std::string const& documentRoot, std::string const& requestText)
        : mDocumentRoot(documentRoot),
          mRequestText(requestText)
    {}

    std::string PutRequest::response() {
        //     The PUT method requests that the enclosed entity be stored under the supplied Request-URI. If
        // the Request-URI refers to an already existing resource, the enclosed entity SHOULD be considered
        // as a modified version of the one residing on the origin server. If the Request-URI does not point
        // to an existing resource, and that URI is capable of being defined as a new resource by the requesting
        // user agent, the origin server can create the resource with that URI. If a new resource is created,
        // the origin server MUST inform the user agent via the 201 (Created) response. If an existing resource
        // is modified, either the 200 (OK) or 204 (No Content) response codes SHOULD be sent to indicate successful
        // completion of the request. If the resource could not be created or modified with the Request-URI, an
        // appropriate error response SHOULD be given that reflects the nature of the problem. The recipient of
        // the entity MUST NOT ignore any Content-* (e.g. Content-Range) headers that it does not understand or
        // implement and MUST return a 501 (Not Implemented) response in such cases.
        //
        //     If the request passes through a cache and the Request-URI identifies one or more currently cached entities,
        // those entries SHOULD be treated as stale. Responses to this method are not cacheable.
        //
        //     The fundamental difference between the POST and PUT requests is reflected in the different meaning of
        // the Request-URI. The URI in a POST request identifies the resource that will handle the enclosed entity.
        // That resource might be a data-accepting process, a gateway to some other protocol, or a separate entity that
        // accepts annotations. In contrast, the URI in a PUT request identifies the entity enclosed with the request --
        // the user agent knows what URI is intended and the server MUST NOT attempt to apply the request to some other
        // resource. If the server desires that the request be applied to a different URI, it MUST send
        // a 301 (Moved Permanently) response; the user agent MAY then make its own decision regarding whether or not
        // to redirect the request.
        //
        //     A single resource MAY be identified by many different URIs. For example, an article might have a URI for
        // identifying "the current version" which is separate from the URI identifying each particular version. In
        // this case, a PUT request on a general URI might result in several other URIs being defined by the origin
        // server.
        //
        // HTTP/1.1 does not define how a PUT method affects the state of an origin server.
        //
        // PUT requests MUST obey the message transmission requirements set out in section 8.2.
        //
        // Unless otherwise specified for a particular entity-header, the entity-headers in the PUT request SHOULD be
        // applied to the resource created or modified by the PUT.

        std::stringstream ss(mRequestText);
        std::string requestMethod;
        std::string requestURI;
        std::string padding;
        ss >> requestMethod;
        ss >> requestURI;
        ss >> padding;
        while (padding != "") {
            std::getline(ss, padding);
        }
        std::ifstream f(mDocumentRoot + requestURI);
        std::string responseCode = "HTTP/1.1 201 Created\r\n";

        if (!f.good()) {
            responseCode = "HTTP/1.1 204 No Content\r\n";
            f.close();
        }

        std::ofstream putFile(mDocumentRoot + requestURI, std::ios::out);
        std::ostringstream os;
        if (putFile.is_open()) {
            putFile << ss.rdbuf();
            os << responseCode;
        }
        else {
            os << "HTTP/1.1 403 Forbidden\r\n";
        }
        return os.str();
    }

} // http