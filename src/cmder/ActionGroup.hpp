#pragma once

#include <list>
#include <cstdint>

#include "../src/core/PoseHandler.hpp"


namespace adas {
    enum class ActionType : uint16_t {
        FORWARD_1_STEP_ACTION = 0,
        BACKWARD_1_STEP_ACTION,
        TURN_LEFT_ACTION,
        TURN_RIGHT_ACTION,
        REVERSE_TURNIGHT_ACTION,
        REVERSE_TURNLEFT_ACTION,
        BE_FASRT_ACTION,
        BE_REVERSE_ACTION,
    };

    class ActionGroup final {
        public:
            ActionGroup(void) = default;
            explicit ActionGroup(const std::list<ActionType>& actions) noexcept;
            ~ActionGroup(void) = default;

            ActionGroup &operator+=(const ActionGroup &rhs) noexcept;
            

        public:
            void PushAction(const ActionType ActionType) noexcept;
            void DoOperate(PoseHandler& poseHandler) const noexcept;

        private:
            std::list<ActionType> actions;
    };
}