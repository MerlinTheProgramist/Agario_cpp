#include "Lists.h"

#include <stdio.h>
#include <raylib.h>
#include <RaylibOpOverloads.hpp>
#include <vector>

template<typename ItemType>
class QuadTree
{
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

  struct Node
  {
    std::vector<ItemType> elements;
  };
  
  struct QuadNode
  {
    // Points to the first child if this node is a branch or the first
    // element if this node is a leaf.
    int32_t first_child;

    // Stores the number of elements in the leaf or -1 if it this node is
    // not a leaf.
    int32_t count;
  };

  // Represents an element in the quadtree.
  struct QuadElt
  {
      // Stores the ID for the element (can be used to
      // refer to external data).
      int id;

      // Stores the rectangle for the element.
      Vector2 pos;
      float r;
  };

  // Represents an element node in the quadtree.
  struct QuadEltNode
  {
      // Points to the next element in the leaf node. A value of -1 
      // indicates the end of the list.
      int next;

      // Stores the element index.
      int element;
  };
  typedef SmallList<QuadNode> QuadNodeList;

  
private:
  FreeList<QuadElt> elts;
  FreeList<QuadEltNode> elt_nodes;

  std::vector<QuadNode> nodes; // stores all node in the tree, first node is the root
  QuadRect root_rect;

  int free_node; // first free node in the quadtree to be reclaimed as 4 contigous node at once. A value of -1 indicates that the free list is empty

  int max_deptr; 
  
public:
  QuadNodeList query(QuadRect queryRect)
  {
    QuadNodeList leaves, to_process;
    to_process.push_back(nodes[0]);              // push root
    while(to_process.size() > 0)
    {
      const QuadElt nd = to_process.pop_back();

      if(nodes[nd.id].count != -1)
        leaves.push_back(nd);
      else
      {
        // push children that intersect the rectanble
        const Vector2 = {};        
      }
    }
    
  }
};
