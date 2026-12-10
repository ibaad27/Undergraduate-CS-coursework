/********************************************************************************
Syed Mohammed Ibaad Ul Haq

Section: 2

this header file contains the implementation of a priority queue using a heap data structure.

*********************************************************************************/

#ifndef NIU_CSCI340_HEAP_PQ_H
#define NIU_CSCI340_HEAP_PQ_H

#include "heap_priority_queue.decl.h"
#include "heap.h"

template <class T, class CONTAINER, class COMPARE>
template <class ITERATOR>
heap_priority_queue<T,CONTAINER,COMPARE>::heap_priority_queue(ITERATOR begin, ITERATOR end) {
  data.assign(begin, end); // assign elements from iterator range to the container
  nodes = data.size(); // set the number of nodes
  heapify_in_place_down(data.begin(), data.end(), compare); // heapify the data
}


template <class T, class CONTAINER, class COMPARE>
T & heap_priority_queue<T,CONTAINER,COMPARE>::top() {
  return data.front(); // return a reference to the top element
}


template <class T, class CONTAINER, class COMPARE>
bool heap_priority_queue<T,CONTAINER,COMPARE>::empty() const {
  return data.empty(); // check if the queue is empty
}


template <class T, class CONTAINER, class COMPARE>
size_t heap_priority_queue<T,CONTAINER,COMPARE>::size() const {
  return nodes; // return the number of nodes
}

template <class T, class CONTAINER, class COMPARE>
void heap_priority_queue<T,CONTAINER,COMPARE>::push(const T & x) {
  data.push_back(x); // add the element to the end
  nodes++; // increment the number of nodes
  heap_bubble_up(data.begin(), nodes, nodes - 1, compare); // bubble up to maintain heap property
}


template <class T, class CONTAINER, class COMPARE>
void heap_priority_queue<T,CONTAINER,COMPARE>::pop() {
  std::swap(data.front(), data.back()); // swap the first and last elements
  data.pop_back(); // remove the last element
  nodes--; // decrement the number of nodes
  if (!empty())
    heap_bubble_down(data.begin(), nodes, 0, compare); // bubble down to maintain heap property
}

template <class T, class CONTAINER, class COMPARE>
void heap_priority_queue<T,CONTAINER,COMPARE>::dump_data(std::ostream &ost) const {
  ost << "[ ";
  for(size_t i = 0; i < nodes; ++i) {
    ost << data[i] << " "; }
  ost << "]"; }


#endif /* NIU_CSCI340_HEAP_PQ_H */


