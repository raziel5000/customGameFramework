#pragma once
#include "Engine/Shape.h"



// BulletShape is a specialized Shape representing a projectile.
// It defines its own size, color, and orientation to be used by BulletController.
class BulletShape : public Shape
{
public:
    enum class BulletOwner { PLAYER, ENEMY };
    int bulletSpeed;
    BulletOwner owner;
    ofPoint destinationPoint;
    BulletShape(int parX, int parY, int parSpeed, BulletOwner parOwner);
    void setup();
};

