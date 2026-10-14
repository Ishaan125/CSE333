// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <stdint.h>
#include "Point3d.h"

Point3d* Point3d_Allocate(int32_t x, int32_t y, int32_t z);

void Point3d_Scale(Point3d* point, int32_t scale_factor);

Point3d Point3d_GetOrigin();