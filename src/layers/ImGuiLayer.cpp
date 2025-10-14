#include "layers/ImGuiLayer.hpp"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <implot.h>

#include "Application.hpp"

ImGuiLayer::ImGuiLayer()
{
}

ImGuiLayer::~ImGuiLayer()
{
}

void ImGuiLayer::onEvent(char typeMask, struct State& previousState, struct State& currentState)
{
    if (typeMask & KEYBOARD_EVENT)
    {
        if (currentState.keyboard.H)
        {
            this->isHotkeysActive = !this->isHotkeysActive;
        }
        if (currentState.keyboard.S)
        {
            this->isSettingsActive = !this->isSettingsActive;
        }
        if (currentState.keyboard.D)
        {
            this->isDebugActive = !this->isDebugActive;
        }
    }
}

void ImGuiLayer::onRender()
{
    Application& app = Application::getInstance();

    // Hotkeys window
    if (this->isHotkeysActive)
    {
        ImGui::Begin("Hotkeys", nullptr, ImGuiWindowFlags_NoCollapse);

        ImGui::Text("Navigation");
        if (ImGui::BeginTable("Navigation", 2, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg))
        {
            ImGui::TableSetupColumn("Action", ImGuiTableColumnFlags_WidthStretch, 1.0f);
            ImGui::TableSetupColumn("Key", ImGuiTableColumnFlags_WidthFixed, 40);

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted("Slice through X");
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted("1");

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted("Slice through Y");
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted("2");

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted("Slice through Z");
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted("3");

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted("Four slices (WIP)");
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted("4");

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted("Slice before");
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted("LEFT");

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted("Slice after");
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted("RIGHT");

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted("Previous file");
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted("UP");

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted("Next file");
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted("DOWN");

            ImGui::EndTable();
        }

        ImGui::Text("Overlay");
        if (ImGui::BeginTable("Overlay", 2, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg))
        {
            ImGui::TableSetupColumn("Action", ImGuiTableColumnFlags_WidthStretch, 1.0f);
            ImGui::TableSetupColumn("Key", ImGuiTableColumnFlags_WidthFixed, 40);

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted("Toggle help");
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted("H");

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted("Toggle settings");
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted("S");

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted("Toggle debug");
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted("D");

            ImGui::EndTable();
        }

        ImGui::End();
    }

    // Settings window
    if (this->isSettingsActive)
    {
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

    // Debug window
    static float x[] = {0, 1, 2, 3};
    static float y[] = {1, 2, 3, 4};

    if (this->isDebugActive)
    {
        ImGui::Begin("Debug");

        if (ImPlot::BeginPlot("wasd", ImVec2(-1, 0), ImPlotAxisFlags_AutoFit))
        {
            ImPlot::PlotLine("My Line Plot", x, y, 4);

            ImPlot::EndPlot();
        }

        ImGui::End();

        ImPlot::ShowDemoWindow();
    }

    // Dev: Demo window
    // ImGui::ShowDemoWindow();
}
