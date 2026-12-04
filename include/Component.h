#pragma once

#include <string>

class GameObject;

/// To be assigned to GameObjects to give them behaviors. Please avoid inheriting from GameObject.
class Component {
public:
    Component(GameObject &owner) : owner(owner) { className = "Component"; };
    virtual void Update() = 0;
    virtual void Draw() {};
    GameObject &GetOwner() { return owner; };
    const std::string GetClassName() { return className; };
protected:
    std::string className;
private:
    GameObject &owner;
};
