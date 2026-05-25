#include <GLFW/glfw3.h>
#include "ViewController/RhombicTriacontahedronViewController.h"

constexpr int WINDOW_WIDTH = 800;
constexpr int WINDOW_HEIGHT = 600;

int main()
{
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

    GLFWwindow* window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Rhombic Triacontahedron", nullptr, nullptr);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    glEnable(GL_DEPTH_TEST);

    auto rhombicTriacontahedron = RhombicTriacontahedronViewController(2);

    while (!glfwWindowShouldClose(window))
    {
        int frameBufferWidth, frameBufferHeight;
        glfwGetFramebufferSize(window, &frameBufferWidth, &frameBufferHeight);
        glViewport(0, 0, frameBufferWidth, frameBufferHeight);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        float ratio = static_cast<float>(frameBufferWidth) / static_cast<float>(frameBufferHeight);
        float nearZ = 0.1f, farZ = 100.0f, fov = 0.1f;
        glFrustum(-ratio * fov, ratio * fov, -fov, fov, nearZ, farZ);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glTranslatef(0.0f, 0.0f, -3.0f);
        glEnable(GL_CULL_FACE);
        // glCullFace(GL_FRONT);

        auto time = glfwGetTime();
        glRotatef(static_cast<GLfloat>(time) * 25.0f, 1.0f, 1.0f, 0.0f);

        glfwPollEvents();
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(window, true);
        }

        rhombicTriacontahedron.Draw();

        glfwSwapBuffers(window);
    }

    glfwTerminate();
    return 0;
}