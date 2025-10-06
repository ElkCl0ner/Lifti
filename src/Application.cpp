#include "Application.hpp"

#include <iostream>
#include <exception>
#include <algorithm>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

void framebuffer_size_callback(GLFWwindow*, int width, int height) {
    glViewport(0, 0, width, height);
    Application& app = Application::getInstance();
    app.rendererOneSlice->updateWindowDimensions(width, height);
}

void onScroll(GLFWwindow*, double xoffset, double yoffset)
{
    Application& app = Application::getInstance();
    app.sliceIndex = std::max(0.0f, std::min(1.0f, app.sliceIndex + (float)xoffset * 0.1f));
    app.rendererOneSlice->selectSliceIndex(app.sliceIndex);
}

void onKey(GLFWwindow*, int key, int scancode, int action, int mods)
{
    Application& app = Application::getInstance();

    if (action == GLFW_PRESS || action == GLFW_REPEAT)
    {
        if (key == GLFW_KEY_LEFT)
        {
            app.sliceIndex = std::max(0.0f, std::min(1.0f, app.sliceIndex - 0.02f));
        }
        else if (key == GLFW_KEY_RIGHT)
        {
            app.sliceIndex = std::max(0.0f, std::min(1.0f, app.sliceIndex + 0.02f));
        }
        else if (key == GLFW_KEY_1)
        {
            app.rendererOneSlice->selectSliceAxis(Axis::X);
            return;
        }
        else if (key == GLFW_KEY_2)
        {
            app.rendererOneSlice->selectSliceAxis(Axis::Y);
            return;
        }
        else if (key == GLFW_KEY_3)
        {
            app.rendererOneSlice->selectSliceAxis(Axis::Z);
            return;
        }
    }

    app.rendererOneSlice->selectSliceIndex(app.sliceIndex);
}

Application::Application()
{
    // Initialize GLFW
    if (!glfwInit())
    {
        throw std::runtime_error("Failed to initialize GLFW");
    }

    // OpenGL version 3.3 Core
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create window
    this->window = glfwCreateWindow(1280, 1024, "Lifti", nullptr, nullptr);
    if (!this->window)
    {
        glfwTerminate();
        throw std::runtime_error("Failed to create GLFW window.");
    }

    glfwMakeContextCurrent(this->window);
    glfwSetFramebufferSizeCallback(this->window, framebuffer_size_callback);
    glfwSwapInterval(1); // Enable V-Sync

    // Initialize GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        glfwDestroyWindow(this->window);
        glfwTerminate();
        throw std::runtime_error("Failed to initialize GLAD.");
    }

    // Setup Dear ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;

    // Style
    ImGui::StyleColorsDark();
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);

    // Init ImGui backends
    ImGui_ImplGlfw_InitForOpenGL(this->window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    // Instanciate Renderers
    this->rendererOneSlice = new RendererOneSlice();
}

Application::~Application()
{
    // Shutdown ImGui
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    // Cleanup GLFW
    glfwDestroyWindow(this->window);
    glfwTerminate();
}

Application& Application::getInstance()
{
    static Application instance;
    return instance;
}

void Application::start()
{
    this->isRunning = true;

    NiftiData niftiData(this->filepath);
    this->rendererOneSlice->setNiftiData(niftiData);
    glfwSetScrollCallback(this->window, onScroll);
    glfwSetKeyCallback(this->window, onKey);
    while (this->isRunning)
    {
        glfwWaitEvents();

        if (glfwWindowShouldClose(this->window))
        {
            this->isRunning = false;
        }

        // Start ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Demo window
        ImGui::ShowDemoWindow();

        // Render
        ImGui::Render();

        // Draw
        glClear(GL_COLOR_BUFFER_BIT);
        this->rendererOneSlice->onRender();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        // Swap buffers
        glfwSwapBuffers(window);
    }
}

void Application::stop()
{
    this->isRunning = false;
}
