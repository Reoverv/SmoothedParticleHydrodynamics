//
// Created by remco on 29-01-2026.
//

#ifndef BOUNCINGBALLS_OBJECTS_H
#define BOUNCINGBALLS_OBJECTS_H
#include <vector>

#include "particle.h"


class particles {
public:
    particles() = default;

    std::vector<particle> balls{};

    void add(const particle &ball);

    void queueFree();

    void applyGravity();
};


#endif //BOUNCINGBALLS_OBJECTS_H
