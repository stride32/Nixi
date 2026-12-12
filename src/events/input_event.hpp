#pragma once

#include <string>

#include <event/event.hpp>

namespace Nixi {
    class InputEvent : public Event {
    public:
        InputEvent(std::string user, std::string message) : username(user), content(message) {}
        ~InputEvent() = default;

        const std::string username;
        const std::string content; 
    };
}