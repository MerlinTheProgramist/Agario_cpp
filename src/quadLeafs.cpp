
#include "quadLeafs.h"
#include <raylib.h>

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



template<typename T>
LeafTree<T>::LeafTree(unsigned int size, unsigned int maxDepth)
  :master(new Leaf(Leaf::EMPTY)), myRect({{0,0},(float)size}), maxDepth(maxDepth)
{

}

template<typename T>
inline int LeafTree<T>::getQuater(Vector2 point, QuadRect currRect)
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

template<typename T>
bool LeafTree<T>::inBounds(const QuadRect& rect, const Vector2 point)
{
  return point.x <= rect.center.x+rect.halfSize && 
         point.x >  rect.center.x-rect.halfSize &&
         point.y <= rect.center.y+rect.halfSize &&
         point.y >  rect.center.y-rect.halfSize ;
}

template<typename T>
void LeafTree<T>::insert(T data, Vector2 insert_pos)
{
  items.push_back(Item(insert_pos,data));
  auto insert_id = items.size()-1;

  if(reInsert(insert_id)) return;

  std::cerr << "FAILED INSERTING BLOB" << std::endl;
  items.pop_back();
}

template<typename T>
bool LeafTree<T>::reInsert(int insert_id)
{
  auto insert_pos = items[insert_id].pos;
  
  if(!inBounds(myRect,insert_pos)) return false;
//  ·---·---·
//  | 0 | 1 |
//  ·---*---·
//  | 2 | 3 |
//  ·---·---·
  QuadRect currRect = myRect;
  Leaf* currLeaf = master;  
  for(unsigned depth=0;depth<=maxDepth;++depth)
  {
    switch(currLeaf->type)
    {
      case Leaf::QUAD: {// QUAD ON LEAVES : traverse down(getQuarter and next leaf)
        auto quarter = getQuater(insert_pos,currRect);
        
        currLeaf = currLeaf->quad.leafs[quarter];                               // 
        currRect.sub(quarter);                                                  // get new subdivided size of next leaf
        
      }break;
      case Leaf::ELEMENT:{ 
          // ELEMENT LEAF : insert or subdivide
          // if not full : insert
          if(depth==maxDepth || !currLeaf->element.isFull())                    
          {
            currLeaf->element.push(insert_id);
            return true;
          }
        
          // if full : subdivide
          auto quad = new QuadLeaf();                                           // Create new QuadLeaf to be after inserted
          for(int item_id:currLeaf->element.element_ids)                        // for each Blob in current Leaf
          {    
            LeafItem<T>& item = items[item_id];
            auto&& quarter = quad->leafs[getQuater(item.pos, currRect)];        // get quarter for each element in the new quadLeaf

            quarter->switchType(Leaf::ELEMENT);                                 // Ensure leaf has ELEMENT type
            quarter->element.push(item_id);                                     // insert element to the quad
          }
          currLeaf->switchType(Leaf::QUAD);                                          // Change type of the final leaf to QUAD
          currLeaf->quad = *quad;                                               // change leaf data to QuadLeaf
        
          auto quarter = getQuater(insert_pos, currRect);                       // Get quarter of the main inserted item
          currLeaf = currLeaf->quad.leafs[quarter];                             // set the new currLeaf to traverse
          currRect.sub(quarter);                                                // subdivide rect
            
      }break;
      case Leaf::EMPTY:                                                         // if EMPTY
        currLeaf->switchType(Leaf::ELEMENT);                                    // change to ELEMENT
        // currLeaf->element.elements.clear();                                
        currLeaf->element.push(insert_id);                                      // insert
        return true; 
    }
  }
  return false;
}


template<typename T>
void LeafTree<T>::traverse(Rectangle& queryRect, std::function<void(Item&)> func)
{
  
}

template<typename T>
void LeafTree<T>::queryLeaf(const Rectangle queryRect, std::function<void(Item&)> func, Leaf* leaf, const QuadRect currRect)
{  
  DrawRectangleLines(currRect.center.x-currRect.halfSize, currRect.center.y-currRect.halfSize, currRect.halfSize*2, currRect.halfSize*2, PURPLE);
  // std::cout << "Rect:" << std::endl;
  if(leaf->type==Leaf::EMPTY) return;
  // if not insersects
  // std::cout << "NON-EMPTY" << std::endl;
  if(currRect.center.x+currRect.halfSize<queryRect.x ||
     currRect.center.y+currRect.halfSize<queryRect.y ||
     currRect.center.x-currRect.halfSize>queryRect.x + queryRect.width ||
     currRect.center.y-currRect.halfSize>queryRect.y + queryRect.height)
    return;

  if(leaf->type==Leaf::QUAD)
  {
    // std::cout << "QUAD" << std::endl;
    for(int i=0;i<4;i++)
    {
      queryLeaf(queryRect, func, leaf->quad.leafs[i], currRect.get_sub(i));
    }
  }
  else if(leaf->type==Leaf::ELEMENT)
  {
    // std::cout << "ELEMENT" << std::endl;
    for(int i=0;i<leaf->element.count;i++)
    {
      func(items[leaf->element.element_ids[i]]);
      /*
      {
        if(reInsert(leaf->element.element_ids[i]))
          leaf->element.deleteAt(i);
      }
      */
      
    }
  }
}

template<typename T>
void LeafTree<T>::query(Rectangle rect, std::function<void(Item&)> func)
{
  queryLeaf(rect,func, master, myRect);
}

template<typename T>
void LeafTree<T>::cleanup()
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
        child->switchType(Leaf::EMPTY);
      }
      else if(child->type==Leaf::QUAD)
      {
        toProcess.push_front(child);
      }
    }

    // if QUAD was empty
    if(empty==4)
    {
      // for(auto&& child: leaf->quad.leafs) delete child;
      leaf->switchType(Leaf::EMPTY);
      
    }

  }
  
}
