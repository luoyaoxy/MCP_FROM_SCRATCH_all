#pragma once

#include "mcp/types.h"

#include <memory>
#include <string>
#include <vector>

namespace mcp {

class OllamaClient {
public:
    OllamaClient(
        std::string host,
        int port,
        std::string model
    );

    ~OllamaClient();

    Json chat(
        const Json& messages,
        const Json& tools = Json::array()
    );

private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

Json make_ollama_tools(
    const std::vector<Tool>& tools
);

std::string tool_result_to_text(
    const ToolResult& result
);

} // namespace mcp