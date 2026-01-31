#include <iostream>

#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <random>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "src/Ball.h"
#include "src/Objects.h"
#include "src/Util/AppContext.h"


constexpr int WIDTH = 1920;
constexpr int HEIGHT = 1080;
constexpr int FPS = 60;


Objects objects;
bool check = false;

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;

    /* Create the window */
    if (!SDL_CreateWindowAndRenderer("Hello World", WIDTH, HEIGHT, 0, &window, &renderer)) {
        SDL_Log("Couldn't create window and renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    } else {
        if (SDL_SetRenderVSync(renderer, 1) == false) {
            SDL_Log("Could not enable vsync SDL error: %s\n", SDL_GetError());
        }
    }

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);


    AppContext *state = new AppContext;
    state->renderer = renderer;
    state->window = window;

    *appstate = state;

    float x = WIDTH / 2.0;
    float y = HEIGHT / 2.0;

    Ball ball({x, y}, 10, 1, {0, 255, 0, 255});
    objects.add(ball);


    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> randomX(0, WIDTH);
    std::uniform_int_distribution<> randomY(0, HEIGHT);

    for (int i = 0; i < 1000; ++i) {
        float x = randomX(gen);
        float y = randomY(gen);
        HMM_Vec2 point = {x, y};
        Ball ball(point, 10, .9, {255, 0, 0, 255});
        objects.add(ball);
    }


    return SDL_APP_CONTINUE;
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS; /* end the program, reporting success to the OS. */
    }

    if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        if (event->button.button == SDLK_LEFT) {
        }

        check = true;
    }

    if (event->type == SDL_EVENT_WINDOW_RESIZED) {
        AppContext *state = new AppContext;
    }
    return SDL_APP_CONTINUE;
}


/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate) {
    AppContext *state = (AppContext *) appstate;
    int w = 0, h = 0;
    const float scale = 4.0;


    /* Center the message and scale it up */
    SDL_GetRenderOutputSize(state->renderer, &w, &h);
    //SDL_SetRenderScale(AppContext::GetR(), scale, scale);


    SDL_SetRenderDrawColor(state->renderer, 0, 0, 0, 0);
    SDL_RenderClear(state->renderer);
    for (auto &ball: objects.balls) {
        SDL_SetRenderDrawColor(state->renderer, ball.color.r, ball.color.g, ball.color.b, ball.color.a);
        ball.drawCircle(state->renderer);

        SDL_SetRenderDrawColor(state->renderer, 0,255,0, 20);
        Ball radius(ball.origin, ball.SMOOTHINGRADIUS, .9, {0, 255, 0, 20});
        radius.drawCircle(state->renderer);
    }

    if (check) {
        for (auto &ball: objects.balls) {
            ball.nearbyBalls.clear();
            for (auto &ball1: objects.balls) {
                ball.getAllNearby(ball1);
           //     std::sort(ball.nearbyBalls.begin(), ball.nearbyBalls.end());
                uint8_t color = 20 * ball.nearbyBalls.size();
                ball.color = {color, 10, 10, 255};
            }
        }
        check = false;
    }


    SDL_RenderPresent(state->renderer);

    objects.queueFree();

    return SDL_APP_CONTINUE;
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    std::cout << "Goodbye!";
}
