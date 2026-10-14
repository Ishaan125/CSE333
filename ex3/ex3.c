// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "Point3d.h"

// Main function to show the usage of the Point3d functions
int main(void) {
  // Allocate a new Point3d
  Point3d* point = Point3d_Allocate(1, 2, 3);
  if (point == NULL) {
    fprintf(stderr, "Failed to allocate Point3d\n");
    return EXIT_FAILURE;
  }
  assert(point->x == 1 && point->y == 2 && point->z == 3);

  // Scale the point
  Point3d_Scale(point, 2);
  assert(point->x == 2 && point->y == 4 && point->z == 6);

  // Get the origin
  Point3d origin = Point3d_GetOrigin();
  assert(origin.x == 0 && origin.y == 0 && origin.z == 0);

  // Test scaling a NULL pointer (shouldn't crash)
  Point3d_Scale(NULL, 5);

  // Free the allocated memory
  free(point);

  printf("All tests passed!\n");
  return EXIT_SUCCESS;
}
