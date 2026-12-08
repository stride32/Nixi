#pragma once

#include <event/event.hpp>

namespace Nixi {
    /*
    * Manages all services
    * Decides what to do on events, like input events
    */
    class Orchestrator {
    public:
        Orchestrator();
        ~Orchestrator();

        void process(const Event& event);
    };
}