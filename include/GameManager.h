#pragma once

#include "GameObject.h"
#include <functional>
#include <vector>

class GameManager {
public:
    static void AddObject(GameObject &object);
    static void RemoveObject(GameObject &object);
    /// Avoid calling this function for performance reasons.
    static std::vector<std::reference_wrapper<GameObject>> GetObjectsWithComponent(std::string className);
    static void Update();
    static void Draw();
private:
    static std::vector<std::reference_wrapper<GameObject>> gameObjects;
};
