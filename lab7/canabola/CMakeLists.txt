find_package(GLEW REQUIRED)

add_executable(canabola main.cpp
        CannabolaApp.h)

target_link_libraries(canabola
        PRIVATE
        glfw
        OpenGL::GL
        glm::glm
        GLEW::GLEW
)