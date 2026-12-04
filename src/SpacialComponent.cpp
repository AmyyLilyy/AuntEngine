#include "SpacialComponent.h"
#include "Component.h"
#include "GameObject.h"

SpacialComponent::SpacialComponent(GameObject &owner) : SpacialComponent(owner, Vector2{0,0}, 0.0f)
{
}

SpacialComponent::SpacialComponent(GameObject &owner, Vector2 position) : SpacialComponent(owner, position, 0.0f)
{
}

SpacialComponent::SpacialComponent(GameObject &owner, float rotation) : SpacialComponent(owner, Vector2{0,0}, rotation)
{
}

SpacialComponent::SpacialComponent(GameObject &owner, Vector2 position, float rotation) : SpacialComponent(owner, position, rotation, Vector2{1,1})
{
}

SpacialComponent::SpacialComponent(GameObject &owner, Vector2 position, float rotation, Vector2 scale) : Component(owner)
{
    this->className = "SpacialComponent";
    this->position = position;
    this->rotation = rotation;
    this->scale = scale;
}

Vector2 SpacialComponent::GetPosition()
{
    return position;
}

void SpacialComponent::Move(Vector2 addition)
{
    position.x += addition.x;
    position.y += addition.y;
}

void SpacialComponent::SetPosition(Vector2 position)
{
    this->position = position;
}

Vector2 SpacialComponent::GetScale()
{
    return scale;
}

void SpacialComponent::Upscale(Vector2 addition)
{
    scale.x += addition.x;
    scale.y += addition.y;
}

void SpacialComponent::SetScale(Vector2 scale)
{
    this->scale = scale;
}


float SpacialComponent::GetRotation()
{
    return rotation;
}

void SpacialComponent::Rotate(float addition)
{
    rotation += addition;
}

void SpacialComponent::SetRotation(float rotation)
{
    this->rotation = rotation;
}
