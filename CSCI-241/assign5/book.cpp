/***********************************
book.cpp

	Assignment 5

created by Syed Mohammed Ibaad Ul Haq
***********************************/

#include "book.h"
#include <iostream>
#include <iomanip>

//default constructor
Book::Book() : isbn("None"), title("None"), price(0.0), quantityInStock(0) {}

//alternate constructor
Book::Book(const string& isbn, const string& title, double price, int quantity)
    : isbn(isbn), title(title), price(price), quantityInStock(quantity) {}

//accessors
string Book::get_isbn() const {
    return isbn;
}

double Book::get_price() const {
    return price;
}

//member functions
int Book::fulfill_order(int orderQuantity) {
    if (orderQuantity < 0) {
        return 0;
    } else if (orderQuantity <= quantityInStock) {
        quantityInStock -= orderQuantity;
        return orderQuantity;
    } else {
        int shipped = quantityInStock;
        quantityInStock = 0;
        return shipped;
    }
}

void Book::print() const {
    cout << left << setw(14) << isbn;
    cout << left << setw(44) << title;
    cout << right << fixed << setprecision(2) << setw(5) << price;
    cout << right << setw(6) << quantityInStock << endl;
}
