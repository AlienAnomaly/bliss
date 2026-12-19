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
        ~Entity();

    public:
        SDL_Point position;
        SDL_Point dimensions;
    };

    class EntityManager
    {
    public:
        EntityManager();
        ~EntityManager() = default;

    private:
        Entity& CreateEntity(const std::string& p_KeyName, const std::string& p_TexturePath);
        Entity& FindEntityInMap(const std::string& p_KeyName);
    };
}