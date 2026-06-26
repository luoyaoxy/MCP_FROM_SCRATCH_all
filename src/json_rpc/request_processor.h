#pragma once

#include "json_rpc/dispatcher.h"
#include "json_rpc/jsonrpc_types.h"

#include <optional>
#include <string>

namespace mcp {
class RequestProcessor {
public:
    explicit RequestProcessor(JsonRpcDispatcher& dispatcher);

    std::optional<Json> process(const Json& request_json) const;

    std::optional<Json> process_string(const std::string& request_text) const;

private:
    JsonRpcDispatcher& dispatcher_;

    JsonRpcRequest parse_request(const Json& request_json) const;

    Json make_success_response(const Json& id, const Json& result) const;

    Json make_error_response(
        const Json& id,
        int code,
        const std::string& message
    ) const;
};
}