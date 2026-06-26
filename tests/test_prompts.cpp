#include "capabilities/capabilities.h"

#include <cassert>
#include <iostream>

int main() {
    mcp::McpServer server;
    mcp::register_prompts(server);

    assert(server.has_prompt("code_review"));
    assert(server.list_prompts().size() == 1);

    auto messages = server.get_prompt(
        "code_review",
        {
            {"language", "C++"},
            {"code", "int main() { return 0; }"}
        }
    );

    assert(messages.size() == 1);
    assert(messages[0].role == mcp::Role::User);
    assert(messages[0].content.contains("text"));

    std::cout << "All prompt tests passed.\n";
    return 0;
}