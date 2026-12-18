#include "sdl_context.h"

#include <stdexcept>

namespace bliss::core
{
    SdlContext::SdlContext(const std::string& p_Title, int p_Width, int p_Height)
    {
        if (!SDL_Init(SDL_INIT_VIDEO))
            throw std::runtime_error("Failed to init SDL. Error: " + std::string(SDL_GetError()));

        m_WindowHandle = std::shared_ptr<SDL_Window>(
            SDL_CreateWindow(
                p_Title.c_str(),
                p_Width,
                p_Height,
                SDL_WINDOW_RESIZABLE
            ), SDL_DestroyWindow
        );

        if (!m_WindowHandle)
            throw std::runtime_error("Failed to init SDL window. Error: " + std::string(SDL_GetError()));

        m_RendererHandle = std::shared_ptr<SDL_Renderer>(
            SDL_CreateRenderer(
                m_WindowHandle.get(),
                nullptr
            ), SDL_DestroyRenderer
        );

        if (!m_RendererHandle)
            throw std::runtime_error("Failed to init SDL renderer. Error: " + std::string(SDL_GetError()));

        SDL_SetRenderLogicalPresentation(m_RendererHandle.get(), 1280, 720, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    }

    SdlContext::~SdlContext()
    {
        m_RendererHandle.reset();
        m_WindowHandle.reset();
        SDL_Quit();
    }

    SDL_Window& SdlContext::getWindowHandle() const noexcept
    {
        return *m_WindowHandle;
    }

    SDL_Point SdlContext::getDimensions() const noexcept
    {
        return { m_Width, m_Height };
    }

    SDL_Renderer& SdlContext::getRendererHandle() const noexcept
    {
        return *m_RendererHandle;
    }

    SdlContext& SdlContext::getInstance(const std::string& p_Title, int p_Width, int p_Height) noexcept
    {
        static SdlContext ctx(p_Title, p_Width, p_Height);
        return ctx;
    }
}
