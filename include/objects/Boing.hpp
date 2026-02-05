#ifndef BOING_HPP
#define BOING_HPP

#include "raylib.h"
#include "Object.hpp"

class Boing : public Object {
    public:
        float y_vel = 0.0f;
        float jump = GetRandomValue(20, 50) / 100.0f;
        const float GRAV = 0.01f;
        const float FLOOR = 0.5f;

        Boing() {
            position.x = GetRandomValue(-1000, 1000) / 10.0f;
            position.z = GetRandomValue(-1000, 1000) / 10.0f;
        }

        void step() override {
            y_vel += jump * (position.y < FLOOR + 0.01f) - GRAV;

            position.y += y_vel;

            if(position.y < FLOOR) {
                position.y = FLOOR;
                y_vel = 0;
            }
        };

        void draw() override {
            DrawSphere(position, FLOOR, BLUE);
            //DrawCube(position, 10, 10, 10, (Color){0, 0, 255, 255});
        };
};

#endif // BOING_HPP