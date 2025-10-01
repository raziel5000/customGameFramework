#pragma once
#include "Engine/Shape.h"

// Foe is a specialized Shape representing an enemy entity
class Foe :
    public Shape
{
public:
    Foe();
    ~Foe();
    void setup() override;
};

