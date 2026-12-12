#pragma once

#include <optional>

#include <service/service.hpp>
#include <event/event.hpp>
#include <types/raw_message.hpp>

namespace Nixi {
    class ContextService : public Service {
    public:
        ContextService();
        ~ContextService() override;

        void start() override;
        void stop() override;
        void onEvent(const Event& event) override;

        void push(RawMessage message);
        std::optional<RawMessage> pop();
        std::vector<RawMessage> get();
        
        void remove(size_t index);
        void clear();

    public:
        std::vector<RawMessage> context_;
    };
}