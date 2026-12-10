cmake_minimum_required(VERSION 3.10)
project(OpenGLStarter LANGUAGES C CXX)

if(WIN32)
    set(WIN_EXT ${CMAKE_SOURCE_DIR}/external/win)
    if(NOT MSVC)
        message(FATAL_ERROR "On Windows, select the Visual Studio 2022 amd64 kit: the libraries in external/win are built with MSVC.")
    endif()
    if(NOT EXISTS ${WIN_EXT}/lib/assimp-vc143-mt.lib)
        message(FATAL_ERROR "Missing ${WIN_EXT}: copy the Lab 4 libraries there first.")
    endif()
    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
else()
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
endif()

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

if(WIN32)
    target_include_directories(OpenGLStarter PRIVATE ${WIN_EXT}/include)
    target_link_libraries(OpenGLStarter PRIVATE
        ${WIN_EXT}/lib/glfw3.lib
        ${WIN_EXT}/lib/assimp-vc143-mt.lib
        opengl32
    )
    target_compile_definitions(OpenGLStarter PRIVATE _CRT_SECURE_NO_WARNINGS NOMINMAX)
    target_compile_options(OpenGLStarter PRIVATE /utf-8)
    set_target_properties(OpenGLStarter PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
    add_custom_command(TARGET OpenGLStarter POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${WIN_EXT}/bin/assimp-vc143-mt.dll
            $<TARGET_FILE_DIR:OpenGLStarter>
    )
else()
target_link_libraries(OpenGLStarter PRIVATE glfw OpenGL::GL glm::glm assimp::assimp)

if(APPLE)
    target_link_libraries(OpenGLStarter PRIVATE "-framework Cocoa" "-framework IOKit" "-framework CoreFoundation")
endif()
endif()