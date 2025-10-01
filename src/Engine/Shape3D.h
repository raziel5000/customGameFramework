#pragma once
#include "Shape.h"
#include "of3dPrimitives.h"

// Shape3D is a 3D specialization of Shape.
// It extends the 2D base class by embedding an of3dPrimitive,
// allowing the object to be positioned, animated, and drawn in 3D space
// while keeping the same animation and state management features of Shape.
// Currently unused and yet to be fully implemented.
class Shape3D :
    public Shape
{
private:
    of3dPrimitive primitive;
public:
    Shape3D();
    Shape3D(of3dPrimitive& parMesh);
    ~Shape3D();
    void setPrimitive(of3dPrimitive& parMesh);
    of3dPrimitive& getPrimitive();
    void setup() override;
    void update() override;
    void draw() override;

};

