#include <gtest/gtest.h>
#include <memory>
#include <tuple>
#include "PoseEq.hpp"

namespace adas
{
    bool operator==(const Pose &lhs, const Pose &rhs)
    {
        return std::tie(lhs.x, lhs.y, lhs.heading) == std::tie(rhs.x, rhs.y, rhs.heading);
    } // 重载Pose的==用的全局函数，用于比较两个姿态最新是不是相对的
}