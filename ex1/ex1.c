// Ishaan Srivastava
// netid: ishaan03
// Copyright 2026, Ishaan Srivastava
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// Function to calculate base raised to the power of exp
double power(double base, int exp) {
    double result = 1.0;
    for (int i = 0; i < exp; i++) {
        result *= base;
    }
    return result;
}

// Function to estimate the value of Pi using the series expansion
double pi(int n) {
    double total = 3.0;
    for (int i = 1; i <= n; i++) {
        total += power(-1.0, i + 1) * (4.0 / (2 * i * (2 * i + 1) *
            (2 * i + 2)));
    }
    return total;
}

// Main function to handle command line arguments and call the pi function
int main(int argc, char* argv[]) {
    if (argc != 2 || !isdigit(argv[1][0])) {
        printf("Error: Argument must be a positive integer.\n");
        return 1;
    }
    int n = atoi(argv[1]);
    printf("Our estimate of Pi is %.20f\n", pi(n));
    return 0;
}
