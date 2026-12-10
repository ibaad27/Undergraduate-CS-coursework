/***************************************************
mystack.cpp

	Assignment8A

created by syed mohammed ibaad ul haq
***************************************************/

#include "mystack.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <cstddef>

using namespace std; 

/*
constructor that initializes an empy mystack object
initializes stack size to 0 and stack top pointer to nullptr
*/
mystack::mystack()
{
	stk_size = 0;
	stk_top = nullptr;
}
	

/*
copy consturctor that initializes a new mystack object with
	same values as another mystack object.
copies the stack size and creates a new linked list with 
	same value in same order

@param x - the mystack object to copy from.
*/
mystack::mystack(const mystack& x)
{
	stk_size = x.stk_size;

	if (stk_size == 0)
{
stk_top = nullptr;
}
else {	
	stk_top = new node(x.stk_top->value);
	node* current = stk_top;
	node* x_current = x.stk_top->next;

	while (x_current != nullptr){ 
		current->next = new node(x_current->value);
		current = current-> next;
		x_current = x_current->next;

		}
	}
} 
	
/*
destructor that clears all nodes in the linked list 
	and resets stack size to 0
*/
mystack::~mystack()
{
	clear();
}
	


/*
overloaded copy assignment operator that assigns one mystack object to another
copies the state of the data members from one mystack object to another

@param x - The mystack object to assign from
@return A reference to the modified mystack object
*/

mystack& mystack::operator=(const mystack& x)
{
  
if (this != &x) 
{
        clear();
        stk_size = x.stk_size;

        node* last = nullptr;
        node* ptr = x.stk_top;

        while (ptr != nullptr) {
            node* new_node = new node(ptr->value);

            if (last == nullptr) 
			{
                stk_top = new_node;
            }
            else {
                last->next = new_node;
            }

            last = new_node;
            ptr = ptr->next;
        }
    }
    return *this;
}

/*
returns the size of the stack

@return The current size of the stack
*/

size_t mystack::size() const
{
	return stk_size;
}

/*
checks if the stack is empty

@return true if the stack size is 0, false otherwise
*/

bool mystack::empty() const
{
	return (stk_size == 0); 
}
/*
clears the stack by deleting all nodes in the linked list 
	and setting the stack size to 0
*/
void mystack::clear()
{
	while(!empty()){
	pop();
	}
}

/*
returns the value stored in the top node of the stack

@return A constant reference to the value in the top node
*/
const int& mystack::top() const
{
    return stk_top->value;
}
	
/*
pushes an integer value onto the top of the 
	stack and increments the stack size

@param value - The integer value to push onto the stack
*/
void mystack::push(int value)
{
    node* new_node = new node(value, stk_top);
    stk_top = new_node;
    stk_size++;
}
/*
pops the top item off the stack, deletes the corresponding node,
	 and decrements the stack size
*/
void mystack::pop()
{
if (!empty())
    {
        node* delete_node = stk_top;
        stk_top = stk_top->next;
        delete delete_node;
        stk_size--;
    }
}
	

/*
friend function to output the stack's elements 
	separated by a comma and a space

@param os - The output stream to write to
@param obj - The mystack object to print
@return The output stream for cascading
*/
ostream& operator<<(std::ostream& os, const mystack& obj)
{
    mystack::node* current = obj.stk_top;

    while (current != nullptr){
        os << current->value;

if (current->next != nullptr)
        {
            os << ", ";
        }
        current = current->next; 
    }
    return os;
}

