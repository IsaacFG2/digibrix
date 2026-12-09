#include "projection.glsl"
layout (location = 0) in vec3 vertexPosition;
layout (location = 1) in vec3 vertexColor;
out vec3 color;
uniform vec3 cameraPosition;
uniform vec3 meshPosition;
void main() {
	vec3 position = vertexPosition;
	position += meshPosition;
	position -= cameraPosition;
	position = viewToScreen(position);
	gl_Position = vec4(position, 1.0);
	color = vertexColor;
}
