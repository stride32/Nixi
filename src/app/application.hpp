#pragma once

#include <memory>

#include <llm/llm_service.hpp>
#include <context/context_service.hpp>
#include <orchestrator/orchestrator.hpp>

#include <boost/asio/awaitable.hpp>

using boost::asio::awaitable;

namespace Nixi {
    /*
    * Creates modules
    * Controls lifecycle
    */
    class Application {
    public:
        Application();
        ~Application();

        awaitable<void> run() noexcept; // catch all errors here, so it doesn't fucking crash and stop the program
        awaitable<void> cleanup() noexcept; // ^^^ the same here
    
    private:
        bool running_ = false;

        std::unique_ptr<Orchestrator> orchestrator_;
        std::unique_ptr<ContextService> context_service_;
        std::unique_ptr<LargeLanguageModelService> llm_service_;
    };
}