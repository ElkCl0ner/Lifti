#include "layers/NiftiViewLayer.hpp"

#include <algorithm>
#include <cstring>
#include <exception>
#include <iostream>

#include "GlUtils.hpp"

//==============================================================
// Shaders source
//==============================================================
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

    uniform usampler3D volumeTex;

    in vec3 texCoord;
    out vec4 fragColor;

    void main()
    {
        float value = float(texture(volumeTex, texCoord).r) / 255.0;
        fragColor = vec4(value, value, value, 1.0);
    }
)";

const char* graceFragmentShaderSource = R"(
    #version 330 core

    uniform usampler3D volumeTex;
    uniform sampler1D graceColorMappingTex;

    in vec3 texCoord;
    out vec4 fragColor;

    void main()
    {
        uint value = texture(volumeTex, texCoord).r;
        fragColor = texelFetch(graceColorMappingTex, int(value), 0);
    }
)";

//==============================================================
// NiftiViewLayer - Class Implementation
//==============================================================
void NiftiViewLayer::updateVao()
{
    float windowAspectRatio = 1.0f * (this->windowDim[0] - 256) / this->windowDim[1];
    float sliceAspectRatio;
    if (this->view == View::X)
    {
        sliceAspectRatio = 1.0f * this->niftiDim[2] / this->niftiDim[1];
    }
    else if (this->view == View::Y)
    {
        sliceAspectRatio = 1.0f * this->niftiDim[0] / this->niftiDim[2];
    }
    else
    {
        sliceAspectRatio = 1.0f * this->niftiDim[0] / this->niftiDim[1];
    }

    float verts[6 * (2 + 3)];  // 6 verts with 2 ndc coords and 3 uvw coords

    float topLeftNdc_x;
    float topLeftNdc_y;
    float bottomRightNdc_x;
    float bottomRightNdc_y;
    float sidebarNdcWidth = 2.0f * 256 / this->windowDim[0];
    if (sliceAspectRatio > windowAspectRatio)
    {
        float ratio = windowAspectRatio / sliceAspectRatio;
        topLeftNdc_x = -1.0f + sidebarNdcWidth;
        topLeftNdc_y = -ratio;
        bottomRightNdc_x = 1.0f;
        bottomRightNdc_y = ratio;
    }
    else
    {
        float ratio = sliceAspectRatio / windowAspectRatio;
        float widthLeft = (2.0f - sidebarNdcWidth);
        topLeftNdc_x = sidebarNdcWidth / 2.0f - ratio * widthLeft / 2.0f;
        topLeftNdc_y = -1.0f;
        bottomRightNdc_x = sidebarNdcWidth / 2.0f + ratio * widthLeft / 2.0f;
        bottomRightNdc_y = 1.0f;
    }

    if (this->view == View::X)
    {
        float temp[] = {
            // pos      // uvw
            topLeftNdc_x,     topLeftNdc_y,     this->sliceIndices[0], 0.0f, 0.0f,
            bottomRightNdc_x, topLeftNdc_y,     this->sliceIndices[0], 1.0f, 0.0f,
            bottomRightNdc_x, bottomRightNdc_y, this->sliceIndices[0], 1.0f, 1.0f,

            topLeftNdc_x,     topLeftNdc_y,     this->sliceIndices[0], 0.0f, 0.0f,
            bottomRightNdc_x, bottomRightNdc_y, this->sliceIndices[0], 1.0f, 1.0f,
            topLeftNdc_x,     bottomRightNdc_y, this->sliceIndices[0], 0.0f, 1.0f,
        };
        memcpy(verts, temp, sizeof(verts));
    }
    else if (this->view == View::Y)
    {
        float temp[] = {
            // pos      // uvw
            topLeftNdc_x,     topLeftNdc_y,     0.0f, this->sliceIndices[1], 0.0f,
            bottomRightNdc_x, topLeftNdc_y,     1.0f, this->sliceIndices[1], 0.0f,
            bottomRightNdc_x, bottomRightNdc_y, 1.0f, this->sliceIndices[1], 1.0f,

            topLeftNdc_x,     topLeftNdc_y,     0.0f, this->sliceIndices[1], 0.0f,
            bottomRightNdc_x, bottomRightNdc_y, 1.0f, this->sliceIndices[1], 1.0f,
            topLeftNdc_x,     bottomRightNdc_y, 0.0f, this->sliceIndices[1], 1.0f,
        };
        memcpy(verts, temp, sizeof(verts));
    }
    else
    {
        float temp[] = {
            // pos      // uvw
            topLeftNdc_x,     topLeftNdc_y,     0.0f, 0.0f, this->sliceIndices[2],
            bottomRightNdc_x, topLeftNdc_y,     1.0f, 0.0f, this->sliceIndices[2],
            bottomRightNdc_x, bottomRightNdc_y, 1.0f, 1.0f, this->sliceIndices[2],

            topLeftNdc_x,     topLeftNdc_y,     0.0f, 0.0f, this->sliceIndices[2],
            bottomRightNdc_x, bottomRightNdc_y, 1.0f, 1.0f, this->sliceIndices[2],
            topLeftNdc_x,     bottomRightNdc_y, 0.0f, 1.0f, this->sliceIndices[2],
        };
        memcpy(verts, temp, sizeof(verts));
    }

    // Update VBO data
    glBindVertexArray(this->VAO);
    glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_DYNAMIC_DRAW);

    // Layout: 2D position + 3D texcoord
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

