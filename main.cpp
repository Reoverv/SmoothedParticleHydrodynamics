#include <iostream>

#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <random>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "src/particle.h"
#include "src/particles.h"
#include "src/Util/AppContext.h"
#include "src/Util/Mouse.h"


#define TARGET_FPS 120
#define FRAME_TIME_NS (1000000000 / TARGET_FPS)

constexpr int WIDTH = 1920;
constexpr int HEIGHT = 1080;


particles particles;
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
        // if (SDL_SetRenderVSync(renderer, 1) == false) {
        //     SDL_Log("Could not enable vsync SDL error: %s\n", SDL_GetError());
        // }
    }

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);


    AppContext *state = new AppContext;
    state->renderer = renderer;
    state->window = window;

    *appstate = state;

    float x = WIDTH / 2.0;
    float y = HEIGHT / 2.0;

    particle ball({x, y}, 10, 1, {0, 255, 0, 255});
    particles.add(ball);


    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> randomX(0, WIDTH);
    std::uniform_int_distribution<> randomY(0, HEIGHT);

    for (int i = 0; i < 100; ++i) {
        for (int j = 0; j < 10; ++j) {
            float x = randomX(gen);
            float y = randomY(gen);
            HMM_Vec2 point = {x, y};
            particle ball(point, 10, .9, {255, 0, 0, 255});
            particles.add(ball);
        }
    }


    return SDL_APP_CONTINUE;
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    AppContext *state = (AppContext *) appstate;
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS; /* end the program, reporting success to the OS. */
    }

    if (event->type == SDL_EVENT_KEY_DOWN) {
        if (event->key.key == SDLK_SPACE) {
            check = true;
        }
    }

    if (event->type == SDL_EVENT_MOUSE_MOTION) {
        float x, y;
        SDL_GetMouseState(&x, &y);
        Mouse::nearbyBalls.clear();
        for (auto &ball: particles.balls) {
            Mouse::getAllNearby({x, y}, ball);
        }

        for (auto &balls: Mouse::nearbyBalls) {
            balls.ball->velocity += {0, -.2};
        }
        // particle particle(HMM_Vec2{x, y}, 10, .9, {255, 0, 0, 255});
        // objects.add(particle);
    }

    if (event->type == SDL_EVENT_WINDOW_RESIZED) {
        AppContext *state = new AppContext;
    }
    return SDL_APP_CONTINUE;
}


/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate) {
    static Uint64 last = SDL_GetTicksNS();
    Uint64 now = SDL_GetTicksNS();
    double dt = (now - last) / 1e9; // seconds
    last = now;
    particle::timestep = dt;

    AppContext *state = (AppContext *) appstate;
    int w = 0, h = 0;
    const float scale = 4.0;

    float x, y;
    SDL_GetMouseState(&x, &y);
    /* Center the message and scale it up */
    SDL_GetRenderOutputSize(state->renderer, &w, &h);
    //SDL_SetRenderScale(AppContext::GetR(), scale, scale);


    SDL_SetRenderDrawColor(state->renderer, 0, 0, 0, 0);
    SDL_RenderClear(state->renderer);
    for (auto &ball: particles.balls) {
        SDL_SetRenderDrawColor(state->renderer, ball.color.r, ball.color.g, ball.color.b, ball.color.a);
        ball.drawCircle(state->renderer);

        // SDL_SetRenderDrawColor(state->renderer, 0, 255, 0, 20);
        // particle radius(ball.origin, ball.LOOKUP_RADIUS, .9, {0, 255, 0, 20});
        // radius.drawCircle(state->renderer);
        ball.nearbyBalls.clear();
        for (auto &ball1: particles.balls) {
            ball.getAllNearby(ball1);
        }


        ball.calculateCrowdness();

        // ball.color = {255, 0, 0, color};
        //SDL_SetRenderDrawColor(state->renderer, 255, 255, 255, 255);
        // std::string str = std::format("{} - {}", color, crowd);

        //  SDL_RenderDebugText(state->renderer, ball.origin.X - str.length(), ball.origin.Y + 10, str.c_str());
    }

    for (auto &particle: particles.balls) {
        auto push = particle.calculateForce();

        // HMM_Vec2 point_end = {particle.origin.X + push.X, particle.origin.Y + push.Y};
        // SDL_SetRenderDrawColor(state->renderer, 255, 255, 255, 255);
        // SDL_RenderLine(state->renderer, particle.origin.X, particle.origin.Y, point_end.X, point_end.Y);

        particle.moveAndSlide({0, 0, WIDTH, HEIGHT});
    }

    SDL_RenderPresent(state->renderer);

    // objects.queueFree();

    Uint64 frame_end = SDL_GetTicksNS();
    Uint64 frame_time = frame_end - now;

    if (frame_time < FRAME_TIME_NS) {
        SDL_DelayNS(FRAME_TIME_NS - frame_time);
    }

    return SDL_APP_CONTINUE;
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    std::cout << "Goodbye!";
}
