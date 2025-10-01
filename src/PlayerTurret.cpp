#include "PlayerTurret.h"
#include "Engine/Constants.h"

PlayerTurret::PlayerTurret() : Shape()
{
	setup();
}

PlayerTurret::~PlayerTurret()
{
}

void PlayerTurret::setup()
{
	
	
	shape.moveTo(ofPoint(-4.5 * GameConst::unitSize, 4.5 * GameConst::unitSize));
	shape.lineTo(ofPoint(-1.5 * GameConst::unitSize, 4.5 * GameConst::unitSize));
	shape.lineTo(ofPoint(-1.5 * GameConst::unitSize, 6 * GameConst::unitSize));
	shape.lineTo(ofPoint(1.5 * GameConst::unitSize, 6 * GameConst::unitSize));
	shape.lineTo(ofPoint(1.5 * GameConst::unitSize, 4.5 * GameConst::unitSize));
	shape.lineTo(ofPoint(4.5 * GameConst::unitSize, 4.5 * GameConst::unitSize));
	shape.lineTo(ofPoint(4.5 * GameConst::unitSize, -4.5 * GameConst::unitSize));
	shape.lineTo(ofPoint(-4.5 * GameConst::unitSize, -4.5 * GameConst::unitSize));
	shape.lineTo(ofPoint(-4.5 * GameConst::unitSize, 4.5 * GameConst::unitSize));
	shapeColor = ofColor::orange;
	flashColor = ofColor::white;
	shape.setFillColor(shapeColor);
	this->height = 10.5 * GameConst::unitSize;
	this->width = 9 * GameConst::unitSize;
	shape.translate(ofPoint(width/2, height/2));
	
}