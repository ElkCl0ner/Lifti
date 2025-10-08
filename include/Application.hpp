#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "layers/ImGuiLayer.hpp"
#include "layers/SidebarLayer.hpp"
#include "layers/NiftiViewLayer.hpp"

class Application
{
    private:
        GLFWwindow* window;
        bool isRunning;
        
        Application();
        ~Application();
        
    public:
        // Layers
        ImGuiLayer* imGuiLayer;
        SidebarLayer* sidebarLayer;
        NiftiViewLayer* niftiViewLayer;

        Application(const Application&) = delete;
        Application& operator=(const Application&) = delete;
        static Application& getInstance();
        void start();
        void stop();
};
