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

    if (ImGui::CollapsingHeader("Grace Colors"))
    {
        static const char* graceColorDescriptions[13] = {
            "Background",
            "WM",
            "GM",
            "Eyes",
            "CSF",
            "Air",
            "Blood",
            "Cancellous Bone",
            "Cortical Bone",
            "Skin",
            "Fat",
            "Muscle",
            "Error"
        };
        for (unsigned int i = 0; i < 13; i++)
        {
            if (ImGui::ColorEdit3(graceColorDescriptions[i], app.niftiViewLayer->graceColors+(i*4)))
            {
                app.niftiViewLayer->updateGraceColorMap();
            }
        }
    }

    ImGui::End();
}
