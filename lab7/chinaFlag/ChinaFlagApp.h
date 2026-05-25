#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "../../Utils/Graphics/Shader/Program.h"

inline const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aUv;

out vec2 v_uv;

void main()
{
    gl_Position = vec4(aPos, 1.0);
    v_uv = aUv;
}
)";

inline const char* fragmentShaderSource = R"(
#version 330 core
in vec2 v_uv;
out vec4 FragColor;

float Star(vec2 pixel, vec2 center, float radius, vec2 target)
{
    float PI = 3.14159265359;
    vec2 delta = pixel - center;

    float angle = atan(delta.y, delta.x);

    vec2 dir = target - center;
    float targetAngle = atan(dir.y, dir.x);

    float localAngle = angle - targetAngle;

    float segment = PI * 2 / 5.0;
    float fractionAngle = abs(mod(localAngle + segment / 2.0, segment) - segment / 2.0);

    float resultRadius = (radius * PI / 10) / sin(PI / 10 + fractionAngle);

    return 1.0 - step(resultRadius, length(delta));
}

void main()
{
    vec3 backgroundColor = vec3(0.93, 0.11, 0.15);
    vec3 starColor = vec3(1.0, 0.87, 0.0);

    vec2 mainCenter = vec2(5.0, 15.0);

    float s0 = Star(v_uv, mainCenter, 3.0, mainCenter + vec2(0.0, 1.0));

    float s1 = Star(v_uv, vec2(10.0, 18.0), 1.0, mainCenter);
    float s2 = Star(v_uv, vec2(12.0, 16.0), 1.0, mainCenter);
    float s3 = Star(v_uv, vec2(12.0, 13.0), 1.0, mainCenter);
    float s4 = Star(v_uv, vec2(10.0, 11.0), 1.0, mainCenter);

    float stars = max(s0, max(s1, max(s2, max(s3, s4))));

    FragColor = vec4(mix(backgroundColor, starColor, stars), 1.0);
}
)";

class FlagApp
{
public:
    FlagApp(int width, int height, const char* title)
        : m_width(width), m_height(height), m_title(title)
    {
        InitWindow();
        InitGL();
        GenerateGeometry();
    }

    ~FlagApp()
    {
        if (m_VAO)
        {
            glDeleteVertexArrays(1, &m_VAO);
        }
        if (m_VBO)
        {
            glDeleteBuffers(1, &m_VBO);
        }
        if (m_EBO)
        {
            glDeleteBuffers(1, &m_EBO);
        }
        if (m_window)
        {
            glfwDestroyWindow(m_window);
            glfwTerminate();
        }
    }

    void Run()
    {
        while (!glfwWindowShouldClose(m_window))
        {
            if (glfwGetKey(m_window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            {
                glfwSetWindowShouldClose(m_window, true);
            }

            int fbWidth, fbHeight;
            glfwGetFramebufferSize(m_window, &fbWidth, &fbHeight);
            glViewport(0, 0, fbWidth, fbHeight);

            glClear(GL_COLOR_BUFFER_BIT);

            glUseProgram(m_shaderProgram->GetId());
            glBindVertexArray(m_VAO);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);

            glfwSwapBuffers(m_window);
            glfwPollEvents();
        }
    }

private:
    GLFWwindow* m_window = nullptr;
    int m_width, m_height;
    const char* m_title;

    std::unique_ptr<Program> m_shaderProgram;
    GLuint m_VAO = 0, m_VBO = 0, m_EBO = 0;

    void InitWindow()
    {
        if (!glfwInit())
        {
            throw std::runtime_error("Failed to initialize GLFW");
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

        m_window = glfwCreateWindow(m_width, m_height, m_title, nullptr, nullptr);
        if (!m_window)
        {
            glfwTerminate();
            throw std::runtime_error("Failed to create window");
        }
        glfwMakeContextCurrent(m_window);
    }

    void InitGL()
    {
        glewExperimental = GL_TRUE;
        if (glewInit() != GLEW_OK)
        {
            throw std::runtime_error("Failed to init GLEW");
        }

        m_shaderProgram = std::make_unique<Program>(vertexShaderSource, fragmentShaderSource);
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    }

    void GenerateGeometry()
    {
        float vertices[] = {
            -0.8f, -0.8f, 0.0f, 0.0f, 0.0f,
            0.8f, -0.8f, 0.0f, 30.0f, 0.0f,
            0.8f, 0.8f, 0.0f, 30.0f, 20.0f,
            -0.8f, 0.8f, 0.0f, 0.0f, 20.0f
        };
        unsigned int indices[] = {
            0, 1, 2,
            2, 3, 0
        };

        glGenVertexArrays(1, &m_VAO);
        glGenBuffers(1, &m_VBO);
        glGenBuffers(1, &m_EBO);

        glBindVertexArray(m_VAO);
        glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), static_cast<void *>(nullptr));
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), reinterpret_cast<void *>(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
    }
};
