#include "TextureComponent.h"
#include "AuntEngine.h"
#include "GameObject.h"
#include "SpacialComponent.h"
#include <raylib.h>
#include <string>

TextureComponent::TextureComponent(GameObject &owner, std::string fileName) : TextureComponent(owner, fileName, true)
{
}

TextureComponent::TextureComponent(GameObject &owner, std::string fileName, bool giveSpacialComponent) : Component(owner)
{
    this->className = "TextureComponent";
    this->texture = AuntEngine::LoadTexture(fileName);
    if (giveSpacialComponent)
    {
        this->spacialComponent = new SpacialComponent(owner);
        owner.GiveComponent(*(this->spacialComponent));
    }
    else {
        SpacialComponent *spacial = (SpacialComponent *)owner.GetComponentByName("SpacialComponent");
        if (spacial == nullptr)
        {
            this->spacialComponent = new SpacialComponent(owner);
            owner.GiveComponent(*(this->spacialComponent));
            return;
        }
        // TODO: This could be making a copy of the SpacialComponent, check if any modifications to the SpacialComponent isn't working.
        this->spacialComponent = spacial;
    }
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
