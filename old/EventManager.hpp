#pragma once

#include <GLFW/glfw3.h>

enum class ButtonState
{
    RELEASED,
    JUST_PRESSED,
    PRESSED,
    JUST_RELEASED,
};

struct EventState
{
    struct window
    {
        unsigned int width = 0;
        unsigned int height = 0;
    } window;
    struct mouse
    {
        ButtonState btn1 = ButtonState::RELEASED;
        ButtonState btn2 = ButtonState::RELEASED;
        ButtonState btn3 = ButtonState::RELEASED;
        ButtonState btn4 = ButtonState::RELEASED;
        ButtonState btn5 = ButtonState::RELEASED;
        int X = 0;
        int Y = 0;
        double scrollX = 0.0;
        double scrollY = 0.0;
    } mouse;
    struct keys
    {
        ButtonState A = ButtonState::RELEASED;
        ButtonState B = ButtonState::RELEASED;
        ButtonState C = ButtonState::RELEASED;
        ButtonState D = ButtonState::RELEASED;
        ButtonState E = ButtonState::RELEASED;
        ButtonState F = ButtonState::RELEASED;
        ButtonState G = ButtonState::RELEASED;
        ButtonState H = ButtonState::RELEASED;
        ButtonState I = ButtonState::RELEASED;
        ButtonState J = ButtonState::RELEASED;
        ButtonState K = ButtonState::RELEASED;
        ButtonState L = ButtonState::RELEASED;
        ButtonState M = ButtonState::RELEASED;
        ButtonState N = ButtonState::RELEASED;
        ButtonState O = ButtonState::RELEASED;
        ButtonState P = ButtonState::RELEASED;
        ButtonState Q = ButtonState::RELEASED;
        ButtonState R = ButtonState::RELEASED;
        ButtonState S = ButtonState::RELEASED;
        ButtonState T = ButtonState::RELEASED;
        ButtonState U = ButtonState::RELEASED;
        ButtonState V = ButtonState::RELEASED;
        ButtonState W = ButtonState::RELEASED;
        ButtonState X = ButtonState::RELEASED;
        ButtonState Y = ButtonState::RELEASED;
        ButtonState Z = ButtonState::RELEASED;
        ButtonState K_0 = ButtonState::RELEASED;
        ButtonState K_1 = ButtonState::RELEASED;
        ButtonState K_2 = ButtonState::RELEASED;
        ButtonState K_3 = ButtonState::RELEASED;
        ButtonState K_4 = ButtonState::RELEASED;
        ButtonState K_5 = ButtonState::RELEASED;
        ButtonState K_6 = ButtonState::RELEASED;
        ButtonState K_7 = ButtonState::RELEASED;
        ButtonState K_8 = ButtonState::RELEASED;
        ButtonState K_9 = ButtonState::RELEASED;
        ButtonState SHIFT = ButtonState::RELEASED;
        ButtonState CTRL = ButtonState::RELEASED;
        ButtonState TAB = ButtonState::RELEASED;
        ButtonState ESC = ButtonState::RELEASED;
    } keys;
};

class EventManager
{
    private:
        bool stateChanged = false;
        struct EventState previousState;
        struct EventState currentState;
    
    public:
        EventManager();
        ~EventManager();
        bool getEvent(struct EventState& event);

        // GLFW callbacks
        void onWindowResize(GLFWwindow*, int width, int height);
        void onMouseButton(GLFWwindow*, int button, int action, int mods);
        void onCursorPosition(GLFWwindow*, double xpos, double ypos);
        void onScroll(GLFWwindow*, double xoffset, double yoffset);
        void onKey(GLFWwindow*, int key, int scancode, int action, int mods);
};
