#include "RendererOneSlice.hpp"

#include <exception>
#include <cstring>
#include <algorithm>
#include <iostream>
#include <cstdio>

#include "GlUtils.hpp"

const char* vertexShaderSource = R"(
    #version 330 core

    layout(location = 0) in vec2 inPos;   // fullscreen quad positions (-1..1)
    layout(location = 1) in vec3 inUV;    // 0..1 texture coords

    out vec3 texCoord;

    void main()
    {
        texCoord = inUV;
        gl_Position = vec4(inPos, 0.0, 1.0);
    }
)";

const char* fragmentShaderSource = R"(
    #version 330 core

    uniform sampler3D volumeTex;

    in vec3 texCoord;
    out vec4 fragColor;

    void main()
    {
        float value = texture(volumeTex, texCoord).r * 20.0f;
        fragColor = vec4(value, value, value, 1.0);
    }
)";

/**
 * Helper function that generates an updated VBO.
 */
void generateVBO(unsigned int windowDimensions[2], unsigned int niftiDimensions[3], Axis sliceAxis, unsigned int sliceIndex, float* outVertices)
{
    float screenAspectRatio = 1.0f * windowDimensions[0] / windowDimensions[1];
    float sliceAspectRatio;

    if (sliceAxis == Axis::X)
    {
        sliceAspectRatio = 1.0f * niftiDimensions[2] / niftiDimensions[1];
    }
    else if (sliceAxis == Axis::Y)
    {
        sliceAspectRatio = 1.0f * niftiDimensions[0] / niftiDimensions[2];
    }
    else
    {
        sliceAspectRatio = 1.0f * niftiDimensions[0] / niftiDimensions[1];
    }

    float topLeft[2];
    float bottomRight[2];
    if (sliceAspectRatio > screenAspectRatio)
    {
        float ratio = screenAspectRatio / sliceAspectRatio;
        topLeft[0] = -1.0f;
        topLeft[1] = -ratio;
        bottomRight[0] = 1.0f;
        bottomRight[1] = ratio;
    }
    else
    {
        float ratio = sliceAspectRatio / screenAspectRatio;
        topLeft[0] = -ratio;
        topLeft[1] = -1.0f;
        bottomRight[0] = ratio;
        bottomRight[1] = 1.0f;
    }

    if (sliceAxis == Axis::X)
    {
        float sliceIndexFloat = 1.0f * sliceIndex / niftiDimensions[0];

        float temp[] = {
            topLeft[0],     topLeft[1],     sliceIndexFloat, 0.0f, 0.0f,
            bottomRight[0], topLeft[1],     sliceIndexFloat, 1.0f, 0.0f,
            bottomRight[0], bottomRight[1], sliceIndexFloat, 1.0f, 1.0f,

            topLeft[0],     topLeft[1],     sliceIndexFloat, 0.0f, 0.0f,
            bottomRight[0], bottomRight[1], sliceIndexFloat, 1.0f, 1.0f,
            topLeft[0],     bottomRight[1], sliceIndexFloat, 0.0f, 1.0f,
        };
        memcpy(outVertices, temp, sizeof(temp));
    }
    else if (sliceAxis == Axis::Y)
    {
        float sliceIndexFloat = 1.0f * sliceIndex / niftiDimensions[1];

        float temp[] = {
            topLeft[0],     topLeft[1],     0.0f, sliceIndexFloat, 0.0f,
            bottomRight[0], topLeft[1],     1.0f, sliceIndexFloat, 0.0f,
            bottomRight[0], bottomRight[1], 1.0f, sliceIndexFloat, 1.0f,

            topLeft[0],     topLeft[1],     0.0f, sliceIndexFloat, 0.0f,
            bottomRight[0], bottomRight[1], 1.0f, sliceIndexFloat, 1.0f,
            topLeft[0],     bottomRight[1], 0.0f, sliceIndexFloat, 1.0f,
        };
        memcpy(outVertices, temp, sizeof(temp));
    }
    else
    {
        float sliceIndexFloat = 1.0f * sliceIndex / niftiDimensions[2];

        float temp[] = {
            topLeft[0],     topLeft[1],     0.0f, 0.0f, sliceIndexFloat,
            bottomRight[0], topLeft[1],     1.0f, 0.0f, sliceIndexFloat,
            bottomRight[0], bottomRight[1], 1.0f, 1.0f, sliceIndexFloat,

            topLeft[0],     topLeft[1],     0.0f, 0.0f, sliceIndexFloat,
            bottomRight[0], bottomRight[1], 1.0f, 1.0f, sliceIndexFloat,
            topLeft[0],     bottomRight[1], 0.0f, 1.0f, sliceIndexFloat,
        };
        memcpy(outVertices, temp, sizeof(temp));
    }

    float temp[] = {
        -1.0f, -1.0f, 0.5f, 0.0f, 0.0f,
        1.0f, -1.0f, 0.5f, 1.0f, 0.0f,
        1.0f, 1.0f, 0.5f, 1.0f, 1.0f,

        -1.0f, -1.0f, 0.5f, 0.0f, 0.0f,
        1.0f, 1.0f, 0.5f, 1.0f, 1.0f,
        -1.0f, 1.0f, 0.5f, 0.0f, 1.0f
    };
    memcpy(outVertices, temp, sizeof(temp));
}

