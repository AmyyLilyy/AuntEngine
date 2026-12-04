#pragma once

#include "Component.h"
#include <raylib.h>

class SpacialComponent : public Component {
public:
    SpacialComponent(GameObject &owner);
    SpacialComponent(GameObject &owner, Vector2 position);
    SpacialComponent(GameObject &owner, float rotation);
    SpacialComponent(GameObject &owner, Vector2 position, float rotation);
    SpacialComponent(GameObject &owner, Vector2 position, float rotation, Vector2 scale);
    Vector2 GetPosition();
    void Move(Vector2 addition);
    void SetPosition(Vector2 position);
    Vector2 GetScale();
    void Upscale(Vector2 addition);
    void SetScale(Vector2 scale);
    float GetRotation();
    void Rotate(float addition);
    void SetRotation(float rotation);
    virtual void Update() override {};
    virtual void Draw() override {};
private:
    Vector2 position;
    Vector2 scale;
    float rotation;
};
