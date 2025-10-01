#include "BoundaryCircle.h"
#include "Engine/Constants.h"
BoundaryCircle::BoundaryCircle(float parStep) : Shape()
{
	step = parStep * GameConst::unitSize;
	radiusOffset = GameConst::unitSize;
}

BoundaryCircle::~BoundaryCircle()
{
}

void BoundaryCircle::setup()
{
	radius = getMaxRadius();
	shapeColor = ofColor::white;
	location.set(GameConst::SCREENWIDTH / 2, GameConst::SCREENHEIGHT / 2);
	shape.circle(location, radius);
	shape.setFilled(false);
	shape.setColor(shapeColor);
	shape.setCircleResolution(32);
	shape.setStrokeWidth(3);
	nonWarpedPath = shape;
}

float BoundaryCircle::getMaxRadius()
{
	return GameConst::SCREENHEIGHT / 2 - radiusOffset;
}

bool BoundaryCircle::makeSmaller()
{
	if (!(radius < GameConst::SCREENHEIGHT / 4))
	{
		radius = radius - step;
		nonWarpedPath.clear();
		nonWarpedPath.circle(location, radius);
		return true;
	}
	return false;
	
}

bool BoundaryCircle::makeLarger()
{
	if (!(radius >= GameConst::SCREENHEIGHT / 2 - radiusOffset))
	{
		radius = radius + step;
		nonWarpedPath.clear();
		nonWarpedPath.circle(location, radius);
		return true;
	}
	return false;
	
}

void BoundaryCircle::update()
{
	
	// it always takes as reference a non-warped version of the circle and it randomises its vertexes.
	shape.clear();
	shape.newSubPath();
	float osc = 1.5 * GameConst::unitSize;
	float deltaOsc = 0.75 * GameConst::unitSize;
	for (const ofPolyline& poly : nonWarpedPath.getOutline())
	{
		for (const ofVec3f&  vertex : poly.getVertices())
		{
			shape.curveTo(ofPoint(vertex.x + (ofRandom(osc) - deltaOsc), vertex.y + (ofRandom(osc) - deltaOsc), vertex.z + (ofRandom(osc) - deltaOsc)));
		}
	}
	shape.close();
	Shape::update();
}
