#version 330 core
in vec3 worldNormal;
in vec3 worldPosition;
uniform vec3 objectColor;
out vec4 FragColor;
void main()
{
    vec3 n = normalize(worldNormal);
    float diffuse = max(dot(n, normalize(vec3(-3.0, 7.0, 5.0))), 0.0);
    vec3 color = objectColor * (0.32 + 0.68 * diffuse);
    color += objectColor * vec3(0.24, 0.04, 0.13) / (1.0 + 0.12 * distance(worldPosition, vec3(-3, 2, 3)));
    color += objectColor * vec3(0.02, 0.12, 0.22) / (1.0 + 0.12 * distance(worldPosition, vec3(4, 3, 2)));
    FragColor = vec4(color, 1.0);
}
