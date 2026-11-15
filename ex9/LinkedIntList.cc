// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include "LinkedIntList.h"

#include <utility>

namespace intlist333 {

LinkedIntList::LinkedIntList() : num_elements_(0), head_(nullptr),
  tail_(nullptr) {}

int LinkedIntList::num_elements() const {
  return num_elements_;
}

void LinkedIntList::Push(const int payload) {
  auto new_node = std::make_unique<Node>();
  new_node->payload = payload;
  new_node->next = std::move(head_);  // transfer ownership of old head
  new_node->prev = nullptr;

  if (new_node->next) {
    new_node->next->prev = new_node.get();  // set prev of old head
  } else {
    tail_ = new_node.get();
  }

  head_ = std::move(new_node);  // transfer ownership to head_
  num_elements_++;
}

void LinkedIntList::Append(const int payload) {
  auto new_node = std::make_unique<Node>();
  new_node->payload = payload;
  new_node->prev = tail_;
  Node* new_tail = new_node.get();  // tail doesn't have ownership

  if (tail_) {
    tail_->next = std::move(new_node);
  } else {
    head_ = std::move(new_node);
  }

  tail_ = new_tail;
  num_elements_++;
}

bool LinkedIntList::Pop(int* const payload_ptr) {
  if (!head_ || !payload_ptr) {
    return false;
  }
  *payload_ptr = head_->payload;
  head_ = std::move(head_->next);  // transfer ownership of next node to head
  if (head_) {
    head_->prev = nullptr;
  } else {
    tail_ = nullptr;
  }
  num_elements_--;
  return true;
}

bool LinkedIntList::Slice(int* const payload_ptr) {
  if (!tail_ || !payload_ptr) {
    return false;
  }
  *payload_ptr = tail_->payload;
  // tails don't have ownership of anything
  tail_ = tail_->prev;  // move tail back to previous node
  if (tail_) {
    tail_->next = nullptr;
  } else {
    head_ = nullptr;
  }
  num_elements_--;
  return true;
}

}  // namespace intlist333
