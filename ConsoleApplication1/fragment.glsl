#version 410 core
out vec4 Color;
uniform vec4 dynamicColor;
void main() {
	Color = dynamicColor;
}