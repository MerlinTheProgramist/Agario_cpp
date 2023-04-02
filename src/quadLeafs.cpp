
#include "quadLeafs.h"
#include <raylib.h>

template<typename DATA_TYPE>
QuadLeaf<DATA_TYPE>::QuadLeaf()
{
  for(int i=0;i<4;i++)
    leafs[i] = new Leaf<DATA_TYPE>(Leaf<DATA_TYPE>::EMPTY);
}

template<typename DATA_TYPE>
QuadLeaf<DATA_TYPE>::~QuadLeaf()
{
  for (auto&& leaf : leafs) {
    delete leaf;
  }
}

template<typename DATA_TYPE>
bool QuadLeaf<DATA_TYPE>::isEmpty()
{
  for(auto&& leaf : leafs)
  {
    if(leaf->type!=Leaf<DATA_TYPE>::EMPTY)
      return false;
  }
  return true;
}
template<typename DATA_TYPE>
void QuadLeaf<DATA_TYPE>::clear()
{
  delete this->leafs[0];
  delete this->leafs[1];
  delete this->leafs[2];
  delete this->leafs[3];
}

template<typename T>
void LeafTree<T>::subdivide(Leaf<T>* leaf,const QuadRect leafRect){
  auto indices_copy = leaf->element.element_ids;
  leaf->switchType(Leaf<T>::QUAD);                                        // Change type of the final leaf to QUAD
 for(auto&& item_it:indices_copy)                                         // for each Blob in current Leaf
  {    
    auto item_pos = item_it->pos();
    Leaf<T>* quarter = leaf->quad.leafs[getQuater(item_pos, leafRect)];   // get quarter for each element in the new quadLeaf
    quarter->switchType(Leaf<T>::ELEMENT);                                // Ensure leaf has ELEMENT type
    quarter->element.push(item_it);                                       // insert element to the quad
  }
}

template<typename T>
LeafTree<T>::LeafTree(unsigned int size, unsigned int maxDepth)
  :master(new Leaf<T>(Leaf<T>::EMPTY)), myRect({{0,0},(float)size}), maxDepth(maxDepth)
{

}

template<typename T>
inline int LeafTree<T>::getQuater(const Vector2 point, const QuadRect currRect)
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
QuadTreeItemLocation<T> LeafTree<T>::insert(T data, Vector2 insert_pos)
{
  items.push_back(Item(insert_pos,data));
  auto insert_id = items.size()-1;

  return reInsert(insert_id);

  std::cerr << "FAILED INSERTING BLOB" << std::endl;
  items.pop_back();
}

template<typename T>
QuadTreeItemLocation<T> LeafTree<T>::reInsert(const typename QuadTreeContainer::iterator insert_it)
{
  auto insert_pos = insert_it->pos();
  
  // if(!inBounds(myRect,insert_pos)) return false;
//  ·---·---·
//  | 0 | 1 |
//  ·---*---·
//  | 2 | 3 |
//  ·---·---·
  QuadRect currRect = myRect;
  Leaf<T>* currLeaf = master;  
  for(unsigned depth=0;depth<=maxDepth;++depth)
  {
    switch(currLeaf->type)
    {
      case Leaf<T>::ELEMENT:{ 
          // ELEMENT LEAF : insert or subdivide
          // if not full : insert
          if(depth ==maxDepth || !currLeaf->element.isFull())                    
          {
            currLeaf->element.push(insert_it);
            return {&currLeaf->element.element_ids, insert_it};
          }
        
          // if full : subdivide
          subdivide(currLeaf,currRect);
          int quarter = getQuater(insert_pos, currRect);                       // Get quarter of the main inserted item
          currLeaf = currLeaf->quad.leafs[quarter];                             // set the new currLeaf to traverse
          currRect.sub(quarter);                                                // subdivide rect            
      }break;
      case Leaf<T>::QUAD: {// QUAD ON LEAVES : traverse down(getQuarter and next leaf)
        int quarter = getQuater(insert_pos,currRect);
        currLeaf = currLeaf->quad.leafs[quarter];                               // 
        currRect.sub(quarter);                                                  // get new subdivided size of next leaf
        
      }break;
      case Leaf<T>::EMPTY:{                                                        // if EMPTY
        currLeaf->switchType(Leaf<T>::ELEMENT);                                    // change to ELEMENT
        currLeaf->element.push(insert_it);                                      // insert
        return {&(currLeaf->element.element_ids), {insert_it}}; 
      }
    }
  }
  return {nullptr, {}};
}


template<typename T>
void LeafTree<T>::traverse(Rectangle& queryRect, std::function<void(Item&)>& func)
{
  
}

template<typename T>
void LeafTree<T>::queryLeaf
(const Rectangle queryRect, const std::function<void(Item&)>& func, const Leaf<T>* leaf, const QuadRect currRect)
{  
  DrawRectangleLinesEx({currRect.center.x-currRect.halfSize, currRect.center.y-currRect.halfSize, currRect.halfSize*2, currRect.halfSize*2}, 1, PURPLE);
  // std::cout << "Rect:" << std::endl;
  if(leaf->type==Leaf<T>::EMPTY) return;
  // if not insersects
  // std::cout << "NON-EMPTY" << std::endl;
  if(currRect.center.x+currRect.halfSize<queryRect.x ||
     currRect.center.y+currRect.halfSize<queryRect.y ||
     currRect.center.x-currRect.halfSize>queryRect.x + queryRect.width ||
     currRect.center.y-currRect.halfSize>queryRect.y + queryRect.height)
    return;

  if(leaf->type==Leaf<T>::QUAD)
  {
    for(int i=0;i<4;i++)// for each Quad sub-leaf
    {
      queryLeaf(queryRect, func, leaf->quad.leafs[i], currRect.get_sub(i));
    }
  }
  else if(leaf->type==Leaf<T>::ELEMENT)
  {
    // std::cout << "ELEMENT" << std::endl;
    // for(size_t i=0;i<(leaf->element.size());i++)
    for(auto&& item : leaf->element.element_ids)
    {
      // Item item = leaf->element.element_ids[i];
      func(*item);
      if(item->moved)
      {
        reInsert(item);
      }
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
  // std::cout<<"master node is of type: "<<(master->type)<< std::endl;
  
  queryLeaf(rect,func, master, myRect);
}

template<typename T>
void LeafTree<T>::cleanup()
{
  if(master->type!=Leaf<T>::QUAD) return;

  std::forward_list<Leaf<T>*> toProcess;
  toProcess.push_front(master);

  while(std::distance(toProcess.begin(),toProcess.end())>0)
  {
    auto&& leaf = toProcess.front();toProcess.pop_front();
    int empty = 0;
    for(auto&& child : leaf->quad.leafs)
    {
      if(child->type==Leaf<T>::ELEMENT && child->element.isEmpty())
      {
        ++empty; 
        child->switchType(Leaf<T>::EMPTY);
      }
      else if(child->type==Leaf<T>::QUAD)
      {
        toProcess.push_front(child);
      }
    }

    // if QUAD was empty
    if(empty==4)
    {
      // for(auto&& child: leaf->quad.leafs) delete child;
      leaf->switchType(Leaf<T>::EMPTY);
      
    }

  }
  
}
