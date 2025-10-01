#pragma once
#include "Constants.h"
#include "ofPoint.h"
#include "ofSerial.h"
#include <unordered_map>
#include <functional>
#include <string>

enum class InputMode { TRADITIONAL, ROTARY};
enum class EnumEvents {NONE,ESCAPE_KEY,PRESS_MOUSE,MOVE_MOUSE, PRESS_KEY};
enum class MouseKey{NONE,LEFT_MOUSE,RIGHT_MOUSE, MIDDLE_MOUSE};


// InputEvent is a lightweight data structure that encapsulates the details
// of a single input action in the system.
//
// It represents events such as mouse movement, mouse button press,
// or key press, and stores the associated metadata:
//
//  - type: the kind of input event (EnumEvents)
//  - mouseCoord: the 2D coordinates of the mouse when the event occurred
//  - mouseKey: which mouse button was pressed, if applicable
//  - pressedKey: the keyboard key code, if applicable
//
// InputEvent provides a default constructor that initializes to a "no event"
// state, and an overloaded constructor to build a fully specified event.
//
// This struct acts as the standard message passed between InputDispatcher
// (publisher) and InputManager (subscriber) to decouple event creation
// from event handling.
struct InputEvent
{
	EnumEvents type;
	ofPoint mouseCoord;
	MouseKey mouseKey;
	int pressedKey;
	InputEvent() :type(EnumEvents::NONE), mouseKey(MouseKey::NONE), mouseCoord(0.0f, 0.0f), pressedKey(-1) {}
	InputEvent(EnumEvents ty, MouseKey mousek, ofPoint mouseC, int pressedK) :
		type(ty), mouseKey(mousek), mouseCoord(mouseC), pressedKey(pressedK) {
	}
};

// InputManager implements the Observer (Subscriber) role in the event system.
//
// It allows clients to register and remove callbacks for specific input events
// (mouse move, mouse press, key press). When an event occurs, the corresponding
// callback is invoked if present.
//
// Usage:
//  - Add a callback with addEventListener(EnumEvents, std::function).
//  - Remove it with removeEventListener().
//  - InputDispatcher triggers mouseMoved(), mousePressed(), or keyPressed()
//    which in turn invoke the registered callbacks.
//
// Additionally, InputManager provides functionality to configure and read from
// a serial port (a custom-made Arduino game controller). It parses incoming data,
// validates checksums, and updates internal state accordingly. Tested but currently not used. 
//
// This design decouples input event handling logic from the event dispatching,
// making it flexible to extend with new input sources or event types.
class InputManager
{
private:
	ofPoint mouseCoord;
	std::unordered_map<EnumEvents, std::function<void(InputEvent&)>> callbackEvents;
	InputMode inputMode;
	ofSerial serial;
	int lastSerialEncoderValue;
	int serialEncoderValue;
	int serialButtonState;
	int lastSerialRotaryButtonState;
	bool isSerialRotaryButtonAlreadypressed = false;
	bool canTriggerRotaryButtonState = true;
	int serialRotaryButtonState;
	int deltaRotary;
	std::string portName;     // es. COM3 on Windows, /dev/ttyUSB0 on Linux/Mac
	int baudRate;
public:
	InputManager() = default;
	InputManager(InputMode mode, std::string port="COM6", int baud=19200);
	~InputManager();

	// Registers a callback for a given input event.
	// If the event already has a callback, it gets overwritten.
	void addEventListener(EnumEvents inputEnum, std::function<void(InputEvent event)> callback);

	// Removes the callback associated with a given input event.
	void removeEventListener(EnumEvents inputEnum);

	// Triggers the callback for MOVE_MOUSE, if registered.
	virtual void mouseMoved(InputEvent& event);

	// Triggers the callback for PRESS_MOUSE, if registered.
	virtual void mousePressed(InputEvent& event);

	// Triggers the callback for PRESS_KEY, if registered.
	virtual void keyPressed(InputEvent& event);

	// Configures the serial port for use with an external rotary controller.
	// Lists available ports and attempts to open the given port at the given baud rate.
	void configureSerialPortForRotaryController();

	// Reads and parses a data package from the custom serial gamepad.
	// Updates encoder values, button states, and performs checksum validation.
	void readPackageFromSerialGamepad();

	// Checks if the rotary/gamepad button has been pressed (stub, to implement).
	void checkSerialButtonPressed();

	// Calculates the delta variation of the rotary encoder since last update.
	int calculateDeltaRotaryEncoder();

	// Calculates the delta movement of the mouse since last update.
	int calculateDeltaMouse();
	
};

