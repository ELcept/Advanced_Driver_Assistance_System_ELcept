#pragma once

#include "NormalOrchestrator.hpp"

namespace adas
{

    class BusOrchestrator : public NormalOrchestrator
    {
    public:

        
        
        ActionGroup TurnLeft(const PoseHandler &poseHandler) const noexcept override
        {
            ActionGroup actionGroup;
            actionGroup += OnFast(poseHandler); 

            if (poseHandler.IsReverse() && poseHandler.IsFast())
            {
                actionGroup.PushAction(ActionType::BACKWARD_1_STEP_ACTION);
                actionGroup.PushAction(ActionType::BACKWARD_1_STEP_ACTION);
                actionGroup.PushAction(ActionType::TURN_RIGHT_ACTION);
            }
            else if (poseHandler.IsReverse())
            {
                actionGroup.PushAction(ActionType::BACKWARD_1_STEP_ACTION);
                actionGroup.PushAction(ActionType::TURN_RIGHT_ACTION);
            }
            else if (poseHandler.IsFast())
            {
                actionGroup.PushAction(ActionType::FORWARD_1_STEP_ACTION);
                actionGroup.PushAction(ActionType::FORWARD_1_STEP_ACTION);
                actionGroup.PushAction(ActionType::TURN_LEFT_ACTION);
            }
            else
            {
                actionGroup.PushAction(ActionType::FORWARD_1_STEP_ACTION);
                actionGroup.PushAction(ActionType::TURN_LEFT_ACTION);
            }

            return actionGroup;
        }

        ActionGroup TurnRight(const PoseHandler &poseHandler) const noexcept override
        {
            ActionGroup actionGroup;
            actionGroup += OnFast(poseHandler); 

            if (poseHandler.IsReverse() && poseHandler.IsFast())
            {
                actionGroup.PushAction(ActionType::BACKWARD_1_STEP_ACTION);
                actionGroup.PushAction(ActionType::BACKWARD_1_STEP_ACTION);
                actionGroup.PushAction(ActionType::TURN_LEFT_ACTION);
            }
            else if (poseHandler.IsReverse())
            {
                actionGroup.PushAction(ActionType::BACKWARD_1_STEP_ACTION);
                actionGroup.PushAction(ActionType::TURN_LEFT_ACTION);
            }
            else if (poseHandler.IsFast())
            {
                actionGroup.PushAction(ActionType::FORWARD_1_STEP_ACTION);
                actionGroup.PushAction(ActionType::FORWARD_1_STEP_ACTION);
                actionGroup.PushAction(ActionType::TURN_RIGHT_ACTION);
            }
            else
            {
                actionGroup.PushAction(ActionType::FORWARD_1_STEP_ACTION);
                actionGroup.PushAction(ActionType::TURN_RIGHT_ACTION);
            }

            return actionGroup;
        }

    protected:
        ActionGroup OnFast(const PoseHandler &poseHandler) const noexcept
        {  
            return ActionGroup();
        }
    };
}