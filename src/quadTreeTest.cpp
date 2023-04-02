#include "quadLeafs.h"

#include <raylib.h>
#include <raymath.h>
#include <RaylibOpOverloads.hpp>
#include <random>

constexpr auto windowSize = 1000;

struct Blob
{
  int r{2};
  Color color{GREEN};
};


unsigned q_size = 100;
int main()
{
  
  InitWindow(windowSize, windowSize, "raylib [shaders] example - raymarching shapes");  
  LeafTree<Blob> tree(windowSize, 10);

  for(int i=0;i<1000;i++)
  {
    const Vector2 pos = {(float)(rand()%windowSize),(float)(rand()%windowSize)};
    tree.insert(Blob(), pos);
    // std::cout << "inserted to: " << pos << std::endl;
  }

  
  SetTargetFPS(1000);
  while(!WindowShouldClose())
  {
    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
      tree.insert(Blob(), GetMousePosition());
      std::cout<<"insert!" <<std::endl << "now len:"<< tree.count() << std::endl;
    }

    auto mouse = GetMousePosition();
    if(IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
    {
      tree.query({mouse.x-5,mouse.y-5,10,10},[](auto item)
      {
          item.destroy();
      });
    }

    if(GetMouseWheelMove()>0 || IsKeyDown(KEY_Q))
      q_size += 10;
    if(GetMouseWheelMove()<0 || IsKeyDown(KEY_E))
      q_size -= 10;
    
    BeginDrawing();
    ClearBackground(GRAY);
    DrawFPS(100,100);    
    
    auto rect = Rectangle{0,0,windowSize,windowSize};
    DrawRectangleLinesEx(rect,1,RED);
    auto count = 0;
    tree.query(rect,
     [&](LeafItem<Blob> item) {
       count++;
       DrawCircleV(item.pos(), item.data.r, item.data.color);
       // std::cout << item.pos << " r:" << item.data.r << std::endl<<
       // "now len:"<< tree.count() << std::endl;
     });
    DrawText(TextFormat("count: %i", count),100,100,10,RED);
    EndDrawing();
  }
  CloseWindow();
}