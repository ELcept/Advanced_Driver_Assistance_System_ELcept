#pragma once

#include "Executor.hpp"
#include "Direction.hpp"

namespace adas{

    class PoseHandler
    {
        public:
            PoseHandler(const Pose &pose) noexcept ;
            PoseHandler(const PoseHandler&) = delete;  /// 禁止拷贝构造
            PoseHandler& operator=(const PoseHandler&) = delete; /// 禁止赋值操作
        

        public:
            //void Move(void) noexcept;
            void Forward(void) noexcept;
            void Backward(void) noexcept;

            void TurnLeft(void) noexcept;  
            void TurnRight(void) noexcept;

            void Fast(void) noexcept;
            void Reverse(void) noexcept;

            bool IsFast(void) const noexcept;
            bool IsReverse(void) const noexcept;

            Pose Query(void) const noexcept;
        
        private:
            Point point;
            const Direction* facing;
            bool isFast{false}; // 是否处于加速状态
            bool isReverse{false}; // 是否处于倒车状态
    };
}