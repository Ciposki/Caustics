CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O3 -march=native -Wall
SOURCES  := src/main.cpp
HEADERS  := $(wildcard src/*.h)

caustic: $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) -fopenmp $(SOURCES) -o $@

clean:
	rm -f caustic

.PHONY: clean
