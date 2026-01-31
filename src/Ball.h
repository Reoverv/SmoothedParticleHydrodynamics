//
// Created by remco on 28-01-2026.
//

#ifndef BOUNCINGBALLS_BALL_H
#define BOUNCINGBALLS_BALL_H
#include <cstdint>
#include <vector>

#include "SDL3/SDL_render.h"
#include "../build/src/Util/HandmadeMath.h"
#include "Util/particleNeighbor.h"


struct Velocity {
    float x;
    float y;
};

class Ball {
public:
    float SMOOTHINGRADIUS = 100.0;


    Ball(const HMM_Vec2 &center, float radius, float dampening, SDL_Color color)
        : origin(center),
          radius(radius),
          dampening(dampening), color(color){
    }

    Ball(const HMM_Vec2 &origin, float radius, float dampening, const std::vector<particleNeighbor> &nearby_balls,
        const SDL_Color &color)
        : origin(origin),
          radius(radius),
          dampening(dampening),
          nearbyBalls(nearby_balls),
          color(color) {
    }

    void drawCircle(SDL_Renderer *renderer);

    void moveAndSlide(SDL_Rect bounds);

    SDL_FPoint *closestPoint(float lx1, float ly1, float lx2, float ly2, float x0, float y0);

    bool checkcirclecollide(Ball &ball2);

    void CollisionRespone(Ball &ball2);

    void getAllNearby(Ball &ball2);


    bool dead = false;


    // Ball properties

    HMM_Vec2 origin{};
    float radius{};
    Velocity velocity{0, .0};
    float dampening{};
    float mass = 1;




    std::vector<particleNeighbor> nearbyBalls{};

    SDL_Color color{255, 0, 0, 255};

    ~Ball() = default;
};


#endif //BOUNCINGBALLS_BALL_H
