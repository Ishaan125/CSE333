// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <string>

// Helper function to read a value of type T from an input stream
// Returns true if the read was successful, false otherwise
template <typename T>
bool ReadValue(std::ifstream& in, T* const output);

// Reads a file and counts occurrences of each word,
// printing the results to stdout. Usage: ./ex8 <input_file>
int main(int argc, char* argv[]) {
  if (argc != 2) {
    std::cerr << "Usage: " << argv[0] << " <input_file>" << std::endl;
    return EXIT_FAILURE;
  }

  std::ifstream file(argv[1]);
  if (!file.is_open()) {
    std::cerr << "Error: Could not open file " << argv[1] << std::endl;
    return EXIT_FAILURE;
  }

  // Use a map to count occurrences of each word
  std::map<std::string, int> word_count;
  std::string word;
  while (ReadValue(file, &word)) {
    word_count[word]++;
  }

  if (!file.eof()) {
    std::cerr << "Error: Failed before reaching EOF." << std::endl;
    file.close();
    return EXIT_FAILURE;
  }

  // Print the word counts
  for (const auto& pair : word_count) {
    std::cout << pair.first << " " << pair.second << std::endl;
  }

  file.close();
  return EXIT_SUCCESS;
}

template <typename T>
bool ReadValue(std::ifstream& in, T* const output) {
  if (in >> *output) {
    return true;
  } else {
    return false;
  }
}
