#pragma once
#include <unordered_map>

class GameStateManager;
enum class EnumEvents;
class InputManager;
struct InputEvent;


// InputDispatcher implements the Observer (Publisher–Subscriber) pattern.
// 
// It allows multiple InputManager instances to subscribe to a given GameStateManager
// and receive input events (mouse move, mouse press, key press).
//
// Usage:
//  - Insert an InputManager with insertInputManager().
//  - Dispatch events with dispatchEvents(), which forwards them to all subscribed managers.
//  - Remove managers individually or by owner.
//
// This decouples event producers from event consumers, enabling a flexible and
// extensible input handling architecture.

class InputDispatcher
{
	public:
		InputDispatcher();
		~InputDispatcher();
		bool insertInputManager(GameStateManager* gameMng, InputManager* inputMng);
		bool deleteInputManager(GameStateManager* gameMng, InputManager* inputMng);
		bool deleteAllInputManagersofOwner(GameStateManager* gameMng);
		void dispatchEvents(InputEvent& event);
		InputEvent inputEventResolver(EnumEvents eventType, int x = 0, int y = 0, int z = 0);
	private:
		std::unordered_multimap<GameStateManager*, InputManager*> inputMap;

};

