#include "mcp/mcp_methods.h"

#include <string>

namespace mcp {
namespace {
Json tool_to_json(const Tool& tool) {
    Json input_schema = {
        {"type", tool.input_schema.type},
        {"properties", tool.input_schema.properties}
    };

    if (!tool.input_schema.required.empty()) {
        input_schema["required"] = tool.input_schema.required;
    }

    return {
        {"name", tool.name},
        {"description", tool.description},
        {"inputSchema", input_schema}
    };
}

Json content_item_to_json(const ContentItem& item) {
    Json result = {
        {"type", item.type}
    };

    if (item.text.has_value()) {
        result["text"] = item.text.value();
    }

    return result;
}

Json tool_result_to_json(const ToolResult& tool_result) {
    Json content = Json::array();

    for (const auto& item : tool_result.content) {
        content.push_back(content_item_to_json(item));
    }

    Json result = {
        {"content", content}
    };

    if (tool_result.is_error) {
        result["isError"] = true;
    }

    return result;
}

Json resource_to_json(const Resource& resource) {
    Json result = {
        {"uri", resource.uri},
        {"name", resource.name}
    };

    if (resource.description.has_value()) {
        result["description"] = resource.description.value();
    }

    if (resource.mime_type.has_value()) {
        result["mimeType"] = resource.mime_type.value();
    }

    return result;
}

Json resource_content_to_json(const ResourceContent& content) {
    Json result = {
        {"uri", content.uri},
        {"text", content.text}
    };

    if (content.mime_type.has_value()) {
        result["mimeType"] = content.mime_type.value();
    }

    return result;
}

Json prompt_argument_to_json(const PromptArgument& argument) {
    Json result = {
        {"name", argument.name},
        {"required", argument.required}
    };

    if (argument.description.has_value()) {
        result["description"] = argument.description.value();
    }

    return result;
}

Json prompt_to_json(const Prompt& prompt) {
    Json result = {
        {"name", prompt.name}
    };

    if (prompt.description.has_value()) {
        result["description"] = prompt.description.value();
    }

    Json arguments = Json::array();

    for (const auto& argument : prompt.arguments) {
        arguments.push_back(prompt_argument_to_json(argument));
    }

    if (!arguments.empty()) {
        result["arguments"] = arguments;
    }

    return result;
}

Json prompt_message_to_json(const PromptMessage& message) {
    std::string role =
        message.role == Role::User ? "user" : "assistant";

    return {
        {"role", role},
        {"content", message.content}
    };
}

}// namespace

void register_mcp_methods(JsonRpcDispatcher& dispatcher, McpServer& server) {
    dispatcher.registerHandler(
        "initialize", [](const Json&) -> Json {
            return {
                {"protocolVersion", "2024-11-05"},
                {"capabilities", {
                    {"tools", {
                        {"listChanged", false}
                    }},

                    {"resources", {
                        {"subscribe", false},
                        {"listChanged", false}
                    }},

                    {"prompts", {
                        {"listChanged", false}
                    }}
                }},

                {"serverInfo", {
                    {"name", "mcp-from-scratch"},
                    {"version", "1.0.0"}
                }}
            };
        }
    );


    dispatcher.registerHandler(  // 向 Dispatcher 注册 tools/list 方法
        "tools/list",  // method 名称是 tools/list，用来列出所有工具
        [&server](const Json&) -> Json {  // handler 捕获 server；不使用输入参数；返回 Json
            Json tools = Json::array();  // 创建一个 Json 数组，用来保存所有 tool 的 Json 结果

            for (const auto& tool : server.list_tools()) {  // 遍历 McpServer 中已经注册的所有 Tool
                tools.push_back(tool_to_json(tool));  // 把每个 Tool 转成 Json 后放入 tools 数组
            }  // tool 遍历结束

            return {  // 返回 tools/list 的结果
                {"tools", tools}  // 返回字段 tools，值是工具数组
            };  // 返回 Json 结束
        }  // tools/list handler 结束
    );  // tools/list 注册结束

    dispatcher.registerHandler(
        "tools/call",
        [&server](const Json& params) -> Json {
            std::string name = params.at("name").get<std::string>();

            Json arguments = params.value("arguments", Json::object());

            ToolResult result = server.call_tool(name, arguments);

            return tool_result_to_json(result);
        }
    );

    dispatcher.registerHandler(
        "resources/list",
        [&server](const Json&) -> Json {
            Json resources = Json::array();

            for (const auto& resource : server.list_resources()) {
                resources.push_back(resource_to_json(resource));
            }

            return {
                {"resources", resources}
            };
        }
    );

    dispatcher.registerHandler(
        "resources/read",
        [&server](const Json& params) -> Json {
            std::string uri = params.at("uri").get<std::string>();

            ResourceContent content = server.read_resource(uri);

            Json contents = Json::array();
            contents.push_back(resource_content_to_json(content));

            return {
                {"contents", contents}
            };
        }
    );

    dispatcher.registerHandler(
        "prompts/list",
        [&server](const Json&) -> Json {
            Json prompts = Json::array();

            for (const auto& prompt : server.list_prompts()) {
                prompts.push_back(prompt_to_json(prompt));
            }

            return {
                {"prompts", prompts}
            };
        }
    );

    dispatcher.registerHandler(
        "prompts/get",
        [&server](const Json& params) -> Json {
            std::string name = params.at("name").get<std::string>();

            Json arguments = params.value("arguments", Json::object());

            auto messages = server.get_prompt(name, arguments);

            Json message_array = Json::array();

            for (const auto& message : messages) {
                message_array.push_back(prompt_message_to_json(message));
            }

            return {
                {"messages", message_array}
            };
        }
    );
}
}