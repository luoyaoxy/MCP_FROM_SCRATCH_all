#include "json_rpc/request_processor.h" 

#include <stdexcept>

namespace mcp {

RequestProcessor::RequestProcessor(JsonRpcDispatcher& dispatcher) : dispatcher_(dispatcher) {}

std::optional<Json> RequestProcessor::process_string(const std::string& request_text) const {
    try {
        Json request_json = Json::parse(request_text);

        return process(request_json);
    } catch (const Json::parse_error& error) {
        return make_error_response(
            nullptr,
            jsonrpc_error_code::ParseError,
            std::string("Parse error: ") + error.what()
        );
    }
}

std::optional<Json> RequestProcessor::process(const Json& request_json) const {
    if (request_json.is_array()) {
        return make_error_response(
            nullptr,
            jsonrpc_error_code::InvalidRequest,
            "Invalid Request: batch requests are not supported yet"
        );
    }

    if (!request_json.is_object()) {
        return make_error_response(
            nullptr,
            jsonrpc_error_code::InvalidRequest,
            "Invalid Request: request must be an object"
        );
    }

    Json response_id = nullptr;

    if (request_json.contains("id")) {
        response_id = request_json["id"];
    }

    JsonRpcRequest request;

    try {
        request = parse_request(request_json);
    } catch (const std::invalid_argument& error) {
        return make_error_response(
            response_id,
            jsonrpc_error_code::InvalidRequest,
            error.what()
        );
    }

    Json params = request.params.value_or(Json::object());

    if (!dispatcher_.hasHandler(request.method)) {
        if (request.is_notification()) {
            return std::nullopt;
        }

        return make_error_response(
            request.id.value(),
            jsonrpc_error_code::MethodNotFound,
            "Method not found: " + request.method
        );
    }

    try {
        Json result = dispatcher_.call(request.method, params);

        if (request.is_notification()) {
            return std::nullopt;
        }

        return make_success_response(request.id.value(), result);

    } catch (const std::invalid_argument& error) {
        if (request.is_notification()) {
            return std::nullopt;
        }

        return make_error_response(
            request.id.value(),
            jsonrpc_error_code::InvalidParams,
            error.what()
        );

    } catch (const Json::exception& error) {
        if (request.is_notification()) {
            return std::nullopt;
        }

        return make_error_response(
            request.id.value(),
            jsonrpc_error_code::InvalidParams,
            std::string("Invalid params: ") + error.what()
        );

    } catch (const std::exception& error) {
        if (request.is_notification()) {
            return std::nullopt;
        }

        return make_error_response(
            request.id.value(),
            jsonrpc_error_code::InternalError,
            error.what()
        );
    }
}

JsonRpcRequest RequestProcessor::parse_request(const Json& request_json) const {
    JsonRpcRequest request;

    if (!request_json.contains("jsonrpc") || !request_json["jsonrpc"].is_string()) {
        throw std::invalid_argument(
            "Invalid Request: jsonrpc must be a string"
        );
    }

    request.jsonrpc = request_json.at("jsonrpc").get<std::string>();

    if (request.jsonrpc != "2.0") {
        throw std::invalid_argument(
            "Invalid Request: jsonrpc must be 2.0"
        );
    }

    if (!request_json.contains("method") || !request_json["method"].is_string()) {
        throw std::invalid_argument(
            "Invalid Request: method must be a string"
        );
    }

    request.method = request_json.at("method").get<std::string>();

    if (request.method.empty()) {
        throw std::invalid_argument(
            "Invalid Request: method cannot be empty"
        );
    }

    if (request_json.contains("id")) { 
        request.id = request_json.at("id"); 
    }

    if (request_json.contains("params")) {
        const Json& params = request_json.at("params");

        if (!params.is_object() && !params.is_array()) { 
            throw std::invalid_argument(
                 "Invalid Request: params must be object or array" 
            ); 
        }

        request.params = params;
    }

    return request;
}

Json RequestProcessor::make_success_response(const Json& id, const Json& result) const {
    return {
        {"jsonrpc", "2.0"},
        {"id", id},
        {"result", result}
    };
}

Json RequestProcessor::make_error_response(
    const Json& id,
    int code,
    const std::string& message
) const {
    return {
        {"jsonrpc", "2.0"},
        {"id", id},
        {"error", {
            {"code", code},
            {"message", message}
        }}
    };
}
}