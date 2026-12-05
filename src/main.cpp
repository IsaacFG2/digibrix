#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "glad/gl.h"
import shader_loader;
import std;
using namespace std;
int main() {
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		SDL_Log("Failed initializing SDL3!");
		SDL_Log("Reason: %s", SDL_GetError());
		return 1; // *skull emoji*
	}
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3); // Potemer's favorite word is here.
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1); // Double-buffering, prevents tears when rendering next frame on top of old one.
	SDL_GL_SetAttribute(SDL_GL_FRAMEBUFFER_SRGB_CAPABLE, 1); // Request sRGB framebuffer.
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24); // Request 24-bit framebuffer.
	SDL_Window *window = SDL_CreateWindow("DigiBrix", 999999999, 999999999, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
	if (!window) {
		SDL_Log("Failed creating window!");
		SDL_Log("Reason: %s", SDL_GetError());
		SDL_Quit();
		return 1; // *skull emoji* (slowed + reverb)
	}
	SDL_GLContext context = SDL_GL_CreateContext(window);
	if (!context) {
		SDL_Log("Failed creating OpenGL context!");
		SDL_Log("Reason: %s", SDL_GetError());
		SDL_DestroyWindow(window);
		SDL_Quit();
		return 1; // *skull emoji* (bass boosted)
	}
	SDL_GL_SetSwapInterval(1); // Make the monitor adapt to the GPU, not the GPU adapt to the monitor.
	gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress);
	glEnable(GL_FRAMEBUFFER_SRGB); // Auto-convert linear to sRGB.
	glClipControl(GL_LOWER_LEFT, GL_ZERO_TO_ONE); // Make NDC Z go from -1 to 1 to 0 to 1.
	glEnable(GL_DEPTH_TEST); // Enable Z-buffer.
	glDepthFunc(GL_LESS); // Discard fragments less or equal to the current depth.
	glClearDepthf(1.0f); // Clear buffer by setting all bits to 1.
	glEnable(GL_CULL_FACE); // Cull faces not visible to player.
	glCullFace(GL_BACK); // Cull only back-facing faces.
	glFrontFace(GL_CCW); // Use CCW normals as forward-facing normal.
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Clear framebuffer with black.
	bool running = true;
	GLuint vao;
	glGenVertexArrays(1, &vao); // Empty test VAO.
	glBindVertexArray(vao);
	while (running) {
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) {
				running = false; // Quit the main loop.
			}
		}
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // Clear framebuffer & Z-buffer.
		glUseProgram(loadProgram("test"));
		glBindVertexArray(vao);
		glDrawArrays(GL_TRIANGLES, 0, 3); // Draw our lovely triangle <3
		SDL_GL_SwapWindow(window); // Swap buffers.
	}
	SDL_GL_DestroyContext(context);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}
