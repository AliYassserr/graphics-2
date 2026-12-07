cmake_minimum_required(VERSION 3.15)
project(Graphics2 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

if(APPLE)
    execute_process(COMMAND brew --prefix OUTPUT_VARIABLE BREW_PREFIX OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
    if(BREW_PREFIX)
        list(APPEND CMAKE_PREFIX_PATH ${BREW_PREFIX})
    endif()
endif()

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)
find_package(assimp REQUIRED)

file(GLOB PROJECT_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)

set(IMGUI_SOURCES
    include/imgui/imgui.cpp
    include/imgui/imgui_draw.cpp
    include/imgui/imgui_tables.cpp
    include/imgui/imgui_widgets.cpp
    include/imgui/imgui_impl_glfw.cpp
    include/imgui/imgui_impl_opengl3.cpp
)

add_executable(Graphics2
    ${PROJECT_SOURCES}
    src/glad.c
    ${IMGUI_SOURCES}
)

target_include_directories(Graphics2 PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/include/imgui
    ${CMAKE_SOURCE_DIR}/src
)

target_compile_definitions(Graphics2 PRIVATE
    GLFW_INCLUDE_NONE
    ASSET_DIR="${CMAKE_SOURCE_DIR}/assets/"
    SHADER_DIR="${CMAKE_SOURCE_DIR}/shaders/"
)

target_link_libraries(Graphics2 PRIVATE
    glfw
    glm::glm
    assimp::assimp
    OpenGL::GL
)

if(APPLE)
    target_link_libraries(Graphics2 PRIVATE "-framework Cocoa" "-framework IOKit" "-framework CoreFoundation")
endif()

set_target_properties(Graphics2 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)
