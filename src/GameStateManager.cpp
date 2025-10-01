#include "GameStateManager.h"

GameStateManager::GameStateManager()
	: playerTurret(), enemyCtrl(), collisionCtrl(), boundaryCircle(2), trippyBG(),
	runningSetupOnce(false), currentStatus(GameStatus::WAITING),
	inputManager(InputMode::TRADITIONAL)
{
}


void GameStateManager::setGameStatus(GameStatus status)
{
	currentStatus = status;
}

void GameStateManager::setup(InputDispatcher* inputDispatcher)
{
	// Reset player and game stats
	playerScore = 0;
	playerLives = 3;
	initialSpeed = 0.1;
	initialRate = 1000;
	secGameplayDelta = 0;
	shootRateMillis = 200;

	// Basic OF setup
	ofSetEscapeQuitsApp(false);
	ofBackground(20);
	currentStatus = GameStatus::WAITING;
	fps = 60;
	ofSetFrameRate(fps);
	ofHideCursor();
	mouseCoord.set(0, 0);
	ofEnableAlphaBlending();

	// Load splash screen image
	splashScreenImage.load("splash-screen.png");
	splashSize.set(500, 250);
	splashScreenImage.resize(splashSize.x, splashSize.y);

	// Rotary encoder initialization
	serialEncoderValue = 0;
	serialButtonState = 0;
	serialRotaryButtonState = 0;
	lastSerialRotaryButtonState = 0;
	deltaRotary = 0;
	configureSerialPortForRotaryController();

	// Player setup
	playerTurret.setInstantLocation(ofPoint(GameConst::SCREENWIDTH / 2, GameConst::SCREENHEIGHT / 2));
	enemyCtrl.currentSpeed = initialSpeed;
	enemyCtrl.player = &playerTurret;
	boundaryCircle.setup();
	enemyCtrl.currentRadius = boundaryCircle.radius;

	mouseSensitivity = 0.3;
	deltaMouse = 0;

	// Font setup
	font.load("vector-waves.ttf", 24);
	font.setLetterSpacing(1.5);

	hasbeenRunningReset = false;
	runningWaitingOnce = false;

	// TODO: Create a proper sound manager class. 
	titleSound.load("title.wav");    titleSound.setMultiPlay(false);  titleSound.setLoop(false);
	ouchSound.load("ouch.wav");      ouchSound.setMultiPlay(true);
	music.load("music.mp3");         music.setMultiPlay(false);       music.setLoop(true);
	gameOverSound.load("game_over.wav"); gameOverSound.setMultiPlay(false);
	laserSound.load("laser.wav");    laserSound.setMultiPlay(true);
	boomSound.load("boom.wav");      boomSound.setMultiPlay(true);

	// Setup input manager with lambdas
	inputManager.addEventListener(EnumEvents::PRESS_MOUSE, [this](InputEvent& event) { this->mousePressed(event); });
	inputManager.addEventListener(EnumEvents::MOVE_MOUSE, [this](InputEvent& event) { this->mouseMoved(event); });
	inputManager.addEventListener(EnumEvents::PRESS_KEY, [this](InputEvent& event) { this->keyPressed(event); });

	// Attach input manager to dispatcher
	this->inputDispatcher = inputDispatcher;
	this->inputDispatcher->insertInputManager(this, &inputManager);

	// Schedule main loop tasks
	TaskSchedule mainUpdateTask(
		changeSpeedMillis,
		[this] { this->mainUpdateTask(); },
		updateTaskID);

	TaskSchedule attemptShootTask(
		shootRateMillis,
		[this] { this->attemptPlayerShootBasedOnRateTask(); },
		attemptShootTaskID);

	taskScheduler.scheduleNewTask(mainUpdateTask);
	taskScheduler.scheduleNewTask(attemptShootTask);
}

void GameStateManager::attemptPlayerShootBasedOnRateTask()
{
	// Create bullet + play sound
	bulletCtrl.createNewBulletFromEntityandShoot(playerTurret, BulletShape::BulletOwner::PLAYER);
	laserSound.play();
}

