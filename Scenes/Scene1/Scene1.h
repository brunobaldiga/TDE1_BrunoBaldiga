#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CPrimitives.h"
#include <unordered_map>
#include "Engine/CShader.h"

class Scene1 : public CSceneBase
{
public:
    Scene1();
    void DrawScene(float deltaTime) override;
    void ProcessSceneInput(GLFWwindow* window, float deltaTime) override;

private:
    CCamera camera;
    CShader shader;
    CPrimitives sphere, cylinder, cone, ground;
    double animationTime = 0.0;
    void DrawPrimitive(CPrimitives& primitive, const glm::mat4& parent,
        const glm::vec3& position, const glm::vec3& scale, const glm::vec3& color);
    void DrawTree(const glm::vec3& position, const glm::vec3& scale);
    void DrawSnowman();
};
