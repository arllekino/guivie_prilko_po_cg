#pragma once
#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "../../../Utils/Graphics/Shader/Program.h"
#include "../Presentation/ArcanoidViewModel.h"

inline const char* vertexShader = R"(
    #version 330 core
    layout (location = 0) in vec3 aPos;
    layout (location = 1) in vec3 aNormal;
    layout (location = 2) in vec2 aTexCoord;

    out vec3 FragPos;
    out vec3 Normal;
    out vec2 TexCoord;

    uniform mat4 model;
    uniform mat4 view;
    uniform mat4 projection;

    void main()
    {
        FragPos = vec3(model * vec4(aPos, 1.0));
        Normal = mat3(model) * aNormal;
        TexCoord = aTexCoord;
        gl_Position = projection * view * vec4(FragPos, 1.0);
    }
)";

// https://habr.com/ru/articles/353054/
// модель Блинна-Фонга (про specular)

inline const char* fragmentShader = R"(
    #version 330 core
    out vec4 FragColor;

    in vec3 FragPos;
    in vec3 Normal;
    in vec2 TexCoord;

    uniform sampler2D texturePtr;
    uniform vec3 lightPos;
    uniform vec3 viewPos;
    uniform vec3 objectColor;

    void main()
    {
        vec3 ambient = 0.1 * vec3(1.0);
        vec3 lightDir = normalize(lightPos - FragPos);

        vec3 norm = normalize(Normal);
        float diff = max(dot(norm, lightDir), 0.0);
        vec3 diffuse = diff * vec3(1.0);

        vec3 viewDir = normalize(viewPos - FragPos);
        vec3 halfwayDir = normalize(lightDir + viewDir);
        float spec = pow(max(dot(norm, halfwayDir), 0.0), 16.0);
        vec3 specular = 0.6 * spec * vec3(1.0);

        vec4 texColor = texture(texturePtr, TexCoord);
        vec3 result = (ambient + diffuse + specular) * objectColor * texColor.rgb;
        FragColor = vec4(result, 1.0);
   }
)";

class ArcanoidView
{
public:
    explicit ArcanoidView(ArcanoidViewModel viewModel)
        : m_viewModel(std::move(viewModel))
    {
    }

    void Run()
    {
        InitWindow();
        LoadAssets();

        m_lastFrame = glfwGetTime();

        while (!glfwWindowShouldClose(m_window))
        {
            double currentFrame = glfwGetTime();
            double deltaTime = currentFrame - m_lastFrame;
            m_lastFrame = currentFrame;

            ProcessInput(deltaTime);
            m_viewModel.Update(deltaTime);
            RenderFrame();

            glfwPollEvents();
        }

        CleanUp();
    }

private:
    static constexpr int WINDOW_WIDTH = 1024;
    static constexpr int WINDOW_HEIGHT = 768;

    ArcanoidViewModel m_viewModel;
    GLFWwindow* m_window = nullptr;

    std::unique_ptr<Program> m_shaderProgram;
    GLuint m_cubeVAO = 0;
    GLuint m_ballVAO = 0;
    GLuint m_bgVAO = 0;
    int m_sphereIndicesCount = 0;

    GLuint m_texBrick = 0;
    GLuint m_texRacket = 0;
    GLuint m_texBall = 0;
    GLuint m_texBackground = 0;

    double m_lastFrame = 0.0;

    void InitWindow()
    {
        if (!glfwInit())
        {
            throw std::runtime_error("Failed to create window");
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

        m_window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "3D Arcanoid", nullptr, nullptr);
        if (!m_window)
        {
            glfwTerminate();
            throw std::runtime_error("Failed to create GLFW window");
        }

        glfwMakeContextCurrent(m_window);
        glewExperimental = GL_TRUE;
        if (glewInit() != GLEW_OK)
        {
            throw std::runtime_error("Failed to initialize GLEW");
        }

        glEnable(GL_DEPTH_TEST);
    }

