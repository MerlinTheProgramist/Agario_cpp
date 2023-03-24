// #pragma once

#include "quadTree.h"
#include "blob.h"
// #include "FreeList.h"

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
  
  children[0] = std::make_unique<QuadTree<ItemCount>>(this, center+(Vector2){-newHalfSize.x,-newHalfSize.y}, halfSize, maxSub-1);
  children[1] = std::make_unique<QuadTree<ItemCount>>(this, center+(Vector2){-newHalfSize.x, newHalfSize.y}, halfSize, maxSub-1);
  children[2] = std::make_unique<QuadTree<ItemCount>>(this, center+(Vector2){ newHalfSize.x,-newHalfSize.y}, halfSize, maxSub-1);
  children[3] = std::make_unique<QuadTree<ItemCount>>(this, center+(Vector2){ newHalfSize.x, newHalfSize.y}, halfSize, maxSub-1);

  for(Blob* item : items)
    for(auto&& quad : children) if(quad->insert(item)) break;

  items.clear();
  divided = true;
}

template<std::size_t ItemCount>
bool QuadTree<ItemCount>::insert(Blob* item)
{
  if(!inBounds(item->position)) return false;

  if(divided)
  {
    for(auto&& c: children) if(c->insert(item)) return true;
    return false; // should never reach this 
  }
  

  items.push_back(item);
  if(items.size()>ItemCount)
    subdivide();

  return true;  
}

template<std::size_t ItemCount>
void QuadTree<ItemCount>::traverse(std::function<void(Blob*)> func)
{
  
  if(this->divided)
    for(auto&& c : children)
        c->traverse(func);
  else
    for(auto* i : items)
      func(i);
}      

template<std::size_t ItemCount>
void QuadTree<ItemCount>::query(Vector2 minV, Vector2 maxV, std::function<BlobStatus(Blob*)> action, QuadTree& master)
{
  DrawRectangleLines(center.x-halfSize.x, center.y-halfSize.y, halfSize.x*2, halfSize.y*2, PURPLE);
  for(auto c:items) DrawLineV(center,c->position,DARKPURPLE);

  if(center.x+halfSize.x<minV.x ||
     center.y+halfSize.y<minV.y ||
     center.x-halfSize.x>maxV.x ||
     center.y-halfSize.y>maxV.y)
    return;

  if(divided)
    for(auto&& c : children) c->query(minV,maxV,action,master);
  else
    for(int i=items.size()-1;i>=0;i--) 
    {
      Blob* item = items[i];
      if(action(item)==BlobStatus::MOVED && !inBounds(item->position))
      {
        if(master.insert(item))
          items.erase(items.begin()+i);
      }
    }
}

template<std::size_t ItemCount>
void QuadTree<ItemCount>::cleanup()
{
  if(divided==false && items.size()==0 ) return;
  std::vector<std::reference_wrapper<std::unique_ptr<QuadTree<ItemCount>>>> toProcess;
  
  for(auto&& child:children) toProcess.push_back(std::ref(child));
  while(toProcess.size()>0)
  {
    // Get next node to cleanup
    auto& processing = toProcess.back().get(); toProcess.pop_back();

    // For each child in node if any
    int emptyLeavesCount = 0;
    for(auto&& child : processing->children)
    {
      if(child->divided) //if(child->items.size()) // in our case a child can be a branch and have items
        toProcess.push_back(std::ref(child));
      else if(child->items.size()==0)
          ++emptyLeavesCount;
    } 

    // if all children are empty
    if(emptyLeavesCount==4)
    {
      // revert subdivition
      for(auto&& child:processing->children) child.reset();
      processing->divided = false;
    }
  }
}
