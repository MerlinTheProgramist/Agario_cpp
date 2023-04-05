#include "quadLeafs.h"

#include <raylib.h>
#include <raymath.h>
#include <RaylibOpOverloads.hpp>
#include <random>

constexpr auto windowSize = 1000;

struct DataField
{
  int r{1};
  Color color{GREEN};
};

int main()
{
  
  InitWindow(windowSize, windowSize, "raylib [shaders] example - raymarching shapes");  
  LeafTree<DataField> tree(windowSize, 10);

  for(int i=0;i<20'000'000;i++)
  {
    const Vector2 pos = {(float)(rand()%windowSize),(float)(rand()%windowSize)};
    tree.insert(DataField(), pos);
    // std::cout << "inserted to: " << pos << std::endl;
  }

  
  SetTargetFPS(1000);
  while(!WindowShouldClose())
  {
    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
      tree.insert(DataField(), GetMousePosition());
      std::cout<<"insert!" <<std::endl << "now len:"<< tree.count() << std::endl;
    }

    auto mouse = GetMousePosition();
    if(IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
    {
      tree.query({mouse.x-5,mouse.y-5,10,10},[](LeafItem<DataField>& item)
      {
          item.destroy();
      });
    }
    BeginDrawing();
    ClearBackground(GRAY);

    DrawFPS(100,100);    
    constexpr int size = 10;
    auto rect = Rectangle{mouse.x-(size/2.f),mouse.y-(size/2.f),size,size};
    DrawRectangleLinesEx(rect,1,RED);
    auto count = 0;
    tree.query(rect,[&](LeafItem<DataField>& item){
      count++;
      DrawCircleV(item.pos(), item.data.r, item.data.color);
      // std::cout << item.pos << " r:" << item.data.r << std::endl<<  "now len:"<< tree.count() << std::endl;
    });
    DrawText(TextFormat("count: %i", count),100,100,10,RED);
    EndDrawing();
  }
  CloseWindow();
}