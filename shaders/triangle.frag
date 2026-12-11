#include "gamma.glsl"
in vec3 color;
out vec4 FragColor;
void main() {
	FragColor = vec4(linearToGamma(color), 1.0);
}
