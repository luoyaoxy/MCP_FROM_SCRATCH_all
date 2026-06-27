# MCP From Scratch

一个使用 C++17 从基础组件实现的 Model Context Protocol（MCP）服务端项目。项目包含 JSON-RPC 2.0 请求处理、MCP 工具/资源/提示词能力、stdio 与 HTTP 传输、简单 MCP 客户端，以及 Ollama 工具调用示例。

## 功能

- JSON-RPC 2.0 请求解析、分发和错误处理
- MCP 初始化与能力协商
- Tools、Resources 和 Prompts 能力
- stdio 与 HTTP 两种运行模式
- HTTP 健康检查、CORS 和 SSE 状态事件流
- 简单的 HTTP MCP 客户端
- Ollama 与 MCP 工具调用集成示例
- 配置文件和分级日志
- CTest 自动化测试

### 内置能力

| 类型 | 名称 | 说明 |
| --- | --- | --- |
| Tool | `echo` | 返回输入文本 |
| Tool | `calculate` | 执行基础算术运算 |
| Tool | `get_time` | 获取当前系统时间 |
| Tool | `get_weather` | 返回模拟天气数据 |
| Tool | `write_file` | 将内容写入指定文件 |
| Resource | `system://info` | 返回服务端基本信息 |
| Resource | `config://server` | 返回服务端配置示例 |
| Prompt | `code_review` | 生成代码审查提示词 |

> `get_weather` 当前返回模拟数据，不会访问真实天气服务。`write_file` 会覆盖目标文件，请只在可信环境中使用。

## 环境要求

- 支持 C++17 的编译器（GCC、Clang 或 MSVC）
- CMake 3.16 或更高版本
- [nlohmann/json](https://github.com/nlohmann/json)
- [cpp-httplib](https://github.com/yhirose/cpp-httplib)
- 可选：[Ollama](https://ollama.com/)，仅 Ollama 示例需要

推荐使用 vcpkg 安装 C++ 依赖：

```bash
vcpkg install nlohmann-json cpp-httplib
```

## 构建

克隆项目并进入项目目录：

```bash
git clone <repository-url>
cd MCP_FROM_SCRATCH
```

使用 vcpkg 工具链配置和编译：

```bash
cmake -S . -B build \
  -DCMAKE_TOOLCHAIN_FILE=/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build build -j
```

如果依赖已经安装在 CMake 可以发现的位置，可直接执行：

```bash
cmake -S . -B build
cmake --build build -j
```

## 运行服务端

默认配置位于 `config/server.json`：

```json
{
  "server": {
    "mode": "stdio",
    "host": "127.0.0.1",
    "port": 8089
  },
  "logging": {
    "level": "info",
    "console": true
  }
}
```

### stdio 模式

从项目根目录运行：

```bash
./build/dispatcher_demo --mode stdio
```

### HTTP 模式

```bash
./build/dispatcher_demo --mode http --host 127.0.0.1 --port 8089
```

也可以指定其他配置文件：

```bash
./build/dispatcher_demo --config path/to/server.json
```

HTTP 服务提供以下端点：

| 方法 | 路径 | 说明 |
| --- | --- | --- |
| `GET` | `/` | 服务信息和端点列表 |
| `GET` | `/health` | 健康检查 |
| `POST` | `/jsonrpc` | JSON-RPC 请求入口 |
| `OPTIONS` | `/jsonrpc` | CORS 预检 |
| `GET` | `/sse/events` | 服务状态事件流 |

健康检查示例：

```bash
curl http://127.0.0.1:8089/health
```

## 运行客户端示例

先在一个终端启动 HTTP 服务端：

```bash
./build/dispatcher_demo --mode http
```

再在另一个终端运行客户端。客户端会初始化 MCP 会话、列出工具，并调用 `get_weather`：

```bash
./build/mcp_client_demo
```

## Ollama 集成

确保 Ollama 服务已启动，并准备一个支持工具调用的模型。例如：

```bash
ollama pull qwen3:4b
```

启动本项目的 HTTP 服务端后，运行交互示例：

```bash
./build/ollama_mcp_demo qwen3:4b
```

不传模型名时默认使用 `qwen3:4b`。输入 `exit` 或 `quit` 结束会话。

## 测试

完成构建后运行全部测试：

```bash
ctest --test-dir build --output-on-failure
```

查看测试列表：

```bash
ctest --test-dir build -N
```

## 项目结构

```text
.
├── config/                 # 服务端配置
├── examples/               # MCP 客户端与 Ollama 示例
├── src/
│   ├── ai/                 # Ollama 客户端及工具格式转换
│   ├── capabilities/       # Tools、Resources、Prompts
│   ├── client/             # 简单 MCP HTTP 客户端
│   ├── config/             # 配置加载与校验
│   ├── json_rpc/           # JSON-RPC 分发与请求处理
│   ├── logger/             # 日志模块
│   ├── mcp/                # MCP 服务端、方法和数据类型
│   └── transport/          # stdio、HTTP 与 SSE 传输
├── tests/                  # 自动化测试
└── CMakeLists.txt          # CMake 构建配置
```

## 开发说明

新增 MCP 能力时，可在 `src/capabilities/` 中注册对应的 Tool、Resource 或 Prompt，并在 `tests/` 中补充测试。构建产物位于 `build/`，不会提交到版本库。
