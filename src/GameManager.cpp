#include "GameManager.h"
#include "Component.h"
#include "GameObject.h"
#include <functional>
#include <vector>

std::vector<std::reference_wrapper<GameObject>> GameManager::gameObjects = {};

std::vector<std::reference_wrapper<GameObject>> GameManager::GetObjectsWithComponent(std::string className)
{
    std::vector<std::reference_wrapper<GameObject>> result = {};
    for (GameObject &object : gameObjects)
    {
        for (Component &component : object.GetComponents())
        {
            if (className == component.GetClassName())
            {
                result.push_back(object);
            }
        }
    }
    return result;
}

void GameManager::AddObject(GameObject &object)
{
    gameObjects.push_back(object);
}

void GameManager::Update()
{
    for (GameObject &object : gameObjects)
    {
        object.Update();
    }
}

void GameManager::Draw()
{
    for (GameObject &object : gameObjects)
    {
        object.Draw();
    }
}
