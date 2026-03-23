//
// Created by remco on 31-01-2026.
//

#ifndef BOUNCINGBALLS_PARTICLENEIGHBOR_H
#define BOUNCINGBALLS_PARTICLENEIGHBOR_H

class particle;

struct particleNeighbor {
    float distance;
    particle *ball;

    bool operator<(const particleNeighbor &a) const {
        return distance < a.distance;
    }
};


#endif //BOUNCINGBALLS_PARTICLENEIGHBOR_H