void GameStateManager::mainUpdateTask()
{
	float sineSize;

	switch (currentStatus)
	{
	case GameStatus::WAITING:
		// Play title sound only once
		if (!runningWaitingOnce)
		{
			music.stop();
			titleSound.play();
			runningWaitingOnce = true;
		}
		// Animate splash screen size with sine wave
		sineSize = (sin(ofGetElapsedTimef() * 2) * 0.001) + 1;
		splashSize.set(splashSize.x * sineSize, splashSize.y * sineSize);
		trippyBG.update();
		break;

	case GameStatus::RUNNING:
		// First-time setup when entering RUNNING state
		if (!runningSetupOnce)
		{
			currentDegreeDirection = 0;
			deltaMouse = 0;
			secGameplayDelta = ofGetElapsedTimef();
			comboAccumulator = 0;
			comboThreshold = 3;
			boundaryCircle.shape.clear();
			boundaryCircle.setup();
			enemyCtrl.enemyArray.clear();
			enemyCtrl.currentRadius = boundaryCircle.radius;
			enemyCtrl.startSpawningFoesAtRate(initialRate);
			music.play();
			runningSetupOnce = true;
			deltaMouse = calculateDeltaMouse();
		}

		// Update turret angle from mouse delta
		deltaMouse = calculateDeltaMouse() * mouseSensitivity;
		currentDegreeDirection += deltaMouse;
		playerTurret.rotateTowardCoordinate(calculateTurretCoordFromDegree(currentDegreeDirection));
		playerTurret.update();

		enemyCtrl.update();
		bulletCtrl.update();

		// Update bullets
		for (BulletShape& bullet : bulletCtrl.bulletShapeSet) {
			bullet.update();
		}

		// Collision checks
		checkEnemyHitPlayer();
		checkLaserHitEnemy();
		checkLaserHitBoundary();

		// Gradually increase difficulty
		enemyCtrl.changeFoeSpawningRate(enemyCtrl.currentRate - 0.2);
		enemyCtrl.changeFoeSpeed(enemyCtrl.currentSpeed + 0.00005);

		boundaryCircle.update();
		trippyBG.update();
		break;

	case GameStatus::GAMEOVER:
		// Cleanup and play sound only once
		if (!hasbeenRunningReset)
		{
			hasbeenRunningReset = true;
			enemyCtrl.stopSpawningFoes();
			enemyCtrl.enemyArray.clear();
			boundaryCircle.radius = boundaryCircle.getMaxRadius();
			music.stop();
			gameOverSound.play();
		}
		break;
	}
}

void GameStateManager::configureSerialPortForRotaryController()
{
	try {
		// List available ports
		vector<ofSerialDeviceInfo> devices = serial.getDeviceList();
		for (auto& d : devices) {
			ofLogNotice() << "Serial port found: " << d.getDeviceID() << " - " << d.getDeviceName();
		}

		// Attempt to open port
		std::string portName = "COM6";
		int baudRate = 19200;

		bool success = serial.setup(portName, baudRate);
		if (!success) {
			throw std::runtime_error("Cannot open serial port '" + portName + "' at baud rate " + std::to_string(baudRate));
		}
		ofLogNotice() << "Serial port'" << portName << "' successfully opened at " << baudRate << " baud.";
	}
	catch (const std::exception& e) {
		ofLogError() << "Warning: " << e.what();
	}
}

// Continuous update loop
void GameStateManager::update()
{
	taskScheduler.callTaskByID(updateTaskID);
}

void GameStateManager::draw()
{
	switch (currentStatus)
	{
	case GameStatus::WAITING:
		trippyBG.draw(true);
		splashScreenImage.draw(
			GameConst::SCREENWIDTH / 2 - splashSize.x / 2,
			GameConst::SCREENHEIGHT / 2 - splashSize.y / 2,
			splashSize.x, splashSize.y);
		break;

	case GameStatus::RUNNING:
		trippyBG.draw(false);

		// Draw bullets
		for (BulletShape& bullet : bulletCtrl.bulletShapeSet) {
			bullet.draw();
		}
		playerTurret.draw();
		enemyCtrl.draw();
		boundaryCircle.draw();
		break;

	case GameStatus::GAMEOVER:
		// Display game over message and player score
		std::stringstream ss;
		ss << "We're Doomed!" << "\n" << "Your record : " << std::fixed << std::setprecision(0) << secGameplayDelta << " sec.";
		std::string messaggio = ss.str();
		ofRectangle rect = font.getStringBoundingBox(messaggio, 0, 0);
		font.drawString(messaggio,
			GameConst::SCREENWIDTH / 2 - rect.getWidth() / 2,
			GameConst::SCREENHEIGHT / 2 - rect.getHeight() / 2);
		break;
	}
}

