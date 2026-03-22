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
        ../../Utils/Random.h
        ../../Utils/miniaudio.cpp
        ../../Utils/miniaudio.h
        AudioManager.h
)

target_link_libraries(asteroids
        PRIVATE glfw OpenGL::GL
)