#pragma once

// #include "FreeList.h"

#include <functional>
#include <raylib.h>
#include <RaylibOpOverloads.hpp>
#include <array>
#include <vector>
#include <forward_list>

#include <cassert>
// #include <boost/variant.hpp>

// enum ItemStatus{MOVED, NONMOVED};

struct QuadRect
{
  Vector2 center;
  float halfSize;

  void sub(int quarter)
  {
    halfSize/=2;
    if(quarter==1) 
      center += Vector2{-halfSize, -halfSize};
    else if(quarter==2)
      center += Vector2{halfSize, -halfSize};
    else if(quarter==3)
      center += Vector2{-halfSize, halfSize};
    else
      center += Vector2{halfSize, halfSize};
  }
  inline QuadRect get_sub(int quarter) const 
  {
    QuadRect new_rect{center, halfSize};
    new_rect.sub(quarter);
    return new_rect;
  }
};

template<typename T>
struct LeafItem
{
  Vector2 pos;
  float halfSize;
  T data;

  LeafItem(Vector2 pos, T data):pos(pos), data(data){}
};

struct Leaf;

template<size_t MaxElements=3>
struct ElementLeaf
{
    unsigned count:2; 
    std::array<int,MaxElements> element_ids;

    ElementLeaf():count(0){}
    bool isFull(){return count==MaxElements;}
    bool isEmpty(){return count==0;}
    void deleteAt(int i);
    inline void push(int item_id){
      element_ids[count++] = item_id;
    }
    // ~ElementLeaf(){}
};

struct QuadLeaf
{
    std::array<Leaf*,4> leafs;
    
    QuadLeaf();
    bool isEmpty();
    void clear();
    ~QuadLeaf();
};

struct Leaf
{
  enum LeafType {QUAD, ELEMENT, EMPTY} type;
  union
  {
    QuadLeaf quad;
    ElementLeaf<> element;
  };
  Leaf(LeafType type):type(type){}

  void switchType(LeafType new_type)
  {
    if(type==QUAD)
    {
      quad.clear();
    }

    type=new_type;
    if(new_type==ELEMENT)
      element.count = 0;
  }
  
  // static Leaf* createElLeaf(std::vector<Blob*>& els)
  // {
  //   auto leaf = new Leaf(ELEMENT);
  //   leaf->element = {els};
  //   return leaf;
  // }

  ~Leaf()
  {
    if(type==QUAD)
    {
      for(auto&& leaf : quad.leafs)
      {
        delete leaf;
      }
    }    
  }
};

template<size_t MaxElements>
void ElementLeaf<MaxElements>::deleteAt(int el)
{
  // assert(i>=MaxElements);
  if(el>=MaxElements) return; 
  
  count--;
  if(el==MaxElements) // last element, don't need to shift
    return;
  
  // shift array
  for(int i=el;i<MaxElements-1;i++)
    element_ids[i] = element_ids[i+1];
}

template<typename T>
class LeafTree
{
using Item = LeafItem<T>;

private:
  // FreeList<Blob> elements;
  // FreeList<ElementLeaf> elementLeafs;
  std::vector<Item> items;

  Leaf* master;

  const QuadRect myRect;
  const unsigned int maxDepth;

  bool inBounds(const QuadRect& rect, const Vector2 pos);
  void queryLeaf(Rectangle rect, std::function<void(Item&)> func, Leaf* leaf, QuadRect currRect);
  bool reInsert(int insert_id);
  int getQuater(Vector2 point, QuadRect currRect);
public:
  LeafTree(unsigned int size, unsigned int maxDepth);
  void insert(T data, Vector2 pos);
  void traverse(Rectangle& queryRect, std::function<void(Item&)> func);

  void query(Rectangle rect, std::function<void(Item&)> func);
  void cleanup();
};

#include "quadLeafs.cpp"