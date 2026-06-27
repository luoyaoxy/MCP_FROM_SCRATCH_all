#include "ai/ollama_client.h"

#include <cassert>
#include <iostream>

int main() {
    mcp::Tool tool;
    tool.name = "get_weather";
    tool.description = "Get weather";
    tool.input_schema.properties = {
        {"city", {{"type", "string"}}}
    };
    tool.input_schema.required = {"city"};

    mcp::Json tools =
        mcp::make_ollama_tools({tool});

    assert(tools.is_array());
    assert(tools.size() == 1);

    const mcp::Json& function =
        tools.at(0).at("function");

    assert(function.at("name") == "get_weather");
    assert(
        function.at("parameters")
                .at("required")
                .at(0) == "city"
    );

    mcp::ContentItem item;
    item.text = "Weather is sunny";

    mcp::ToolResult result;
    result.content.push_back(item);

    assert(
        mcp::tool_result_to_text(result) ==
        "Weather is sunny"
    );

    std::cout
        << "Ollama bridge tests passed\n";

    return 0;
}