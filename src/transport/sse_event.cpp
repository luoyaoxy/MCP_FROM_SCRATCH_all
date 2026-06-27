#include "transport/sse_event.h"

#include <sstream>

namespace mcp {

std::string format_sse_event(
    const std::string& event_name,
    const Json& data,
    const std::optional<std::string>& id
) {
    std::ostringstream output;

    if (id.has_value()) {
        output << "id: " << id.value() << "\n";
    }

    if (!event_name.empty()) {
        output << "event: " << event_name << "\n";
    }

    output << "data: " << data.dump() << "\n\n";

    return output.str();
}

} // namespace mcp