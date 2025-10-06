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
        RendererOneSlice* rendererOneSlice;
        char* filepath;
        float sliceIndex = 0.5f;

        Application(const Application&) = delete;
        Application& operator=(const Application&) = delete;
        static Application& getInstance();
        void start();
        void stop();
};
