#pragma once

#include "Executor.hpp"
#include "../src/core/PoseHandler.hpp"
#include <string>

namespace adas
{

    class ExecutorImpl final : public Executor
    {
    public:
        explicit ExecutorImpl(const Pose &pose) noexcept;

        ~ExecutorImpl() noexcept = default;

        ExecutorImpl(const ExecutorImpl &) = delete;

        ExecutorImpl &operator=(const ExecutorImpl &) = delete;

    public: // 查询当前汽车姿态
        Pose Query(void) const noexcept override;

        void Execute(const std::string &commands) noexcept override;

    private:
        PoseHandler poseHandler;
    };
        
}