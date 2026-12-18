#pragma once

#include "sdl_context.h"
#include "resource_manager.h"

namespace bliss::core
{
    class Game
    {
    public:
        Game(SdlContext& p_Instance);
        ~Game() = default;

    private:
        SdlContext& m_Instance;
        bliss::util::ResourceManager m_ResourceManager;
        bool m_RunCond { true };

        void update(double p_DeltaTime);
        void render();
        void pollEvents();

    public:
        void run();
    };
}
