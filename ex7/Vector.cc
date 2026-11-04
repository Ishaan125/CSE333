// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include "Vector.h"
#include <ostream>

namespace vector333 {
Vector::Vector() : Vector(0.0f, 0.0f, 0.0f) {}

Vector::Vector(float x, float y, float z) : points_(new float[3]) {
  points_[0] = x;
  points_[1] = y;
  points_[2] = z;
}

Vector::Vector(const Vector& copy)
    : Vector(copy.points_[0], copy.points_[1], copy.points_[2]) {}

Vector::~Vector() {
  delete[] points_;
}

Vector& Vector::operator=(const Vector& v) {
  if (this != &v) {
    points_[0] = v.points_[0];
    points_[1] = v.points_[1];
    points_[2] = v.points_[2];
  }
  return *this;
}

Vector& Vector::operator+=(const Vector& v) {
  points_[0] += v.points_[0];
  points_[1] += v.points_[1];
  points_[2] += v.points_[2];
  return *this;
}

Vector& Vector::operator-=(const Vector& v) {
  points_[0] -= v.points_[0];
  points_[1] -= v.points_[1];
  points_[2] -= v.points_[2];
  return *this;
}

Vector Vector::operator+(const Vector& v2) const {
  return Vector(points_[0] + v2.points_[0], points_[1] + v2.points_[1],
                points_[2] + v2.points_[2]);
}

Vector Vector::operator-(const Vector& v2) const {
  return Vector(points_[0] - v2.points_[0], points_[1] - v2.points_[1],
                points_[2] - v2.points_[2]);
}

float Vector::operator*(const Vector& v2) const {
  return (points_[0] * v2.points_[0]) + (points_[1] * v2.points_[1]) +
          (points_[2] * v2.points_[2]);
}

Vector Vector::operator*(float k) const {
  return Vector(points_[0] * k, points_[1] * k, points_[2] * k);
}

Vector operator*(float k, const Vector& v) {
  return v * k;  // Reuse the member operator*
}

std::ostream& operator<<(std::ostream& os, const Vector& v) {
  os << "(" << v.points_[0] << "," << v.points_[1] << "," << v.points_[2]
      << ")";
  return os;
}
}  // namespace vector333
