#pragma once
#include "ofMain.h"
#include "AnimationEntity.h"

// Shape is a base graphical entity that can be drawn, animated, and flashed.
// It stores position, velocity, rotation, colors, and dimensions.
// Animation and movement logic are delegated to an internal AnimationEntity.
class Shape
{
private:
	float flashCounter;
	float flashRythm;
	float flashTimes;
	float flashTimer;
	bool shouldFlash;
	AnimationEntity animator;

public:
	ofPath shape;
	ofPoint velocity;
	ofPoint location;
	ofPoint rotation;
	ofColor shapeColor;
	ofColor flashColor;
	float rotationDeg;
	float scale;
	bool isAnimationSet;
	bool isDead;
	int width;
	int height;
	Shape();
	~Shape();
	Shape(int parX, int parY);
	Shape(int parX, int parY, float parRotation);

    // Called once to initialize shape-specific resources.
    virtual void setup();

    // Called each frame to update shape state (delegates to animator if active).
    virtual void update();

    // Draws the shape to screen, also applying flash effect if enabled.
    virtual void draw();

    // Handles flashing logic (switch between normal and flashColor).
    void checkFlash();

    // Animates movement toward a coordinate at a given speed.
    void reachCoordinatebySpeed(double parSpeed, ofPoint parCoordinate,
        bool parShouldStop, bool shouldStartImmediately);

    // Animates movement toward a coordinate within a fixed time.
    void reachCoordinatebyTime(int parMillis, ofPoint parCoordinate,
        bool parShouldStop, bool shouldStartImmediately);

    // Starts the configured reach animation (time or speed based).
    void startReachingCoord();

    // Starts continuous free movement mode.
    void startMovingFreely();

    // Pauses the current animation.
    void pauseMoving();

    // Stops the current animation immediately.
    void stopMoving();

    // Updates the destination point for an active animation.
    void setNewDestinationPoint(ofPoint newPoint);

    // Moves linearly based on velocity, with optional speed override.
    void moveLinearWithSpeedFromVelocity(float parSpeed, bool parShouldStart);

    // Changes the current animation speed while keeping direction.
    void changeLinearSpeed(float newSpeed);

    // Resets direction vector from current velocity.
    void resetDirectionFromShapeVelocity();

    // Rotates the shape so it faces a given coordinate.
    void rotateTowardCoordinate(ofPoint parCoordinate);

    // Rotates the shape so it faces a given velocity vector.
    void rotateTowardVelocity(ofPoint parVelocity);

    // Instantly sets shape position to a coordinate.
    void setInstantLocation(ofPoint parCoordinate);

    // Triggers a flashing effect for a fixed number of cycles.
    void flash();
};

