#include <raylib.h>
#include <RaylibOpOverloads.hpp>

#include <cassert>
#include <functional>
#include <array>
#include <list>
#include <iostream>

template<typename T>
class QuadTree
{
public:
  struct  Element // cicrular element
  {
    T data;
    Vector2 pos;
    float r;
    Element(T data, Vector2 pos, float r):data(data),pos(pos),r(r){}

    void moveTo(Vector2 newPos)
    {
      pos = newPos;
    }
  };

private:  
  struct QuadRect
  {
    Vector2 center;
    float halfSize;

    QuadRect getSub(unsigned quad /* 0-3 */)
    {
      float newSize = halfSize/2;
      switch(quad)
      {
        case 0: return {center+Vector2{-newSize, -newSize}, halfSize};
        case 1: return {center+Vector2{+newSize, -newSize}, halfSize};
        case 2: return {center+Vector2{-newSize, +newSize}, newSize};
        case 3: return {center+Vector2{+newSize, +newSize}, newSize};
      }
      assert(quad<=3 && quad>=0 && "quad not in range 0-3");
      std::cerr << "quad id was not in range <0,3>" << std::endl;
      return {0,0,0};
    }

    bool fullyContains(const Element& el)
    {
      Vector2 to = (el.pos-center);
      return (to.x+el.r<halfSize && to.x-el.r > halfSize &&
         to.y+el.r<halfSize && to.y-el.r > halfSize);
    }

    bool intersects(const Rectangle rect) const
    {
      return (
        (center.x+halfSize) > rect.x+rect.width ||
        (center.x-halfSize) < rect.x ||
        (center.y+halfSize) > rect.y+rect.height ||
        (center.y-halfSize) < rect.y 
      );
    }
    
  };

  struct qtree
  {
    std::array<qtree*, 4> children;
    std::list<typename std::list<Element>::iterator> elements; 

    qtree():children({}), elements({}){}
  };

  qtree* root;

  QuadRect rootRect;
  unsigned rootSize,maxHeight;
  std::list<Element> element_list;
  
  void subdiv(qtree* t, unsigned height)
  {
    for(int i=0;i<4;i++)
    {
      auto q = new qtree{};
      t->children[i] = q;
      if(height>0) subdiv(q, height-1);
    }
  }
  
  inline unsigned getSub(QuadRect rect, Vector2 point)
  {
    auto dist = point - rect.center;
    if(dist.x < 0)
    {
      if(dist.y < 0)
        return 0;
      return 1;
    }
    if(dist.y < 0)
      return 2;
    return 3;   
  }

  void query
  (const Rectangle queryRect, std::function<void(Element&)> process, qtree* tree, QuadRect qrect)
  {
    if(!qrect.intersects(queryRect))
      return;
    
    for(auto el : tree->elements)
      process(*el);

    for(int i=0;i<4;i++)
      query(queryRect, process, tree->children[i], qrect.getSub(i));
  }

  
public:
  using ElementPtr = typename std::list<Element>::iterator;
  
  QuadTree(unsigned size, unsigned height):
    rootSize(size),maxHeight(height),rootRect(),root(new qtree())
  {
    subdiv(root, height);
  }
  
  ElementPtr insert(T data, Vector2 pos, unsigned r)
  {
    element_list.push_back(Element(data, pos, r));
    auto element_it = std::prev(element_list.end());
      
    qtree* curr = root;
    QuadRect currRect = rootRect;
    for(int i=0;i<maxHeight;i++)
    {
      
      if(currRect.fullyContains(*element_it)){ // if element is fully in side curr
        curr->elements.push_back(element_it);
        return element_it;
      }
      
      auto sub = getSub(currRect, pos);
      curr = root->children[sub];
      currRect = currRect.getSub(sub);
    }
    element_list.pop_back();
    curr->elements.push_back(element_it);
    return element_it; 
  }

  void query(Rectangle queryRect, std::function<void(Element&)> process)
  {
    query(queryRect, process, root, rootRect);
  }
};
