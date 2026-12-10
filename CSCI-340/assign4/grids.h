/**************************************************************
Syed Mohammed Ibaad Ul Haq

Section 2
 
  implementation of a resizable 2D grid class that supports 
  accessing and modifying elements through row-major order.
 ***************************************************************/

#ifndef NIU_CSCI_340_GRIDS_IMPL_H
#define NIU_CSCI_340_GRIDS_IMPL_H
#include <iostream>
#include <fstream>
#include "grids.decl.h"

////////////////////////////////////////////////////////////////////////////////
//
// grid_row_major method implementations
//
////////////////////////////////////////////////////////////////////////////////


// checks if x,y coordinates are within grid bounds
template <typename T, typename RA_CONTAINER>
bool grid_row_major<T,RA_CONTAINER>::boundscheckxy(int x, int y) const 
{
  
  if(x >= _width || x < 0 || y >= _height || y < 0)
  {
    return false;
  }

  return true;
}

// checks if row,col coordinates are within grid bounds
template <typename T, typename RA_CONTAINER>
bool grid_row_major<T,RA_CONTAINER>::boundscheckrc(int row, int col) const 
{
  
  if(row >= _width || row < 0 || col >= _height || col < 0)
  {
    return false;
  }

  return true;
}
// checks if the grid is empty
template <typename T, typename RA_CONTAINER>
bool grid_row_major<T,RA_CONTAINER>::empty() const 
{
  
  if(data.empty())
  {
    return true;
  }
  return false;
}
// clears the grid, sets height and width to 0
template <typename T, typename RA_CONTAINER>
void grid_row_major<T,RA_CONTAINER>::clear() 
{
  
  if(!data.empty())
  { 
    data.clear();
    _height = 0;
    _width = 0;
  }

  return;
}
// returns a reference to the element at x,y
template <typename T, typename RA_CONTAINER>
T & grid_row_major<T,RA_CONTAINER>::atxy(int x, int y) 
{
  
  if (boundscheckxy(x, y) == false)
	{
		throw std::out_of_range("out of range on call to atxy()");
	}

	return data[y * _width + x];
}
// returns a const reference to the element at x,y
template <typename T, typename RA_CONTAINER>
const T & grid_row_major<T,RA_CONTAINER>::atxy(int x, int y) const 
{
	return data[y * _width + x];
}
// returns a reference to the element at row,col
template <typename T, typename RA_CONTAINER>
T & grid_row_major<T,RA_CONTAINER>::atrc(int row, int col) 
{
	return data[row * _width + col];
}
// returns a const reference to the element at row,col
template <typename T, typename RA_CONTAINER>
const T & grid_row_major<T,RA_CONTAINER>::atrc(int row, int col) const 
{
	return data[row * _width + col];
}
// returns the width of the grid
template <typename T, typename RA_CONTAINER>
int grid_row_major<T,RA_CONTAINER>::width() const 
{
  return _width;
}
// returns the height of the grid
template <typename T, typename RA_CONTAINER>
int grid_row_major<T,RA_CONTAINER>::height() const 
{
  
  return _height;
}
// assigns the contents of one grid to another
template <typename T, typename RA_CONTAINER>
template <typename OTHER_CONTAINER>
grid_row_major <T, RA_CONTAINER> & grid_row_major<T, RA_CONTAINER>::operator = (const grid_row_major<T, OTHER_CONTAINER> & source)
{
  
  this->data(source.begin(), source.end());
  resize(source._width, source._height);

  return *this;
}
// returns an iterator to the beginning of a row
template <typename T, typename RA_CONTAINER>
auto grid_row_major<T,RA_CONTAINER>::rowbegin(int row) 
{
  
  return &data[row * _width];
}
// returns an iterator to the end of a row
template <typename T, typename RA_CONTAINER>
auto grid_row_major<T,RA_CONTAINER>::rowend(int row) 
{
  
  return &data[(row * _width) + (_width)];
}
// returns a const iterator to the beginning of a row
template <typename T, typename RA_CONTAINER>
auto grid_row_major<T,RA_CONTAINER>::rowbegin(int row) const 
{
  
  return &data[row * _width];
}
// returns a const iterator to the end of a row
template <typename T, typename RA_CONTAINER>
auto grid_row_major<T,RA_CONTAINER>::rowend(int row) const 
{
  
  return &data[(row * _width) + (_width)];
}
// creates an iterator that moves through a column
template <typename T, typename RA_CONTAINER>
auto grid_row_major<T,RA_CONTAINER>::colbegin(int col) 
{
  
  col_iterator<typename RA_CONTAINER::iterator> it ((data.begin() + col), _width);

  return it;
}
// creates an iterator to the end of a column
template <typename T, typename RA_CONTAINER>
auto grid_row_major<T,RA_CONTAINER>::colend(int col) 
{
  
  col_iterator<typename RA_CONTAINER::iterator> it ((data.begin()+col + (_height) * _width), _width);
  return it;
}
// resizes the grid to new dimensions
template <typename T, typename RA_CONTAINER>
void grid_row_major<T, RA_CONTAINER>::resize(int new_width, int new_height) 
{
  
    clear();
	_width = new_width;
	_height = new_height;

	data.resize(new_width * new_height);
}
// loads the grid from a file (not implemented)
template <typename T, typename RA_CONTAINER>
bool grid_row_major<T,RA_CONTAINER>::load_from_file(const std::string & filename) 
{
  
  return false; 
}

