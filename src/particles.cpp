//
// Created by remco on 29-01-2026.
//

#include "particles.h"

#include <iostream>
#include <algorithm>

void particles::add(const particle &ball) {
    balls.push_back(ball);
}

void particles::queueFree() {
    balls.erase(
        std::ranges::remove_if(balls,
                               [](const particle &b) { return b.dead; }).begin(),
        balls.end()
    );
}
