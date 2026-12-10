/*********************************
book.h

	Assignment 5

created by Syed Mohammed Ibaad Ul Haq
*********************************/

#ifndef BOOK_H
#define BOOK_H

#include <string>

using namespace std;


class Book {
public:
    //constructors
    Book(); //default constructor
    Book(const string& isbn, const string& title, double price, int quantity);

    //accessors
    string get_isbn() const;
    double get_price() const;

    //member functions
    int fulfill_order(int orderQuantity);
    void print() const;

private:
    string isbn;
    string title;
    double price;
    int quantityInStock;
};

#endif

