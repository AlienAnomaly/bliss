#include <iostream>

#include "resource_manager.h"
#include <SDL3_image/SDL_image.h>

namespace bliss::util
{
    ResourceManager::ResourceManager(bliss::core::SdlContext& p_Instance)
        : m_Instance(p_Instance)
    {

    }

    ResourceManager::~ResourceManager()
    {
        for (const auto& item : m_TextureMap)
            if (item.second) SDL_DestroyTexture(item.second);
    }

    const SDL_Texture* ResourceManager::getTexture(const std::string& p_KeyName) const
    {
        auto it = m_TextureMap.find(p_KeyName);
        if (it != m_TextureMap.end()) return it->second;
        return nullptr;
    }

    bool ResourceManager::loadTexture(const std::string& p_AssetPath, const std::string& p_KeyName)
    {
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

        SDL_Texture* newTexture = SDL_CreateTextureFromSurface(&m_Instance.getRendererHandle(), tempSurface);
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
}
