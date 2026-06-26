#include "transport/http_transport.h"

#include <httplib.h>
#include <stdexcept>
#include <utility>

namespace mcp {

class HttpTransport::Impl {
public:
    httplib::Server server;
};

HttpTransport::HttpTransport(
    RequestProcessor& processor,
    std::string host,
    int port
)
    : processor_(processor),
      host_(std::move(host)),
      port_(port),
      impl_(std::make_unique<Impl>()) {

    impl_->server.Post(
        "/jsonrpc",
        [this](const httplib::Request& req,
               httplib::Response& res) {
            HttpResponse response =
                handle_request_body(req.body);

            res.status = response.status;

            if (!response.body.empty()) {
                res.set_content(
                    response.body,
                    response.content_type
                );
            }
        }
    );

    impl_->server.Get(
        "/health",
        [](const httplib::Request&,
           httplib::Response& res) {
            res.set_content(
                R"({"status":"ok"})",
                "application/json"
            );
        }
    );
}

HttpTransport::~HttpTransport() {
    stop();
}

void HttpTransport::run() {
    bool success = impl_->server.listen(host_, port_);

    if (!success) {
        throw std::runtime_error(
            "Failed to start HTTP server"
        );
    }
}

void HttpTransport::stop() {
    impl_->server.stop();
}

HttpResponse HttpTransport::handle_request_body(
    const std::string& request_body
) const {
    std::optional<Json> response =
        processor_.process_string(request_body);

    if (!response.has_value()) {
        return HttpResponse{
            204,
            "application/json",
            ""
        };
    }

    return HttpResponse{
        200,
        "application/json",
        response.value().dump()
    };
}

} // namespace mcp