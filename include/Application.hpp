#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "layers/ImGuiLayer.hpp"
#include "RendererOneSlice.hpp"

class Application
{
    private:
        GLFWwindow* window;
        bool isRunning;
        
        Application();
        ~Application();
        
    public:
        ImGuiLayer* imGuiLayer;
        RendererOneSlice* rendererOneSlice;
        
        unsigned int windowDim[2] = {1280, 1024};
        unsigned int niftiDim[3] = {0u, 0u, 0u};
        float sliceIndices[3] = {0.5f, 0.5f, 0.5f};

        GLuint texture;

        Application(const Application&) = delete;
        Application& operator=(const Application&) = delete;
        static Application& getInstance();
        void setNiftiData(const NiftiData& niftiData);
        void start();
        void stop();
};
