module;
#include "glad/gl.h"
#include <SDL3/SDL.h>
export module shader_manager;
import std;
using namespace std;
vector<GLchar> shaderSource;
GLchar *infoLog = nullptr;
GLint success;
GLint logLength = 0;
unordered_map<string, unordered_map<string, GLuint>> programCache;
unordered_map<GLuint, unordered_map<string, GLint>> pointerCache;
string shaderPath;
GLuint currentProgram;
GLuint compileShader(GLuint type) {
	GLuint shader = glCreateShader(type);
	const GLchar *sourcePointer = shaderSource.data();
	glShaderSource(shader, 1, &sourcePointer, nullptr);
	glCompileShader(shader);
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
		infoLog = new GLchar[logLength];
		glGetShaderInfoLog(shader, logLength, nullptr, infoLog);
		cerr << "Failed compiling shader " << shaderPath << "!" << endl;
		cerr << infoLog << endl;
		exit(1);
	}
	return shader;
}
GLuint createShaderProgram(GLuint vertexShader, GLuint fragmentShader, string programName) {
	GLuint program = glCreateProgram();
	glAttachShader(program, vertexShader);
	glAttachShader(program, fragmentShader);
	glLinkProgram(program);
	glGetProgramiv(program, GL_LINK_STATUS, &success);
	if (!success) {
		glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
		infoLog = new GLchar[logLength];
		glGetProgramInfoLog(program, logLength, nullptr, infoLog);
		cerr << "Failed linking shader " << programName << "!" << endl;
		cerr << infoLog << endl;
		exit(1);
	}
	glDetachShader(program, vertexShader);
	glDetachShader(program, fragmentShader);
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
	return program;
}
GLuint loadProgram(string vertexShaderName, string fragmentShaderName) {
	if (programCache[vertexShaderName][fragmentShaderName]) {
		return programCache[vertexShaderName][fragmentShaderName];
	} else {
		shaderPath = "shaders/" + vertexShaderName + ".vert";
		SDL_IOStream *vertexShaderFile = SDL_IOFromFile(shaderPath.c_str(), "rb");
		if (!vertexShaderFile) {
			cerr << "Shader " << shaderPath << " is potentially missing!" << endl;
			exit(1);
		}
		shaderSource.assign(16777217, 0);
		SDL_ReadIO(vertexShaderFile, shaderSource.data(), 16777216);
		GLuint vertexShader = compileShader(GL_VERTEX_SHADER);
		shaderPath = "shaders/" + fragmentShaderName + ".frag";
		SDL_IOStream *fragmentShaderFile = SDL_IOFromFile(shaderPath.c_str(), "rb");
		if (!fragmentShaderFile) {
			cerr << "Shader " << shaderPath << " is potentially missing!" << endl;
			exit(1);
		}
		shaderSource.assign(16777217, 0);
		SDL_ReadIO(fragmentShaderFile, shaderSource.data(), 16777216);
		GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER);
		GLuint program = createShaderProgram(vertexShader, fragmentShader, vertexShaderName + " + " + fragmentShaderName);
		programCache[vertexShaderName][fragmentShaderName] = program;
		shaderSource.clear();
		return program; // Finally!
	}
}
export void useProgram(string vertexShaderName, string fragmentShaderName) {
	glUseProgram(loadProgram(vertexShaderName, fragmentShaderName));
	glGetIntegerv(GL_CURRENT_PROGRAM, (GLint*)&currentProgram);
}
export GLint getUniformPointer(string pointerName) {
	if (pointerCache[currentProgram][pointerName]) {
		return pointerCache[currentProgram][pointerName];
	} else {
		GLint pointer = glGetUniformLocation(currentProgram, pointerName.c_str());
		pointerCache[currentProgram][pointerName] = pointer;
		return pointer;
	}
}
export void destroyAllPrograms() {
	for (const auto& [_, variationCache] : programCache) {
		for (const auto& [_, program] : variationCache) {
			glDeleteProgram(program);
		}
	}
}
