cmake_minimum_required(VERSION 3.28)
project(http_server)

set(CMAKE_CXX_STANDARD 23)

add_executable(http_server
    src/main.cpp
    include/Buffer.hpp
    include/BufferUtils.hpp
    include/Connection.hpp
    include/ConnectionUtils.hpp
    include/Debug.hpp
    include/ErrorUtil.hpp
    include/FileDescriptor.hpp
    include/FileDescriptorError.hpp
    include/HTTP.hpp
    include/Poller.hpp
    include/Request.hpp
    include/SocketUtils.hpp
    include/SystemUtils.hpp
    include/WebServer.hpp
    include/WebServerUtils.hpp
    src/BufferUtils.cpp
    src/Connection.cpp
    src/HTTP.cpp
    src/Poller.cpp
    src/SocketUtils.cpp
    src/WebServer.cpp
    src/WebServerUtils.cpp
)

include_directories(http_server PRIVATE include)

target_compile_options(http_server PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)

# ignore googles own testing
set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

add_executable(engine_test
        src/main.cpp
        include/Buffer.hpp
        include/BufferUtils.hpp
        include/Connection.hpp
        include/ConnectionUtils.hpp
        include/Debug.hpp
        include/ErrorUtil.hpp
        include/FileDescriptor.hpp
        include/FileDescriptorError.hpp
        include/HTTP.hpp
        include/Poller.hpp
        include/Request.hpp
        include/SocketUtils.hpp
        include/SystemUtils.hpp
        include/WebServer.hpp
        include/WebServerUtils.hpp
        src/BufferUtils.cpp
        src/Connection.cpp
        src/HTTP.cpp
        src/Poller.cpp
        src/SocketUtils.cpp
        src/WebServer.cpp
        src/WebServerUtils.cpp
        tests/BufferUtilsTest.cpp
        tests/ConnectionTest.cpp
        tests/FileDescriptorTest.hpp
        tests/HTTPTest.cpp
        tests/PollerTest.cpp
        tests/SocketUtilsTest.cpp
        tests/SystemUtilsTest.cpp
        tests/WebServerUtilsTest.cpp
)
target_include_directories(engine_test PRIVATE include)
target_link_libraries(engine_test gtest_main)

target_compile_options(engine_test PRIVATE
        -Wall -Wextra -Wpedantic
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
)
target_link_options(engine_test PRIVATE
        -fsanitize=address,undefined
)

enable_testing()
include(GoogleTest)
gtest_discover_tests(engine_test)
