#include "结构.任务.h"

namespace 海中鱼巣 {
using namespace 定键内部;
using 基础数据::稳定码;
答 重构_任务类::核归属布局(const 重构_任务归属布局& 入) noexcept {
    return 受理<答>([&](答& 回) {
        回.步骤 = 步::核验;
        const std::array 身份{入.任务, 入.建立需求, 入.虚拟存在, 入.状态特征};
        if (入.反指任务 == 稳定码{} || 入.状态持有者 == 稳定码{}) { 回.状态 = 判::材料缺失; return; }
        for (const auto& 码 : 身份) if (码 == 稳定码{}) { 回.状态 = 判::材料缺失; return; }
        for (std::size_t i = 1; i < 身份.size(); ++i)
            for (std::size_t j = 0; j < i; ++j)
                if (身份[i] == 身份[j]) { 回.状态 = 判::重复; return; }
        if (入.任务 != 入.反指任务 || 入.虚拟存在 != 入.状态持有者) { 回.状态 = 判::引用冲突; return; }
        回.状态 = 判::就绪;
        回.步骤 = 步::交付;
    });
}
} // namespace 海中鱼巣
