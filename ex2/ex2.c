// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <stdint.h>

void PrintBytes(void* mem_addr, int num_bytes);

void CopyAndSort(uint8_t original[], uint8_t sorted[], int length);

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
  printf("The %d bytes starting at %p are: ", num_bytes, &mem_addr);
  uint8_t* byte_ptr = (uint8_t*)mem_addr;
  for (int i = 0; i < num_bytes - 1; i++) {
    printf("%02" PRIx8 " ", byte_ptr[i]);
  }
  printf("%02" PRIx8 "\n", byte_ptr[num_bytes - 1]);
}

void CopyAndSort(uint8_t original[], uint8_t sorted[], int length) {
  PrintBytes(original, sizeof(original));
  int maxIdxSorted = 0;
  sorted[0] = original[0];

  for (int i = 1; i < length; i++) {
    if (original[i] > sorted[maxIdxSorted]) {
      sorted[maxIdxSorted + 1] = original[i];
    }
    for (int i = 0; i < length; i++) {
      uint8_t val = original[i];
      int j = i - 1;

      while (j >= 0 && sorted[j] > val) {
        sorted[j + 1] = sorted[j];
        j--;
      }
      sorted[j + 1] = val;
    }
  }
}
