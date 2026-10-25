// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#ifndef VECTOR_H_
#define VECTOR_H_

// A 3-dimensional vector with float components (x, y, z).
// This class supports basic vector operations such as addition, subtraction,
// and dot product. It also provides methods to access the components.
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

  // Getters for vector components.
  float get_x() const;
  float get_y() const;
  float get_z() const;

  // Assignment operator: u = v.
  Vector& operator=(const Vector& v);

  // Updating assignment operators: u += v and u -= v.
  Vector& operator+=(const Vector& v);
  Vector& operator-=(const Vector& v);

  // Dot product operator: computes v1 * v2 -> a*d + b*e + c*f.
  float operator*(const Vector& v2) const;

 private:
  // Magnitudes for x, y, and z.
  float x_, y_, z_;
};

#endif  // VECTOR_H_
