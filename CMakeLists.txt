cmake_minimum_required(VERSION 3.10)

project(VortexEngine)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(GLFW_PATH "${CMAKE_CURRENT_SOURCE_DIR}/external/glfw")
set(GLM_PATH "${CMAKE_CURRENT_SOURCE_DIR}/external/glm")
set(GLAD_INCLUDE "${CMAKE_CURRENT_SOURCE_DIR}/include")

find_package(OpenGL REQUIRED)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/Shader.cpp
    src/Mesh.cpp
    src/Camera.cpp
    src/Primitive.cpp
    src/glad.c
)

target_include_directories(${PROJECT_NAME} PRIVATE 
    ${GLAD_INCLUDE}
    "${GLFW_PATH}/include"
    ${GLM_PATH}
)

target_link_libraries(${PROJECT_NAME}
    ${OpenGL_LIBRARIES}
    "${GLFW_PATH}/lib-mingw-w64/libglfw3.a"
    -lgdi32
    -lshell32
    -lopengl32
)