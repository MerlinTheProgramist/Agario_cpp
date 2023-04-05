#pragma once

#include "raylib.h"

class Blob
{
  private:
   Color color{GREEN};
   Vector2 vel{0,0};

  public:
   float radius{20};
   // Vector2 position{0,0};
   float moveSpeed{0};
   Blob(float rad, Color color, Vector2 vel={0,0});
   void show(Vector2 this_pos);
   bool eats(const Blob& other, const Vector2 this_pos, const Vector2 other_pos);
 
   Vector2 moveNewPos(const Vector2& dir, const Vector2 this_pos, int halfWorldWidth,int halfWorldHeight);
   bool fitsInRect(Rectangle);
 
};