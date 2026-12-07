.PHONY: all test clean

all: rbt-tests.exe rbt-tests-part2.exe speed-test.exe

ifneq ($(wildcard RedBlackTreeTestsFirstStep.cpp),)
all: rbt-tests-first.exe
endif

test: rbt-tests.exe rbt-tests-part2.exe
	./rbt-tests.exe
	./rbt-tests-part2.exe

rbt-tests.exe: RedBlackTree.h RedBlackTreeTests.cpp RedBlackTree.cpp
	g++ -std=c++11 -Wall -g RedBlackTreeTests.cpp RedBlackTree.cpp -o rbt-tests.exe

rbt-tests-first.exe: RedBlackTree.h RedBlackTreeTestsFirstStep.cpp RedBlackTree.cpp
	g++ -std=c++11 -Wall -g RedBlackTreeTestsFirstStep.cpp RedBlackTree.cpp -o rbt-tests-first.exe

rbt-tests-part2.exe: RedBlackTree.h RedBlackTreePart2Tests.cpp RedBlackTree.cpp
	g++ -std=c++11 -Wall -g RedBlackTreePart2Tests.cpp RedBlackTree.cpp -o rbt-tests-part2.exe

speed-test.exe: RedBlackTree.h SpeedTest.cpp RedBlackTree.cpp
	g++ -std=c++11 -Wall -O2 SpeedTest.cpp RedBlackTree.cpp -o speed-test.exe

clean:
	rm -f rbt-tests.exe rbt-tests-first.exe rbt-tests-part2.exe speed-test.exe
