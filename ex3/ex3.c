// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include <stdio.h>
#include <stdlib.h>
#include "Point3d.h"

// Main function to demonstrate the usage of Point3d functions
int main(int argc, char* argv[]) {
    // Allocate a new Point3d
    Point3d* point = Point3d_Allocate(1, 2, 3);
    if (point == NULL) {
        fprintf(stderr, "Failed to allocate Point3d\n");
        return 1;
    }

    // Scale the point
    Point3d_Scale(point, 2);

    // Get the origin
    Point3d origin = Point3d_GetOrigin();

    // Print the results
    printf("Point: (%d, %d, %d)\n", point->x, point->y, point->z);
    printf("Origin: (%d, %d, %d)\n", origin.x, origin.y, origin.z);

    // Free the allocated memory
    free(point);

    return 0;
}
