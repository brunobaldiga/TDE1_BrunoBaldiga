#include "Scene2.h"
Scene2::Scene2() : ExerciseScene({0,7,20},-90,-12)
{
    cube.generateCube(1); cube.setupBuffers();
    ground.generatePlane(20,12); ground.setupBuffers();
    std::cout << "Exercicio 2: cinco pilhas, dez cubos por pilha, um cubo por segundo\n";
}
void Scene2::AddCube()
{
    std::vector<size_t> available;
    for (size_t i=0;i<piles.size();++i) if (piles[i].size()<10) available.push_back(i);
    if (available.empty()) {
        for (auto& pile:piles) pile.clear();
        for (size_t i=0;i<piles.size();++i) available.push_back(i);
    }
    std::uniform_int_distribution<size_t> choose(0,available.size()-1);
    std::uniform_real_distribution<float> color(0.1f,1.0f);
    piles[available[choose(random)]].push_back({color(random),color(random),color(random)});
}
void Scene2::DrawScene(float deltaTime)
{
    elapsed += deltaTime;
    while (elapsed>=1.0) { elapsed-=1.0; AddCube(); }
    BeginFrame();
    Material(glm::mat4(1),{0.18f,0.21f,0.27f}); ground.render();
    for (size_t i=0;i<piles.size();++i)
        for (size_t j=0;j<piles[i].size();++j) {
            Material(glm::translate(glm::mat4(1),glm::vec3((float(i)-2)*2.5f,float(j)+0.5f,0)),piles[i][j]);
            cube.render();
        }
    ImGui::SetNextWindowPos(ImVec2(12,12), ImGuiCond_Always);
    ImGui::Begin("Exercicio 2", nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoInputs);
    ImGui::TextUnformatted("Um cubo por segundo | Reinicia apos completar 50 cubos");
    for (size_t i=0;i<piles.size();++i)
        ImGui::Text("Pilha %d: %d / 10",int(i+1),int(piles[i].size()));
    ImGui::End();
}
