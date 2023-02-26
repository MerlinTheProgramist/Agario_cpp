#pragma once

#include "blob.h"

#include <array>
#include <vector>
#include <functional>
#include <memory>
#include <raylib.h>
#include <RaylibOpOverloads.hpp>

template<std::size_t ItemCount>
class QuadTree
{

  static const int TopLeft = 0, TopRight = 1, BottomLeft = 2, BottomRight = 3; 

  private:
  bool divided = false;
  QuadTree<ItemCount>* parent;
  std::array<QuadTree<ItemCount>*,4> children = {nullptr} ;
  std::vector<Blob*> items;
  Vector2 center;
  Vector2 halfSize;

  unsigned int maxSub;

  
  bool inBounds(Vector2 point);
  
  void subdivide();
  
  public:
  
  QuadTree(QuadTree* parent, Vector2 center, Vector2 size, float maxSubdivide):
    center(center), halfSize(size/2.0f), maxSub(maxSubdivide), parent(parent)
    {
    }

  bool insert(Blob* item);  

  void traverse(std::function<void(Blob*)> func);

  void query(std::vector<Blob*>& out, Vector2 minV, Vector2 maxV);
};
#include "quadTree.cpp"