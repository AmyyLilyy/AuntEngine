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
#ifdef PLATFORM_DESKTOP
    return ::LoadShader(("res/shaders/" + fileName).c_str(), 0);
#else
    return ::LoadShader(("res/shaders/" + fileName + "-old").c_str(), 0);
#endif
}

Shader AuntEngine::LoadFragmentShader(std::string fileName)
{
#ifdef PLATFORM_DESKTOP
        return ::LoadShader(0, ("res/shaders/" + fileName).c_str());
#else
        return ::LoadShader(0, ("res/shaders/" + fileName + "-old").c_str());
#endif
}

Shader AuntEngine::LoadShader(std::string shaderName)
{
#ifdef PLATFORM_DESKTOP
    std::string vsName = "res/shaders/" + shaderName + "_vs.vert";
    std::string fsName = "res/shaders/" + shaderName + "_fs.frag";
#else
    std::string vsName = "res/shaders/" + shaderName + "_vs.vert-old";
    std::string fsName = "res/shaders/" + shaderName + "_fs.frag-old";
#endif
    return ::LoadShader(vsName.c_str(), fsName.c_str());
}
