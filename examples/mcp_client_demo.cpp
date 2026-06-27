#include "client/mcp_client.h"

#include <iostream>

int main() {
    try {
        mcp::McpClient client(
            "127.0.0.1",
            8089
        );

        const auto initialize_result =
            client.initialize();

        std::cout
            << "Connected to: "
            << initialize_result.server_info.name
            << " "
            << initialize_result.server_info.version
            << "\n";

        const auto tools = client.list_tools();

        std::cout << "Tools:\n";

        for (const auto& tool : tools) {
            std::cout
                << "  - "
                << tool.name
                << ": "
                << tool.description
                << "\n";
        }

        const auto result = client.call_tool(
            "get_weather",
            mcp::Json{{"city", "Guangzhou"}}
        );

        for (const auto& content : result.content) {
            if (content.text.has_value()) {
                std::cout
                    << content.text.value()
                    << "\n";
            }
        }

        return 0;

    } catch (const std::exception& error) {
        std::cerr
            << "Client error: "
            << error.what()
            << "\n";

        return 1;
    }
}