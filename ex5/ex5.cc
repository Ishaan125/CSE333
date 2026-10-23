// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include <iostream>
#include <string>
#include <cstdlib>

// Function to factorize a positive integer and return its factors as a string
std::string factorize(int num);

// Main function to prompt user for input and display the factors
// Invalid input is handled by checking if the input is a positive integer
int main() {
  int num;
  std::cout << "Which positive integer would you like me to factorize? ";
  if (!(std::cin >> num) || num <= 0) {
    std::cerr << "Error: Please enter a positive integer." << std::endl;
    return EXIT_FAILURE;
  }
  std::cout << factorize(num) << std::endl;
  return EXIT_SUCCESS;
}

std::string factorize(int num) {
  std::string result = "1";
  for (int i = 2; i <= num; i++) {
    if (num % i == 0) {
      result += " " + std::to_string(i);
    }
  }
  return result;
}
