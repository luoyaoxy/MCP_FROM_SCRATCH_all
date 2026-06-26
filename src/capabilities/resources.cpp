#include "capabilities/capabilities.h"

namespace mcp {

void register_resources(McpServer& server) {

    Resource system_info;
    system_info.uri = "system://info";
    system_info.name = "System Information";
    system_info.description = "Basic MCP Server information";
    system_info.mime_type = "text/plain";

    server.register_resource(
        system_info,
        [](const std::string& uri) -> ResourceContent {
            ResourceContent content;
            content.uri = uri;
            content.mime_type = "text/plain";
            content.text = 
                "MCP Server\n"
                "Status: running\n"
                "Implementation: C++";

            return content;
        }
    );

    Resource server_config;
    server_config.uri = "config://server";
    server_config.name = "Server Configuration";
    server_config.description = "Current server configuration";
    server_config.mime_type = "application/json";

    server.register_resource(
        server_config,
        [](const std::string& uri) -> ResourceContent {
            Json config = {
                {"name", "mcp-from-scratch"},
                {"version","1.0.0"},
                {"port", 8089}           
            };

            ResourceContent content;
            content.uri = uri;
            content.mime_type = "application/json";
            content.text = config.dump(2);

            return content;
        }
    );
}
}