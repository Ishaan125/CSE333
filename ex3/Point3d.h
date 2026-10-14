// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include <stdint.h>

// Point3d structure definition
typedef struct Pointer3d {
    int32_t x;
    int32_t y;
    int32_t z;
} Point3d;

// Function to allocate memory for a Point3d and initialize its coordinates
Point3d* Point3d_Allocate(int32_t x, int32_t y, int32_t z);

// Function to scale a Point3d by a given scale factor
void Point3d_Scale(Point3d* point, int32_t scale_factor);

// Function to get the origin point (0, 0, 0)
Point3d Point3d_GetOrigin();
