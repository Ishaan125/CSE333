/*
 * Copyright ©2026 Justin Hsia. All rights reserved.
 * Permission is hereby granted to students registered for University of
 * Washington CSE 333 for use solely during Autumn Quarter 2026 for
 * purposes of the course. No other use, copying, distribution, or
 * modification is permitted without prior written consent. Copyrights
 * for third-party components of this work must be honored. Instructors
 * interested in reusing these course materials should contact the
 * authors.
 *
 * Generating code using AI (e.g., chatbot, agent) is forbidden for 333
 * assignments. Reach out to the course staff if you have any questions!
 */

// Feature test macro for strtok_r (c.f., Linux Programming Interface p. 63)
#define _XOPEN_SOURCE 600

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "libhw1/CSE333.h"
#include "CrawlFileTree.h"
#include "DocTable.h"
#include "MemIndex.h"

//////////////////////////////////////////////////////////////////////////////
// Helper function declarations, constants, etc
static void Usage(void);
static void ProcessQueries(DocTable* dt, MemIndex* mi);
static int GetNextLine(FILE* f, char** ret_str);


//////////////////////////////////////////////////////////////////////////////
// Main
int main(int argc, char** argv) {
  if (argc != 2) {
    Usage();
  }

  // Implement searchshell!  We're giving you very few hints
  // on how to do it, so you'll need to figure out an appropriate
  // decomposition into functions as well as implementing the
  // functions.  There are several major tasks you need to build:
  //
  //  - Crawl from a directory provided by argv[1] to produce and index
  //  - Prompt the user for a query and read the query from stdin, in a loop
  //  - Split a query into words (check out strtok_r)
  //  - Process a query against the index and print out the results
  //
  // When searchshell detects end-of-file on stdin (cntrl-D from the
  // keyboard), searchshell should free all dynamically allocated
  // memory and any other allocated resources and then exit.
  //
  // Note that you should make sure the fomatting of your
  // searchshell output exactly matches our solution binaries
  // to get full points on this part.
  DocTable* dt = NULL;
  MemIndex* mi = NULL;
  printf("Indexing '%s'\n", argv[1]);
  if (!CrawlFileTree(argv[1], &dt, &mi)) {
    fprintf(stderr, "Error crawling file tree\n");
    exit(EXIT_FAILURE);
  }
  ProcessQueries(dt, mi);
  DocTable_Free(dt);
  MemIndex_Free(mi);

  return EXIT_SUCCESS;
}


//////////////////////////////////////////////////////////////////////////////
// Helper function definitions

static void Usage(void) {
  fprintf(stderr, "Usage: ./searchshell <docroot>\n");
  fprintf(stderr,
          "where <docroot> is an absolute or relative " \
          "path to a directory to build an index under.\n");
  exit(EXIT_FAILURE);
}

static void ProcessQueries(DocTable* dt, MemIndex* mi) {
  char* line = NULL;
  printf("enter query:\n");

  // Input Loop using GetNextLine
  while (GetNextLine(stdin, &line) != -1) {
    for (int i = 0; line[i] != '\0'; i++) {
      line[i] = tolower((unsigned char) line[i]);
    }

    // Maintain a dynamically sized array of char* pointers.
    int capacity = 128;
    char** words = (char**) malloc(sizeof(char*) * capacity);
    Verify333(words != NULL);
    int num_words = 0;
    char* saveptr = NULL;

    char* token = strtok_r(line, " \t\r\n", &saveptr);
    while (token != NULL) {
      if (num_words == capacity) {
        capacity *= 2;
        words = (char**) realloc(words, sizeof(char*) * capacity);
        Verify333(words != NULL);
      }
      words[num_words++] = token;
      token = strtok_r(NULL, " \t\r\n", &saveptr);
    }

    if (num_words > 0) {
      // Search the MemIndex for the query words and print results
      LinkedList* results = MemIndex_Search(mi, words, num_words);
      if (results != NULL) {
        LLIterator* iter = LLIterator_Allocate(results);
        if (LLIterator_IsValid(iter)) {
          while (LLIterator_IsValid(iter)) {
            SearchResult* current;
            LLIterator_Get(iter, (LLPayload_t*) &current);
            char* filename = DocTable_GetDocName(dt, current->doc_id);
            printf("  %s (%d)\n", filename, current->rank);
            LLIterator_Next(iter);
          }
        }
        LLIterator_Free(iter);
        LinkedList_Free(results, &free);
      }
    }

    // Clean up input buffer & prompt for the next line
    free(words);
    free(line);
    line = NULL;
    printf("enter query:\n");
  }

  if (line != NULL) {
    free(line);
  }
}

static int GetNextLine(FILE* f, char** ret_str) {
  int i = 0;
  int c;
  int bufsize = 1024;
  char* buf = (char*) malloc(bufsize);
  Verify333(buf != NULL);
  while ((c = fgetc(f)) != EOF && c != '\n') {
    buf[i++] = (char) c;
    if (i >= bufsize - 1) {
      bufsize *= 2;
      buf = (char*) realloc(buf, bufsize);
      Verify333(buf != NULL);
    }
  }
  if (c == EOF && i == 0) {
    free(buf);
    *ret_str = NULL;
    return -1;
  }
  buf[i] = '\0';
  *ret_str = buf;
  return i;
}
