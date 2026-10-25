// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include "Vector.h"

#include <cassert>
#include <iostream>
#include <cstdlib>

// Increments the values stored in the Vector by 1.0.
// Must accept by value to test pass-by-value semantics.
static void Increment(Vector v);

// Accepts a Vector reference and a void* pointer, returning true if
// the memory address of the Vector matches the pointer.
static bool VerifyAddress(const Vector& v, void* addr);

// Tests the Vector class.
int main() {
  Vector v1(1.0f, 2.0f, 3.0f);
  Vector v2(4.0f, 5.0f, 6.0f);
  v2 += v1;
  assert(v2.get_x() == 5.0f);
  assert(v2.get_y() == 7.0f);
  assert(v2.get_z() == 9.0f);
  v2 -= v1;
  assert(v2.get_x() == 4.0f);
  assert(v2.get_y() == 5.0f);
  assert(v2.get_z() == 6.0f);
  float dot_product = v1 * v2;
  assert(dot_product == 32.0f);  // 1*4 + 2*5 + 3*6 = 32
  Vector v3;
  v1 = v3;
  assert(v1.get_x() == 0.0f);
  assert(v1.get_y() == 0.0f);
  assert(v1.get_z() == 0.0f);
  Vector v4(v2);
  assert(v4.get_x() == 4.0f);
  assert(v4.get_y() == 5.0f);
  assert(v4.get_z() == 6.0f);

  Increment(v4);
  if (v4.get_x() == 4.0f && v4.get_y() == 5.0f && v4.get_z() == 6.0f) {
    std::cout << "Vector: pass-by-value" << std::endl;
  } else {
    std::cout << "Vector: pass-by-reference" << std::endl;
  }

  if (VerifyAddress(v4, static_cast<void*>(&v4))) {
    std::cout << "Ref: same address" << std::endl;
  } else {
    std::cout << "Ref: different address" << std::endl;
  }

  return EXIT_SUCCESS;
}

static void Increment(Vector v) {
  Vector ones(1.0f, 1.0f, 1.0f);
  v += ones;
}

static bool VerifyAddress(const Vector& v, void* addr) {
  return static_cast<const void*>(&v) == addr;
}
