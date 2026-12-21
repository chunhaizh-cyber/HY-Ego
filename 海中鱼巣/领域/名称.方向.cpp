#include "概念_名称关系类.h"
#include "../核心/容错检查.h"

#include <algorithm>
#include <map>
#include <stdexcept>

namespace 海中鱼巣 {

std::optional<std::int64_t> 概念_名称关系类::方向值(概念名称范围 范围) noexcept {
    switch (范围) {
    case 概念名称范围::正值域: return 1;
    case 概念名称范围::零值域: return 0;
    case 概念名称范围::负值域: return -1;
    default: return std::nullopt;
    }
}

新名称方向读取结果 概念_名称关系类::读取名称方向保护(
    稳定编码 N, 稳定编码 C, 稳定编码 W) const noexcept {
    using R = 概念名称关系查询状态;
    using S = 基础节点组追加状态;
    try {
        if (!有效(N) || !有效(C) || !有效(W)) return {};
        const auto 反 = 读取词条名称候选保护(W);
        if (反.状态 != R::已找到) return {反.状态};
        const 概念名称关系信息* 名 = nullptr;
        for (const auto& 行 : 反.候选组) {
            const auto* 项 = std::get_if<概念名称关系信息>(&行);
            if (!项 || 项->节点 != N) continue;
            if (名) return {R::结构不一致};
            名 = 项;
        }
        if (!名 || 名->概念节点 != C || 名->词条节点 != W
            || 名->角色 != 概念名称角色::别名 || 名->是整体名()) return {R::未找到};
        const auto 宿主 = std::ranges::find_if(反.完整保护,
            [N](const auto& 项) { return 项.结构.节点.编码 == N; });
        if (宿主 == 反.完整保护.end()) return {R::结构不一致};
        const auto 槽 = 特征概念服务_.读取先天特征类型槽(先天特征类型槽::名称对应方向);
        if (槽.状态 == 特征概念规则状态::资源失败) return {R::资源失败};
        if (槽.状态 == 特征概念规则状态::前提已变化) return {R::读取漂移};
        if (槽.状态 != 特征概念规则状态::已完成 || !槽.类型根) return {R::读取未完成};
        新名称方向读取结果 结果{R::已找到, *名, *槽.类型根, 方向值(名->范围)};
        std::map<稳定编码, std::size_t> 已收;
        for (const auto* 组 : {&反.完整保护, &槽.完整保护组}) {
            if (组->empty()) return {R::结构不一致};
            for (const auto& 项 : *组) {
                const auto [位置, 新增] = 已收.emplace(项.结构.节点.编码, 结果.完整保护.size());
                if (新增) {
                    结果.完整保护.push_back(项);
                    continue;
                }
                const auto& 旧 = 结果.完整保护[位置->second];
                if (旧.结构.节点 != 项.结构.节点 || 旧.结构.字段组 != 项.结构.字段组
                    || 旧.入向字段组 != 项.入向字段组 || 旧.出向外部关系组 != 项.出向外部关系组
                    || 旧.入向外部关系组 != 项.入向外部关系组) return {R::读取漂移};
            }
        }
        switch (全局基础数据集.核验联合节点预期(结果.完整保护)) {
        case S::已完成: break;
        case S::资源失败: return {R::资源失败};
        case S::节点不存在: case S::预期不符: return {R::读取漂移};
        default: return {R::结构不一致};
        }
        if (!结果.当前值 && !名->方向待定()) return {R::结构不一致};
        return 结果;
    } catch (const std::bad_alloc&) { return {R::资源失败}; }
      catch (const std::length_error&) { return {R::资源失败}; }
      catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取名称方向保护", L"名称方向与公用域核验发生异常。"); }
}

} // namespace 海中鱼巣
