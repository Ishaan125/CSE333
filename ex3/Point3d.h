// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#ifndef POINT3D_H_
#define POINT3D_H_

#include <stdint.h>

// Point3d struct definition with 32-bit integer coordinates
typedef struct point3d_struct {
  int32_t x;
  int32_t y;
  int32_t z;
} Point3d;

// Allocates memory for a Point3d and initializes its coords
// Returns a pointer to the allocated Point3d or NULL if it fails
Point3d* Point3d_Allocate(int32_t x, int32_t y, int32_t z);

// Scales the given Point3d by the specified scale factor
// If point is NULL, does nothing.
void Point3d_Scale(Point3d* point, int32_t scale_factor);

// Returns a Point3d representing the origin: (0, 0, 0)
Point3d Point3d_GetOrigin(void);

#endif  // POINT3D_H_
