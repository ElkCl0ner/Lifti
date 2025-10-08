#pragma once

class ImGuiLayer
{
    private:
    
    public:
        bool isActive = true;
        
        ImGuiLayer();
        ~ImGuiLayer();
        void onRender();
};
