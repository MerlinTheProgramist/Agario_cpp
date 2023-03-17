#include "blob.h"
#include "quadTree.h"

#include <cmath>
#include "raylib.h"
#include <raymath.h>
#include <RaylibOpOverloads.hpp>


Blob::Blob(Vector2 pos, float rad, Color color, Vector2 vel):position(pos), radius(rad), color(color), vel(vel)
{
  moveSpeed = radius/10;
}

void Blob::show()
{
  DrawCircleV(position, radius, color);
}

bool Blob::eats(const Blob& other)
{
  if(other.radius < this->radius*0.9 && Vector2DistanceSqr(this->position,other.position) < std::pow(radius,2))
  {
    this->radius = sqrt(radius*radius+other.radius*other.radius);
    return true;
  }
  return false;
}

void Blob::moveDir(const Vector2& dir, int halfWorldWidth,int halfWorldHeight)
{
  Vector2 newVel = dir*moveSpeed;
  vel = Vector2Lerp(vel, newVel, 0.1);
  position += vel;
  position = (Vector2){
    static_cast<float>(fmax(-halfWorldWidth, fmin(halfWorldWidth, position.x))),
    static_cast<float>(fmax(-halfWorldHeight, fmin(halfWorldHeight, position.y)))
  };
}


