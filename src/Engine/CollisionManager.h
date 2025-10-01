#pragma once

class Shape;


// This class is to test collision between two vector-based shapes.
// It's very accurate since it doesn't work with hitboxes but it checks for any intersection between shape outlines. 
class CollisionManager
{
public:
	CollisionManager();
	~CollisionManager();
	bool testForShapesIntersection(Shape poly1, Shape poly2);
};

