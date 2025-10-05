CXX = g++
CXXFLAGS = -Wall -Wextra -O2 -std=c++17 -pthread

all: thread_race prodcons

thread_race: src/thread_race.cpp
$(CXX) $(CXXFLAGS) -o thread_race src/thread_race.cpp

prodcons: src/prodcons.cpp
$(CXX) $(CXXFLAGS) -o prodcons src/prodcons.cpp

clean:
rm -f thread_race prodcons

run_race: thread_race
./thread_race 2 100000 unsync 
./thread_race 2 100000 mutex
./thread_race 2 100000 atomic

run_prodcons: prodcons
./prodcons -P 1 -C 1 -N 1000 -B 10

test: all run_race run_prodcons
.PHONY: all clean run_race run_prodcons test
