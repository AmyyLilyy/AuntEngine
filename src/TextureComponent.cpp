#include "TextureComponent.h"
#include "AuntEngine.h"
#include "GameObject.h"
#include "SpacialComponent.h"
#include <raylib.h>
#include <string>

TextureComponent::TextureComponent(GameObject &owner, std::string fileName) : Component(owner)
{
    this->className = "TextureComponent";
    this->texture = AuntEngine::LoadTexture(fileName);
    SpacialComponent *spacial = (SpacialComponent *)owner.GetComponentByName("SpacialComponent");
    if (spacial == nullptr)
    {
        this->spacialComponent = new SpacialComponent(owner);
        owner.GiveComponent(*(this->spacialComponent));
        return;
    }
    this->spacialComponent = spacial;
}

TextureComponent::~TextureComponent()
{
    UnloadTexture(this->texture);
}

Texture2D TextureComponent::GetTexture()
{
    return texture;
}

SpacialComponent *TextureComponent::GetSpacialComponent()
{
    return spacialComponent;
}

void TextureComponent::Draw()
{
    DrawTexturePro(texture, Rectangle{0,0,(float)texture.width,(float)texture.height}, Rectangle{spacialComponent->GetPosition().x,spacialComponent->GetPosition().y,(float)texture.width*spacialComponent->GetScale().x,(float)texture.height*spacialComponent->GetScale().y}, Vector2{(texture.width*spacialComponent->GetScale().x)/2.0f,(texture.height*spacialComponent->GetScale().y)/2.0f}, spacialComponent->GetRotation(), WHITE);
}
