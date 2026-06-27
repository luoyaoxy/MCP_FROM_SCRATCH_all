#pragma once

#include "mcp/types.h"

#include <optional>
#include <string>

namespace mcp {

std::string format_sse_event(
    const std::string& event_name,
    const Json& data,
    const std::optional<std::string>& id = std::nullopt
);

} // namespace mcp