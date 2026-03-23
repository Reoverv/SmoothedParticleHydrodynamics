//
// Created by remco on 28-01-2026.
//

#ifndef BOUNCINGBALLS_BALL_H
#define BOUNCINGBALLS_BALL_H
#include <cstdint>
#include <vector>

#include "SDL3/SDL_render.h"
#include "../src/Util/HandmadeMath.h"
#include "Util/particleNeighbor.h"


struct Velocity {
    float x;
    float y;
};

class particle {
public:
    float LOOKUP_RADIUS = 70;
    float STIFFNESS = 20;
    static float timestep;

    particle(const HMM_Vec2 &center, float radius, float dampening, SDL_Color color)
        : origin(center),
          radius(radius),
          dampening(dampening), color(color){
    }

    particle(const HMM_Vec2 &origin, float radius, float dampening, const std::vector<particleNeighbor> &nearby_balls,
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

    float stdKernel(float distanceSquared);

    std::vector<particleNeighbor> getAllNearby(particle &ball2);

    float calculateCrowdness();

    HMM_Vec2 calculateForce();



    std::vector<particleNeighbor> getAllNearby(HMM_Vec2 point, particle &ball2);


    bool dead = false;


    // Ball properties

    HMM_Vec2 origin{};
    float radius{};
    HMM_Vec2 velocity{0, .0};
    float dampening{};
    float mass = 1;
    double pressure = 0;




    std::vector<particleNeighbor> nearbyBalls{};

    SDL_Color color{255, 0, 0, 255};

    ~particle() = default;
};


#endif //BOUNCINGBALLS_BALL_H
