#include <cstdint>
#include <iostream>
#include "Generator.hpp"

Generator<std::uint64_t> collatz(std::uint64_t n) {
    while (n != 1) {
        co_yield n;
        n = (n % 2 == 0) ? n / 2 : 3 * n + 1;
    }
    co_yield 1;
}

int main() {
    for (auto x : collatz(7)) std::cout << x << ' ';
    std::cout << '\n';
}