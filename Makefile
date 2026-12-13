CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -Wno-unused-parameter -std=c++20 -O2

filter: filter.cpp helpers.cpp helpers.hpp bmp.h
	$(CXX) $(CXXFLAGS) filter.cpp helpers.cpp -o filter

