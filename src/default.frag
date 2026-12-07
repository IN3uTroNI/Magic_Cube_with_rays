#version 330 core

// Outputs colors in RGBA
out vec4 FragColor;

// input
in vec3 color;
uniform sampler2D tex0;


void main()
{
	FragColor = vec4(color, 1.0f);
}