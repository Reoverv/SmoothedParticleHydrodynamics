//
// Created by remco on 29-01-2026.
//

#ifndef BOUNCINGBALLS_APPCONTEXTR_H
#define BOUNCINGBALLS_APPCONTEXTR_H
#include "SDL3/SDL_render.h"


struct AppContext {
    SDL_Window   *window;
    SDL_Renderer *renderer;
};

extern AppContext *appContext;

#endif //BOUNCINGBALLS_APPCONTEXTR_H
