#include "application.hpp"
#include "events/input_event.hpp"

#include <iostream>
#include <memory>
#include <string>

namespace Nixi {
    Application::Application() {
        llm_service_ = std::make_unique<LargeLanguageModelService>("gemma-4-12b-it-uncensored");
        context_service_ = std::make_unique<ContextService>();

        orchestrator_ = std::make_unique<Orchestrator>(llm_service_.get(), context_service_.get());
    }

    Application::~Application() = default;

    awaitable<void> Application::run() noexcept {
        orchestrator_->start();
        running_ = true;
        
        while (running_) {
            std::string prompt;

            std::cout << ">>> ";
            std::cin >> prompt;

            InputEvent event("Franek", prompt);

            co_await orchestrator_->process(event);
        }

        co_await cleanup();
    }

    awaitable<void> Application::cleanup() noexcept {
        orchestrator_->stop();

        co_return;
    }
}