#version 330 core
out vec4 FragColor;
in vec2 TexCoords;

uniform sampler2D texture_diffuse1;
uniform int hasTexture;
uniform vec3 diffuseColor;
uniform float opacity;
uniform vec3 tint;

void main() {
    vec3 base = hasTexture == 1 ? texture(texture_diffuse1, TexCoords).rgb : diffuseColor;
    FragColor = vec4(base * tint, opacity);
}