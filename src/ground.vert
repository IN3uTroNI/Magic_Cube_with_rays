#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

out vec3 color;
out vec3 worldPos;

uniform mat4 camMatrix;
uniform mat4 model;

void main()
{
    vec4 wp = model * vec4(aPos, 1.0);
    worldPos = wp.xyz;
    gl_Position = camMatrix * wp;
    color = aColor;
}