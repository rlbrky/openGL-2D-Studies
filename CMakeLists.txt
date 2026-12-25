cmake_minimum_required(VERSION 3.20)
project(openGL-2D-Studies C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# GLFW and GLM are downloaded automatically on the first configure.
include(FetchContent)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_Declare(glfw URL https://github.com/glfw/glfw/archive/refs/tags/3.4.tar.gz)
FetchContent_Declare(glm URL https://github.com/g-truc/glm/archive/refs/tags/1.0.1.tar.gz)
FetchContent_MakeAvailable(glfw glm)

find_package(OpenGL REQUIRED)

set(APP_DIR ${CMAKE_CURRENT_SOURCE_DIR}/openGL-2D-Studies)

# Third party code that lives in the repo (Dear ImGui and the glad loader).
add_library(thirdparty STATIC
    ${APP_DIR}/src/glad.c
    ${APP_DIR}/src/imgui.cpp
    ${APP_DIR}/src/imgui_demo.cpp
    ${APP_DIR}/src/imgui_draw.cpp
    ${APP_DIR}/src/imgui_impl_glfw.cpp
    ${APP_DIR}/src/imgui_impl_opengl3.cpp
    ${APP_DIR}/src/imgui_stdlib.cpp
    ${APP_DIR}/src/imgui_tables.cpp
    ${APP_DIR}/src/imgui_widgets.cpp)
target_include_directories(thirdparty PUBLIC ${APP_DIR}/include)
target_link_libraries(thirdparty PUBLIC glfw glm::glm OpenGL::GL ${CMAKE_DL_LIBS})

add_executable(openGL-2D-Studies
    ${APP_DIR}/src/FileManager.cpp
    ${APP_DIR}/src/Grid.cpp
    ${APP_DIR}/src/Mesh.cpp
    ${APP_DIR}/src/MeshManager.cpp
    ${APP_DIR}/src/Scene.cpp
    ${APP_DIR}/src/SceneNode.cpp
    ${APP_DIR}/src/SetupHandler.cpp
    ${APP_DIR}/src/Shader.cpp
    ${APP_DIR}/src/Source.cpp
    ${APP_DIR}/src/Transform.cpp
    ${APP_DIR}/src/UI.cpp
    ${APP_DIR}/src/VAOManager.cpp
    ${APP_DIR}/src/VertexArrayObject.cpp)
target_link_libraries(openGL-2D-Studies PRIVATE thirdparty)

# Shaders and imgui.ini are opened with relative paths, so the program switches to
# this folder on start. That way it runs from CLion or a terminal without extra setup.
target_compile_definitions(openGL-2D-Studies PRIVATE PROJECT_ROOT_DIR="${APP_DIR}")