int GameStateManager::calculateDeltaMouse()
{
	// Reset cursor to screen center and measure displacement
	int currentMouse = ((GameConst::SCREENWIDTH / 2) - mouseCoord.x) * -1;
	int winX = ofGetWindowPositionX();
	int winY = ofGetWindowPositionY();
	int centerX = winX + GameConst::SCREENWIDTH / 2;
	int centerY = winY + GameConst::SCREENHEIGHT / 2;
	SetCursorPos(centerX, centerY);
	mouseCoord.set(GameConst::SCREENWIDTH / 2, GameConst::SCREENHEIGHT / 2);
	return currentMouse;
}

// Handles Arduino rotary encoder input
int GameStateManager::calculateDeltaRotaryEncoder()
{
	readPackageFromSerialGamepad();
	int deltaEncoderValue = serialEncoderValue - lastSerialEncoderValue;
	lastSerialEncoderValue = serialEncoderValue;
	return deltaEncoderValue;
}

ofPoint GameStateManager::calculateTurretCoordFromDegree(int degrees)
{
	// Convert degrees to radians
	float radians = degrees * (PI / 180.0);

	// Calculate coordinates on circle edge
	float x = (GameConst::SCREENWIDTH / 2) * std::cos(radians);
	float y = (GameConst::SCREENHEIGHT / 2) * std::sin(radians);

	return ofPoint(x + (GameConst::SCREENWIDTH / 2.0f), y + (GameConst::SCREENHEIGHT / 2.0f));
}

void GameStateManager::checkLaserHitEnemy()
{
	bool bulletCollided = false;
	for (BulletShape& bullet : bulletCtrl.bulletShapeSet)
	{
		for (Foe& foe : enemyCtrl.enemyArray)
		{
			bulletCollided = collisionCtrl.testForShapesIntersection(bullet, foe);
			if (bulletCollided)
			{
				boomSound.play();
				foe.isDead = bulletCollided;
				bullet.isDead = foe.isDead;
				comboAccumulator++;
				if (comboAccumulator >= comboThreshold)
				{
					boundaryCircle.makeLarger();
					comboAccumulator = 0;
				}
				break;
			}
		}
	}

	// Remove destroyed foes and bullets
	enemyCtrl.enemyArray.erase(
		std::remove_if(enemyCtrl.enemyArray.begin(), enemyCtrl.enemyArray.end(),
			[](const Foe& foe) { return foe.isDead; }),
		enemyCtrl.enemyArray.end());

	bulletCtrl.bulletShapeSet.erase(
		std::remove_if(bulletCtrl.bulletShapeSet.begin(), bulletCtrl.bulletShapeSet.end(),
			[](const BulletShape& bullet) { return bullet.isDead; }),
		bulletCtrl.bulletShapeSet.end());
}

void GameStateManager::checkLaserHitBoundary()
{
	for (BulletShape& bullet : bulletCtrl.bulletShapeSet)
	{
		float distance = ofPoint(GameConst::SCREENWIDTH / 2, GameConst::SCREENHEIGHT / 2).distance(bullet.location);

		if (distance >= boundaryCircle.radius)
		{
			ouchSound.play();
			bullet.isDead = true;
			bool canContinue = boundaryCircle.makeSmaller();
			if (!canContinue)
			{
				currentStatus = GameStatus::GAMEOVER;
				music.stop();
				gameOverSound.play();
				secGameplayDelta = ofGetElapsedTimef() - secGameplayDelta;
				return;
			}
			slowDownFoes();
		}
	}

	// Remove bullets marked as dead
	bulletCtrl.bulletShapeSet.erase(
		std::remove_if(bulletCtrl.bulletShapeSet.begin(), bulletCtrl.bulletShapeSet.end(),
			[](const BulletShape& bullet) { return bullet.isDead; }),
		bulletCtrl.bulletShapeSet.end());
}

