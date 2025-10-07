#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "RendererOneSlice.hpp"

class Application
{
    private:
        GLFWwindow* window;
        bool isRunning;
        unsigned int windowDim[2] = {1280, 1024};
        float sliceIndices[3] = {0.5f, 0.5f, 0.5f};

        Application();
        ~Application();
        
    public:
        RendererOneSlice* rendererOneSlice;
        char* filepath;

        Application(const Application&) = delete;
        Application& operator=(const Application&) = delete;
        static Application& getInstance();
        void start();
        void stop();
};
