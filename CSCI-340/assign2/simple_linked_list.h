#ifndef NIUCSCI340_LIST_H
#define NIUCSCI340_LIST_H

#include "simple_linked_list.decl.h"

#include <iostream>
#include <algorithm>
#include <iterator>


template <typename T>
template <typename ITERATOR> // constructor copying the contents of another container
simple_linked_list <T>::simple_linked_list(ITERATOR beg, ITERATOR end) : head(nullptr), tail(nullptr), n_elements(0) {
    for (ITERATOR it = beg; it != end; ++it) 
	{
        push_back(*it);
    }
}

template <typename T>
bool simple_linked_list<T>::empty() const {
  	return head == nullptr;
}

template <typename T>
simple_linked_iterator <T> simple_linked_list<T>::begin() {
  return simple_linked_iterator<T>(head);
}

template <typename T>
simple_linked_iterator <T> simple_linked_list<T>::end() {
  return simple_linked_iterator<T>(nullptr);
}

template <typename T>
T & simple_linked_list<T>::front() {
  return head->data;
}
    
template <typename T>
T & simple_linked_list<T>::back() {
  return tail->data;
}

template <typename T>
void simple_linked_list<T>::pop_back() {
  if (head == tail) 
  {
        delete head;
        head = tail = nullptr;
    } else {
        linked_node<T>* pos = head;
        while (pos->next != tail) 
		{
            pos = pos->next;
        }
        delete tail;
        tail = pos;
        tail->next = nullptr;
    }
    n_elements--;
}

template <typename T>
void simple_linked_list<T>::push_back(const T & x) {
  linked_node<T>* new_node = new linked_node<T>(x);
    if (tail != nullptr) 
	{
        tail->next = new_node;
    } else {
        head = new_node;
    }
    tail = new_node;
    n_elements++;
}

template <typename T>
simple_linked_list<T>::~simple_linked_list() {
  clear();
}

template <class T>
size_t simple_linked_list<T>::size() const {
  return n_elements;
}

template <typename T>
void simple_linked_list<T>::clear() {
  linked_node<T>* pos = head;
    while (pos != nullptr) 
	{
        linked_node<T>* next = pos->next;
        delete pos;
        pos = next;
    }
    head = tail = nullptr;
    n_elements = 0;
}

// IMPLEMENTATIONS FOR ITERATOR

template <typename T>
bool simple_linked_iterator<T>::operator == (const simple_linked_iterator <T> & other) const {
  return pos == other.pos;
}

template <typename T>
simple_linked_iterator <T> & simple_linked_iterator <T>::operator ++ () { // preincrement
  	pos = pos->next;
  return *this;
}
  
template <typename T>
simple_linked_iterator <T> simple_linked_iterator<T>::operator ++ (int) { // postincrement
  	simple_linked_iterator temp = *this;
  ++(*this);
  return temp;
}
    
template <typename T>
T & simple_linked_iterator<T>::operator * () { // dereference operator
  return pos->data;
}

#endif

