//
// Created by remco on 28-01-2026.
//

#include "Ball.h"

#include <algorithm>
#include <cmath>

#include "Objects.h"
#include "SDL3/SDL_log.h"
#include "Util/AppContext.h"
#include "../build/src/Util/HandmadeMath.h"
#include "../build/src/Util/particleNeighbor.h"


int roundUpToMultipleOfEight(int v) {
    return (v + (8 - 1)) & -8;
}

void Ball::drawCircle(SDL_Renderer *renderer) {
    for (int y = -radius; y <= radius; y++) {
        int dx = (int) std::sqrt(radius * radius - y * y);
        SDL_RenderLine(renderer,
                       origin.X - dx, origin.Y + y,
                       origin.X + dx, origin.Y + y);
    }
}

void Ball::moveAndSlide(const SDL_Rect bounds) {
    origin.X += velocity.x;
    origin.Y += velocity.y;

    //velocity.y += .01 / .33;


    // if (std::abs(velocity.x) < 0.02 && velocity.x > 0) {
    //     velocity.x = 0;
    // }
    // if (std::abs(velocity.y) < 0.02 && velocity.y > 0) {
    //     velocity.y = 0;
    // }

    if (origin.Y + radius > bounds.h) {
        origin.Y = bounds.h - radius;
        velocity.y = -velocity.y * dampening;
    }

    if (origin.Y - radius < 0) {
        origin.Y = radius;
        velocity.y = -velocity.y * dampening;
    }

    if (origin.X + radius > bounds.w) {
        origin.X = bounds.w - radius;
        velocity.x = -velocity.x * dampening;
    }

    if (origin.X - radius < 0) {
        origin.X = radius;
        velocity.x = -velocity.x * dampening;
    }
}

SDL_FPoint *Ball::closestPoint(float lx1, float ly1, float lx2, float ly2, float x0, float y0) {
    float A1 = ly2 - ly1;
    float B1 = lx1 - ly1;
    float C1 = (ly2 - ly1) * lx1 + (lx1 - lx2) * ly1;
    float C2 = -B1 * x0 + A1 * y0;
    float det = A1 * A1 - -B1 * B1;
    float cx = 0;
    float cy = 0;

    if (det != 0) {
        cx = (A1 * C1 - B1 * C2) / det;
        cy = (A1 * C2 - -B1 * C1) / det;
    } else {
        cx = x0;
        cy = y0;
    }
    return new SDL_FPoint(cx, cy);
}

bool Ball::checkcirclecollide(Ball &ball2) {
    if (origin.X == ball2.origin.X && origin.Y == ball2.origin.Y) {
        return false;
    }


    double x1 = origin.X;
    double y1 = origin.Y;
    float r1 = radius;
    double x2 = ball2.origin.X;
    double y2 = ball2.origin.Y;
    float r2 = ball2.radius;


    return std::abs((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)) < (r1 + r2) * (r1 + r2);
}

void Ball::CollisionRespone(Ball &ball2) {
    double x1 = origin.X;
    double y1 = origin.Y;
    double x2 = ball2.origin.X;
    double y2 = ball2.origin.Y;

    double d = std::sqrt(std::pow(x1 - x2, 2) + std::pow(y1 - y2, 2));
    double nx = (x2 - x1) / d;
    double ny = (y2 - y1) / d;
    double p = 2 * (velocity.x * nx + velocity.y * ny - ball2.velocity.x * nx - ball2.velocity.y * ny) /
               (mass + ball2.mass);
    float vx1 = velocity.x - p * mass * nx;
    float vy1 = velocity.y - p * mass * ny;
    float vx2 = ball2.velocity.x + p * ball2.mass * nx;
    float vy2 = ball2.velocity.y + p * ball2.mass * ny;

    velocity.x = vx1;
    velocity.y = vy1;
    ball2.velocity.x = vx2;
    ball2.velocity.y = vy2;

    double overlap = (radius + ball2.radius) - d;
    if (overlap > 0) {
        double correction = overlap / 2.0;
        origin.X -= nx * correction;
        origin.Y -= ny * correction;
        ball2.origin.X += nx * correction;
        ball2.origin.Y += ny * correction;
    }
}


void Ball::getAllNearby(Ball &ball2) {
    if (this == &ball2) {
        return;
    }


    float dx = ball2.origin.X - origin.X;
    float dy = ball2.origin.Y - origin.Y;
    float distance = std::sqrt(dx * dx + dy * dy);

    if (distance <= SMOOTHINGRADIUS) {
        nearbyBalls.push_back(particleNeighbor
            {distance, &ball2});
    }


}
