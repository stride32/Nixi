#pragma once

#include <queue/queue.hpp>
#include <service/service.hpp>
#include <types/raw_message.hpp>

#include <pch.hpp>

namespace net = boost::asio;

using tcp = net::ip::tcp;
using boost::asio::awaitable;

namespace Nixi {
    using TokenQueue = std::shared_ptr<Queue<std::string>>;

    class LargeLanguageModelService : public Service {
    public:
        LargeLanguageModelService(const std::string& model);
        ~LargeLanguageModelService() override;

        void start() override;
        void stop() override;
        
        void onEvent(const Event& event) override;

        awaitable<TokenQueue> generate(std::vector<RawMessage> messages, float temperature, int top_k, int max_tokens, int max_reasoning_tokens);

    private:
        awaitable<void> requestThread(TokenQueue stream, std::vector<RawMessage> messages, float temperature, int top_k, int max_tokens, int max_reasoning_tokens);

        const std::string& model_;

        net::io_context context_;
        net::executor_work_guard<net::io_context::executor_type> work_;

        std::thread worker_;
    };
}