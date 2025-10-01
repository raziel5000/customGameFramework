#pragma once
#include "BulletShape.h"


// BulletController manages the lifecycle of bullets fired in the game.
// It handles spawning bullets from entities, assigning them velocity
// and animations, updating their state, and removing those that go
// out of the playable screen boundaries.
class BulletController
{
private:
	int bulletSpeed;
	
public:
	vector <BulletShape> bulletShapeSet;
	BulletController();
	~BulletController();
	void setNewBulletsSpeed(int newSpeed);
	int getCurrentBulletsSpeed();
	void createNewBulletFromEntityandShoot(Shape& shape, BulletShape::BulletOwner owner);
	void checkPlayerOutBoundBullets();
	void update();

};

