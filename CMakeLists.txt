cmake_minimum_required(VERSION 3.28)
project(http_server)

set(CMAKE_CXX_STANDARD 23)

add_executable(http_server
        src/main.cpp
        include/Debug.hpp
        src/WebServer.cpp
        include/WebServer.hpp
        include/SocketUtils.hpp
        src/Connection.cpp
        include/Connection.hpp
        include/HTTP.hpp
        include/WebServerUtils.hpp
        src/Poller.cpp
        include/Poller.hpp
        src/BufferUtils.cpp
        src/HTTP.cpp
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
        tests/ConnectionTest.cpp
        tests/HTTPTest.cpp
        include/FileDescriptor.hpp
        include/BufferUtils.hpp
        include/SystemUtils.hpp
        include/Request.hpp
        include/FileDescriptorError.hpp
        include/Buffer.hpp
        tests/BufferUtilsTest.cpp
        tests/FileDescriptorTest.hpp
        include/Connection.hpp
        src/Connection.cpp
        tests/SocketUtilsTest.cpp
        tests/SystemUtilsTest.cpp
        tests/WebServerUtilsTest.cpp
        src/Poller.cpp
        include/Poller.hpp
        include/ConnectionUtils.hpp
        tests/PollerTest.cpp
        include/ErrorUtil.hpp
        src/BufferUtils.cpp
        src/HTTP.cpp
        src/SocketUtils.cpp
        src/WebServerUtils.cpp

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
