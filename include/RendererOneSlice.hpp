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
        GLuint texture;

        Axis sliceAxis = Axis::X;
        float* sliceIndices;
        unsigned int* windowDim;
        unsigned int niftiDim[3] = {0};

        void updateVao();

    public:
        RendererOneSlice(float* sliceIndices, unsigned int* windowDim);
        ~RendererOneSlice();
        void setNiftiData(const NiftiData& niftiData);
        void onEvent(char typeMask, struct State& previousState, struct State& currentState);
        void onRender();
};
