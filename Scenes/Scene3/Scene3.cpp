#include "Scene3.h"
Scene3::Scene3() : ExerciseScene({-1,4.5f,18},-90,-8)
{
    textures.LoadTextureMipMap(0,"exercises/Exer3/CasaAtlas.jpg");
    textures.LoadTextureMipMap(1,"exercises/Exer3/CRATE.BMP");
    textures.LoadTextureMipMap(2,"exercises/Exer3/grama.bmp");
    ground.generatePlane(40,40); ground.setupBuffers();
    cube.generateCube(1); cube.setupBuffers();
    house.Quad({-7,0,1},{-3,0,1},{-3,3,1},{-7,3,1},{0.5f,0},{1,0.5f});
    house.Quad({-3,0,1},{1,0,1},{1,3,1},{-3,3,1},{0,0.5f},{0.5f,1});
    house.Quad({-7,0,-3},{-7,0,1},{-7,3,1},{-7,3,-3},{0.5f,0},{1,0.5f});
    house.Quad({1,0,1},{1,0,-3},{1,3,-3},{1,3,1},{0,0},{0.5f,0.5f});
    house.Quad({1,0,-3},{-7,0,-3},{-7,3,-3},{1,3,-3},{0,0},{0.5f,0.5f});
    house.Quad({-7.5f,3,1.5f},{1.5f,3,1.5f},{1.5f,4.6f,-1},{-7.5f,4.6f,-1},{0.5f,0.5f},{1,1});
    house.Quad({1.5f,3,-3.5f},{-7.5f,3,-3.5f},{-7.5f,4.6f,-1},{1.5f,4.6f,-1},{0.5f,0.5f},{1,1});
    house.Triangle({-7,3,1},{-7,4.6f,-1},{-7,3,-3},{0,0},{0.25f,0.5f},{0.5f,0});
    house.Triangle({1,3,-3},{1,4.6f,-1},{1,3,1},{0,0},{0.25f,0.5f},{0.5f,0});
    house.Upload();
}
void Scene3::DrawScene(float)
{
    BeginFrame();
    Material(glm::mat4(1),glm::vec3(1),2,16); ground.render();
    Material(glm::mat4(1),glm::vec3(1),0); house.Draw();
    const glm::vec3 positions[]={{3,0.5f,2},{4.5f,1,1},{7.0f,1.5f,0}};
    const float sizes[]={1,2,3};
    for(int i=0;i<3;++i) {
        Material(glm::scale(glm::translate(glm::mat4(1),positions[i]),glm::vec3(sizes[i])),glm::vec3(1),1);
        cube.render();
    }
}
