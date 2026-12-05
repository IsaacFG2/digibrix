module;
#include "glad/gl.h"
#include <SDL3/SDL.h>
export module shader_loader;
import std;
using namespace std;
uint8_t shaderSource[16777216] = {10};
const uint8_t* sourcePointer = shaderSource;
GLchar *infoLog = nullptr;
GLint success;
GLint logLength = 0;
unordered_map<string, GLuint> programCache;
string shaderPath;
GLuint compileShader(GLuint type) {
	GLuint shader = glCreateShader(type);
	glShaderSource(shader, 1, (const GLchar* const*)&sourcePointer, nullptr);
	glCompileShader(shader);
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
		infoLog = new GLchar[logLength];
		glGetShaderInfoLog(shader, logLength, nullptr, infoLog);
		cerr << "Failed compiling shader!" << "\n";
		cerr << shaderPath << "\n";
		cerr << infoLog;
		exit(1);
	}
	return shader;
}
GLuint createShaderProgram(GLuint vertexShader, GLuint fragmentShader) {
	GLuint program = glCreateProgram();
	glAttachShader(program, vertexShader);
	glAttachShader(program, fragmentShader);
	glLinkProgram(program);
	glGetProgramiv(program, GL_LINK_STATUS, &success);
	if (!success) {
		glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
		infoLog = new GLchar[logLength];
		glGetProgramInfoLog(program, logLength, nullptr, infoLog);
		cerr << "Failed linking shader!" << "\n";
		cerr << infoLog;
		exit(1);
	}
	glDetachShader(program, vertexShader);
	glDetachShader(program, fragmentShader);
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
	return program;
}
export GLuint loadProgram(string programName) {
	if (programCache[programName]) {
		return programCache[programName];
	} else {
		memset(shaderSource, 10, 16777216);
		shaderPath = "shaders/" + programName + ".vert";
		SDL_IOStream *vertexShaderFile = SDL_IOFromFile(shaderPath.c_str(), "rb");
		SDL_ReadIO(vertexShaderFile, shaderSource, 16777216);
		GLuint vertexShader = compileShader(GL_VERTEX_SHADER);
		memset(shaderSource, 10, 16777216);
		shaderPath = "shaders/" + programName + ".frag";
		SDL_IOStream *fragmentShaderFile = SDL_IOFromFile(shaderPath.c_str(), "rb");
		SDL_ReadIO(fragmentShaderFile, shaderSource, 16777216);
		GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER);
		GLuint program = createShaderProgram(vertexShader, fragmentShader);
		programCache[programName] = program;
		return program; // Finally!
	}
}
