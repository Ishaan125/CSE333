// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

// #include <stdio.h>
#include <stdlib.h>

void PrintBytes(void* mem_addr, int num_bytes);

void CopyAndSort(u_int8_t original[], u_int8_t sorted[], int length);

int main(int argc, char* argv[]) {
  int32_t int_val = 1;
  float float_val = 1.0f;
  u_int8_t arr_unsorted[] = {3, 2, 0, 8, 17, 6, 10, 7, 8, 1, 12};
  u_int8_t arr_sorted[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

  PrintBytes(&int_val, sizeof(int_val));
  PrintBytes(&float_val, sizeof(float_val));
  PrintBytes(arr_unsorted, 44);
  CopyAndSort(arr_unsorted, arr_sorted, 44);
  PrintBytes(arr_sorted, 44);

  return EXIT_SUCCESS;
}

void PrintBytes(void* mem_addr, int num_bytes) {
  printf("The %d bytes starting at %s are: ", num_bytes, &mem_addr);
  for (int byte = &mem_addr; byte < &mem_addr + num_bytes; byte++) {
    printf(*(&byte));
  }
}

void CopyAndSort(u_int8_t original[], u_int8_t sorted[], int length) {
  PrintBytes(original, length);
    
}