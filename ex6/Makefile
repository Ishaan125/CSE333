# Ishaan Srivastava
# netid: ishaan03
# email: ishaan03@uw.edu
# Copyright 2026, Ishaan Srivastava

CXX = g++
CXXFLAGS = -Wall -g -std=c++17

all: ex6

ex6: ex6.o Vector.o
	$(CXX) $(CXXFLAGS) -o ex6 ex6.o Vector.o

ex6.o: ex6.cc Vector.h
	$(CXX) $(CXXFLAGS) -c ex6.cc

Vector.o: Vector.cc Vector.h
	$(CXX) $(CXXFLAGS) -c Vector.cc

clean:
	rm -rf ex6 *.o *~ *.dSYM
