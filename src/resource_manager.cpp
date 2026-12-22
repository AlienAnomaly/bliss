#include <iostream>

#include "resource_manager.h"
#include <SDL3_image/SDL_image.h>

namespace bliss::util
{
    std::unordered_map<std::string, SDL_Texture*> ResourceManager::m_TextureMap;

    ResourceManager::ResourceManager()
    {

    }

    ResourceManager::~ResourceManager()
    {
        for (const auto& item : m_TextureMap)
            if (item.second) SDL_DestroyTexture(item.second);
    }

    ResourceManager& ResourceManager::getInstance() noexcept
    {   
        static ResourceManager resourceManager;
        return resourceManager;
    }

    SDL_Texture* ResourceManager::getTexture(const std::string& p_KeyName)
    {
        auto it = m_TextureMap.find(p_KeyName);
        if (it != m_TextureMap.end()) return it->second;
        return nullptr;
    }

    bool ResourceManager::loadTexture(const std::string& p_AssetPath, const std::string& p_KeyName)
    {
        SDL_Renderer* renderer = &core::SdlContext::getInstance().getRendererHandle();

        if (m_TextureMap.find(p_KeyName) != m_TextureMap.end()) return true;

        SDL_Surface* tempSurface = IMG_Load(p_AssetPath.c_str());
        if (!tempSurface)
        {
            // TODO: Log errors here
            std::cout 
                << "Failed to create temporary image surface. Error: " 
                << SDL_GetError() 
                << "\n";
            return false;
        }

        SDL_Texture* newTexture = SDL_CreateTextureFromSurface(renderer, tempSurface);
        if (!newTexture)
        {
            // TODO: Log errors here
            std::cout 
                << "Failed to create finalized texture: "
                << SDL_GetError()
                << "\n";
                
            SDL_DestroySurface(tempSurface);
            return false;
        }

        SDL_DestroySurface(tempSurface);

        if (newTexture)
            m_TextureMap[p_KeyName] = newTexture;

        return true;
    }

    std::unordered_map<std::string, SDL_Texture*> ResourceManager::getTextures() const
    {
        return m_TextureMap;
    }
}
