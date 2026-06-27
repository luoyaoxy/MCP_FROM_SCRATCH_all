# json_rpc 添加
cmake_minimum_required(VERSION 3.16)

project(mcp_from_scratch LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(nlohmann_json REQUIRED)

add_library(dispatcher
    src/json_rpc/dispatcher.cpp
)

target_include_directories(dispatcher PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(dispatcher PUBLIC
    nlohmann_json::nlohmann_json
)

add_executable(dispatcher_demo
    src/main.cpp
)

target_link_libraries(dispatcher_demo PRIVATE dispatcher)

enable_testing()

add_executable(test_dispatcher
    tests/test_dispatcher.cpp
)

target_link_libraries(test_dispatcher PRIVATE dispatcher)

add_test(NAME dispatcher_test COMMAND test_dispatcher)

# mcp 添加
add_library(mcp_core
    src/mcp/mcp_server.cpp
)

target_include_directories(mcp_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(mcp_core PUBLIC
    nlohmann_json::nlohmann_json
)

add_executable(test_mcp_server
    tests/test_mcp_server.cpp
)

target_link_libraries(test_mcp_server PRIVATE
    mcp_core
)

add_test(NAME mcp_server_test COMMAND test_mcp_server)

#tool resource prompt
add_library(capabilities
    src/capabilities/tools.cpp
    src/capabilities/resources.cpp
    src/capabilities/prompts.cpp

)

target_include_directories(capabilities PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(capabilities PUBLIC
    mcp_core
)

# tool
add_executable(test_tools
    tests/test_tools.cpp
)
target_link_libraries(test_tools PRIVATE capabilities)
add_test(NAME tools_test COMMAND test_tools)

# resource
add_executable(test_resources
    tests/test_resources.cpp
)

target_link_libraries(test_resources PRIVATE
    capabilities
)

add_test(NAME resources_test COMMAND test_resources)

# prompt
add_executable(test_prompts
    tests/test_prompts.cpp
)

target_link_libraries(test_prompts PRIVATE
    capabilities
)

add_test(NAME prompts_test COMMAND test_prompts)

# mcp_methods.cpp
target_sources(mcp_core PRIVATE
    src/mcp/mcp_methods.cpp
)

target_link_libraries(mcp_core PUBLIC
    dispatcher
)

target_link_libraries(dispatcher_demo PRIVATE
    mcp_core
    capabilities
)

add_executable(test_mcp_methods
    tests/test_mcp_methods.cpp
)

target_link_libraries(test_mcp_methods PRIVATE
    dispatcher
    mcp_core
    capabilities
)

add_test(NAME mcp_methods_test COMMAND test_mcp_methods)

# JSON-RPC 核心处理
add_library(json_rpc_core
    src/json_rpc/request_processor.cpp
)

target_include_directories(json_rpc_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(json_rpc_core PUBLIC
    dispatcher
    nlohmann_json::nlohmann_json
)

add_executable(test_request_processor
    tests/test_request_processor.cpp
)

target_link_libraries(test_request_processor PRIVATE
    json_rpc_core
)

add_test(NAME request_processor_test COMMAND test_request_processor)

# stdio http
find_package(httplib CONFIG REQUIRED)

add_library(transport
    src/transport/stdio_transport.cpp
    src/transport/http_transport.cpp
)

target_include_directories(transport PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(transport PUBLIC
    json_rpc_core
    httplib::httplib
)

add_executable(test_stdio_transport
    tests/test_stdio_transport.cpp
)

target_link_libraries(test_stdio_transport PRIVATE
    transport
)

add_test(NAME stdio_transport_test COMMAND test_stdio_transport)

add_executable(test_http_transport
    tests/test_http_transport.cpp
)

target_link_libraries(test_http_transport PRIVATE
    transport
)

add_test(NAME http_transport_test COMMAND test_http_transport)

# 最后的main
target_link_libraries(dispatcher_demo PRIVATE
    transport
)

# config

# config
add_library(config
    src/config/config.cpp
)

target_include_directories(config PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(config PUBLIC
    nlohmann_json::nlohmann_json
)

add_executable(test_config
    tests/test_config.cpp
)

target_link_libraries(test_config PRIVATE
    config
)

add_test(NAME config_test COMMAND test_config)

target_link_libraries(dispatcher_demo PRIVATE
    config
)


# log
# logger
add_library(logger
    src/logger/logger.cpp
)

target_include_directories(logger PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

add_executable(test_logger
    tests/test_logger.cpp
)

target_link_libraries(test_logger PRIVATE
    logger
)

add_test(NAME logger_test COMMAND test_logger)

target_link_libraries(dispatcher_demo PRIVATE
    logger
)

# types
target_sources(mcp_core PRIVATE
    src/mcp/types.cpp
)

add_executable(test_types
    tests/test_types.cpp
)

target_link_libraries(test_types PRIVATE
    mcp_core
)

add_test(NAME types_test COMMAND test_types)

# initialize
add_executable(test_initialize
    tests/test_initialize.cpp
)

target_link_libraries(test_initialize PRIVATE
    mcp_core
)

add_test(NAME initialize_test COMMAND test_initialize)

# 天气
# get_weather / write_file tests
add_executable(test_extra_tools
    tests/test_extra_tools.cpp
)

target_link_libraries(test_extra_tools PRIVATE
    capabilities
)

add_test(
    NAME extra_tools_test
    COMMAND test_extra_tools
)

# HTTP health/root/CORS tests
add_executable(test_http_routes
    tests/test_http_routes.cpp
)

target_link_libraries(test_http_routes PRIVATE
    transport
)

add_test(
    NAME http_routes_test
    COMMAND test_http_routes
)

# sse
target_sources(transport PRIVATE
    src/transport/sse_event.cpp
)

add_executable(test_sse_event
    tests/test_sse_event.cpp
)

target_link_libraries(test_sse_event PRIVATE
    transport
)

add_test(
    NAME sse_event_test
    COMMAND test_sse_event
)

# Simple MCP Client
add_library(mcp_client
    src/client/mcp_client.cpp
)

target_include_directories(mcp_client PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(mcp_client PUBLIC
    mcp_core
    httplib::httplib
)

add_executable(mcp_client_demo
    examples/mcp_client_demo.cpp
)

target_link_libraries(mcp_client_demo PRIVATE
    mcp_client
)

# MCP Client integration test
add_executable(test_mcp_client
    tests/test_mcp_client.cpp
)

target_link_libraries(test_mcp_client PRIVATE
    mcp_client
    transport
    mcp_core
    dispatcher
    httplib::httplib
)

add_test(
    NAME mcp_client_test
    COMMAND test_mcp_client
)

# Ollama integration
add_library(ollama_client
    src/ai/ollama_client.cpp
)

target_include_directories(ollama_client PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(ollama_client PUBLIC
    mcp_client
    httplib::httplib
)

add_executable(ollama_mcp_demo
    examples/ollama_mcp_demo.cpp
)

target_link_libraries(ollama_mcp_demo PRIVATE
    ollama_client
)

add_executable(test_ollama_bridge
    tests/test_ollama_bridge.cpp
)

target_link_libraries(test_ollama_bridge PRIVATE
    ollama_client
)

add_test(
    NAME ollama_bridge_test
    COMMAND test_ollama_bridge
)