#include "json_rpc/dispatcher.h"

#include <stdexcept>
#include <utility>

namespace mcp {
// 实现 JsonRpcDispatcher 类中的 registerHandler 函数
void JsonRpcDispatcher::registerHandler(
    const std::string& method, Handler handler) {
        // 如果方法名为空，说明注册不合法
        if (method.empty()) {
            throw std::invalid_argument("Method name cannot be empty");
        }
        // 如果 handler 为空，说明没有传入真正的处理函数
        if (!handler) {
            throw std::invalid_argument("Handler cannot be empty");
        }
        // 向 handlers_ 哈希表中插入一组映射：
        // method -> handler
        auto [iterator, inserted] = handlers_.emplace(method, std::move(handler));

        if (!inserted) {
            throw std::invalid_argument("Handler already registered: " + method);
        }
    }

// 实现 hasHandler 函数，用于判断某个 method 是否已经注册
bool JsonRpcDispatcher::hasHandler(const std::string& method) const {
    return handlers_.find(method) != handlers_.end();
}
// 实现 call 函数，用于根据 method 查找并执行对应的 Handler
Json JsonRpcDispatcher::call(const std::string& method, const Json& params) const {
    // 在 handlers_ 中查找 method 对应的 Handler
    auto iterator = handlers_.find(method);

    if (iterator == handlers_.end()) {
        throw std::runtime_error("Method not found: " + method);
    }
    // iterator->second 就是这个 method 对应的 Handler
    // 最后把 Handler 执行后的 JSON 结果返回
    return iterator->second(params);
}
}