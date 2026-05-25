find_package(GLEW REQUIRED)

add_executable(chinaFlag main.cpp
        ChinaFlagApp.h)

target_link_libraries(chinaFlag
        PRIVATE
        glfw
        OpenGL::GL
        glm::glm
        GLEW::GLEW
)