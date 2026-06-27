#include "json_rpc/dispatcher.h"
#include "json_rpc/request_processor.h"
#include "transport/http_transport.h"

#include <httplib.h>
#include <nlohmann/json.hpp>

#include <cassert>
#include <chrono>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <thread>

int main() {
    constexpr int TestPort = 18091;

    mcp::JsonRpcDispatcher dispatcher;
    mcp::RequestProcessor processor(dispatcher);

    mcp::HttpTransport transport(
        processor,
        "127.0.0.1",
        TestPort
    );

    std::exception_ptr server_error;

    std::thread server_thread([&]() {
        try {
            transport.run();
        } catch (...) {
            server_error = std::current_exception();
        }
    });

    httplib::Client client("127.0.0.1", TestPort);
    client.set_connection_timeout(0, 200000);

    bool server_ready = false;

    for (int attempt = 0; attempt < 20; ++attempt) {
        auto result = client.Get("/health");

        if (result) {
            server_ready = true;
            break;
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(50)
        );
    }

    if (!server_ready) {
        transport.stop();
        server_thread.join();

        if (server_error) {
            std::rethrow_exception(server_error);
        }

        throw std::runtime_error(
            "HTTP server did not start"
        );
    }

    // 测试健康检查。
    auto health_response = client.Get("/health");

    assert(health_response);
    assert(health_response->status == 200);
    assert(
        health_response->get_header_value(
            "Access-Control-Allow-Origin"
        ) == "*"
    );

    nlohmann::json health =
        nlohmann::json::parse(health_response->body);

    assert(health.at("status") == "ok");
    assert(
        health.at("service") ==
        "mcp-from-scratch"
    );

    // 测试根路径。
    auto root_response = client.Get("/");

    assert(root_response);
    assert(root_response->status == 200);

    nlohmann::json root =
        nlohmann::json::parse(root_response->body);

    assert(
        root.at("service") ==
        "MCP HTTP JSON-RPC Server"
    );

    assert(root.at("version") == "1.0.0");
    assert(root.at("endpoints").is_array());

    // 测试 CORS 预检请求。
    auto options_response =
        client.Options("/jsonrpc");

    assert(options_response);
    assert(options_response->status == 204);

    assert(
        options_response->get_header_value(
            "Access-Control-Allow-Methods"
        ) == "GET, POST, OPTIONS"
    );

    transport.stop();
    server_thread.join();

    if (server_error) {
        std::rethrow_exception(server_error);
    }

    std::cout << "HTTP routes tests passed\n";
    return 0;
}