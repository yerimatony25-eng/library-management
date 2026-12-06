CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion
SRC      = Book.cpp EBook.cpp Library.cpp

all: library tests

library: $(SRC) main.cpp
	$(CXX) $(CXXFLAGS) $(SRC) main.cpp -o library

tests: $(SRC) tests.cpp
	$(CXX) $(CXXFLAGS) $(SRC) tests.cpp -o tests

check: tests
	./tests

clean:
	rm -f library tests test_output.txt

.PHONY: all check clean
