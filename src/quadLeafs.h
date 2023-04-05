#pragma once
// #include "FreeList.h"

#include <functional>
#include <raylib.h>
#include <RaylibOpOverloads.hpp>
#include <array>
#include <vector>
#include <forward_list>
#include <bitset>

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
    if(quarter==0) 
      center += Vector2{-halfSize, -halfSize};
    else if(quarter==1)
      center += Vector2{-halfSize, halfSize};
    else if(quarter==2)
      center += Vector2{halfSize, -halfSize};
    else if(quarter==3)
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
class LeafItem
{
private:
  Vector2 position;
  float halfSize;
  bool moved, destroyed;
public:  
  T data;
  Vector2 pos() const {return position;};
  LeafItem(Vector2 pos, T data):position(pos), data(data){}
  void destroy()
  {
    destroyed = true;
  }
  void moveTo(Vector2 new_pos)
  {
    moved = true;
    position = new_pos;
  }
  void reset(){moved=false;destroyed=false;}

  // bool operator==(LeafItem &other) { return &other.data == &this->data; }
};

struct Leaf;

template<size_t MaxElements=4>
struct ElementLeaf
{
    // unsigned count:2; 
    // std::array<int,MaxElements> element_ids;
    std::vector<int> element_ids;

    ElementLeaf():element_ids({})/*count(0)*/{}
    size_t size() const {return element_ids.size();}
    bool isFull() const {return element_ids.size()==MaxElements;}
    bool isEmpty() const {return element_ids.size()==0;}
    void deleteAt(int i);
    inline void push(int item_id){
      element_ids.push_back(item_id);
      // element_ids[count++] = item_id;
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
  enum LeafType {EMPTY, ELEMENT, QUAD} type;
  union
  {
    struct QuadLeaf quad;
    struct ElementLeaf<> element;
  };
  Leaf(LeafType type):type(type){}

  void switchType(LeafType new_type)
  {
    
    if(type == new_type) return;
    
    if(type==QUAD)
    {
      quad.clear();
    }

    if(new_type==ELEMENT)
      new (&element) ElementLeaf<>();
    if(new_type==QUAD)
      new (&quad) QuadLeaf(); 
      // quad.QuadLeaf();
    type=new_type;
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
      for(auto&& leaf:quad.leafs)
      {
        delete leaf;
      }
    }    
  }
};

template<size_t MaxElements>
void ElementLeaf<MaxElements>::deleteAt(int el)
{
  element_ids.erase(element_ids.begin()+el);
  // if(el>=MaxElements) return; 
  
  // count--;
  // if(el==MaxElements) // last element, don't need to shift
  //   return;
  
  // // shift array
  // for(int i=el;i<MaxElements-1;i++)
  //   element_ids[i] = element_ids[i+1];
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
  void queryLeaf(const Rectangle rect, const std::function<void(Item&)>& func, const Leaf* leaf, const QuadRect currRect);
  bool reInsert(const int insert_id);
  int getQuater(const Vector2 point, const QuadRect currRect);
  void subdivide(Leaf* leaf, const QuadRect leafRect);
public:
  LeafTree(unsigned int size, unsigned int maxDepth);
  LeafItem<T>* insert(T data, Vector2 pos);
  void traverse(Rectangle& queryRect, std::function<void(Item&)>& func);

  void query(Rectangle rect, std::function<void(Item&)> func);
  void cleanup();
  int count(){return items.size();}
};

// #include "quadLeafs.cpp"