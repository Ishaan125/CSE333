// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <stdint.h>

// Prints num_bytes bytes starting at a given memory address
// in hexadecimal format.
void PrintBytes(void* mem_addr, int num_bytes);

// Copies the contents of the original array into the sorted array
// and sorts it in ascending order using the insertion sort algorithm.
void CopyAndSort(uint8_t original[], uint8_t sorted[], int length);

// Calls PrintBytes and CopyAndSort to demonstrate their functionality
// on various data types and arrays.
int main(int argc, char* argv[]) {
  int32_t int_val = 1;
  float   float_val = 1.0f;
  uint8_t arr_unsorted[] = {3, 2, 0, 8, 17, 6, 10, 7, 8, 1, 12};
  uint8_t arr_sorted[]   = {0, 0, 0, 0,  0, 0,  0, 0, 0, 0,  0};

  PrintBytes(&int_val, sizeof(int_val));
  PrintBytes(&float_val, sizeof(float_val));
  PrintBytes(arr_unsorted, sizeof(arr_unsorted));
  CopyAndSort(arr_unsorted, arr_sorted, sizeof(arr_unsorted));
  PrintBytes(arr_sorted, sizeof(arr_sorted));

  return EXIT_SUCCESS;
}

void PrintBytes(void* mem_addr, int num_bytes) {
  printf("The %d bytes starting at %p are:", num_bytes, mem_addr);
  uint8_t* byte_ptr = (uint8_t*)mem_addr;  // Single byte pointer
  for (int i = 0; i < num_bytes; i++) {
    printf(" %02" PRIx8, byte_ptr[i]);
  }
  printf("\n");
}

void CopyAndSort(uint8_t original[], uint8_t sorted[], int length) {
  PrintBytes(original, sizeof(original));

  // Insertion sort algorithm to sort the array in ascending order
  for (int i = 0; i < length; i++) {
    uint8_t val = original[i];
    int j = i - 1;

    // Move elements of the sorted section, that are greater than val,
    // to one position ahead
    while (j >= 0 && sorted[j] > val) {
      sorted[j + 1] = sorted[j];
      j--;
    }
    sorted[j + 1] = val;
  }
}
