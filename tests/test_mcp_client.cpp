#include "client/mcp_client.h"
#include "json_rpc/dispatcher.h"
#include "json_rpc/request_processor.h"
#include "mcp/mcp_methods.h"
#include "mcp/mcp_server.h"
#include "transport/http_transport.h"

#include <httplib.h>

#include <chrono>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>

namespace {

void require(
    bool condition,
    const std::string& message
) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

} // namespace

int main() {
    constexpr int TestPort = 18092;

    mcp::McpServer server;

    // 注册专门用于客户端测试的工具。
    mcp::Tool tool;
    tool.name = "test_echo";
    tool.description = "Echo text for client testing";
    tool.input_schema.properties = {
        {
            "message",
            {
                {"type", "string"}
            }
        }
    };
    tool.input_schema.required = {"message"};

    server.register_tool(
        tool,
        [](const mcp::Json& arguments) {
            if (!arguments.contains("message") ||
                !arguments.at("message").is_string()) {
                throw std::invalid_argument(
                    "message must be a string"
                );
            }

            mcp::ContentItem content;
            content.type = "text";
            content.text =
                arguments.at("message")
                         .get<std::string>();

            mcp::ToolResult result;
            result.content.push_back(content);
            return result;
        }
    );

    mcp::JsonRpcDispatcher dispatcher;
    mcp::register_mcp_methods(
        dispatcher,
        server
    );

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
            server_error =
                std::current_exception();
        }
    });

    // 等待测试服务器启动。
    httplib::Client probe(
        "127.0.0.1",
        TestPort
    );

    probe.set_connection_timeout(0, 200000);

    bool server_ready = false;

    for (int attempt = 0;
         attempt < 20;
         ++attempt) {
        auto response = probe.Get("/health");

        if (response &&
            response->status == 200) {
            server_ready = true;
            break;
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(50)
        );
    }

    std::exception_ptr test_error;

    try {
        require(
            server_ready,
            "Test HTTP server did not start"
        );

        mcp::McpClient client(
            "127.0.0.1",
            TestPort
        );

        // 初始化前不允许调用业务方法。
        bool rejected_before_initialize = false;

        try {
            client.list_tools();
        } catch (const std::logic_error&) {
            rejected_before_initialize = true;
        }

        require(
            rejected_before_initialize,
            "Client should reject calls before initialize"
        );

        // 测试 initialize。
        const auto initialize_result =
            client.initialize();

        require(
            client.initialized(),
            "Client should be initialized"
        );

        require(
            initialize_result.server_info.name ==
                "mcp-from-scratch",
            "Unexpected server name"
        );

        require(
            initialize_result.protocol_version ==
                mcp::LatestProtocolVersion,
            "Unexpected protocol version"
        );

        // 测试 tools/list。
        const auto tools = client.list_tools();

        bool found_test_echo = false;

        for (const auto& current_tool : tools) {
            if (current_tool.name == "test_echo") {
                found_test_echo = true;
                break;
            }
        }

        require(
            found_test_echo,
            "test_echo was not returned by tools/list"
        );

        // 测试 tools/call。
        const auto result = client.call_tool(
            "test_echo",
            mcp::Json{
                {"message", "Hello MCP Client"}
            }
        );

        require(
            !result.is_error,
            "test_echo returned an error"
        );

        require(
            !result.content.empty(),
            "test_echo returned no content"
        );

        require(
            result.content.front().text.has_value(),
            "test_echo returned no text"
        );

        require(
            result.content.front().text.value() ==
                "Hello MCP Client",
            "Unexpected test_echo result"
        );

    } catch (...) {
        test_error = std::current_exception();
    }

    transport.stop();
    server_thread.join();

    if (server_error) {
        std::rethrow_exception(server_error);
    }

    if (test_error) {
        std::rethrow_exception(test_error);
    }

    std::cout
        << "MCP client integration tests passed\n";

    return 0;
}