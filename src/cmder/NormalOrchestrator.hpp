#pragma once

#include "CmderOrchestrator.hpp"    

namespace adas{


    class NormalOrchestrator : public CmderOrchestrator {
    public:
        ActionGroup Move(const PoseHandler& poseHandler) const noexcept override{
            ActionGroup actionGroup;
            actionGroup += OnFast(poseHandler);

            actionGroup.PushAction(GetStepAction(poseHandler));

            return actionGroup;

        }

        ActionGroup TurnLeft(const PoseHandler& poseHandler) const noexcept override{
            ActionGroup actionGroup;
            actionGroup += OnFast(poseHandler);

            if (poseHandler.IsReverse())
            {
                
                actionGroup.PushAction(ActionType::TURN_RIGHT_ACTION);
                
            }
            else
            {
                
                actionGroup.PushAction(ActionType::TURN_LEFT_ACTION);
                
            }

            return actionGroup;
        }


        ActionGroup TurnRight(const PoseHandler& poseHandler) const noexcept override{
            ActionGroup actionGroup;
            actionGroup += OnFast(poseHandler);

            if (poseHandler.IsReverse())
            {
                
                actionGroup.PushAction(ActionType::TURN_LEFT_ACTION);
            }
            else
            {

                actionGroup.PushAction(ActionType::TURN_RIGHT_ACTION);
            }

            return actionGroup;
        }

        ActionGroup TurnRound(const PoseHandler& poseHandler) const noexcept override{
            ActionGroup actionGroup;
            actionGroup += OnFast(poseHandler);

            actionGroup.PushAction(ActionType::TURN_LEFT_ACTION);
            actionGroup.PushAction(GetStepAction(poseHandler));
            actionGroup.PushAction(ActionType::TURN_LEFT_ACTION);

            return actionGroup;
        }

    protected:
        ActionType GetStepAction(const PoseHandler& poseHandler) const noexcept{
            return poseHandler.IsReverse() ? ActionType::BACKWARD_1_STEP_ACTION : ActionType::FORWARD_1_STEP_ACTION;
        }

        ActionGroup OnFast(const PoseHandler& poseHandler) const noexcept{
            if(poseHandler.IsFast()){
                return ActionGroup({GetStepAction(poseHandler)});
            }
            return ActionGroup();
        }
    };


    
}