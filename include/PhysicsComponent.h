#pragma once

#include "Component.h"
#include "SpacialComponent.h"
#include "box2d/id.h"

// Pixels per meter
#define PPM (48)

class PhysicsComponent : public Component
{
public:
    /// Be careful: This constructor will give the owner a SpacialComponent if none is found
    PhysicsComponent(GameObject &owner, b2BodyId &bodyID);
    b2BodyId &GetBodyID();
    virtual void Update() override;
    virtual void Draw() override {};
private:
    b2BodyId &bodyID;
    SpacialComponent *spacialComponent;
};
