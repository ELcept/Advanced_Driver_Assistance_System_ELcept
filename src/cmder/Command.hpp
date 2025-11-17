#pragma once

#include "..\src\core\PoseHandler.hpp"
#include "CmderOrchestrator.hpp"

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

        ActionGroup operator()(PoseHandler& poseHandler,const CmderOrchestrator& orchestrator) const noexcept{
            return orchestrator.Move(poseHandler);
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


        ActionGroup operator()(PoseHandler& poseHandler,const CmderOrchestrator& orchestrator) const noexcept{
            return orchestrator.TurnLeft(poseHandler);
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


        ActionGroup operator()(PoseHandler& poseHandler, const CmderOrchestrator& orchestrator) const noexcept{
            return orchestrator.TurnRight(poseHandler);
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

        ActionGroup operator()(PoseHandler &poseHandler, const CmderOrchestrator &orchestrator) const noexcept
        {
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

        ActionGroup operator()(PoseHandler &poseHandler, const CmderOrchestrator &orchestrator) const noexcept
        {
            ActionGroup actionGroup;

            actionGroup.PushAction(ActionType::BE_REVERSE_ACTION);

            return actionGroup;
        }
    };


    class TurnRoundCommand final
    {
        public:
            ActionGroup operator()(PoseHandler &poseHandler, const CmderOrchestrator &orchestrator) const noexcept
            {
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
