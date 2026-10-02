// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava
#include <stdio.h>
#include <stdlib.h>

// Function to estimate the value of Pi using the series expansion
double pi(int n);

// Main function to handle command line arguments and call the pi function
int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Error: Invalid number of arguments.\n");
        return EXIT_FAILURE;
    }
    char extra;
    int n;
    // Validate the input argument to check if it is a non-negative integer
    if (sscanf(argv[1], "%d%c", &n, &extra) != 1 || n < 0) {
        fprintf(stderr, "Error: Argument must be a non-negative integer.\n");
        return EXIT_FAILURE;
    }
    printf("Our estimate of Pi is %.20f\n", pi(n));
    return EXIT_SUCCESS;
}

double pi(int n) {
    double total = 3.0;
    double sign = 1.0;
    for (int i = 1; i <= n; i++) {
        double d_i = (double)i;
        // Calculate the term of the series and add it to the total
        total += sign * (4.0 / (2.0 * d_i * (2.0 * d_i + 1.0) *
            (2.0 * d_i + 2.0)));
        sign = -sign;
    }
    return total;
}
