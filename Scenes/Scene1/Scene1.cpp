#include "Scene1.h"
#include <cmath>

Scene1::Scene1()
    : camera(glm::vec3(0.0f, 5.0f, 15.0f), glm::vec3(0, 1, 0), -90.0f, -12.0f)
{
    shader.LoadShader("Primitives", "Scenes/Scene1/primitives.vert", "Scenes/Scene1/primitives.frag");
    sphere.generateSphere(1.0f, 48, 32);
    cylinder.generateCylinder(1.0f, 1.0f, 48);
    cone.generateCone(1.0f, 1.0f, 48);
    ground.generatePlane(26.0f, 26.0f);
    sphere.setupBuffers();
    cylinder.setupBuffers();
    cone.setupBuffers();
    ground.setupBuffers();
    std::cout << "Exercicio 1: arvores e boneco de neve\n"
        << "WASD: mover | Q/E: descer/subir | Mouse: olhar | R: restaurar camera\n"
        << "0: cena base | 1: exercicio 1 | ESC: sair\n";
}

void Scene1::DrawPrimitive(CPrimitives& primitive, const glm::mat4& parent,
    const glm::vec3& position, const glm::vec3& scale, const glm::vec3& color)
{
    shader.SetMat4("model", glm::scale(glm::translate(parent, position), scale));
    shader.SetVec3("objectColor", color);
    primitive.render();
}

void Scene1::DrawTree(const glm::vec3& position, const glm::vec3& scale)
{
    const glm::mat4 tree = glm::scale(glm::translate(glm::mat4(1.0f), position), scale);
    DrawPrimitive(cylinder, tree, {0, 0.75f, 0}, {0.23f, 1.5f, 0.23f}, {0.65f, 0.27f, 0.06f});
    DrawPrimitive(cone, tree, {0, 2.1f, 0}, {1.3f, 2.2f, 1.3f}, {0.02f, 0.40f, 0.04f});
    DrawPrimitive(cone, tree, {0, 3.1f, 0}, {1.1f, 2.2f, 1.1f}, {0.03f, 0.58f, 0.05f});
    DrawPrimitive(cone, tree, {0, 4.1f, 0}, {0.85f, 2.2f, 0.85f}, {0.08f, 0.74f, 0.06f});
}

void Scene1::DrawSnowman()
{
    const float angle = 22.5f * static_cast<float>(std::sin(animationTime * 2.0));
    glm::mat4 body = glm::translate(glm::mat4(1.0f), glm::vec3(1.5f, 1.0f, 1.5f));
    body = glm::rotate(body, glm::radians(angle), glm::vec3(0, 0, 1));
    const glm::vec3 snow(0.94f, 0.97f, 1.0f);
    DrawPrimitive(sphere, body, {0, 0, 0}, {1, 1, 1}, snow);
    DrawPrimitive(sphere, body, {0, 1.35f, 0}, {0.72f, 0.72f, 0.72f}, snow);
    DrawPrimitive(sphere, body, {0, 2.38f, 0}, {0.5f, 0.5f, 0.5f}, snow);
    for (float x : {-0.18f, 0.18f})
        DrawPrimitive(sphere, body, {x, 2.49f, 0.45f}, {0.075f, 0.075f, 0.075f}, {0.015f, 0.015f, 0.02f});
    for (float y : {1.13f, 1.52f})
        DrawPrimitive(sphere, body, {0, y, 0.69f}, {0.10f, 0.10f, 0.07f}, {0.9f, 0.02f, 0.02f});
    const glm::mat4 nose = glm::rotate(glm::translate(body, glm::vec3(0, 2.35f, 0.65f)),
        glm::radians(90.0f), glm::vec3(1, 0, 0));
    DrawPrimitive(cone, nose, {0, 0, 0}, {0.10f, 0.40f, 0.10f}, {1.0f, 0.35f, 0.02f});
    DrawPrimitive(cylinder, body, {0, 2.86f, 0}, {0.65f, 0.10f, 0.65f}, {0.10f, 0.06f, 0.85f});
    DrawPrimitive(cylinder, body, {0, 3.13f, 0}, {0.38f, 0.48f, 0.38f}, {0.14f, 0.08f, 0.95f});
}

void Scene1::DrawScene(float deltaTime)
{
    animationTime += deltaTime;
    glClearColor(0.015f, 0.025f, 0.055f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    const float aspect = viewport[2] > 0 && viewport[3] > 0 ? float(viewport[2]) / float(viewport[3]) : ASPECT_RATIO;
    shader.Use("Primitives");
    shader.SetMat4("projection", glm::perspective(glm::radians(camera.Zoom), aspect, Z_NEAR, Z_FAR));
    shader.SetMat4("view", camera.GetViewMatrix());
    DrawPrimitive(ground, glm::mat4(1), {0, 0, 0}, {1, 1, 1}, {0.95f, 0.96f, 1});
    DrawTree({-4.0f, 0, 2.0f}, {1.0f, 1.15f, 1.0f});
    DrawTree({-6.0f, 0, -2.0f}, {1.1f, 1.3f, 1.1f});
    DrawTree({-3.2f, 0, -4.0f}, {1, 1.1f, 1});
    DrawTree({0, 0, -5.5f}, {1.1f, 1.3f, 1.1f});
    DrawTree({3.5f, 0, -4.5f}, {0.9f, 1.15f, 0.9f});
    DrawTree({6.0f, 0, -1.5f}, {1.1f, 1.3f, 1.1f});
    DrawSnowman();
}

void Scene1::ProcessSceneInput(GLFWwindow* window, float deltaTime)
{
    (void)window;
    InputManager& input = InputManager::GetInstance();
    if (input.IsKeyJustPressed(GLFW_KEY_R))
        camera = CCamera(glm::vec3(0, 5, 15), glm::vec3(0, 1, 0), -90.0f, -12.0f);
    camera.MovementSpeed = input.IsKeyPressed(GLFW_KEY_LEFT_SHIFT) ? SPEED_MULTIPLIER : SPEED;
    if (input.IsKeyPressed(GLFW_KEY_W)) camera.ProcessKeyboard(FORWARD, deltaTime);
    if (input.IsKeyPressed(GLFW_KEY_S)) camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (input.IsKeyPressed(GLFW_KEY_A)) camera.ProcessKeyboard(LEFT, deltaTime);
    if (input.IsKeyPressed(GLFW_KEY_D)) camera.ProcessKeyboard(RIGHT, deltaTime);
    if (input.IsKeyPressed(GLFW_KEY_Q)) camera.ProcessKeyboard(DOWN, deltaTime);
    if (input.IsKeyPressed(GLFW_KEY_E)) camera.ProcessKeyboard(UP, deltaTime);
    const glm::vec2 mouse = input.GetMouseDelta();
    camera.ProcessMouseMovement(mouse.x, mouse.y);
    camera.ProcessMouseScroll(input.GetScrollOffset());
}
