#include "PhysicsComponent.h"
#include "GameObject.h"
#include "Component.h"
#include "box2d/box2d.h"
#include "box2d/math_functions.h"
#include "box2d/math_types.h"
#include "raylib.h"

PhysicsComponent::PhysicsComponent(GameObject &owner, b2BodyId &bodyID) : Component(owner), bodyID(bodyID)
{
    this->className = "PhysicsComponent";
    SpacialComponent *spacial = (SpacialComponent *)owner.GetComponentByName("SpacialComponent");
    if (spacial == nullptr)
    {
        this->spacialComponent = new SpacialComponent(owner);
        owner.GiveComponent(*(this->spacialComponent));
        return;
    }
    this->spacialComponent = spacial;
}

b2BodyId &PhysicsComponent::GetBodyID()
{
    return bodyID;
}

void PhysicsComponent::Update()
{
    b2Pos b2Position = b2Body_GetPosition(bodyID);
    b2Rot b2Rotation = b2Body_GetRotation(bodyID);
    float radians = b2Rot_GetAngle(b2Rotation);
    spacialComponent->SetPosition(Vector2{b2Position.x, b2Position.y});
    spacialComponent->SetRotation(radians*RAD2DEG);
}
