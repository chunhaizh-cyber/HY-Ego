#include "关系概念类.h"
#include "新_语言类.h"

#include <algorithm>
#include <map>
#include <new>
#include <set>
#include <stdexcept>

namespace 海中鱼巣 {
namespace {

稳定编码 节点类型字段{};
稳定编码 关系概念根类型{};
稳定编码 关系概念节点类型{};
稳定编码 关系概念登记根{};
稳定编码 种子键字段{};
稳定编码 连接种类字段{};
稳定编码 边类型字段{};
稳定编码 边角色字段{};
稳定编码 owner字段{};
稳定编码 源角色字段{};
稳定编码 目标角色字段{};
稳定编码 字段键名字段{};
稳定编码 宿主角色字段{};
稳定编码 端点角色键字段{};
稳定编码 端点对象种类字段{};
稳定编码 端点序号字段{};
稳定编码 名称语言字段{};
稳定编码 名称词条字段{};
稳定编码 名称预置字段{};
稳定编码 表达语言字段{};
稳定编码 表达含义操作字段{};
稳定编码 表达预置字段{};
稳定编码 表达知识字段{};
稳定编码 槽序号字段{};
稳定编码 槽端点键字段{};
稳定编码 槽参数角色字段{};
稳定编码 槽取材投影字段{};
稳定编码 表达知识尾词字段{};
稳定编码 附加连接序号字段{};
稳定编码 陈述段序号字段{};
稳定编码 入站材料节点类型{};

bool 节点仍存在(稳定编码 n) noexcept {
    return 有效(n) && 全局基础数据集.查询节点(n).has_value();
}

bool 有唯一父(稳定编码 子, 稳定编码 父) {
    const auto 组 = 全局基础数据集.查询目标关系(子, 基础外部关系类型::父子);
    return 组.size() == 1 && 组.front().源节点 == 父 && 组.front().角色或顺序 == 0;
}

bool 类型为(稳定编码 节点, 稳定编码 类型) {
    const auto 组 = 全局基础数据集.查询字段(节点, 节点类型字段);
    if (组.size() != 1) return false;
    const auto* v = std::get_if<稳定编码>(&组.front().内容);
    return v && *v == 类型;
}

std::optional<稳定编码> 读唯一引用(稳定编码 节点, 稳定编码 字段) {
    const auto 组 = 全局基础数据集.查询字段(节点, 字段);
    if (组.size() != 1) return std::nullopt;
    const auto* v = std::get_if<稳定编码>(&组.front().内容);
    return v ? std::optional{*v} : std::nullopt;
}

std::optional<std::int64_t> 读唯一整数(稳定编码 节点, 稳定编码 字段) {
    const auto 组 = 全局基础数据集.查询字段(节点, 字段);
    if (组.size() != 1) return std::nullopt;
    const auto* 值 = std::get_if<基础值>(&组.front().内容);
    if (!值) return std::nullopt;
    const auto* n = std::get_if<std::int64_t>(&值->材料);
    return n ? std::optional{*n} : std::nullopt;
}

std::optional<std::string> 读唯一字符串(稳定编码 节点, 稳定编码 字段) {
    const auto 组 = 全局基础数据集.查询字段(节点, 字段);
    if (组.size() != 1) return std::nullopt;
    const auto* 值 = std::get_if<基础值>(&组.front().内容);
    if (!值) return std::nullopt;
    const auto* s = std::get_if<std::string>(&值->材料);
    return s ? std::optional{*s} : std::nullopt;
}




bool 结构句柄就绪() {
    return 有效(节点类型字段) && 有效(关系概念根类型) && 有效(关系概念节点类型)
        && 有效(种子键字段) && 有效(连接种类字段) && 有效(边类型字段)
        && 有效(边角色字段) && 有效(owner字段) && 有效(源角色字段)
        && 有效(目标角色字段) && 有效(字段键名字段) && 有效(宿主角色字段)
        && 有效(端点角色键字段) && 有效(端点对象种类字段) && 有效(端点序号字段)
        && 有效(名称语言字段) && 有效(名称词条字段) && 有效(名称预置字段)
        && 有效(表达语言字段) && 有效(表达含义操作字段) && 有效(表达预置字段)
        && 有效(表达知识字段) && 有效(槽序号字段) && 有效(槽端点键字段)
        && 有效(槽参数角色字段) && 有效(槽取材投影字段)
        && 有效(表达知识尾词字段) && 有效(附加连接序号字段)
        && 有效(陈述段序号字段)
        && 有效(入站材料节点类型);
}

bool 结构仍存在() {
    return 结构句柄就绪() && 节点仍存在(关系概念登记根)
        && 类型为(关系概念登记根, 关系概念根类型)
        && 有唯一父(关系概念登记根, 自然语言组织根节点);
}

std::optional<关系连接描述> 解码连接字段(稳定编码 节点) {
    const auto 种类 = 读唯一整数(节点, 连接种类字段);
    if (!种类) return std::nullopt;
    if (*种类 == static_cast<std::int64_t>(关系连接种类::外部边)) {
        关系外部边连接 e;
        const auto owner = 读唯一字符串(节点, owner字段);
        const auto 边 = 读唯一整数(节点, 边类型字段);
        const auto 角色 = 读唯一整数(节点, 边角色字段);
        const auto 源 = 读唯一字符串(节点, 源角色字段);
        const auto 目标 = 读唯一字符串(节点, 目标角色字段);
        if (!owner || !边 || !角色 || !源 || !目标) return std::nullopt;
        e.owner标识 = *owner;
        e.边类型 = static_cast<基础外部关系类型>(*边);
        e.角色或顺序 = *角色;
        e.源角色键 = *源;
        e.目标角色键 = *目标;
        return e;
    }
    if (*种类 == static_cast<std::int64_t>(关系连接种类::字段引用)) {
        关系字段引用连接 f;
        const auto owner = 读唯一字符串(节点, owner字段);
        const auto 字段 = 读唯一字符串(节点, 字段键名字段);
        const auto 宿主 = 读唯一字符串(节点, 宿主角色字段);
        const auto 目标 = 读唯一字符串(节点, 目标角色字段);
        if (!owner || !字段 || !宿主 || !目标) return std::nullopt;
        f.owner标识 = *owner;
        f.字段键名 = *字段;
        f.宿主角色键 = *宿主;
        f.目标角色键 = *目标;
        return f;
    }
    return std::nullopt;
}


关系概念读取结果 解码节点(稳定编码 节点) {
    using S = 关系概念操作状态;
    if (!有效(节点) || !节点仍存在(节点) || !类型为(节点, 关系概念节点类型)
        || !有唯一父(节点, 关系概念登记根))
        return {S::未找到, {}};
    const auto 键 = 读唯一字符串(节点, 种子键字段);
    if (!键 || 键->empty()) return {S::结构不一致, {}};
    关系概念定义 d;
    d.稳定种子键 = *键;
    auto 主连接 = 解码连接字段(节点);
    if (!主连接) return {S::结构不一致, {}};
    d.连接 = std::move(*主连接);

    std::map<std::int64_t, 关系连接描述> 附加序;
    for (const auto& 边 : 全局基础数据集.查询源关系(节点, 基础外部关系类型::父子)) {
        if (边.角色或顺序 != 4) continue; // 4=附加连接
        const auto 序 = 读唯一整数(边.目标节点, 附加连接序号字段);
        auto 连 = 解码连接字段(边.目标节点);
        if (!序 || !连 || !附加序.emplace(*序, std::move(*连)).second)
            return {S::结构不一致, {}};
    }
    for (const auto& [_, c] : 附加序) d.附加连接组.push_back(c);

    std::map<std::int64_t, 关系端点约束> 端点序;
    for (const auto& 边 : 全局基础数据集.查询源关系(节点, 基础外部关系类型::父子)) {
        if (边.角色或顺序 != 1) continue; // 1=端点子节点
        const auto 子 = 边.目标节点;
        const auto 序 = 读唯一整数(子, 端点序号字段);
        const auto 角色键 = 读唯一字符串(子, 端点角色键字段);
        const auto 种类码 = 读唯一整数(子, 端点对象种类字段);
        if (!序 || !角色键 || !种类码 || *种类码 < 1
            || *种类码 > static_cast<std::int64_t>(关系端点对象种类::语言答复))
            return {S::结构不一致, {}};
        关系端点约束 c;
        c.角色键 = *角色键;
        c.对象种类 = static_cast<关系端点对象种类>(*种类码);
        if (!端点序.emplace(*序, std::move(c)).second) return {S::结构不一致, {}};
    }
    for (const auto& [_, c] : 端点序) d.端点组.push_back(c);

    for (const auto& 边 : 全局基础数据集.查询源关系(节点, 基础外部关系类型::父子)) {
        if (边.角色或顺序 != 2) continue; // 2=名称子节点
        const auto 子 = 边.目标节点;
        const auto 语言 = 读唯一引用(子, 名称语言字段);
        const auto 词条 = 读唯一引用(子, 名称词条字段);
        const auto 预置 = 读唯一整数(子, 名称预置字段);
        if (!语言 || !词条 || !预置) return {S::结构不一致, {}};
        d.名称组.push_back({*语言, *词条, *预置 != 0});
    }
    for (const auto& 边 : 全局基础数据集.查询源关系(节点, 基础外部关系类型::父子)) {
        if (边.角色或顺序 != 3) continue; // 3=表达关联子节点
        const auto 子 = 边.目标节点;
        const auto 语言 = 读唯一引用(子, 表达语言字段);
        const auto 操作 = 读唯一整数(子, 表达含义操作字段);
        const auto 预置 = 读唯一整数(子, 表达预置字段);
        if (!语言 || !操作 || !预置) return {S::结构不一致, {}};
        关系概念表达关联 a;
        a.语言节点 = *语言;
        a.含义操作码 = *操作;
        a.预置 = *预置 != 0;
        if (const auto 尾 = 读唯一字符串(子, 表达知识尾词字段)) a.预置知识尾词 = *尾;
        for (const auto& k : 全局基础数据集.查询字段(子, 表达知识字段)) {
            const auto* n = std::get_if<稳定编码>(&k.内容);
            if (!n) return {S::结构不一致, {}};
            a.表达知识节点组.push_back(*n);
        }
        const auto 解码槽组 = [&](稳定编码 父,
            std::vector<关系表达角色槽>& 目标) -> bool {
            std::map<std::int64_t, 关系表达角色槽> 槽序;
            for (const auto& 槽边 :
                全局基础数据集.查询源关系(父, 基础外部关系类型::父子)) {
                if (槽边.角色或顺序 != 0) continue;
                const auto 槽节点 = 槽边.目标节点;
                const auto 序 = 读唯一整数(槽节点, 槽序号字段);
                const auto 端点键 = 读唯一字符串(槽节点, 槽端点键字段);
                const auto 参数 = 读唯一整数(槽节点, 槽参数角色字段);
                const auto 投影 = 读唯一整数(槽节点, 槽取材投影字段);
                if (!序 || !端点键 || !参数 || !投影) return false;
                关系表达角色槽 槽;
                槽.端点角色键 = *端点键;
                槽.参数角色码 = *参数;
                槽.投影 = static_cast<关系表达取材投影>(*投影);
                if (!槽序.emplace(*序, std::move(槽)).second) return false;
            }
            for (const auto& [_, 槽] : 槽序) 目标.push_back(槽);
            return true;
        };
        if (!解码槽组(子, a.角色槽组)) return {S::结构不一致, {}};
        std::map<std::int64_t, 关系表达陈述段> 段序;
        for (const auto& 段边 :
            全局基础数据集.查询源关系(子, 基础外部关系类型::父子)) {
            if (段边.角色或顺序 != 1) continue; // 1=陈述段
            const auto 段节点 = 段边.目标节点;
            const auto 序 = 读唯一整数(段节点, 陈述段序号字段);
            const auto 段操作 = 读唯一整数(段节点, 表达含义操作字段);
            if (!序 || !段操作 || *段操作 == 0) return {S::结构不一致, {}};
            关系表达陈述段 段;
            段.含义操作码 = *段操作;
            if (const auto 尾 = 读唯一字符串(段节点, 表达知识尾词字段))
                段.预置知识尾词 = *尾;
            for (const auto& k : 全局基础数据集.查询字段(段节点, 表达知识字段)) {
                const auto* n = std::get_if<稳定编码>(&k.内容);
                if (!n) return {S::结构不一致, {}};
                段.表达知识节点组.push_back(*n);
            }
            if (!解码槽组(段节点, 段.角色槽组)) return {S::结构不一致, {}};
            if (!段序.emplace(*序, std::move(段)).second)
                return {S::结构不一致, {}};
        }
        for (const auto& [_, 段] : 段序) a.陈述段组.push_back(段);
        d.表达关联组.push_back(std::move(a));
    }
    return {S::已读取, 关系概念信息{节点, std::move(d)}};
}





} // namespace


bool 关系概念类::已装配() const noexcept {
    std::lock_guard 锁(互斥_);
    return 已初始化_ && 结构仍存在();
}


关系概念读取结果 关系概念类::按种子键读取(const std::string& 键) const noexcept {
    using S = 关系概念操作状态;
    try {
        std::lock_guard 锁(互斥_);
        if (!已初始化_ || !结构仍存在()) return {S::依赖未就绪, {}};
        if (键.empty()) return {S::输入不合法, {}};
        for (const auto& 边 : 全局基础数据集.查询源关系(
            关系概念登记根, 基础外部关系类型::父子)) {
            if (边.角色或顺序 != 0) continue;
            auto r = 解码节点(边.目标节点);
            if (r.状态 == S::未找到) continue;
            if (r.状态 != S::已读取 || !r.信息) return {S::结构不一致, {}};
            if (r.信息->定义.稳定种子键 == 键) return r;
        }
        return {S::未找到, {}};
    } catch (...) {
        return {S::资源失败, {}};
    }
}

关系概念读取结果 关系概念类::按节点读取(稳定编码 节点) const noexcept {
    using S = 关系概念操作状态;
    try {
        std::lock_guard 锁(互斥_);
        if (!已初始化_ || !结构仍存在()) return {S::依赖未就绪, {}};
        return 解码节点(节点);
    } catch (...) {
        return {S::资源失败, {}};
    }
}

关系概念列表结果 关系概念类::列出全部() const noexcept {
    using S = 关系概念操作状态;
    try {
        std::lock_guard 锁(互斥_);
        if (!已初始化_ || !结构仍存在()) return {S::依赖未就绪, {}};
        关系概念列表结果 out;
        out.状态 = S::已读取;
        for (const auto& 边 : 全局基础数据集.查询源关系(
            关系概念登记根, 基础外部关系类型::父子)) {
            if (边.角色或顺序 != 0) continue;
            if (类型为(边.目标节点, 入站材料节点类型)) continue;
            auto r = 解码节点(边.目标节点);
            if (r.状态 != S::已读取 || !r.信息) return {S::结构不一致, {}};
            out.信息组.push_back(std::move(*r.信息));
        }
        return out;
    } catch (...) {
        return {S::资源失败, {}};
    }
}


} // namespace 海中鱼巣
