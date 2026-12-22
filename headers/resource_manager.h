#pragma once

#include <string>
#include <unordered_map>
#include <SDL3/SDL.h>

#include "sdl_context.h"

namespace bliss::util
{
    class ResourceManager
    {
    private:
        ResourceManager();
        ~ResourceManager();
    
    public:    
        static ResourceManager& getInstance() noexcept;

        ResourceManager(const ResourceManager&) = delete;
        ResourceManager(const ResourceManager&&) = delete;
        ResourceManager& operator=(const ResourceManager&) = delete;
        ResourceManager& operator=(const ResourceManager&&) = delete;
    
        static SDL_Texture* getTexture(const std::string& p_KeyName);
        static bool loadTexture(const std::string& p_AssetPath, const std::string& p_KeyName);
    
    public:
        std::unordered_map<std::string, SDL_Texture*> getTextures() const;   

    private:
        static std::unordered_map<std::string, SDL_Texture*> m_TextureMap;
    };
}
