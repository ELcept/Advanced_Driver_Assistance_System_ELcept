#include "ExecutorImpl.hpp"
#include <new>
#include <memory>

#include "Command.hpp"

namespace adas
{
    ExecutorImpl::ExecutorImpl(const Pose &pose) noexcept : poseHandler(pose) {}

    Pose ExecutorImpl::Query(void) const noexcept
    {
        return poseHandler.Query();
    }

    Executor *Executor::NewExecutor(const Pose &pose) noexcept
    {
        return new (std::nothrow) ExecutorImpl(pose);
    }

    void ExecutorImpl::Execute(const std::string &commands) noexcept
    {

        for (const auto command : commands)
        {

            std::unique_ptr<ICommand> cmder = nullptr;

            if(command == 'M'){
                cmder = std::make_unique<MoveCommand>();
            }else if(command == 'L'){
                cmder = std::make_unique<TurnLeftCommand>();
            }else if(command == 'R'){
                cmder = std::make_unique<TurnRightCommand>();
            }else if(command == 'F'){
                cmder = std::make_unique<FastCommand>();
            }


            if(cmder){
                cmder->DoOperate(poseHandler);
            }
        }

        
    }
}
