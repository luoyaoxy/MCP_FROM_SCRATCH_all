#include "json_rpc/dispatcher.h"
#include "json_rpc/request_processor.h"
#include "transport/http_transport.h"

#include <cassert>
#include <iostream>

int main() {
    mcp::JsonRpcDispatcher dispatcher;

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
        "echo",
        [](const mcp::Json& params) -> mcp::Json {
            return {
                {"message", params.at("message")}
            };
        }
    );

    mcp::RequestProcessor processor(dispatcher);

    mcp::HttpTransport transport(
        processor,
        "127.0.0.1",
        0
    );

    auto response = transport.handle_request_body(
        mcp::Json{
            {"jsonrpc", "2.0"},
            {"id", 1},
            {"method", "add"},
            {"params", {
                {"a", 10},
                {"b", 20}
            }}
        }.dump()
    );

    assert(response.status == 200);
    assert(response.content_type == "application/json");

    mcp::Json response_json =
        mcp::Json::parse(response.body);

    assert(response_json["id"] == 1);
    assert(response_json["result"]["result"] == 30);

    auto notification_response =
        transport.handle_request_body(
            mcp::Json{
                {"jsonrpc", "2.0"},
                {"method", "echo"},
                {"params", {
                    {"message", "hello"}
                }}
            }.dump()
        );

    assert(notification_response.status == 204);
    assert(notification_response.body.empty());

    auto parse_error_response =
        transport.handle_request_body("{ invalid json }");

    assert(parse_error_response.status == 200);

    mcp::Json parse_error_json =
        mcp::Json::parse(parse_error_response.body);

    assert(parse_error_json["error"]["code"] ==
           mcp::jsonrpc_error_code::ParseError);

    std::cout << "All HTTP transport tests passed.\n";
    return 0;
}