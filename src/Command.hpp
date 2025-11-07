#pragma once

#include "PoseHandler.hpp"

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
        void operator()(PoseHandler &poseHandler) const noexcept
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

        void operator()(PoseHandler &poseHandler) const noexcept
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


        void operator()(PoseHandler &poseHandler) const noexcept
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

            
            
        }
    };

    class FastCommand final
    {
    public:
        /*const std::function<void(PoseHandler &)> DoOperate = [](PoseHandler &poseHandler) noexcept
        {
            

            poseHandler.Fast();
        };*/

        void operator()(PoseHandler &poseHandler) const noexcept
        {
            poseHandler.Fast();
        }
    };

    class ReverseCommand final
    {
    public:

        void operator()(PoseHandler &poseHandler) const noexcept
        {
            poseHandler.Reverse();
        }
    };
}
