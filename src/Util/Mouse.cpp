//
// Created by remco on 01-02-2026.
//

#include "Mouse.h"

#include <vector>

#include "HandmadeMath.h"
#include "particleNeighbor.h"
#include "../particle.h"


std::vector<particleNeighbor> Mouse::nearbyBalls{};

void Mouse::getAllNearby(HMM_Vec2 point, particle &ball2) {



    float dx = ball2.origin.X - point.X;
    float dy = ball2.origin.Y - point.Y;
    float distance = std::sqrt(dx * dx + dy * dy);

    if (distance <= 200) {
        nearbyBalls.push_back(particleNeighbor
            {distance, &ball2});
    }
}
