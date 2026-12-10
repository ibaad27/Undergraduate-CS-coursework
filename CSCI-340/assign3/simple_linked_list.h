/************************************************************
Syed Mohammed Ibaad Ul Haq

Section 2


 implementation of a simple linked list container with support for iterators, 
  designed to function similarly to STL containers
***************************************************************/

#ifndef NIUCSCI340_LIST_H
#define NIUCSCI340_LIST_H

#include "simple_linked_list.decl.h"

#include <iostream>
#include <string>
#include <iomanip>
#include <list>
#include <cmath> 
#include <vector>
#include <cstdlib> 


//constructor that initializes list with elements from the iterator range
template <typename T>
template <typename ITERATOR>
simple_linked_list <T>::simple_linked_list(ITERATOR beg, ITERATOR end) {

   
    clear();

    for (auto IT = beg; IT != end; IT++)
    {
        
        push_back(*IT);
    }
}

// checks if the list is empty
template <typename T>
bool simple_linked_list<T>::empty() const {
    
    if (n_elements == 0) { return true; }
    else { return false; }
}

// returns an iterator to the beginning of the list
template <typename T>
simple_linked_iterator <T> simple_linked_list<T>::begin() {
    
    return simple_linked_iterator <T>(head);
}

// returns an iterator to the end of the list
template <typename T>
simple_linked_iterator <T> simple_linked_list<T>::end() {
    
    return simple_linked_iterator <T>(nullptr);

}

// provides access to the first element
template <typename T>
T& simple_linked_list<T>::front() {
    return head->data;
}

// provides access to the last element
template <typename T>
T& simple_linked_list<T>::back() {

    return tail->data;
}

// removes the last element from the list
template <typename T>
void simple_linked_list<T>::pop_back() {
    
    if (n_elements == 0) { return; }

    else if (n_elements == 1)
    {
        delete[] head;
        head = nullptr;
        tail = nullptr;

    }
    else
    {
        
        linked_node<T>* p = head;

        while (p->next != tail)
        {
            p = p->next;
        }
        linked_node<T>* temp = tail;

        p->next = nullptr;
        tail = p;
        delete[] temp;
        n_elements--;

    }
}

// adds a new element to the end of the list
template <typename T>
void simple_linked_list<T>::push_back(const T& x) {
    
    linked_node<T>* temp = new linked_node <T>(x, nullptr);

    
    if (head == nullptr)
    {
        head = temp;
        tail = temp;
        n_elements = 1;
    }
    
    else
    {
        tail->next = temp;
        tail = tail->next;
        n_elements += 1;
    }
}

// destructor that clears the list
template <typename T>
simple_linked_list<T>::~simple_linked_list() {
   
    clear();
}
// returns the number of elements in the list
template <class T>
size_t simple_linked_list<T>::size() const {
    return n_elements;
}
// removes all elements from the list
template <typename T>
void simple_linked_list<T>::clear() {
    linked_node<T>* p = head;
    linked_node<T>* temp = nullptr;

    while (p != nullptr)
    {
        
        temp = p;
        p = p->next;
        delete[] temp;
        n_elements--;
    }
    tail = nullptr;
}

// IMPLEMENTATIONS FOR ITERATOR


// compares the position of two iterators for equality
template <typename T>
bool simple_linked_iterator<T>::operator == (const simple_linked_iterator <T>& other) const {
   
    return (this->pos == other.pos);
}
// increments the iterator to the next element
template <typename T>
simple_linked_iterator <T>& simple_linked_iterator <T>::operator ++ () { // preincrement
    
    this->pos = this->pos->next;
    return *this;
}
// increments the iterator to the next element
template <typename T>
simple_linked_iterator <T> simple_linked_iterator<T>::operator ++ (int) { // postincrement
    
    simple_linked_iterator<T> temp(*this);
    this->operator++();
    return temp;
}

// dereferences the iterator to access the value it points to
template <typename T>
T& simple_linked_iterator<T>::operator * () { // dereference operator
    
    return (this->pos->data);
}

#endif
