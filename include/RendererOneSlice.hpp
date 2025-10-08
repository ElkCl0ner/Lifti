#pragma once

#include <glad/glad.h>

#include "EventManager.hpp"
#include "NiftiData.hpp"

enum class Axis
{
    X = 0,
    Y = 1,
    Z = 2
};

class RendererOneSlice
{
    private:
        GLuint VAO;
        GLuint VBO;
        GLuint program;

        Axis sliceAxis = Axis::X;

    public:
        float scrollSpeed = 0.01f;

        RendererOneSlice();
        ~RendererOneSlice();
        void updateVao();
        void onEvent(char typeMask, struct State& previousState, struct State& currentState);
        void onRender();
};
