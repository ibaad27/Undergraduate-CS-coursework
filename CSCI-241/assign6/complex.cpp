/***********************************************
compelx.cpp

		Assignment 6

created by Syed Mohammed Ibaad Ul Haq
***********************************************/

#include "complex.h"

//constructor
complex::complex(double real, double imaginary) : real(real), imaginary(imaginary){}

//member functions

std::tuple<double, double> complex::get_complex() const {
	return std::make_tuple(real, imaginary);
}

void complex::set_complex(double new_real, double new_imaginary) {
	real = new_real;
	imaginary = new_imaginary;
}

void complex::set_real(double new_real) {
	real = new_real;
}

double complex::get_real() const {
	return real;
}

void complex::set_imaginary(double new_imaginary) {
	imaginary = new_imaginary;
}

double complex::get_imaginary() const {
	return imaginary;
}

//operators

complex complex::operator+(const complex& other) const {
	double new_real = real + other.real;
	double new_imaginary = imaginary + other.imaginary;
	return complex(new_real, new_imaginary);
}

complex complex::operator*(const complex& other) const {
    double new_real = (real * other.real) - (imaginary * other.imaginary);
    double new_imaginary = (real * other.imaginary) + (imaginary * other.real);
    return complex(new_real, new_imaginary);
}

bool complex::operator==(const complex& other) const {
    return (real == other.real) && (imaginary == other.imaginary);
}

//friend functions
std::ostream& operator<<(std::ostream& os, const complex& c) {
    os << "(" << c.real << ", " << c.imaginary << ")";
    return os;
}

std::istream& operator>>(std::istream& is, complex& c) {
    char ch; //temporarily store parentheses and commas
    is >> ch; //read left parenthesis
    is >> c.real; //read real part
    is >> ch; //read comma
    is >> c.imaginary; //read imaginary part
    is >> ch; //read right parenthesis
    return is;
}

