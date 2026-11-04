# Ishaan Srivastava
# netid: ishaan03
# email: ishaan03@uw.edu
# Copyright 2026, Ishaan Srivastava

CXX = g++
CXXFLAGS = -Wall -g -std=c++17

all: ex7

ex7: ex7.o Vector.o
	$(CXX) $(CXXFLAGS) -o ex7 ex7.o Vector.o

ex7.o: ex7.cc Vector.h
	$(CXX) $(CXXFLAGS) -c ex7.cc

Vector.o: Vector.cc Vector.h
	$(CXX) $(CXXFLAGS) -c Vector.cc

clean:
	rm -rf ex7 *.o *~ *.dSYM
