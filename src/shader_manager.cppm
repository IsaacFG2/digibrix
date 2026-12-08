module;
#include "glad/gl.h"
#include <SDL3/SDL.h>
#include "simplecpp.h"
export module shader_manager;
import std;
using namespace std;
using namespace simplecpp;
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
const string shaderHeader = "#version 300 es\nprecision highp float;\nprecision highp int;\nprecision highp sampler2D;\nprecision highp samplerCube;\nprecision highp sampler3D;\nprecision highp sampler2DShadow;\nprecision highp samplerCubeShadow;\nprecision highp sampler2DArray;\nprecision highp sampler2DArrayShadow;\nprecision highp isampler2D;\nprecision highp isampler3D;\nprecision highp isamplerCube;\nprecision highp isampler2DArray;\nprecision highp usampler2D;\nprecision highp usampler3D;\nprecision highp usamplerCube;\nprecision highp usampler2DArray;\n#line 1\n";
void preprocessShader() {
	vector<string> files;
	DUI directives;
	OutputList errors;
	directives.includePaths.emplace_back("shaders/include");
	istringstream sourceStream(shaderSource);
	TokenList inputTokens(sourceStream, files, shaderPath, directives, &errors);
	TokenList outputTokens(files);
	FileDataCache cache;
	preprocess(outputTokens, inputTokens, files, cache, directives, &errors);
	shaderSource = outputTokens.stringify();
	cleanup(cache);
	shaderSource = shaderHeader + shaderSource;
}
GLuint loadProgram(string vertexShaderName, string fragmentShaderName) {
	if (programCache[vertexShaderName].contains(fragmentShaderName)) {
		return programCache[vertexShaderName][fragmentShaderName];
	} else {
		shaderPath = "shaders/" + vertexShaderName + ".vert";
		SDL_IOStream *vertexShaderFile = SDL_IOFromFile(shaderPath.c_str(), "r");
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
		SDL_IOStream *fragmentShaderFile = SDL_IOFromFile(shaderPath.c_str(), "r");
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
