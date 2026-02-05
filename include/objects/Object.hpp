#ifndef OBJECT_HPP
#define OBJECT_HPP

#include "raylib.h"
#include <cstdint>

class Object {
    public:
        virtual ~Object() = default;

        /** Position in world */
        Vector3 position = (Vector3){0.0f, 0.0f, 0.0f};
        /** Scale in world (default 1.0) */
        Vector3 scale = (Vector3){1.0f, 1.0f, 1.0f};
        /** Rotation in world */
        Vector3 rotation = (Vector3){0.0f, 0.0f, 0.0f};

        /** The model idk */
        Model model = {};
        /** Collision box of the object */
        BoundingBox collision_box = (BoundingBox){{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}};

        /** Code that is run every frame */
        virtual void step() = 0;
        /** Code that is run every frame; Used to draw elements to the screen */
        virtual void draw() = 0;

        /** Determines what order code will be run in. Lower values have higher priority */
        uint8_t priority = UINT8_MAX;

        /** ID of the object. SHOULD NOT BE SET BY USER */
        int id = -1;
};

#endif // OBJECT_HPP