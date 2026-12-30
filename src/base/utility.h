#pragma once

#include <SDL3/SDL.h>
#include "nab2D/texture.hpp"

// loads media
bool loadAsset(Texture &sdl_texture, SDL_Renderer *renderer, std::string_view fname);

struct Size2D
{
    int width;
    int height;
};