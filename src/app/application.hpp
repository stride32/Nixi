#pragma once

namespace Nixi {
    /*
    * Creates modules
    * Controls lifecycle
    */
    class Application {
    public:
        Application();
        ~Application();

        void run() noexcept; // catch all errors here, so it doesn't fucking crash and stop the program
        void cleanup() noexcept; // ^^^ the same here
    
    private:
        bool running_ = false;

        // probably shared pointers, idk.
    };
}