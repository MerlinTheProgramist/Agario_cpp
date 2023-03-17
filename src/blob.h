#pragma once

#include "raylib.h"

class Blob
{
  private:
   Color color{GREEN};
   Vector2 vel{0,0};

  public:
   float radius{20};
   Vector2 position{0,0};
   float moveSpeed{0};
   Blob(Vector2 pos, float rad, Color color, Vector2 vel={0,0});
   void show();
   bool eats(const Blob& other);
 
   void moveDir(const Vector2& dir, int halfWorldWidth,int halfWorldHeight);
   bool fitsInRect(Rectangle);
 
};