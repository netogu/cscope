cmake_minimum_required(VERSION 3.10)
project(cscope LANGUAGES C)

# 1. Use the C11 standard
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 2. Find dependencies
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED) # Assumes GLFW is installed on your system

# 3. Define the executable and include source file
add_executable(cscope
    src/main.c
    src/display.c
    src/grid.c
    src/trace.c
    src/shaderloader.c
    external/glad/glad.c
)

# 4. Tell CMake where to find your GLAD headers
target_include_directories(cscope PRIVATE include external)

# 5. Link libraries
# OpenGL::GL and glfw are the targets provided by the find_package commands
target_link_libraries(cscope PRIVATE
    OpenGL::GL
    glfw
)
