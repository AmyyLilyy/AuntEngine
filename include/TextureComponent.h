#pragma once

#include "SpacialComponent.h"
#include <raylib.h>
#include <string>

class TextureComponent : public Component
{
public:
    /// Be careful: This constructor will give the owner a SpacialComponent if none is found.
    TextureComponent(GameObject &owner, std::string fileName);
    ~TextureComponent();
    Texture2D GetTexture();
    SpacialComponent *GetSpacialComponent();
    virtual void Update() override {};
    virtual void Draw() override;
private:
    SpacialComponent *spacialComponent;
    Texture2D texture;
};
