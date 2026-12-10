#version 330 core
in vec2 TexCoords;
out vec4 FragColor;

struct Material {
    sampler2D texture_diffuse1;
};
uniform Material material;
uniform vec3 tint;

void main()
{
    FragColor = texture(material.texture_diffuse1, TexCoords) * vec4(tint, 1.0);
}
