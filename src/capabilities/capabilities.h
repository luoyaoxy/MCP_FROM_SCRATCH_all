#pragma once

#include "mcp/mcp_server.h"

namespace mcp {

void register_tools(McpServer& server);

void register_resources(McpServer& server);

void register_prompts(McpServer& server);

} // namespace mcp