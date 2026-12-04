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

#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <thread>  // for sleep_for(), do NOT use this lib for threading/sync

#include "SimpleQueue.h"

using std::cout;
using std::endl;
using std::string;

static constexpr int kNumFish = 6;
static SimpleQueue queue;
static thread_local unsigned int seed = time(nullptr);
static pthread_mutex_t write_lock;

// Thread safe print that prints the given str on a line
void thread_safe_print(const string& str) {
  pthread_mutex_lock(&write_lock);
  // Only one thread can hold the lock at a time, making it safe to
  // use cout. If we didn't lock before using cout, the order of things
  // put into the stream could be mixed up.
  cout << str << endl;
  pthread_mutex_unlock(&write_lock);
}

// Produces/catches kNumFish fish of the given type
// You should NOT modify this method at all
void producer(const string& fish_type) {
  for (int i = 0; i < kNumFish; ++i) {
    queue.Enqueue(fish_type);
    thread_safe_print(fish_type + " caught!");
    int sleep_time = rand_r(&seed) % 500 + 1;
    std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
  }
}

// Releases 2 * kNumFish fish
// You should NOT modify this method at all
void consumer() {
  for (int i = 0; i < kNumFish * 2; ++i) {
    bool successful = false;
    string fish_type;
    while (!successful) {
      while (queue.IsEmpty()) {
        // Sleep for a bit and then check again
        int sleep_time = rand_r(&seed) % 800 + 1;
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
      }
      successful = queue.Dequeue(&fish_type);
    }
    thread_safe_print(fish_type + " released!");
  }
}

// Thread function for producer threads
void* producer_thread(void* arg) {
  const string& fish_type = *static_cast<string*>(arg);
  producer(fish_type);
  return nullptr;
}

// Thread function for consumer thread
void* consumer_thread(void*) {
  consumer();
  return nullptr;
}

int main(int argc, char* argv[]) {
  if (pthread_mutex_init(&write_lock, nullptr) != 0) {
    std::cerr << "Failed to initialize write lock" << std::endl;
    return EXIT_FAILURE;
  }
  // Your task: Make the two producers and the single consumer
  // all run concurrently (hint: use pthreads)
  pthread_t prod1_thread, prod2_thread, cons_thread;  // Thread handles
  string c1 = "Olympic mudminnow";  // Fish type for producer 1
  string c2 = "burbot";
  if (pthread_create(&prod1_thread, nullptr, producer_thread, &c1) != 0) {
    std::cerr << "Failed to create producer thread 1" << std::endl;
    pthread_mutex_destroy(&write_lock);  // Clean up the mutex before exiting
    return EXIT_FAILURE;
  }
  if (pthread_create(&prod2_thread, nullptr, producer_thread, &c2) != 0) {
    std::cerr << "Failed to create producer thread 2" << std::endl;
    pthread_join(prod1_thread, nullptr);  // Wait for producer 1 before exiting
    pthread_mutex_destroy(&write_lock);
    return EXIT_FAILURE;
  }
  if (pthread_create(&cons_thread, nullptr, consumer_thread, nullptr) != 0) {
    std::cerr << "Failed to create consumer thread" << std::endl;
    pthread_join(prod1_thread, nullptr);
    pthread_join(prod2_thread, nullptr);
    pthread_mutex_destroy(&write_lock);
    return EXIT_FAILURE;
  }

  pthread_join(prod1_thread, nullptr);
  pthread_join(prod2_thread, nullptr);
  pthread_join(cons_thread, nullptr);

  pthread_mutex_destroy(&write_lock);
  return EXIT_SUCCESS;
}
