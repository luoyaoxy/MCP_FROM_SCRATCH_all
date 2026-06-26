#include "capabilities/capabilities.h"

#include <cassert>
#include <iostream>

int main() {
    mcp::McpServer server;
    mcp::register_resources(server);

    assert(server.has_resource("system://info"));
    assert(server.has_resource("config://server"));
    assert(server.list_resources().size() == 2);

    auto system_info =
        server.read_resource("system://info");

    assert(system_info.uri == "system://info");
    assert(!system_info.text.empty());

    auto config =
        server.read_resource("config://server");

    mcp::Json config_json =
        mcp::Json::parse(config.text);

    assert(config_json["port"] == 8089);

    std::cout << "All resource tests passed.\n";
    return 0;
}