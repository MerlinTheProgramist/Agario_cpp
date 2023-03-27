#pragma once

#include "blob.h"
// #include "quadTree.h"

// #include "FreeList.h"

#include <functional>
#include <raylib.h>
#include <RaylibOpOverloads.hpp>
#include <array>
#include <vector>
#include <forward_list>

#include <cassert>
// #include <boost/variant.hpp>

enum BlobStatus{MOVED, NONMOVED};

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
};

struct Leaf;

template<size_t MaxElements=3>
struct ElementLeaf
{
    unsigned count:2; 
    std::array<Blob*,MaxElements> elements;

    ElementLeaf(std::array<Blob*,MaxElements> elements={})
      :count(0){}
    bool isFull(){return count==MaxElements;}
    bool isEmpty(){return count==0;}
    void deleteAt(int i);
    inline void push(Blob* item){
      elements[count++] = item;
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
    elements[i] = elements[i+1];
}

QuadLeaf::QuadLeaf()
{
  for(int i=0;i<4;i++)
    leafs[i] = new Leaf(Leaf::EMPTY);
}

bool QuadLeaf::isEmpty()
{
  for(auto&& leaf : leafs)
  {
    if(leaf->type!=Leaf::EMPTY)
      return false;
  }
  return true;
}
void QuadLeaf::clear()
{
  delete leafs[0];
  delete leafs[1];
  delete leafs[2];
  delete leafs[3];
}

class LeafTree
{
private:
  // FreeList<Blob> elements;
  // FreeList<ElementLeaf> elementLeafs;
  // std::vector<Leaf> leafs;
  Leaf* master;

  const unsigned int maxDepth;
  const QuadRect myRect;

  bool inBounds(const QuadRect& rect, const Vector2 pos);
  void queryLeaf(Rectangle rect, std::function<BlobStatus(Blob*)> func, Leaf* leaf, QuadRect currRect);
public:
  LeafTree(unsigned int size, unsigned int maxDepth);
  bool insert(Blob* item);
  void traverse(Rectangle& queryRect, std::function<void(Blob*)> func);

