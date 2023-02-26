#pragma once

#include <raylib.h>

class Blob
{
  private:
   Color color;
   Vector2 vel;

  public:
   float radius;
   Vector2 position;
   float moveSpeed;
   Blob(Vector2 pos, float rad, Color color, Vector2 vel={0,0});
   void show();
   bool eats(const Blob& other);
   void moveDir(const Vector2& dir);
};