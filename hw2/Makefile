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

# Set USE_SOLUTION_BINARIES=false to link against your own HW1 binary instead
# of the provided solution library. Defaults to true (solutions).
USE_SOLUTION_BINARIES = true

# define the commands we'll use for compilation and library building
AR = ar
ARFLAGS = rcs
CC = gcc
CXX = g++

# define useful flags to cc/ld/etc.
CFLAGS = -g -Wall -Wpedantic -I. -I.. -O0
LDFLAGS = -L. -L./libhw1 -lhw2 -lhw1
CPPUNITFLAGS = -L../gtest -lgtest

#define common dependencies
OBJS = CrawlFileTree.o DocTable.o FileParser.o MemIndex.o
HEADERS = CrawlFileTree.h DocTable.h FileParser.h MemIndex.h
TESTOBJS = test_suite.o test_fileparser.o test_doctable.o \
           test_crawlfiletree.o test_memindex.o

# compile everything
all: libhw1 test_suite searchshell libhw2.a

.PHONY: all clean libhw1

# Assemble the libhw1/ directory: symlinks to your HW1 headers and the
# libhw1.a archive. This runs on every build so the links stay fresh.
# With USE_SOLUTION_BINARIES=true we link our solution archive instead of
# rebuilding ../hw1.
libhw1:
	mkdir -p libhw1
	ln -sf ../../hw1/CSE333.h libhw1/CSE333.h
	ln -sf ../../hw1/HashTable.h libhw1/HashTable.h
	ln -sf ../../hw1/LinkedList.h libhw1/LinkedList.h
ifeq ($(USE_SOLUTION_BINARIES),true)
	ln -sf ../../hw1/solution_binaries/libhw1.a libhw1/libhw1.a
else
	$(MAKE) -C ../hw1
	ln -sf ../../hw1/libhw1.a libhw1/libhw1.a
endif

libhw2.a: $(OBJS) $(HEADERS)
	$(AR) $(ARFLAGS) libhw2.a $(OBJS)

searchshell: libhw1 searchshell.o libhw2.a $(HEADERS)
	$(CC) $(CFLAGS) -o searchshell searchshell.o $(LDFLAGS)

test_suite: libhw1 $(TESTOBJS) libhw2.a
	$(CXX) $(CFLAGS) -o test_suite $(TESTOBJS) \
	$(CPPUNITFLAGS) $(LDFLAGS) -lpthread $(LDFLAGS)

%.o: %.cc $(HEADERS) | libhw1
	$(CXX) $(CFLAGS) -std=c++17 -c $<

%.o: %.c $(HEADERS) | libhw1
	$(CC) $(CFLAGS) -c -std=c17 $<

clean:
	/bin/rm -rf *.o *~ test_suite searchshell libhw2.a libhw1
