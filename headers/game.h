#pragma once

#include "sdl_context.h"
#include "resource_manager.h"

namespace bliss::core
{
    class Game
    {
    public:
        Game();
        ~Game() = default;

    private:
        bool m_RunCond { true };
        
        void update(double p_DeltaTime);
        void render();
        void pollEvents();

    public:
        void run();
    };
}
