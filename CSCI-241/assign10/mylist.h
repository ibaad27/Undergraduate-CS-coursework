/***********************************************
mylist.h

		Assignment 10
		
created by Syed Mohammed Ibaad Ul Haq
************************************************/

#ifndef MYLIST_H
#define MYLIST_H

#include <iostream>
#include <stdexcept>

template <class T>
struct node
{
    T value;
    node<T>* prev;
    node<T>* next;

    //constructor
    node(const T& val, node<T>* p = nullptr, node<T>* n = nullptr) : value(val), prev(p), next(n) {}
};

template <class T>
class mylist
{
private:
    node<T>* front_node;
    node<T>* back_node;
    size_t list_size;

public:
    //default constructor
    mylist() : front_node(nullptr), back_node(nullptr), list_size(0) {}

    //destructor
~mylist()
{
    clear();
}

    //copy constructor
    mylist(const mylist<T>& x)
    {
    front_node = nullptr;
    back_node = nullptr;
      list_size = 0;

        //traverse list in x and use push_back to add each value to new list
    node<T>* temp = x.front_node;
        while (temp != nullptr)
    {
        push_back(temp->value);
        temp = temp->next;
    }
}

    //copy assignment operator
    mylist<T>& operator=(const mylist<T>& x)
    {
        
        if (this != &x)
        {
            
            clear();

            //traverse list in x and use push_back to add each value to current list
            node<T>* temp = x.front_node;
            while (temp != nullptr)
            {
                push_back(temp->value);
                temp = temp->next;
            }
        }
        return *this;
    }

    //clear the list
    void clear()
    {
        while (!empty())
        {
            pop_back();
        }
    }

    //return the size of the list
    size_t size() const
    {
        return list_size;
    }

    //check if the list is empty
    bool empty() const
    {
        return list_size == 0;
    }

    //return the value of the front node, read
    const T& front() const
    {
        if (empty())
            throw std::underflow_error("underflow exception on call to front()");
        return front_node->value;
    }

    //return the value of the front node, write
    T& front()
{
        if (empty())
            throw std::underflow_error("underflow exception on call to front()");
        return front_node->value;
    }

    //return the value of the back node, read
    const T& back() const
{
        if (empty())
            throw std::underflow_error("underflow exception on call to back()");
        return back_node->value;
    }

    //return the value of the back node, write
    T& back()
{
        if (empty())
            throw std::underflow_error("underflow exception on call to back()");
        return back_node->value;
    }

    //insert an item at front of the list
    void push_front(const T& value)
{
        node<T>* new_node = new node<T>(value, nullptr, front_node);
        if (empty())
    {
            front_node = new_node;
            back_node = new_node;
        }
        else
    {
            front_node->prev = new_node;
            front_node = new_node;
        }
        list_size++;
    }

    //insert an item at back of the list
    void push_back(const T& value)
{
        node<T>* new_node = new node<T>(value, back_node, nullptr);
        if (empty())
    {
            front_node = new_node;
            back_node = new_node;
        }
        else
        {
            back_node->next = new_node;
            back_node = new_node;
        }
        list_size++;
    }

    //remove the item at front of the list
    void pop_front()
    {
        if (empty())
            throw std::underflow_error("underflow exception on call to pop_front()");

        node<T>* temp = front_node;
        front_node = front_node->next;
        delete temp;

        if (front_node == nullptr)
    {
            
            back_node = nullptr;
        }
        else
    {
    front_node->prev = nullptr;
        }

        list_size--;
    }

    //remove the item at back of the list
    void pop_back()
    {
        if (empty())
            throw std::underflow_error("underflow exception on call to pop_back()");

        node<T>* temp = back_node;
        back_node = back_node->prev;
        delete temp;

        if (back_node == nullptr)
    {
            
            front_node = nullptr;
        }
        else
        {
            back_node->next = nullptr;
        }

        list_size--;
    }

    //equality operator
    bool operator==(const mylist<T>& rhs) const
    {
        if (size() != rhs.size())
            return false;

        node<T>* temp1 = front_node;
        node<T>* temp2 = rhs.front_node;

        while (temp1 != nullptr)
        {
            if (temp1->value != temp2->value)
                return false;

            temp1 = temp1->next;
            temp2 = temp2->next;
        }

        return true;
    }

    //less than operator
    bool operator<(const mylist<T>& rhs) const
    {
        node<T>* temp1 = front_node;
        node<T>* temp2 = rhs.front_node;

        while (temp1 != nullptr && temp2 != nullptr)
        {
            if (temp1->value < temp2->value)
                return true;
            else if (temp1->value > temp2->value)
                return false;

            temp1 = temp1->next;
            temp2 = temp2->next;
        }

        
        return (temp1 == nullptr && temp2 != nullptr);
    }

    //stream insertion operator
    template <class U>
    friend std::ostream& operator<<(std::ostream& os, const mylist<U>& obj);
    
};


template <class U>
     std::ostream& operator<<(std::ostream& os, const mylist<U>& obj)
    {
        node<U>* temp = obj.front_node;
        while (temp != nullptr)
        {
            os << temp->value << " ";
            temp = temp->next;
        }
        return os;
    }

#endif

