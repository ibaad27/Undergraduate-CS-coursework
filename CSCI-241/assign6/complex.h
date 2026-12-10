/************************************************
complex.h

		Assignment 6

created by Syed Mohammed Ibaad Ul Haq
************************************************/
#ifndef COMPELX_H
#define COMPLEX_H

#include <iostream>
#include <tuple>

class complex {
private:
	double real;
	double imaginary;

public:		//constructor
	complex(double real = 0, double imaginary = 0);

		//member functions
	std::tuple<double, double> get_complex() const;
	void set_complex(double real, double imaginary);
	void set_real(double real);
	double get_real() const;
	void set_imaginary(double imaginary);
	double get_imaginary() const;

//operators
	complex operator+(const complex& other) const;
	complex operator*(const complex& other) const;
	bool operator==(const complex& other) const;


//friend functions
friend std::ostream& operator<<(std::ostream& os, const complex& c);
friend std::istream& operator>>(std::istream& is, complex& c);
};

#endif 
