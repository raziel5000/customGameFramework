#include "Shape.h"



Shape::Shape() : shape()
{
	location.set(0.0, 0.0, 0.0);
	velocity.set(0.0, 0.0, 0.0);
	rotation.set(0.0, 1.0, 0.0);
	rotationDeg = 0.0f;
	scale = 1.0f;
	animator.setup();
	isAnimationSet = false;
	width = 0;
	height = 0;
	isDead = false;
	shouldFlash = false;
	flashCounter = 7;
	flashRythm = 50;
	flashTimer = 0;
}

Shape::~Shape()
{
}

Shape::Shape(int parX, int parY) : shape()
{
	location.set(parX,parY, 0.0);
	velocity.set(0.0, 0.0, 0.0);
	rotation.set(0.0, 1.0, 0.0);
	rotationDeg = 0.0f;
	scale = 1.0f;
	width = 0;
	height = 0;
	animator.setup();
	isAnimationSet = false;
	isDead = false;
	shouldFlash = false;
	flashCounter = 6;
	flashRythm = 200;
	flashTimer = 0;
}

Shape::Shape(int parX, int parY, float parRotation) : shape()
{
	location.set(parX, parY, 0.0);
	velocity.set(0.0, 0.0, 0.0);
	rotation.set(0.0, 1.0, 0.0);
	scale = 1.0f;
	width = 0;
	height = 0;
	rotationDeg = parRotation;
	animator.setup();
	isAnimationSet = false;
	isDead = false;
	shouldFlash = false;
	flashCounter = 6;
	flashRythm = 200;
	flashTimer = 0;
}

void Shape::setup()
{
	//This is meant to be empty. It must be ovverrided by a subclass in order to actually design its vector shape.  
}

void Shape::draw()
{
	checkFlash();
	shape.draw();
}


void Shape::checkFlash()
{
	if (shouldFlash)
	{

		if (ofGetElapsedTimeMillis() > (flashTimer + flashRythm))
		{
			flashTimer = ofGetElapsedTimeMillis();
			flashCounter--;
			if (flashCounter <= 0)
			{
				flashCounter = 7;
				shouldFlash = false;
				return;
			}
			else
			{
				if (shape.getFillColor() == shapeColor)
					shape.setColor(flashColor);
				else shape.setColor(shapeColor);
			}

		}

	}
}
void Shape::update()
{
	if (isAnimationSet) animator.update(*this);
}

void Shape::reachCoordinatebySpeed(double parSpeed, ofPoint parCoordinate, bool parShouldStop, bool shouldStartImmediately)
{
	isAnimationSet = true;
	animator.reachCoordinatebySpeed(*this, parSpeed, parCoordinate, parShouldStop, shouldStartImmediately);
}

void Shape::reachCoordinatebyTime(int parMillis, ofPoint parCoordinate, bool parShouldStop, bool shouldStartImmediately)
{
	isAnimationSet = true;
	animator.reachCoordinatebyTime(*this, parMillis,parCoordinate, parShouldStop, shouldStartImmediately);
}

void Shape::startReachingCoord()
{
	if(isAnimationSet) animator.startReachingCoord();
}

void Shape::startMovingFreely()
{
	if(isAnimationSet) animator.startMovingFreely();
}

void Shape::pauseMoving()
{
	if(isAnimationSet) animator.pause();
}

void Shape::stopMoving()
{
	if(isAnimationSet) animator.stop();
}

void Shape::setNewDestinationPoint(ofPoint newPoint)
{
	if(isAnimationSet) animator.setNewDestinationPoint(newPoint);
}

void Shape::moveLinearWithSpeedFromVelocity(float parSpeed, bool parShouldStart)
{
	isAnimationSet = true;
	animator.moveLinearWithSpeed(*this, parSpeed, parShouldStart);
}

void Shape::changeLinearSpeed(float newSpeed)
{
	if(isAnimationSet) animator.changeLinearSpeed(newSpeed);
}

void Shape::resetDirectionFromShapeVelocity()
{
	if(isAnimationSet) animator.resetDirectionFromShapeVelocity(*this);
}

void Shape::rotateTowardCoordinate(ofPoint parCoordinate)
{
	animator.rotateTowardCoordinate(*this, parCoordinate);
}

void Shape::rotateTowardVelocity(ofPoint parVelocity)
{
	animator.rotateTowardVelocity(*this, parVelocity);
}

void Shape::setInstantLocation(ofPoint parCoordinate)
{
	parCoordinate = parCoordinate - (ofPoint(width / 2, height / 2));
	ofPoint newPoint = parCoordinate - location;
	shape.translate(newPoint);
	location.x = parCoordinate.x;
	location.y = parCoordinate.y;

}

void Shape::flash()
{
	// flash reset
	if (shouldFlash)
	{
		flashCounter = 7;
		flashTimer = 0;
		shape.setColor(shapeColor);
	}
	shouldFlash = true;
}
