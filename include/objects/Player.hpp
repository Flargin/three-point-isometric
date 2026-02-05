#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "raylib.h"
#include "Object.hpp"
#include <string>
#include <algorithm>
#include <cmath>

        

class Player : public Object {
    public:
        Player() {
            position.y = 1.0f;
        }
        
        float GRAV = 0.02f;
        float FLOOR = 0.5f;
        float MAX_PITCH = 89.0f * DEG2RAD;

        float spd = 0.2f;
        float jump = 0.8f;
        float y_vel = 0.0f;
        float look_dir = 0.0f;
        float look_pitch = 0.0f;
        float look_dist = 6.0f;
        float look_spd = 0.001f;
        
        void step() override {
            ///
            /// MOVEMENT
            ///
            int hor_mov = IsKeyDown(KEY_D) - IsKeyDown(KEY_A);
            int ver_mov = IsKeyDown(KEY_W) - IsKeyDown(KEY_S);

            y_vel += jump * (IsKeyPressed(KEY_SPACE)) - GRAV;

            position.x += (-hor_mov * sinf(look_dir) - ver_mov * cosf(look_dir)) * spd;
            position.y += y_vel;
            position.z += (-hor_mov * cosf(look_dir) + ver_mov * sinf(look_dir)) * spd;

            if(position.y < FLOOR) {
                position.y = FLOOR;
                y_vel = 0;
            }

            ///
            /// CAMERA MOVEMENT
            ///
            look_dir -= GetMouseDelta().x * look_spd;
            look_pitch -= GetMouseDelta().y * look_spd;
            look_dist -= GetMouseWheelMove();

            look_pitch = std::clamp(look_pitch, -MAX_PITCH, MAX_PITCH);
            //look_dist = std::clamp();
        };

        void draw() override {
            DrawCube(position, 2.0f, 2.0f, 2.0f, (Color){0, 0, 0, 255});
        };
};

#endif // PLAYER_HPP