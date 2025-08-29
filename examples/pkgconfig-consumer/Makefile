CXX?=g++
CXXFLAGS?=-std=c++20 -O2 -Wall
all:
	$(CXX) $(CXXFLAGS) main.cpp `pkg-config --cflags --libs hypergrid` -o consumer
