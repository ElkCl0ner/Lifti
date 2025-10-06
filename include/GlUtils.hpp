#pragma once

#include <glad/glad.h>

GLuint createShader(GLenum shaderType, const char* shaderSource);
GLuint createProgram(GLuint vertexShader, GLuint fragmentShader);
GLuint createProgram(const char* vertexShaderSource, const char* fragmentShaderSource);
