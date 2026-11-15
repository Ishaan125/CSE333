// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#ifndef LINKEDINTLIST_H_
#define LINKEDINTLIST_H_

#include <memory>
#include "IntList.h"

namespace intlist333 {

// LinkedIntList is an implementation of
// the IntList abstract class. Implemented using
// a doubly linked list
class LinkedIntList : public IntList {
 public:
  LinkedIntList();  // default constructor

  ~LinkedIntList() override = default;  // empty destructor

  LinkedIntList(const LinkedIntList&) = delete;  // delete cctor

  LinkedIntList& operator=(const LinkedIntList&) = delete;  // delete op=

  // Implement the virtual functions from IntList
  int num_elements() const override;

  void Push(const int payload) override;

  void Append(const int payload) override;

  bool Pop(int* const payload_ptr) override;

  bool Slice(int* const payload_ptr) override;

 private:
  int num_elements_;
  struct Node {
    int payload;
    std::unique_ptr<Node> next;  // smart pointer
    Node* prev;
  };
  std::unique_ptr<Node> head_;  // smart pointer
  Node* tail_;
};

}  // namespace intlist333

#endif  // LINKEDINTLIST_H_
