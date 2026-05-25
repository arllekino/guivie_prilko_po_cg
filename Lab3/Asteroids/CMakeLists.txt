add_executable(asteroids main.cpp
        Vector2f.h
        Renderer.h
        RGBColor.h
        Entity/Ship.h
        Entity/BaseEntity.h
        Entity/Asteroid.h
        Entity/Bullet.h
        Entity/Particle.h
        GameModel.h
        GameViewModel.h
        ../../Utils/Random/Random.h
        ../../Utils/Audio/miniaudio.cpp
        ../../Utils/Audio/miniaudio.h
        AudioManager.h
        ../../Utils/Graphics/Core/PrimitiveType.h
        ../../Utils/Graphics/Mesh.h
)

target_link_libraries(asteroids
        PRIVATE glfw OpenGL::GL
)