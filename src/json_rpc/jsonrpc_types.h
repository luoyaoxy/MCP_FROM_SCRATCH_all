#pragma once

#include <nlohmann/json.hpp>
#include <optional>
#include <string>

namespace mcp {
using Json = nlohmann::json;

namespace jsonrpc_error_code {
    constexpr int ParseError = -32700;
    constexpr int InvalidRequest = -32600;
    constexpr int MethodNotFound = -32601;
    constexpr int InvalidParams = -32602;
    constexpr int InternalError = -32603;
}

struct JsonRpcError {
    int code = 0;
    std::string message;
    std::optional<Json> data;
};

struct JsonRpcRequest {
    std::string jsonrpc = "2.0";
    std::optional<Json> id;
    std::string method;
    std::optional<Json> params;

    bool is_notification() const {
        return !id.has_value();
    }
};

struct JsonRpcResponse {
    std::string jsonrpc = "2.0";
    Json id = nullptr;
    std::optional<Json> result;
    std::optional<JsonRpcError> error;
};
}