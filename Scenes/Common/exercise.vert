#version 330 core
layout(location=0) in vec3 position;
layout(location=1) in vec3 normal;
layout(location=2) in vec2 uv;
uniform mat4 model, view, projection;
out vec3 Normal;
out vec2 TexCoord;
void main() {
    Normal = mat3(transpose(inverse(model))) * normal;
    TexCoord = uv;
    gl_Position = projection * view * model * vec4(position, 1);
}
