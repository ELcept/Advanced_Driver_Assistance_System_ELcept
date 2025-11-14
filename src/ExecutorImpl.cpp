#include "ExecutorImpl.hpp"
//#include <new>
//#include <memory>
//#include <unordered_map>
//#include "Command.hpp"
#include "../src/cmder/CmderFactory.hpp"
#include "../src/core/Singleton.hpp"
#include <algorithm>

namespace adas
{
    ExecutorImpl::ExecutorImpl(const Pose &pose) noexcept : poseHandler(pose) {}

    Pose ExecutorImpl::Query(void) const noexcept
    {
        return poseHandler.Query();
    }

    Executor *Executor::NewExecutor(const Pose &pose, const ExecutorType executorType) noexcept
    {
        return new (std::nothrow) ExecutorImpl(pose);
    }

    void ExecutorImpl::Execute(const std::string &commands) noexcept
    {

        
        const auto cmders = Singleton<CmderFactory>::Instance().GetCmders(commands);

        std::for_each(
            cmders.begin(),
            cmders.end(),
            [this](const Cmder& cmder) noexcept{
                cmder(poseHandler).DoOperate(poseHandler);
            }
        );

        
    }
}
