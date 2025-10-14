#pragma once

class ImGuiLayer
{
    private:
    
    public:
        bool isHotkeysActive = true;
        bool isSettingsActive = false;
        bool isDebugActive = false;
        
        ImGuiLayer();
        ~ImGuiLayer();
        void onEvent(char typeMask, struct State& previousState, struct State& currentState);
        void onRender();
};
