#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <vector>
#include "Generator.hpp"
#include "bst.hpp"

Generator<int> inorder(Node* node) {
    if (!node) co_return;
    for (int v : inorder(node->left_.get())) co_yield v;
    co_yield node->key_;
    for (int v : inorder(node->right_.get())) co_yield v;
}

template <typename F>
double median_ms(F f, int runs) {
    std::vector<double> times;
    for (int i = 0; i < runs; ++i) {
        auto start = std::chrono::steady_clock::now();
        f();
        auto stop = std::chrono::steady_clock::now();
        times.push_back(std::chrono::duration<double, std::milli>(stop - start).count());
    }
    std::sort(times.begin(), times.end());
    return times[runs / 2];
}

int main() {
    const int n = 1'000'000;
    const int runs = 7;

    std::vector<int> keys(n);
    std::iota(keys.begin(), keys.end(), 1);
    Bst tree{keys};

    std::uint64_t checksum = 0;  

    double manual = median_ms([&] {
        std::uint64_t sum = 0;
        for (int k : tree) sum += k;
        checksum += sum;
    }, runs);

    double coroutine = median_ms([&] {
        std::uint64_t sum = 0;
        for (int k : inorder(tree.root())) sum += k;
        checksum += sum;
    }, runs);

    std::cout << "manual iterator: " << manual << " ms\n"
              << "coroutine:       " << coroutine << " ms\n"
              << "(checksum " << checksum << ")\n";
}