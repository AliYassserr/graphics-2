
cmake_minimum_required(VERSION 3.10)
project(OpenGLStarter LANGUAGES C CXX)

if(EXISTS ${CMAKE_SOURCE_DIR}/external/glfw-3.5.1)
    add_subdirectory(external/glfw-3.5.1)
else()
    find_package(glfw3 REQUIRED)
endif()

if(EXISTS ${CMAKE_SOURCE_DIR}/external/glm)
    add_subdirectory(external/glm)
else()
    find_package(glm REQUIRED)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(APPLE)
    execute_process(COMMAND brew --prefix OUTPUT_VARIABLE BREW_PREFIX OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
    if(BREW_PREFIX)
        list(APPEND CMAKE_PREFIX_PATH ${BREW_PREFIX})
    endif()
endif()

find_package(OpenGL REQUIRED)
find_package(assimp REQUIRED)

file(GLOB PROJECT_SOURCES CONFIGURE_DEPENDS src/*.cpp)

add_executable(OpenGLStarter
    ${PROJECT_SOURCES}
    src/glad.c
    include/imgui/imgui.cpp
    include/imgui/imgui_draw.cpp
    include/imgui/imgui_tables.cpp
    include/imgui/imgui_widgets.cpp
    include/imgui/imgui_impl_glfw.cpp
    include/imgui/imgui_impl_opengl3.cpp
)

target_include_directories(OpenGLStarter PRIVATE external/glad/include include include/imgui src)
target_compile_definitions(OpenGLStarter PRIVATE GLFW_INCLUDE_NONE)
target_link_libraries(OpenGLStarter PRIVATE glfw OpenGL::GL glm::glm assimp::assimp)

if(APPLE)
    target_link_libraries(OpenGLStarter PRIVATE "-framework Cocoa" "-framework IOKit" "-framework CoreFoundation")
endif()
