module;
#include "glad/gl.h"
#include <SDL3/SDL.h>
#define STB_INCLUDE_IMPLEMENTATION
#define STB_INCLUDE_LINE_GLSL
#include "stb/stb_include.h"
export module shader_manager;
import std;
import basic_types;
using namespace std;
Sint64 shaderSize;
string shaderSource;
GLint logLength;
GLchar *infoLog = nullptr;
GLint success;
unordered_map<string, unordered_map<string, GLuint>> programCache;
unordered_map<GLuint, unordered_map<string, GLint>> pointerCache;
string shaderPath;
GLuint currentProgram;
GLuint compileShader(GLuint type) {
	GLuint shader = glCreateShader(type);
	const GLchar *sourcePointer = shaderSource.c_str();
	glShaderSource(shader, 1, &sourcePointer, nullptr);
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
const string shaderHeader = "#version 300 es\nprecision highp float;\nprecision highp int;\nprecision highp sampler2D;\nprecision highp samplerCube;\nprecision highp sampler3D;\nprecision highp sampler2DShadow;\nprecision highp samplerCubeShadow;\nprecision highp sampler2DArray;\nprecision highp sampler2DArrayShadow;\nprecision highp isampler2D;\nprecision highp isampler3D;\nprecision highp isamplerCube;\nprecision highp isampler2DArray;\nprecision highp usampler2D;\nprecision highp usampler3D;\nprecision highp usamplerCube;\nprecision highp usampler2DArray;\n#line 1 0\n";
void preprocessShader() {
	char error[256]{};
	char *processedShader = stb_include_string(shaderSource.c_str(), nullptr, "shaders/include", shaderPath.c_str(), error);
	if (!processedShader) {
		cerr << error << endl;
		exit(1);
	}
	shaderSource = processedShader;
	stb_include_free(processedShader);
	shaderSource = shaderHeader + shaderSource;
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
		shaderSize = SDL_GetIOSize(vertexShaderFile);
		if (shaderSize < 0) {
			SDL_CloseIO(vertexShaderFile);
			cerr << "Invalid shader size: " << shaderPath << endl;
			exit(1);
		}
		shaderSource.resize(static_cast<size_t>(shaderSize));
		if (SDL_ReadIO(vertexShaderFile, shaderSource.data(), static_cast<size_t>(shaderSize)) != static_cast<size_t>(shaderSize)) {
			SDL_CloseIO(vertexShaderFile);
			cerr << "Failed reading shader: " << shaderPath << endl;
			exit(1);
		}
		SDL_CloseIO(vertexShaderFile);
		preprocessShader();
		GLuint vertexShader = compileShader(GL_VERTEX_SHADER);
		shaderPath = "shaders/" + fragmentShaderName + ".frag";
		SDL_IOStream *fragmentShaderFile = SDL_IOFromFile(shaderPath.c_str(), "rb");
		if (!fragmentShaderFile) {
			cerr << "Shader " << shaderPath << " is potentially missing!" << endl;
			exit(1);
		}
		shaderSize = SDL_GetIOSize(fragmentShaderFile);
		if (shaderSize < 0) {
			SDL_CloseIO(fragmentShaderFile);
			cerr << "Invalid shader size: " << shaderPath << endl;
			exit(1);
		}
		shaderSource.resize(static_cast<size_t>(shaderSize));
		if (SDL_ReadIO(fragmentShaderFile, shaderSource.data(), static_cast<size_t>(shaderSize)) != static_cast<size_t>(shaderSize)) {
			SDL_CloseIO(fragmentShaderFile);
			cerr << "Failed reading shader: " << shaderPath << endl;
			exit(1);
		}
		SDL_CloseIO(fragmentShaderFile);
		preprocessShader();
		GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER);
		shaderSource.resize(0);
		shaderPath.resize(0);
		GLuint program = createShaderProgram(vertexShader, fragmentShader, vertexShaderName + " + " + fragmentShaderName);
		programCache[vertexShaderName][fragmentShaderName] = program;
		return program; // Finally!
	}
}
export void useProgram(string vertexShaderName, string fragmentShaderName) {
	currentProgram = loadProgram(vertexShaderName, fragmentShaderName);
	glUseProgram(currentProgram);
}
GLint getUniformPointer(string pointerName) {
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
export void integerUniform(string uniform, int value) {
	glUniform1i(getUniformPointer(uniform), value);
}
export void unsignedIntegerUniform(string uniform, unsigned int value) {
	glUniform1ui(getUniformPointer(uniform), value);
}
export void booleanUniform(string uniform, bool value) {
	glUniform1i(getUniformPointer(uniform), static_cast<int>(value));
}
export void floatUniform(string uniform, float value) {
	glUniform1f(getUniformPointer(uniform), value);
}
export void vector3Uniform(string uniform, Vector3 value) {
	glUniform3f(getUniformPointer(uniform), value.X, value.Y, value.Z);
}
export void vector2Uniform(string uniform, Vector2 value) {
	glUniform2f(getUniformPointer(uniform), value.X, value.Y);
}
