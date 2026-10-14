// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include <stdlib.h>
#include <stdint.h>
#include "Point3d.h"

Point3d* Point3d_Allocate(int32_t x, int32_t y, int32_t z) {
  Point3d* point = malloc(sizeof(Point3d));
  if (point != NULL) {
    point->x = x;
    point->y = y;
    point->z = z;
  }
  return point;
}

void Point3d_Scale(Point3d* point, int32_t scale_factor) {
  if (point != NULL) {
    point->x *= scale_factor;
    point->y *= scale_factor;
    point->z *= scale_factor;
  }
}

Point3d Point3d_GetOrigin(void) {
  Point3d origin = {0, 0, 0};
  return origin;
}
