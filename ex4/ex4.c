// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include "ro_file.h"

#include <stdio.h>    // for snprintf
#include <stdlib.h>   // for EXIT_SUCCESS, NULL
#include <string.h>   // for strrchr, strcmp, strlen
#include <stdbool.h>  // for bool
#include <dirent.h>

static const int BUF_SIZE = 512;

/*** HELPER FUNCTION DECLARATIONS ******************************************/

// Returns whether or not a filename ends in ".txt".
bool IsTxtFile(char* filename);

// Concatenate the directory and file names into a full path. The caller is
// responsible for freeing the allocated string. Exits if an error occurs.
char* Concatenate(char* dirname, char* filename);


/*
 * This program:
 * - Accepts a directory name as a command-line argument.
 * - Scans through the directory looking for all files whose names end with
 *   the four characters ".txt".
 * - For every such file found, write the contents of those files to stdout
 *   without adding any additional characters or formatting.
 *   Eventually reading the files with ro_file module.
 */
int main(int argc, char* argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Intended usage is for %s directory\n", argv[0]);
    exit(EXIT_FAILURE);
  }
  DIR* dir = opendir(argv[1]);
  if (dir == NULL) {
    fprintf(stderr, "Error opening the directory %s.\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  struct dirent* entry;
  while ((entry = readdir(dir)) != NULL) {
    if (IsTxtFile(entry->d_name)) {
      char* full_path = Concatenate(argv[1], entry->d_name);
      if (full_path == NULL) {
        continue;  // Skip this file
      }
      RO_FILE* file = ro_open(full_path);
      if (file == NULL) {
        fprintf(stderr, "Error opening file %s.\n", full_path);
        free(full_path);
        closedir(dir);
        return EXIT_FAILURE;
      }
      char buffer[BUF_SIZE];
      ssize_t bytes_read;
      // Read the file in chunks and write to stdout
      while ((bytes_read = ro_read(buffer, BUF_SIZE, file)) > 0) {
        if (fwrite(buffer, 1, bytes_read, stdout) != bytes_read) {
          free(full_path);
          ro_close(file);
          closedir(dir);
          fprintf(stderr, "Error writing to stdout.\n");
          exit(EXIT_FAILURE);
        }
      }
      if (bytes_read < 0) {
        fprintf(stderr, "Error reading from file %s.\n", full_path);
        free(full_path);
        ro_close(file);
        closedir(dir);
        exit(EXIT_FAILURE);
      }
      if (ro_close(file) != 0) {
        free(full_path);
        closedir(dir);
        fprintf(stderr, "Error closing the file.\n");
        exit(EXIT_FAILURE);
      }
      free(full_path);
    }
  }

  if (closedir(dir) != 0) {
    fprintf(stderr, "Error closing the directory.\n");
    exit(EXIT_FAILURE);
  }
  return EXIT_SUCCESS;  // Successful completion
}


/*** HELPER FUNCTION DEFINITIONS *******************************************/

bool IsTxtFile(char* filename) {
  char* dot = strrchr(filename, '.');
  return dot && !strcmp(dot, ".txt");
}

char* Concatenate(char* dirname, char* filename) {
  bool has_trailing_slash = dirname[strlen(dirname) - 1] == '/';
  // Concatenate directory and file name.
  size_t dlen = strlen(dirname);
  size_t flen = strlen(filename);
  // Malloc space for full path name:
  // dlen + strlen("/") + flen + strlen('\0') = dlen + flen + 2
  int size_to_malloc = has_trailing_slash ? dlen + flen + 1 : dlen + flen + 2;
  char* fullpath = (char*) malloc(sizeof(char) * (size_to_malloc));
  if (fullpath == NULL) {
    fprintf(stderr, "Error on malloc.\n");
    exit(EXIT_FAILURE);
  }
  if (has_trailing_slash) {
    snprintf(fullpath, size_to_malloc, "%s%s", dirname, filename);
  } else {
    snprintf(fullpath, size_to_malloc, "%s/%s", dirname, filename);
  }
  return fullpath;
}
