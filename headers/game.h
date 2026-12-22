#pragma once

#include "level_manager.h"

namespace bliss::core
{
    class Game
    {
    public:
        Game();
        ~Game() = default;

    private:
        bool m_RunCond { true };
        LevelManager m_LevelManager;
        
        void update(double p_DeltaTime);
        void render();
        void pollEvents();

    public:
        void run();
    };
}
