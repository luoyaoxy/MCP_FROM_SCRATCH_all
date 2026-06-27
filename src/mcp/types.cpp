#include "mcp/types.h"

#include <stdexcept>

namespace mcp {

std::string role_to_string(Role role) {
    if (role == Role::User) {
        return "user";
    }

    return "assistant";
}

Role role_from_string(const std::string& role) {
    if (role == "user") {
        return Role::User;
    }

    if (role == "assistant") {
        return Role::Assistant;
    }

    throw std::invalid_argument("Unknown role: " + role);
}

void to_json(Json& j, const ToolInputSchema& schema) {
    j = {
        {"type", schema.type},
        {"properties", schema.properties}
    };

    if (!schema.required.empty()) {
        j["required"] = schema.required;
    }
}

void from_json(const Json& j, ToolInputSchema& schema) {
    schema.type = j.value("type", "object");
    schema.properties = j.value("properties", Json::object());

    if (j.contains("required")) {
        schema.required = j.at("required").get<std::vector<std::string>>();
    } else {
        schema.required.clear();
    }
}

void to_json(Json& j, const Tool& tool) {
    j = {
        {"name", tool.name},
        {"description", tool.description},
        {"inputSchema", tool.input_schema}
    };
}

void from_json(const Json& j, Tool& tool) {
    tool.name = j.at("name").get<std::string>();
    tool.description = j.value("description", "");

    if (j.contains("inputSchema")) {
        tool.input_schema = j.at("inputSchema").get<ToolInputSchema>();
    } else {
        tool.input_schema = ToolInputSchema{};
    }
}

void to_json(Json& j, const ContentItem& item) {
    j = {
        {"type", item.type}
    };

    if (item.text.has_value()) {
        j["text"] = item.text.value();
    }
}

void from_json(const Json& j, ContentItem& item) {
    item.type = j.value("type", "text");

    if (j.contains("text")) {
        item.text = j.at("text").get<std::string>();
    } else {
        item.text.reset();
    }
}

void to_json(Json& j, const ToolResult& result) {
    j = {
        {"content", result.content}
    };

    if (result.is_error) {
        j["isError"] = true;
    }
}

void from_json(const Json& j, ToolResult& result) {
    result.content.clear();

    if (j.contains("content")) {
        result.content = j.at("content").get<std::vector<ContentItem>>();
    }

    result.is_error = j.value("isError", false);
}

void to_json(Json& j, const Resource& resource) {
    j = {
        {"uri", resource.uri},
        {"name", resource.name}
    };

    if (resource.description.has_value()) {
        j["description"] = resource.description.value();
    }

    if (resource.mime_type.has_value()) {
        j["mimeType"] = resource.mime_type.value();
    }
}

void from_json(const Json& j, Resource& resource) {
    resource.uri = j.at("uri").get<std::string>();
    resource.name = j.at("name").get<std::string>();

    if (j.contains("description")) {
        resource.description = j.at("description").get<std::string>();
    } else {
        resource.description.reset();
    }

    if (j.contains("mimeType")) {
        resource.mime_type = j.at("mimeType").get<std::string>();
    } else {
        resource.mime_type.reset();
    }
}

void to_json(Json& j, const ResourceContent& content) {
    j = {
        {"uri", content.uri},
        {"text", content.text}
    };

    if (content.mime_type.has_value()) {
        j["mimeType"] = content.mime_type.value();
    }
}

void from_json(const Json& j, ResourceContent& content) {
    content.uri = j.at("uri").get<std::string>();
    content.text = j.value("text", "");

    if (j.contains("mimeType")) {
        content.mime_type = j.at("mimeType").get<std::string>();
    } else {
        content.mime_type.reset();
    }
}

void to_json(Json& j, const PromptArgument& argument) {
    j = {
        {"name", argument.name},
        {"required", argument.required}
    };

    if (argument.description.has_value()) {
        j["description"] = argument.description.value();
    }
}

void from_json(const Json& j, PromptArgument& argument) {
    argument.name = j.at("name").get<std::string>();
    argument.required = j.value("required", false);

    if (j.contains("description")) {
        argument.description = j.at("description").get<std::string>();
    } else {
        argument.description.reset();
    }
}

void to_json(Json& j, const Prompt& prompt) {
    j = {
        {"name", prompt.name}
    };

    if (prompt.description.has_value()) {
        j["description"] = prompt.description.value();
    }

    if (!prompt.arguments.empty()) {
        j["arguments"] = prompt.arguments;
    }
}

void from_json(const Json& j, Prompt& prompt) {
    prompt.name = j.at("name").get<std::string>();

    if (j.contains("description")) {
        prompt.description = j.at("description").get<std::string>();
    } else {
        prompt.description.reset();
    }

    if (j.contains("arguments")) {
        prompt.arguments = j.at("arguments").get<std::vector<PromptArgument>>();
    } else {
        prompt.arguments.clear();
    }
}

void to_json(Json& j, const PromptMessage& message) {
    j = {
        {"role", role_to_string(message.role)},
        {"content", message.content}
    };
}

void from_json(const Json& j, PromptMessage& message) {
    message.role = role_from_string(j.at("role").get<std::string>());
    message.content = j.at("content");
}

void to_json(Json& j, const ToolsCapability& capability) {
    j = {
        {"listChanged", capability.list_changed}
    };
}

void from_json(const Json& j, ToolsCapability& capability) {
    capability.list_changed = j.value("listChanged", false);
}

void to_json(Json& j, const ResourcesCapability& capability) {
    j = {
        {"subscribe", capability.subscribe},
        {"listChanged", capability.list_changed}
    };
}

void from_json(const Json& j, ResourcesCapability& capability) {
    capability.subscribe = j.value("subscribe", false);
    capability.list_changed = j.value("listChanged", false);
}

void to_json(Json& j, const PromptsCapability& capability) {
    j = {
        {"listChanged", capability.list_changed}
    };
}

void from_json(const Json& j, PromptsCapability& capability) {
    capability.list_changed = j.value("listChanged", false);
}

void to_json(Json& j, const ServerCapabilities& capabilities) {
    j = Json::object();

    if (capabilities.tools.has_value()) {
        j["tools"] = capabilities.tools.value();
    }

    if (capabilities.resources.has_value()) {
        j["resources"] = capabilities.resources.value();
    }

    if (capabilities.prompts.has_value()) {
        j["prompts"] = capabilities.prompts.value();
    }
}

void from_json(const Json& j, ServerCapabilities& capabilities) {
    capabilities.tools.reset();
    capabilities.resources.reset();
    capabilities.prompts.reset();

    if (j.contains("tools")) {
        capabilities.tools = j.at("tools").get<ToolsCapability>();
    }

    if (j.contains("resources")) {
        capabilities.resources =
            j.at("resources").get<ResourcesCapability>();
    }

    if (j.contains("prompts")) {
        capabilities.prompts =
            j.at("prompts").get<PromptsCapability>();
    }
}

void to_json(Json& j, const ServerInfo& info) {
    j = {
        {"name", info.name},
        {"version", info.version}
    };
}

void from_json(const Json& j, ServerInfo& info) {
    info.name = j.at("name").get<std::string>();
    info.version = j.at("version").get<std::string>();
}

void to_json(Json& j, const InitializeResult& result) {
    j = {
        {"protocolVersion", result.protocol_version},
        {"capabilities", result.capabilities},
        {"serverInfo", result.server_info}
    };
}

void from_json(const Json& j, InitializeResult& result) {
    result.protocol_version =
        j.at("protocolVersion").get<std::string>();

    result.capabilities =
        j.at("capabilities").get<ServerCapabilities>();

    result.server_info =
        j.at("serverInfo").get<ServerInfo>();
}
} // namespace mcp