// Ishaan Srivastava
// netid: ishaan03
// email: ishaan03@uw.edu
// Copyright 2026, Ishaan Srivastava

/*
 * Copyright ©2026 Justin Hsia. All rights reserved.
 * Permission is hereby granted to students registered for University of
 * Washington CSE 333 for use solely during Autumn Quarter 2026 for
 * purposes of the course. No other use, copying, distribution, or
 * modification is permitted without prior written consent. Copyrights
 * for third-party components of this work must be honored. Instructors
 * interested in reusing these course materials should contact the
 * authors.
 */

#include <memory>
#include <string>
#include <stdexcept>

#include "SimpleQueue.h"

using std::string;
using std::shared_ptr;

SimpleQueue::SimpleQueue() {
  if (pthread_mutex_init(&this->mutex_, nullptr) != 0) {
    throw std::runtime_error("Failed to initialize mutex");
  }
  this->size_ = 0;
  this->front_.reset();
  this->end_.reset();
}

SimpleQueue::~SimpleQueue() {
  pthread_mutex_destroy(&this->mutex_);
}

void SimpleQueue::Enqueue(const string& item) {
  shared_ptr<Node> new_node(new Node());
  new_node->next.reset();
  new_node->item = item;
  pthread_mutex_lock(&this->mutex_);
  if (this->end_) {
    this->end_->next = new_node;
  } else  {
    this->front_ = new_node;
  }
  this->end_ = new_node;
  ++this->size_;
  pthread_mutex_unlock(&this->mutex_);
}

bool SimpleQueue::Dequeue(string* const result) {
  pthread_mutex_lock(&this->mutex_);
  if (this->size_ == 0) {
    pthread_mutex_unlock(&this->mutex_);  // Unlock the mutex before returning
    return false;
  }
  *result = this->front_->item;
  if (this->end_ == this->front_) {
    this->end_ = this->front_ = this->front_->next;
  } else {
    this->front_ = this->front_->next;
  }
  --this->size_;
  pthread_mutex_unlock(&this->mutex_);
  return true;
}

int SimpleQueue::Size() const {
  pthread_mutex_lock(&this->mutex_);
  int size = this->size_;  // Store the size in a local variable
  pthread_mutex_unlock(&this->mutex_);
  return size;
}

bool SimpleQueue::IsEmpty() const {
  return Size() == 0;  // Size() is already thread-safe
}
