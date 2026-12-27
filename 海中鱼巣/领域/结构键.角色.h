#pragma once
#include "结构键.绑定.h"

// 领域所有者用稳定角色定位不能由值域判同的原端点。只保存引用，业务类型与适用性由调用方复核。
// 组织键和角色引用同组首次发表。既有组缺项、异主、引用漂移一律拒绝。
namespace 海中鱼巣::结构键内部 {
struct 角色项 final {
    std::string_view 标记;
    std::optional<稳定编码>* 位置;
};

inline 稳定编码 角色引用字段(bool 建立) {
    稳定编码 结果{};
    const std::array<键定义, 1> 字段{{{"HY-Ego/4030/结构角色引用/v1", &结果}}};
    return 绑定字段键(全局基础数据集, 字段, 建立) ? 结果 : 稳定编码{};
}

template<std::size_t N>
基础结构操作状态 读取角色组(const std::array<角色项, N>& 组) {
    using S = 基础结构操作状态;
    std::array<std::string_view, N> 标记;
    for (std::size_t i = 0; i < N; ++i) 标记[i] = 组[i].标记;
    const auto 读 = 读取基础结构自键(全局基础数据集, 标记);
    if (读.状态 != S::已完成) return 读.状态;
    const auto 引用字段 = 角色引用字段(false);
    if (!有效(引用字段)) return S::内部不一致;
    const auto 批 = 全局基础数据集.查询节点组完整结构(读.节点组);
    if (批.状态 != S::已完成 || 批.节点组.size() != N)
        return 批.状态 == S::资源失败 ? S::资源失败 : S::内部不一致;
    std::array<稳定编码, N> 目标{};
    for (std::size_t i = 0; i < N; ++i) {
        const auto id = 读.节点组[i];
        const auto* 位置 = 组[i].位置;
        const auto it = std::ranges::find(批.节点组, id, &基础联合节点读取项::查询节点);
        if (!位置 || it == 批.节点组.end() || !it->快照) return S::内部不一致;
        const auto& 记录 = *it->快照;
        if (记录.结构.字段组.size() != 2 || !记录.出向外部关系组.empty()
            || !记录.入向外部关系组.empty()) return S::内部不一致;
        for (const auto& f : 记录.结构.字段组) {
            if (f.字段节点 == id) continue;
            const auto* ref = std::get_if<稳定编码>(&f.内容);
            if (!ref || !有效(*ref) || 引用字段 != f.字段节点 || (*位置 && **位置 != *ref))
                return S::内部不一致;
            目标[i] = *ref;
        }
        if (!有效(目标[i])) return S::内部不一致;
    }
    for (std::size_t i = 0; i < N; ++i) *组[i].位置 = 目标[i];
    return S::已完成;
}

template<std::size_t N>
bool 登记角色组(const std::array<角色项, N>& 组) {
    const auto 引用字段 = 角色引用字段(true);
    if (!有效(引用字段)) return false;
    基础节点组追加请求 q;
    for (const auto& 项 : 组) {
        if (!项.位置 || !*项.位置 || !有效(**项.位置)) return false;
        auto& 新 = q.新节点组.emplace_back();
        新.自键标记.emplace(项.标记);
        新.字段组.push_back({引用字段, **项.位置});
    }
    if (全局基础数据集.原子追加节点组(q).状态 != 基础节点组追加状态::已完成)
        return false;
    return 读取角色组(组) == 基础结构操作状态::已完成;
}
} // namespace 海中鱼巣::结构键内部
