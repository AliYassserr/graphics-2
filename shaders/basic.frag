#version 330 core
in vec2 TexCoords;
out vec4 FragColor;

struct Material {
    sampler2D texture_diffuse1;
};
uniform Material material;
uniform int hasTexture;
uniform vec3 diffuseColor;
uniform float opacity;
uniform vec3 tint;

void main()
{
    vec4 base = hasTexture == 1 ? texture(material.texture_diffuse1, TexCoords) : vec4(diffuseColor, 1.0);
    if (base.a < 0.5)
        discard;
    FragColor = vec4(base.rgb * tint, opacity);
}