#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include "../../Utils/Graphics/Shader/Program.h"

inline const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
out float vY;

void main()
{
    float multiplier1 = 1.0 + 0.9 * cos(8.0 * aPos.x);
    float multiplier2 = 1.0 + 0.1 * cos(24.0 * aPos.x);
    float multiplier3 = 0.9 + 0.05 * cos(200.0 * aPos.x);
    float multiplier4 = 1.0 + sin(aPos.x);

    float R = multiplier1 * multiplier2 * multiplier3 * multiplier4;
    
    float finalX = R * cos(aPos.x);
    float finalY = R * sin(aPos.x);

    vec4 resultPos = vec4(finalX * 0.2, (finalY - 0.9) * 0.2, aPos.z, 1.0);
    gl_Position = resultPos;
    vY = resultPos.y;
}
)";

inline const char* fragmentShaderSource = R"(
#version 330 core
in float vY;
out vec4 FragColor;

void main()
{
    float r = (vY + 1.0) / 2.0;
    float g = 1.0 - r * 1.5;
    FragColor = vec4(r, g, 0.0, 1.0);
}
)";

class CannabolaApp
{
public:
    CannabolaApp(int width, int height, const char* title)
        : m_width(width),
        m_height(height),
        m_title(title)
    {
        InitWindow();
        InitGL();
        GenerateGeometry();
    }

    ~CannabolaApp()
    {
        if (m_VAO)
        {
            glDeleteVertexArrays(1, &m_VAO);
        }
        if (m_VBO)
        {
            glDeleteBuffers(1, &m_VBO);
        }
        if (m_window)
        {
            glfwDestroyWindow(m_window);
            glfwTerminate();
        }
    }

    void Run() const
    {
        while (!glfwWindowShouldClose(m_window))
        {
            if (glfwGetKey(m_window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            {
                glfwSetWindowShouldClose(m_window, GLFW_TRUE);
            }

            Render();

            glfwSwapBuffers(m_window);
            glfwPollEvents();
        }
    }

private:
    GLFWwindow* m_window = nullptr;
    int m_width, m_height;
    const char* m_title;
    
    std::unique_ptr<Program> m_shaderProgram;
    GLuint m_VAO = 0;
    GLuint m_VBO = 0;
    int m_vertexCount = 0;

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
            throw std::runtime_error("Failed to create GLFW window");
        }
        
        glfwMakeContextCurrent(m_window);
    }

    void InitGL()
    {
        glewExperimental = GL_TRUE;
        if (glewInit() != GLEW_OK)
        {
            throw std::runtime_error("Failed to initialize GLEW");
        }

        m_shaderProgram = std::make_unique<Program>(vertexShaderSource, fragmentShaderSource);

        glEnable(GL_MULTISAMPLE);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    }

    void GenerateGeometry()
    {
        std::vector<float> vertices;
        constexpr float step = M_PI / 1000.0f;

        for (float x = 0.0f; x <= 2.0f * M_PI; x += step)
        {
            vertices.push_back(x);
            vertices.push_back(0.0f);
            vertices.push_back(0.0f);
        }
        
        m_vertexCount = static_cast<int>(vertices.size() / 3);

        glGenVertexArrays(1, &m_VAO);
        glGenBuffers(1, &m_VBO);

        glBindVertexArray(m_VAO);

        glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), static_cast<void *>(nullptr));
        glEnableVertexAttribArray(0);
    }

    void Render() const
    {
        int fbWidth, fbHeight;
        glfwGetFramebufferSize(m_window, &fbWidth, &fbHeight);
        glViewport(0, 0, fbWidth, fbHeight);

        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(m_shaderProgram->GetId());

        glBindVertexArray(m_VAO);
        glDrawArrays(GL_LINE_STRIP, 0, m_vertexCount);
    }
};