    void LoadAssets()
    {
        m_shaderProgram = std::make_unique<Program>(vertexShader, fragmentShader);

        InitCube();
        InitSphere();
        InitBackground();

        m_texBrick = LoadTextureFromFile("/Users/miroslav.aktuganov/CLionProjects/cg/Lab5/Arcanoid/textures/breaks.jpeg");
        m_texBackground = LoadTextureFromFile("/Users/miroslav.aktuganov/CLionProjects/cg/Lab5/Arcanoid/textures/background.jpg");
        m_texRacket = LoadTextureFromFile("/Users/miroslav.aktuganov/CLionProjects/cg/Lab5/Arcanoid/textures/racket.jpeg");
        m_texBall = LoadTextureFromFile("/Users/miroslav.aktuganov/CLionProjects/cg/Lab5/Arcanoid/textures/ball.jpeg");
    }

    void CleanUp()
    {
        glDeleteVertexArrays(1, &m_bgVAO);
        glDeleteVertexArrays(1, &m_ballVAO);
        glDeleteVertexArrays(1, &m_cubeVAO);

        glDeleteTextures(1, &m_texBrick);
        glDeleteTextures(1, &m_texRacket);
        glDeleteTextures(1, &m_texBall);
        glDeleteTextures(1, &m_texBackground);
    }

