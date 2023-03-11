/*******************************************************************************************
*
*   PROJECT: Agario in raylib cpp
*   TODO: 
*   - 
*   
*
********************************************************************************************/

#include "blob.h"
#include "quadTree.h"

#include <raylib.h>
#include <RaylibOpOverloads.hpp>
#include <raymath.h>
#include <vector>
#include <cstdlib>
#include <algorithm>


#ifdef PLATFORM_DESKTOP
    #define GLSL_VERSION            330
#else   // PLATFORM_RPI, PLATFORM_ANDrOID, PLATFORM_WEB -> Not supported at this moment
    #define GLSL_VERSION            100
#endif

struct World{
    int width=5000;
    int height=5000;
    QuadTree<5> tree = QuadTree<5>(nullptr, {0,0}, {(float)width,(float)height}, 10);

    void insertBlob(Blob* blob)
    {
        tree.insert(blob);
        std::cout << "blob"<< blob->position << std::endl;
        
    }

    void debugDraw()
    {
        
    }
} world;

template<int gridSpacing>
void drawGridCamera(const Camera2D& camera, int screenWidth, int screenHeight)
{
    // Drawing camera space grid
    const float scaledWidth = (float)screenWidth/camera.zoom;
    const float scaledHeight = (float)screenHeight/camera.zoom;
    Vector2 gridOffset = (camera.target - (Vector2){scaledWidth/2, scaledHeight/2});
    gridOffset.y = fmod(((int)gridOffset.y),gridSpacing);
    gridOffset.x = fmod(((int)gridOffset.x),gridSpacing);

    DrawCircleV(gridOffset, 10, BLUE);
    std::cout << gridOffset << std::endl;

    float scaledSpacing = (float)gridSpacing*camera.zoom;
    // vertical
    for(float x=scaledWidth-gridOffset.x;x>=0;x-=scaledSpacing)
        DrawLineEx((Vector2){x,0}, (Vector2){x, scaledHeight}, 2, Color{0,0,0,10});
    // horizontalw 1
    for(float y=scaledHeight-gridOffset.y;y>=0; y-=scaledSpacing)
        DrawLineEx((Vector2){0,y}, (Vector2){scaledWidth, y}, 2, Color{0,0,0,10});
}

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------


    Camera2D camera{Vector2{0,0},{0,0},0,1};
    
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(800, 650, "raylib [shaders] example - raymarching shapes");

    Blob* player = new Blob({0,0}, 64, RED);
    world.insertBlob(player);

    for(int i=0;i<200;i++)
        world.insertBlob(new Blob(
            (Vector2){(float)(rand()%(world.width)-world.width/2.0f),
            (float)(rand()%world.height)-world.height/2.0f},
            20.0, 
            GREEN));

    SetTargetFPS(60);                       // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())            // Detect window close button or ESC key
    {
        
        int screenWidth = GetScreenWidth();
        int screenHeight = GetScreenHeight();
        
        // Update
        //----------------------------------------------------------------------------------

        const Vector2 halfRes = (Vector2){screenWidth/2.0f, screenHeight/2.0f};
        
        Vector2 movDir = GetMousePosition() - halfRes;
        float movDist = Vector2Length(movDir);

        player->moveDir((movDist>50)?(movDir/movDist):(Vector2){0,0});

        world.tree.traverse([&](Blob* b){
            if(player->eats(*b))
            b->position=(Vector2){(float)(rand()%(world.width)-world.width/2.0f),(float)(rand()%world.height)-world.height/2.0f};
        });
        
        const float newZoom = 64 / player->radius;
        camera.zoom = Lerp(camera.zoom, newZoom, 0.1);

        camera.target = player->position - (Vector2){screenWidth/2.0f,screenHeight/2.0f}*(1/camera.zoom);
        
        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

<<<<<<< HEAD
            /*
            // Drawing camera space grid
            const float scaledWidth = screenWidth*(1/camera.zoom);
            const float scaledHeight = screenHeight*(1/camera.zoom);
            Vector2 gridOffset = (camera.target - (Vector2){scaledWidth/2.0f, scaledHeight/2.0f});
            gridOffset.y = (int)gridOffset.y%gridSpacing;
            gridOffset.x = (int)gridOffset.x%gridSpacing;

            // vertical
            for(float x=gridOffset.x;x<scaledWidth;x+=gridSpacing*camera.zoom)
                DrawLineEx((Vector2){scaledWidth-x,0}, (Vector2){scaledWidth-x, scaledHeight}, 2, Color{0,0,0,10});
            // horizontalw 
            for(float y=gridOffset.y;y<scaledHeight; y+=gridSpacing*camera.zoom)
                DrawLineEx((Vector2){0,scaledHeight-y}, (Vector2){scaledWidth, scaledHeight-y}, 2, Color{0,0,0,10});
            */

=======
            drawGridCamera<100>(camera, screenWidth, screenHeight);
>>>>>>> 18dc89d19c423b1cf4b989859dbae99a914ddc46
            ClearBackground(RAYWHITE);
            BeginMode2D(camera);

                std::vector<Blob*> onScreen;
<<<<<<< HEAD
                world.tree.query(onScreen, camera.target,camera.target-(Vector2){(float)screenWidth,(float)screenHeight});
=======
                world.tree.query(onScreen, camera.target-halfRes/camera.zoom, camera.target+halfRes/camera.zoom);
>>>>>>> 18dc89d19c423b1cf4b989859dbae99a914ddc46
                for(auto* blob:onScreen)
                {
                    blob->show();
                    // std::cout << blob->radius << std::endl;
                }
                std::cout << "Color: " <<onScreen.size() << std::endl;
                
                // world.tree.traverse([](Blob* blob)
                // {
                //     blob->show();
                // });
                // We only draw a white full-screen rectangle,
                // frame is generated in shader using raymarching
            EndMode2D();
        
            DrawFPS(20,20);
            DrawText(TextFormat("%f, %f",player->position.y, player->position.x),40,40,10,BLACK);


        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    CloseWindow();                  // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}