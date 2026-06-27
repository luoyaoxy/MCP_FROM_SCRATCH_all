#include "client/mcp_client.h"

#include <httplib.h>

#include <stdexcept>
#include <utility>

namespace mcp {

class McpClient::Impl {
public:
    Impl(std::string host, int port)
        : host_(std::move(host)),
          port_(port),
          client_(host_, port_) {
        client_.set_connection_timeout(5, 0);
        client_.set_read_timeout(30, 0);
    }

    std::string host_;
    int port_;
    httplib::Client client_;
};

McpClient::McpClient(std::string host, int port)
    : impl_(std::make_unique<Impl>(
          std::move(host),
          port
      )) {
}

McpClient::~McpClient() = default;

Json McpClient::send_request(
    const std::string& method,
    const Json& params
) {
    const int request_id = next_request_id_++;

    Json request = {
        {"jsonrpc", "2.0"},
        {"id", request_id},
        {"method", method},
        {"params", params}
    };

    try {
        auto http_response = impl_->client_.Post(
            "/jsonrpc",
            request.dump(),
            "application/json"
        );

        if (!http_response) {
            throw std::runtime_error(
                "Failed to connect to MCP server at " +
                impl_->host_ + ":" +
                std::to_string(impl_->port_)
            );
        }

        if (http_response->status != 200) {
            throw std::runtime_error(
                "HTTP error: " +
                std::to_string(http_response->status)
            );
        }

        Json response =
            Json::parse(http_response->body);

        if (response.value("jsonrpc", "") != "2.0") {
            throw std::runtime_error(
                "Invalid JSON-RPC response"
            );
        }

        if (!response.contains("id") ||
            response.at("id") != request_id) {
            throw std::runtime_error(
                "JSON-RPC response id mismatch"
            );
        }

        if (response.contains("error")) {
            const Json& error = response.at("error");

            throw std::runtime_error(
                "MCP error: " +
                error.value(
                    "message",
                    "Unknown MCP error"
                )
            );
        }

        if (!response.contains("result")) {
            throw std::runtime_error(
                "JSON-RPC response has no result"
            );
        }

        last_error_.clear();
        return response.at("result");

    } catch (const std::exception& error) {
        last_error_ = error.what();
        throw;
    }
}

InitializeResult McpClient::initialize() {
    Json params = {
        {"protocolVersion", LatestProtocolVersion},
        {"capabilities", Json::object()},
        {
            "clientInfo",
            {
                {"name", "mcp-from-scratch-client"},
                {"version", "1.0.0"}
            }
        }
    };

    Json result = send_request(
        "initialize",
        params
    );

    InitializeResult initialize_result =
        result.get<InitializeResult>();

    initialized_ = true;
    return initialize_result;
}

std::vector<Tool> McpClient::list_tools() {
    ensure_initialized();

    Json result = send_request(
        "tools/list",
        Json::object()
    );

    return result.at("tools")
                 .get<std::vector<Tool>>();
}

ToolResult McpClient::call_tool(
    const std::string& name,
    const Json& arguments
) {
    ensure_initialized();

    Json params = {
        {"name", name},
        {"arguments", arguments}
    };

    Json result = send_request(
        "tools/call",
        params
    );

    return result.get<ToolResult>();
}

void McpClient::ensure_initialized() const {
    if (!initialized_) {
        throw std::logic_error(
            "MCP client is not initialized"
        );
    }
}

bool McpClient::initialized() const {
    return initialized_;
}

std::string McpClient::last_error() const {
    return last_error_;
}

} // namespace mcp