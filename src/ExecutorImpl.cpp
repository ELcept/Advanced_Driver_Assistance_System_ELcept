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

        std::unordered_map<char, std::function<void(PoseHandler & PoseHandler)>> cmderMap{
            // 建立操作和指令的映射关系
            /*MoveCommand moveCommand;
            cmderMap.emplace('M', moveCommand.DoOperate);

            TurnLeftCommand turnLeftCommand;
            cmderMap.emplace('L', turnLeftCommand.DoOperate);

            TurnRightCommand turnRightCommand;
            cmderMap.emplace('R', turnRightCommand.DoOperate);

            FastCommand fastCommand;
            cmderMap.emplace('F', fastCommand.DoOperate);*/

            /*cmderMap.emplace('M', MoveCommand());
            cmderMap.emplace('L', TurnLeftCommand());
            cmderMap.emplace('R', TurnRightCommand());
            cmderMap.emplace('F', FastCommand());*/

            {'M', MoveCommand()},
            {'L', TurnLeftCommand()},
            {'R', TurnRightCommand()},
            {'F', FastCommand()},
            {'B', ReverseCommand()}
        };

        for (const auto cmd : commands)
        {
            const auto it = cmderMap.find(cmd);

            if (it != cmderMap.end())
            {
                it->second(poseHandler);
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
