#include "layers/ImGuiLayer.hpp"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "Application.hpp"

ImGuiLayer::ImGuiLayer()
{
}

ImGuiLayer::~ImGuiLayer()
{
}

void ImGuiLayer::onRender()
{
    Application& app = Application::getInstance();

    // Settings window
    ImGui::Begin("Settings", nullptr, ImGuiWindowFlags_NoCollapse);

    ImGui::SliderFloat("Scroll speed", &(app.niftiViewLayer->scrollSpeed), 0.001f, 0.1f);

    ImGui::End();
}
