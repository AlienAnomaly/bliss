
#include "entity_manager.h"
#include "resource_manager.h"

#include <stdexcept>

namespace bliss::ecs
{
    Entity::Entity(const std::string& p_KeyName, const std::string& p_TexturePath)
    {   
        util::ResourceManager::getInstance().loadTexture(p_TexturePath, p_KeyName);
        m_TextureAtlas = util::ResourceManager::getTexture(p_KeyName);
    }

    EntityManager::EntityManager()
    {
        
    }

    EntityManager& EntityManager::getInstance() noexcept
    {   
        static EntityManager entityManager;
        return entityManager;
    }

    Entity* EntityManager::createEntity(const std::string& p_KeyName, const std::string& p_TexturePath) 
    {
        auto [it, inserted] = m_EntityMap.try_emplace(p_KeyName, p_KeyName, p_TexturePath);
        if (!inserted)
        {
            // Optional: warn if the existing entity used a different texture path.
        }
        return &it->second;
    }

    Entity* EntityManager::findEntityInMap(const std::string& p_KeyName)
    {   
        auto it = m_EntityMap.find(p_KeyName);
        if (it == m_EntityMap.end()) 
        {
            return nullptr;
        }
        return &it->second;
    }
}