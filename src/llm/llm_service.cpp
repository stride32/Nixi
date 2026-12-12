#include "llm_service.hpp"

namespace beast = boost::beast;
namespace http = beast::http;

namespace Nixi {
    LargeLanguageModelService::LargeLanguageModelService(std::string model) : model_(std::move(model)), context_(), work_(net::make_work_guard(context_)) {}

    LargeLanguageModelService::~LargeLanguageModelService() {
        stop();
    }

    void LargeLanguageModelService::start() {
        if (worker_.joinable()) {
            return;
        }

        worker_ = std::thread([this]() {
            context_.run();
        });
    }

    void LargeLanguageModelService::stop() {
        context_.stop();

        if (worker_.joinable()) {
            worker_.join();
        }
    }

    void LargeLanguageModelService::onEvent(const Event& event) {}

    awaitable<TokenQueue> LargeLanguageModelService::generate(std::vector<RawMessage> messages, float temperature, int top_k, int max_tokens, int max_reasoning_tokens) {
        TokenQueue stream = std::make_shared<Queue<std::string>>();

        boost::asio::co_spawn(context_, requestThread(stream, std::move(messages), temperature, top_k, max_tokens, max_reasoning_tokens), boost::asio::detached);

        co_return stream;
    }

    awaitable<void> LargeLanguageModelService::requestThread(TokenQueue stream, std::vector<RawMessage> messages, float temperature, int top_k, int max_tokens, int max_reasoning_tokens) {
        try {
            net::any_io_executor executor = co_await net::this_coro::executor;
            
            tcp::resolver resolver(executor);
            beast::tcp_stream tcp_stream(executor);

            auto endpoints = co_await resolver.async_resolve("127.0.0.1", "10743", net::use_awaitable);
            
            co_await tcp_stream.async_connect(endpoints, net::use_awaitable);
            
            nlohmann::json body;
            body["model"] = model_;
            body["messages"] = nlohmann::json::array();

            for (const RawMessage& message : messages) {
                body["messages"].push_back(message.to_json());
            }

            body["temperature"] = temperature;
            body["top_k"] = top_k;
            body["max_tokens"] = max_tokens;
            body["reasoning_effort"] = "none";
            body["stream"] = true;

            http::request<http::string_body> req{
                http::verb::post, "/v1/chat/completions", 11
            };

            req.set(http::field::host, "127.0.0.1:10743");
            req.set(http::field::content_type, "application/json");
            req.set(http::field::accept, "text/event-stream");

            req.body() = body.dump();
            req.prepare_payload();
                        
            co_await http::async_write(tcp_stream, req, net::use_awaitable);
            
            beast::flat_buffer buffer;

            http::response_parser<http::buffer_body> parser;
            parser.body_limit(boost::none);

            co_await http::async_read_header(tcp_stream, buffer, parser, net::use_awaitable);
            
            if (parser.get().result() != http::status::ok) {
                stream->clear();
                stream->put("Somebody tell Stride, there's a problem with my AI.");
                stream->complete();

                co_return;
            }

            tcp_stream.expires_never();

            std::array<char, 4096> data;
            std::string pending;

            bool finished = false;

            auto parse_line = [&finished](std::string line) -> std::optional<std::string> {
                if (!line.empty() && line.back() == '\r') {
                    line.pop_back();
                }

                if (!line.starts_with("data:")) {
                    return {};
                }

                std::string payload = line.substr(5);

                if (!payload.empty() && payload.front() == ' ') {
                    payload.erase(0, 1);
                }

                if (payload == "[DONE]") {
                    finished = true;
                    return {};
                }

                if (payload.empty()) {
                    return {};
                }

                auto json = nlohmann::json::parse(payload);

                if (!json.contains("choices") || !json["choices"].is_array() || json["choices"].empty()) {
                    return {};
                }

                const auto& choice = json["choices"][0];
                if (!choice.contains("delta") || !choice["delta"].is_object()) {
                    return {};
                }

                const auto& delta = choice["delta"];

                if (delta.contains("content") && delta["content"].is_string()) {
                    std::string content = delta["content"].get<std::string>();
                    if (!content.empty()) {
                        return content;
                    }
                }

                return {};
            };

            while (!parser.is_done() && !finished) {
                parser.get().body().data = data.data();
                parser.get().body().size = data.size();

                beast::error_code ec;

                co_await http::async_read_some(tcp_stream, buffer, parser, net::redirect_error(net::use_awaitable, ec));

                size_t received = data.size() - parser.get().body().size;

                pending.append(data.data(), received);

                while (true) {
                    size_t pos = pending.find('\n');

                    if (pos == std::string::npos) {
                        break;
                    }

                    std::string line = pending.substr(0, pos);

                    pending.erase(0, pos + 1);

                    auto token = parse_line(std::move(line));

                    if (token) {
                        stream->put(std::move(*token));
                    }

                    if (finished) {
                        break;
                    }
                }

                if (ec == http::error::need_buffer) {
                    ec = {};
                }

                if (ec) {
                    throw beast::system_error(ec);
                }

            }

            stream->complete();
            tcp_stream.close();

        } catch (const std::exception& exception) {
            std::cerr << "LLM request failed: " << exception.what() << '\n';
            stream->clear();
            stream->put("Somebody tell Stride, there's a problem with my AI.");
            stream->complete();

            co_return;
        }
    }
}