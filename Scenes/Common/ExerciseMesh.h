#pragma once
#include "Engine/CSceneBase.h"
#include <cstddef>
#include <stdexcept>
#include <fstream>
#include <sstream>
#include <iterator>
#include <cmath>

struct ExerciseVertex { glm::vec3 position; glm::vec3 normal; glm::vec2 uv; };

class ExerciseMesh
{
    GLuint vao = 0, vbo = 0;
    GLsizei count = 0;
public:
    std::vector<ExerciseVertex> vertices;
    ExerciseMesh() = default;
    ExerciseMesh(const ExerciseMesh&) = delete;
    ExerciseMesh& operator=(const ExerciseMesh&) = delete;
    ~ExerciseMesh() { if (vbo) glDeleteBuffers(1, &vbo); if (vao) glDeleteVertexArrays(1, &vao); }
    void Triangle(glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec2 u, glm::vec2 v, glm::vec2 w)
    {
        glm::vec3 n = glm::cross(b-a, c-a);
        if (glm::length(n) < 0.000001f) throw std::runtime_error("Triangulo degenerado");
        n = glm::normalize(n);
        vertices.push_back({a,n,u}); vertices.push_back({b,n,v}); vertices.push_back({c,n,w});
    }
    void Quad(glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d, glm::vec2 minUV, glm::vec2 maxUV)
    {
        Triangle(a,b,c,minUV,{maxUV.x,minUV.y},maxUV);
        Triangle(a,c,d,minUV,maxUV,{minUV.x,maxUV.y});
    }
    void LoadHouse(const char* path)
    {
        std::ifstream file(path);
        if (!file) throw std::runtime_error(std::string("Nao foi possivel abrir ") + path);
        std::string data((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        for (char& ch : data) if (ch == ',') ch = ' ';
        std::istringstream stream(data);
        std::vector<float> values;
        float value;
        while (stream >> value) {
            if (!std::isfinite(value)) throw std::runtime_error("Coordenada invalida em Casa.txt");
            values.push_back(value);
        }
        if (!stream.eof() || values.empty() || values.size() % 15 != 0)
            throw std::runtime_error("Formato invalido em Casa.txt: esperado XYZ, UV, em triangulos");
        vertices.clear();
        for (size_t i=0; i<values.size(); i+=15)
            Triangle({values[i],values[i+1],values[i+2]},
                {values[i+5],values[i+6],values[i+7]}, {values[i+10],values[i+11],values[i+12]},
                {values[i+3],values[i+4]}, {values[i+8],values[i+9]}, {values[i+13],values[i+14]});
        std::cout << "Casa.txt: " << vertices.size()/3 << " triangulos carregados\n";
    }
    void Upload()
    {
        if (!vao) glGenVertexArrays(1, &vao);
        if (!vbo) glGenBuffers(1, &vbo);
        glBindVertexArray(vao); glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, vertices.size()*sizeof(ExerciseVertex), vertices.data(), GL_STATIC_DRAW);
        glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(ExerciseVertex),(void*)offsetof(ExerciseVertex,position));
        glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,sizeof(ExerciseVertex),(void*)offsetof(ExerciseVertex,normal));
        glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,sizeof(ExerciseVertex),(void*)offsetof(ExerciseVertex,uv));
        for (GLuint i=0;i<3;++i) glEnableVertexAttribArray(i);
        glBindVertexArray(0); count = static_cast<GLsizei>(vertices.size());
    }
    void Draw() { glBindVertexArray(vao); glDrawArrays(GL_TRIANGLES,0,count); glBindVertexArray(0); }
};
