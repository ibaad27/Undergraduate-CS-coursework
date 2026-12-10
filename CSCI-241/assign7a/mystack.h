#ifndef MYSTACK_H
#define MYSTACK_H

#include <iostream>
#include <cstddef>


class mystack {
public: //constructors
	mystack();
	mystack(const mystack& x);
	//destructor
	~mystack();

//copy assignment operator
mystack& operator=(const mystack& x);

//member functions
size_t capacity()const;
size_t size() const;
bool empty() const;
void clear();
void reserve(size_t n);
const char& top() const;
void push(char value);
void pop();

//friend function
friend std::ostream& operator<<(std::ostream& os, const mystack& obj);

//private members
private:
	char* stack_array;
	size_t stack_capacity;
	size_t stack_size;
};

#endif

