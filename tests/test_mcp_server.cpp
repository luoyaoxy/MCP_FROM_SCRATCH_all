#include "mcp/mcp_server.h"

#include <cassert>
#include <iostream>
#include <stdexcept>

int main() {
    mcp::McpServer server;

    mcp::Tool echo_tool;
    echo_tool.name = "echo";
    echo_tool.description = "Echo message";

    server.register_tool(echo_tool, [](const mcp::Json& args) {
        mcp::ToolResult result;
        result.content.push_back({"text", args.at("message").get<std::string>()});
        return result;
    });

    assert(server.has_tool("echo"));
    assert(server.list_tools().size() == 1);

    auto echo_result = server.call_tool("echo", {{"message", "hello"}});
    assert(!echo_result.is_error);
    assert(echo_result.content[0].text.value() == "hello");

    mcp::Resource resource;
    resource.uri = "system://info";
    resource.name = "System Info";

    server.register_resource(resource, [](const std::string& uri) {
        mcp::ResourceContent content;
        content.uri = uri;
        content.text = "system information";
        return content;
    });

    assert(server.has_resource("system://info"));
    assert(server.read_resource("system://info").text == "system information");

    mcp::Prompt prompt;
    prompt.name = "code_review";
    prompt.description = "Generate code review prompt";

    server.register_prompt(prompt, [](const mcp::Json& args) {
        mcp::PromptMessage msg;
        msg.role = mcp::Role::User;
        msg.content = {
            {"type", "text"},
            {"text", "Review this code: " + args.at("code").get<std::string>()}
        };
        return std::vector<mcp::PromptMessage>{msg};
    });

    assert(server.has_prompt("code_review"));
    auto messages = server.get_prompt("code_review", {{"code", "int main() {}"}});
    assert(messages.size() == 1);
    assert(messages[0].content["text"].get<std::string>() == "Review this code: int main() {}");

    bool missing_tool_error = false;
    try {
        server.call_tool("missing", mcp::Json::object());
    } catch (const std::runtime_error&) {
        missing_tool_error = true;
    }

    assert(missing_tool_error);

    std::cout << "All McpServer tests passed.\n";
    return 0;
}