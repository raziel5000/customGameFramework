#pragma once
#include "Engine/Shape.h"
#include "Engine/Constants.h"

// TrippyBG is a visual effect manager that spawns and animates semi-transparent shapes.
// It randomly places circles on the screen, makes them grow over time,
// and removes them when they exceed a maximum size, producing a dynamic, psychedelic background.
class TrippyBG :
    public Shape
{
private:
    const int shapeLimit = 100;
    const int maxWidth = 30 * GameConst::unitSize;
    vector <std::shared_ptr<Shape>> arrayShapes;
    std::unique_ptr<ofMesh[]>meshes;
    double millisCounterSpawn;
    int millisFrequency;
    float osc;
    float deltaOsc;
public:
   
    TrippyBG();
    ~TrippyBG();
    void setup() override;
    void update() override;

    // If isStartVersion is true, draws them in white (used in main menu).
    // Otherwise draws them in random orange/yellow tones.
    void draw(bool isStartVersion);
};

