CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra

all: dia011 dia012

%: %.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

test: all
	./dia011 test.txt
	./dia012 test.txt

clean:
	rm -f dia011 dia012

.PHONY: all test clean
