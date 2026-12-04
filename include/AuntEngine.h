#pragma once

#include "raylib.h"
#include <string>

class AuntEngine {
public:
    static Sound LoadAudio(std::string fileName);
    static Texture2D LoadTexture(std::string fileName);
    static Shader LoadVertexShader(std::string fileName);
    static Shader LoadFragmentShader(std::string fileName);
    static Shader LoadShader(std::string shaderName);
};
