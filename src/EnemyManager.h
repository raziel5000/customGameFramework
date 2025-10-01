#include "Foe.h"

#pragma once

class PlayerTurret;

// EnemyManager handles the creation, update, and rendering of enemy shapes (Foes).
// It can spawn enemies at random positions along a circular boundary,
// orient them toward the center, animate their movement,
// and optionally auto-spawn new enemies at a configurable rate and speed.
class EnemyManager
{
private:
	
public:
	PlayerTurret* player;
	vector <Foe> enemyArray;
	float currentSpeed;
	float currentRate;
	float currentRadius;
	unsigned long shouldSpawnFlagMillis;
	bool shouldAutoSpawn;
	EnemyManager();
	EnemyManager(float initialSpeed, PlayerTurret* parPlayer);
	~EnemyManager();
	void createAndPushNewEnemy();
	void destroyFoe(Foe & parFoe);
	void update();
	void draw();
	void startSpawningFoesAtRate(float rateMillis);
	void stopSpawningFoes();
	void changeFoeSpawningRate(float rateMillis);
	void changeFoeSpeed(float moveSpeed);
private:
	ofPoint EnemyManager::getCoordinatesOnCircle(float degrees, float radius);
};

