#include "BulletController.h"
#include "Engine/Constants.h"

BulletController::BulletController() : bulletSpeed(10)
{
}

BulletController::~BulletController()
{
}

void BulletController::setNewBulletsSpeed(int newSpeed)
{
	bulletSpeed = newSpeed;
}

int BulletController::getCurrentBulletsSpeed()
{
	return bulletSpeed;
}

void BulletController::createNewBulletFromEntityandShoot(Shape& shape, BulletShape::BulletOwner owner)
{
	ofPoint bulletLocation(0, 0);

	// If the bullet is fired by the player, offset the spawn point so it appears
	// at the "front" of the player's shape (center + half height along rotation).
	if (owner == BulletShape::BulletOwner::PLAYER)
	{
		ofPoint adjustedOffset = shape.rotation.scale(shape.height / 2);
		bulletLocation.set(shape.location + ofPoint(shape.width / 2, shape.height / 2) + adjustedOffset);
	}
	// If not player-owned, spawn directly at the shape’s current location
	else bulletLocation.set(shape.location);

	// Create new BulletShape and push it to the list
	bulletShapeSet.push_back(BulletShape(bulletLocation.x, bulletLocation.y, bulletSpeed, BulletShape::BulletOwner::PLAYER));

	// Re-adjust the bullet’s location so it is centered correctly
	bulletShapeSet.back().location.set(
		bulletShapeSet.back().location.x - (bulletShapeSet.back().width / 2),
		bulletShapeSet.back().location.y - (bulletShapeSet.back().height / 2));

	// Orient bullet so that it matches the shooter’s rotation
	bulletShapeSet.back().rotateTowardVelocity(shape.rotation);

	// Assign velocity equal to the rotation vector
	bulletShapeSet.back().velocity.set(bulletShapeSet.back().rotation);

	// Assign a linear animation in the velocity direction at bullet speed
	bulletShapeSet.back().moveLinearWithSpeedFromVelocity(bulletShapeSet.back().bulletSpeed, true);
}

// Removes bullets that go outside of the circular screen bounds
void BulletController::checkPlayerOutBoundBullets()
{
	float screenRadius = GameConst::SCREENWIDTH / 2;
	ofPoint centerVector(GameConst::SCREENWIDTH / 2, GameConst::SCREENHEIGHT / 2);

	// Lambda removes bullets whose distance from center exceeds screen radius
	bulletShapeSet.erase(
		std::remove_if(bulletShapeSet.begin(), bulletShapeSet.end(),
			[screenRadius, centerVector](const BulletShape& bullet) {
				ofPoint distanceFromCenter = bullet.location - centerVector;
				return distanceFromCenter.length() >= screenRadius;
			}),
		bulletShapeSet.end());
}

void BulletController::update()
{
	// First remove bullets out of bounds, then keep animating the rest
	checkPlayerOutBoundBullets();
}