#include "blob.h"
// #include "quadTree.h"
// #include "FreeList.h"

#include <functional>
#include <raylib.h>
#include <RaylibOpOverloads.hpp>
#include <array>
#include <vector>
#include <forward_list>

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

struct ElementLeaf
{
    std::vector<Blob*> elements;

    ElementLeaf(std::vector<Blob*> elements={})
      :elements(elements){}
    bool isFull(){return elements.size()==4;}
    bool isEmpty(){return elements.size()==0;}
    inline void push(Blob* item){elements.push_back(item);}
    // ~ElementLeaf(){}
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
  Leaf(LeafType type):type(type){}

  
  static Leaf* createElLeaf(std::vector<Blob*>& els)
  {
    auto leaf = new Leaf(ELEMENT);
    leaf->element = {els};
    return leaf;
  }
};

QuadLeaf::QuadLeaf()
{
  for(int i=0;i<4;i++)
    leafs[i] = new Leaf(Leaf::EMPTY);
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
public:
  LeafTree(unsigned int size, unsigned int maxDepth);
  bool insert(Blob* item);
  void traverse(Rectangle& queryRect, std::function<void(Blob*)> func);
  void query(Rectangle rect, std::function<void(Blob*)> func);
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
          // ELEMENT LEAFE : insert or subdivide
          if(depth==maxDepth || !currLeaf->element.isFull())                    // if not full : insert
          {
            currLeaf->element.push(item);
            return true;
          }
        
          // if full  : SUBDIVIDE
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
        currLeaf->element.elements.clear();                                  
        currLeaf->element.elements.push_back(item);                             // insert
        return true; 
    }
  }
  return false;
}

void LeafTree::query(Rectangle rect, std::function<void(Blob*)> func)
{
  
}

void LeafTree::cleanup()
{
  if(master->type!=Leaf::QUAD) return;

  std::forward_list<QuadLeaf*> toProcess;
  toProcess.push_front(&master->quad);

  while(std::distance(toProcess.begin(),toProcess.end())>0)
  {
    auto&& leaf = toProcess.front();toProcess.pop_front();
    for(auto&& child : leaf->leafs)
    {
      if(child->type==Leaf::ELEMENT && child->element.isEmpty())               // 
        child->type=Leaf::EMPTY;
      else if(child->type==Leaf::QUAD)
        toProcess.push_front(&child->quad);
    }

  }
  
}