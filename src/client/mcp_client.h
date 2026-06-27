#pragma once

#include "mcp/types.h"

#include <memory>
#include <string>
#include <vector>

namespace mcp {

class McpClient {
public:
    McpClient(std::string host, int port);
    ~McpClient();

    McpClient(const McpClient&) = delete;
    McpClient& operator=(const McpClient&) = delete;

    InitializeResult initialize();

    std::vector<Tool> list_tools();

    ToolResult call_tool(
        const std::string& name,
        const Json& arguments
    );

    bool initialized() const;
    std::string last_error() const;

private:
    class Impl;

    Json send_request(
        const std::string& method,
        const Json& params
    );

    void ensure_initialized() const;

    std::unique_ptr<Impl> impl_;
    int next_request_id_ = 1;
    bool initialized_ = false;
    std::string last_error_;
};

} // namespace mcp