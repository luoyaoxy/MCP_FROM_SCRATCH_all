#include "capabilities/capabilities.h"
#include "json_rpc/dispatcher.h"
#include "mcp/mcp_methods.h"
#include "mcp/mcp_server.h"

#include <cassert>
#include <iostream>
#include <stdexcept>

int main() {
    mcp::McpServer server;

    mcp::register_tools(server);
    mcp::register_resources(server);
    mcp::register_prompts(server);

    mcp::JsonRpcDispatcher dispatcher;
    mcp::register_mcp_methods(dispatcher, server);

    assert(dispatcher.hasHandler("initialize"));
    assert(dispatcher.hasHandler("tools/list"));
    assert(dispatcher.hasHandler("tools/call"));
    assert(dispatcher.hasHandler("resources/list"));
    assert(dispatcher.hasHandler("resources/read"));
    assert(dispatcher.hasHandler("prompts/list"));
    assert(dispatcher.hasHandler("prompts/get"));

    auto initialize_result =
        dispatcher.call("initialize", mcp::Json::object());

    assert(initialize_result["protocolVersion"] == "2024-11-05");
    assert(initialize_result.contains("capabilities"));
    assert(initialize_result.contains("serverInfo"));

    auto tools_result =
        dispatcher.call("tools/list", mcp::Json::object());

    assert(tools_result.contains("tools"));
    assert(tools_result["tools"].is_array());
    assert(tools_result["tools"].size() >= 3);

    auto echo_result =
        dispatcher.call(
            "tools/call",
            {
                {"name", "echo"},
                {"arguments", {
                    {"message", "hello"}
                }}
            }
        );

    assert(echo_result.contains("content"));
    assert(echo_result["content"][0]["text"] == "hello");

    auto add_result =
        dispatcher.call(
            "tools/call",
            {
                {"name", "calculate"},
                {"arguments", {
                    {"operation", "add"},
                    {"a", 10},
                    {"b", 20}
                }}
            }
        );

    assert(add_result["content"][0]["text"] == "30");

    auto resources_result =
        dispatcher.call("resources/list", mcp::Json::object());

    assert(resources_result.contains("resources"));
    assert(resources_result["resources"].is_array());
    assert(resources_result["resources"].size() >= 2);

    auto read_result =
        dispatcher.call(
            "resources/read",
            {
                {"uri", "system://info"}
            }
        );

    assert(read_result.contains("contents"));
    assert(read_result["contents"].is_array());
    assert(read_result["contents"][0]["uri"] == "system://info");

    auto prompts_result =
        dispatcher.call("prompts/list", mcp::Json::object());

    assert(prompts_result.contains("prompts"));
    assert(prompts_result["prompts"].is_array());
    assert(prompts_result["prompts"].size() >= 1);

    auto prompt_result =
        dispatcher.call(
            "prompts/get",
            {
                {"name", "code_review"},
                {"arguments", {
                    {"language", "C++"},
                    {"code", "int main() { return 0; }"}
                }}
            }
        );

    assert(prompt_result.contains("messages"));
    assert(prompt_result["messages"].is_array());
    assert(prompt_result["messages"].size() == 1);
    assert(prompt_result["messages"][0]["role"] == "user");

    bool missing_tool_error = false;

    try {
        dispatcher.call(
            "tools/call",
            {
                {"name", "missing_tool"},
                {"arguments", mcp::Json::object()}
            }
        );
    } catch (const std::runtime_error&) {
        missing_tool_error = true;
    }

    assert(missing_tool_error);

    std::cout << "All MCP method tests passed.\n";

    return 0;
}