CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra

all: dia071 dia072

%: %.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

test: all
	./dia071 test.txt

clean:
	rm -f dia071 dia072

.PHONY: all test clean
