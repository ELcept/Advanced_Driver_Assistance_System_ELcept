#include "ExecutorImpl.hpp"
#include <new>
#include <memory>

namespace adas
{
    ExecutorImpl::ExecutorImpl(const Pose &pose) noexcept : pose(pose), isFast(false) {}

    Pose ExecutorImpl::Query(void) const noexcept
    {
        return pose;
    }

    Executor *Executor::NewExecutor(const Pose &pose) noexcept
    {
        return new (std::nothrow) ExecutorImpl(pose);
    }

    void ExecutorImpl::Execute(const std::string &commands) noexcept
    {

        for (const auto command : commands)
        {

            if (command == 'M')
            {
                std::unique_ptr<MoveCommand> cmder = std::make_unique<MoveCommand>();
                cmder->DoOperate(*this);
            }

            if (command == 'L')
            {
                std::unique_ptr<TurnLeftCommand> cmder = std::make_unique<TurnLeftCommand>();
                cmder->DoOperate(*this);
            }

            if (command == 'R')
            {
                std::unique_ptr<TurnRightCommand> cmder = std::make_unique<TurnRightCommand>();
                cmder->DoOperate(*this);
            }
        }
    }
    void ExecutorImpl::Move() noexcept
    {
        if (pose.heading == 'N')
            pose.y += 1;
        else if (pose.heading == 'S')
            pose.y -= 1;
        else if (pose.heading == 'E')
            pose.x += 1;
        else if (pose.heading == 'W')
            pose.x -= 1;
    }
    void ExecutorImpl::TurnLeft() noexcept
    {
        if (pose.heading == 'N')
            pose.heading = 'W';
        else if (pose.heading == 'W')
            pose.heading = 'S';
        else if (pose.heading == 'S')
            pose.heading = 'E';
        else if (pose.heading == 'E')
            pose.heading = 'N';
    }
    void ExecutorImpl::TurnRight() noexcept
    {
        if (pose.heading == 'N')
            pose.heading = 'E';
        else if (pose.heading == 'E')
            pose.heading = 'S';
        else if (pose.heading == 'S')
            pose.heading = 'W';
        else if (pose.heading == 'W')
            pose.heading = 'N';
    }
}
