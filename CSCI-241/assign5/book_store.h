/***************************************
book_store.h

	Assignment 5

created by Syed Mohammed Ibaad Ul Haq
***************************************/



#ifndef BOOK_STORE_H
#define BOOK_STORE_H

#include "book.h"
#include <string>

using namespace std;

class book_store {
public:
    //constructor
    book_store(); //default constructor

    //member functions
    void read_books(const string& filename);
    void process_orders(const string& filename);
    void print() const;

private:
    Book books[30];
    int num_books;

    //private member functions
    void sort_books();
    int binarySearch(const string& isbn) const;
};

#endif
