#include "概念_名称关系类.h"
#include "概念_二次特征类.h"
#include "../核心/容错检查.h"

#include <algorithm>
#include <map>
#include <utility>
#include <stdexcept>

namespace 海中鱼巣 {

// W 可以同时命名其它概念。只从属于本次比较根 C 的正式子概念读取结果。
新名称方向读取结果 概念_名称关系类::读取词义方向保护(
    稳定编码 C, 稳定编码 W) const noexcept {
    using R = 概念名称关系查询状态;
    using S = 基础节点组追加状态;
    try {
        if (!有效(C) || !有效(W) || C==W) return {};
        const auto 反 = 读取词条名称候选保护(W);
        if (反.状态!=R::已找到 && 反.状态!=R::未找到) return {反.状态};
        const auto 根=二次_.读取二次特征定义保护(C);
        using B=基础结构操作状态;
        if (根.前提已变化) return {R::读取漂移};
        if (根.状态==B::资源失败) return {R::资源失败};
        if (根.状态!=B::已完成 || !根.信息 || 根.信息->二次特征类型根节点!=C) return {R::依赖不存在};
        新名称方向读取结果 结果{R::已找到};
        std::vector<基础联合节点快照> 定义=根.预期节点组;
        // 派生定义的引用字段固定适用存在根身份。称名没有读取根的子项，
        // 创建任务会在根下增加专属概念，整棵下位集合不属于词义前提。
        if (根.信息->语言适用范围) {
            const auto id=根.信息->语言适用范围->适用存在根;
            std::erase_if(定义,[id](const auto& s){return s.结构.节点.编码==id;});
        }
        std::vector<std::pair<std::int64_t,特征概念值域>> 域;
        for (const auto 方向 : {1,0,-1})
            if (auto v=二次_.基本结果值域(*根.信息,方向)) 域.emplace_back(方向,std::move(*v));
        if (域.empty()) return {R::输入不合法};
        for (const auto& 行:反.候选组) {
            const auto* 名=std::get_if<概念名称关系信息>(&行);
            if (!名 || 名->概念节点==C || !特征概念服务_.是特征概念节点(名->概念节点)) continue;
            const auto 子=特征概念服务_.读取特征概念定义保护(名->概念节点);
            if (子.前提已变化) return {R::读取漂移};
            if (子.状态==B::资源失败) return {R::资源失败};
            if (子.状态!=B::已完成 || !子.信息) return {R::读取未完成};
            if (子.信息->类型根!=C) continue;
            定义.insert(定义.end(),子.预期节点组.begin(),子.预期节点组.end());
            for (const auto& [值,目标]:域) {
                if (子.信息->定义.值域!=目标) continue;
                if (结果.当前值 && *结果.当前值!=值) return {R::未找到};
                结果.名称=*名;
                结果.当前值=值;
            }
        }
        const auto 槽 = 特征概念服务_.读取先天特征类型槽(先天特征类型槽::名称对应方向);
        if (槽.状态 == 特征概念规则状态::资源失败) return {R::资源失败};
        if (槽.状态 == 特征概念规则状态::前提已变化) return {R::读取漂移};
        if (槽.状态 != 特征概念规则状态::已完成 || !槽.类型根) return {R::读取未完成};
        结果.类型=*槽.类型根;
        std::map<稳定编码, std::size_t> 已收;
        for (const auto* 组 : {&反.完整保护, &槽.完整保护组, &std::as_const(定义)}) {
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
        return 结果;
    } catch (const std::bad_alloc&) { return {R::资源失败}; }
      catch (const std::length_error&) { return {R::资源失败}; }
      catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取词义方向保护", L"名称方向与公用域核验发生异常。"); }
}

} // namespace 海中鱼巣
