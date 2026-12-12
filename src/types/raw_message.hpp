#pragma once

#include <string>

#include <nlohmann/json.hpp>

namespace Nixi {
    struct RawMessage {
        std::string role;
        std::string content;

        nlohmann::json to_json() const {
            return {
                {"role", role},
                {"content", content}
            };
        }
    };
}