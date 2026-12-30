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

#include <algorithm>
namespace 海中鱼巣 {
using namespace 定键内部;
using 基础数据::稳定码;

答 重构_任务类::初始化登记(新_基础数据集& 库, 重构_引导方式 方式) noexcept {
    return 登记_.初始化(库,方式,重构_登记种::任务,重构_登记栏::建立需求,核登记);
}

重构_登记结果 重构_任务类::发布(const 重构_登记节点& 项, const 重构_登记所有者* 主) const noexcept {
    return 登记_.办({},&项,主);
}

重构_登记定位结果 重构_任务类::按登记码定位(稳定码 点) const noexcept {
    return 登记_.定位(点,{});
}
重构_登记定位结果 重构_任务类::按建立需求查询(稳定码 据) const noexcept {
    return 登记_.定位({},据);
}
重构_登记结果 重构_任务类::按码读取(稳定码 点, const 重构_登记所有者* 主) const noexcept {
    return 登记_.办(点,nullptr,主);
}

判 重构_任务类::核登记(const 重构_登记节点& 头) {
    using 栏=重构_登记栏;
    using 种=重构_登记种;
    if (!头.核栏({栏::建立需求,栏::出处}) || 头.子项.size()!=1) return 判::材料缺失;
    auto& 虚=头.子项.front();
    if (头.数值 || 虚.类别!=种::任务虚拟存在 || 虚.数值 || !虚.子项.empty() || !虚.引用.empty())
        return 判::输入非法;
    return 判::就绪;
}
} // namespace 海中鱼巣
