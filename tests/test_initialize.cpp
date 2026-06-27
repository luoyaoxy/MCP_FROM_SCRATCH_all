#include "mcp/mcp_server.h"

#include <cassert>
#include <iostream>

int main() {
    mcp::McpServer server(
        "test-server",
        "0.1.0"
    );

    auto result = server.initialize_result();

    assert(result.protocol_version == mcp::LatestProtocolVersion);
    assert(result.server_info.name == "test-server");
    assert(result.server_info.version == "0.1.0");

    assert(result.capabilities.tools.has_value());
    assert(result.capabilities.resources.has_value());
    assert(result.capabilities.prompts.has_value());

    mcp::Json result_json = result;

    assert(result_json["protocolVersion"] ==
           mcp::LatestProtocolVersion);
    assert(result_json["serverInfo"]["name"] == "test-server");
    assert(result_json["serverInfo"]["version"] == "0.1.0");
    assert(result_json["capabilities"].contains("tools"));
    assert(result_json["capabilities"].contains("resources"));
    assert(result_json["capabilities"].contains("prompts"));

    auto parsed =
        result_json.get<mcp::InitializeResult>();

    assert(parsed.protocol_version == mcp::LatestProtocolVersion);
    assert(parsed.server_info.name == "test-server");
    assert(parsed.capabilities.tools.has_value());

    mcp::ServerCapabilities capabilities;
    capabilities.tools = mcp::ToolsCapability{true};

    server.set_capabilities(capabilities);

    auto updated = server.initialize_result();

    assert(updated.capabilities.tools.has_value());
    assert(updated.capabilities.tools->list_changed);

    assert(!updated.capabilities.resources.has_value());
    assert(!updated.capabilities.prompts.has_value());

    std::cout << "All initialize tests passed.\n";
    return 0;
}