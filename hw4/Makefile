# Copyright ©2026 Justin Hsia. All rights reserved.
# Permission is hereby granted to students registered for University of
# Washington CSE 333 for use solely during Autumn Quarter 2026 for
# purposes of the course. No other use, copying, distribution, or
# modification is permitted without prior written consent. Copyrights
# for third-party components of this work must be honored. Instructors
# interested in reusing these course materials should contact the
# authors.
#
# Generating code using AI (e.g., chatbot, agent) is forbidden for 333
# assignments. Reach out to the course staff if you have any questions!

# Set USE_SOLUTION_BINARIES=false to link against your own HW1, HW2, and HW3
# binaries instead of the solution libraries. Defaults to true (solutions).
USE_SOLUTION_BINARIES = true

.PHONY: all clean valgrind libhw1 libhw2 libhw3

# define the commands we will use for compilation and library building
AR = ar
ARFLAGS = rcs
CC = gcc
CXX = g++

# define useful flags to cc/ld/etc.
CFLAGS = -g -Wall -Wpedantic -std=c17 -I. -I./libhw1 -I./libhw2 -I./libhw3 -I.. -O0
CXXFLAGS = -g -Wall -Wpedantic -std=c++17 -I. -I./libhw1 -I./libhw2 -I./libhw3 -I.. -O0
LDFLAGS = -L. -L./libhw1 -L./libhw2 -L./libhw3 -lhw4 -lhw3 -lhw2 -lhw1 -lpthread
CPPUNITFLAGS = -L../gtest -lgtest

# define common dependencies
OBJS_COMMON = ThreadPool.o ServerSocket.o HttpServer.o HttpConnection.o FileReader.o
OBJS_GOOD = $(OBJS_COMMON) HttpUtils.o

HEADERS = FileReader.h HttpConnection.h HttpRequest.h HttpResponse.h \
	  HttpServer.h HttpUtils.h ServerSocket.h ThreadPool.h

TESTOBJS = test_serversocket.o test_threadpool.o test_filereader.o \
	   test_httpconnection.o test_httputils.o test_suite.o

all: libhw1 libhw2 libhw3 http333d test_suite

# Assemble the libhw1/ directory: symlinks to the HW1 headers and archive.
libhw1:
	mkdir -p libhw1
	ln -sf ../../hw1/CSE333.h libhw1/CSE333.h
	ln -sf ../../hw1/HashTable.h libhw1/HashTable.h
	ln -sf ../../hw1/HashTable_priv.h libhw1/HashTable_priv.h
	ln -sf ../../hw1/LinkedList.h libhw1/LinkedList.h
	ln -sf ../../hw1/LinkedList_priv.h libhw1/LinkedList_priv.h
ifeq ($(USE_SOLUTION_BINARIES),true)
	ln -sf ../../hw1/solution_binaries/libhw1.a libhw1/libhw1.a
else
	$(MAKE) -C ../hw1
	ln -sf ../../hw1/libhw1.a libhw1/libhw1.a
endif

# Assemble the libhw2/ directory: symlinks to the HW2 headers and archive.
libhw2:
	mkdir -p libhw2
	ln -sf ../../hw2/CrawlFileTree.h libhw2/CrawlFileTree.h
	ln -sf ../../hw2/DocTable.h libhw2/DocTable.h
	ln -sf ../../hw2/FileParser.h libhw2/FileParser.h
	ln -sf ../../hw2/MemIndex.h libhw2/MemIndex.h
ifeq ($(USE_SOLUTION_BINARIES),true)
	ln -sf ../../hw2/solution_binaries/libhw2.a libhw2/libhw2.a
else
	$(MAKE) -C ../hw2
	ln -sf ../../hw2/libhw2.a libhw2/libhw2.a
endif

# Assemble the libhw3/ directory: symlinks to the HW3 headers and archive.
libhw3:
	mkdir -p libhw3
	ln -sf ../../hw3/DocIDTableReader.h libhw3/DocIDTableReader.h
	ln -sf ../../hw3/DocTableReader.h libhw3/DocTableReader.h
	ln -sf ../../hw3/FileIndexReader.h libhw3/FileIndexReader.h
	ln -sf ../../hw3/HashTableReader.h libhw3/HashTableReader.h
	ln -sf ../../hw3/IndexTableReader.h libhw3/IndexTableReader.h
	ln -sf ../../hw3/LayoutStructs.h libhw3/LayoutStructs.h
	ln -sf ../../hw3/QueryProcessor.h libhw3/QueryProcessor.h
	ln -sf ../../hw3/Utils.h libhw3/Utils.h
	ln -sf ../../hw3/WriteIndex.h libhw3/WriteIndex.h
ifeq ($(USE_SOLUTION_BINARIES),true)
	ln -sf ../../hw3/solution_binaries/libhw3.a libhw3/libhw3.a
else
	$(MAKE) -C ../hw3
	ln -sf ../../hw3/libhw3.a libhw3/libhw3.a
endif

http333d: libhw1 libhw2 libhw3 http333d.o libhw4.a $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $@ http333d.o libhw4.a $(LDFLAGS)

libhw4.a: $(OBJS_GOOD) $(HEADERS)
	$(AR) $(ARFLAGS) $@ $(OBJS_GOOD)

test_suite: libhw1 libhw2 libhw3 $(TESTOBJS) libhw4.a $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $@ $(TESTOBJS) \
	$(CPPUNITFLAGS) $(LDFLAGS)

%.o: %.cc $(HEADERS) | libhw1 libhw2 libhw3
	$(CXX) $(CXXFLAGS) -c $<

%.o: %.c $(HEADERS) | libhw1 libhw2 libhw3
	$(CC) $(CFLAGS) -c $<

clean:
	/bin/rm -rf *.o *~ test_suite http333d libhw4.a libhw1 libhw2 libhw3

PORT=4567
valgrind: http333d
	valgrind --suppressions=./hw4.supp --leak-check=full --show-leak-kinds=all ./http333d $(PORT) ../projdocs unit_test_indices/*
