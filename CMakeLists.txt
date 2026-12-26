cmake_minimum_required(VERSION 3.16)
project(Pakt VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

# Get Tracy
FetchContent_Declare(
    tracy
    GIT_REPOSITORY https://github.com/wolfpld/tracy.git
    GIT_TAG        v0.15.1
    GIT_SHALLOW    TRUE
    GIT_PROGRESS   TRUE
    SYSTEM
)
set(TRACY_ENABLE ON)
set(TRACY_ON_DEMAND ON)
FetchContent_MakeAvailable(tracy)

# Build Server
add_executable(server
    server/main.cpp
    server/network/TCPServer.cpp
    server/network/ConnManager.cpp
    server/network/Conn.cpp
    server/network/TCPConnHandler.cpp
    server/thread/ThreadPool.cpp
)

target_include_directories(server PRIVATE include server)
target_link_libraries(server
    PRIVATE Tracy::TracyClient
)

# Build Client
add_executable(client
    client/main.cpp
)

target_include_directories(client PRIVATE include client)
target_link_libraries(client
    PRIVATE Tracy::TracyClient
)

# Unit testing
if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
    include(CTest)
    if(BUILD_TESTING)
        add_subdirectory(tests)
    endif()
endif()