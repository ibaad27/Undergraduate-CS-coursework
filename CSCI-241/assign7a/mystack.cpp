#include "mystack.h"
#include <iostream>
#include <cstring>


mystack::mystack() : stack_array(nullptr), stack_capacity(0),stack_size(0) {}

mystack::mystack(const mystack& x) : stack_capacity(x.stack_capacity), stack_size(x.stack_size) {
    if (stack_capacity > 0) {
        stack_array = new char[stack_capacity];
        std::memcpy(stack_array, x.stack_array, stack_size * sizeof(char));
    } else {
        stack_array = nullptr;
    }
}

mystack::~mystack() {
    delete[] stack_array;
}

mystack& mystack::operator=(const mystack& x) {
    if (this == &x) {
        return *this;
    }

    delete[] stack_array;
    stack_capacity = x.stack_capacity;
    stack_size = x.stack_size;

    if (stack_capacity > 0) {
        stack_array = new char[stack_capacity];
        std::memcpy(stack_array, x.stack_array, stack_size * sizeof(char));
    } else {
        stack_array = nullptr;
    }

    return *this;
}

size_t mystack::capacity() const {
    return stack_capacity;
}

size_t mystack::size() const {
    return stack_size;
}

bool mystack::empty() const {
    return stack_size == 0;
}

void mystack::clear() {
    stack_size = 0;
}

void mystack::reserve(size_t n) {
    if (n <= stack_capacity) {
        return;
    }

    char* new_stack_array = new char[n];
    if (stack_array) {
        std::memcpy(new_stack_array, stack_array, stack_size * sizeof(char));
        delete[] stack_array;
    }
    stack_array = new_stack_array;
    stack_capacity = n;
}


const char& mystack::top() const {
    return stack_array[stack_size - 1];
}

void mystack::push(char value) {
    if (stack_size == stack_capacity) {
        if (stack_capacity == 0) {
            reserve(1);
        } else {
            reserve(stack_capacity * 2);
        }
    }

    stack_array[stack_size] = value;
    stack_size++;
}

void mystack::pop() {
    if (stack_size > 0) {
        stack_size--;
    }
} 

std::ostream& operator<<(std::ostream& os, const mystack& obj)

 {
    for (size_t i = 0; i < obj.stack_size; ++i) {
        os << obj.stack_array[i];
        if (i < obj.stack_size - 1) {
            os << ", ";
        }
    }
    return os;
}
