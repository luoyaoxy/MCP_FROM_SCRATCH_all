#include "json_rpc/dispatcher.h"

#include <cassert>
#include <iostream>
#include <stdexcept>

int main() {
    mcp::JsonRpcDispatcher dispatcher;

    assert(!dispatcher.hasHandler("echo"));

    dispatcher.registerHandler("echo", [](const mcp::Json& params){
        return params;
    });

    assert(dispatcher.hasHandler("echo"));

    mcp::Json input = {
        {"message", "hello"},
    };

    mcp::Json result = dispatcher.call("echo", input);

    assert(result == input);

    bool missing_method_error = false;

    try {
        dispatcher.call("unknown", mcp::Json::object());
    } catch (const std::runtime_error&) {
        missing_method_error = true;
    }

    assert(missing_method_error);

    std::cout << "All dispatcher tests passed" << std::endl;

    return 0;
}