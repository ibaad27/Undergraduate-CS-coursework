#include "vector3.h"
#include <iostream>

vector3::vector3(double x, double y, double z) : x(x), y(y), z(z) {}

std::ostream& operator<<(std::ostream& os, const vector3& obj) {
	os << "(" << obj.x << ", " << obj.y << ", " << obj.z << ")";
	return os;
}

vector3 vector3::operator+(const vector3& other) const {
    return vector3(x + other.x, y + other.y, z + other.z);
}

vector3 vector3::operator-(const vector3& other) const {
    return vector3(x - other.x, y - other.y, z - other.z);
}

double vector3::operator*(const vector3& other) const {
 return x * other.x + y * other.y + z * other.z;
}

vector3 vector3::operator*(double scalar) const {
 return vector3(x * scalar, y * scalar, z * scalar);
}

double vector3::operator[](size_t pos) const {
    if (pos == 0) return x;
    else if (pos == 1) return y;
    else if (pos == 2) return z;
   
    return 0;
}

double& vector3::operator[](size_t pos) {
    if (pos == 0) return x;
    else if (pos == 1) return y;
    else if (pos == 2) return z;
    return x;
}

bool vector3::operator==(const vector3& other) const {
    return (x == other.x) && (y == other.y) && (z == other.z);
}

vector3 operator*(double scalar, const vector3& vec) {
    return vector3(scalar * vec.x, scalar * vec.y, scalar * vec.z);
}
