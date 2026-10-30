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

# Set USE_SOLUTION_BINARIES=false to link against your own HW1 and HW2
# binaries instead of the solution libraries. Defaults to true (solutions).
USE_SOLUTION_BINARIES = true

AR = ar
ARFLAGS = rcs
CC = gcc
CXX = g++
CXXFLAGS = -g -Wall -Wpedantic -std=c++17 -I. -I..
LDFLAGS = -L. -L./libhw2 -lhw2 -L./libhw1 -lhw1
CPPUNITFLAGS = -L../gtest -lgtest -lpthread
HEADERS = DocIDTableReader.h \
          DocTableReader.h \
          FileIndexReader.h \
          HashTableReader.h \
          IndexTableReader.h \
          LayoutStructs.h \
          QueryProcessor.h \
          Utils.h \
          WriteIndex.h

TESTOBJS = test_suite.o test_utils.o test_writeindex.o \
           test_fileindexreader.o test_hashtablereader.o \
           test_doctablereader.o test_indextablereader.o \
           test_docidtablereader.o test_queryprocessor.o

OBJS = DocIDTableReader.o DocTableReader.o FileIndexReader.o \
       HashTableReader.o IndexTableReader.o QueryProcessor.o \
       Utils.o WriteIndex.o 

all: libhw1 libhw2 buildfileindex filesearchshell test_suite libhw3.a

.PHONY: all clean libhw1 libhw2 HW3FSCK

# Assemble the libhw1/ directory: symlinks to your HW1 headers and the
# libhw1.a archive. With USE_SOLUTION_BINARIES=true we link our solution
# archive instead of rebuilding ../hw1.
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

# Assemble the libhw2/ directory: symlinks to your HW2 headers and the
# libhw2.a archive. With USE_SOLUTION_BINARIES=true we link our solution
# archive instead of rebuilding ../hw2.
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

filesearchshell: libhw1 libhw2 filesearchshell.o libhw3.a $(HEADERS)
	$(CXX) $(CXXFLAGS) -o filesearchshell filesearchshell.o \
	-L. -lhw3 $(LDFLAGS)

buildfileindex: libhw1 libhw2 buildfileindex.o libhw3.a $(HEADERS)
	$(CXX) $(CXXFLAGS) -o buildfileindex buildfileindex.o \
	-L. -lhw3 $(LDFLAGS)

libhw3.a: $(OBJS) $(HEADERS)
	$(AR) $(ARFLAGS) libhw3.a $(OBJS)

test_suite: libhw1 libhw2 $(TESTOBJS) $(OBJS) $(HEADERS) HW3FSCK
	$(CXX) $(CXXFLAGS) -o test_suite $(OBJS) $(TESTOBJS) \
	-L./hw3fsck -l:hw3fsck.a $(CPPUNITFLAGS) $(LDFLAGS)

%.o: %.cc $(HEADERS) | libhw1 libhw2
	$(CXX) $(CXXFLAGS) -c $<

HW3FSCK: libhw1 libhw2
	make -C ./hw3fsck

clean:
	/bin/rm -rf *.o *~ test_suite libhw3.a buildfileindex \
        filesearchshell libhw1 libhw2
	make -C ./hw3fsck clean
