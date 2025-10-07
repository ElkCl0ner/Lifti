#include "Application.hpp"

#include <iostream>
#include <exception>
#include <algorithm>

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "EventManager.hpp"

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

    // Bind event callbacks
    glfwSetFramebufferSizeCallback(this->window, EventManager::onWindowResize);
    glfwSetMouseButtonCallback(this->window, EventManager::onMouseButton);
    glfwSetCursorPosCallback(this->window, EventManager::onCursorPosition);
    glfwSetScrollCallback(this->window, EventManager::onScroll);
    glfwSetKeyCallback(this->window, EventManager::onKey);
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
    this->rendererOneSlice = new RendererOneSlice(this->sliceIndices, this->windowDim);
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
    while (this->isRunning)
    {
        glfwWaitEvents();

        if (glfwWindowShouldClose(this->window))
        {
            this->stop();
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
        State previousState;
        State currentState;
        char eventTypeMask = EventManager::queryState(previousState, currentState);
        if (eventTypeMask)
        {
            this->rendererOneSlice->onEvent(eventTypeMask, previousState, currentState);
        }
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
