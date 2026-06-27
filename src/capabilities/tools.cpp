#include "capabilities/capabilities.h"

#include <ctime>
#include <sstream>
#include <string>

#include <fstream>

#include <stdexcept>

namespace mcp {
    void register_tools(McpServer& server) {

        Tool echo_tool;
        echo_tool.name = "echo";
        echo_tool.description = "Echo the input message";

        echo_tool.input_schema.properties = {
            {"message", {
                {"type", "string"},
                {"description", "Message to echo"}
            }}
        };

        echo_tool.input_schema.required = {"message"};

        server.register_tool(
            echo_tool, 
            [] (const Json& arguments)->ToolResult {//以后有人调用 echo 工具时，把 Json 参数传给我，我返回一个 ToolResult。
                std::string message = arguments.at("message").get<std::string>();//取出message中对应值，因为是Json，要转化为string

                ContentItem item;
                item.type = "text";
                item.text = message;

                ToolResult result;
                result.content.push_back(item);

                return result;
            }
        );

        Tool calculate_tool;
        calculate_tool.name = "calculate";
        calculate_tool.description = "Perform basic arithmetic operations";

        calculate_tool.input_schema.properties = {//使用的格式与格式里面的参数类型
            {"operation", {
                {"type", "string"},
                {"enum", Json::array({
                    "add",
                    "substract",
                    "multiply",
                    "divide"
                })}
            }},
            {"a", {{"type", "number"}}},
            {"b", {{"type", "number"}}}
        };

        calculate_tool.input_schema.required = {
            "operation",
            "a",
            "b"
        };

        server.register_tool(
            calculate_tool,
            [](const Json& arguments) -> ToolResult {
                std::string operation = arguments.at("operation").get<std::string>();

                double a = arguments.at("a").get<double>();
                double b = arguments.at("b").get<double>();

                ToolResult result;

                if (operation == "divide" && b == 0) {
                    ContentItem error_item;
                    error_item.type = "text";
                    error_item.text = "Division by zero";//error_item里面为啥又type和text两项，一个不行吗

                    result.is_error = true;
                    result.content.push_back(error_item);
                    return result;
                }

                double value = 0;

                if (operation == "add") {
                    value = a + b;
                } else if (operation == "subtract") {
                    value = a - b;
                } else if (operation == "multiply") {
                    value = a * b;
                } else if (operation == "divide") {
                    value = a / b;
                } else {
                    ContentItem error_item;
                    error_item.type = "text";
                    error_item.text = "Unknown operation: " + operation;

                    result.is_error = true;
                    result.content.push_back(error_item);
                    return result;
                }

                std::ostringstream output;//为什么
                output << value;

                ContentItem item;
                item.type = "text";
                item.text = output.str();//MCP 协议里 item.text 只能存 std::string，不能直接塞数字

                result.content.push_back(item);
                return result;
            }
        );

        Tool time_tool;
        time_tool.name = "get_time";
        time_tool.description = "Get the current system time";

        server.register_tool(
            time_tool,
            [](const Json&) -> ToolResult {
                std::time_t now = std::time(nullptr);//为什么
                std::tm* local_time = std::localtime(&now);

                char buffer[64] = {};

                if (local_time != nullptr) {
                    std::strftime(
                        buffer,
                        sizeof(buffer),
                        "%Y-%m-%d %H:%M:%S",
                        local_time
                    );
                }

                ContentItem item;
                item.type = "text";
                item.text = std::string(buffer);

                ToolResult result;
                result.content.push_back(item);

                return result;
            }
        );

    {// 新增get_weather
        Tool tool;
        tool.name = "get_weather";
        tool.description = "Get weather information for a city";

        tool.input_schema.type = "object";
        tool.input_schema.properties = {
            {
                "city",
                {
                    {"type", "string"},
                    {"description", "City name"}
                }
            }
        };
        tool.input_schema.required = {"city"};

        server.register_tool(
            tool,
            [](const Json& arguments) -> ToolResult {
                if (!arguments.contains("city") ||
                    !arguments.at("city").is_string()) {
                    throw std::invalid_argument(
                        "city must be a string"
                    );
                }

                const std::string city =
                    arguments.at("city").get<std::string>();

                std::time_t now = std::time(nullptr);
                char time_buffer[100];

                std::strftime(
                    time_buffer,
                    sizeof(time_buffer),
                    "%Y-%m-%d %H:%M:%S",
                    std::localtime(&now)
                );

                std::ostringstream weather;
                weather << "Weather Report for " << city << "\n";
                weather << "Time: " << time_buffer << "\n";
                weather << "Temperature: 22 C\n";
                weather << "Condition: Sunny\n";
                weather << "Humidity: 45%\n";
                weather << "Wind: 5 km/h NE\n";
                weather << "(Simulated weather data)";

                ContentItem item;
                item.type = "text";
                item.text = weather.str();

                ToolResult result;
                result.content.push_back(item);
                return result;
            }
        );
    }

    { // 新增write_file
        Tool tool;
        tool.name = "write_file";
        tool.description = "Write content to a file";

        tool.input_schema.type = "object";
        tool.input_schema.properties = {
            {
                "path",
                {
                    {"type", "string"},
                    {"description", "File path"}
                }
            },
            {
                "content",
                {
                    {"type", "string"},
                    {"description", "Content to write"}
                }
            }
        };
        tool.input_schema.required = {
            "path",
            "content"
        };

        server.register_tool(
            tool,
            [](const Json& arguments) -> ToolResult {
                if (!arguments.contains("path") ||
                    !arguments.at("path").is_string()) {
                    throw std::invalid_argument(
                        "path must be a string"
                    );
                }

                if (!arguments.contains("content") ||
                    !arguments.at("content").is_string()) {
                    throw std::invalid_argument(
                        "content must be a string"
                    );
                }

                const std::string path =
                    arguments.at("path").get<std::string>();

                const std::string content =
                    arguments.at("content").get<std::string>();

                ToolResult result;
                ContentItem item;
                item.type = "text";

                std::ofstream output(
                    path,
                    std::ios::out |
                    std::ios::binary |
                    std::ios::trunc
                );

                if (!output.is_open()) {
                    result.is_error = true;
                    item.text =
                        "Failed to open file: " + path;

                    result.content.push_back(item);
                    return result;
                }

                output << content;

                if (!output.good()) {
                    result.is_error = true;
                    item.text =
                        "Failed to write file: " + path;

                    result.content.push_back(item);
                    return result;
                }

                item.text =
                    "Successfully wrote to file: " + path;

                result.content.push_back(item);
                return result;
            }
        );
    }
    }
}
