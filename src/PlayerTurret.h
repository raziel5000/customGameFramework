#pragma once
#include "Engine/Shape.h"

// PlayerTurret is a Shape subclass representing the player's controllable unit.

class PlayerTurret : public Shape
{
	int lastMouseX;
public:
	PlayerTurret();
	~PlayerTurret();
	void setup() override;
};

