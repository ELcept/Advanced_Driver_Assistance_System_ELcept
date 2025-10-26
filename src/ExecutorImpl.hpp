#pragma once
#include "Executor.hpp"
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
        Pose pose;

        bool isFast; // 是否处于加速状态

    private:
        void Move(void) noexcept;
        void TurnLeft(void) noexcept;
        void TurnRight(void) noexcept;
        void Fast(void) noexcept;

        bool IsFast(void) const noexcept;

    /*private:
        class MoveCommand final
        {
        public:
            void DoOperate(ExecutorImpl &executor) const noexcept
            {
                executor.Move();
            }
        };
        class TurnLeftCommand final
        {
        public:
            void DoOperate(ExecutorImpl &executor) const noexcept
            {
                executor.TurnLeft();
            }
        };
        class TurnRightCommand final
        {
        public:
            void DoOperate(ExecutorImpl &executor) const noexcept
            {
                executor.TurnRight();
            }
        };*/
    private:
        class ICommand{
        public:
            virtual ~ICommand() = default;
            virtual void DoOperate(ExecutorImpl& ExecutorImpl) const noexcept = 0;
        };

        class MoveCommand final : public ICommand{
        public:
            void DoOperate(ExecutorImpl &executor) const noexcept override
            {
                if(executor.IsFast()){
                    executor.Move();
                    executor.Move();
                }
                else executor.Move();
            }
        };

        class TurnLeftCommand final : public ICommand{
        public:
            void DoOperate(ExecutorImpl &executor) const noexcept override
            {
                if(executor.IsFast()){
                    executor.Move();
                    executor.TurnLeft();
                }
                else executor.TurnLeft();
            }
        };

        class TurnRightCommand final : public ICommand{
        public:
            void DoOperate(ExecutorImpl &executor) const noexcept override
            {
                if(executor.IsFast()){
                    executor.Move();
                    executor.TurnRight();
                }
                else executor.TurnRight();
            }
        }; 

        class  FastCommand final : public ICommand{
        public:
            void DoOperate(ExecutorImpl &executor) const noexcept override
            {
                executor.Fast();
            }
        };
    };
}