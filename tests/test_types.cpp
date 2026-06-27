#include "mcp/types.h"

#include <cassert>
#include <iostream>

int main() {
    mcp::Tool tool;
    tool.name = "echo";
    tool.description = "Echo message";
    tool.input_schema.properties = {
        {"message", {{"type", "string"}}}
    };
    tool.input_schema.required = {"message"};

    mcp::Json tool_json = tool;

    assert(tool_json["name"] == "echo");
    assert(tool_json["description"] == "Echo message");
    assert(tool_json.contains("inputSchema"));
    assert(tool_json["inputSchema"]["required"][0] == "message");

    mcp::Tool parsed_tool = tool_json.get<mcp::Tool>();

    assert(parsed_tool.name == "echo");
    assert(parsed_tool.description == "Echo message");
    assert(parsed_tool.input_schema.required.size() == 1);

    mcp::ToolResult result;
    result.content.push_back({"text", "hello"});
    result.is_error = true;

    mcp::Json result_json = result;

    assert(result_json["content"][0]["text"] == "hello");
    assert(result_json["isError"] == true);

    mcp::ToolResult parsed_result =
        result_json.get<mcp::ToolResult>();

    assert(parsed_result.is_error);
    assert(parsed_result.content[0].text.value() == "hello");

    mcp::Resource resource;
    resource.uri = "system://info";
    resource.name = "System Info";
    resource.description = "Basic system information";
    resource.mime_type = "text/plain";

    mcp::Json resource_json = resource;

    assert(resource_json["uri"] == "system://info");
    assert(resource_json["mimeType"] == "text/plain");

    mcp::Resource parsed_resource =
        resource_json.get<mcp::Resource>();

    assert(parsed_resource.uri == "system://info");
    assert(parsed_resource.mime_type.value() == "text/plain");

    mcp::ResourceContent content;
    content.uri = "config://server";
    content.mime_type = "application/json";
    content.text = R"({"port":8089})";

    mcp::Json content_json = content;

    assert(content_json["uri"] == "config://server");
    assert(content_json["mimeType"] == "application/json");

    mcp::ResourceContent parsed_content =
        content_json.get<mcp::ResourceContent>();

    assert(parsed_content.text == R"({"port":8089})");

    mcp::Prompt prompt;
    prompt.name = "code_review";
    prompt.description = "Generate code review prompt";
    prompt.arguments.push_back({"code", "Source code", true});
    prompt.arguments.push_back({"language", "Programming language", true});

    mcp::Json prompt_json = prompt;

    assert(prompt_json["name"] == "code_review");
    assert(prompt_json["arguments"].size() == 2);

    mcp::Prompt parsed_prompt =
        prompt_json.get<mcp::Prompt>();

    assert(parsed_prompt.name == "code_review");
    assert(parsed_prompt.arguments.size() == 2);

    mcp::PromptMessage message;
    message.role = mcp::Role::User;
    message.content = {
        {"type", "text"},
        {"text", "Please review this code"}
    };

    mcp::Json message_json = message;

    assert(message_json["role"] == "user");
    assert(message_json["content"]["text"] == "Please review this code");

    mcp::PromptMessage parsed_message =
        message_json.get<mcp::PromptMessage>();

    assert(parsed_message.role == mcp::Role::User);
    assert(parsed_message.content["type"] == "text");

    std::cout << "All type serialization tests passed.\n";
    return 0;
}