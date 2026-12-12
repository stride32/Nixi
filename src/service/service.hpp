#pragma once

#include <event/event.hpp>

namespace Nixi {
    class Service {
    public:
        virtual ~Service() = default;

        virtual void start() = 0;
        virtual void stop() = 0;
        
        virtual void onEvent(const Event& event) = 0;
    };
}