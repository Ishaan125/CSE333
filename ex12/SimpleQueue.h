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

#ifndef SIMPLEQUEUE_H_
#define SIMPLEQUEUE_H_

#include <memory>
#include <string>
#include <pthread.h>

// A simple FIFO queue class that stores strings
// Your task: Make SimpleQueue thread safe!
class SimpleQueue {
 public:
  SimpleQueue();

  ~SimpleQueue();

  // Delete copy constructor and assignment operator to prevent copying
  SimpleQueue(const SimpleQueue&) = delete;

  SimpleQueue& operator=(const SimpleQueue&) = delete;

  // Enqueues the given item
  void Enqueue(const std::string& item);

  // Dequeues the item at the front of the queue
  // and stores it at the location pointed to by result.
  // Returns true if there was an item to return and
  // false if the queue was empty.
  bool Dequeue(std::string* const result);

  // Returns the size of the queue
  int Size() const;

  // Returns true if the queue if empty, false otherwise
  bool IsEmpty() const;

 private:
  struct Node {
    std::string item;
    std::shared_ptr<Node> next;
  };
  std::shared_ptr<Node> front_;
  std::shared_ptr<Node> end_;
  int size_;
  mutable pthread_mutex_t mutex_;  // Mutex for thread safety
};  // class SimpleQueue

#endif  // SIMPLEQUEUE_H_
