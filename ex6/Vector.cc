// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include "Vector.h"

Vector::Vector() : x_(0.0f), y_(0.0f), z_(0.0f) {}

Vector::Vector(float x, float y, float z) : x_(x), y_(y), z_(z) {}

Vector::Vector(const Vector& copy) : x_(copy.x_), y_(copy.y_), z_(copy.z_) {}

Vector::~Vector() {}

float Vector::get_x() const { return x_; }

float Vector::get_y() const { return y_; }

float Vector::get_z() const { return z_; }

Vector& Vector::operator=(const Vector& v) {
  x_ = v.x_;
  y_ = v.y_;
  z_ = v.z_;
  return *this;
}

Vector& Vector::operator+=(const Vector& v) {
  x_ += v.x_;
  y_ += v.y_;
  z_ += v.z_;
  return *this;
}

Vector& Vector::operator-=(const Vector& v) {
  x_ -= v.x_;
  y_ -= v.y_;
  z_ -= v.z_;
  return *this;
}

float Vector::operator*(const Vector& v2) const {
  return (x_ * v2.x_) + (y_ * v2.y_) + (z_ * v2.z_);
}
