#include "方向称名.语言服务.h"
#include "../领域/语言.方向称名.h"
#include "../领域/语言含义图.数据.h"
#include "../领域/新_词类.h"
#include <algorithm>
#include <stdexcept>

namespace 海中鱼巣 {
概念名称关系建立结果 绑定方向称名(const 新接收统一含义结果& 读回, const 新来话模式定位& p,
    概念_名称关系类& 名称, const 概念_二次特征类& 二次) {
    using S = 概念名称关系建立状态;
    using R = 概念名称关系查询状态;
    if (读回.状态 != 新语言含义采用状态::已采用 || !读回.信息) return {};
    const auto& 原 = *读回.信息;
    const auto 端 = 解码方向称名(原);
    if (!端 || !有效(原.节点) || 原.网.身份 != 原.节点 || !有效(p.前置来源节点)
        || !有效(p.来源.接收消息节点) || !有效(p.窗口) || !有效(原.说话者)
        || 原.受话者 != p.自我存在节点 || 原.来源 != p.来源
        || 原.原文材料 != p.固定文本材料 || 原.语言 != p.语言节点) return {};
    const auto W = 端->名称.节点, C = 端->比较.节点;
    for (auto id : {原.节点, W, C})
        if (!std::ranges::any_of(读回.完整保护, [id](const auto& x){return x.结构.节点.编码 == id;}))
            return {S::结构不一致};

    const auto 反 = 名称.读取词条名称候选保护(W);
    switch (反.状态) {
    case R::已找到: case R::未找到: break;
    case R::依赖不存在: case R::依赖已变化: case R::读取漂移: return {S::依赖已变化};
    case R::读取未完成: return {S::读取未完成};
    case R::工程未完成: return {S::工程未完成};
    case R::资源失败: return {S::资源失败};
    default: return {S::结构不一致};
    }
    for (const auto& 行 : 反.候选组) {
        const auto* 名 = std::get_if<概念名称关系信息>(&行);
        if (名 && 名->概念节点 == C && 名->词条节点 == W && 名->方向已确定())
            return {S::方向冲突};
    }
    return 名称.建立或取得范围名称(C, W, 概念名称范围::方向待定,
        概念名称角色::别名, 二次, 读回.完整保护);
}

namespace {
using K = 新语言知识角色种类;
using R = 新语言知识参数角色;
using C = 新语言知识角色类别;

新语言结构含义角色 名称槽(const std::string& id) {
    return {id, K::领域对象引用, R::主体, {C::正式信息节点}};
}
新语言结构含义角色 比较槽(const std::string& id) {
    return {id, K::概念引用, R::归类概念, {C::特征概念}};
}
}

void 登记方向称名表达模式(新_语言类& 语言, 新_词类& 词, 稳定编码 语种) {
    const auto FT = 词.读取已装配名称挂接类型();
    if (!FT) throw std::logic_error("direction naming feature unavailable");
    const 新表达指称 W = 新模板局部指称{"W"}, 比较 = 新模板局部指称{"C"};
    新语言含义网 网;
    网.顶层项组.push_back({{}, 新表达用途::陈述, 1});
    网.内容项组.push_back({1, 新静态含义单元{W,
        新特征值谓项{新绑定指称{新指称类别::特征类型, *FT}, 比较}},
        {}, {}, {{"方向名称", W}, {"所属比较", 比较}}});
    const 新语言结构概念定义 结构{"SC-比较方向名称-陈述", 新语言结构信息种类::特征值,
        新语言结构目的细目::陈述, {}, {名称槽("W"), 比较槽("C")}, 新语言结构来源种类::种子, 网};
    const std::string 来源 = "比较方向称名陈述";
    const auto 登记 = 语言.建立或取得结构概念(结构, 来源);
    if (登记.状态 != 新语言知识状态::已完成 || !登记.信息)
        throw std::logic_error("direction naming structure unavailable");
    const auto 读回 = 语言.获取结构概念(登记.信息->节点);
    if (读回.状态 != 新语言知识状态::已完成 || !读回.信息 || 读回.信息->节点 != 登记.信息->节点
        || 读回.信息->定义 != 结构 || !取方向称名模板角色(读回.信息->定义, *FT))
        throw std::logic_error("direction naming structure mismatch");

    using 组成 = 新语言表达组成种类;
    新语言表达模式定义 模式;
    模式.模式标识 = "比较方向.明确称名陈述";
    模式.槽位表 = {{"W"}, {"C"}};
    模式.组成项组 = {{组成::固定词面, "“", {}}, {组成::模式槽位, {}, "W"},
        {组成::固定词面, "”是表示", {}}, {组成::模式槽位, {}, "C"},
        {组成::固定词面, "比较结果的方向词。", {}}};
    模式.映射组 = {{"W", "W"}, {"C", "C"}};
    std::vector<稳定编码> 固定词;
    for (const auto& 项 : 模式.组成项组) {
        if (项.种类 != 组成::固定词面) continue;
        const auto 结果 = 词.建立或取得词条({语种, 严格UTF8字节精确规范化合同节点, 项.词面, {}});
        if (!结果.词条节点) throw std::logic_error("direction naming fixed word unavailable");
        固定词.push_back(*结果.词条节点);
    }
    const auto 发布 = 语言.建立或取得表达模式(语种, 读回.信息->节点, 模式, 来源, 词);
    if (发布.状态 != 新语言知识状态::已完成 || !发布.信息)
        throw std::logic_error("direction naming expression unavailable");
    const auto 已有 = 语言.获取表达模式(发布.信息->节点, 词);
    if (已有.状态 != 新语言知识状态::已完成 || !已有.信息 || 已有.信息->节点 != 发布.信息->节点
        || 已有.信息->语言节点 != 语种 || 已有.信息->结构概念节点 != 读回.信息->节点
        || 已有.信息->定义 != 模式 || 已有.信息->固定词条节点组 != 固定词)
        throw std::logic_error("direction naming expression mismatch");
}
}
