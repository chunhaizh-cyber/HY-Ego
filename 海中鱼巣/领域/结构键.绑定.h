#pragma once
#include "../核心/基础数据集.h"

#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include <new>

// 仅在领域所有者持锁装配时使用。各域自行固定标记和核验结构，不处理业务根或知识。
namespace 海中鱼巣::结构键内部 {
struct 键定义 final {
    std::string_view 标记;
    稳定编码* 节点;
    // 组织根的唯一自指标记由底座核同，其余登记字段由组织所有者核验。
    bool 组织根 = false;
};

inline bool 核同字段键(const 基础数据集& 数据, 稳定编码 键, std::string_view 标记) {
    const auto 读 = 数据.查询完整节点结构(键);
    if (读.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (读.状态 != 基础结构操作状态::已完成 || !读.结构
        || 读.结构->节点.编码 != 键 || 读.结构->字段组.size() != 1) return false;
    const auto& 字段 = 读.结构->字段组.front();
    const auto* 值 = std::get_if<基础值>(&字段.内容);
    const auto* 名 = 值 ? std::get_if<std::string>(&值->材料) : nullptr;
    return 字段.所属节点 == 键 && 字段.字段节点 == 键 && 名 && *名 == 标记;
}

// 适用于以既有类型字段和组内类型键唯一定位的独立组织根。
struct 组织入口 final {
    稳定编码* 根;
    稳定编码 类型字段;
    稳定编码* 类型;
};

template<class 定义, std::size_t 项数>
bool 绑定字段键(基础数据集& 数据, const std::array<定义, 项数>& 组, bool 允许建立 = true,
    std::optional<组织入口> 入口 = std::nullopt) {
    static_assert(项数 > 0);
    std::array<std::string_view, 项数> 标记;
    std::size_t 类型序 = 项数;
    稳定编码 原根{};
    if (入口) {
        if (!入口->根 || !入口->类型 || !有效(入口->类型字段)) return false;
        原根 = *入口->根;
    }
    bool 已有绑定 = 有效(原根);
    for (std::size_t i = 0; i < 项数; ++i) {
        if (!组[i].节点 || 组[i].标记.empty()) return false;
        for (std::size_t j = 0; j < i; ++j)
            if (组[i].节点 == 组[j].节点) return false;
        if (入口 && 组[i].节点 == 入口->根) return false;
        if (入口 && 组[i].节点 == 入口->类型) 类型序 = i;
        标记[i] = 组[i].标记;
        已有绑定 |= 有效(*组[i].节点);
    }
    if (入口 && 类型序 == 项数) return false;
    using S = 基础结构操作状态;
    auto 读 = 读取基础结构自键(数据, 标记);
    if (读.状态 == S::节点不存在 && !已有绑定 && 允许建立) {
        // 全组同次发表。缺一部分时，原子追加的异主同名核验会拒绝整组。
        基础节点组追加请求 请求;
        请求.新节点组.resize(项数);
        for (std::size_t i = 0; i < 项数; ++i) 请求.新节点组[i].自键标记.emplace(标记[i]);
        if (入口) {
            基础组内新节点 根;
            根.字段组.push_back({入口->类型字段, 基础组内节点引用{类型序}});
            请求.新节点组.push_back(std::move(根));
        }
        const auto 建 = 数据.原子追加节点组(请求);
        if (建.状态 == 基础节点组追加状态::资源失败) throw std::bad_alloc{};
        if (建.状态 != 基础节点组追加状态::已完成) return false;
        读 = 读取基础结构自键(数据, 标记);
        if (读.状态 == S::资源失败) throw std::bad_alloc{};
        if (建.新节点组.size() != 请求.新节点组.size() || 读.节点组.size() != 项数
            || !std::equal(读.节点组.begin(), 读.节点组.end(), 建.新节点组.begin())) return false;
        if (入口) 原根 = 建.新节点组.back();
    }
    if (读.状态 == S::资源失败) throw std::bad_alloc{};
    if (读.状态 != S::已完成 || 读.节点组.size() != 项数) return false;
    for (std::size_t i = 0; i < 项数; ++i) {
        const auto 键 = 读.节点组[i];
        if (有效(*组[i].节点) && *组[i].节点 != 键) return false;
        if constexpr (requires { 组[i].组织根; }) {
            if (组[i].组织根) continue;
        }
        if (!核同字段键(数据, 键, 标记[i])) return false;
    }
    if (入口) {
        const auto 树 = 数据.查询字段引用节点结构(读.节点组[类型序], 入口->类型字段);
        if (树.状态 == S::资源失败) throw std::bad_alloc{};
        if (树.状态 != S::已完成 || 树.来源节点组.size() != 1 || 树.引用字段组.size() != 1) return false;
        const auto 根 = 树.来源节点组.front().节点.编码;
        if (!有效(根) || (有效(原根) && 原根 != 根) || 树.引用字段组.front().所属节点 != 根
            || std::ranges::count_if(树.来源节点组.front().字段组, [&](const auto& f) {
                return f.字段节点 == 入口->类型字段;
            }) != 1 || !数据.查询目标关系(根, 基础外部关系类型::父子).empty()) return false;
        *入口->根 = 根;
    }
    for (std::size_t i = 0; i < 项数; ++i) *组[i].节点 = 读.节点组[i];
    return true;
}

// 已有正式类型唯一确定的下级组织成员不再加自键。只在明确首建或可续建时
// 允许补缺，父边与类型字段一次发表。成员自身的其它业务字段仍由原所有者校验。
inline bool 绑定下级组织成员(基础数据集& 数据, 稳定编码 上级, 稳定编码 类型字段,
    稳定编码 类型, 稳定编码& 成员, bool 仅有类型字段, bool 允许建立 = true) {
    using S = 基础结构操作状态;
    if (!有效(上级) || !有效(类型字段) || !有效(类型)) return false;
    auto 查 = 数据.查询字段引用节点结构(类型, 类型字段);
    if (查.状态 == S::资源失败) throw std::bad_alloc{};
    if (查.状态 != S::已完成) return false;
    auto 原 = 成员;
    if (查.引用字段组.empty() && 查.来源节点组.empty() && !有效(原) && 允许建立) {
        const auto 建 = 数据.原子建立节点({上级, {{类型字段, 类型}}});
        if (建.状态 == S::资源失败) throw std::bad_alloc{};
        if (建.状态 != S::已完成 || !建.节点 || !有效(*建.节点)) return false;
        原 = *建.节点;
        查 = 数据.查询字段引用节点结构(类型, 类型字段);
    }
    if (查.状态 == S::资源失败) throw std::bad_alloc{};
    if (查.状态 != S::已完成 || 查.引用字段组.size() != 1 || 查.来源节点组.size() != 1) return false;
    const auto& 结构 = 查.来源节点组.front();
    const auto n = 结构.节点.编码;
    if (!有效(n) || n == 上级 || (有效(原) && n != 原)
        || 查.引用字段组.front().所属节点 != n || (仅有类型字段 && 结构.字段组.size() != 1)
        || std::ranges::count_if(结构.字段组, [&](const auto& f) {
            return f.字段节点 == 类型字段;
        }) != 1) return false;
    const auto 父边 = 数据.查询目标关系(n, 基础外部关系类型::父子);
    if (父边.size() != 1 || 父边.front().源节点 != 上级 || 父边.front().角色或顺序 != 0)
        return false;
    成员 = n;
    return true;
}
} // namespace 海中鱼巣::结构键内部
