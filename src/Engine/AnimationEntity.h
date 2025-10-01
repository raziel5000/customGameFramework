#pragma once
#include "ofPoint.h"

// Defines the different criteria for animating a Shape.
// The current AnimationState determines how the shape moves or rotates.
enum class AnimationState { None, Time, Speed, Free };

class Shape;

// AnimationEntity manages the animation state of a Shape.
// It supports moving toward a coordinate at a fixed speed or duration,
// continuous free movement, and rotation toward coordinates or velocity.
// Typically, a Shape owns an AnimationEntity and delegates animation logic to it.
class AnimationEntity
{
private:
    int ANIMATIONCLOCKMILLIS = 10;
    double speed;
    int duration;
    double expectedEndtime;
    double startTime;
    double millisClock;
    AnimationState animationMode;
    double animationPercentage;
    double distanceScalar;
    bool finished;
    bool shouldStop;
    bool canStartMovingFreely;
    ofPoint destinationPoint;
    ofPoint startPoint;
    ofPoint directionPoint;

public:
    // Creates a new AnimationEntity with default values.
    // Usually owned and used internally by Shape or its subclasses.
    AnimationEntity();

    // Initializes internal variables to default (ready to animate).
    void setup();

    // Animates a Shape toward a coordinate at a fixed speed.
    // parShouldStop determines if the shape stops at destination or continues.
    // If shouldStartImmediately = true, the animation starts right away.
    void reachCoordinatebySpeed(Shape& shape, double parSpeed, ofPoint parCoordinate,
        bool parShouldStop, bool shouldStartImmediately);

    // Animates a Shape toward a coordinate in a fixed time (ms).
    // parShouldStop determines if the shape stops at destination or continues.
    // If shouldStartImmediately = true, the animation starts right away.
    void reachCoordinatebyTime(Shape& shape, int parMillis, ofPoint parCoordinate,
        bool parShouldStop, bool shouldStartImmediately);

    // Prepares start point, destination, direction, and distance for the animation.
    void configure(Shape& shape, ofPoint parCoordinate);

    // Starts the configured animation, calculating expected end time
    // based on animation mode (time or speed).
    void startReachingCoord();

    // Enables free movement mode, starting after a fixed clock interval.
    void startMovingFreely();

    // Pauses the current animation (not yet implemented).
    void pause();

    // Stops the animation immediately and marks it as finished.
    void stop();

    // Updates the Shape position/transform according to current animation state.
    // This is typically called inside Shape::update().
    void update(Shape& shape);

    // Sets a new destination point for the current animation.
    void setNewDestinationPoint(ofPoint newPoint);

    // Moves the Shape linearly with a given speed or its current velocity.
    // If parShouldStart = true, free movement begins immediately.
    void moveLinearWithSpeed(Shape& shape, float parSpeed, bool parShouldStart);

    // Rotates the Shape so it faces a given 2D coordinate.
    void rotateTowardCoordinate(Shape& shape, ofPoint parCoordinate);

    // Rotates the Shape so it faces the direction of a given velocity.
    void rotateTowardVelocity(Shape& shape, ofPoint parVelocity);

    // Changes the linear speed of the current animation, keeping direction.
    void changeLinearSpeed(float newSpeed);

    // Resets direction vector from the Shape’s velocity.
    void resetDirectionFromShapeVelocity(Shape& shape);

    // Resets Shape’s rotation to default orientation (0,1,0),
    // accounting for openFrameworks pivot at (0,0) position on screen.
    void resetRotation(Shape& shape);
};
