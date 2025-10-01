#include "TrippyBG.h"
#include <array>

TrippyBG::TrippyBG()
    : meshes(std::make_unique<ofMesh[]>(shapeLimit)),
    millisCounterSpawn(0),
    millisFrequency(100),
    osc(1.0 * GameConst::unitSize),
    deltaOsc(0.5 * GameConst::unitSize)
{
}

TrippyBG::~TrippyBG()
{
}

void TrippyBG::setup()
{
}

void TrippyBG::update()
{
    // Spawn new shapes at regular intervals
    if (ofGetElapsedTimeMillis() > millisCounterSpawn)
    {
        millisCounterSpawn = ofGetElapsedTimeMillis() + millisFrequency;

        // Create a new shape if we are under the shape limit
        if (arrayShapes.size() < shapeLimit)
        {
            std::shared_ptr<Shape> shapePtr = std::make_shared<Shape>();
            shapePtr->location.set(ofRandom(GameConst::SCREENWIDTH), ofRandom(GameConst::SCREENHEIGHT));
            shapePtr->shape.circle(shapePtr->location, 1);
            shapePtr->shape.setCircleResolution(10);
            shapePtr->shape.setFilled(true);
            shapePtr->width = 1;

            // Semi-transparent random color
            shapePtr->shapeColor = ofColor(ofRandom(255), ofRandom(255), 0, 50);
            shapePtr->shape.setColor(shapePtr->shapeColor);

            arrayShapes.push_back(shapePtr);
        }
    }

    int iter = 0;

    // Grow shapes each frame, remove when exceeding max size
    arrayShapes.erase(
        std::remove_if(arrayShapes.begin(), arrayShapes.end(),
            [this, &iter](std::shared_ptr<Shape>& shape) {
                shape->width = shape->width + 2;

                if (shape->width < maxWidth)
                {
                    // Redraw with new size
                    shape->shape.circle(shape->location, shape->width);
                    shape->shape.setColor(shape->shapeColor);

                    // Save tessellated mesh for drawing
                    meshes[iter] = shape->shape.getTessellation();
                    iter++;
                }
                else
                {
                    // Mark for removal
                    shape->isDead = true;
                }
                return shape->isDead;
            }),
        arrayShapes.end());
}


void TrippyBG::draw(bool isStartVersion)
{
    ofColor colore;
    if (isStartVersion) colore = ofColor(255, 10);

    // Draw all stored meshes with random/semi-transparent colors
    for (std::size_t i = 0; i < shapeLimit; ++i) {
        const ofMesh& mesh = meshes[i];
        ofPushMatrix();
        if (!isStartVersion) colore = ofColor(ofRandom(255), ofRandom(255), 0, 20);
        ofSetColor(colore);
        mesh.draw();
        ofPopMatrix();
    }

    // Reset draw color to white
    ofSetColor(ofColor::white);
}
