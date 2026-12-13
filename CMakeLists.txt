cmake_minimum_required(VERSION 3.16)
project(gl_test)
set(CMAKE_CXX_STANDARD 17)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(GLEW REQUIRED)
find_package(glm REQUIRED)

add_executable(app src/main.cpp 
                src/glad.c 
                src/image.cpp
                src/shader.cpp
                src/camera.cpp
                src/block.cpp)
target_include_directories(app PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(app PRIVATE OpenGL::GL glfw glm::glm)