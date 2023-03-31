#include "quadLeafs.h"

#include <raylib.h>
#include <raymath.h>
#include <RaylibOpOverloads.hpp>
#include <random>

constexpr auto windowSize = 300;

struct DataField
{
  int r{10};
  Color color{GREEN};
};

int main()
{
  
  InitWindow(windowSize, windowSize, "raylib [shaders] example - raymarching shapes");  
  LeafTree<DataField> tree(windowSize, 10);

  for(int i=0;i<100;i++)
  {
    const Vector2 pos = {(float)(rand()%windowSize),(float)(rand()%windowSize)};
    tree.insert(DataField(), pos);
  }

  SetTargetFPS(60);
  while(!WindowShouldClose())
  {
    BeginDrawing();
    ClearBackground(GRAY);

    DrawFPS(100,100);    
    tree.query({0,0,windowSize, windowSize},[&](LeafItem<DataField>& item){

      DrawCircleV(item.pos, item.data.r, item.data.color);
      // std::cout << item.pos << " r:" << item.data.r << std::endl;
    });
    EndDrawing();
  }
  CloseWindow();
}