// Some useful stuff for testing & debugging code.
// #define FORCE_OGL
// #define FORCE_GLES
// #define PRINT_GPU_NAME
// #define PRINT_FRAMERATE
// #define PRINT_ASPECT_RATIO

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "glad/gl.h"
import shader_manager;
import basic_types;
import std;
using namespace std;
float deltaTime;
uint64_t frequency;
uint64_t lastTime;
uint64_t currentTime;
SDL_Window *window = nullptr;
bool gles = true;
int width, height;
float aspectRatio;
SDL_Event event;
bool running = true;
void createWindow() {
	window = SDL_CreateWindow(nullptr, 999999999, 999999999, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
}
void updateSize() {
	SDL_GetWindowSizeInPixels(window, &width, &height); // Get window size.
	glViewport(0, 0, width, height); // Update viewport to match window size.
	aspectRatio = (float)width / (float)height;
	#ifdef PRINT_ASPECT_RATIO
	cout << "Aspect ratio: " << aspectRatio << endl;
	#endif
}
int main() {
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		cerr << "Failed initializing SDL3!" << endl;
		cerr << "Reason: " << SDL_GetError() << endl;
		return 1; // *skull emoji*
	}
	frequency = SDL_GetPerformanceFrequency();
	lastTime = SDL_GetPerformanceCounter();
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0); // Potemer's favorite word is here.
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1); // Double-buffering, prevents tears when rendering next frame on top of old one.
	SDL_GL_SetAttribute(SDL_GL_FRAMEBUFFER_SRGB_CAPABLE, 1); // Request sRGB-capable framebuffer.
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 32); // Request 32-bit Z-buffer.
	#ifndef FORCE_OGL
	createWindow();
	#endif
	#ifndef FORCE_GLES
	if (!window) {
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
		createWindow();
		gles = false;
	}
	#endif
	if (!window) {
		cerr << "Failed creating window!" << endl;
		cerr << "Reason: " << SDL_GetError() << endl;
		SDL_Quit();
		return 1; // *skull emoji* (slowed + reverb)
	}
	SDL_GLContext context = SDL_GL_CreateContext(window);
	if (!context) {
		cerr << "Failed creating OpenGL context!" << endl;
		cerr << "Reason: " << SDL_GetError() << endl;
		SDL_DestroyWindow(window);
		SDL_Quit();
		return 1; // *skull emoji* (bass boosted)
	}
	SDL_GL_SetSwapInterval(-1); // If the framerate is above the refresh rate of the monitor, bring it down, if it is below, let it be.
	if (gles) {
		gladLoadGLES2((GLADloadfunc)SDL_GL_GetProcAddress);
	} else {
		gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress);
	}
	#ifdef PRINT_GPU_NAME
	cout << glGetString(GL_RENDERER) << endl;
	cout << glGetString(GL_VERSION) << endl;
	#endif
	int zBufferBitDepth;
	SDL_GL_GetAttribute(SDL_GL_DEPTH_SIZE, &zBufferBitDepth);
	if (zBufferBitDepth != 32) {
		cerr << "Failed getting 32-bit Z-buffer!" << endl;
		exit(1); // *skull emoji* (sped up)
	}
	glEnable(GL_FRAMEBUFFER_SRGB); // Auto-convert linear RGB to sRGB.
	glEnable(GL_DEPTH_TEST); // Enable Z-buffer.
	glDepthFunc(GL_LESS); // Discard fragments less or equal to the current depth.
	glClearDepthf(1.0f); // Clear buffer by setting all bits to 1.
	glEnable(GL_CULL_FACE); // Cull faces not visible to player.
	glCullFace(GL_BACK); // Cull only back-facing faces.
	glFrontFace(GL_CCW); // Use CCW normals as forward-facing normal.
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Clear framebuffer with black.
	glClipControl(GL_LOWER_LEFT, GL_ZERO_TO_ONE); // Make it so Z in NDC goes from 0 to 1.
	MeshVertex vertices[3] = {
		Vector3{-0.5f, -0.5f, 0.0f},
		Vector3::xAxis,
		Vector3{0.5f, -0.5f, 0.0f},
		Vector3::yAxis,
		Vector3{0.0f, 0.5f, 0.0f},
		Vector3::zAxis
	};
	GLuint VAO, VBO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vector3) * 2, (const void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vector3) * 2, (const void*)(sizeof(Vector3)));
	glEnableVertexAttribArray(1);
	glBindVertexArray(0);
	while (running) {
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) {
				running = false; // Quit the main loop.
			}
			if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
				updateSize();
			}
		}
		currentTime = SDL_GetPerformanceCounter();
		deltaTime = (float)((double)(currentTime - lastTime) / frequency);
		lastTime = currentTime;
		#ifdef PRINT_FRAMERATE
		cout << "Framerate: " << 1.0f / deltaTime << endl;
		#endif
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // Clear framebuffer & Z-buffer.
		useProgram("triangle", "triangle");
		glBindVertexArray(VAO);
		floatUniform("aspectRatio", aspectRatio);
		vector3Uniform("cameraPosition", Vector3{0.0f, 0.0f, 0.5f});
		vector3Uniform("meshPosition", Vector3{0.0f, 0.0f, -1.0f});
		vector2Uniform("fieldOfView", Vector2{70.0f, 70.0f});
		booleanUniform("horizontalFit", true);
		glDrawArrays(GL_TRIANGLES, 0, 3); // Draw our lovely triangle <3
		glBindVertexArray(0);
		SDL_GL_SwapWindow(window); // Swap buffers.
	}
	destroyAllPrograms();
	glDeleteVertexArrays(1, &VAO);
	SDL_GL_DestroyContext(context);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}