void GameStateManager::checkEnemyHitPlayer()
{
	// Lambda checks all enemies against player hitbox, removes any that collide
	auto newEnd = std::remove_if(enemyCtrl.enemyArray.begin(), enemyCtrl.enemyArray.end(),
		[this](const Foe& foe) {
			return collisionCtrl.testForShapesIntersection(playerTurret, foe);
		});

	bool hasErased = (newEnd != enemyCtrl.enemyArray.end());
	enemyCtrl.enemyArray.erase(newEnd, enemyCtrl.enemyArray.end());

	if (hasErased) {
		ouchSound.play();
		playerTurret.flash();
		bool canContinue = boundaryCircle.makeSmaller();
		if (!canContinue)
		{
			currentStatus = GameStatus::GAMEOVER;
			music.stop();
			gameOverSound.play();
			secGameplayDelta = ofGetElapsedTimef() - secGameplayDelta;
			return;
		}
		enemyCtrl.currentRadius = boundaryCircle.radius;
		slowDownFoes();
	}
}

void GameStateManager::slowDownFoes()
{
	// Adjust spawning and speed to slow down enemies
	if (enemyCtrl.currentRate <= initialRate - 50) enemyCtrl.changeFoeSpawningRate(enemyCtrl.currentRate + 50);
	if (enemyCtrl.currentSpeed >= initialSpeed + 0.01) enemyCtrl.changeFoeSpeed(enemyCtrl.currentSpeed - 0.01);
}

void GameStateManager::resetGameAfterPlayerLoss()
{
	// Not implemented yet
}

void GameStateManager::keyPressed(InputEvent& event)
{
	switch (event.pressedKey)
	{
	case 27: // ESC key
		if (currentStatus != GameStatus::WAITING)
		{
			ofClear(0);
			ofSetColor(ofColor::white);
			currentStatus = GameStatus::WAITING;
			hasbeenRunningReset = false;
			runningWaitingOnce = false;
		}
		else ofExit();
		break;
	default:
		break;
	}
}

void GameStateManager::mouseMoved(InputEvent& event)
{
	mouseCoord.set(event.mouseCoord.x, event.mouseCoord.y);
}

void GameStateManager::mousePressed(InputEvent& event)
{
	switch (currentStatus)
	{
	case GameStatus::WAITING:
		currentStatus = GameStatus::RUNNING;
		runningSetupOnce = false;
		break;
	case GameStatus::RUNNING:
		taskScheduler.callTaskByID(attemptShootTaskID);
		break;
	case GameStatus::GAMEOVER:
		currentStatus = GameStatus::WAITING;
		music.stop();
		titleSound.play();
		break;
	default:
		break;
	}
}

// Might be moved to Shape or a physics-related class
void GameStateManager::setShapeVelocityfromCoordinate(Shape& shape, ofPoint destinationPoint)
{
	shape.velocity.set(destinationPoint - shape.location);
}

void GameStateManager::readPackageFromSerialGamepad()
{
	while (serial.available() >= 6) {
		if (serial.readByte() == 0xAA) {
			uint8_t payload[5];
			int numRead = serial.readBytes(payload, 5);  // LSB, MSB, btn1, btn2, checksum

			uint8_t lsb = payload[0];
			uint8_t msb = payload[1];
			uint8_t button1 = payload[2];  // External button
			uint8_t button2 = payload[3];  // Encoder button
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

void GameStateManager::checkSerialButtonPressed()
{
	// Handle Arduino button press
	if (serialButtonState == 1)
	{
		switch (currentStatus)
		{
		case GameStatus::RUNNING:
			taskScheduler.callTaskByID(attemptShootTaskID);
			break;
		default:
			break;
		}
	}

	// Handle rotary encoder push
	if (serialRotaryButtonState == 1 && canTriggerRotaryButtonState)
	{
		switch (currentStatus)
		{
		case GameStatus::WAITING:
			currentStatus = GameStatus::RUNNING;
			runningSetupOnce = false;
			break;
		case GameStatus::GAMEOVER:
			currentStatus = GameStatus::WAITING;
			titleSound.play();
			break;
		default:
			break;
		}
		canTriggerRotaryButtonState = false;
	}
}
