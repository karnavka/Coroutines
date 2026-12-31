#include <cstdint>
#include <iostream>
#include <numeric>
#include <vector>
#include "Generator.hpp"
#include "bst.hpp"

Generator<std::uint64_t> collatz(std::uint64_t n) {
    while (n != 1) {
        co_yield n;
        n = (n % 2 == 0) ? n / 2 : 3 * n + 1;
    }
    co_yield 1;
}

Generator<int> inorder(Node* node) {
    if (!node) co_return;
    for (int v : inorder(node->left_.get())) co_yield v;
    co_yield node->key_;
    for (int v : inorder(node->right_.get())) co_yield v;
}

int main() {
    // 1. Collatz
    for (auto x : collatz(7)) std::cout << x << ' ';
    std::cout << '\n';

    // 2. BST: manual iterator vs coroutine
    std::vector<int> keys(7);
    std::iota(keys.begin(), keys.end(), 1);  
    Bst tree{keys};

    for (int k : tree) std::cout << k << ' ';
    std::cout << '\n';
    for (int k : inorder(tree.root())) std::cout << k << ' ';
    std::cout << '\n';
}