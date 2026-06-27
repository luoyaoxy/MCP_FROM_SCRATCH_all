#include "transport/http_transport.h"
#include "transport/sse_event.h"

#include <httplib.h>
#include <nlohmann/json.hpp>

#include <atomic>
#include <chrono>
#include <ctime>
#include <stdexcept>
#include <thread>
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

    // 为所有 HTTP 响应设置 CORS 头。
    impl_->server.set_default_headers({
        {"Access-Control-Allow-Origin", "*"},
        {"Access-Control-Allow-Methods",
         "GET, POST, OPTIONS"},
        {"Access-Control-Allow-Headers",
         "Content-Type"}
    });

    // JSON-RPC 请求入口。
    impl_->server.Post(
        "/jsonrpc",
        [this](const httplib::Request& request,
               httplib::Response& response) {
            HttpResponse result =
                handle_request_body(request.body);

            response.status = result.status;

            if (!result.body.empty()) {
                response.set_content(
                    result.body,
                    result.content_type
                );
            }
        }
    );

    // CORS 预检请求。
    impl_->server.Options(
        "/jsonrpc",
        [](const httplib::Request&,
           httplib::Response& response) {
            response.status = 204;
        }
    );

    // 健康检查。
    impl_->server.Get(
        "/health",
        [](const httplib::Request&,
           httplib::Response& response) {
            Json body = {
                {"status", "ok"},
                {"service", "mcp-from-scratch"}
            };

            response.status = 200;
            response.set_content(
                body.dump(),
                "application/json"
            );
        }
    );

    // SSE 服务器状态事件流。
    impl_->server.Get(
        "/sse/events",
        [](const httplib::Request&,
           httplib::Response& response) {
            response.set_header(
                "Cache-Control",
                "no-cache"
            );

            response.set_header(
                "Connection",
                "keep-alive"
            );

            response.set_header(
                "X-Accel-Buffering",
                "no"
            );

            response.set_chunked_content_provider(
                "text/event-stream",
                [](std::size_t,
                   httplib::DataSink& sink) {
                    static std::atomic<
                        unsigned long long
                    > next_event_id{1};

                    const auto event_id =
                        next_event_id.fetch_add(1);

                    Json event_data = {
                        {"type", "server_status"},
                        {"status", "running"},
                        {"timestamp", std::time(nullptr)}
                    };

                    const std::string event =
                        format_sse_event(
                            "server_status",
                            event_data,
                            std::to_string(event_id)
                        );

                    if (!sink.write(
                            event.data(),
                            event.size())) {
                        return false;
                    }

                    std::this_thread::sleep_for(
                        std::chrono::seconds(1)
                    );

                    return true;
                }
            );
        }
    );

    // 根路径服务器信息。
    impl_->server.Get(
        "/",
        [](const httplib::Request&,
           httplib::Response& response) {
            Json body = {
                {
                    "service",
                    "MCP HTTP JSON-RPC Server"
                },
                {"version", "1.0.0"},
                {
                    "endpoints",
                    Json::array({
                        {
                            {"path", "/"},
                            {"method", "GET"},
                            {"description",
                             "Server information"}
                        },
                        {
                            {"path", "/health"},
                            {"method", "GET"},
                            {"description",
                             "Health check"}
                        },
                        {
                            {"path", "/jsonrpc"},
                            {"method", "POST"},
                            {"description",
                             "JSON-RPC endpoint"}
                        },
                        {
                            {"path", "/sse/events"},
                            {"method", "GET"},
                            {"description",
                             "Server status event stream"}
                        }
                    })
                }
            };

            response.status = 200;
            response.set_content(
                body.dump(2),
                "application/json"
            );
        }
    );
}

HttpTransport::~HttpTransport() {
    stop();
}

void HttpTransport::run() {
    const bool success =
        impl_->server.listen(host_, port_);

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

    // Notification 不需要返回 JSON-RPC 响应。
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
        response->dump()
    };
}

} // namespace mcp