////////////////////////////////////////////////////////////////////////////////
//
// Matrix Multiplication Implementation
//
////////////////////////////////////////////////////////////////////////////////



// performs matrix multiplication (not implemented correctly)
template <typename GRID1, typename GRID2, typename GRID3>
bool matrix_multiply(GRID1 lhs, GRID2 rhs, GRID3 & result) {
//    
//    if (lhs.width() != rhs.height()) {
//        return false; 
//    }
//
//  
//    result.resize(rhs.width(), lhs.height());
//
//    
//    for (int i = 0; i < lhs.height(); ++i) {
//        for (int j = 0; j < rhs.width(); ++j) {
//            for (int k = 0; k < lhs.width(); ++k) {
//                result.atrc(i, j) += lhs.atrc(i, k) * rhs.atrc(k, j);
//            }
//        }
//    }

    return true; 
}
// increments the column iterator
template <typename ITERATOR>
auto & col_iterator<ITERATOR>::operator ++ () 
{
  std::advance(pos, width);
  return *this;
}
// post-increments the column iterator
template <typename ITERATOR>
auto col_iterator<ITERATOR>::operator ++ (int) 
{
  auto temp = *this;
  std::advance(pos, width);
  return temp;
}
 // adds an offset to the column iterator
template <typename ITERATOR>
col_iterator <ITERATOR> col_iterator<ITERATOR>::operator + (int n) const
{
  
  return col_iterator(pos + n * width, width);
}
// accesses an element at an offset
template <typename ITERATOR>
auto & col_iterator <ITERATOR>::operator [] (int n) 
{
  return pos[n * width];
}
// accesses a const element at an offset
template <typename ITERATOR>
const auto & col_iterator <ITERATOR>::operator [] (int n) const 
{
  
  return pos[n * width];
}
// dereferences the column iterator
template <typename ITERATOR>
auto & col_iterator<ITERATOR>::operator * () 
{
  
  return *pos;
}
// dereferences the const column iterator
template <typename ITERATOR>
const auto & col_iterator<ITERATOR>::operator * () const 
{
  return *pos;
}
// compares two column iterators for equality
template <typename ITERATOR>
bool col_iterator <ITERATOR>::operator == (const col_iterator <ITERATOR> &other) 
{
  return pos == other.pos;
}

#endif

