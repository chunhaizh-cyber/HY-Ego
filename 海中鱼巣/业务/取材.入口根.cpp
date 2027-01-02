#include "取材.入口根.h"
#include <set>

namespace 海中鱼巣 {
重构_入口根结果 重构_核验入口根(新_基础数据集& 库, const 基础数据::库标识& 库号,
    const 基础数据::打开结果& 开, const 重构_概念类& 概念, const 重构_场景类& 场景, 重构_入口范围 范围) noexcept {
    using namespace 基础数据;
    using 判 = 重构_结构结论;
    using 步 = 重构_入口端点;
    重构_入口根结果 回;
    auto 拒 = [&](判 因) noexcept {
        重构_结构回执 误;
        误.状态 = 因;
        if (回.端点 != 步::开库) 误.步骤 = 重构_结构步骤::核验;
        回.回执 = std::move(误);
        return std::move(回);
    };
    try {
        if (开.结果状态 != 结论::已打开) {
            auto& 误 = std::get<重构_结构回执>(回.回执);
            误.底座 = static_cast<const 回执&>(开);
            误.状态 = 定键内部::映射失败(开.结果状态);
            return 回;
        }
        const bool 建 = 开.用途 == 意图::首建;
        const bool 外设 = 范围 == 重构_入口范围::含外设;
        if ((!外设 && 范围 != 重构_入口范围::首三世界) || (!建 && 开.用途 != 意图::重开) ||
            库号 == 库标识{}) return 拒(判::输入非法);
        if (开.原库 != 库号) return 拒(判::引用冲突);
        if (建 && (开.已核收 || 开.入口根)) return 拒(判::损坏);
        if (!建 && (!开.已核收 || !开.入口根 || *开.入口根 == 稳定码{})) return 拒(判::材料缺失);

        重构_根读证 证(库);
        回.端点 = 步::本体;
        auto 本 = 概念.参加四根核验(证);
        if (!本.根组) { 回.回执 = std::move(static_cast<重构_概念回执&>(本)); return 回; }
        回.端点 = 步::世界;
        auto 组 = 场景.参加世界根核验(证, 外设);
        if (!组.信息) { 回.回执 = std::move(static_cast<重构_结构回执&>(组)); return 回; }
        if (组.信息->外设.has_value() != 外设) return 拒(判::内部不一致);
        回.端点 = 步::原码;
        const auto& 表 = *组.信息;
        const auto 根 = 表.现实.全局根;
        if (!建 && *开.入口根 != 根.编码) return 拒(判::引用冲突);
        std::set<稳定码> 见{根.编码};
        for (const auto& 项 : *本.根组)
            if (!见.insert(项.身份.编码).second) return 拒(判::重复);
        const std::array<const 重构_世界根信息*, 4> 角色{
            &表.现实, &表.自然语言, &表.内部治理, 外设 ? &*表.外设 : nullptr};
        for (const auto* 端 : 角色) {
            if (!端) continue;
            const auto& 项 = *端;
            if (项.全局根.编码 != 根.编码 || 项.场景.编码 != 项.身份.存在.编码 ||
                项.身份.存在根 != 本.根组->front().身份.编码) return 拒(判::引用冲突);
            // 使用场景所有者交付的同组身份，类型、挂接边、根场景均须独立且非空。
            if (!见.insert(项.类型.编码).second || !见.insert(项.挂接).second ||
                !见.insert(项.场景.编码).second) return 拒(判::重复);
        }
        if (见.contains(稳定码{})) return 拒(判::损坏);
        回.端点 = 步::同根;
        auto 核 = 证.复核();
        const bool 齐 = 核.状态 == 判::已读;
        回.回执 = std::move(核);
        if (!齐) return 回;
        回.信息.emplace(重构_入口根信息{*本.根组, 根, std::move(*组.信息), 开.用途});
        回.端点 = 步::交付;
        return 回;
    } catch (const std::bad_alloc&) { return 拒(判::资源失败); }
    catch (const std::length_error&) { return 拒(判::资源失败); }
    catch (...) { return 拒(判::内部不一致); }
}
} // namespace 海中鱼巣
