#include "application.hpp"

#include <iostream>
#include <memory>
#include <string>

namespace Nixi {
    Application::Application() {
        orchestrator_ = std::make_unique<Orchestrator>();
        llm_service_ = std::make_unique<LargeLanguageModelService>("gemma-4-12b-it-uncensored");
    }

    Application::~Application() = default;

    awaitable<void> Application::run() noexcept {
        llm_service_->start();

        running_ = true;
        
        while (running_) {
            std::string prompt;

            std::cout << ">>> ";
            std::cin >> prompt;

            RawMessage message{
                .role = "user",
                .content = prompt
            };

            std::vector<RawMessage> messages;
            messages.emplace_back(std::move(message));

            TokenQueue stream = co_await llm_service_->generate(messages, 0.9, 80, 64, 32);

            while (auto item = stream->wait_get()) {
                if (item == "") {
                    continue;
                }

                std::cout << *item << std::flush;
            }

            std::cout << '\n';
        }

        co_await cleanup();
    }

    awaitable<void> Application::cleanup() noexcept {
        llm_service_->stop();

        co_return;
    }
}