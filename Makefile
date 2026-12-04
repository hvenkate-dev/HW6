CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -g
TEST_SOURCE ?= $(if $(wildcard RedBlackTreeTests.cpp),RedBlackTreeTests.cpp,RemoveCheckpointTests.cpp)

.PHONY: all test checkpoint speed-test clean
all: rbt-tests

rbt-tests: RedBlackTree.cpp RedBlackTree.h $(TEST_SOURCE)
	$(CXX) $(CXXFLAGS) RedBlackTree.cpp $(TEST_SOURCE) -o rbt-tests

test: rbt-tests
	./rbt-tests

checkpoint: RedBlackTree.cpp RedBlackTree.h RemoveCheckpointTests.cpp
	$(CXX) $(CXXFLAGS) RedBlackTree.cpp RemoveCheckpointTests.cpp -o remove-checkpoint
	./remove-checkpoint

speed-test: RedBlackTree.cpp RedBlackTree.h SpeedTest.cpp
	$(CXX) $(CXXFLAGS) -O2 RedBlackTree.cpp SpeedTest.cpp -o speed-test
	./speed-test

clean:
	rm -f rbt-tests remove-checkpoint speed-test
