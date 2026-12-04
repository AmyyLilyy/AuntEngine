#include "GameObject.h"
#include "Component.h"

GameObject::GameObject()
{
}

Component *GameObject::GetComponentByName(std::string className)
{
    for (Component &component : components)
    {
        if (component.GetClassName() == className)
            return &component;
    }
    return NULL;
}

std::vector<std::reference_wrapper<Component>> GameObject::GetComponents()
{
    return components;
}

void GameObject::GiveComponent(Component &component)
{
    components.push_back(component);
}

void GameObject::Update()
{
    for (Component &component : components)
    {
        component.Update();
    }
}

void GameObject::Draw()
{
    for (Component &component : components)
    {
        component.Draw();
    }
}
