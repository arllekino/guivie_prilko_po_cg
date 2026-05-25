add_executable(RhombicTriacontahedron
        main.cpp
        ../../Utils/Graphics/Core/Vertex3d.h
        ../../Utils/Graphics/Core/PrimitiveType.h
        ViewController/RhombicTriacontahedronViewController.h
)

target_link_libraries(RhombicTriacontahedron
        PRIVATE
        glfw
        OpenGL::GL
        glm::glm
)