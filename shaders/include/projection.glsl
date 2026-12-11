uniform float aspectRatio;
uniform vec2 fieldOfView;
uniform bool horizontalFit;
#define FOV_SCALING tan(radians(fieldOfView) / 2.0)
#define ASPECT_RATIO_SCALING pow(vec2(aspectRatio), vec2(bvec2(horizontalFit, !horizontalFit)) * vec2(1.0, -1.0))
#define SCREEN_SIZE (FOV_SCALING * ASPECT_RATIO_SCALING)
#define RENDER_DISTANCE 5000.0
vec3 viewToScreen(vec3 position) {
	position.z *= -1.0;
	position.xy /= SCREEN_SIZE;
	position.xy /= position.z;
	position.z /= RENDER_DISTANCE;
	position.z = position.z * 2.0 - 1.0;
	return position;
}
vec3 screenToView(vec3 position) {
	position.z = position.z * 0.5 + 0.5;
	position.z *= RENDER_DISTANCE;
	position.xy *= position.z;
	position.xy *= SCREEN_SIZE;
	position.z /= -1.0;
	return position;
}
