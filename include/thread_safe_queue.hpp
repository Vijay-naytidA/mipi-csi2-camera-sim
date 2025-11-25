#pragma once
#include <queue>
#include <mutex>
#include <condition_variable>

template<typename T>
class ThreadSafeQueue {
public:
    ThreadSafeQueue(size_t maxSize) : maxSize_(maxSize) {}

    void push(const T& value) {
        std::unique_lock<std::mutex> lock(mtx_);
        condNotFull_.wait(lock, [this]() { return queue_.size() < maxSize_ || stop_; });
        if (stop_) return;
        queue_.push(value);
        condNotEmpty_.notify_one();
    }

    bool pop(T& value) {
        std::unique_lock<std::mutex> lock(mtx_);
        condNotEmpty_.wait(lock, [this]() { return !queue_.empty() || stop_; });
        if (queue_.empty()) return false;
        value = std::move(queue_.front());
        queue_.pop();
        condNotFull_.notify_one();
        return true;
    }

    void stop() {
        std::lock_guard<std::mutex> lock(mtx_);
        stop_ = true;
        condNotEmpty_.notify_all();
        condNotFull_.notify_all();
    }

private:
    std::queue<T> queue_;
    std::mutex mtx_;
    std::condition_variable condNotEmpty_;
    std::condition_variable condNotFull_;
    size_t maxSize_;
    bool stop_ = false;
};

