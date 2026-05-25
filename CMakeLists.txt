cmake_minimum_required(VERSION 3.30)
project(asteroids)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)
FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.3.8
)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

find_package(OpenGL REQUIRED)
find_package(glm REQUIRED)

# include_directories(glad/include)

add_subdirectory(Lab3/Asteroids)
add_subdirectory(Lab4/RhombicTriacontahedron)
add_subdirectory(Lab5/Arcanoid)

add_subdirectory(lab7/canabola)
add_subdirectory(lab7/chinaFlag)