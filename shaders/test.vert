#version 300 es
precision highp float;
out vec3 color; // Vertex color.
void main() {
	const vec3 positions[3] = vec3[](
		vec3(-0.5, -0.5, 0.5),
		vec3(0.5, -0.5, 0.5),
		vec3(0.0, 0.5, 0.5)
	);
	const vec3 colors[3] = vec3[](
		vec3(1.0, 0.0, 0.0),
		vec3(0.0, 1.0, 0.0),
		vec3(0.0, 0.0, 1.0)
	);
	gl_Position = vec4(positions[gl_VertexID], 1.0);
	color = colors[gl_VertexID];
}
