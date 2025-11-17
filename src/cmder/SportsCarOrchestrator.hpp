#pragma once

  
#include "NormalOrchestrator.hpp"

namespace adas{

    class SportsCarOrchestrator : public NormalOrchestrator {
    public:
        ActionGroup Move(const PoseHandler& poseHandler) const noexcept override{
            ActionGroup actionGroup;
            actionGroup += OnFast(poseHandler);
            actionGroup += OnFast(poseHandler);

            if (poseHandler.IsReverse())
            {
                actionGroup.PushAction(ActionType::BACKWARD_1_STEP_ACTION);
                actionGroup.PushAction(ActionType::BACKWARD_1_STEP_ACTION);
            }
            else
            {
                actionGroup.PushAction(ActionType::FORWARD_1_STEP_ACTION);
                actionGroup.PushAction(ActionType::FORWARD_1_STEP_ACTION);
            }

            return actionGroup;
        }

        ActionGroup TurnLeft(const PoseHandler& poseHandler) const noexcept override{
            ActionGroup actionGroup;
            actionGroup += OnFast(poseHandler); 

            if (poseHandler.IsReverse())
            {
                actionGroup.PushAction(ActionType::TURN_RIGHT_ACTION);
                actionGroup.PushAction(ActionType::BACKWARD_1_STEP_ACTION);
            }
            else
            {
                actionGroup.PushAction(ActionType::TURN_LEFT_ACTION);
                actionGroup.PushAction(ActionType::FORWARD_1_STEP_ACTION);
            }

            return actionGroup;
        }

        ActionGroup TurnRight(const PoseHandler& poseHandler) const noexcept override{
            ActionGroup actionGroup;
            actionGroup += OnFast(poseHandler); // 判断是否加速状态

            if (poseHandler.IsReverse())
            {

                actionGroup.PushAction(ActionType::TURN_LEFT_ACTION);
                actionGroup.PushAction(ActionType::BACKWARD_1_STEP_ACTION);
            }
            else
            {
                actionGroup.PushAction(ActionType::TURN_RIGHT_ACTION);
                actionGroup.PushAction(ActionType::FORWARD_1_STEP_ACTION);
            }

            return actionGroup;
        }

    protected:
        ActionType GetStepAction(const PoseHandler &poseHandler) const noexcept
        {
            return poseHandler.IsReverse() ? ActionType::BACKWARD_1_STEP_ACTION : ActionType::FORWARD_1_STEP_ACTION;
        }

    
        ActionGroup OnFast(const PoseHandler &poseHandler) const noexcept
        {
            if (poseHandler.IsFast())
            {
                return ActionGroup({GetStepAction(poseHandler)});
            }
            return ActionGroup();
        }
    };
}