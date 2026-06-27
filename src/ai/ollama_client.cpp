#include "ai/ollama_client.h"

#include <httplib.h>

#include <sstream>
#include <stdexcept>
#include <utility>

namespace mcp {

class OllamaClient::Impl {
public:
    Impl(
        std::string host,
        int port,
        std::string model
    )
        : host_(std::move(host)),
          port_(port),
          model_(std::move(model)),
          client_(host_, port_) {
        client_.set_connection_timeout(5, 0);
        client_.set_read_timeout(300, 0);
    }

    std::string host_;
    int port_;
    std::string model_;
    httplib::Client client_;
};

OllamaClient::OllamaClient(
    std::string host,
    int port,
    std::string model
)
    : impl_(std::make_unique<Impl>(
          std::move(host),
          port,
          std::move(model)
      )) {
}

OllamaClient::~OllamaClient() = default;

Json OllamaClient::chat(
    const Json& messages,
    const Json& tools
) {
    Json request = {
        {"model", impl_->model_},
        {"messages", messages},
        {"stream", false}
    };

    if (!tools.empty()) {
        request["tools"] = tools;
    }

    auto response = impl_->client_.Post(
        "/api/chat",
        request.dump(),
        "application/json"
    );

    if (!response) {
        throw std::runtime_error(
            "Failed to connect to Ollama at " +
            impl_->host_ + ":" +
            std::to_string(impl_->port_)
        );
    }

    if (response->status != 200) {
        throw std::runtime_error(
            "Ollama HTTP error " +
            std::to_string(response->status) +
            ": " + response->body
        );
    }

    Json body = Json::parse(response->body);

    if (!body.contains("message") ||
        !body.at("message").is_object()) {
        throw std::runtime_error(
            "Ollama response has no message"
        );
    }

    return body;
}

Json make_ollama_tools(
    const std::vector<Tool>& tools
) {
    Json result = Json::array();

    for (const Tool& tool : tools) {
        Json parameters = tool.input_schema;

        result.push_back({
            {"type", "function"},
            {
                "function",
                {
                    {"name", tool.name},
                    {"description", tool.description},
                    {"parameters", parameters}
                }
            }
        });
    }

    return result;
}

std::string tool_result_to_text(
    const ToolResult& result
) {
    std::ostringstream output;

    if (result.is_error) {
        output << "Tool error: ";
    }

    bool first = true;

    for (const ContentItem& item : result.content) {
        if (!item.text.has_value()) {
            continue;
        }

        if (!first) {
            output << "\n";
        }

        output << item.text.value();
        first = false;
    }

    return output.str();
}

} // namespace mcp