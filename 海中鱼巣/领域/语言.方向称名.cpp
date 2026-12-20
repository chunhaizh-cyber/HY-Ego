#include "语言.方向称名.h"
#include "新_词类.h"
#include "概念_存在类.h"
#include "概念_名称关系类.h"
#include "新_特征类.h"
#include "新_自然语言世界树类.h"
#include "概念_二次特征类.h"
#include <algorithm>
#include <limits>
#include <set>
#include <stdexcept>

namespace 海中鱼巣 {
namespace {
// 只在明确的说明结构中按有序引用找两端；物理存储顺序不决定比较方向。
struct 称名结构 {
    const 新含义内容项 *根, *命名;
    std::array<const 新含义内容项*,2> 叶{};
};
std::optional<称名结构> 定位称名(const 新语言含义网& 网) {
    if (网.顶层项组.size()!=1 || 网.顶层项组.front().表达用途!=新表达用途::陈述) return {};
    const auto 找=[&](std::int64_t id) -> const 新含义内容项* {
        const auto i=std::ranges::find(网.内容项组,id,&新含义内容项::编号);
        return i==网.内容项组.end() ? nullptr : &*i;
    };
    const auto* 根=找(网.顶层项组.front().内容引用);
    if (!根) return {};
    if (网.内容项组.size()==1) return 称名结构{根,根};
    if (网.内容项组.size()!=5 || !根->角色映射.empty() || !根->原文范围组.empty()) return {};
    const auto* 说明=std::get_if<新篇章组合>(&根->内容);
    if (!说明 || 说明->种类!=新篇章组合种类::说明 || 说明->有序子项组.size()!=2) return {};
    const auto* 名=找(说明->有序子项组[0]);
    const auto* 例=找(说明->有序子项组[1]);
    if (!名 || !例 || !名->所用知识组.empty() || !例->所用知识组.empty()
        || !例->原文范围组.empty() || !例->角色映射.empty()) return {};
    const auto* 对=std::get_if<新篇章组合>(&例->内容);
    if (!对 || 对->种类!=新篇章组合种类::并列 || 对->有序子项组.size()!=2) return {};
    const auto* 左=找(对->有序子项组[0]);
    const auto* 右=找(对->有序子项组[1]);
    if (!左 || !右 || 左==右 || !左->角色映射.empty() || !右->角色映射.empty()) return {};
    return 称名结构{根,名,{左,右}};
}
}

std::optional<std::array<std::string, 2>> 取方向称名模板角色(
    const 新语言结构概念定义& d, 稳定编码 挂接类型) {
    using K = 新语言知识角色种类;
    using R = 新语言知识参数角色;
    using C = 新语言知识角色类别;
    if (!有效(挂接类型) || d.细目 != 新语言结构目的细目::陈述 || d.操作 || !d.含义网模板) return {};
    const auto& 网 = *d.含义网模板;
    const auto 结构=定位称名(网);
    if (!结构 || 网.身份 || 网.所属语言场景) return {};
    if (结构->叶[0]) {
        if (d.种类!=新语言结构信息种类::复合含义 || d.含义角色组.size()!=4) return {};
        for (std::size_t i=0;i<2;++i) {
            const auto* 槽=std::get_if<新模板子含义槽>(&结构->叶[i]->内容);
            if (!槽 || 槽->局部角色!=(i==0 ? "P" : "Q")
                || std::ranges::find(d.含义角色组,新语言结构含义角色{槽->局部角色,
                    K::子含义引用,R::目标内容,{C::子含义}})==d.含义角色组.end()) return {};
        }
    } else if (d.种类!=新语言结构信息种类::特征值 || d.含义角色组.size()!=2) return {};
    const auto& 项=*结构->命名;
    if (项.角色映射.size()!=2) return {};
    const auto* 单元 = std::get_if<新静态含义单元>(&项.内容);
    if (!单元 || 单元->时间 || 单元->范围) return {};
    const auto* 谓项 = std::get_if<新特征值谓项>(&单元->谓项);
    if (!谓项 || 谓项->统一关系 || 谓项->特征类型 != 新表达指称{新绑定指称{新指称类别::特征类型, 挂接类型}}) return {};
    const auto* 值 = std::get_if<新表达指称>(&谓项->值);
    const auto* W = std::get_if<新模板局部指称>(&单元->主体);
    const auto* 比较 = 值 ? std::get_if<新模板局部指称>(值) : nullptr;
    if (!W || !比较 || W->局部角色.empty() || 比较->局部角色.empty()
        || W->局部角色 == 比较->局部角色
        || std::ranges::find(d.含义角色组, 新语言结构含义角色{W->局部角色, K::领域对象引用, R::主体, {C::正式信息节点}}) == d.含义角色组.end()
        || std::ranges::find(d.含义角色组, 新语言结构含义角色{比较->局部角色, K::概念引用, R::归类概念, {C::特征概念}}) == d.含义角色组.end()
        || 项.角色映射[0] != 新含义具名角色{"方向名称", 单元->主体}
        || 项.角色映射[1] != 新含义具名角色{"所属比较", *值}) return {};
    return std::array{W->局部角色, 比较->局部角色};
}


std::optional<新方向称名端> 解码方向称名(const 新接收统一含义& 采用) {
    using I = 新指称类别;
    const auto& 网 = 采用.网;
    const auto 结构=定位称名(网);
    if (!结构 || 采用.来源.原文起点 || !采用.来源.原文终点
        || 采用.来源.原文终点 > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)())) return {};
    const auto& 项=*结构->命名;
    const auto& 知识=结构->根->所用知识组;
    if (项.角色映射.size()!=2 || 项.原文范围组.size()!=2 || 知识.size()!=1 || !有效(知识.front())) return {};
    const auto* 单元 = std::get_if<新静态含义单元>(&项.内容);
    if (!单元 || 单元->时间 || 单元->范围) return {};
    const auto* 谓项 = std::get_if<新特征值谓项>(&单元->谓项);
    if (!谓项 || 谓项->统一关系) return {};
    const auto* W = std::get_if<新绑定指称>(&单元->主体);
    const auto* FT = std::get_if<新绑定指称>(&谓项->特征类型);
    const auto* 值 = std::get_if<新表达指称>(&谓项->值);
    const auto* C = 值 ? std::get_if<新绑定指称>(值) : nullptr;
    if (!W || W->类别 != I::正式信息 || !有效(W->节点) || !有效(W->范围概念)
        || !FT || FT->类别 != I::特征类型 || !有效(FT->节点) || 有效(FT->范围概念)
        || !C || C->类别 != I::概念 || !有效(C->节点) || 有效(C->范围概念)
        || 项.角色映射[0] != 新含义具名角色{"方向名称", 单元->主体}
        || 项.角色映射[1] != 新含义具名角色{"所属比较", *值}) return {};
    const auto 末 = static_cast<std::int64_t>(采用.来源.原文终点);
    const auto& a = 项.原文范围组[0];
    const auto& b = 项.原文范围组[1];
    for (const auto& 段 : 项.原文范围组)
        if (段.起始 < 0 || 段.长度 <= 0 || 段.长度 > 末 - 段.起始) return {};
    if (a.起始 < b.起始 + b.长度 && b.起始 < a.起始 + a.长度) return {};
    新方向称名端 端{知识.front(), FT->节点, *W, *C, {a,b}, {0,末}};
    if (!结构->叶[0]) return 端;
    auto& 例=端.例证.emplace();
    auto 前末=(std::max)(a.起始+a.长度,b.起始+b.长度);
    for (std::size_t i=0;i<2;++i) {
        const auto& 叶=*结构->叶[i];
        const auto* 关系=std::get_if<新关系含义单元>(&叶.内容);
        if (!关系 || !有效(关系->定义) || 叶.原文范围组.size()!=4
            || 叶.所用知识组.size()!=1 || !有效(叶.所用知识组.front())) return {};
        const auto 段=叶.原文范围组.back();
        if (段.起始<前末 || 段.长度<=0 || 段.长度>末-段.起始) return {};
        前末=段.起始+段.长度;
        const auto 参=读取特征取值外参(*关系);
        if (!参 || 有效(参->值->待求单位)) return {};
        const auto* 值=std::get_if<新类型化表达值>(&参->值->取值);
        if (!值 || !有效(值->单位) || 值->类型!=参->类型->节点
            || !std::holds_alternative<std::int64_t>(值->准确值)) return {};
        if (i==0) {
            例.类型=值->类型;
            例.单位=值->单位;
            例.关系=关系->定义;
        } else if (例.类型!=值->类型 || 例.单位!=值->单位 || 例.关系!=关系->定义
            || 例.主体[0]==参->对象->节点) return {};
        例.主体[i]=参->对象->节点;
        例.子项[i]=叶.编号;
        例.模式[i]=叶.所用知识组.front();
        例.子句[i]=段;
        例.值[i]=std::get<std::int64_t>(值->准确值);
    }
    return 端;
}

