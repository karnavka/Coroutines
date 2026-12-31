#pragma once
#include <memory>
#include <vector>

struct Node {
    int key_;
    std::unique_ptr<Node> left_;
    std::unique_ptr<Node> right_;
    explicit Node(int key) : key_{key} {}
};

class InorderIterator {
public:
   explicit InorderIterator(Node* root) { push_left(root); }
    int operator*() const { return stack_.back()->key_; }                
    InorderIterator& operator++() {
    Node* n = stack_.back();       
    stack_.pop_back();
    push_left(n->right_.get());   
    return *this;
}              
   bool operator==(std::default_sentinel_t) const { return stack_.empty(); }
private:
    std::vector<Node*> stack_;
    void push_left(Node* n) {
    while (n) {
        stack_.push_back(n);
        n = n->left_.get();
    }
}
};

class Bst {
public:
    explicit Bst(const std::vector<int>& sorted)
        : root_{build(sorted, 0, static_cast<int>(sorted.size()))} {}

    Node* root() const noexcept { return root_.get(); }

    InorderIterator begin() const { return InorderIterator{root_.get()}; }
    std::default_sentinel_t end() const { return {}; }

private:
    static std::unique_ptr<Node> build(const std::vector<int>& v, int lo, int hi) {
        if (lo >= hi) return nullptr;
        int mid = lo + (hi - lo) / 2;
        auto node = std::make_unique<Node>(v[mid]);
        node->left_  = build(v, lo, mid);
        node->right_ = build(v, mid + 1, hi);
        return node;
    }

    std::unique_ptr<Node> root_;

};