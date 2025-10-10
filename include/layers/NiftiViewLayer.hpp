#pragma once

#include <string>

#include <glad/glad.h>

#include "EventManager.hpp"
#include "NiftiData.hpp"

enum class View
{
    X = 0,
    Y = 1,
    Z = 2,
    FOUR = 3,
};

class NiftiViewLayer
{
    private:
        GLuint VAO;
        GLuint VBO;
        GLuint program;
        GLuint programGrace;
        GLuint texture;
        GLuint textureGraceColorMapping;

        bool isEnabled = false;
        View view = View::X;
        unsigned int windowDim[2] = {1280, 1024};
        unsigned int niftiDim[3] = {0u, 0u, 0u};
        float sliceIndices[3] = {0.5f, 0.5f, 0.5f};
        bool isGrace = false;
        
        void updateVao();

    public:
        float scrollSpeed = 0.01f;
        float graceColors[13 * 4] = {
            0.0f, 0.0f, 0.0f, 1.0f,     // Background
            0.9f, 0.9f, 0.9f, 1.0f,     // WM
            0.5f, 0.5f, 0.5f, 1.0f,     // GM
            0.85f, 0.75f, 0.3f, 1.0f,   // Eyes
            0.5f, 0.6f, 0.95f, 1.0f,    // CSF
            0.45f, 0.75f, 0.5f, 1.0f,   // Air
            0.6f, 0.15f, 0.1f, 1.0f,    // Blood
            0.8f, 0.4f, 0.35f, 1.0f,    // Cancellous Bone
            0.9f, 0.85f, 0.6f, 1.0f,    // Cortical Bone
            0.75f, 0.7f, 0.55f, 1.0f,   // Skin
            0.9f, 0.65f, 0.75f, 1.0f,   // Fat
            0.3f, 0.55f, 0.55f, 1.0f,   // Muscle
            1.0f, 0.0f, 1.0f, 1.0f,     // Error
        };

        NiftiViewLayer();
        ~NiftiViewLayer();
        void enable();
        void disable();
        void updateGraceColorMap();
        void setNiftiData(const std::string& filepath);
        void onEvent(char typeMask, struct State& previousState, struct State& currentState);
        void onRender();
};
