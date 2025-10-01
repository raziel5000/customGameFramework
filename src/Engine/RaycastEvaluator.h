#pragma once
#include <ofPoint.h>
#include <vector>
#include "ofMesh.h"

class ofMatrix4x4;
class Shape3D;



// RaycastEvaluator encapsulates raycasting-based collision detection.
// It provides methods to test intersections between moving shapes and mesh faces,
// calculate hit points and normals, and optionally compute rebound directions.
class RaycastEvaluator
{
private:
	// Numerical tolerance used in the Möller–Trumbore intersection test.
	// Prevents false negatives due to floating-point precision errors.
	const float EPSILON = 1e-6f;

public:
	struct triangle {
		ofPoint x, y, z;
		triangle() : x(0, 0, 0), y(0, 0, 0), z(0, 0, 0) {}
		triangle(ofPoint parX, ofPoint parY, ofPoint parZ) : x(parX), y(parY), z(parZ) {}
	};

	// Contains the result of a ray–mesh intersection.
	// If valid = true, location is the hit point and normal is the surface normal.
	struct reboundStruct {
		ofPoint location;
		ofPoint normal;
		bool valid;
		reboundStruct() : location(0, 0, 0), normal(0, 0, 0), valid(false) {}
	};

	RaycastEvaluator();
	~RaycastEvaluator();

	// Checks if the trajectory of a collider shape intersects
	// with any face of the target shape (boolean result only, simple version).
	bool simpleRaycastCollisionCheckByVelocity(Shape3D& colliderShape3D, Shape3D& collidedShape3D);

	// Returns all intersections between a collider’s trajectory and the faces of the target shape.
	// Useful for cases like projectiles passing through geometry.
	std::vector<reboundStruct> calculateAllIntersectionsByVelocity(Shape3D& colliderShape3D, Shape3D& collidedShape3D);

	// Computes the distance between a given point and a mesh face,
	// taking into account the global transform matrix of the 3D shape.
	// (Currently not used anywhere)
	ofPoint calculatePointToFaceDistance(ofMatrix4x4& matrix, ofPoint& point, ofMeshFace& face);

	// Tests if a ray (origin + direction) intersects with a given triangle face
	// of the collided shape. Implements the Möller–Trumbore algorithm.
	// Used internally in loops by other functions.
	reboundStruct rayIntersectsTriangle(Shape3D& collidedShape,
		ofPoint& rayOrigin,
		ofPoint& rayDirection,
		triangle triangle);

	// Calculates the reflection vector of an incoming direction
	// given the surface normal at the collision point.
	ofPoint reboundVectorResolver(const ofPoint& direction, const ofPoint& normal);
};
