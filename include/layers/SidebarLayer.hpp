#pragma once

#include <string>
#include <vector>

class SidebarLayer
{
    private:
        std::string currentWorkingDirectoryPath;
        std::vector<std::string> niftiFilenamesInCWD;
        int selectedNiftiFileIndex = -1;

        unsigned int windowDim[2] = {1280, 1024};

    public:
        SidebarLayer();
        ~SidebarLayer();
        void setCWD(const char* path);
        void onEvent(char typeMask, struct State& previousState, struct State& currentState);
        void onRender();
};
