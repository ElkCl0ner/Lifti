#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#define WINDOW_EVENT 0b00000001
#define MOUSE_EVENT 0b00000010
#define KEYBOARD_EVENT 0b00000100

struct State
{
    struct
    {
        unsigned int width = 0;
        unsigned int height = 0;
    }
    window;
    struct
    {
        int x = 0;
        int y = 0;
        double scrollX = 0.0;
        double scrollY = 0.0;
    }
    mouse;
    struct
    {
        int KEY_1 = GLFW_RELEASE;
        int KEY_2 = GLFW_RELEASE;
        int KEY_3 = GLFW_RELEASE;
        int KEY_4 = GLFW_RELEASE;
        int LEFT = GLFW_RELEASE;
        int RIGHT = GLFW_RELEASE;
        int UP = GLFW_RELEASE;
        int DOWN = GLFW_RELEASE;
        int SPACE = GLFW_RELEASE;
        int H = GLFW_RELEASE;
        int S = GLFW_RELEASE;
        int D = GLFW_RELEASE;
    }
    keyboard;
};

class EventManager
{
    private:
        inline static char eventTypeMask = 0x00;  // XXXX X keyboard mouse window
        inline static struct State previousState;
        inline static struct State currentState;

        EventManager() {};
        ~EventManager() {};

    public:
        static char queryState(struct State& previousState, struct State& currentState);

        // GLFW callbacks
        static void onWindowResize(GLFWwindow*, int width, int height);
        static void onMouseButton(GLFWwindow*, int button, int action, int mods);
        static void onCursorPosition(GLFWwindow*, double xpos, double ypos);
        static void onScroll(GLFWwindow*, double xoffset, double yoffset);
        static void onKey(GLFWwindow*, int key, int scancode, int action, int mods);
};
