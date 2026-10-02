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

#include "CSE333.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void VerificationFailure(const char* exp, const char* file,
                         const char* base_file, int line) {
  if (!strcmp(file, base_file)) {
    fprintf(stderr,
            "Verify333(%s) failed in file %s, line %d\n", exp, file, line);
  } else {
    fprintf(stderr,
            "Verify333(%s) failed in file %s (included from %s), line %d\n",
            exp, file, base_file, line);
  }
  exit(EXIT_FAILURE);
}
