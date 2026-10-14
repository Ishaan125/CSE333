// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include <stdlib.h>
#include <stdint.h>
#include "Point3d.h"

// Function to allocate memory for a Point3d and initialize its coordinates
Point3d* Point3d_Allocate(int32_t x, int32_t y, int32_t z) {
    Point3d* point = (Point3d*)malloc(sizeof(Point3d));
    if (point != NULL) {
        point->x = x;
        point->y = y;
        point->z = z;
    }
    return point;
}

// Function to scale a Point3d by a given scale factor
void Point3d_Scale(Point3d* point, int32_t scale_factor) {
    if (point != NULL) {
        point->x *= scale_factor;
        point->y *= scale_factor;
        point->z *= scale_factor;
    }
}

// Function to get the origin point (0, 0, 0)
Point3d Point3d_GetOrigin() {
    return *Point3d_Allocate(0, 0, 0);
}
