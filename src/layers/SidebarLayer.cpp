#include "layers/SidebarLayer.hpp"

#include <algorithm>
#include <filesystem>
#include <iostream>

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <nfd.hpp>

#include "Application.hpp"
#include "EventManager.hpp"

void SidebarLayer::updateNiftiDataInNiftiViewLayer()
{
    Application& app = Application::getInstance();
    std::string filepath = this->currentWorkingDirectoryPath + "/" + this->niftiFilenamesInCWD[this->selectedNiftiFileIndex];
    app.niftiViewLayer->setNiftiData(filepath);
}

SidebarLayer::SidebarLayer()
{
}

SidebarLayer::~SidebarLayer()
{
}

void SidebarLayer::setCWD(const std::string& path)
{
    this->currentWorkingDirectoryPath = path;

    this->niftiFilenamesInCWD.clear();
    for (const auto& entry : std::filesystem::directory_iterator(path))
    {
        std::string filename = entry.path().filename().string();
        if (filename.find(".nii") == std::string::npos)
        {
            continue;
        }
        this->niftiFilenamesInCWD.push_back(filename);
    }
}

bool SidebarLayer::selectFirstNiftiFile()
{
    if (this->niftiFilenamesInCWD.empty())
    {
        this->selectedNiftiFileIndex = -1;
        return false;
    }

    this->selectedNiftiFileIndex = 0;
    this->updateNiftiDataInNiftiViewLayer();
    return true;
}

bool SidebarLayer::selectNiftiFile(const std::string& filename)
{
    for (unsigned int i = 0; i < this->niftiFilenamesInCWD.size(); i++)
    {
        if (this->niftiFilenamesInCWD[i] == filename)
        {
            this->selectedNiftiFileIndex = i;
            this->updateNiftiDataInNiftiViewLayer();
            return true;
        }
    }
    return false;
}

void SidebarLayer::onEvent(char typeMask, struct State& previousState, struct State& currentState)
{
    if (typeMask & WINDOW_EVENT)
    {
        this->windowDim[0] = currentState.window.width;
        this->windowDim[1] = currentState.window.height;
    }

    if (typeMask & KEYBOARD_EVENT)
    {
        if (currentState.keyboard.DOWN == GLFW_PRESS || currentState.keyboard.DOWN == GLFW_REPEAT)
        {
            this->selectedNiftiFileIndex = std::min(((int)this->niftiFilenamesInCWD.size()) - 1, this->selectedNiftiFileIndex + 1);
            this->updateNiftiDataInNiftiViewLayer();
        }
        if (currentState.keyboard.UP == GLFW_PRESS || currentState.keyboard.UP == GLFW_REPEAT)
        {
            this->selectedNiftiFileIndex = std::max(0, this->selectedNiftiFileIndex - 1);
            this->updateNiftiDataInNiftiViewLayer();
        }

        if (previousState.keyboard.SPACE == GLFW_RELEASE && (currentState.keyboard.SPACE == GLFW_PRESS || currentState.keyboard.SPACE == GLFW_REPEAT))
        {
            NFD::UniquePath outPath;

            nfdresult_t result = NFD::PickFolder(outPath);
            if (result == NFD_OKAY)
            {
                Application& app = Application::getInstance();

                this->setCWD(outPath.get());
                if (this->selectFirstNiftiFile())
                {
                    app.niftiViewLayer->enable();
                }
                else
                {
                    app.niftiViewLayer->disable();
                }
            }
        }
    }
}

void SidebarLayer::onRender()
{
    // Push custom colors for the title bar
    ImVec4 titleColor(0.15f, 0.5f, 0.8f, 1.0f); // Blue-ish, fully opaque
    ImGui::PushStyleColor(ImGuiCol_TitleBg, titleColor);       // Background of inactive title
    ImGui::PushStyleColor(ImGuiCol_TitleBgActive, titleColor); // Background of active title
    ImGui::PushStyleColor(ImGuiCol_TitleBgCollapsed, titleColor); // Background if collapsed

    ImVec2 wasd1Pos(0, 0);
    ImVec2 wasd1Size(256, 256);
    ImGui::SetNextWindowPos(wasd1Pos, ImGuiCond_Always);
    ImGui::SetNextWindowSize(wasd1Size, ImGuiCond_Always);
    ImGui::Begin("Nifti Properties", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus);

    ImGui::Text("hahaha");

    ImGui::End();

    ImVec2 wasd2Pos(0, 257);
    ImVec2 wasd2Size(256, this->windowDim[1] - 256);
    ImGui::SetNextWindowPos(wasd2Pos, ImGuiCond_Always);
    ImGui::SetNextWindowSize(wasd2Size, ImGuiCond_Always);
    ImGui::Begin("Dir Contents", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus);

    for (unsigned int i = 0; i < this->niftiFilenamesInCWD.size(); i++)
    {
        if (ImGui::Selectable(this->niftiFilenamesInCWD[i].c_str(), this->selectedNiftiFileIndex == i))
        {
            this->selectedNiftiFileIndex = i;
            this->updateNiftiDataInNiftiViewLayer();
        }
    }

    ImGui::End();
    ImGui::PopStyleColor(3);
}
