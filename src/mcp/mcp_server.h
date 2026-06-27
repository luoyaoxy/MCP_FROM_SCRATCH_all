#pragma once

#include "mcp/types.h"

#include <functional>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace mcp {

class McpServer {
public:
    using ToolHandler =
        std::function<ToolResult(const Json&)>;

    using ResourceProvider =
        std::function<ResourceContent(const std::string&)>;

    using PromptGenerator =
        std::function<std::vector<PromptMessage>(const Json&)>;

    // 创建服务器时设置服务器名称和版本。
    McpServer(
        std::string name = "mcp-from-scratch",
        std::string version = "1.0.0"
    );

    // 获取 initialize 方法需要返回的信息。
    InitializeResult initialize_result() const;

    // 设置服务器对外声明的能力。
    void set_capabilities(
        const ServerCapabilities& capabilities
    );

    void register_tool(
        const Tool& tool,
        ToolHandler handler
    );

    bool has_tool(const std::string& name) const;

    std::vector<Tool> list_tools() const;

    ToolResult call_tool(
        const std::string& name,
        const Json& arguments
    ) const;

    void register_resource(
        const Resource& resource,
        ResourceProvider provider
    );

    bool has_resource(const std::string& uri) const;

    std::vector<Resource> list_resources() const;

    ResourceContent read_resource(
        const std::string& uri
    ) const;

    void register_prompt(
        const Prompt& prompt,
        PromptGenerator generator
    );

    bool has_prompt(const std::string& name) const;

    std::vector<Prompt> list_prompts() const;

    std::vector<PromptMessage> get_prompt(
        const std::string& name,
        const Json& arguments
    ) const;

private:
    // initialize 响应使用的服务器信息和能力信息。
    ServerInfo server_info_;
    ServerCapabilities capabilities_;

    std::unordered_map<std::string, Tool> tools_;
    std::unordered_map<std::string, ToolHandler> tool_handlers_;
    mutable std::mutex tools_mutex_;

    std::unordered_map<std::string, Resource> resources_;
    std::unordered_map<std::string, ResourceProvider>
        resource_providers_;
    mutable std::mutex resources_mutex_;

    std::unordered_map<std::string, Prompt> prompts_;
    std::unordered_map<std::string, PromptGenerator>
        prompt_generators_;
    mutable std::mutex prompts_mutex_;
};

} // namespace mcp