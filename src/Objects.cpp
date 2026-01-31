//
// Created by remco on 29-01-2026.
//

#include "Objects.h"

#include <iostream>
#include <algorithm>

void Objects::add(const Ball &ball) {
    balls.push_back(ball);
}

void Objects::queueFree() {
    balls.erase(
        std::ranges::remove_if(balls,
                               [](const Ball &b) { return b.dead; }).begin(),
        balls.end()
    );
}
