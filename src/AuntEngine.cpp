#include "AuntEngine.h"
#include "raylib.h"
#include <string>

Sound AuntEngine::LoadAudio(std::string fileName)
{
    return ::LoadSound(("res/sfx/" + fileName).c_str());
}

Texture2D AuntEngine::LoadTexture(std::string fileName)
{
    return ::LoadTexture(("res/gfx/" + fileName).c_str());
}

Shader AuntEngine::LoadVertexShader(std::string fileName)
{
    return ::LoadShader(("res/shaders/" + fileName).c_str(), 0);
}

Shader AuntEngine::LoadFragmentShader(std::string fileName)
{
        return ::LoadShader(0, ("res/shaders/" + fileName).c_str());
}

Shader AuntEngine::LoadShader(std::string shaderName)
{
    std::string vsName = "res/shaders/" + shaderName + "_vs.vert";
    std::string fsName = "res/shaders/" + shaderName + "_fs.frag";
    return ::LoadShader(vsName.c_str(), fsName.c_str());
}
