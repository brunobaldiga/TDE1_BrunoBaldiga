#include "Scene4.h"
Scene4::Scene4() : ExerciseScene({-24,17,32},-53,-18)
{
    house.LoadHouse("exercises/Exer4/Casa.txt");
    house.Upload();
    textures.LoadTextureMipMap(0,"exercises/Exer4/CasaTex.jpg");
    textures.LoadTextureMipMap(1,"exercises/Exer3/grama.bmp");
    ground.generatePlane(70,70); ground.setupBuffers();
}
void Scene4::DrawScene(float)
{
    BeginFrame();
    Material(glm::translate(glm::mat4(1),glm::vec3(0,-0.02f,0)),glm::vec3(1),1,24); ground.render();
    Material(glm::mat4(1),glm::vec3(1),0); house.Draw();
}
