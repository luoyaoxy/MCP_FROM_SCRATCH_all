#pragma once

#include "json_rpc/request_processor.h"

#include <memory>
#include <string>

namespace mcp {

struct HttpResponse {
    int status = 200;
    std::string content_type = "application/json";
    std::string body;
};

class HttpTransport {
public:
    HttpTransport(
        RequestProcessor& processor,
        std::string host,
        int port
    );

    ~HttpTransport();

    void run();

    void stop();

    HttpResponse handle_request_body(
        const std::string& request_body
    ) const;

private:
    class Impl;

    RequestProcessor& processor_;
    std::string host_;
    int port_;
    std::unique_ptr<Impl> impl_;
};

} // namespace mcp