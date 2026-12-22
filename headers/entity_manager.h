#pragma once

#include <vector>
#include <unordered_map>

#include "sdl_context.h"

namespace bliss::ecs
{
    class Entity
    {
    public:
        Entity(const std::string& p_KeyName, const std::string& p_TexturePath);
        ~Entity() = default;

    private:
        SDL_FRect m_Rect { 0.f, 0.f, 0.f, 0.f };
        SDL_Texture* m_TextureAtlas { nullptr };

    public:
        void setPosition(float p_XPos, float p_YPos) const noexcept;
        void getPosition() const noexcept;
    };

    class EntityManager
    {
    public:
        static EntityManager& getInstance() noexcept;

        EntityManager(const EntityManager&) = delete;
        EntityManager(const EntityManager&&) = delete;
        EntityManager& operator=(const EntityManager&) = delete;
        EntityManager& operator=(const EntityManager&&) = delete;

    private:
        EntityManager();
        ~EntityManager() = default;

    private:
        std::unordered_map<std::string, Entity> m_EntityMap;

    public:
        Entity* createEntity(const std::string& p_KeyName, const std::string& p_TexturePath);
        Entity* findEntityInMap(const std::string& p_KeyName);
    };
}