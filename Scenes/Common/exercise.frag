#version 330 core
in vec3 Normal;
in vec2 TexCoord;
uniform vec3 objectColor;
uniform bool textured;
uniform float uvRepeat;
uniform sampler2D Texture0;
out vec4 FragColor;
void main() {
    vec3 color = objectColor;
    if (textured) color *= texture(Texture0, TexCoord * uvRepeat).rgb;
    float light = 0.65 + 0.35 * max(dot(normalize(Normal), normalize(vec3(-2,5,3))), 0);
    FragColor = vec4(color * light, 1);
}
