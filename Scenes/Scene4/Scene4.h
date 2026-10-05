#pragma once
#include "Scenes/Common/ExerciseScene.h"
#include "Scenes/Common/ExerciseMesh.h"
class Scene4 : public ExerciseScene
{
    ExerciseMesh house;
    CPrimitives ground;
public:
    Scene4();
    void DrawScene(float deltaTime) override;
};
