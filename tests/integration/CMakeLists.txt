cmake_minimum_required(VERSION 3.16)

# just for compile_commands.json so `clangd` works properly ...

project(
    build_cxx
        LANGUAGES
            CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(
    01
        SHARED
            "${CMAKE_CURRENT_LIST_DIR}/01/build.cxx"
)
target_include_directories(
    01
        PRIVATE
            "${CMAKE_CURRENT_LIST_DIR}/01"
)
target_link_libraries(
    01
        PRIVATE
            build_cxx_client
)

add_library(
    02
        SHARED
            "${CMAKE_CURRENT_LIST_DIR}/02/build.cxx"
)
target_include_directories(
    02
        PRIVATE
            "${CMAKE_CURRENT_LIST_DIR}/02"
)
target_link_libraries(
    02
        PRIVATE
            build_cxx_client
)

add_library(
    03
        SHARED
            "${CMAKE_CURRENT_LIST_DIR}/03/build.cxx"
)
target_include_directories(
    03
        PRIVATE
            "${CMAKE_CURRENT_LIST_DIR}/03"
)
target_link_libraries(
    03
        PRIVATE
            build_cxx_client
)

add_library(
    04
        SHARED
            "${CMAKE_CURRENT_LIST_DIR}/04/build.cxx"
)
target_include_directories(
    04
        PRIVATE
            "${CMAKE_CURRENT_LIST_DIR}/04"
)
target_link_libraries(
    04
        PRIVATE
            build_cxx_client
)

add_custom_target(
    integration_all
        DEPENDS
            01
            02
            03
            04
)
