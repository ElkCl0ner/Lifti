#pragma once

#include <string>
#include <vector>

class SidebarLayer
{
    private:
        std::string currentWorkingDirectoryPath;
        std::vector<std::string> niftiFilenamesInCWD;
        int selectedNiftiFileIndex;

        unsigned int windowDim[2] = {1280, 1024};

        void updateNiftiDataInNiftiViewLayer();

    public:
        SidebarLayer();
        ~SidebarLayer();
        void setCWD(const std::string& path);
        void selectFirstNiftiFile();
        bool selectNiftiFile(const std::string& filename);
        void onEvent(char typeMask, struct State& previousState, struct State& currentState);
        void onRender();
};
