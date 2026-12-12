#pragma once

#include <boost/asio/awaitable.hpp>
#include <service/service.hpp>
#include <llm/llm_service.hpp>
#include <context/context_service.hpp>
#include <event/event.hpp>
#include <events/input_event.hpp>

#include <pch.hpp>

using boost::asio::awaitable;

namespace Nixi {
    /*
    * Manages all services
    * Decides what to do on events, like input events
    */
    class Orchestrator {
    public:
        Orchestrator(LargeLanguageModelService* llm_service, ContextService* context_service);
        ~Orchestrator();

        void start();
        void stop();

        awaitable<void> process(const Event& event);

    private:
        awaitable<void> processInputEvent(const InputEvent& event);

        LargeLanguageModelService* llm_service_;
        ContextService* context_service_;
    };
}