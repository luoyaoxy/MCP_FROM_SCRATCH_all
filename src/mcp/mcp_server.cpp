#include "mcp/mcp_server.h"

#include <stdexcept>
#include <utility>

namespace mcp {

McpServer::McpServer(
    std::string name,
    std::string version
) {
    server_info_.name = std::move(name);
    server_info_.version = std::move(version);

    capabilities_.tools = ToolsCapability{};
    capabilities_.resources = ResourcesCapability{};
    capabilities_.prompts = PromptsCapability{};
}

InitializeResult McpServer::initialize_result() const {
    InitializeResult result;
    result.protocol_version = LatestProtocolVersion;
    result.capabilities = capabilities_;
    result.server_info = server_info_;
    return result;
}

void McpServer::set_capabilities(
    const ServerCapabilities& capabilities
) {
    capabilities_ = capabilities;
}


void McpServer::register_tool(const Tool& tool,ToolHandler handler) {
    if (tool.name.empty()) {
        throw std::invalid_argument("Tool name cannot be empty");
    }

    if (!handler) {
        throw std::invalid_argument("Tool handler cannot be empty");
    }

    std::lock_guard<std::mutex> lock(tools_mutex_);

    if (tools_.count(tool.name) > 0) {
        throw std::runtime_error("Tool already registered: " + tool.name);
    }

    tools_[tool.name] = tool;
    tool_handlers_[tool.name] = std::move(handler);
}


bool McpServer::has_tool(const std::string& name) const {
    std::lock_guard<std::mutex> lock(tools_mutex_);
    return tools_.count(name) > 0;
}

std::vector<Tool> McpServer::list_tools() const {
    std::lock_guard<std::mutex> lock(tools_mutex_);

    std::vector<Tool> result;
    result.reserve(tools_.size());

    for (const auto& pair : tools_) {
        result.push_back(pair.second);
    }

    return result;
}

ToolResult McpServer::call_tool(const std::string& name, const Json& arguments) const {
    ToolHandler handler;
    {
        std::lock_guard<std::mutex> lock(tools_mutex_);
        
        auto iterator = tool_handlers_.find(name);
        if (iterator == tool_handlers_.end()) {
            throw std::runtime_error("Tool not found: " + name);
        }

        handler = iterator->second;
    }

    return handler(arguments);
}
void McpServer::register_resource(const Resource& resource, ResourceProvider provider) {
    if (resource.uri.empty()) {
        throw std::invalid_argument("Resource uri cannot be empty");
    }

    if (!provider) {
        throw std::invalid_argument("Resource provider cannot be empty");
    }

    std::lock_guard<std::mutex> lock(resources_mutex_);

    if (resources_.count(resource.uri) > 0) {
        throw std::runtime_error("Resource already registered: " + resource.uri);
    }

    resources_[resource.uri] = resource;
    resource_providers_[resource.uri] = std::move(provider);
}

bool McpServer::has_resource(const std::string& uri) const {
    std::lock_guard<std::mutex> lock(resources_mutex_);
    return resources_.count(uri) > 0;
}

std::vector<Resource> McpServer::list_resources() const {
    std::lock_guard<std::mutex> lock(resources_mutex_);

    std::vector<Resource> result;
    result.reserve(resources_.size());

    for (const auto& pair : resources_) {
        result.push_back(pair.second);
    }

    return result;
}


ResourceContent McpServer::read_resource(const std::string& uri) const {
    ResourceProvider provider;
    {
        std::lock_guard<std::mutex> lock(resources_mutex_);

        auto iterator = resource_providers_.find(uri);
        if (iterator == resource_providers_.end()) {
            throw std::runtime_error("Resource not found: " + uri);
        }

        provider = iterator->second;
    }

    return provider(uri);
}

void McpServer::register_prompt(const Prompt& prompt, PromptGenerator generator) {
    if (prompt.name.empty()) {
        throw std::invalid_argument("Prompt name cannot be empty");
    }

    if (!generator) {
        throw std::invalid_argument("Prompt generator cannot be empty");
    }

    std::lock_guard<std::mutex> lock(prompts_mutex_);

    if (prompts_.count(prompt.name) > 0) {
        throw std::runtime_error("Prompt already registered: " + prompt.name);
    }

    prompts_[prompt.name] = prompt;
    prompt_generators_[prompt.name] = std::move(generator);
}

bool McpServer::has_prompt(const std::string& name) const {
    std::lock_guard<std::mutex> lock(prompts_mutex_);
    return prompts_.count(name) > 0;
}

std::vector<Prompt> McpServer::list_prompts() const {
    std::lock_guard<std::mutex> lock(prompts_mutex_);

    std::vector<Prompt> result;
    result.reserve(prompts_.size());

    for (const auto& pair : prompts_) {
        result.push_back(pair.second);
    }

    return result;
}

std::vector<PromptMessage> McpServer::get_prompt(const std::string& name, const Json& arguments) const {
    PromptGenerator generator;
    {
        std::lock_guard<std::mutex> lock(prompts_mutex_);

        auto iterator = prompt_generators_.find(name);
        if (iterator == prompt_generators_.end()) {
            throw std::runtime_error("Prompt not found: " + name);
        }

        generator = iterator->second;
    }

    return generator(arguments);
}
}