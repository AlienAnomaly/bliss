#include <iostream>

#include "sdl_context.h"
#include "game.h"

#include "resource_manager.h"

int main()
{
    auto& instance = bliss::core::SdlContext::getInstance();
    bliss::core::Game game(instance);
    game.run();
}
