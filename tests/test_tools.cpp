#include "capabilities/capabilities.h"

#include <cassert>
#include <iostream>

int main() {
    mcp::McpServer server;
    mcp::register_tools(server);

    assert(server.has_tool("echo"));
    assert(server.has_tool("calculate"));
    assert(server.has_tool("get_time"));

    auto echo_result = server.call_tool(
        "echo",
        {{"message", "hello"}}
    );

    assert(!echo_result.is_error);
    assert(echo_result.content[0].text.value() == "hello");

    auto add_result = server.call_tool(
        "calculate",
        {
            {"operation", "add"},
            {"a", 10},
            {"b", 20}
        }
    );

    assert(!add_result.is_error);
    assert(add_result.content[0].text.value() == "30");

    auto divide_result = server.call_tool(
        "calculate",
        {
            {"operation", "divide"},
            {"a", 10},
            {"b", 0}
        }
    );

    assert(divide_result.is_error);

    auto time_result = server.call_tool(
        "get_time",
        mcp::Json::object()
    );

    assert(!time_result.content.empty());

    std::cout << "All tool tests passed.\n";
    return 0;
}