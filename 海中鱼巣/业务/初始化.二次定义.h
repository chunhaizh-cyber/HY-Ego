#pragma once
#include <array>

namespace 海中鱼巣 {
// 原治理应用服务与普通装配的先天词面。次序分别为根、负、零、正及负、零。
struct 装配二次声明 final {
    static constexpr std::array 服务取得词面{"服务任务数量变化量", "未新增服务任务", "新增服务任务"};
    static constexpr std::array 治理时间词面{"时间窗口余量", "时间不足", "恰好足够", "时间有余量"};
    static constexpr std::array 确认词面{"无法确认", "确认"};
};
}
