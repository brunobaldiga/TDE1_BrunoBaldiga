#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include <unordered_map>
#include "Engine/CShader.h"
#include "Engine/CPrimitives.h"
#include "Engine/CTextures.h"

class ExerciseScene : public CSceneBase
{
protected:
    CCamera camera;
    CShader shader;
    CTextures textures;
    glm::vec3 initialPosition;
    float initialYaw, initialPitch;
    ExerciseScene(glm::vec3 position, float yaw, float pitch)
        : camera(position, glm::vec3(0, 1, 0), yaw, pitch),
          initialPosition(position), initialYaw(yaw), initialPitch(pitch)
    {
        shader.LoadShader("Exercise", "Scenes/Common/exercise.vert", "Scenes/Common/exercise.frag");
    }
    void BeginFrame()
    {
        glClearColor(0.01f, 0.015f, 0.025f, 1);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        GLint viewport[4]; glGetIntegerv(GL_VIEWPORT, viewport);
        float aspect = viewport[2] > 0 && viewport[3] > 0 ? float(viewport[2]) / viewport[3] : ASPECT_RATIO;
        shader.Use("Exercise");
        shader.SetMat4("projection", glm::perspective(glm::radians(camera.Zoom), aspect, Z_NEAR, Z_FAR));
        shader.SetMat4("view", camera.GetViewMatrix());
        shader.SetInt("Texture0", 0);
        glActiveTexture(GL_TEXTURE0);
    }
    void Material(const glm::mat4& model, glm::vec3 color, int texture = -1, float repeat = 1)
    {
        shader.SetMat4("model", model);
        shader.SetVec3("objectColor", color);
        shader.SetBool("textured", texture >= 0);
        shader.SetFloat("uvRepeat", repeat);
        if (texture >= 0) textures.ApplyTexture(static_cast<unsigned int>(texture));
    }
public:
    void ProcessSceneInput(GLFWwindow*, float deltaTime) override
    {
        auto& input = InputManager::GetInstance();
        if (input.IsKeyJustPressed(GLFW_KEY_R))
            camera = CCamera(initialPosition, glm::vec3(0, 1, 0), initialYaw, initialPitch);
        camera.MovementSpeed = input.IsKeyPressed(GLFW_KEY_LEFT_SHIFT) ? SPEED_MULTIPLIER : SPEED;
        if (input.IsKeyPressed(GLFW_KEY_W)) camera.ProcessKeyboard(FORWARD, deltaTime);
        if (input.IsKeyPressed(GLFW_KEY_S)) camera.ProcessKeyboard(BACKWARD, deltaTime);
        if (input.IsKeyPressed(GLFW_KEY_A)) camera.ProcessKeyboard(LEFT, deltaTime);
        if (input.IsKeyPressed(GLFW_KEY_D)) camera.ProcessKeyboard(RIGHT, deltaTime);
        if (input.IsKeyPressed(GLFW_KEY_Q)) camera.ProcessKeyboard(DOWN, deltaTime);
        if (input.IsKeyPressed(GLFW_KEY_E)) camera.ProcessKeyboard(UP, deltaTime);
        auto mouse = input.GetMouseDelta();
        camera.ProcessMouseMovement(mouse.x, mouse.y);
        camera.ProcessMouseScroll(input.GetScrollOffset());
    }
};
