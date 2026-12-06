module;
#include "glad/gl.hpp"
#include <SDL3/SDL.h>
#include "vera/ops/fs.hpp"
export module shader_manager;
import std;
using namespace std;
GLchar *infoLog = nullptr;
GLint success;
GLint logLength = 0;
unordered_map<string, GLuint> programCache;
unordered_map<GLuint, unordered_map<string, GLint>> pointerCache;
string shaderPath;
GLuint currentProgram;
GLuint compileShader(GLuint type) {
	shaderPath = filesystem::path(shaderPath).make_preferred().string();
	GLuint shader = glCreateShader(type);
	string source = vera::loadGlslFrom(shaderPath);
	const GLchar *sourcePointer = source.c_str();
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
GLuint loadProgram(string programName) {
	if (programCache[programName]) {
		return programCache[programName];
	} else {
		shaderPath = "shaders/" + programName + ".vert";
		GLuint vertexShader = compileShader(GL_VERTEX_SHADER);
		shaderPath = "shaders/" + programName + ".frag";
		GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER);
		GLuint program = createShaderProgram(vertexShader, fragmentShader, programName);
		programCache[programName] = program;
		return program; // Finally!
	}
}
export void useProgram(string programName) {
	glUseProgram(loadProgram(programName));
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
	for (const auto& [_, program] : programCache) {
		glDeleteProgram(program);
	}
}
