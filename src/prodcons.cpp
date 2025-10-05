#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <queue>
#include <atomic>
#include <getopt.h>

class BoundedBuffer {
private:
std::vector<int> buffer;
size_t capacity;
size_t count = 0;
size_t in = 0;
size_t out = 0;

std::mutex mutex;
std::condition_variable not_empty;
std::condition_variable not_full;

std::atomic<bool> shutdown{false};

public:
BoundedBuffer(size_t cap) : capacity(cap) {
buffer.resize(capacity);
}

void push(int value) {
std::unique_lock<std::mutex> lock(mutex);
not_full.wait(lock, [this]()) { return count < capacity || shutdown.load(); });

if (shutdown.load()) return;

buffer[in] = value;
in = (in + 1) % capacity;
count++;

not_empty.notify_one();
}

bool pop(int& value) {
std::unique_lock<std::mutex> lock(mutex);
not_empty.wait(lock, [this]()) { return count > 0 || shutdown.load(); });

if (shutdown.load() && count ==0) return false;

value = buffer[out];
out = (out + 1) % capacity;
count--;

not_full.notify_one();
return true;
}

void stop() {
shutdown.store(true);
not_empty.notify_all();
not_full.notify_all();
}
};

struct Config {
int producers = 2;
int consumers = 2;
int items_per_producer = 100000;
int buffer_size = 64;
};

std::atomic<long> total_produced{0};
std::atomic<long> total_consumed{0};
std::atomic<long> sum_produced{0};
std::atomic<long> sum_consumed{0};

void producer(BoundedBuffer& buffer, int producer_id, int items_to_produce) {
for (int i = 0; i < items_to_produce; i++) {
int value = producer_id * 1000000 + i;
buffer.push(value);
total_produced++;
sum_produced += value;
}
}

void consumer(BoundedBuffer& buffer, int consumer_id) {
int value;
while (buffer.pop(value)) {
total_consumed++;
sum_consumed += value;
}
}

int main(int argc, char* argv[]) {
Config config;

int opt;
while ((opt = getopt(argc, argv, "P:C:N:B:")) != -1) {
switch (opt) {
case 'P': config.producers = std::stoi(optarg); break;
case 'C': config.consumers = std::stpi(optarg); break;
case 'N': config.items_per_producer = std::stoi(optarg); break;
case 'B': config.buffer_size = std::stoi(optarg); break;
default:
srd::cerr << "Usage: " << argv[0] << " -P <producers> -C <consumers> -N <items> -B <buffer_size>" << std::endl;
return 1;
}
}
std::cout << "Produser-Consumer Simulation" << std::endl;
std::cout << "Produsers: " << config.producers << std::endl;
std::cout << "Consumers: " << config.consumers << std::endl;
std::cout << "Items per producer: " << config.items_per_producer << std::endl;
std::cout << "Buffer size: " << config.buffer_size << std::endl;

BoundedBuffer buffer(config.buffer_size);
std::vector<std::thread> producer_threads;
std::vector<std::thread> consumer_threads;

auto start_time = std::chrono::high_resolution_clock::now();

for (int i = 0; i< config.producers; i++) {
producer_threads.emplace_back(producer, std::ref(buffer), i, config.items_per_producer);
}

for (int i = 0; i< config.consumers; i++){
consumer_threads.emplace_back(consumer, std::ref(buffer), i);
}

for (auto& thread : producer_threads) {
thread.join();
}

buffer.stop();

for (auto& thread : consumer_threads) {
thread.join();
}

auto end_time = std::chrono::high_resolution_clock::now();
auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);

std::cout << "\nResults:" << std::endl;
std::cout << " Total produced: " << total_produced.load() << std::endl;
std::cout << " Total consumed: " << total_consumed.load() << std::endl;
std::cout << " Sum produced: " << sum_produced.load() << std::endl;
std::cout << " Sum consumed: " << sum_consumed.load() << std::endl;
std::cout << " Time taken: " << duration.count() << " microseconds" <<std::endl;
std::cout << " Correct: " << (total_produced == total_consumed && sum_produced == sum_consumed ? "YES" : "NO") << std::endl;
return 0;
}
