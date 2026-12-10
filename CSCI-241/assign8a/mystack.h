/**************************************************
mystack.h

	Assignment8A

created by syed mohammed ibaad ul haq
**************************************************/

#ifndef MYSTACK_H
#define MYSTACK_H

#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <cstddef>

using namespace std;

class mystack
{
private:
	struct node
	{
	int value;
	node* next;

	node(int value, node* next = nullptr)
	{
	this->value = value;
	this->next = next;

	}
};

node* stk_top;
size_t stk_size;

public:	//constructors
	mystack(); //default
	mystack(const mystack& x); //copy constructor
	~mystack(); //destructor

	mystack& operator=(const mystack& x); //copy assignment operator

//member functions
	size_t size() const;
	bool empty() const;
	void clear();
	const int& top() const;
	void push(int value);
	void pop();

//friend function
friend ostream& operator<<(ostream& os, const mystack& obj);

};


#endif

