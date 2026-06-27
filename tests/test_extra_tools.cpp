#include "capabilities/capabilities.h"
#include "mcp/mcp_server.h"

#include <cassert>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

int main() {
    mcp::McpServer server;
    mcp::register_tools(server);

    assert(server.has_tool("get_weather"));
    assert(server.has_tool("write_file"));

    // 测试 get_weather。
    mcp::ToolResult weather_result =
        server.call_tool(
            "get_weather",
            mcp::Json{{"city", "Guangzhou"}}
        );

    assert(!weather_result.is_error);

    mcp::Json weather_json = weather_result;

    const std::string weather_text =
        weather_json.at("content")
                    .at(0)
                    .at("text")
                    .get<std::string>();

    assert(
        weather_text.find("Guangzhou") !=
        std::string::npos
    );

    // 测试 write_file。
    const auto timestamp =
        std::chrono::system_clock::now()
            .time_since_epoch()
            .count();

    const std::filesystem::path test_path =
        std::filesystem::temp_directory_path() /
        ("mcp_write_file_" +
         std::to_string(timestamp) +
         ".txt");

    const std::string expected_content =
        "Hello from MCP write_file tool.";

    mcp::ToolResult write_result =
        server.call_tool(
            "write_file",
            mcp::Json{
                {"path", test_path.string()},
                {"content", expected_content}
            }
        );

    assert(!write_result.is_error);
    assert(std::filesystem::exists(test_path));

    std::ifstream input(test_path);
    std::ostringstream buffer;
    buffer << input.rdbuf();

    assert(buffer.str() == expected_content);

    std::filesystem::remove(test_path);

    std::cout << "Extra tools tests passed\n";
    return 0;
}