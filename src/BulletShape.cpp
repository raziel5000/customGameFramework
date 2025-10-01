#include "BulletShape.h"
#include "Engine/Constants.h"
BulletShape::BulletShape(int parX, int parY, int parSpeed, BulletOwner parOwner) : Shape(parX,parY)
{
	bulletSpeed = parSpeed;
	owner = parOwner;
	setup();
}

void BulletShape::setup()
{
	width = 1 * GameConst::unitSize;
	height = 3 * GameConst::unitSize;
	shape.rectangle(location.x, location.y, width, height);
	shape.translate(ofPoint(-width / 2, -height / 2));
	shape.setFillColor(ofColor::red);
}
