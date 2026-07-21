cmake_minimum_required(VERSION 3.20)
project(CS2-Internal)

set(CMAKE_CXX_STANDARD 23)

add_subdirectory(external/MinHook)

add_library(CS2-Internal SHARED)

target_sources(CS2-Internal PRIVATE
    src/main.cpp
    src/core/dllmain.cpp
    src/core/hooks.cpp
    src/core/interfaces.cpp
    src/features/visuals.cpp
    src/sdk/entity.cpp
    src/utils/logger.cpp
    src/utils/pattern.cpp
)

target_include_directories(CS2-Internal PRIVATE src external/MinHook/include)
target_link_libraries(CS2-Internal PRIVATE MinHook)