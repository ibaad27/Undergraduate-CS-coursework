/*****************************************************************************
Syed Mohammed Ibaad Ul Haq

Section: 2


this header file contains implementations of various functions related to heaps, 
including heap traversal, heap construction, insertion, extraction, and sorting.

********************************************************************************/

#ifndef NIU_CSCI340_HEAP_H
#define NIU_CSCI340_HEAP_H

#include <algorithm>
#include <stdexcept>

// function to get the index of the left child of a node in the heap
inline constexpr size_t heap_left(size_t node) { 
  return 2 * node + 1;
}

// function to get the index of the right child of a node in the heap
inline constexpr size_t heap_right(size_t node) { 
  return 2 * node + 2;
}

// function to get the index of the parent of a node in the heap
inline constexpr size_t heap_parent(size_t node) {
  if(node == 0)
    return 0;
  return (node - 1) / 2;
}

// pre-order traversal of a heap
template <typename ArrayLike, typename FN>
void heap_preorder(ArrayLike heapdata, size_t heapnodes, size_t node, FN fn) {
  if (node >= heapnodes)
    return;
  
  fn(heapdata[node]); 
  	
	  size_t left = heap_left(node);
  size_t right = heap_right(node);
  if (left < heapnodes)
    heap_preorder(heapdata, heapnodes, left, fn); // recursively traverse left subtree
  if (right < heapnodes)
    heap_preorder(heapdata, heapnodes, right, fn); // recursively traverse right subtree
}

// in-order traversal of a heap
template <typename ArrayLike, typename FN>
void heap_inorder(ArrayLike heapdata, size_t heapnodes, size_t node, FN fn) {
  if (node >= heapnodes)
    return;
  
  size_t left = heap_left(node);
  if (left < heapnodes)
    heap_inorder(heapdata, heapnodes, left, fn); 
  
  fn(heapdata[node]); 
  size_t right = heap_right(node);
  if (right < heapnodes)
    heap_inorder(heapdata, heapnodes, right, fn);
}

// post-order traversal of a heap
template <typename ArrayLike, typename FN>
void heap_postorder(ArrayLike heapdata, size_t heapnodes, size_t node, FN fn) {
  if (node >= heapnodes)
    return;
  size_t left = heap_left(node);
  if (left < heapnodes)
    heap_postorder(heapdata, heapnodes, left, fn); 
  size_t right = heap_right(node);
  if (right < heapnodes)
    heap_postorder(heapdata, heapnodes, right, fn); 
  fn(heapdata[node]); // process current node
}

// level-order traversal of a heap
template <typename ArrayLike, typename FN>
void heap_levelorder(ArrayLike & heapdata, size_t heapnodes, FN fn) {
  for (size_t node = 0; node < heapnodes; ++node)
    fn(heapdata[node]); 
}

// check if the given array represents a valid heap
template <typename ArrayLike, typename COMPARISON>
bool is_heap(const ArrayLike & heapdata, size_t nodes, COMPARISON compare) { 
  for (size_t i = 0; i < nodes; ++i)
  {
    size_t left = heap_left(i);
    	size_t right = heap_right(i);

    if (left < nodes && !compare(heapdata[i], heapdata[left]))
      return false; // check left child
    if (right < nodes && !compare(heapdata[i], heapdata[right]))
      return false; // check right child
  }

  return true;
}

// bubble up operation to maintain heap property after insertion
template <typename Iterator, typename Comparison>
size_t heap_bubble_up(Iterator begin, size_t nodes, size_t start, Comparison compare) {
  size_t total_swap = 0;
  size_t new_index = start;
  while (new_index > 0)
  {
    size_t par_index = heap_parent(new_index);
    if (compare(*(begin + par_index), *(begin + new_index)))
      break; // check if heap property is satisfied
    std::swap(*(begin + new_index), *(begin + par_index)); // swap with parent
    total_swap++;
    new_index = par_index;
  }
  return total_swap;
}

// bubble down operation to maintain heap property after extraction
template <typename RAIterator, typename COMPARE>
size_t heap_bubble_down(RAIterator begin, size_t nodes, size_t start, COMPARE compare) {
    size_t total_swap = 0;
    size_t new_index = start;

    while (new_index < nodes)
    {
      size_t left = heap_left(new_index), right = heap_right(new_index);
      size_t swap_index = new_index;

      if (left < nodes && !compare(*(begin + new_index), *(begin + left)))
        swap_index = left;
      if (right < nodes && !compare(*(begin + swap_index), *(begin + right)))
        swap_index = right;
      if (swap_index == new_index)
        break;

      std::swap(*(begin + new_index), *(begin + swap_index));
      total_swap++;

      new_index = swap_index;
    }
    return total_swap;
}

// insert an element into the heap
template <typename T, typename CONTAINER, typename COMPARISON>
void heap_insert(CONTAINER & heapdata, size_t &nodes, T key, COMPARISON compare) {
  if (nodes >= heapdata.size())
    heapdata.resize(nodes + 1);

  heapdata[nodes] = key; // insert the new element at the last position
  nodes++;

  heap_bubble_up(heapdata.begin(), nodes, nodes - 1, compare); // restore heap property
}

// extract the root element from the heap
template <typename CONTAINER, typename COMPARISON>
auto heap_extract(CONTAINER &heapdata, size_t &nodes, COMPARISON compare) {
    if (nodes == 0)
      std::cout << "error: no nodes are there in the heap.";

    auto root_val = heapdata[0];

    heapdata[0] = heapdata[nodes - 1]; // replace root with the last element
    nodes--;

    if (nodes > 0)
      heap_bubble_down(heapdata.begin(), nodes, 0, compare); // restore heap property

    return root_val;
}

// heapify a range of elements in place using bottom-up approach
template <typename RAIterator, typename COMPARE>
size_t heapify_in_place_up(RAIterator begin, RAIterator end, COMPARE compare) {
  size_t total_swap = 0;
  size_t nodes = std::distance(begin, end);
  for (size_t i = 1; i < nodes; ++i)
    total_swap += heap_bubble_up(begin, nodes, i, compare); 
  return total_swap;
}

// heapify a range of elements in place using top-down approach
template <typename RAIterator, typename COMPARE>
size_t heapify_in_place_down(RAIterator begin, RAIterator end, COMPARE compare) {
  size_t total_swap = 0;
  size_t nodes = std::distance(begin, end);
  if(nodes == 0)
    return total_swap;
  for (size_t i = (nodes - 2) / 2; ; --i)
  {
    total_swap += heap_bubble_down(begin, nodes, i, compare); 
    if (i == 0) 
    break;
  }
  return total_swap;
}

// sort elements using heap sort algorithm
template <typename RAIterator, typename COMPARE>
void heap_sort(RAIterator begin, RAIterator end, COMPARE compare) {
  size_t nodes = std::distance(begin, end);
  heapify_in_place_down(begin, end, compare); // heapify the array
  while (nodes > 0)
  {
    std::swap(*begin, *(begin + nodes - 1)); // swap root with last element
    nodes--;
    heap_bubble_down(begin, nodes, 0, compare); // restore heap property
  }
}

#endif /* NIU_CSCI340_HEAP_H */

