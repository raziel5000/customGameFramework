#include "EnemyManager.h"
#include "PlayerTurret.h"
#include "Engine/Constants.h"

EnemyManager::EnemyManager() :
    currentRadius(0.0f), currentRate(1000), player(nullptr),
    currentSpeed(1), shouldAutoSpawn(false), shouldSpawnFlagMillis(0) {
}

EnemyManager::EnemyManager(float initialSpeed, PlayerTurret* parPlayer)
    : currentRadius(0.0f), currentRate(0.0f), currentSpeed(initialSpeed),
    player(parPlayer), shouldAutoSpawn(false), shouldSpawnFlagMillis(0) {
}

EnemyManager::~EnemyManager()
{
}

void EnemyManager::createAndPushNewEnemy()
{
    // Divide the circle into 12 spawning points
    int scattoGradi = 360 / 12;
    int randomMult = (int)ofRandom(12);

    // Get the actual coordinates of the spawning point on the circle around the player turret. 
    ofPoint coordinate = getCoordinatesOnCircle(scattoGradi * randomMult, currentRadius);


    enemyArray.push_back(Foe());
    // position the Foe and adjust its location so it's relative to the center of the screen.
    enemyArray.back().setInstantLocation(
        coordinate + ofPoint(GameConst::SCREENWIDTH / 2, GameConst::SCREENHEIGHT / 2));

    // Compute the center point of the screen adjusted by the enemy’s dimensions
    // Needed to set the foe's destination point
    ofPoint adjustedEnemyCenterCoord(
        ofPoint(GameConst::SCREENWIDTH / 2, GameConst::SCREENHEIGHT / 2) -
        ofPoint(enemyArray.back().width / 2, enemyArray.back().height / 2));

    enemyArray.back().rotateTowardCoordinate(adjustedEnemyCenterCoord);

    enemyArray.back().reachCoordinatebySpeed(currentSpeed, adjustedEnemyCenterCoord, true, true);

    // Trigger flashing effect when spawned
    enemyArray.back().flash();
}

void EnemyManager::destroyFoe(Foe& parFoe)
{
    // Placeholder for custom logic to remove or handle a destroyed enemy
}

void EnemyManager::update()
{
    // Update all enemies (movement, animations, etc.)
    for (Foe& foe : enemyArray) {
        foe.update();
    }

    // If auto-spawn is enabled, check timer and spawn new enemies at the given rate
    if (shouldAutoSpawn)
    {
        if (ofGetElapsedTimeMillis() > shouldSpawnFlagMillis)
        {
            shouldSpawnFlagMillis = ofGetElapsedTimeMillis() + currentRate;
            createAndPushNewEnemy();
        }
    }
}

void EnemyManager::draw()
{
    // Render all active enemies
    for (Foe& foe : enemyArray) {
        foe.draw();
    }
}

void EnemyManager::startSpawningFoesAtRate(float rateMillis)
{
    currentRate = rateMillis;
    shouldAutoSpawn = true;
}

void EnemyManager::stopSpawningFoes()
{
    shouldAutoSpawn = false;
}

void EnemyManager::changeFoeSpawningRate(float rateMillis)
{
    currentRate = rateMillis;
}

void EnemyManager::changeFoeSpeed(float moveSpeed)
{
    currentSpeed = moveSpeed;
}

// Return a 2D point given an angle (in degrees) and a radius on a circle
ofPoint EnemyManager::getCoordinatesOnCircle(float degrees, float radius)
{
    float radians = degrees * (PI / 180.0f);

    float x = radius * std::cos(radians);
    float y = radius * std::sin(radians);

    return ofPoint(x, y);
}
