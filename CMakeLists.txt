cmake_minimum_required(VERSION 3.28)

project(SFML3ImGuiStarter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# Build static dependencies so the starter does not need SFML DLLs beside the EXE.
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

# This starter uses SFML graphics/window/system only.
set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)

# SFML 3
FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(SFML)

# Dear ImGui (version compatible with ImGui-SFML 3.0)
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.91.9
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(imgui)

# ImGui-SFML uses IMGUI_DIR to locate Dear ImGui's headers and source files.
set(IMGUI_DIR "${imgui_SOURCE_DIR}" CACHE PATH "Dear ImGui source directory" FORCE)

# SFML has already been added above, so tell ImGui-SFML not to find a separately
# installed SFML package.
set(IMGUI_SFML_FIND_SFML OFF CACHE BOOL "" FORCE)
set(IMGUI_SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(IMGUI_SFML_BUILD_TESTING OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    imgui-sfml
    GIT_REPOSITORY https://github.com/SFML/imgui-sfml.git
    GIT_TAG v3.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(imgui-sfml)

add_executable(SFML3ImGuiStarter
    src/main.cpp
)

target_link_libraries(SFML3ImGuiStarter PRIVATE
    ImGui-SFML::ImGui-SFML
)

# Keep the project warning level useful without treating third-party warnings as errors.
if(MSVC)
    target_compile_options(SFML3ImGuiStarter PRIVATE /W4 /permissive-)
else()
    target_compile_options(SFML3ImGuiStarter PRIVATE -Wall -Wextra -Wpedantic)
endif()
