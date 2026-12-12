#include "context_service.hpp"
#include "types/raw_message.hpp"

#include <stdexcept>
#include <format>

namespace Nixi {
    ContextService::ContextService() : context_({}) {}

    ContextService::~ContextService() = default;

    void ContextService::start() {}

    void ContextService::stop() {}

    void ContextService::onEvent(const Event& event) {}

    void ContextService::push(RawMessage message) {
        context_.push_back(message);
    }

    std::optional<RawMessage> ContextService::pop() {
        if (context_.empty()) {
            return {};
        }

        RawMessage message = std::move(context_.back());

        context_.pop_back();

        return message;
    }

    std::vector<RawMessage> ContextService::get() {
        return context_;
    }

    void ContextService::remove(size_t index) {
        if (index < 0 && index >= context_.size()) {
            throw std::invalid_argument(std::format("Invalid message index: %i", index));
        }

        context_.erase(context_.begin() + index);
    }

    void ContextService::clear() {
        context_.clear();
    }
}