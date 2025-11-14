#pragma once

#include "..\src\core\PoseHandler.hpp"
#include "..\src\cmder\ActionGroup.hpp"

#include <functional>

namespace adas{
    /*class ICommand
    {
    public:
        virtual ~ICommand() = default;
        virtual void DoOperate(PoseHandler &poseHandler) const noexcept = 0;
    };*/

    class MoveCommand final
    {
    public:
        //version with inheritance
        /*void DoOperate(PoseHandler &poseHandler) const noexcept override
        {
            if (poseHandler.IsFast())
            {
                poseHandler.Move();

            }

                poseHandler.Move();
        }*/

        //version with std::function
        /*const std::function<void(PoseHandler &)> DoOperate = [](PoseHandler& poseHandler) noexcept
        {
            if (poseHandler.IsFast())
            {
                poseHandler.Move();
            }

                poseHandler.Move();
        };*/

        //version with operator()
        /*void operator()(PoseHandler &poseHandler) const noexcept
        {
            if (poseHandler.IsFast())
            {
                if(poseHandler.IsReverse()){
                    poseHandler.Backward();
                }
                else{
                    poseHandler.Forward();
                }
                
            }

            if(poseHandler.IsReverse()){
                poseHandler.Backward();
            }
            else{
                poseHandler.Forward();
            }

            
        }*/

        ActionGroup operator()(PoseHandler& poseHandler) const noexcept{
            ActionGroup actionGroup;

            const auto action = poseHandler.IsReverse() ? ActionType::BACKWARD_1_STEP_ACTION : ActionType::FORWARD_1_STEP_ACTION;   

            if(poseHandler.IsFast()){
                actionGroup.PushAction(action);
            }

            actionGroup.PushAction(action);

            return actionGroup;
        }


    };

    class TurnLeftCommand final
    {
    public:
        /*const std::function<void(PoseHandler &)> DoOperate = [](PoseHandler &poseHandler) noexcept
        {
            if (poseHandler.IsFast())
            {
                poseHandler.Move();
            }

            poseHandler.TurnLeft();
        };*/

        /*void operator()(PoseHandler &poseHandler) const noexcept
        {
            if (poseHandler.IsFast())
            {
                if (poseHandler.IsReverse())
                {
                    poseHandler.Backward();
                    poseHandler.TurnRight();
                }
                else
                {
                    poseHandler.Forward();
                    poseHandler.TurnLeft();
                }
            }
            else
            {
                if (poseHandler.IsReverse())
                {
                    poseHandler.TurnRight();
                }
                else
                {
                    poseHandler.TurnLeft();
                }
            }
        }*/


        ActionGroup operator()(PoseHandler& poseHandler) const noexcept{
            ActionGroup actionGroup;

            const auto turnAction = poseHandler.IsReverse() ? ActionType::TURN_RIGHT_ACTION : ActionType::TURN_LEFT_ACTION;
            const auto moveAction = poseHandler.IsReverse() ? ActionType::BACKWARD_1_STEP_ACTION : ActionType::FORWARD_1_STEP_ACTION;

            if(poseHandler.IsFast()){
                actionGroup.PushAction(moveAction);
            }

            actionGroup.PushAction(turnAction);

            return actionGroup;
        }
    };

    class TurnRightCommand final
    {
    public:
       /*const std::function<void(PoseHandler &)> DoOperate = [](PoseHandler &poseHandler) noexcept
        {
            if (poseHandler.IsFast())
            {
                poseHandler.Move();
            }

            poseHandler.TurnRight();
        };*/


        /*void operator()(PoseHandler &poseHandler) const noexcept
        {
            if(poseHandler.IsFast()){
                if(poseHandler.IsReverse()){
                    poseHandler.Backward();
                    poseHandler.TurnLeft();
                }
                else{
                    poseHandler.Forward();
                    poseHandler.TurnRight();
                }
                
                
            }
            else{
                if(poseHandler.IsReverse()){
                    poseHandler.TurnLeft();
                }
                else{
                    poseHandler.TurnRight();
                }
            }

            
            
        }*/


        ActionGroup operator()(PoseHandler& poseHandler) const noexcept{
            ActionGroup actionGroup;

            const auto turnAction = poseHandler.IsReverse() ? ActionType::TURN_LEFT_ACTION : ActionType::TURN_RIGHT_ACTION;
            const auto moveAction = poseHandler.IsReverse() ? ActionType::BACKWARD_1_STEP_ACTION : ActionType::FORWARD_1_STEP_ACTION;

            if(poseHandler.IsFast()){
                actionGroup.PushAction(moveAction);
            }

            actionGroup.PushAction(turnAction);

            return actionGroup;
        }
    };

    class FastCommand final
    {
    public:
        /*const std::function<void(PoseHandler &)> DoOperate = [](PoseHandler &poseHandler) noexcept
        {
            

            poseHandler.Fast();
        };*/

        /*void operator()(PoseHandler &poseHandler) const noexcept
        {
            poseHandler.Fast();
        }*/

        ActionGroup operator()(PoseHandler& poseHandler) const noexcept{
            ActionGroup actionGroup;

            actionGroup.PushAction(ActionType::BE_FASRT_ACTION);

            return actionGroup;
        }
    };

    class ReverseCommand final
    {
    public:

        /*void operator()(PoseHandler &poseHandler) const noexcept
        {
            poseHandler.Reverse();
        }*/


        ActionGroup operator()(PoseHandler& poseHandler) const noexcept{
            ActionGroup actionGroup;

            actionGroup.PushAction(ActionType::BE_REVERSE_ACTION);

            return actionGroup;
        }
    };


    class TurnRoundCommand final
    {
        public:
            ActionGroup operator()(PoseHandler& poseHandler) const noexcept{
                if(poseHandler.IsReverse()){
                    return ActionGroup();
                }
                else{
                    if(poseHandler.IsFast()){
                        return ActionGroup({
                            ActionType::FORWARD_1_STEP_ACTION,
                            ActionType::TURN_LEFT_ACTION,
                            ActionType::FORWARD_1_STEP_ACTION,
                            ActionType::TURN_LEFT_ACTION,
                        });
                    
                    }
                    else{
                        return ActionGroup({
                            ActionType::TURN_LEFT_ACTION,
                            ActionType::FORWARD_1_STEP_ACTION,
                            ActionType::TURN_LEFT_ACTION,
                        });
                    }
                }
            }
    };
}