    void ProcessInput(double deltaTime)
    {
        if (glfwGetKey(m_window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(m_window, GLFW_TRUE);
        }
        if (glfwGetKey(m_window, GLFW_KEY_SPACE) == GLFW_PRESS)
        {
            m_viewModel.Action();
        }
        if (glfwGetKey(m_window, GLFW_KEY_A) == GLFW_PRESS || glfwGetKey(m_window, GLFW_KEY_LEFT) == GLFW_PRESS)
        {
            m_viewModel.MoveRacketLeft(deltaTime);
        }
        if (glfwGetKey(m_window, GLFW_KEY_D) == GLFW_PRESS || glfwGetKey(m_window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        {
            m_viewModel.MoveRacketRight(deltaTime);
        }
    }

    void RenderFrame()
    {
        int frameBufferWidth, frameBufferHeight;
        glfwGetFramebufferSize(m_window, &frameBufferWidth, &frameBufferHeight);
        glViewport(0, 0, frameBufferWidth, frameBufferHeight);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(m_shaderProgram->GetId());

        glm::mat4 projection = glm::perspective(
            glm::radians(60.0f),
            static_cast<float>(frameBufferWidth) / static_cast<float>(frameBufferHeight),
            0.1f,
            100.0f
        );
        glm::vec3 cameraPos = glm::vec3(0.0f, -10.0f, 25.0f);
        glm::vec3 cameraTarget = glm::vec3(0.0f, 10.0f, 0.0f);
        glm::mat4 view = glm::lookAt(cameraPos, cameraTarget, glm::vec3(0.0f, 1.0f, 0.0f));

        glUniformMatrix4fv(
            glGetUniformLocation(
                m_shaderProgram->GetId(),
                "projection"
            ),
            1,
            GL_FALSE,
            glm::value_ptr(projection)
        );
        glUniformMatrix4fv(
            glGetUniformLocation(
                m_shaderProgram->GetId(),
                "view"
                ),
            1,
            GL_FALSE,
            glm::value_ptr(view)
        );

        glm::vec3 lightPos = glm::vec3(0.0f, 5.0f, 15.0f);
        glUniform3fv(
            glGetUniformLocation(
                m_shaderProgram->GetId(),
                "lightPos"
            ),
            1,
            glm::value_ptr(lightPos)
        );
        glUniform3fv(
            glGetUniformLocation(
                m_shaderProgram->GetId(),
                "viewPos"
            ),
            1,
            glm::value_ptr(cameraPos)
        );

        auto state = m_viewModel.GetState();

        RenderBackground();
        RenderField(state);
        RenderBonuses(state);
        RenderBullets(state);
        RenderRacket(state);
        RenderBalls(state);

        UpdateWindowTitle(state);

        glfwSwapBuffers(m_window);
    }

    void RenderBackground()
    {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, m_texBackground);

        auto modelBg = glm::mat4(1.0f);
        modelBg = glm::translate(modelBg, glm::vec3(0.0f, 10.0f, -0.5f));
        modelBg = glm::scale(modelBg, glm::vec3(16.0f, 22.0f, 1.0f));

        glUniformMatrix4fv(glGetUniformLocation(m_shaderProgram->GetId(), "model"), 1, GL_FALSE, glm::value_ptr(modelBg));
        glUniform3f(glGetUniformLocation(m_shaderProgram->GetId(), "objectColor"), 1.0f, 1.0f, 1.0f);
        glBindVertexArray(m_bgVAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void RenderField(const ArcanoidModel::StatePtr& state)
    {
        glBindTexture(GL_TEXTURE_2D, m_texBrick);
        glBindVertexArray(m_cubeVAO);

        double fieldWidth = state->fieldWidth;
        double fieldHeight = state->fieldHeight;
        double cubeWidth = state->cubeSize.width;
        double cubeHeight = state->cubeSize.height;
        double spacing = state->fieldSpacing;

        for (unsigned row = 0; row < state->field.size(); ++row)
        {
            for (unsigned col = 0; col < state->field[row].size(); ++col)
            {
                if (!state->field[row][col].has_value()) continue;

                double x = -fieldWidth / 2 + col * (cubeWidth + spacing) + cubeWidth / 2;
                double y = fieldHeight - (row * (cubeHeight + spacing) + cubeHeight / 2);

                glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(x, y, 0.5f));
                model = glm::scale(model, glm::vec3(cubeWidth, cubeHeight, 1.0f));

                glm::vec3 color = GetColorVec(state->field[row][col]->color);
                if (state->field[row][col]->hp > 1)
                {
                    color *= 0.5f;
                }

                glUniformMatrix4fv(glGetUniformLocation(m_shaderProgram->GetId(), "model"), 1, GL_FALSE, glm::value_ptr(model));
                glUniform3fv(glGetUniformLocation(m_shaderProgram->GetId(), "objectColor"), 1, glm::value_ptr(color));
                glDrawArrays(GL_TRIANGLES, 0, 36);
            }
        }
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void RenderBonuses(const ArcanoidModel::StatePtr& state)
    {
        glBindTexture(GL_TEXTURE_2D, m_texBall);
        auto time = static_cast<float>(glfwGetTime());
        for (const auto& bonus : state->bonuses)
        {
            glm::mat4 mBon = glm::translate(glm::mat4(1.0f), glm::vec3(bonus.position.x, bonus.position.y, 0.5f));
            mBon = glm::rotate(mBon, time * 3.0f, glm::vec3(0.0f, 1.0f, 0.0f));
            mBon = glm::rotate(mBon, time * 2.0f, glm::vec3(1.0f, 0.0f, 0.0f));
            mBon = glm::scale(mBon, glm::vec3(static_cast<float>(bonus.size)));

            glUniformMatrix4fv(glGetUniformLocation(m_shaderProgram->GetId(), "model"), 1, GL_FALSE, glm::value_ptr(mBon));
            glm::vec3 bColor = GetBonusColor(bonus.type);
            glUniform3fv(glGetUniformLocation(m_shaderProgram->GetId(), "objectColor"), 1, glm::value_ptr(bColor));
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }
    }

    void RenderBullets(const ArcanoidModel::StatePtr& state)
    {
        glBindTexture(GL_TEXTURE_2D, m_texBackground);
        for (const auto& bullet : state->bullets)
        {
            glm::mat4 mBul = glm::translate(glm::mat4(1.0f), glm::vec3(bullet.position.x, bullet.position.y, 0.5f));
            mBul = glm::scale(mBul, glm::vec3(bullet.width, bullet.height, 0.2f));

            glUniformMatrix4fv(glGetUniformLocation(m_shaderProgram->GetId(), "model"), 1, GL_FALSE, glm::value_ptr(mBul));
            glUniform3f(glGetUniformLocation(m_shaderProgram->GetId(), "objectColor"), 1.0f, 0.8f, 0.0f);
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void RenderRacket(const ArcanoidModel::StatePtr& state)
    {
        glBindTexture(GL_TEXTURE_2D, m_texRacket);
        double currentRacketWidth = state->racket.width * state->racketWidthMult;
        glm::mat4 modelRacket = glm::translate(glm::mat4(1.0f), glm::vec3(state->racket.position.x, state->racket.position.y, 0.5f));
        modelRacket = glm::scale(modelRacket, glm::vec3(currentRacketWidth, state->racket.height, 1.0f));

        glUniformMatrix4fv(glGetUniformLocation(m_shaderProgram->GetId(), "model"), 1, GL_FALSE, glm::value_ptr(modelRacket));
        glUniform3f(glGetUniformLocation(m_shaderProgram->GetId(), "objectColor"), 0.8f, 0.4f, 0.1f);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        if (state->canShoot)
        {
            glBindTexture(GL_TEXTURE_2D, m_texBall);

            glm::mat4 сannonL = glm::translate(glm::mat4(1.0f), glm::vec3(state->racket.position.x - currentRacketWidth / 2 + 0.2, state->racket.position.y + 0.3, 0.5f));
            сannonL = glm::scale(сannonL, glm::vec3(0.15f, 0.6f, 0.5f));
            glUniformMatrix4fv(glGetUniformLocation(m_shaderProgram->GetId(), "model"), 1, GL_FALSE, glm::value_ptr(сannonL));
            glUniform3f(glGetUniformLocation(m_shaderProgram->GetId(), "objectColor"), 0.5f, 0.5f, 0.5f);
            glDrawArrays(GL_TRIANGLES, 0, 36);

            glm::mat4 сannonR = glm::translate(glm::mat4(1.0f), glm::vec3(state->racket.position.x + currentRacketWidth / 2 - 0.2, state->racket.position.y + 0.3, 0.5f));
            сannonR = glm::scale(сannonR, glm::vec3(0.15f, 0.6f, 0.5f));
            glUniformMatrix4fv(glGetUniformLocation(m_shaderProgram->GetId(), "model"), 1, GL_FALSE, glm::value_ptr(сannonR));
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void RenderBalls(const ArcanoidModel::StatePtr& state)
    {
        glBindTexture(GL_TEXTURE_2D, m_texBall);
        glBindVertexArray(m_ballVAO);
        auto time = static_cast<float>(glfwGetTime());

        for (const auto& ball : state->balls)
        {
            glm::mat4 modelBall = glm::translate(glm::mat4(1.0f), glm::vec3(ball.position.x, ball.position.y, 0.5f));

            auto rollAngleX = static_cast<float>(-ball.position.y / ball.radius);
            auto rollAngleY = static_cast<float>(-ball.position.x / ball.radius);

            modelBall = glm::rotate(modelBall, rollAngleY, glm::vec3(0.0f, 1.0f, 0.0f));
            modelBall = glm::rotate(modelBall, rollAngleX, glm::vec3(1.0f, 0.0f, 0.0f));
            // modelBall = glm::rotate(modelBall, time * 2.0f, glm::vec3(0.0f, 0.0f, 1.0f));

            modelBall = glm::scale(modelBall, glm::vec3(static_cast<float>(ball.radius)));

            glUniformMatrix4fv(glGetUniformLocation(m_shaderProgram->GetId(), "model"), 1, GL_FALSE, glm::value_ptr(modelBall));
            glUniform3f(glGetUniformLocation(m_shaderProgram->GetId(), "objectColor"), 1.0f, 1.0f, 1.0f);
            glDrawElements(GL_TRIANGLES, m_sphereIndicesCount, GL_UNSIGNED_INT, nullptr);
        }

        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void UpdateWindowTitle(const ArcanoidModel::StatePtr& state)
    {
        std::string title = "3D Arcanoid | Lvl: " + std::to_string(state->level)
            + " | Score: " + std::to_string(state->score)
            + " | Lives: " + std::to_string(state->lives);

        if (state->racketWidthMult > 1.0)
        {
            title += " [ EXPAND ]";
        }
        if (state->racketWidthMult < 1.0)
        {
            title += " [ SHRINK ]";
        }
        if (state->ballSpeedMult > 1.0)
        {
            title += " [ FAST ]";
        }
        if (state->ballSpeedMult < 1.0)
        {
            title += " [ SLOW ]";
        }
        if (state->canStick)
        {
            title += " [ STICKY ]";
        }
        if (state->canShoot)
        {
            title += " [ SHOOT ]";
        }

        if (state->lives == 0)
        {
            title += " GAME OVER ";
        }

        glfwSetWindowTitle(m_window, title.c_str());
    }

    void InitCube()
    {
        float vertices[] = {
            -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,
             0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.0f,
             0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
             0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
            -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 1.0f,
            -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,

            -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 0.0f,
             0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 0.0f,
             0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 1.0f,
             0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 1.0f,
            -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 1.0f,
            -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 0.0f,

            -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
            -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
            -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
            -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
            -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
            -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,

             0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
             0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
             0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
             0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
             0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
             0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,

            -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,
             0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 1.0f,
             0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
             0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
            -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 0.0f,
            -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,

            -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f,
             0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 1.0f,
             0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
             0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
            -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 0.0f,
            -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f
        };
        GLuint vbo;
        glGenVertexArrays(1, &m_cubeVAO);
        glGenBuffers(1, &vbo);
        glBindVertexArray(m_cubeVAO);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), static_cast<void *>(nullptr));
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void *>(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void *>(6 * sizeof(float)));
        glEnableVertexAttribArray(2);
    }

    void InitBackground()
    {
        float vertices[] = {
            -1.0f, -1.0f, 0.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f,
             1.0f, -1.0f, 0.0f,  0.0f, 0.0f, 1.0f,  10.0f, 0.0f,
             1.0f,  1.0f, 0.0f,  0.0f, 0.0f, 1.0f,  10.0f, 10.0f,

             1.0f,  1.0f, 0.0f,  0.0f, 0.0f, 1.0f,  10.0f, 10.0f,
            -1.0f,  1.0f, 0.0f,  0.0f, 0.0f, 1.0f,  0.0f, 10.0f,
            -1.0f, -1.0f, 0.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f,
        };
        GLuint vbo;
        glGenVertexArrays(1, &m_bgVAO);
        glGenBuffers(1, &vbo);
        glBindVertexArray(m_bgVAO);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), static_cast<void*>(nullptr));
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void*>(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void*>(6 * sizeof(float)));
        glEnableVertexAttribArray(2);
    }

    void InitSphere()
    {
        std::vector<float> vertices;
        std::vector<unsigned int> indices;
        constexpr unsigned int xSegments = 32;
        constexpr unsigned int ySegments = 32;

        for (unsigned int x = 0; x <= xSegments; ++x)
        {
            for (unsigned int y = 0; y <= ySegments; ++y)
            {
                float xSegment = static_cast<float>(x) / static_cast<float>(xSegments);
                float ySegment = static_cast<float>(y) / static_cast<float>(ySegments);
                auto xPos = static_cast<float>(std::cos(xSegment * 2.0f * M_PI) * std::sin(ySegment * M_PI));
                auto yPos = static_cast<float>(std::cos(ySegment * M_PI));
                auto zPos = static_cast<float>(std::sin(xSegment * 2.0f * M_PI) * std::sin(ySegment * M_PI));

                vertices.push_back(xPos);
                vertices.push_back(yPos);
                vertices.push_back(zPos);

                vertices.push_back(xPos);
                vertices.push_back(yPos);
                vertices.push_back(zPos);

                vertices.push_back(xSegment);
                vertices.push_back(ySegment);
            }
        }
        for (unsigned int y = 0; y < ySegments; ++y)
        {
            for (unsigned int x = 0; x < xSegments; ++x)
            {
                indices.push_back((y + 1) * (xSegments + 1) + x);
                indices.push_back(y * (xSegments + 1) + x);
                indices.push_back(y * (xSegments + 1) + x + 1);

                indices.push_back((y + 1) * (xSegments + 1) + x);
                indices.push_back(y * (xSegments + 1) + x + 1);
                indices.push_back((y + 1) * (xSegments + 1) + x + 1);
            }
        }

        m_sphereIndicesCount = static_cast<int>(indices.size());
        GLuint vbo, elementBO;

        glGenVertexArrays(1, &m_ballVAO);
        glGenBuffers(1, &vbo);
        glGenBuffers(1, &elementBO);
        glBindVertexArray(m_ballVAO);

        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), &vertices[0], GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, elementBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), static_cast<void*>(nullptr));
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void*>(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void*>(6 * sizeof(float)));
        glEnableVertexAttribArray(2);
    }

    static glm::vec3 GetBonusColor(const BonusType type)
    {
        switch(type)
        {
            case BonusType::LIFE:
                return {1.0f, 0.2f, 0.2f};
            case BonusType::SLOW:
                return {0.2f, 0.2f, 1.0f};
            case BonusType::FAST:
                return {1.0f, 0.5f, 0.0f};
            case BonusType::EXPAND:
                return {0.2f, 1.0f, 0.2f};
            case BonusType::SHRINK:
                return {0.5f, 0.0f, 0.0f};
            case BonusType::STICKY:
                return {1.0f, 1.0f, 0.2f};
            case BonusType::SHOOT:
                return {0.8f, 0.2f, 0.8f};
            default:
                return {1.0f, 1.0f, 1.0f};
        }
    }

    static glm::vec3 GetColorVec(const CubeColor c)
    {
        switch(c) {
            case CubeColor::RED:
                return {1.0f, 0.2f, 0.2f};
            case CubeColor::GREEN:
                return {0.2f, 1.0f, 0.2f};
            case CubeColor::BLUE:
                return {0.2f, 0.2f, 1.0f};
            case CubeColor::WHITE:
                return {0.9f, 0.9f, 0.9f};
            case CubeColor::BLACK:
                return {0.2f, 0.2f, 0.2f};
            case CubeColor::YELLOW:
                return {1.0f, 1.0f, 0.2f};
            case CubeColor::PINK:
                return {1.0f, 0.4f, 0.8f};
            default:
                return {1.0f, 1.0f, 1.0f};
        }
    }

    static GLuint LoadTextureFromFile(const std::string& filePath)
    {
        GLuint textureId;
        glGenTextures(1, &textureId);

        int width, height, nrComponents;
        stbi_set_flip_vertically_on_load(true);

        unsigned char* data = stbi_load(filePath.c_str(), &width, &height, &nrComponents, 4);
        if (data)
        {
            GLenum format = GL_RGBA;
            glBindTexture(GL_TEXTURE_2D, textureId);
            glTexImage2D(GL_TEXTURE_2D, 0, static_cast<GLint>(format), width, height, 0, format, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

            stbi_image_free(data);
        }
        else
        {
            std::cerr << "Failed to load texture: " << filePath << std::endl;
            stbi_image_free(data);
        }
        return textureId;
    }
};