//
// Created by remco on 28-01-2026.
//

#include "particle.h"

#include <algorithm>
#include <cmath>
#include <memory>

#include "particles.h"
#include "SDL3/SDL_log.h"
#include "Util/AppContext.h"
#include "../src/Util/HandmadeMath.h"
#include "../src/Util/particleNeighbor.h"

constexpr HMM_Vec2 gravity ={0.0f, 200.0f};
float particle::timestep{};

void particle::drawCircle(SDL_Renderer *renderer) {
    for (int y = -radius; y <= radius; y++) {
        int dx = (int) std::sqrt(radius * radius - y * y);
        SDL_RenderLine(renderer,
                       origin.X - dx, origin.Y + y,
                       origin.X + dx, origin.Y + y);
    }
}

void particle::moveAndSlide(const SDL_Rect bounds) {

    velocity *= .989;
    velocity += gravity * timestep;
    origin += velocity * timestep;


    // if (std::abs(velocity.X) < 0.02 && velocity.X > 0) {
    //     velocity.X = 0;
    // }
    // if (std::abs(velocity.Y) < 0.02 && velocity.Y > 0) {
    //     velocity.Y = 0;
    // }

    if (origin.Y + radius > bounds.h) {
        origin.Y = bounds.h - radius;
       // velocity.Y = -velocity.Y;
    }

    if (origin.Y - radius < 0) {
        origin.Y = radius;
     //   velocity.Y = -velocity.Y;
    }

    if (origin.X + radius > bounds.w) {
        origin.X = bounds.w - radius;
     //   velocity.X = -velocity.X;
    }

    if (origin.X - radius < 0) {
        origin.X = radius;
     //   velocity.X = -velocity.X;
    }
}


float particle::stdKernel(float distanceSquared) {
    float h = LOOKUP_RADIUS;
    float h2 = h * h;

    if (distanceSquared >= h2)
        return 0.0f;

    float x = h2 - distanceSquared;

    // scaled poly6 shape — no physical constant
    return (x * x * x) / (h2 * h2 * h2);
}

std::vector<particleNeighbor> particle::getAllNearby(particle &ball2) {
    if (this == &ball2) {
        return nearbyBalls;
    }

    float dx = ball2.origin.X - origin.X;
    float dy = ball2.origin.Y - origin.Y;
    float distance = std::sqrt(dx * dx + dy * dy);

    if (distance <= LOOKUP_RADIUS) {
        nearbyBalls.push_back(particleNeighbor
            {distance, &ball2});
    }


    return nearbyBalls;
}

float particle::calculateCrowdness() {
    float crowdness = 0;

    for (auto &nearby: nearbyBalls) {
        float weight = stdKernel(nearby.distance * nearby.distance);
        crowdness += weight;
    }

    pressure = STIFFNESS * (crowdness  - .2);
    return pressure;
}

HMM_Vec2 particle::calculateForce() {
    HMM_Vec2 force{0, 0};

    const float VISCOSITY = 0.05f;

    for (auto &nearby: nearbyBalls) {
        float weight = stdKernel(nearby.distance * nearby.distance);

        float pressures = pressure + nearby.ball->pressure;

        HMM_Vec2 direction = (origin - nearby.ball->origin);
        auto mag = sqrt(direction.X * direction.X + direction.Y * direction.Y) + 0.00004f;

        HMM_Vec2 normalizedDirection = {direction.X / mag, direction.Y / mag};
        HMM_Vec2 velDiff = nearby.ball->velocity - velocity;
        force += VISCOSITY * velDiff * weight;
        force += pressures * weight * normalizedDirection;
    }

    velocity += HMM_Vec2{force.X, force.Y} * timestep ;



    return force;
}