  void query(Rectangle rect, std::function<BlobStatus(Blob*)> func);
  void cleanup();
};

LeafTree::LeafTree(unsigned int size, unsigned int maxDepth)
  :master(new Leaf(Leaf::EMPTY)), myRect({{0,0},(float)size}), maxDepth(maxDepth)
{

}

inline int getQuater(Vector2 point, QuadRect currRect)
{
  if(point.x<currRect.center.x)
  {
    // UP-LEFT 
    if(point.y<currRect.center.y)
      return 0;
    else
    // UP-RIGHT
      return 1;
  }
  else // DOWN
  {
    // DOWN-LEFT 
    if(point.y<currRect.center.y)
      return 2;
    else
    // DOWN-RIGHT
      return 3;
  }

} 

bool LeafTree::inBounds(const QuadRect& rect, const Vector2 point)
{
  return point.x <= rect.center.x+rect.halfSize && 
         point.x >  rect.center.x-rect.halfSize &&
         point.y <= rect.center.y+rect.halfSize &&
         point.y >  rect.center.y-rect.halfSize ;
}
bool LeafTree::insert(Blob* item)
{
  if(!inBounds(myRect,item->position)) return false;
//  ·---·---·
//  | 0 | 1 |
//  ·---*---·
//  | 2 | 3 |
//  ·---·---·
  QuadRect currRect = myRect;
  Leaf* currLeaf = master;  
  for(int depth=0;depth<=maxDepth;++depth)
  {
    switch(currLeaf->type)
    {
      case Leaf::QUAD: {// QUAD ON LEAVES : traverse down(getQuarter and next leaf)
        auto quarter = getQuater(item->position,currRect);
        
        currLeaf = currLeaf->quad.leafs[quarter];                               // 
        currRect.sub(quarter);                                                  // get new subdivided size of next leaf
        
      }break;
      case Leaf::ELEMENT:{ 
          // ELEMENT LEAF : insert or subdivide
          // if not full : insert
          if(depth==maxDepth || !currLeaf->element.isFull())                    
          {
            currLeaf->element.push(item);
            return true;
          }
        
          // if full : subdivide
          auto quad = new QuadLeaf();                                           // Create new QuadLeaf to be after inserted
          for(Blob* blob:currLeaf->element.elements)                            // for each Blob in current Leaf
          {    
            auto&& quarter = quad->leafs[getQuater(blob->position, currRect)];  // get quarter for each element in the new quadLeaf
          
            quarter->type = Leaf::ELEMENT;                                      // Ensure leaf has ELEMENT type
            quarter->element.push(blob);                                        // insert element to the quad
          }
          currLeaf->type = Leaf::QUAD;                                          // Change type of the final leaf to QUAD
          currLeaf->quad = *quad;                                               // change leaf data to QuadLeaf
        
          auto&& quarter = getQuater(item->position, currRect);                 // Get quarter of the main inserted item
          currLeaf = currLeaf->quad.leafs[quarter];                             // set the new currLeaf to traverse
          currRect.sub(quarter);                                                // subdivide rect
            
      }break;
      case Leaf::EMPTY:                                                         // if EMPTY
        currLeaf->type = Leaf::ELEMENT;                                         // change to ELEMENT
        // currLeaf->element.elements.clear();                                
        currLeaf->element.push(item);                                           // insert
        return true; 
    }
  }
  std::cerr << "FAILED INSERTING BLOB" << std::endl;
  return false;
}

void LeafTree::traverse(Rectangle& queryRect, std::function<void(Blob*)> func)
{
  
}

void LeafTree::queryLeaf(const Rectangle queryRect, std::function<BlobStatus(Blob*)> func, Leaf* leaf, const QuadRect currRect)
{  
  DrawRectangleLines(currRect.center.x-currRect.halfSize, currRect.center.y-currRect.halfSize, currRect.halfSize*2, currRect.halfSize*2, PURPLE);
  std::cout << "Rect:" << std::endl;
  if(leaf->type==Leaf::EMPTY) return;
  // if not insersects
  std::cout << "NON-EMPTY" << std::endl;
  if(currRect.center.x+currRect.halfSize<queryRect.x ||
     currRect.center.y+currRect.halfSize<queryRect.y ||
     currRect.center.x-currRect.halfSize>queryRect.x + queryRect.width ||
     currRect.center.y-currRect.halfSize>queryRect.y + queryRect.height)
    return;

  if(leaf->type==Leaf::QUAD)
  {
    std::cout << "QUAD" << std::endl;
    for(int i=0;i<4;i++)
    {
      QuadRect localRect = currRect;
      localRect.sub(i);
      queryLeaf(queryRect, func, leaf->quad.leafs[i], localRect);
    }
  }
  else if(leaf->type==Leaf::ELEMENT)
  {
    std::cout << "ELEMENT" << std::endl;
    for(int i=0;i<leaf->element.count;i++)
    {
      if(func(leaf->element.elements[i])==MOVED)
      {
        if(insert(leaf->element.elements[i]))
          leaf->element.deleteAt(i);
      }
      
    }
  }
}

void LeafTree::query(Rectangle rect, std::function<BlobStatus(Blob*)> func)
{
  queryLeaf(rect,func, master, myRect);
}

void LeafTree::cleanup()
{
  if(master->type!=Leaf::QUAD) return;

  std::forward_list<Leaf*> toProcess;
  toProcess.push_front(master);

  while(std::distance(toProcess.begin(),toProcess.end())>0)
  {
    auto&& leaf = toProcess.front();toProcess.pop_front();
    int empty = 0;
    for(auto&& child : leaf->quad.leafs)
    {
      if(child->type==Leaf::ELEMENT && child->element.isEmpty())
      {
        ++empty; 
        child->type=Leaf::EMPTY;
      }
      else if(child->type==Leaf::QUAD)
      {
        toProcess.push_front(child);
      }
    }

    // if QUAD was empty
    if(empty==4)
    {
      for(auto&& child: leaf->quad.leafs) delete child;
      leaf->type = Leaf::EMPTY;
      
    }

  }
  
}