#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <chrono>
#include <atomic>
#include <string>

class Counter {
private:
long value = 0;
std::mutex mutex;
std::atomic<long> atomic_value{0};

public:
void increment_unsync() {
value++;
}

void increment_mutex() {
std::lock_guard<std::mutex> lock(mutex);
value++;
}

void increment_atomic() {
atomic_value++;
}

long get_value() const { return value; }
long get_atomic_value() const { return atomic_value.load(); }
};

void worker_thread(Counter& counter, long increments, const std::string& mode) {
for(long i = 0; i < increments; i++) {
if (mode == "unsync") {
counter.increment_unsync();
} else if (mode == "mutex") {
counter.increment_mutex();
} else if (mode == "atomic") {
counter.increment_atomic();
}
}
}

int main(int argc, char* argv[]) {
if (argc != 4) {
std::cout << "Usage: " << argv[0] << " <num_threads> <increments_per_thread> <unsync|mutex|atomic>" << std::endl;
return 1;
}

int num_threads = std::stoi(argv[1]);
long increments_per_thread = std::stol(argv[2]);
std::string mode = argv[3];

if (mode != "unsync" && mode != "mutex" && mode != "atomic") {
std::cout << "Invalid mode. Use: unsync, mutex or atomic" << std::endl;
return 1;
}

std::cout << "Running: " << num_threads << " threads, " << increments_per_thread << " increments per thread, mode: " << mode << std::endl;

Counter counter;
std::vector<std::thread> threads;

auto start_time = std::chrono::high_resolution_clock::now();

for(int i = 0; i < num_threads; i++) {
threads.emplace_back(worker_thread, std::ref(counter), increments_per_thread, mode);
}

for (auto& thread : threads) {
thread.join();
}

auto end_time = std::chrono::high_resolution_clock::now();
auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time-start_time);

long expected = num_threads * increments_per_thread;
long actual = (mode == "atomic") ? counter.get_atomic_value() : counter.get_value();

std::cout << "\nResults:" << std::endl;
std::cout << " Expected value: " << expected << std::endl;
std::cout << " Actual value: " << actual << std::endl;
std::cout << " Time taken: " << duration.count() << " microseconds" << std::endl;
std::cout << " Correct: " << (expected == actual ? "YES" : "NO") << std::endl;

return0;
}
