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
                poseHandler.Move();
            }

            poseHandler.Move();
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
                poseHandler.Move();
            }

            poseHandler.TurnLeft();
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
            if (poseHandler.IsFast())
            {
                poseHandler.Move();
            }

            poseHandler.TurnRight();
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
};
