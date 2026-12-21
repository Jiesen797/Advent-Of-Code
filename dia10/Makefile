CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra

all: dia101 dia102

%: %.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

test: all
	./dia101 test.txt
	./dia102 test.txt

clean:
	rm -f dia101 dia102

.PHONY: all test clean
