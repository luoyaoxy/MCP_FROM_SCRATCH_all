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

}