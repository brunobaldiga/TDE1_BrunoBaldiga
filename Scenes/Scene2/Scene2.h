#pragma once
#include "Scenes/Common/ExerciseScene.h"
#include <array>
#include <random>

class Scene2 : public ExerciseScene
{
    std::array<std::vector<glm::vec3>,5> piles;
    std::mt19937 random{std::random_device{}()};
    double elapsed = 0;
    CPrimitives cube, ground;
    void AddCube();
public:
    Scene2();
    void DrawScene(float deltaTime) override;
};
