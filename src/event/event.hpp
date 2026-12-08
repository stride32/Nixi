#pragma once

namespace Nixi {
    class Event {
    public:
        virtual ~Event() = 0;

        void consume() {
            consumed = true;            
        }

        bool consumed = false;
    };
}