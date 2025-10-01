#include "InputDispatcher.h"
#include "Constants.h"
#include "InputManager.h"
#include "ofEvents.h"

InputDispatcher::InputDispatcher(){}

InputDispatcher::~InputDispatcher(){}

bool InputDispatcher::insertInputManager(GameStateManager* gameMng, InputManager* inputMng)
{
    bool found = false;
    auto range = inputMap.equal_range(gameMng);
    // check if we have a duplicate input manager If we find one we block the insertion and return false.
    if (std::any_of(range.first, range.second,
        [&](auto& pair) { return pair.second == inputMng; })) {
        return false;
    }
	inputMap.emplace(gameMng, inputMng);
    return true;
}

bool InputDispatcher::deleteInputManager(GameStateManager* gameMng, InputManager* inputMng)
{
    bool found = false;
    auto range = inputMap.equal_range(gameMng);
    for (auto it = range.first; it != range.second; ) {
        if (it->second == inputMng) {
            found = true;
            it = inputMap.erase(it);
        }
        else {
            ++it;
        }
    }
    return found;
}



bool InputDispatcher::deleteAllInputManagersofOwner(GameStateManager* gameMng)
{
    bool hasDeletedAny = (inputMap.erase(gameMng) != std::size_t(0));
    return hasDeletedAny;
}

void InputDispatcher::dispatchEvents(InputEvent& event)
{
    for (auto& pair : inputMap)
    {
        switch (event.type)
        {
            case EnumEvents::MOVE_MOUSE:
                pair.second->mouseMoved(event);
                break;
            case EnumEvents::PRESS_MOUSE:
                pair.second->mousePressed(event);
                break;
            case EnumEvents::PRESS_KEY:
                pair.second->keyPressed(event);
                break;
        }
    }
}

InputEvent InputDispatcher::inputEventResolver(EnumEvents eventType, int x, int y, int z)
{
    InputEvent inputEvent;
    inputEvent.type = eventType;
    switch (inputEvent.type)
    {
        case EnumEvents::PRESS_MOUSE:
            inputEvent.mouseCoord.set(x, y);
            switch (z)
            {
                default:
                case OF_MOUSE_BUTTON_LEFT:
                    inputEvent.mouseKey = MouseKey::LEFT_MOUSE;
                    break;
                case OF_MOUSE_BUTTON_RIGHT:
                    inputEvent.mouseKey = MouseKey::RIGHT_MOUSE;
                    break;
                case OF_MOUSE_BUTTON_MIDDLE:
                    inputEvent.mouseKey = MouseKey::MIDDLE_MOUSE;
                    break;
            }
            break;
        case EnumEvents::MOVE_MOUSE:
            inputEvent.mouseCoord.set(x, y);
            break;
        case EnumEvents::PRESS_KEY:
            inputEvent.pressedKey = x;
            break;
        default:
            break;
    }
    return  inputEvent;
}
