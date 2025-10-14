#include "Application.hpp"

#include <iostream>
#include <exception>
#include <algorithm>

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <implot.h>
#include <nfd.hpp>

#include "EventManager.hpp"

Application::Application()
{
    // Initialize GLFW
    if (!glfwInit())
    {
        throw std::runtime_error("Failed to initialize GLFW");
    }

    // Setup GLFW
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create GLFW window
    this->window = glfwCreateWindow(1280, 1024, "Lifti", nullptr, nullptr);
    if (!this->window)
    {
        glfwTerminate();
        throw std::runtime_error("Failed to create GLFW window.");
    }
    glfwMakeContextCurrent(this->window);

    // Bind GLFW event callbacks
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

    // Init Dear ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;

    // Init ImGui backends
    ImGui_ImplGlfw_InitForOpenGL(this->window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    // Init ImPlot
    ImPlot::CreateContext();

    // Setup Dear ImGui
    ImGui::StyleColorsDark();
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);

    // Setup NFD
    NFD_Init();

    // Instanciate Renderers
    this->niftiViewLayer = new NiftiViewLayer();
    this->sidebarLayer = new SidebarLayer();
    this->imGuiLayer = new ImGuiLayer();
}

Application::~Application()
{
    // Destroy Renderers
    delete this->imGuiLayer;
    delete this->sidebarLayer;
    delete this->niftiViewLayer;

    // Quit NFD
    NFD_Quit();

    // Shutdown ImPlot
    ImPlot::DestroyContext();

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

    while (this->isRunning)
    {
        glfwPollEvents();

        if (glfwWindowShouldClose(this->window))
        {
            this->stop();
        }

        // Handle events
        State previousState;
        State currentState;
        char eventTypeMask = EventManager::queryState(previousState, currentState);
        if (eventTypeMask)
        {
            this->imGuiLayer->onEvent(eventTypeMask, previousState, currentState);
            this->sidebarLayer->onEvent(eventTypeMask, previousState, currentState);
            this->niftiViewLayer->onEvent(eventTypeMask, previousState, currentState);
        }

        // Render
        glClear(GL_COLOR_BUFFER_BIT);

        // Start ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        this->niftiViewLayer->onRender();
        this->sidebarLayer->onRender();
        this->imGuiLayer->onRender();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }
}

void Application::stop()
{
    this->isRunning = false;
}
