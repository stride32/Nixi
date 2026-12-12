#pragma once

#include <condition_variable>
#include <deque>
#include <mutex>
#include <optional>
#include <stdexcept>
#include <utility>

namespace Nixi {
    template<typename T>
    class Queue {
    public:
        Queue() : completed_(false), items_() {}

        ~Queue() {
            complete();
        }

        Queue(const Queue&) = delete;
        Queue& operator=(const Queue&) = delete;

        void put(T item) {
            {
                std::lock_guard lock(mutex_);

                if (completed_) {
                    throw std::runtime_error("Cannot add items into a completed Queue.");
                }

                items_.push_back(std::move(item));
            }

            condition_.notify_one();
        }

        std::optional<T> get() {
            std::lock_guard lock(mutex_);

            if (items_.empty()) {
                return std::nullopt;
            }

            T item = std::move(items_.front());

            items_.pop_front();

            return item;
        }

        std::optional<T> wait_get() {
            std::unique_lock lock(mutex_);
            condition_.wait(lock, [this]() { return !items_.empty() || completed_; });

            if (items_.empty()) {
                return std::nullopt;
            }

            T item = std::move(items_.front());
            items_.pop_front();
            return item;
        }

        bool is_empty() const {
            std::lock_guard lock(mutex_);
            return items_.empty();
        }

        bool is_completed() const {
            std::lock_guard lock(mutex_);
            return completed_;
        }

        std::size_t count() const {
            std::lock_guard lock(mutex_);
            return items_.size();
        }

        void complete() {
            {
                std::lock_guard lock(mutex_);
                completed_ = true;
            }

            condition_.notify_all();
        }

        void clear() {
            std::lock_guard lock(mutex_);
            items_.clear();
        }

    private:
        mutable std::mutex mutex_;
        std::condition_variable condition_;
        bool completed_ = false;

        std::deque<T> items_;
    };
}