#include "AnimationEntity.h"
#include "Shape.h"


AnimationEntity::AnimationEntity(){}

void AnimationEntity::setup()
{
	canStartMovingFreely = false;
	speed = 1;
	animationPercentage = 0.0;
	duration = 0;
	expectedEndtime = 0.0;
	startTime = 0.0;
	finished = false;
	shouldStop = true;
	animationMode = AnimationState::None;
}

void AnimationEntity::reachCoordinatebySpeed(Shape& shape, double parSpeed, ofPoint parCoordinate, bool parShouldStop, bool shouldStartImmediately)
{
	animationMode = AnimationState::Speed;
	shouldStop = parShouldStop;
	speed = parSpeed;
	configure(shape,parCoordinate);
	if (shouldStartImmediately) startReachingCoord();
}

void AnimationEntity::reachCoordinatebyTime(Shape& shape, int parMillis, ofPoint parCoordinate, bool parShouldStop, bool shouldStartImmediately)
{
	animationMode = AnimationState::Time;
	shouldStop = parShouldStop;
	duration = parMillis;
	configure(shape, parCoordinate);
	if (shouldStartImmediately) startReachingCoord();
}


void AnimationEntity::configure(Shape& shape, ofPoint parCoordinate)
{
	//calcola il vettore che porta a quella direzione.
	destinationPoint.set(parCoordinate);
	startPoint.set(shape.location);
	directionPoint.set(destinationPoint - startPoint);
	distanceScalar = startPoint.distance(destinationPoint);
}


void AnimationEntity::startReachingCoord()
{
	startTime = ofGetElapsedTimeMillis();

	switch (animationMode)
	{
	case AnimationState::Time:
		expectedEndtime = startTime + duration;
		break;
	case AnimationState::Speed:
		expectedEndtime = startTime + (distanceScalar/ speed);
		break;
	default: break;
	}
	
}


void AnimationEntity::startMovingFreely()
{
	startTime = ofGetElapsedTimeMillis() + ANIMATIONCLOCKMILLIS;
	canStartMovingFreely = true;
}

//TO DO
void AnimationEntity::pause()
{
}


void AnimationEntity::stop()
{
	finished = true;
}


// This method is called in the update() method of Shape. If any, it processes animation calculations by directly manipulating the assigned shape object by reference.
void AnimationEntity::update(Shape& shape)
{
	switch (animationMode)
	{
	case AnimationState::Speed:
	case AnimationState::Time:
		if (!finished)
		{
			animationPercentage = ofMap(ofGetElapsedTimeMillis(), startTime, expectedEndtime, 0.0, 1.0, false);
			if ((animationPercentage >= 0.0 && animationPercentage <= 1.0) || !shouldStop)
			{
				ofPoint interpPoint = startPoint.getInterpolated(destinationPoint, animationPercentage);
			
				ofPoint deltaPoint;
				deltaPoint.set(interpPoint - shape.location);
				shape.location.set(interpPoint);
				shape.shape.translate(deltaPoint);
			}
			else stop();
		}
		break;
	case AnimationState::Free:
		if (canStartMovingFreely)
		{
			if (ofGetElapsedTimeMillis() > startTime)
			{
				startTime = ofGetElapsedTimeMillis() + ANIMATIONCLOCKMILLIS;

				ofPoint newLocationPoint;
				newLocationPoint.set(shape.location + directionPoint);
				
				ofPoint deltaPoint = newLocationPoint - shape.location;
				shape.shape.translate(deltaPoint);
				shape.location.set(newLocationPoint);
				
			}
			
		}
		break;
	default:
		break;
	}
	
	
	
}

void AnimationEntity::moveLinearWithSpeed(Shape& shape, float parSpeed = -1.0f, bool parShouldStart = true)
{
	animationMode = AnimationState::Free;
	speed = (parSpeed < 0.0) ? shape.velocity.length() : parSpeed;
	directionPoint.set(shape.velocity.getNormalized());
	
	directionPoint.set(directionPoint * speed);
	if (parShouldStart) startMovingFreely();
}

void AnimationEntity::rotateTowardCoordinate(Shape& shape, ofPoint parCoordinate)
{

	resetRotation(shape);

	ofPoint rotationDelta(parCoordinate - shape.location);
	rotationDelta.normalize();
	shape.rotation.normalize();
	float rotationDeg = shape.rotation.angle(rotationDelta);
	
	if (rotationDelta.x > 0) rotationDeg = 360 - rotationDeg;

	ofPoint translateToZero(shape.location * -1);
	shape.shape.translate(translateToZero);

	ofPoint translateToCenter(ofPoint(shape.width / 2, shape.height / 2) * -1);
	shape.shape.translate(translateToCenter);

	shape.shape.rotate(rotationDeg, ofVec3f(0, 0, 1));

	ofPoint returnToPosition(shape.location);
	shape.shape.translate(returnToPosition);
	ofPoint returnToCenter(ofPoint(shape.width / 2, shape.height / 2) * 1);
	shape.shape.translate(returnToCenter);
	shape.rotation.set(rotationDelta);
}

// It rotates a shape based on a given 2D point representing a velocity in 2D space. 
void AnimationEntity::rotateTowardVelocity(Shape& shape, ofPoint parVelocity)
{
	resetRotation(shape);
	parVelocity.normalize();
	shape.rotation.normalize();
	float rotationDeg = shape.rotation.angle(parVelocity);

	// Determines the rotation direction.
	ofVec3f cross = shape.rotation.getCrossed(parVelocity);
	if (cross.z < 0) rotationDeg = -rotationDeg;

	ofPoint translateToZero(shape.location * -1);
	shape.shape.translate(translateToZero);

	ofPoint translateToCenter(ofPoint(shape.width / 2, shape.height / 2) * -1);
	shape.shape.translate(translateToCenter);

	shape.shape.rotate(rotationDeg, ofVec3f(0, 0, 1));

	ofPoint returnToPosition(shape.location + ofPoint(shape.width / 2, shape.height / 2));
	shape.shape.translate(returnToPosition);

	shape.rotation.set(parVelocity);

}


void AnimationEntity::changeLinearSpeed(float newSpeed)
{
	speed = newSpeed;
	directionPoint.normalize();
	directionPoint.set(directionPoint * speed);
}
void AnimationEntity::resetDirectionFromShapeVelocity(Shape& shape)
{
	directionPoint.set(shape.velocity.getNormalized() * speed);
}


void AnimationEntity::setNewDestinationPoint(ofPoint newPoint)
{
	destinationPoint.set(newPoint);
}



void AnimationEntity::resetRotation(Shape& shape)
{
		ofPoint zeroPoint(0, 1, 0);
		float rotationDeltaDeg = shape.rotation.angle(zeroPoint);
		
		// The shape must be translated to (0,0) before rotating it, because regardless its position on space its pivot stays on (0,0).
		// This behaviour is sadly embedded into openFrameworks. The next plan is to switch to SDL3 and leave openFrameworks behind.

		if (shape.rotation.x < 0) rotationDeltaDeg *= -1;
		ofPoint translateToZero(shape.location * -1);
		shape.shape.translate(translateToZero);

		ofPoint translateToCenter(ofPoint(shape.width / 2, shape.height / 2) * -1);
		shape.shape.translate(translateToCenter);

		shape.shape.rotateDeg(rotationDeltaDeg, ofVec3f(0, 0, 1));

		ofPoint returnToPosition(shape.location + ofPoint(shape.width / 2, shape.height / 2));
		shape.shape.translate(returnToPosition);

		shape.rotation.set(zeroPoint);
}

