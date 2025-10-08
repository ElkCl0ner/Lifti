#pragma once

#include <string>
#include <vector>

class SidebarLayer
{
    private:
        std::string currentWorkingDirectoryPath;
        std::vector<std::string> niftiFilenamesInCWD;

    public:
        SidebarLayer();
        ~SidebarLayer();
        void onEvent(char typeMask, struct State& previousState, struct State& currentState);
        void onRender();
};
