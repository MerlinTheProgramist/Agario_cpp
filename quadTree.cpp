#pragma once

#include "blob.h"
#include "quadTree.h"

#include <algorithm>
#include <functional>
#include <array>
#include <vector>
#include <raylib.h>
#include <RaylibOpOverloads.hpp>
#include <memory>

// template<std::size_t ItemCount>
// struct QuadNode
// {
//   bool divided = false;
//   std::array<QuadNode<ItemCount>,8> children;
//   std::vector<Blob*> items;
// };

//  ·---·---·
//  | 0 | 1 |
//  ·---*---·
//  | 2 | 3 |
//  ·---·---·

template<std::size_t ItemCount>
bool QuadTree<ItemCount>::inBounds(Vector2 point)
{
  return (point.x-center.x) <= halfSize.x && 
         (point.x-center.x) > -halfSize.x &&
         (point.y-center.y) <= halfSize.y &&
         (point.y-center.y) > -halfSize.y ;
}


template<std::size_t ItemCount>
void QuadTree<ItemCount>::subdivide()
{
  if(divided || maxSub==0) return;

  Vector2 newHalfSize = halfSize/2.0f;
  
  children[0] = new QuadTree(this, center+(Vector2){-newHalfSize.x,-newHalfSize.y}, halfSize, maxSub-1);
  children[1] = new QuadTree(this, center+(Vector2){-newHalfSize.x, newHalfSize.y}, halfSize, maxSub-1);
  children[2] = new QuadTree(this, center+(Vector2){ newHalfSize.x,-newHalfSize.y}, halfSize, maxSub-1);
  children[3] = new QuadTree(this, center+(Vector2){ newHalfSize.x, newHalfSize.y}, halfSize, maxSub-1);

  for(Blob* item : items)
    for(QuadTree<ItemCount>* quad : children) if(quad->insert(item)) break;

  items.clear();
  divided = true;
}

template<std::size_t ItemCount>
bool QuadTree<ItemCount>::insert(Blob* item)
{
  if(!inBounds(item->position)) return false;

  if(divided)
  {
  
    
    for(auto c: children) if(c->insert(item)) return true;
    return false; // should not
  }
  

  items.push_back(item);
  if(items.size()>ItemCount)
    subdivide();
  
}

template<std::size_t ItemCount>
void QuadTree<ItemCount>::traverse(std::function<void(Blob*)> func)
{
  
  if(this->divided)
    for(auto* c : children)
        c->traverse(func);
  else
    for(auto* i : items)
      func(i);
}      


template<std::size_t ItemCount>
void QuadTree<ItemCount>::query(std::vector<Blob*>& out, Vector2 minV, Vector2 maxV)
{
<<<<<<< HEAD
  if(center.x+halfSize.x<minV.x ||
     center.y+halfSize.y<minV.y ||
     center.x-halfSize.x>minV.x ||
     center.y-halfSize.y>minV.y)
    return;

  if(divided)
    for(auto* c : children) c->query(out,minV,maxV);
=======
  DrawRectangleLines(center.x-halfSize.x, center.y-halfSize.y, halfSize.x*2, halfSize.y*2, PURPLE);

  if(center.x+halfSize.x<minV.x &&
     center.y+halfSize.y<minV.y ||
     center.x-halfSize.x>maxV.x &&
     center.y-halfSize.y>maxV.y)
    return;

  if(divided)
    for(auto* c : children) c->query(out, minV,maxV);
>>>>>>> 18dc89d19c423b1cf4b989859dbae99a914ddc46
  else
    for(auto* i:items) out.push_back(i);
}
