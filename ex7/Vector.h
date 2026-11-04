// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#ifndef VECTOR_H_
#define VECTOR_H_

#include <iosfwd>

// A 3-dimensional vector with float components (x, y, z).
// This class supports basic vector operations such as addition, subtraction,
// and dot product.
namespace vector333 {
class Vector {
 public:
    // Default constructor: initializes vector to (0.0, 0.0, 0.0).
    Vector();

    // Constructor with initial float magnitudes for x, y, and z.
    Vector(float x, float y, float z);

    // Copy constructor.
    Vector(const Vector& copy);

    // Destructor.
    ~Vector();

    // Assignment operator: u = v.
    Vector& operator=(const Vector& v);

    // Updating assignment operators: u += v and u -= v.
    Vector& operator+=(const Vector& v);
    Vector& operator-=(const Vector& v);

    // +, -, and * operators: u + v, u - v, and u * v or u * scalar(k).
    Vector operator+(const Vector& v2) const;
    Vector operator-(const Vector& v2) const;
    float operator*(const Vector& v2) const;
    Vector operator*(float k) const;

    // << operator: write Vector v to stream s as (a,b,c).
    friend std::ostream& operator<<(std::ostream& os, const Vector& v);

 private:
    // Magnitudes for x, y, and z.
    float* points_;
};

Vector operator*(float k, const Vector& v);
}  // namespace vector333

#endif  // VECTOR_H_
