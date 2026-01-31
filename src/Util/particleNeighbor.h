//
// Created by remco on 31-01-2026.
//

#ifndef BOUNCINGBALLS_PARTICLENEIGHBOR_H
#define BOUNCINGBALLS_PARTICLENEIGHBOR_H

#include "../Ball.h"

class Ball;

struct particleNeighbor {
    float distance;
    Ball *ball;

    bool operator<(const particleNeighbor &a) const {
        return distance < a.distance;
    }
};


#endif //BOUNCINGBALLS_PARTICLENEIGHBOR_H
