#include "Foe.h"
#include "Engine/Constants.h"

Foe::Foe() : Shape()
{
	setup();
}

Foe::~Foe()
{
}

void Foe::setup()
{
	shapeColor = ofColor::red;
	flashColor = ofColor::white;
	shape.setColor(shapeColor);
	shape.setFilled(true);
	shape.setStrokeWidth(2);
	shape.moveTo(ofPoint(-2 * GameConst::unitSize, 0 * GameConst::unitSize));
	shape.lineTo(ofPoint(0 * GameConst::unitSize, 2 * GameConst::unitSize));
	shape.lineTo(ofPoint(2 * GameConst::unitSize, 0 * GameConst::unitSize));
	shape.lineTo(ofPoint(0 * GameConst::unitSize, -2 * GameConst::unitSize));
	shape.lineTo(ofPoint(-2 * GameConst::unitSize, 0 * GameConst::unitSize));
	shape.close();
	
	ofPath armPath;
	armPath.setFilled(false);
	armPath.setColor(shapeColor);
	armPath.setStrokeWidth(2);
	armPath.moveTo(ofPoint(0 * GameConst::unitSize, 0 * GameConst::unitSize));
	armPath.lineTo(ofPoint(-1 * GameConst::unitSize, -1 * GameConst::unitSize));
	armPath.lineTo(ofPoint(-2 * GameConst::unitSize, 0 * GameConst::unitSize));
	armPath.lineTo(ofPoint(-2 * GameConst::unitSize, 0 * GameConst::unitSize));
	armPath.lineTo(ofPoint(-1 * GameConst::unitSize, -1 * GameConst::unitSize));
	armPath.lineTo(ofPoint(0 * GameConst::unitSize, 0 * GameConst::unitSize));
	armPath.translate(ofPoint(-2 * GameConst::unitSize, 0));
	shape.newSubPath();
	shape.append(armPath);
	shape.close();
	armPath.translate(ofPoint(6 * GameConst::unitSize, 0));
	shape.newSubPath();
	shape.append(armPath);
	shape.close();

	height = 4 * GameConst::unitSize;
	width = 8 * GameConst::unitSize;

	shape.translate(ofPoint(width / 2, height/ 2));
}
