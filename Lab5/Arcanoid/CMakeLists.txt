find_package(GLEW REQUIRED)

add_executable(arcanoid main.cpp
        Model/Entity/Racket.h
        Presentation/ArcanoidViewModel.h
        Model/ArcanoidModel.h
        Model/IObserver.h
        ../../Utils/Position2D.h
        Model/Entity/Ball.h
        Model/Entity/Cube.h
        ../../Utils/Size2d.h
        View/ArcanoidView.h
        ../../Utils/Graphics/Shader/Shader.h
        ../../Utils/Graphics/Shader/ShaderProgram.h
        ../../Utils/Graphics/Shader/Program.h
        ../../Utils/Vector2D.h
        Model/Entity/Bonus.h
        Model/Entity/Bullet.h
        ../../Utils/stb_image.h
)

target_link_libraries(arcanoid
        PRIVATE
        glfw
        OpenGL::GL
        glm::glm
        GLEW::GLEW
)