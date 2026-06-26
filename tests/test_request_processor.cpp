#include "json_rpc/dispatcher.h"
#include "json_rpc/request_processor.h"

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>

int main() {
    mcp::JsonRpcDispatcher dispatcher;

    dispatcher.registerHandler(
        "echo",
        [](const mcp::Json& params) -> mcp::Json {
            return {
                {"message", params.at("message").get<std::string>()}
            };
        }
    );

    dispatcher.registerHandler(
        "add",
        [](const mcp::Json& params) -> mcp::Json {
            int a = params.at("a").get<int>();
            int b = params.at("b").get<int>();

            return {
                {"result", a + b}
            };
        }
    );

    dispatcher.registerHandler(
        "invalid_params",
        [](const mcp::Json&) -> mcp::Json {
            throw std::invalid_argument("params are invalid");
        }
    );

    dispatcher.registerHandler(
        "internal_error",
        [](const mcp::Json&) -> mcp::Json {
            throw std::runtime_error("internal failure");
        }
    );

    mcp::RequestProcessor processor(dispatcher);

    // 1. 正常请求
    auto add_response = processor.process({
        {"jsonrpc", "2.0"},
        {"id", 1},
        {"method", "add"},
        {"params", {
            {"a", 10},
            {"b", 20}
        }}
    });

    assert(add_response.has_value());
    assert((*add_response)["jsonrpc"] == "2.0");
    assert((*add_response)["id"] == 1);
    assert((*add_response)["result"]["result"] == 30);

    // 2. Notification：没有 id，不返回响应
    auto notification_response = processor.process({
        {"jsonrpc", "2.0"},
        {"method", "echo"},
        {"params", {
            {"message", "hello"}
        }}
    });

    assert(!notification_response.has_value());

    // 3. Method Not Found
    auto missing_response = processor.process({
        {"jsonrpc", "2.0"},
        {"id", 2},
        {"method", "missing_method"},
        {"params", mcp::Json::object()}
    });

    assert(missing_response.has_value());
    assert((*missing_response)["error"]["code"] ==
           mcp::jsonrpc_error_code::MethodNotFound);

    // 4. Invalid Request：缺少 method
    auto invalid_request_response = processor.process({
        {"jsonrpc", "2.0"},
        {"id", 3},
        {"params", mcp::Json::object()}
    });

    assert(invalid_request_response.has_value());
    assert((*invalid_request_response)["error"]["code"] ==
           mcp::jsonrpc_error_code::InvalidRequest);

    // 5. Invalid Params：Handler 主动抛 invalid_argument
    auto invalid_params_response = processor.process({
        {"jsonrpc", "2.0"},
        {"id", 4},
        {"method", "invalid_params"},
        {"params", mcp::Json::object()}
    });

    assert(invalid_params_response.has_value());
    assert((*invalid_params_response)["error"]["code"] ==
           mcp::jsonrpc_error_code::InvalidParams);

    // 6. Invalid Params：参数字段缺失，触发 Json::exception
    auto missing_param_response = processor.process({
        {"jsonrpc", "2.0"},
        {"id", 5},
        {"method", "add"},
        {"params", {
            {"a", 10}
        }}
    });

    assert(missing_param_response.has_value());
    assert((*missing_param_response)["error"]["code"] ==
           mcp::jsonrpc_error_code::InvalidParams);

    // 7. Internal Error
    auto internal_error_response = processor.process({
        {"jsonrpc", "2.0"},
        {"id", 6},
        {"method", "internal_error"},
        {"params", mcp::Json::object()}
    });

    assert(internal_error_response.has_value());
    assert((*internal_error_response)["error"]["code"] ==
           mcp::jsonrpc_error_code::InternalError);

    // 8. Parse Error
    auto parse_error_response =
        processor.process_string("{ invalid json }");

    assert(parse_error_response.has_value());
    assert((*parse_error_response)["error"]["code"] ==
           mcp::jsonrpc_error_code::ParseError);

    // 9. Batch Request：当前阶段暂不支持 batch
    auto batch_response = processor.process(
        mcp::Json::array({
            {
                {"jsonrpc", "2.0"},
                {"id", 7},
                {"method", "echo"},
                {"params", {
                    {"message", "hello"}
                }}
            }
        })
    );

    assert(batch_response.has_value());
    assert((*batch_response)["error"]["code"] ==
           mcp::jsonrpc_error_code::InvalidRequest);

    std::string batch_message =
        (*batch_response)["error"]["message"].get<std::string>();

    assert(batch_message.find("batch requests are not supported yet") !=
           std::string::npos);

    // 10. Invalid Request：请求不是 object，也不是 array
    auto non_object_response = processor.process("not object");

    assert(non_object_response.has_value());
    assert((*non_object_response)["error"]["code"] ==
           mcp::jsonrpc_error_code::InvalidRequest);

    std::cout << "All request processor tests passed.\n";
    return 0;
}