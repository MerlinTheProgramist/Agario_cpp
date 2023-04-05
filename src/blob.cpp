#include "blob.h"

#include <cmath>
#include <raylib.h>
#include <raymath.h>
#include <RaylibOpOverloads.hpp>


Blob::Blob(float rad, Color color, Vector2 vel): radius(rad), color(color), vel(vel)
{
  moveSpeed = radius/10;
}

void Blob::show(Vector2 this_pos)
{
  DrawCircleV(this_pos, radius, color);
}

bool Blob::eats(const Blob& other, const Vector2 this_pos, const Vector2 other_pos)
{
  if(other.radius < this->radius*0.9 && Vector2DistanceSqr(this_pos,other_pos) < std::pow(radius,2))
  {
    this->radius = sqrt(radius*radius+other.radius*other.radius);
    return true;
  }
  return false;
}

Vector2 Blob::moveNewPos(const Vector2& dir, const Vector2 this_pos, int halfWorldWidth,int halfWorldHeight)
{
  
  Vector2 newVel = dir*moveSpeed;
  vel = Vector2Lerp(vel, newVel, 0.1);
  auto new_position = vel;
  new_position = (Vector2){
    static_cast<float>(fmax(-halfWorldWidth, fmin(halfWorldWidth, this_pos.x))),
    static_cast<float>(fmax(-halfWorldHeight, fmin(halfWorldHeight, this_pos.y)))
  };
}


