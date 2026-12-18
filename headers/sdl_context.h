#pragma once

#include <string>
#include <memory>

#include <SDL3/SDL.h>

namespace bliss::core
{
    class SdlContext
    {
    public:
        static SdlContext& getInstance(const std::string& p_Title = "bliss", int p_Width = 800, int p_Height = 600) noexcept;

        SdlContext(const SdlContext&) = delete;
        SdlContext(const SdlContext&&) = delete;
        SdlContext& operator=(const SdlContext&) = delete;
        SdlContext& operator=(const SdlContext&&) = delete;

    private:
        SdlContext(const std::string& p_Title, int p_Width, int p_Height);
        ~SdlContext();

    private:
        std::shared_ptr<SDL_Window> m_WindowHandle { nullptr };
        std::shared_ptr<SDL_Renderer> m_RendererHandle { nullptr };
        int m_Width { 800 };
        int m_Height { 600 };

    public:
        SDL_Window& getWindowHandle() const noexcept;
        SDL_Point getDimensions() const noexcept;

        SDL_Renderer& getRendererHandle() const noexcept;
    };
}
