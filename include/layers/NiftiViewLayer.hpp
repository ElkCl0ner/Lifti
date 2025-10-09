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
        GLuint texture;

        bool isEnabled = false;
        View view = View::X;
        unsigned int windowDim[2] = {1280, 1024};
        unsigned int niftiDim[3] = {0u, 0u, 0u};
        float sliceIndices[3] = {0.5f, 0.5f, 0.5f};
        
        void updateVao();

    public:
        float scrollSpeed = 0.01f;

        NiftiViewLayer();
        ~NiftiViewLayer();
        void enable();
        void disable();
        void setNiftiData(const std::string& filepath);
        void onEvent(char typeMask, struct State& previousState, struct State& currentState);
        void onRender();
};
