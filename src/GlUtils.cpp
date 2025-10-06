#include "GlUtils.hpp"

#include <iostream>

GLuint createShader(GLenum shaderType, const char* shaderSource)
{
    // Create and compile shader
    GLuint shader = glCreateShader(shaderType);
    glShaderSource(shader, 1, &shaderSource, nullptr);
    glCompileShader(shader);

    // Check for errors
    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char error[512];
        glGetShaderInfoLog(shader, sizeof(error), nullptr, error);
        std::cerr << "Shader compilation error ("
                  << ((shaderType == GL_VERTEX_SHADER) ? "vertex" : "fragment")
                  << "): " << error << std::endl;
        glDeleteShader(shader);
        return 0;
    }

    // Return shader
    return shader;
}

GLuint createProgram(GLuint vertexShader, GLuint fragmentShader)
{
    // Link shaders
    GLuint program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    // Check for errors
    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success)
    {
        char error[512];
        glGetProgramInfoLog(program, sizeof(error), nullptr, error);
        std::cerr << "Shader linking error:\n" << error << std::endl;
        glDeleteProgram(program);
        return 0;
    }

    // Detach shaders after linking
    glDetachShader(program, vertexShader);
    glDetachShader(program, fragmentShader);

    // Return program
    return program;
}

GLuint createProgram(const char* vertexShaderSource, const char* fragmentShaderSource)
{
    GLuint vertexShader = createShader(GL_VERTEX_SHADER, vertexShaderSource);
    if (vertexShader == 0)
    {
        return 0;
    }

    GLuint fragmentShader = createShader(GL_FRAGMENT_SHADER, fragmentShaderSource);
    if (fragmentShader == 0)
    {
        glDeleteShader(vertexShader);
        return 0;
    }

    GLuint program = createProgram(vertexShader, fragmentShader);
    
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return program;
}
