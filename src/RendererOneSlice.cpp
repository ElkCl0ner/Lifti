#include "RendererOneSlice.hpp"

#include <algorithm>
#include <cstring>
#include <exception>

#include "Application.hpp"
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

void RendererOneSlice::updateVao()
{
    Application& app = Application::getInstance();

    float windowAspectRatio = 1.0f * app.windowDim[0] / app.windowDim[1];
    float sliceAspectRatio;
    if (sliceAxis == Axis::X)
    {
        sliceAspectRatio = 1.0f * this->niftiDim[2] / this->niftiDim[1];
    }
    else if (sliceAxis == Axis::Y)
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

    if (sliceAspectRatio > windowAspectRatio)
    {
        float ratio = windowAspectRatio / sliceAspectRatio;
        topLeftNdc_x = -1.0f;
        topLeftNdc_y = -ratio;
        bottomRightNdc_x = 1.0f;
        bottomRightNdc_y = ratio;
    }
    else
    {
        float ratio = sliceAspectRatio / windowAspectRatio;
        topLeftNdc_x = -ratio;
        topLeftNdc_y = -1.0f;
        bottomRightNdc_x = ratio;
        bottomRightNdc_y = 1.0f;
    }

    if (this->sliceAxis == Axis::X)
    {
        float temp[] = {
            // pos      // uvw
            topLeftNdc_x,     topLeftNdc_y,     app.sliceIndices[0], 0.0f, 0.0f,
            bottomRightNdc_x, topLeftNdc_y,     app.sliceIndices[0], 1.0f, 0.0f,
            bottomRightNdc_x, bottomRightNdc_y, app.sliceIndices[0], 1.0f, 1.0f,

            topLeftNdc_x,     topLeftNdc_y,     app.sliceIndices[0], 0.0f, 0.0f,
            bottomRightNdc_x, bottomRightNdc_y, app.sliceIndices[0], 1.0f, 1.0f,
            topLeftNdc_x,     bottomRightNdc_y, app.sliceIndices[0], 0.0f, 1.0f,
        };
        memcpy(verts, temp, sizeof(verts));
    }
    else if (this->sliceAxis == Axis::Y)
    {
        float temp[] = {
            // pos      // uvw
            topLeftNdc_x,     topLeftNdc_y,     0.0f, app.sliceIndices[1], 0.0f,
            bottomRightNdc_x, topLeftNdc_y,     1.0f, app.sliceIndices[1], 0.0f,
            bottomRightNdc_x, bottomRightNdc_y, 1.0f, app.sliceIndices[1], 1.0f,

            topLeftNdc_x,     topLeftNdc_y,     0.0f, app.sliceIndices[1], 0.0f,
            bottomRightNdc_x, bottomRightNdc_y, 1.0f, app.sliceIndices[1], 1.0f,
            topLeftNdc_x,     bottomRightNdc_y, 0.0f, app.sliceIndices[1], 1.0f,
        };
        memcpy(verts, temp, sizeof(verts));
    }
    else
    {
        float temp[] = {
            // pos      // uvw
            topLeftNdc_x,     topLeftNdc_y,     0.0f, 0.0f, app.sliceIndices[2],
            bottomRightNdc_x, topLeftNdc_y,     1.0f, 0.0f, app.sliceIndices[2],
            bottomRightNdc_x, bottomRightNdc_y, 1.0f, 1.0f, app.sliceIndices[2],

            topLeftNdc_x,     topLeftNdc_y,     0.0f, 0.0f, app.sliceIndices[2],
            bottomRightNdc_x, bottomRightNdc_y, 1.0f, 1.0f, app.sliceIndices[2],
            topLeftNdc_x,     bottomRightNdc_y, 0.0f, 1.0f, app.sliceIndices[2],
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

RendererOneSlice::RendererOneSlice()
{
    // Create Program
    this->program = createProgram(vertexShaderSource, fragmentShaderSource);

    // VAO
    glGenVertexArrays(1, &(this->VAO));
    glGenBuffers(1, &(this->VBO));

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

    this->niftiDim[0] = niftiData.header.dim[1],
    this->niftiDim[1] = niftiData.header.dim[2],
    this->niftiDim[2] = niftiData.header.dim[3],

    this->updateVao();
}

void RendererOneSlice::onEvent(char typeMask, struct State& previousState, struct State& currentState)
{
    Application& app = Application::getInstance();
    if (typeMask & WINDOW_EVENT)
    {
        app.windowDim[0] = currentState.window.width;
        app.windowDim[1] = currentState.window.height;
        this->updateVao();
    }

    if (typeMask & MOUSE_EVENT)
    {}

    if (typeMask & KEYBOARD_EVENT)
    {
        if (currentState.keyboard.KEY_1 == GLFW_PRESS || currentState.keyboard.KEY_1 == GLFW_REPEAT)
        {
            this->sliceAxis = Axis::X;
            this->updateVao();
        }
        else if (currentState.keyboard.KEY_2 == GLFW_PRESS || currentState.keyboard.KEY_2 == GLFW_REPEAT)
        {
            this->sliceAxis = Axis::Y;
            this->updateVao();
        }
        else if (currentState.keyboard.KEY_3 == GLFW_PRESS || currentState.keyboard.KEY_2 == GLFW_REPEAT)
        {
            this->sliceAxis = Axis::Z;
            this->updateVao();
        }

        if (currentState.keyboard.LEFT == GLFW_PRESS || currentState.keyboard.LEFT == GLFW_REPEAT)
        {
            app.sliceIndices[(int)this->sliceAxis] = std::max(0.0f, std::min(1.0f, app.sliceIndices[(int)this->sliceAxis] + 0.01f));
            this->updateVao();
        }
        else if (currentState.keyboard.RIGHT == GLFW_PRESS || currentState.keyboard.RIGHT == GLFW_REPEAT)
        {
            app.sliceIndices[(int)this->sliceAxis] = std::max(0.0f, std::min(1.0f, app.sliceIndices[(int)this->sliceAxis] - 0.01f));
            this->updateVao();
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
