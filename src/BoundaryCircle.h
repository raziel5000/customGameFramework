#pragma once
#include "Engine/Shape.h"

// BoundaryCircle is a specialized Shape that represents a dynamic circular boundary.
// It is initialized at screen center, can grow or shrink by fixed steps, 
// and applies a randomized warping effect to its outline during update()
// to create a dynamic oscillating visual.
class BoundaryCircle :
    public Shape
{
private:
    
    ofPath nonWarpedPath;
    float step;
    float radiusOffset;
public:
    float radius;
    float pulseWidth;
    BoundaryCircle(float parStep);
    ~BoundaryCircle();
    void setup() override;
    float getMaxRadius();
    bool makeSmaller();
    bool makeLarger();
    void update();

};

