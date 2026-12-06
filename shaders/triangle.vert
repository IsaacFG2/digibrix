#version 300 es
precision highp float;
layout (location = 0) in vec3 position;
layout (location = 1) in vec3 vertexColor;
out vec3 color;
void main() {
	gl_Position = vec4(position, 1.0);
	color = vertexColor;
}
