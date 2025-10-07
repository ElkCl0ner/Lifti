#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "RendererOneSlice.hpp"

class Application
{
    private:
        GLFWwindow* window;
        bool isRunning;
        
        Application();
        ~Application();
        
    public:
        char* filepath;

        RendererOneSlice* rendererOneSlice;
        
        unsigned int windowDim[2] = {1280, 1024};
        float sliceIndices[3] = {0.5f, 0.5f, 0.5f};

        Application(const Application&) = delete;
        Application& operator=(const Application&) = delete;
        static Application& getInstance();
        void start();
        void stop();
};
