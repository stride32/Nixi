#include "application.hpp"

#include <iostream>

namespace Nixi {
    Application::Application() = default;
    Application::~Application() = default;

    void Application::run() noexcept {
        running_ = true;
        
        while (running_) {
            std::cout << "Test\n";
        }

        cleanup();
    }

    void Application::cleanup() {

    }
}