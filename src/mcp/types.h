#pragma once

#include <nlohmann/json.hpp>
#include <optional>
#include <string>
#include <vector>

namespace mcp {
using Json = nlohmann::json;

enum class Role {
    User,
    Assistant
};

struct ToolInputSchema {
    std::string type = "object";
    
    Json properties = Json::object();

    std::vector<std::string> required;
};

struct Tool {
    std::string name;

    std::string description;

    ToolInputSchema input_schema;
};

struct ContentItem {
    std::string type = "text";

    std::optional<std::string> text;
};

struct ToolResult {
    std::vector<ContentItem> content;

    bool is_error = false;
};

struct Resource {
    std::string uri;

    std::string name;

    std::optional<std::string> description;

    std::optional<std::string> mime_type;
};

struct ResourceContent {
    std::string uri;

    std::optional<std::string> mime_type;

    std::string text;
};

struct PromptArgument {
    std::string name;

    std::optional<std::string> description;

    bool required = false;
};

struct Prompt {
    std::string name;
    
    std::optional<std::string> description;

    std::vector<PromptArgument> arguments;
};

struct PromptMessage {
    Role role = Role::User;

    Json content;
};

std::string role_to_string(Role role);
Role role_from_string(const std::string& role);

void to_json(Json& j, const ToolInputSchema& schema);
void from_json(const Json& j, ToolInputSchema& schema);

void to_json(Json& j, const Tool& tool);
void from_json(const Json& j, Tool& tool);

void to_json(Json& j, const ContentItem& item);
void from_json(const Json& j, ContentItem& item);

void to_json(Json& j, const ToolResult& result);
void from_json(const Json& j, ToolResult& result);

void to_json(Json& j, const Resource& resource);
void from_json(const Json& j, Resource& resource);

void to_json(Json& j, const ResourceContent& content);
void from_json(const Json& j, ResourceContent& content);

void to_json(Json& j, const PromptArgument& argument);
void from_json(const Json& j, PromptArgument& argument);

void to_json(Json& j, const Prompt& prompt);
void from_json(const Json& j, Prompt& prompt);

void to_json(Json& j, const PromptMessage& message);
void from_json(const Json& j, PromptMessage& message);

constexpr const char* LatestProtocolVersion = "2024-11-05";

struct ToolsCapability {
    bool list_changed = false;
};

struct ResourcesCapability {
    bool subscribe = false;
    bool list_changed = false;
};

struct PromptsCapability {
    bool list_changed = false;
};

struct ServerCapabilities {
    std::optional<ToolsCapability> tools;
    std::optional<ResourcesCapability> resources;
    std::optional<PromptsCapability> prompts;
};

struct ServerInfo {
    std::string name;
    std::string version;
};

struct InitializeResult {
    std::string protocol_version;
    ServerCapabilities capabilities;
    ServerInfo server_info;
};

void to_json(Json& j, const ToolsCapability& capability);
void from_json(const Json& j, ToolsCapability& capability);

void to_json(Json& j, const ResourcesCapability& capability);
void from_json(const Json& j, ResourcesCapability& capability);

void to_json(Json& j, const PromptsCapability& capability);
void from_json(const Json& j, PromptsCapability& capability);

void to_json(Json& j, const ServerCapabilities& capabilities);
void from_json(const Json& j, ServerCapabilities& capabilities);

void to_json(Json& j, const ServerInfo& info);
void from_json(const Json& j, ServerInfo& info);

void to_json(Json& j, const InitializeResult& result);
void from_json(const Json& j, InitializeResult& result);

}