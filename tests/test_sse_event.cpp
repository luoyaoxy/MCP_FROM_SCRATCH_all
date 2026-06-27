#include "transport/sse_event.h"

#include <cassert>
#include <iostream>
#include <string>

int main() {
    mcp::Json data = {
        {"status", "running"},
        {"type", "server_status"}
    };

    const std::string event =
        mcp::format_sse_event(
            "server_status",
            data,
            "42"
        );

    assert(
        event.find("id: 42\n") !=
        std::string::npos
    );

    assert(
        event.find("event: server_status\n") !=
        std::string::npos
    );

    assert(
        event.find("data: ") !=
        std::string::npos
    );

    assert(
        event.size() >= 2 &&
        event.substr(event.size() - 2) == "\n\n"
    );

    std::cout << "SSE event tests passed\n";
    return 0;
}