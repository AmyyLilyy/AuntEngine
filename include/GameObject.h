#pragma once 

#include "Component.h"
#include <functional>
#include <vector>
#include <string>

/// An object in the game. Avoid inheriting from GameObject.
class GameObject {
public:
    GameObject();
    /// BEWARE: This can return nullptr. Attempting to access or modify information in nullptr will lead to unexpected behavior.
    Component *GetComponentByName(std::string className);
    std::vector<std::reference_wrapper<Component>> GetComponents();
    void GiveComponent(Component &component);
    virtual void Update();
    virtual void Draw();
private:
    std::vector<std::reference_wrapper<Component>> components;
};
