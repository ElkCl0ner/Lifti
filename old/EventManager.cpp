#include "EventManager.hpp"

EventManager::EventManager()
{
}

EventManager::~EventManager()
{
}

/**
 * Attempts to get an event.
 * @param event The method will fill this struct if an event has occured.
 * @returns Whether or not an event was returned.
 */
bool EventManager::getEvent(struct EventState& event)
{
    if (!this->stateChanged)
    {
        return false;
    }

    event = this->currentState;
    this->previousState = this->currentState;
    this->stateChanged = false;
    return true;
}

void EventManager::onWindowResize(GLFWwindow*, int width, int height)
{
    this->stateChanged = true;
    this->currentState.window.width = width;
    this->currentState.window.height = height;
}

void EventManager::onMouseButton(GLFWwindow*, int button, int action, int mods)
{
    this->stateChanged = true;
    if (action == GLFW_PRESS)
    {
        switch (button)
        {
        case GLFW_MOUSE_BUTTON_1:
            this->currentState.mouse.btn1 = ButtonState::JUST_PRESSED;
            break;
        
        case GLFW_MOUSE_BUTTON_2:
            this->currentState.mouse.btn2 = ButtonState::JUST_PRESSED;
            break;
        
        case GLFW_MOUSE_BUTTON_3:
            this->currentState.mouse.btn3 = ButtonState::JUST_PRESSED;
            break;
        
        case GLFW_MOUSE_BUTTON_4:
            this->currentState.mouse.btn4 = ButtonState::JUST_PRESSED;
            break;
        
        case GLFW_MOUSE_BUTTON_5:
            this->currentState.mouse.btn5 = ButtonState::JUST_PRESSED;
            break;
        
        default:
            break;
        }
    }
    else if (action == GLFW_REPEAT)
    {
        switch (button)
        {
        case GLFW_MOUSE_BUTTON_1:
            this->currentState.mouse.btn1 = ButtonState::PRESSED;
            break;
        
        case GLFW_MOUSE_BUTTON_2:
            this->currentState.mouse.btn2 = ButtonState::PRESSED;
            break;
        
        case GLFW_MOUSE_BUTTON_3:
            this->currentState.mouse.btn3 = ButtonState::PRESSED;
            break;
        
        case GLFW_MOUSE_BUTTON_4:
            this->currentState.mouse.btn4 = ButtonState::PRESSED;
            break;
        
        case GLFW_MOUSE_BUTTON_5:
            this->currentState.mouse.btn5 = ButtonState::PRESSED;
            break;
        
        default:
            break;
        }
    }
    else if (action == GLFW_RELEASE)
    {
        switch (button)
        {
        case GLFW_MOUSE_BUTTON_1:
            this->currentState.mouse.btn1 = ButtonState::JUST_RELEASED;
            break;
        
        case GLFW_MOUSE_BUTTON_2:
            this->currentState.mouse.btn2 = ButtonState::JUST_RELEASED;
            break;
        
        case GLFW_MOUSE_BUTTON_3:
            this->currentState.mouse.btn3 = ButtonState::JUST_RELEASED;
            break;
        
        case GLFW_MOUSE_BUTTON_4:
            this->currentState.mouse.btn4 = ButtonState::JUST_RELEASED;
            break;
        
        case GLFW_MOUSE_BUTTON_5:
            this->currentState.mouse.btn5 = ButtonState::JUST_RELEASED;
            break;
        
        default:
            break;
        }
    }
}

void EventManager::onCursorPosition(GLFWwindow*, double xpos, double ypos)
{
    this->stateChanged = true;
    this->currentState.mouse.X = (int)xpos;
    this->currentState.mouse.Y = (int)ypos;
}

void EventManager::onScroll(GLFWwindow*, double xoffset, double yoffset)
{
    this->stateChanged = true;
    this->currentState.mouse.scrollX += xoffset;
    this->currentState.mouse.scrollY += yoffset;
}

void EventManager::onKey(GLFWwindow*, int key, int scancode, int action, int mods)
{
    this->stateChanged = true;
    if (action == GLFW_PRESS)
    {
        switch (key)
        {
        case GLFW_KEY_A:
            this->currentState.keys.A = ButtonState::JUST_PRESSED;
            break;
        
        default:
            break;
        }
    }
    else if (action == GLFW_REPEAT)
    {
    }
    else if (action == GLFW_RELEASE)
    {
    }
}
