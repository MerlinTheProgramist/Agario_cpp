/*******************************************************************************************
*
*   PROJECT: Agario in raylib cpp
*   TODO: 
*   - 
*
********************************************************************************************/

#include "tree.h"

#include "blob.h"

#include "raylib.h"
#include <raymath.h>
#include <RaylibOpOverloads.hpp>
#include <random>                // random blob positions

// #define PLATFORM_WEB 
#define PLATFORM_DESKTOP

#ifdef PLATFORM_DESKTOP
    #define GLSL_VERSION            330
#else   // PLATFORM_RPI, PLATFORM_ANDrOID, PLATFORM_WEB -> Not supported at this moment
    #define GLSL_VERSION            100
#endif


#ifdef PLATFORM_WEB
    #include <emscripten/emscripten.h>
#endif

// Variable initialization
struct World{
    static const int width{5000};
    static const int height{5000};

    static const int halfWidth = width/2.0f;
    static const int halfHeight = height/2.0f;
    
    std::random_device r{};
    std::default_random_engine el{(r())};
    std::uniform_real_distribution<float> randomVertical{-height/2.0f, height/2.0f};
    std::uniform_real_distribution<float> randomHorizontal{-width/2.0f, width/2.0f};
    Vector2 randomPos(){return {randomHorizontal(el),randomVertical(el)};}
    
    QuadTree<Blob> tree{width,10};

    World(){}

    void randomBlob()
    {
         tree.insert(Blob(20.0,GREEN), randomPos(), 20.0f);
    }

    QuadTree<Blob>::ElementPtr insertBlob(Blob blob, Vector2 pos, float rad)
    {
        return tree.insert(blob, pos, rad);
    }

    void debugDraw()
    {
        
    }
} world;

Camera2D camera{Vector2{0,0},{0,0},0,1};
QuadTree<Blob>::ElementPtr player;


// Shader mainShader = LoadShader(0,"../../src/shaders/blobing.frag");
// auto shaderBlobsLoc = GetShaderLocationAttrib(mainShader, "blobs");

template<int gridSpacing>
static void drawGridCamera(const Camera2D& camera, int screenWidth, int screenHeight)
{
    int scaledSpacing = gridSpacing*camera.zoom;
    // Drawing camera space grid
    const float scaledWidth = (float)screenWidth/camera.zoom;
    const float scaledHeight = (float)screenHeight/camera.zoom;
    Vector2 gridOffset = camera.target;
    gridOffset.y = -fmod(gridOffset.y,scaledSpacing);//fmod(((int)gridOffset.y),scaledSpacing);
    gridOffset.x = -fmod(gridOffset.x,scaledSpacing);

    DrawCircleV(gridOffset, 10, BLUE);

    // vertical
    for(float x=gridOffset.x; x<scaledWidth; x+=scaledSpacing)
        DrawLineEx((Vector2){x,0}, (Vector2){x, scaledHeight}, 2, Color{0,0,0,10});
    // horizontalw 1
    for(float y=gridOffset.y;y<scaledHeight; y+=scaledSpacing)
        DrawLineEx((Vector2){0,y}, (Vector2){scaledWidth, y}, 2, Color{0,0,0,10});
}

static void UpdateDrawFrame()
{
    // Update
    //----------------------------------------------------------------------------------

    const int screenWidth = GetScreenWidth();
    const int screenHeight = GetScreenHeight();
    const Vector2 res = (Vector2){(float)screenWidth, (float)screenHeight};        

    // Player Movement
    //-----------------------------------------------------------------

    Vector2 movDir = GetMousePosition() - res/2.0;
    float movDist = Vector2LengthSqr(movDir);

    player->data.moveNewPos(
        (movDist>=player->data.radius*player->data.radius*camera.zoom)?(Vector2Normalize(movDir)):(Vector2){0,0},
        player->pos,
        world.width,
        world.height
    );

    //-----------------------------------------------------------------

    // Camera Adjustments based on player size and position
    const float newZoom = 64 / player->data.radius;
    camera.zoom = Lerp(camera.zoom, newZoom, 0.1);
    camera.target = player->pos - (Vector2){screenWidth/2.0f,screenHeight/2.0f}*(1/camera.zoom);

    // world.tree.traverse([&](Blob* b){
    //     if(player->eats(*b))
    //     b->position=(Vector2){(float)(rand()%(world.width)-world.width/2.0f),(float)(rand()%world.height)-world.height/2.0f};
    // });
    
    // Draw
    //----------------------------------------------------------------------------------
    BeginDrawing();
        
        drawGridCamera<100>(camera, screenWidth, screenHeight);

        std::vector<Vector3> seenBlobs;

        ClearBackground(RAYWHITE);
        BeginMode2D(camera);

            int seen = 0;
            world.tree.query(Rectangle{camera.target.x,camera.target.y,res.x/camera.zoom,res.y/camera.zoom}, 
            [&](QuadTree<Blob>::Element& item)
            {
                Blob& blob = item.data;
                std::cout << "show blob" << std::endl;
                blob.show(item.pos);

                seenBlobs.push_back(Vector3{item.pos.x, item.pos.y, blob.radius});                
                ++seen;

                if(player->data.eats(blob,player->pos,item.pos))
                {
                    item.moveTo(world.randomPos());
                    return;
                }
                else // if(player==&item) // item is the player
                {
                    // return;
                }
            
            });
            std::cout << "Seen Blobs: " <<seen << std::endl;

            // DrawCircleV(camera.target,10, PURPLE);
            // DrawCircleV(camera.target+halfRes,10, RED);
        EndMode2D();

        // SetShaderValueV(mainShader, shaderBlobsLoc,seenBlobs.data(),SHADER_UNIFORM_VEC3,seenBlobs.size());
        
        // BeginShaderMode(mainShader);
        //     DrawRectangle(0,0,screenWidth,screenHeight,WHITE);    
        // EndShaderMode();

        DrawFPS(20,20);
        DrawText(TextFormat("%f, %f",player->pos.y, player->pos.x),40,40,10,BLACK);


    EndDrawing();
    //----------------------------------------------------------------------------------

    // world.tree.cleanup();
}

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------    
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(800, 650, "Mgario by Merlin");

    player = world.insertBlob(Blob(64, RED),{0,0}, 64);
    
    for(int i=0;i<10;i++)
    {
        
        world.randomBlob();
        std::cout << "random blob nr."<< i << std::endl;
    }

    #ifdef PLATFORM_WEB
      emscripten_set_main_loop(UpdateDrawFrame, 60, 1);
    #else
      SetTargetFPS(60);                       // Set our game to run at 60 frames-per-second

        // Main game loop
      while (!WindowShouldClose())            // Detect window close button or ESC key
      {
        UpdateDrawFrame();            
      }
    #endif
    
    CloseWindow();                  // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}