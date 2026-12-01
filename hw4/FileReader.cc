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

#include "FileReader.h"

#include <stdio.h>

#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

extern "C" {
#include "libhw2/FileParser.h"
}

#include "HttpUtils.h"

using std::string;

namespace hw4 {

bool FileReader::ReadFile(string* const contents) {
  string full_file = basedir_ + "/" + fname_;

  // Read the file into memory, and store the file contents in the
  // output parameter "contents."  Be careful to handle binary data
  // correctly; i.e., you probably want to use the two-argument
  // constructor to std::string (the one that includes a length as a
  // second argument).
  //
  // You might find ::ReadFileToString() from HW2 useful here. Remember that
  // this function uses malloc to allocate memory, so you'll need to use
  // free() to free up that memory after copying to the string output
  // parameter.
  //
  // Alternatively, you can use a unique_ptr with a malloc/free
  // deleter to automatically manage this for you; see the comment in
  // HttpUtils.h above the MallocDeleter class for details.

  // STEP 1:
  if (contents == nullptr || !IsPathSafe(basedir_, full_file)) {
    return false;
  }

  int size = 0;
  char* file_buf = ReadFileToString(full_file.c_str(), &size);
  if (file_buf == nullptr) {
    return false;
  }

  *contents = std::string(file_buf, size);  // Copy into the output parameter
  free(file_buf);
  return true;
}

}  // namespace hw4
