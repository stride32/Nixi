#include "orchestrator.hpp"

#include <stdexcept>
#include <sstream>
#include <format>

#include <events/input_event.hpp>

namespace Nixi {
    Orchestrator::Orchestrator(LargeLanguageModelService* llm_service, ContextService* context_service) : llm_service_(llm_service), context_service_(context_service) {}

    Orchestrator::~Orchestrator() {}

    void Orchestrator::start() {
        llm_service_->start();
        context_service_->start();
    }

    void Orchestrator::stop() {
        llm_service_->stop();
        context_service_->stop();
    }

    awaitable<void> Orchestrator::process(const Event& event) {
        if (typeid(event) == typeid(InputEvent)) {
            const InputEvent& input = dynamic_cast<const InputEvent&>(event);
        
            co_await processInputEvent(input);

        } else {
            throw std::runtime_error("Invalid event.");
        }
    }

    awaitable<void> Orchestrator::processInputEvent(const InputEvent& event) {
        RawMessage message{
            .role = "user",
            .content = std::format("{}: {}", event.username, event.content)
        };

        context_service_->push(message);

        TokenQueue stream = co_await llm_service_->generate(context_service_->get(), 0.9, 80, 64, 32);

        std::stringstream response;

        while (auto item = stream->wait_get()) {
            if (item == "") {
                continue;
            }

            response << *item;
        }

        RawMessage response_message{
            .role = "assistant",
            .content = response.str(),
        };

        context_service_->push(response_message);

        std::cout << response.str() << '\n';
    }
}