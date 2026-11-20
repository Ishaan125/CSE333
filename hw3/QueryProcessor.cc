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

#include "QueryProcessor.h"

#include <algorithm>
#include <iostream>
#include <list>
#include <string>
#include <vector>
#include <map>

extern "C" {
  #include "libhw1/CSE333.h"
}

using std::list;
using std::sort;
using std::string;
using std::vector;
using std::map;

namespace hw3 {

QueryProcessor::QueryProcessor(const list<string>& index_list, bool validate) {
  // Stash away a copy of the index list.
  index_list_ = index_list;
  array_len_ = index_list_.size();
  Verify333(array_len_ > 0);

  // Create the arrays of DocTableReader* and IndexTableReader*.
  dtr_array_ = new DocTableReader*[array_len_];
  itr_array_ = new IndexTableReader*[array_len_];

  // Populate the arrays with heap-allocated DocTableReader and
  // IndexTableReader object instances.
  list<string>::const_iterator idx_iterator = index_list_.begin();
  for (int i = 0; i < array_len_; i++) {
    FileIndexReader fir(*idx_iterator, validate);
    dtr_array_[i] = fir.NewDocTableReader();
    itr_array_[i] = fir.NewIndexTableReader();
    idx_iterator++;
  }
}

QueryProcessor::~QueryProcessor() {
  // Delete the heap-allocated DocTableReader and IndexTableReader
  // object instances.
  Verify333(dtr_array_ != nullptr);
  Verify333(itr_array_ != nullptr);
  for (int i = 0; i < array_len_; i++) {
    delete dtr_array_[i];
    delete itr_array_[i];
  }

  // Delete the arrays of DocTableReader* and IndexTableReader*.
  delete[] dtr_array_;
  delete[] itr_array_;
  dtr_array_ = nullptr;
  itr_array_ = nullptr;
}

// This structure is used to store an index-file-specific query result.
typedef struct {
  DocID_t doc_id;  // The document ID within the index file.
  int rank;        // The rank of the result so far.
} IdxQueryResult;

vector<QueryProcessor::QueryResult>
QueryProcessor::ProcessQuery(const vector<string>& query) const {
  Verify333(query.size() > 0);

  // STEP 1.
  // (the only step in this file)
  vector<QueryProcessor::QueryResult> final_result;
  map<string, int> ranks;
  map<string, int> matched_words;
  for (const auto& word : query) {
    for (int i = 0; i < array_len_; i++) {
      DocIDTableReader* dtr = itr_array_[i]->LookupWord(word);
      if (dtr != nullptr) {
        list<DocIDElementHeader> doc_id_list = dtr->GetDocIDList();
        for (const auto& entry : doc_id_list) {  // get doc ids and their ranks
          string doc_name;
          if (!dtr_array_[i]->LookupDocID(entry.doc_id, &doc_name)) {
            continue;
          }
          ranks[doc_name] += entry.num_positions;
          matched_words[doc_name]++;
        }
        delete dtr;
      }
    }
  }

  // loop and check if the document has matched all the words in the query.
  for (const auto& entry : ranks) {
    if (matched_words[entry.first] == static_cast<int>(query.size())) {
      QueryProcessor::QueryResult result;
      result.document_name = entry.first;
      result.rank = entry.second;
      final_result.push_back(result);
    }
  }

  // Sort the final results.
  sort(final_result.begin(), final_result.end());
  return final_result;
}

}  // namespace hw3
