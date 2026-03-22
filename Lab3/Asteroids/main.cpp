#include <GLFW/glfw3.h>
#include <string>

#include "Renderer.h"
#include "GameViewModel.h"
#include "AudioManager.h"

constexpr int WINDOW_WIDTH = 800;
constexpr int WINDOW_HEIGHT = 600;
const std::string BLASTER_SOUND_PATH = "/Users/miroslav.aktuganov/CLionProjects/cg/Lab3/Asteroids/Sound/blaster_sound.mov";
const std::string STONE_DESTRUCTION_SOUND_PATH = "/Users/miroslav.aktuganov/CLionProjects/cg/Lab3/Asteroids/Sound/stone_destruction.mp3";
const std::string SHIP_DESTRUCTION_SOUND_PATH = "/Users/miroslav.aktuganov/CLionProjects/cg/Lab3/Asteroids/Sound/yoda_scream.mp3";

int main()
{
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

    GLFWwindow* window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Asteroids", nullptr, nullptr);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    Renderer renderer(WINDOW_WIDTH, WINDOW_HEIGHT);
    GameViewModel viewModel(WINDOW_WIDTH, WINDOW_HEIGHT);
    AudioManager audioManager;

    float deltaTime = 0.0f;
    float lastFrame = 0.0f;
    bool spacePressedLastFrame = false;

    while (!glfwWindowShouldClose(window))
    {
        const auto currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        int frameBufferWidth, frameBufferHeight;
        glfwGetFramebufferSize(window, &frameBufferWidth, &frameBufferHeight);
        glViewport(0, 0, frameBufferWidth, frameBufferHeight);

        glfwPollEvents();
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(window, true);
        }

        viewModel.OnInputThrust(glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS);
        viewModel.OnInputLeft(glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS);
        viewModel.OnInputRight(glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS);

        bool spacePressed = (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS);
        if (spacePressed && !spacePressedLastFrame)
        {
            viewModel.OnInputFire();
        }
        spacePressedLastFrame = spacePressed;

        if (glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_PRESS)
        {
            viewModel.OnInputRestart();
        }

        viewModel.Update(deltaTime * 60.0f);
        glfwSetWindowTitle(window, viewModel.GetWindowTitle().c_str());

        for (const auto& event : viewModel.ConsumeEvents())
        {
            if (event == GameModel::GameEvent::PLAYER_FIRED)
            {
                audioManager.PlaySound(BLASTER_SOUND_PATH);
            }
            else if (event == GameModel::GameEvent::ASTEROID_DESTROYED)
            {
                audioManager.PlaySound(STONE_DESTRUCTION_SOUND_PATH);
            }
            else if (event == GameModel::GameEvent::SHIP_DESTROYED)
            {
                audioManager.PlaySound(SHIP_DESTRUCTION_SOUND_PATH);
            }
        }

        renderer.Clear();
        for (const auto& item : viewModel.GetRenderItems())
        {
            if (item.type == RenderItem::Type::POLYGON)
            {
                renderer.DrawPolygon(item.vertices, item.position, item.angle, item.scale, item.color);
            }
            else if (item.type == RenderItem::Type::LINE)
            {
                renderer.DrawLine(item.position, item.endPosition, item.color);
            }
        }

        glfwSwapBuffers(window);
    }

    glfwTerminate();
    return 0;
}