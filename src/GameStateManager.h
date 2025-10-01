#pragma once
#include "Engine/Constants.h"
#include "BulletController.h"
#include "Engine/CollisionManager.h"
#include "EnemyManager.h"
#include "PlayerTurret.h"
#include "BoundaryCircle.h"
#include "TrippyBG.h"
#include "Engine/InputDispatcher.h"
#include "Engine/InputManager.h"
#include "Engine/TaskScheduleManager.h"

struct triangle {
	ofPoint x, y, z;
};

struct reboundStruct
{
	ofPoint location;
	ofPoint normal;
	bool valid = false;
};

enum class GameStatus { WAITING, RUNNING, GAMEOVER };

// GameStateManager is the central controller of the game flow.
// It manages the main game loop, game states (WAITING, RUNNING, GAMEOVER),
// entities (player, enemies, bullets, boundary, background),
// collision checks, sounds, and input (mouse, keyboard, serial/Arduino).
class GameStateManager
{
private:
	const string updateTaskID = "MAIN_UPDATE";
	const string attemptShootTaskID = "PLAYER_SHOOT";

	InputDispatcher* inputDispatcher;
	TaskScheduleManager taskScheduler;
	BulletController bulletCtrl;
	EnemyManager enemyCtrl;
	CollisionManager collisionCtrl;
	PlayerTurret playerTurret;
	BoundaryCircle boundaryCircle;
	TrippyBG trippyBG;

	ofImage splashScreenImage;
	ofTrueTypeFont font;
	ofPoint splashSize;
	ofPoint mouseCoord;

public:
	GameStatus currentStatus;
	InputManager inputManager;
	int playerScore;
	int playerLives;
	int fps;
	int comboAccumulator;
	int comboThreshold;
	float deltaMouse;
	float currentDegreeDirection;
	unsigned long shootRateMillis;
	unsigned long changeSpeedMillis;
	float initialSpeed;
	float mouseSensitivity;
	int initialRate;
	bool hasbeenRunningReset;
	bool runningSetupOnce;
	bool runningWaitingOnce;
	double secGameplayDelta;

	ofSoundPlayer ouchSound;
	ofSoundPlayer titleSound;
	ofSoundPlayer music;
	ofSoundPlayer gameOverSound;
	ofSoundPlayer laserSound;
	ofSoundPlayer boomSound;

	ofSerial serial;
	int lastSerialEncoderValue;
	int serialEncoderValue;
	int serialButtonState;
	int lastSerialRotaryButtonState;
	bool isSerialRotaryButtonAlreadypressed = false;
	bool canTriggerRotaryButtonState = true;
	int serialRotaryButtonState;
	int deltaRotary;

	GameStateManager();

	// Sets the current game status.
	void setGameStatus(GameStatus status);

	// Initializes all game components (player, enemies, boundary, background, sounds, fonts, inputs, tasks).
	void setup(InputDispatcher* inputDispatcher);

	// Main periodic update task, executed by the scheduler.
	void mainUpdateTask();

	// Periodic task: attempts to shoot a player bullet if allowed by the rate limit.
	void attemptPlayerShootBasedOnRateTask();

	// Configures the serial port to connect to an Arduino rotary encoder/gamepad.
	void configureSerialPortForRotaryController();

	// Update loop. Calls scheduled tasks (main update, shooting, etc.). Updates  the game states logic-wise.
	void update();

	// Draw loop. Draws game elements depending on the current status (WAITING, RUNNING, GAMEOVER).
	void draw();

	// Calculates horizontal delta from mouse movement and re-centers cursor.
	int calculateDeltaMouse();

	// Reads rotary encoder delta from serial device.
	int calculateDeltaRotaryEncoder();

	// Calculates turret coordinate from an angle in degrees.
	ofPoint calculateTurretCoordFromDegree(int degrees);

	// Handles mouse move events (stores current coordinates).
	void mouseMoved(InputEvent& event);

	// Handles mouse button press depending on game state.
	void mousePressed(InputEvent& event);

	// Checks if bullets hit the boundary circle; shrinks circle if true.
	void checkLaserHitBoundary();

	// Checks collisions between bullets and enemies. Removes both on hit.
	void checkLaserHitEnemy();

	// Checks collisions between enemies and the player. Applies damage logic.
	void checkEnemyHitPlayer();

	// Slows down enemies (spawn rate and speed) when the player is hit.
	void slowDownFoes();

	// Resets the game after player loss (not fully implemented).
	void resetGameAfterPlayerLoss();

	// Handles keyboard events (ESC = pause/quit).
	void keyPressed(InputEvent& event);

	// Sets a shape’s velocity toward a destination coordinate.
	void setShapeVelocityfromCoordinate(Shape& shape, ofPoint destinationPoint);

	// Reads and parses serial data from Arduino gamepad (encoder/buttons). Not currently used but functional.
	void readPackageFromSerialGamepad();

	// Checks button presses from the serial controller and maps them to actions.
	void checkSerialButtonPressed();
};
