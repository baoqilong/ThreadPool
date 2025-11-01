#include "../include/ThreadPool.h"
#include <iostream>
#include <vector>

int main() {
    ThreadPool pool(4);
    std::vector<std::future<int>> results;
    for (int i = 0; i < 8; ++i) {
        results.emplace_back(pool.enqueue([i]() {
            return i*i;
        }));
    }
    for (auto &f : results) {
        std::cout << f.get() << std::endl;
    }
    return 0;
}
