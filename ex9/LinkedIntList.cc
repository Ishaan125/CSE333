// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

#include "LinkedIntList.h"

#include <utility>

namespace intlist333 {

LinkedIntList::LinkedIntList() : num_elements_(0), head_(nullptr), tail_(nullptr) {}

int LinkedIntList::num_elements() const {
    return num_elements_;
}

void LinkedIntList::Push(const int payload) {
    auto new_node = std::make_unique<Node>();
    new_node->payload = payload;
    new_node->next = std::move(head_);
    new_node->prev = nullptr;

    if (new_node->next) {
        new_node->next->prev = new_node.get();
    } else {
        tail_ = new_node.get();
    }

    head_ = std::move(new_node);
    num_elements_++;
}

void LinkedIntList::Append(const int payload) {
    auto new_node = std::make_unique<Node>();
    new_node->payload = payload;
    new_node->prev = tail_;
    Node* new_tail = new_node.get();

    if (tail_) {
        tail_->next = std::move(new_node);
    } else {
        head_ = std::move(new_node);
    }

    tail_ = new_tail;
    num_elements_++;
}

}   // namespace intlist333
