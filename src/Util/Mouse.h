//
// Created by remco on 01-02-2026.
//

#ifndef PARTICLEHYDRODYNAMICS_MOUSE_H
#define PARTICLEHYDRODYNAMICS_MOUSE_H
#include <vector>

#include "HandmadeMath.h"
#include "particleNeighbor.h"




class Mouse {
public:
    Mouse() = default;

    static void getAllNearby(HMM_Vec2 point, particle &ball2);

    static std::vector<particleNeighbor> nearbyBalls;

    ~Mouse() = default;
};


#endif //PARTICLEHYDRODYNAMICS_MOUSE_H