NiftiViewLayer::NiftiViewLayer()
{
    // Create Programs
    this->program = createProgram(vertexShaderSource, fragmentShaderSource);
    this->programGrace = createProgram(vertexShaderSource, graceFragmentShaderSource);

    // VAO
    glGenVertexArrays(1, &(this->VAO));
    glGenBuffers(1, &(this->VBO));

    // Init texture
    glGenTextures(1, &(this->texture));

    glBindTexture(GL_TEXTURE_3D, this->texture);

    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_CLAMP);

    glBindTexture(GL_TEXTURE_3D, 0);

    // Init grace color map texture
    glGenTextures(1, &(this->textureGraceColorMapping));

    glBindTexture(GL_TEXTURE_1D, this->textureGraceColorMapping);

    glTexParameteri(GL_TEXTURE_1D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_1D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_1D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);

    glBindTexture(GL_TEXTURE_1D, 0);

    this->updateGraceColorMap();
}

NiftiViewLayer::~NiftiViewLayer()
{
    // Delete Textures
    glDeleteTextures(1, &(this->texture));
    glDeleteTextures(1, &(this->textureGraceColorMapping));

    // Delete Buffers
    glDeleteBuffers(1, &(this->VBO));
    glDeleteVertexArrays(1, &(this->VAO));

    // Delete Programs
    glDeleteProgram(this->program);
    glDeleteProgram(this->programGrace);
}

void NiftiViewLayer::enable()
{
    this->isEnabled = true;
}

void NiftiViewLayer::disable()
{
    this->isEnabled = false;
}

void NiftiViewLayer::updateGraceColorMap()
{
    glBindTexture(GL_TEXTURE_1D, this->textureGraceColorMapping);

    glTexImage1D(
        GL_TEXTURE_1D,
        0,                  // mipmap level
        GL_RGBA32F,
        sizeof(this->graceColors),
        0,                  // border
        GL_RGBA,          // format of the pixel data
        GL_FLOAT,   // type of the pixel data
        this->graceColors
    );

    glBindTexture(GL_TEXTURE_1D, 0);
}

void NiftiViewLayer::setNiftiData(const std::string& filepath)
{
    NiftiData* niftiData = NiftiData::build(filepath);
    if (!niftiData)
    {
        this->disable();
        return;
    }

    glBindTexture(GL_TEXTURE_3D, this->texture);

    glTexImage3D(
        GL_TEXTURE_3D,
        0,                  // mipmap level
        GL_R8UI,            // internal format: 1 channel 8-bit
        niftiData->header.dim[1],
        niftiData->header.dim[2],
        niftiData->header.dim[3],
        0,                  // border
        GL_RED_INTEGER,     // format of the pixel data
        GL_UNSIGNED_BYTE,   // type of the pixel data
        niftiData->data
    );

    glBindTexture(GL_TEXTURE_3D, 0);

    this->isGrace = niftiData->isGraceSegmentation;
    this->niftiDim[0] = niftiData->header.dim[1];
    this->niftiDim[1] = niftiData->header.dim[2];
    this->niftiDim[2] = niftiData->header.dim[3];
    this->enable();
}

void NiftiViewLayer::onEvent(char typeMask, struct State& previousState, struct State& currentState)
{
    if (!this->isEnabled)
    {
        return;
    }

    if (typeMask & WINDOW_EVENT)
    {
        this->windowDim[0] = currentState.window.width;
        this->windowDim[1] = currentState.window.height;
        this->updateVao();
    }

    if (typeMask & MOUSE_EVENT)
    {}

    if (typeMask & KEYBOARD_EVENT)
    {
        if (currentState.keyboard.KEY_1 == GLFW_PRESS || currentState.keyboard.KEY_1 == GLFW_REPEAT)
        {
            this->view = View::X;
            this->updateVao();
        }
        else if (currentState.keyboard.KEY_2 == GLFW_PRESS || currentState.keyboard.KEY_2 == GLFW_REPEAT)
        {
            this->view = View::Y;
            this->updateVao();
        }
        else if (currentState.keyboard.KEY_3 == GLFW_PRESS || currentState.keyboard.KEY_2 == GLFW_REPEAT)
        {
            this->view = View::Z;
            this->updateVao();
        }

        if (currentState.keyboard.LEFT == GLFW_PRESS || currentState.keyboard.LEFT == GLFW_REPEAT)
        {
            this->sliceIndices[(int)this->view] = std::max(0.0f, std::min(1.0f, this->sliceIndices[(int)this->view] + this->scrollSpeed));
            this->updateVao();
        }
        else if (currentState.keyboard.RIGHT == GLFW_PRESS || currentState.keyboard.RIGHT == GLFW_REPEAT)
        {
            this->sliceIndices[(int)this->view] = std::max(0.0f, std::min(1.0f, this->sliceIndices[(int)this->view] - this->scrollSpeed));
            this->updateVao();
        }
    }
}

void NiftiViewLayer::onRender()
{
    if (!this->isEnabled)
    {
        return;
    }

    if (isGrace)
    {
        glUseProgram(this->programGrace);
        glUniform1i(glGetUniformLocation(this->programGrace, "volumeTex"), 0);
        glUniform1i(glGetUniformLocation(this->programGrace, "graceColorMappingTex"), 1);

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_1D, this->textureGraceColorMapping);
    }
    else
    {
        glUseProgram(this->program);
        glUniform1i(glGetUniformLocation(this->program, "volumeTex"), 0);
    }

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_3D, this->texture);

    glBindVertexArray(this->VAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);

    glBindTexture(GL_TEXTURE_3D, 0);
    glBindTexture(GL_TEXTURE_1D, 0);
}
