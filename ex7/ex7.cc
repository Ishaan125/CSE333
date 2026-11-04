// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include "Vector.h"

#include <cassert>
#include <iostream>
#include <cstdlib>

using vector333::Vector;

static const Vector kInitialV1(1.0f, 2.0f, 3.0f);
static const Vector kInitialV2(4.0f, 5.0f, 6.0f);
static const Vector kXAxis(1.0f, 0.0f, 0.0f);
static const Vector kYAxis(0.0f, 1.0f, 0.0f);
static const Vector kZAxis(0.0f, 0.0f, 1.0f);
static const Vector kOnes(1.0f, 1.0f, 1.0f);
static const float kZero = 0.0f;
static const float kExpectedDotProduct = 32.0f;
static const float kDouble = 2.0f;
static const float kTriple = 3.0f;

// Increments the values stored in the Vector by 1.0.
// Must accept by value to test pass-by-value semantics.
static void Increment(Vector v);

// Accepts a Vector reference and a void* pointer, returning true if
// the memory address of the Vector matches the pointer.
static bool VerifyAddress(const Vector& v, const void* addr);

// Tests the Vector class.
int main() {
  Vector v1(kInitialV1);
  Vector v2(kInitialV2);
  v2 += v1;
  assert(v2 * kXAxis == kInitialV2 * kXAxis + kInitialV1 * kXAxis);
  assert(v2 * kYAxis == kInitialV2 * kYAxis + kInitialV1 * kYAxis);
  assert(v2 * kZAxis == kInitialV2 * kZAxis + kInitialV1 * kZAxis);
  v2 -= v1;
  assert(v2 * kXAxis == kInitialV2 * kXAxis);
  assert(v2 * kYAxis == kInitialV2 * kYAxis);
  assert(v2 * kZAxis == kInitialV2 * kZAxis);
  float dot_product = v1 * v2;
  assert(dot_product == kExpectedDotProduct);
  Vector v3;
  v1 = v3;
  assert(v1 * v1 == kZero);
  Vector v4(v2);

  Increment(v4);
  assert(v4 * kXAxis == kInitialV2 * kXAxis);
  assert(v4 * kYAxis == kInitialV2 * kYAxis);
  assert(v4 * kZAxis == kInitialV2 * kZAxis);
  std::cout << "Vector: pass-by-value" << std::endl;

  if (VerifyAddress(v4, static_cast<const void*>(&v4))) {
    std::cout << "Ref: same address" << std::endl;
  } else {
    std::cout << "Ref: different address" << std::endl;
  }

  // Testing stream operator, scalar multiplication (v * k and k * v)
  std::cout << "v2 = " << v2 << std::endl;
  Vector v5 = v2 * kDouble;
  Vector v6 = kTriple * v2;
  Vector v7 = v1 + v2;
  std::cout << "v2 * 2.0 = " << v5 << std::endl;
  std::cout << "3.0 * v2 = " << v6 << std::endl;
  std::cout << "v1 + v2 = " << v7 << std::endl;

  return EXIT_SUCCESS;
}

static void Increment(Vector v) {
  v += kOnes;
}

static bool VerifyAddress(const Vector& v, const void* addr) {
  return static_cast<const void*>(&v) == addr;
}
