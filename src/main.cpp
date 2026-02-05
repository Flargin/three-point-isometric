#include "raylib.h"
#include "raymath.h"
#include "rcamera.h"
#define RLIGHTS_IMPLEMENTATION
#include "rlights.h"

#include "objects/Player.hpp"
#include "objects/Boing.hpp"
#include "Runner.hpp"
#include "Input.hpp"
#include <cmath>

#define GLSL_VERSION 330
#define MAX_COLUMNS 12

// This is main
int main(void)
{
    ///
    /// INITIALIZE WINDOW
    ///
    const int screenHeight = 1080;
    const int screenWidth = 1920;
    
    InitWindow(screenWidth, screenHeight, "Three Point Isometric");

    ///
    /// INITIALIZE OBJECTS
    ///
    Runner r = Runner(); // Initialize runner

    Player *player = new Player(); // Initialize player
    r.add_object(player);

    Input i = Input(player); // Initialize input 

    for(int i = 0; i < 100; i++) { // DUBUG Initilaize boings
        Boing *b = new Boing();
        r.add_object(b);
    }

    ///
    /// INITIALIZE CAMERA
    ///
    Camera camera = { 0 }; // Initialize camera
    camera.up = (Vector3){0.0f, 1.0f, 0.0f}; // Set the camera's up vector
    camera.fovy = 60.0f; // Set the camera's FOV
    camera.projection = CAMERA_PERSPECTIVE; // Set the camera's projection
    
    ///
    /// INITIALIZE SHADERS
    ///
    Shader bp_shader = LoadShader("../src/shaders/lighting.vs", "../src/shaders/lighting.fs");
    bp_shader.locs[SHADER_LOC_VECTOR_VIEW] = GetShaderLocation(bp_shader, "viewPos");
    int ambientLoc = GetShaderLocation(bp_shader, "ambient");
    SetShaderValue(bp_shader, ambientLoc, (float[4]){0.1f, 0.1f, 0.1f, 1.0f}, SHADER_UNIFORM_VEC4);

    Light light = CreateLight(LIGHT_POINT, (Vector3){0, 5, 0}, Vector3Zero(), WHITE, bp_shader);    

    Shader pp_shader = LoadShader(0, "../src/shaders/pixelizer.fs");
    RenderTexture2D target = LoadRenderTexture(screenWidth, screenHeight);
    


    


    DisableCursor(); //Remove the cursor from the screen
    SetTargetFPS(120); //Set the target fps
    
    while (!WindowShouldClose())
    {
        ///
        /// STEP BEGIN
        ///----------------------------------------------------------------------------------

        //run step events of all objects
        r.run_step();

        //add all the key and mouse input this frame
        i.add_key_input();
        i.add_mouse_input();
        i.add_player_state();
        
        //set 3rd person camera position and target
        camera.position = {
            player->position.x + player->look_dist * cosf(player->look_dir) * cosf(player->look_pitch),
            player->position.y - player->look_dist * sinf(player->look_pitch),
            player->position.z - player->look_dist * sinf(player->look_dir) * cosf(player->look_pitch)
        };
        camera.target = player->position;

        float cameraPos[3] = {camera.position.x, camera.position.y, camera.position.z};
        SetShaderValue(bp_shader, bp_shader.locs[SHADER_LOC_VECTOR_VIEW], cameraPos, SHADER_UNIFORM_VEC3);
        UpdateLightValues(bp_shader, light);

        ///
        /// DEBUG
        ///

        if(IsKeyPressed(KEY_R)) {
            i.rollback(120);
        }

        ///----------------------------------------------------------------------------------

        ///
        /// DRAW BEGIN
        ///----------------------------------------------------------------------------------

        BeginTextureMode(target);
            ClearBackground(RAYWHITE);

            BeginMode3D(camera);

                //BeginShaderMode(bp_shader);
                    //draw debug elements
                    DrawPlane((Vector3){ 0.0f, 0.0f, 0.0f }, (Vector2){ 32.0f, 32.0f }, LIGHTGRAY); // Draw ground
                    DrawCube((Vector3){ -16.0f, 2.5f, 0.0f }, 1.0f, 5.0f, 32.0f, BLUE);     // Draw a blue wall
                    DrawCube((Vector3){ 16.0f, 2.5f, 0.0f }, 1.0f, 5.0f, 32.0f, LIME);      // Draw a green wall
                    DrawCube((Vector3){ 0.0f, 2.5f, 16.0f }, 32.0f, 5.0f, 1.0f, GOLD);      // Draw a yellow wall

                    //draw models for all objects
                    r.run_draw();
                //EndShaderMode();
            EndMode3D();
        EndTextureMode();


        BeginDrawing();

            ClearBackground(RAYWHITE);

            BeginShaderMode(pp_shader);
                DrawTextureRec(target.texture, (Rectangle){0, 0, (float)target.texture.width, (float)-target.texture.height}, (Vector2){0, 0}, WHITE);
            EndShaderMode();

            DrawFPS(0, 0);

        EndDrawing();
        ///----------------------------------------------------------------------------------
    }

    ///
    /// DE-INITIALIZATION
    ///----------------------------------------------------------------------------------
    
    r.free_objects(); // Free all objects added to the runner
    UnloadShader(pp_shader); // Free post-processing shader 
    UnloadShader(bp_shader); // Free blinn-phong shader
    UnloadRenderTexture(target); //Free Texture

    
    CloseWindow(); // Close window and OpenGL context
    ///----------------------------------------------------------------------------------
    return 0;
}
