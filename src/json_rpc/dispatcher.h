#pragma once
#include <functional>
#include <string>
#include <unordered_map>

#include <stdexcept>
#include <nlohmann/json.hpp>

namespace mcp {
using Json = nlohmann::json;

class JsonRpcDispatcher {
public:
    using Handler = std::function<Json(const Json&)>;

    void registerHandler(const std::string& method, Handler handler);

    bool hasHandler(const std::string& method) const;

    Json call(const std::string& method, const Json& params) const;

private:
    std::unordered_map<std::string, Handler> handlers_;
};
}