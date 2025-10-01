#include "InputManager.h"
#include <functional>
#include <vector>
#include <ofLog.h>

InputManager::InputManager(InputMode mode, std::string port, int baud):inputMode(mode),portName(port),baudRate(baud)
{
}

InputManager::~InputManager()
{
}

void InputManager::addEventListener(EnumEvents inputEnum, std::function<void(InputEvent event)> callback)
{
	// If the event hasn't been inserted yet, it inserts it on the fly. 
	// if it's been already inserted it gets overwritten.
	if (callbackEvents.find(inputEnum) == callbackEvents.end())
		callbackEvents.emplace(inputEnum, callback);
	else
		callbackEvents[inputEnum] = callback;
}

void InputManager::removeEventListener(EnumEvents inputEnum)
{
	callbackEvents.erase(inputEnum);
}

void InputManager::mouseMoved(InputEvent& event)
{
	if (callbackEvents.find(EnumEvents::MOVE_MOUSE) != callbackEvents.end())
	{
		callbackEvents[EnumEvents::MOVE_MOUSE](event);
	}
	
}

void InputManager::mousePressed(InputEvent& event)
{
	if (callbackEvents.find(EnumEvents::PRESS_MOUSE) != callbackEvents.end())
	{
		callbackEvents[EnumEvents::PRESS_MOUSE](event);
	}
	
}

void InputManager::keyPressed(InputEvent& event)
{
	if (callbackEvents.find(EnumEvents::PRESS_KEY) != callbackEvents.end())
	{
		callbackEvents[EnumEvents::PRESS_KEY](event);
	}
}

void InputManager::configureSerialPortForRotaryController()
{
	try {
		// Mostra le porte disponibili nella console
		std::vector<ofSerialDeviceInfo> devices = serial.getDeviceList();
		for (auto& d : devices) {
			ofLogNotice() << "Serial port found: " << d.getDeviceID() << " - " << d.getDeviceName();
		}

		// Port parameters
		// ex. COM3 on Windows, /dev/ttyUSB0 on Linux/Mac
		std::string portName = "COM6";     
		int baudRate = 19200;              

		// Tentativo di apertura
		bool success = serial.setup(portName, baudRate);
		if (!success) {
			throw std::runtime_error(
				"Cannot open serial port '" + portName +
				"' at baud rate " + std::to_string(baudRate)
			);
		}
		ofLogNotice() << "Serial port'" << portName << "' successfully opened at "
			<< baudRate << " baud.";
	}
	catch (const std::exception& e) {
		ofLogError() << "Warning: " << e.what();
		// Optional instruction: kill the program if rotary encoder is mandatory. 
		//std::exit(EXIT_FAILURE);
	}
}

// Not used on this project. 
void InputManager::readPackageFromSerialGamepad()
{
	while (serial.available() >= 6) {
		if (serial.readByte() == 0xAA) {
			// LSB, MSB, btn1, btn2, checksum
			uint8_t payload[5];
			int numRead = serial.readBytes(payload, 5);  

			uint8_t lsb = payload[0];
			uint8_t msb = payload[1];
			// External button
			uint8_t button1 = payload[2];
			// Encoder taster
			uint8_t button2 = payload[3];
			uint8_t checksum = payload[4];

			uint8_t computedChecksum = (lsb + msb + button1 + button2) & 0xFF;

			if (checksum == computedChecksum) {
				serialEncoderValue = lsb | (msb << 8);
				serialButtonState = (int)button1;
				serialRotaryButtonState = (int)button2;

				if (serialRotaryButtonState == 0)
					canTriggerRotaryButtonState = true;

				ofLog() << "Encoder: " << serialEncoderValue
					<< " | ButtonExt: " << serialButtonState
					<< " | Taster: " << serialRotaryButtonState;
			}
			else {
				ofLogWarning() << "Checksum mismatch!";
			}
		}
	}
}

// The following functions are not implemented on this specific project. 

void InputManager::checkSerialButtonPressed()
{
	
}

int InputManager::calculateDeltaRotaryEncoder()
{
	return 0;
}

int InputManager::calculateDeltaMouse()
{
	return 0;
}
