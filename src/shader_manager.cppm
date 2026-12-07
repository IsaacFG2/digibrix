module;
#include "glad/gl.h"
#include <SDL3/SDL.h>
#include <climits>
export module shader_manager;
import std;
using namespace std;
GLint sourceLength;
GLchar *shaderSource = nullptr;
Sint64 fileSize;
GLint logLength;
GLchar *infoLog = nullptr;
GLint success;
unordered_map<string, unordered_map<string, GLuint>> programCache;
unordered_map<GLuint, unordered_map<string, GLint>> pointerCache;
string shaderPath;
GLuint currentProgram;
GLuint compileShader(GLuint type) {
	GLuint shader = glCreateShader(type);
	glShaderSource(shader, 1, &shaderSource, &sourceLength);
	glCompileShader(shader);
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
		logLength = max(logLength, 1);
		infoLog = new GLchar[logLength];
		glGetShaderInfoLog(shader, logLength, nullptr, infoLog);
		cerr << "Failed compiling shader " << shaderPath << "!" << endl;
		cerr << infoLog << endl;
		delete[] infoLog;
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
		logLength = max(logLength, 1);
		infoLog = new GLchar[logLength];
		glGetProgramInfoLog(program, logLength, nullptr, infoLog);
		cerr << "Failed linking shader " << programName << "!" << endl;
		cerr << infoLog << endl;
		delete[] infoLog;
		exit(1);
	}
	glDetachShader(program, vertexShader);
	glDetachShader(program, fragmentShader);
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
	return program;
}
GLuint loadProgram(string vertexShaderName, string fragmentShaderName) {
	if (programCache[vertexShaderName].contains(fragmentShaderName)) {
		return programCache[vertexShaderName][fragmentShaderName];
	} else {
		shaderPath = "shaders/" + vertexShaderName + ".vert";
		SDL_IOStream *vertexShaderFile = SDL_IOFromFile(shaderPath.c_str(), "rb");
		if (!vertexShaderFile) {
			cerr << "Shader " << shaderPath << " is potentially missing!" << endl;
			exit(1);
		}
		fileSize = SDL_GetIOSize(vertexShaderFile);
		if (fileSize < 0 || fileSize > INT_MAX) {
			SDL_CloseIO(vertexShaderFile);
			cerr << "Invalid shader size: " << shaderPath << endl;
			exit(1);
		}
		sourceLength = static_cast<GLint>(fileSize);
		shaderSource = new GLchar[sourceLength];
		if (SDL_ReadIO(vertexShaderFile, shaderSource, sourceLength) != static_cast<size_t>(sourceLength)) {
			SDL_CloseIO(vertexShaderFile);
			delete[] shaderSource;
			cerr << "Failed reading shader: " << shaderPath << endl;
			exit(1);
		}
		SDL_CloseIO(vertexShaderFile);
		GLuint vertexShader = compileShader(GL_VERTEX_SHADER);
		delete[] shaderSource;
		shaderPath = "shaders/" + fragmentShaderName + ".frag";
		SDL_IOStream *fragmentShaderFile = SDL_IOFromFile(shaderPath.c_str(), "rb");
		if (!fragmentShaderFile) {
			cerr << "Shader " << shaderPath << " is potentially missing!" << endl;
			exit(1);
		}
		fileSize = SDL_GetIOSize(fragmentShaderFile);
		if (fileSize < 0 || fileSize > INT_MAX) {
			SDL_CloseIO(fragmentShaderFile);
			cerr << "Invalid shader size: " << shaderPath << endl;
			exit(1);
		}
		sourceLength = static_cast<GLint>(fileSize);
		shaderSource = new GLchar[sourceLength];
		if (SDL_ReadIO(fragmentShaderFile, shaderSource, sourceLength) != static_cast<size_t>(sourceLength)) {
			SDL_CloseIO(fragmentShaderFile);
			delete[] shaderSource;
			cerr << "Failed reading shader: " << shaderPath << endl;
			exit(1);
		}
		SDL_CloseIO(fragmentShaderFile);
		GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER);
		delete[] shaderSource;
		GLuint program = createShaderProgram(vertexShader, fragmentShader, vertexShaderName + " + " + fragmentShaderName);
		programCache[vertexShaderName][fragmentShaderName] = program;
		return program; // Finally!
	}
}
export void useProgram(string vertexShaderName, string fragmentShaderName) {
	currentProgram = loadProgram(vertexShaderName, fragmentShaderName);
	glUseProgram(currentProgram);
}
export GLint getUniformPointer(string pointerName) {
	if (!currentProgram) return -1; // Return null pointer if no program is currently in use.
	if (pointerCache[currentProgram].contains(pointerName)) {
		return pointerCache[currentProgram][pointerName];
	} else {
		GLint pointer = glGetUniformLocation(currentProgram, pointerName.c_str());
		pointerCache[currentProgram][pointerName] = pointer;
		return pointer;
	}
}
export void destroyAllPrograms() {
	glUseProgram(0);
	currentProgram = 0;
	for (const auto& [_, variationCache] : programCache) {
		for (const auto& [_, program] : variationCache) {
			glDeleteProgram(program);
		}
	}
	programCache.clear();
	pointerCache.clear();
}
