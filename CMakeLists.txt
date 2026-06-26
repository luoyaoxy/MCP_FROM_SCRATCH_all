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