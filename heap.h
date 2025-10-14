#ifndef HEAP_H
#define HEAP_H
#include <functional>
#include <stdexcept>
#include <vector>

template <typename T, typename PComparator = std::less<T> >
class Heap
{
public:
  /**
   * @brief Construct a new Heap object
   * 
   * @param m ary-ness of heap tree (default to 2)
   * @param c binary predicate function/functor that takes two items
   *          as an argument and returns a bool if the first argument has
   *          priority over the second.
   */
  Heap(int m=2, PComparator c = PComparator());

  /**
  * @brief Destroy the Heap object
  * 
  */
  ~Heap();

  /**
   * @brief Push an item to the heap
   * 
   * @param item item to heap
   */
  void push(const T& item);

  /**
   * @brief Returns the top (priority) item
   * 
   * @return T const& top priority item
   * @throw std::underflow_error if the heap is empty
   */
  T const & top() const;

  /**
   * @brief Remove the top priority item
   * 
   * @throw std::underflow_error if the heap is empty
   */
  void pop();

  /// returns true if the heap is empty

  /**
   * @brief Returns true if the heap is empty
   * 
   */
  bool empty() const;

    /**
   * @brief Returns size of the heap
   * 
   */
  size_t size() const;

private:
  /// Add whatever helper functions and data members you need below

  std::vector<T> itemlist;
  int m;
  PComparator c;

};

// Add implementation of member functions here
template <typename T, typename PComparator>
Heap<T, PComparator>::Heap(int m, PComparator c) {
  this->m = m;
  this->c = c;
}


// We will start top() for you to handle the case of 
// calling top on an empty heap
template <typename T, typename PComparator>
T const & Heap<T,PComparator>::top() const
{
  // Here we use exceptions to handle the case of trying
  // to access the top element of an empty heap
  if(empty()){
    // ================================
    // throw the appropriate exception
    // ================================
    throw std::underflow_error("Empty Heap");
  }
  // If we get here we know the heap has at least 1 item
  // Add code to return the top element
  return itemlist[0];

}


// We will start pop() for you to handle the case of 
// calling pop on an empty heap
template <typename T, typename PComparator>
void Heap<T,PComparator>::pop()
{
  if(empty()){
    // ================================
    // throw the appropriate exception
    // ================================
    throw std::underflow_error("Empty Heap");
  }
  // remove the top element and then restructure - move last element to the top and trickle down
  // continue comparing with children until satisfied
  

  // swap first and last element, then remove last element (popped top)
  std::swap(itemlist[0], itemlist[itemlist.size()-1]);
  itemlist.pop_back();

  if (itemlist.empty() == true) {
    return;
  }

  size_t currnode = 0;
  while (currnode <= itemlist.size() -1) {
    
    // making first child index and checking if exists
    size_t firstchild = m * currnode + 1;
    if (firstchild > itemlist.size() - 1) {
      break;
    }

    // "best child" means the child parent should swap with out of all possible children
    // now we now the firstchild is valid, so replace bestchild with item
    size_t bestchild = firstchild;

    // looping through the rest of the children

    for (int i = 1; i < m; i++) {
      size_t nextchild = firstchild + i;
      // check if this next possible child is valid
      if(nextchild <= itemlist.size() -1) {
        if (c(itemlist[nextchild], itemlist[bestchild])) {
          bestchild = nextchild;
        }
      }
    }
    if (c(itemlist[bestchild], itemlist[currnode]) == true) {
      std::swap(itemlist[currnode], itemlist[bestchild]);
      currnode = bestchild;
    } else {
      // stop trickling down
      break;
    }
  }
}

template <typename T, typename PComparator>
void Heap<T,PComparator>::push(const T& item) {
  // add to end of heap
  itemlist.push_back(item);
  int currnode = itemlist.size() - 1;

  while (currnode != 0) {
    // find parent - reverse formula for child which is i = m*parent + 1

    // parent = (i-1) / m
    int parentnode = (currnode - 1) / m;

    if (c(itemlist[currnode], itemlist[parentnode]) == true) {
      std::swap(itemlist[currnode], itemlist[parentnode]);
      currnode = parentnode;
    } else {
      // no need to trickle back up anymore
      break;
    }
  }
}

template <typename T, typename PComparator>
bool Heap<T,PComparator>::empty() const {
  return (itemlist.size() == 0);
}

template <typename T, typename PComparator>
size_t Heap<T,PComparator>::size() const {
  return itemlist.size();
}

template <typename T, typename PComparator>
Heap<T,PComparator>::~Heap() {

}



#endif

