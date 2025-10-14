#include "EventManager.hpp"

char EventManager::queryState(struct State& previousState, struct State& currentState)
{
    if (!EventManager::eventTypeMask)
    {
        return 0;
    }

    previousState = EventManager::previousState;
    currentState = EventManager::currentState;

    EventManager::previousState = EventManager::currentState;

    char output = EventManager::eventTypeMask;
    EventManager::eventTypeMask = 0;
    return output;
}

void EventManager::onWindowResize(GLFWwindow*, int width, int height)
{
    EventManager::eventTypeMask |= WINDOW_EVENT;
    glViewport(0, 0, width, height);
    EventManager::currentState.window.height = height;
    EventManager::currentState.window.width = width;
}

void EventManager::onMouseButton(GLFWwindow*, int button, int action, int mods)
{
}

void EventManager::onCursorPosition(GLFWwindow*, double xpos, double ypos)
{
    EventManager::eventTypeMask |= MOUSE_EVENT;
    EventManager::currentState.mouse.x = (int)xpos;
    EventManager::currentState.mouse.y = (int)ypos;
}

void EventManager::onScroll(GLFWwindow*, double xoffset, double yoffset)
{
    EventManager::eventTypeMask |= MOUSE_EVENT;
    EventManager::currentState.mouse.scrollX = xoffset;
    EventManager::currentState.mouse.scrollX = yoffset;
}

void EventManager::onKey(GLFWwindow*, int key, int scancode, int action, int mods)
{
    EventManager::eventTypeMask |= KEYBOARD_EVENT;
    switch (key)
    {
    case GLFW_KEY_1:
        EventManager::currentState.keyboard.KEY_1 = action;
        break;
    
    case GLFW_KEY_2:
        EventManager::currentState.keyboard.KEY_2 = action;
        break;
    
    case GLFW_KEY_3:
        EventManager::currentState.keyboard.KEY_3 = action;
        break;
    
    case GLFW_KEY_4:
        EventManager::currentState.keyboard.KEY_4 = action;
        break;

    case GLFW_KEY_LEFT:
        EventManager::currentState.keyboard.LEFT = action;
        break;

    case GLFW_KEY_RIGHT:
        EventManager::currentState.keyboard.RIGHT = action;
        break;

    case GLFW_KEY_UP:
        EventManager::currentState.keyboard.UP = action;
        break;

    case GLFW_KEY_DOWN:
        EventManager::currentState.keyboard.DOWN = action;
        break;

    case GLFW_KEY_SPACE:
        EventManager::currentState.keyboard.SPACE = action;
        break;

    case GLFW_KEY_H:
        EventManager::currentState.keyboard.H = action;
        break;

    case GLFW_KEY_S:
        EventManager::currentState.keyboard.S = action;
        break;

    case GLFW_KEY_D:
        EventManager::currentState.keyboard.D = action;
        break;
    }
}
