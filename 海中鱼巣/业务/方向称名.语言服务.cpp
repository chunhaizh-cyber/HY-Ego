#include "方向称名.语言服务.h"
#include "../领域/新_词类.h"
#include <algorithm>
#include <stdexcept>

namespace 海中鱼巣 {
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

std::optional<std::array<std::string, 2>> 取方向称名模板角色(
    const 新语言结构概念定义& d, 稳定编码 挂接类型) {
    if (!有效(挂接类型) || d.种类 != 新语言结构信息种类::特征值
        || d.细目 != 新语言结构目的细目::陈述 || d.操作 || !d.含义网模板
        || d.含义角色组.size() != 2) return {};
    const auto& 网 = *d.含义网模板;
    if (网.身份 || 网.所属语言场景 || 网.顶层项组.size() != 1 || 网.内容项组.size() != 1) return {};
    const auto& 顶 = 网.顶层项组.front();
    const auto& 项 = 网.内容项组.front();
    if (顶.表达用途 != 新表达用途::陈述 || 顶.内容引用 != 项.编号 || 项.角色映射.size() != 2) return {};
    const auto* 单元 = std::get_if<新静态含义单元>(&项.内容);
    if (!单元 || 单元->时间 || 单元->范围) return {};
    const auto* 谓项 = std::get_if<新特征值谓项>(&单元->谓项);
    if (!谓项 || 谓项->统一关系 || 谓项->特征类型 != 新表达指称{新绑定指称{新指称类别::特征类型, 挂接类型}}) return {};
    const auto* 值 = std::get_if<新表达指称>(&谓项->值);
    const auto* W = std::get_if<新模板局部指称>(&单元->主体);
    const auto* 比较 = 值 ? std::get_if<新模板局部指称>(值) : nullptr;
    if (!W || !比较 || W->局部角色.empty() || 比较->局部角色.empty()
        || W->局部角色 == 比较->局部角色
        || std::ranges::find(d.含义角色组, 名称槽(W->局部角色)) == d.含义角色组.end()
        || std::ranges::find(d.含义角色组, 比较槽(比较->局部角色)) == d.含义角色组.end()
        || std::ranges::find(项.角色映射, 新含义具名角色{"方向名称", 单元->主体}) == 项.角色映射.end()
        || std::ranges::find(项.角色映射, 新含义具名角色{"所属比较", *值}) == 项.角色映射.end()) return {};
    return std::array{W->局部角色, 比较->局部角色};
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