RendererOneSlice::RendererOneSlice()
{
    // Create Program
    this->program = createProgram(vertexShaderSource, fragmentShaderSource);

    // VAO
    glGenVertexArrays(1, &(this->VAO));
    glGenBuffers(1, &(this->VBO));

    glBindVertexArray(this->VAO);
    glBindBuffer(GL_ARRAY_BUFFER, this->VBO);

    float verts[6 * (2 + 3)];  // 6 verts with 2 ndc coords and 3 uvw coords
    generateVBO(this->windowDim, this->niftiDim, this->sliceAxis, this->sliceIdx, verts);
    std::cout << "[\n";
    for (int i = 0; i < 6; i++)
    {
        std::cout << "    ";
        for (int j = 0; j < 5; j++)
        {
            std::cout << verts[i * 5 + j] << ",";
        }
        std::cout << "\n";
    }
    std::cout << "]";
    glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_DYNAMIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    // Generate the 3D texture
    glGenTextures(1, &(this->texture));
    glBindTexture(GL_TEXTURE_3D, this->texture);

    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_CLAMP);

    glBindTexture(GL_TEXTURE_3D, 0);
}

RendererOneSlice::~RendererOneSlice()
{
    glDeleteTextures(1, &(this->texture));
    glDeleteVertexArrays(1, &(this->VAO));
    glDeleteBuffers(1, &(this->VBO));
    glDeleteProgram(this->program);
}

void RendererOneSlice::setNiftiData(const NiftiData& niftiData)
{
    glBindTexture(GL_TEXTURE_3D, this->texture);

    glTexImage3D(
        GL_TEXTURE_3D,
        0,                  // mipmap level
        GL_R8,              // internal format: 1 channel 8-bit
        niftiData.header.dim[1],
        niftiData.header.dim[2],
        niftiData.header.dim[3],
        0,                  // border
        GL_RED,             // format of the pixel data
        GL_UNSIGNED_BYTE,   // type of the pixel data
        niftiData.data
    );

    glBindTexture(GL_TEXTURE_3D, 0);

    this->niftiDim[0] = niftiData.header.dim[1];
    this->niftiDim[1] = niftiData.header.dim[2];
    this->niftiDim[2] = niftiData.header.dim[3];
}

void RendererOneSlice::onEvent(char typeMask, struct State& previousState, struct State& currentState)
{
    if (typeMask & WINDOW_EVENT)
    {
        this->windowDim[0] = currentState.window.width;
        this->windowDim[1] = currentState.window.height;
    }

    if (typeMask & MOUSE_EVENT)
    {}

    if (typeMask & KEYBOARD_EVENT)
    {
        if (currentState.keyboard.KEY_1 == GLFW_PRESS || currentState.keyboard.KEY_1 == GLFW_REPEAT)
        {
            this->sliceIdx = std::max(0u, std::min(this->niftiDim[(int)this->sliceAxis], this->sliceIdx - 1));
            // printf("windowDim=[%u, %u]\tniftidim=[%u]\tsliceIdx=%u\n", this->windowDim[0], this->windowDim[1], this->niftiDim[0], this->sliceIdx);
            // float verts[6 * (2 + 3)];  // 6 verts with 2 ndc coords and 3 uvw coords
            // generateVBO(this->windowDim, this->niftiDim, this->sliceAxis, this->sliceIdx, verts);
            // glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
            // glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_DYNAMIC_DRAW);
            // glBindBuffer(GL_ARRAY_BUFFER, 0);
        }
        else if (currentState.keyboard.KEY_2 == GLFW_PRESS || currentState.keyboard.KEY_2 == GLFW_REPEAT)
        {
            this->sliceIdx = std::max(0u, std::min(this->niftiDim[(int)this->sliceAxis], this->sliceIdx + 1));
            // std::cout << this->sliceIdx << std::endl;
            // float verts[6 * (2 + 3)];  // 6 verts with 2 ndc coords and 3 uvw coords
            // generateVBO(this->windowDim, this->niftiDim, this->sliceAxis, this->sliceIdx, verts);
            // glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
            // glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_DYNAMIC_DRAW);
            // glBindBuffer(GL_ARRAY_BUFFER, 0);
        }
    }
}

void RendererOneSlice::onRender()
{
    glUseProgram(this->program);

    GLint loc = glGetUniformLocation(this->program, "volumeTex");
    glUniform1i(loc, 0);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_3D, this->texture);

    glBindVertexArray(this->VAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);

    glBindTexture(GL_TEXTURE_3D, 0);
}
