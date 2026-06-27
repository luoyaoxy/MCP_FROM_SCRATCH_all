#include "ai/ollama_client.h"
#include "client/mcp_client.h"

#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    const std::string model =
        argc >= 2 ? argv[1] : "qwen3:4b";

    try {
        mcp::McpClient mcp_client(
            "127.0.0.1",
            8089
        );

        mcp::OllamaClient ollama(
            "127.0.0.1",
            11434,
            model
        );

        const auto initialization =
            mcp_client.initialize();

        const auto mcp_tools =
            mcp_client.list_tools();

        const mcp::Json ollama_tools =
            mcp::make_ollama_tools(mcp_tools);

        std::cout
            << "Connected to MCP Server: "
            << initialization.server_info.name
            << "\nModel: "
            << model
            << "\nType exit to quit.\n\n";

        mcp::Json messages = mcp::Json::array({
            {
                {"role", "system"},
                {
                    "content",
                    "You are a helpful assistant. "
                    "Use the provided tools when needed."
                }
            }
        });

        std::string user_input;

        while (true) {
            std::cout << "User: ";
            std::getline(std::cin, user_input);

            if (!std::cin ||
                user_input == "exit" ||
                user_input == "quit") {
                break;
            }

            if (user_input.empty()) {
                continue;
            }

            messages.push_back({
                {"role", "user"},
                {"content", user_input}
            });

            bool answered = false;

            // 最多进行 8 轮，防止模型无限调用工具。
            for (int round = 0; round < 8; ++round) {
                mcp::Json response =
                    ollama.chat(
                        messages,
                        ollama_tools
                    );

                mcp::Json assistant_message =
                    response.at("message");

                messages.push_back(
                    assistant_message
                );

                if (!assistant_message.contains(
                        "tool_calls") ||
                    !assistant_message.at(
                        "tool_calls").is_array() ||
                    assistant_message.at(
                        "tool_calls").empty()) {

                    std::cout
                        << "Assistant: "
                        << assistant_message.value(
                            "content",
                            ""
                        )
                        << "\n\n";

                    answered = true;
                    break;
                }

                for (const auto& tool_call :
                     assistant_message.at(
                         "tool_calls")) {
                    const mcp::Json function =
                        tool_call.at("function");

                    const std::string tool_name =
                        function.value("name", "");

                    mcp::Json arguments =
                        function.value(
                            "arguments",
                            mcp::Json::object()
                        );

                    if (!arguments.is_object()) {
                        arguments =
                            mcp::Json::object();
                    }

                    std::cout
                        << "Calling tool: "
                        << tool_name
                        << " "
                        << arguments.dump()
                        << "\n";

                    std::string tool_output;

                    try {
                        const mcp::ToolResult result =
                            mcp_client.call_tool(
                                tool_name,
                                arguments
                            );

                        tool_output =
                            mcp::tool_result_to_text(
                                result
                            );

                    } catch (
                        const std::exception& error) {
                        tool_output =
                            std::string("Tool error: ") +
                            error.what();
                    }

                    std::cout
                        << "Tool result: "
                        << tool_output
                        << "\n";

                    messages.push_back({
                        {"role", "tool"},
                        {"tool_name", tool_name},
                        {"content", tool_output}
                    });
                }
            }

            if (!answered) {
                std::cout
                    << "Assistant stopped after "
                    << "reaching the tool-call limit.\n\n";
            }
        }

        return 0;

    } catch (const std::exception& error) {
        std::cerr
            << "Ollama MCP Demo error: "
            << error.what()
            << "\n";

        return 1;
    }
}