#pragma once
#include "Scenes/Common/ExerciseScene.h"
#include "Scenes/Common/ExerciseMesh.h"
class Scene3 : public ExerciseScene
{
    ExerciseMesh house;
    CPrimitives ground, cube;
public:
    Scene3();
    void DrawScene(float deltaTime) override;
};
