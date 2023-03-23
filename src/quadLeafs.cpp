#include "blob.h"
#include "FreeList.h"

#include <functional>
#include <raylib.h>
#include <array>

struct QuadRect
{
  Vector2 center;
  unsigned int halfSize;
};

struct Leaf;

struct ElementLeaf
{
    std::vector<Blob*> elements;

    bool isFull(){return elements.size()==4;}
    inline void push(Blob* item){elements.push_back(item);}
};

struct QuadLeaf
{
    std::array<Leaf*,4> leafs;
    
    QuadLeaf();
};

struct Leaf
{
  enum LeafType {QUAD, ELEMENT, EMPTY} type;
  union
  {
    QuadLeaf quad;
    ElementLeaf element;
  };
  
  Leaf(LeafType type):type(type)
  {
  
  }
};

QuadLeaf::QuadLeaf()
{
  for(int i=0;i<4;i++)
    leafs[i] = new Leaf(Leaf::LeafType::EMPTY);
}

class LeafTree
{
private:
  FreeList<Blob> elements;
  FreeList<ElementLeaf> elementLeafs;
  std::vector<Leaf> leafs;
  Leaf* master;

  unsigned int maxDepth;
  QuadRect myRect;

  bool inBounds(const QuadRect& rect, const Vector2 pos);
public:
  LeafTree(unsigned int size, unsigned int maxDepth);
  bool insert(Blob* item);
  void traverse(Rectangle& queryRect, std::function<void(Blob*)> func);
  std::vector<Blob*> query(Rectangle rect);
  void cleanup();
};

LeafTree::LeafTree(unsigned int size, unsigned int maxDepth)
  :master(new Leaf(Leaf::EMPTY)), myRect({{0,0},size}), maxDepth(maxDepth)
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
  return (point.x-rect.halfSize) <= rect.center.x && 
         (point.x-rect.halfSize) > -rect.center.x &&
         (point.y-rect.halfSize) <= rect.center.y &&
         (point.y-rect.halfSize) > -rect.center.y ;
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
  for(int i=0;i<maxDepth;++i)
  {
    switch(currLeaf->type)
    {
      case Leaf::QUAD: // QUAD ON LEAVES : traverse down
        // UP
        if(item->position.x<currRect.center.x)
        {
          // UP-LEFT 
          if(item->position.y<currRect.center.y)
            currLeaf = currLeaf->quad.leafs[0];            
          else
          // UP-RIGHT
            currLeaf = currLeaf->quad.leafs[1];            
        }
        else // DOWN
        {
          // DOWN-LEFT 
          if(item->position.y<currRect.center.y)
            currLeaf = currLeaf->quad.leafs[2];            
          else
          // DOWN-RIGHT
            currLeaf = currLeaf->quad.leafs[3];            
        }
      break;
      case Leaf::ELEMENT: // ELEMENT LEAFE : insert or subdivide
          if(!currLeaf->element.isFull()) // if not full : insert
          {
            currLeaf->element.push(item);
            return true;
          }
          // if full  : SUBDIVIDE

          for(auto&& leaf:currLeaf->quad.leafs)
          {
          
          }

        
            
      break;
      case Leaf::EMPTY:
        currLeaf->type = Leaf::ELEMENT;
        currLeaf->element.elements.push_back(item);
        return true; 
    }
  }
  return false;
}