方向称名取材结果 读取方向称名指称(bool 名称槽, 稳定编码 语种, const std::string& 词面,
    const 新_词类& 词, const 概念_存在类& 存在概念, const 概念_名称关系类& 名称,
    const 新_特征类& 特征, const 新_自然语言世界树类& 世界) {
    using S = 方向称名取材状态;
    using W = 新词条保护状态;
    auto 字 = 词.按规范化词面查询保护(语种, 严格UTF8字节精确规范化合同节点, 词面);
    if (字.状态 == W::资源失败) return {S::资源失败};
    if (字.状态 == W::前提已变化) return {S::前提变化};
    if (字.状态 == W::未找到) return {S::未命中};
    if (字.状态 != W::已读取 || !字.信息 || 字.完整保护.empty()
        || 字.信息->语言节点 != 语种 || 字.信息->规范化词面 != 词面
        || 字.信息->规范化合同节点 != 严格UTF8字节精确规范化合同节点)
        throw std::logic_error("naming word evidence invalid");
    auto& 保护 = 字.完整保护;
    const auto 加入 = [&](const auto& 批) {
        if (批.empty()) throw std::logic_error("naming evidence missing");
        保护.insert(保护.end(), 批.begin(), 批.end());
    };
    if (名称槽) {
        using R = 正式结构操作状态;
        const auto 范围 = 存在概念.读取词条身份范围概念保护();
        if (范围.状态 == R::前提已变化) return {S::前提变化};
        if (范围.状态 == R::依赖未就绪) return {S::资源失败};
        if (范围.状态 != R::已读取 || !范围.信息) throw std::logic_error("word scope unavailable");
        加入(范围.完整保护组);
        return {S::已读取, {新指称类别::正式信息, 字.信息->节点, 范围.信息->节点}, std::move(保护)};
    }
    using N = 概念名称关系查询状态;
    const auto 候选 = 名称.读取词条名称候选保护(字.信息->节点);
    if (候选.状态 == N::资源失败) return {S::资源失败};
    if (候选.状态 == N::读取漂移 || 候选.状态 == N::依赖已变化) return {S::前提变化};
    if (候选.状态 == N::未找到) return {S::未命中};
    if (候选.状态 != N::已找到) throw std::logic_error("comparison name evidence invalid");
    加入(候选.完整保护);
    std::set<稳定编码> 类型组;
    for (const auto& 项 : 候选.候选组) {
        const auto* 关系 = std::get_if<概念名称关系信息>(&项);
        if (!关系 || !关系->是整体名()) continue;
        using T = 特征概念规则状态;
        const auto 类型 = 特征.读取正式特征类型保护(关系->概念节点);
        if (类型.状态 == T::资源失败) return {S::资源失败};
        if (类型.状态 == T::前提已变化) return {S::前提变化};
        if (类型.状态 == T::规则不支持 || 类型.状态 == T::值不存在 || 类型.状态 == T::材料类型不相容) continue;
        if (类型.状态 != T::已完成 || !类型.信息) throw std::logic_error("comparison dimension invalid");
        加入(类型.保护);
        类型组.insert(关系->概念节点);
    }
    if (类型组.empty()) return {S::未命中};
    if (类型组.size() != 1) return {S::多义};
    using B = 基础结构操作状态;
    const auto 比较 = 世界.按基础类型读取语言比较保护(*类型组.begin());
    if (比较.状态 == B::资源失败) return {S::资源失败};
    if (比较.前提已变化) return {S::前提变化};
    if (比较.状态 == B::节点不存在) return {S::未命中};
    if (比较.状态 != B::已完成 || !比较.信息) throw std::logic_error("comparison definition invalid");
    加入(比较.预期节点组);
    return {S::已读取, {新指称类别::概念, 比较.信息->节点}, std::move(保护)};
}
}
