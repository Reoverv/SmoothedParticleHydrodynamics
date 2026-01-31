//
// Created by remco on 29-01-2026.
//

#ifndef BOUNCINGBALLS_OBJECTS_H
#define BOUNCINGBALLS_OBJECTS_H
#include <vector>

#include "Ball.h"


class Objects {
public:
    Objects() = default;

    std::vector<Ball> balls{};

    void add(const Ball &ball);

    void queueFree();

    void applyGravity();
};


#endif //BOUNCINGBALLS_OBJECTS_H
