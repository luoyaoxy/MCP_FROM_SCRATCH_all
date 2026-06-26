//声明“把 MCP 方法注册到 Dispatcher”的入口函数

#pragma once  // 防止头文件被重复包含，避免重复定义问题

#include "json_rpc/dispatcher.h"  // 引入 JsonRpcDispatcher，用于注册 JSON-RPC method
#include "mcp/mcp_server.h"       // 引入 McpServer，用于调用 tools/resources/prompts 能力

namespace mcp {  // 进入 mcp 命名空间，保证函数属于 mcp 项目

// 将 MCP 标准方法注册到 Dispatcher 中。
// Dispatcher 负责按 method 分发；
// McpServer 负责执行 Tools / Resources / Prompts。
void register_mcp_methods(  // 声明一个函数，用来统一注册 MCP 方法
    JsonRpcDispatcher& dispatcher,  // Dispatcher 引用，用来注册 initialize、tools/list 等 method
    McpServer& server               // McpServer 引用，用来在 method handler 里调用具体能力
);  // 函数声明结束，这里只是声明，真正实现放在 mcp_methods.cpp

}  // namespace mcp