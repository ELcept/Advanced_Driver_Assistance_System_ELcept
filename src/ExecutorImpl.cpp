#include "ExecutorImpl.hpp"
#include <new>
#include <memory>
#include <unordered_map>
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


            std::unordered_map<char, std::unique_ptr<ICommand>> cmderMap;
            //建立操作和指令的映射关系
            cmderMap.emplace('M', std::make_unique<MoveCommand>());
            cmderMap.emplace('L', std::make_unique<TurnLeftCommand>());
            cmderMap.emplace('R', std::make_unique<TurnRightCommand>());
            cmderMap.emplace('F', std::make_unique<FastCommand>());

            for(const auto cmd : commands){
                const auto it = cmderMap.find(cmd);

                if(it != cmderMap.end()){
                    it->second->DoOperate(poseHandler);
                }
            }

            /*std::unique_ptr<ICommand> cmder = nullptr;

            if(command == 'M'){
                cmder = std::make_unique<MoveCommand>();
            }
            else if(command == 'L'){
                cmder = std::make_unique<TurnLeftCommand>();
            }
            else if(command == 'R'){
                cmder = std::make_unique<TurnRightCommand>();
            }
            else if(command == 'F'){
                cmder = std::make_unique<FastCommand>();
            }
            else if(command == 'B'){
                cmder = std::make_unique<ReverseCommand>();
            }


            if(cmder){
                cmder->DoOperate(poseHandler);
            }*/
        

        
    }
}
