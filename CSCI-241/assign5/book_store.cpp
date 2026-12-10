/********************************************
book_store.cpp

	Assignment 5

created by Syed Mohammed Ibaad Ul Haq
********************************************/

#include "book_store.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <algorithm>

book_store::book_store() : num_books(0) {
    
}

void book_store::sort_books() {
    // using sort to sort the books according to their ISBN numbers
    for (int i = 0; i < num_books - 1; i++) {
        for (int j = 0; j < num_books - i - 1; j++) {
            if (books[j].get_isbn() > books[j + 1].get_isbn()) {
                //swap books if they are out of order
                Book temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;
            }
        }
    }
}

//performing binary search to find index of a book given its ISBN
int book_store::binarySearch(const string& isbn) const {
  int left = 0;
  int right = num_books - 1;

    while (left <= right) {
      int mid = left + (right - left) / 2;
      if (books[mid].get_isbn() == isbn) {
            return mid;
    } else if (books[mid].get_isbn() < isbn) {
            left = mid + 1;
       } else {
            right = mid - 1;
        }
    }
    return -1; // ISBN not found
}

//read the data of a book from a file and store the book_store's books array
void book_store::read_books(const string& filename) {
    ifstream file(filename);
  if (!file.is_open()) {
       cerr << "Error opening file: " << filename << endl;
       exit(1);
    }

    while (!file.eof() && num_books < 30) {
        string isbn, title;
        double price;
        int quantity;
//create a Book object
        getline(file, isbn, ':');
        if (isbn.empty()) {
            break; // EOF reached
        }
        getline(file, title, ':');
        file >> price;
        file.ignore(1, ':');
        file >> quantity;
        file.ignore(1, '\n');
//add Book ocject to the books array and icrement
        books[num_books] = Book(isbn, title, price, quantity);
        num_books++;
    }

    file.close();
    sort_books();
}

//process order transactions
void book_store::process_orders(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error opening file: " << filename << endl;
        exit(1);
    }

    cout << "Order Listing" << endl << endl;
    while (!file.eof()) {
        int orderNumber, orderQuantity;
        string isbn;
        file >> orderNumber >> isbn >> orderQuantity;

//find index of book with specified ISBN
        int index = binarySearch(isbn);
        if (index != -1) {

//calculate order total when book is found
            int shipped = books[index].fulfill_order(orderQuantity);
            double orderTotal = shipped * books[index].get_price();

            cout << "Order #" << orderNumber << ": ISBN " << isbn << ", " << shipped << " of " << orderQuantity << " shipped, order total $" << orderTotal << endl;
        } else {
            cout << "Order #" << orderNumber << ": error - ISBN " << isbn << " does not exist" << endl;
        }
    }

    file.close();
}

void book_store::print() const {
    cout << "Book Inventory Listing" << endl << endl;
    cout << left << setw(14) << "ISBN" << left << setw(44) << "Title" << right << setw(5) << "Price " << right << setw(7) << setfill(' ') <<  " Qty." << endl << endl;

    for (int i = 0; i < num_books; i++) {
        books[i].print();
    }
}
