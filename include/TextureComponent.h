#pragma once

#include "SpacialComponent.h"
#include <raylib.h>
#include <string>

class TextureComponent : public Component
{
public:
    /// Be careful: This constructor will by default give the owner a SpacialComponent.
    TextureComponent(GameObject &owner, std::string fileName);
    /// If you choose not to give the owner a SpacialComponent, you MUST give the owner one BEFORE constructing this component.
    TextureComponent(GameObject &owner, std::string fileName, bool giveSpacialComponent);
    Texture2D GetTexture();
    SpacialComponent *GetSpacialComponent();
    virtual void Update() override {};
    virtual void Draw() override;
private:
    SpacialComponent *spacialComponent;
    Texture2D texture;
};
