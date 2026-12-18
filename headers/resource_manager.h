#pragma once

#include <string>
#include <unordered_map>
#include <SDL3/SDL.h>

#include "sdl_context.h"

// namespace bliss { namespace core { class SdlContext; } }

namespace bliss::util
{
    class ResourceManager
    {
    public:
        ResourceManager(bliss::core::SdlContext& p_Instance);
        ~ResourceManager();

        const SDL_Texture* getTexture(const std::string& p_KeyName) const;
        bool loadTexture(const std::string& p_AssetPath, const std::string& p_KeyName);

    private:
        bliss::core::SdlContext& m_Instance;
        std::unordered_map<std::string, SDL_Texture*> m_TextureMap;
    };
}
