CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -Wno-unused-parameter -std=c++20 -O2
LDFLAGS = -lboost_program_options

filter: filter.cpp helpers.cpp helpers.hpp bmp.h
	$(CXX) $(CXXFLAGS) filter.cpp helpers.cpp -o filter $(LDFLAGS)

