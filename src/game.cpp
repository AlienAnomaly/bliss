#include "game.h"

#include <iostream>

namespace bliss::core
{
    Game::Game(SdlContext& p_Instance)
        : m_Instance(p_Instance), m_ResourceManager(p_Instance)
    {

    }

    void Game::update(double p_DeltaTime)
    {

    }

    void Game::render()
    {
        SDL_SetRenderDrawColor(&m_Instance.getRendererHandle(), 100, 20, 40, 255);
        SDL_RenderClear(&m_Instance.getRendererHandle());
        SDL_RenderPresent(&m_Instance.getRendererHandle());
    }

    void Game::pollEvents()
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
                case SDL_EVENT_QUIT: {
                    m_RunCond = false;
                } break;

                case SDL_EVENT_WINDOW_RESIZED: {
                    int newWidth = event.window.data1;
                    int newHeight = event.window.data2;
                    SDL_WindowID id = event.window.windowID;
                } break;
            }
        }
    }

    void Game::run()
    {
        const double maxFrameTime = 0.25;
        const double fixedDt = 1.0 / 60.0;
        const float freq = (double)SDL_GetPerformanceFrequency();

        uint64_t lastTime = SDL_GetPerformanceCounter();
        double accumulator = 0.0;

        while (m_RunCond)
        {
            uint64_t currentTime = SDL_GetPerformanceCounter();
            double frameTime = (double)(currentTime - lastTime) / freq;
            lastTime = currentTime;

            if (frameTime > maxFrameTime)
                frameTime = maxFrameTime;

            accumulator += frameTime;
            pollEvents();

            while (accumulator >= fixedDt)
            {
                update(fixedDt);
                accumulator -= fixedDt;

                std::cout << "Delta: " << fixedDt << "\n";
            }

            render();
        }
    }
}
