#version 300 es
precision highp float;
layout (location = 0) in vec3 vertexPosition;
layout (location = 1) in vec3 vertexColor;
out vec3 color;
uniform float runtime;
uniform float aspectRatio;
uniform vec3 triangleOffset;
#define ROTATION_SPEED 120.0
#define RENDER_DISTANCE 5000.0
#define FOV 70.0
vec3 rotateY(vec3 vector, float angle) {
	float s = sin(radians(angle));
	float c = cos(radians(angle));
	vector.xz = mat2(c, -s, s, c) * vector.xz;
	return vector;
}
void main() {
	vec3 position = rotateY(vertexPosition, runtime * ROTATION_SPEED);
	position += triangleOffset;
	position.z *= -1.0;
	position.xy /= position.z * vec2(aspectRatio, 1.0) * tan(radians(FOV) / 2.0);
	position.z /= RENDER_DISTANCE;
	gl_Position = vec4(position, 1.0);
	color = vertexColor;
}
