#pragma once
#include <coroutine>
#include <iterator>
#include <exception>
#include <utility>

template <typename T>
struct Generator {

struct promise_type {
T value_{}; 

void unhandled_exception() noexcept { std::terminate(); }
 Generator get_return_object() { return Generator{*this}; } 
 std::suspend_always initial_suspend() noexcept { return {}; } 
 std::suspend_always yield_value(T msg) noexcept
 {
 value_
 = std::move(msg);
 return {};
}

 void return_void() noexcept {}
 std::suspend_always final_suspend() noexcept { return {}; }
};

 std::coroutine_handle <promise_type> handle_{}; 

 explicit Generator(promise_type& p)
 : handle_{std::coroutine_handle <promise_type>::from_promise(p)} {} 

 Generator(Generator&& rhs) noexcept : handle_{std::exchange(rhs.handle_ , nullptr)} {} 

 ~Generator() noexcept 
 {
 if(handle_) { handle_.destroy(); }
 }
Generator(const Generator&) = delete;
Generator& operator=(const Generator&) = delete;

Generator& operator=(Generator&& rhs) noexcept {
    if (this != &rhs) {                            
        if (handle_) handle_.destroy();              
        handle_ = std::exchange(rhs.handle_, nullptr); 
    }
    return *this;                                  
}

struct iterator {
 std::coroutine_handle <promise_type> handle_; 

 explicit iterator(std::coroutine_handle <promise_type> h) noexcept : handle_{h} {} 

 iterator& operator++() noexcept
 {
 handle_.resume();
 return *this;
}

const T& operator*() const noexcept { return handle_.promise().value_; }
 bool operator==(std::default_sentinel_t) const noexcept { return !handle_ || handle_.done(); }
};

 iterator begin() noexcept
 {
 if(handle_) { handle_.resume(); }
 return iterator{handle_};
}

 std::default_sentinel_t end() const noexcept { return {}; }

};