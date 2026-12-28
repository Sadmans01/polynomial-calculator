CXX = c++
CXXFLAGS = -std=c++17 -Wall -Wextra

all: build/polynomial-calculator

build/polynomial-calculator: src/polynomial.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@
