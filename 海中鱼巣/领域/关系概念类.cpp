#include "关系概念类.h"
#include "新_语言类.h"

#include "../核心/基础数据集.h"
#include <array>
#include <initializer_list>

#include <type_traits>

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


namespace 海中鱼巣 {
namespace {

using RS = 统一关系状态;
using AS = 基础节点组追加状态;
using BS = 基础结构操作状态;

using 选择器 = 统一关系选择器;
using 信息类型 = 统一关系信息类型;
struct 基础选择器规格 final {
    选择器 契约;
    std::string_view 自键;
    信息类型 输入, 输出;
    std::int64_t 输出最小, 输出最大;
};
constexpr std::array 基础选择器规格组{
    基础选择器规格{选择器::存在直接组成, "7280/存在/直接组成保护", 信息类型::存在, 信息类型::存在, 0, -1},
    基础选择器规格{选择器::顶层特征持有, "7280/存在/顶层特征持有保护", 信息类型::存在, 信息类型::特征实例, 0, -1},
    基础选择器规格{选择器::实例正式类型, "7280/特征/正式类型保护", 信息类型::特征实例, 信息类型::正式特征类型, 1, 1},
    基础选择器规格{选择器::直接I64当前准确值, "7280/特征/直接I64当前值保护", 信息类型::特征实例, 信息类型::带单位I64, 0, 1},
    基础选择器规格{选择器::语言问题实际答复消息, "7280/语言/问题实际答复消息", 信息类型::语言问题, 信息类型::消息, 0, 1}
};
const 基础选择器规格& 选择器规格(选择器 契约) {
    const auto it = std::ranges::find(基础选择器规格组, 契约, &基础选择器规格::契约);
    if (it == 基础选择器规格组.end()) throw RS::未支持;
    return *it;
}
选择器 读取选择器(std::string_view 自键) {
    const auto it = std::ranges::find(基础选择器规格组, 自键, &基础选择器规格::自键);
    if (it == 基础选择器规格组.end()) throw RS::未支持;
    return it->契约;
}
constexpr std::string_view 语言类型键 = "HY-Ego/1100/语言结构/节点类型字段/v1";
constexpr std::string_view 前缀 = "HY-Ego/7280/统一关系/";
enum 键号 : std::size_t {
    根型, 基础型, 复合型, 角色型, 子项型, 映射型, 位置键, 类别键, 可见键,
    最小键, 最大键, 选择器键, 源键, 目标键, 子关系键, 子位键, 本位键, 唯一见证键, 键数
};
constexpr std::array<std::string_view, 键数> 后缀{
    "类型/登记根", "类型/基础定义", "类型/复合定义", "类型/参数角色", "类型/复合子项",
    "类型/参数映射", "字段/角色逻辑位置", "字段/角色信息类别", "字段/角色可见性",
    "字段/最小基数", "字段/最大基数", "字段/基础选择器", "字段/源角色", "字段/目标角色",
    "字段/子关系R", "字段/子参数角色", "字段/本定义参数角色", "字段/唯一见证角色位"
};

void 需(bool 条件, RS 失败 = RS::结构不一致) {
    if (!条件) throw 失败;
}

class 关系结构读取 final {
public:


    const 基础联合节点快照& 取(稳定编码 节点) {
        if (const auto p = 保护_.find(节点); p != 保护_.end()) return p->second;
        需(有效(节点));
        auto r = 全局基础数据集.查询节点组完整结构({节点});
        if (r.状态 == BS::资源失败) throw RS::资源失败;
        if (r.状态 == BS::节点不存在) throw RS::身份不存在;
        需(r.状态 == BS::已完成 && r.节点组.size() == 1 && r.节点组.front().查询节点 == 节点);
        auto& 项 = r.节点组.front().快照;
        需(项.has_value(), RS::身份不存在);
        return 保护_.emplace(节点, std::move(*项)).first->second;
    }

    std::optional<稳定编码> 自键(std::string_view 文本) {
        const std::array 项{文本};
        const auto r = 读取基础结构自键(全局基础数据集, 项);
        if (r.状态 == BS::节点不存在) return {};
        if (r.状态 == BS::资源失败) throw RS::资源失败;
        需(r.状态 == BS::已完成 && r.节点组.size() == 1);
        const auto id = r.节点组.front();
        const auto& 快照 = 取(id);
        const auto f = std::ranges::find(快照.结构.字段组, id, &基础字段关系::字段节点);
        需(f != 快照.结构.字段组.end()
            && f->内容 == 基础字段内容{基础值{std::string(文本)}}, RS::前提已变化);
        return id;
    }

    std::vector<基础联合节点快照> 读据() const {
        std::vector<基础联合节点快照> r;
        r.reserve(保护_.size());
        for (const auto& [_, 项] : 保护_) r.push_back(项);
        return r;
    }

private:
    std::map<稳定编码, 基础联合节点快照> 保护_;
};

template<class T>
T 节点字段(const 基础联合节点快照& 材料, 稳定编码 键) {
    const 基础字段关系* 结果 = nullptr;
    for (const auto& 项 : 材料.结构.字段组) {
        if (项.字段节点 != 键) continue;
        需(!结果);
        结果 = &项;
    }
    需(结果 != nullptr);
    if constexpr (std::is_same_v<T, 稳定编码>) {
        const auto* p = std::get_if<T>(&结果->内容);
        需(p && 有效(*p));
        return *p;
    } else {
        const auto* v = std::get_if<基础值>(&结果->内容);
        const auto* p = v ? std::get_if<T>(&v->材料) : nullptr;
        需(p != nullptr);
        return *p;
    }
}


void 核已知字段(const 基础联合节点快照& 材料,
    std::initializer_list<稳定编码> 允许, bool 可有自键 = false) {
    std::set<稳定编码> 已见;
    for (const auto& f : 材料.结构.字段组) {
        const bool 自键 = 可有自键 && f.字段节点 == 材料.结构.节点.编码;
        需((自键 || std::find(允许.begin(), 允许.end(), f.字段节点) != 允许.end())
            && 已见.insert(f.字段节点).second);
    }
    for (auto k : 允许) 需(已见.contains(k));
}

std::vector<稳定编码> 组织子节点(const 基础联合节点快照& 父) {
    std::set<稳定编码> 已见;
    for (const auto& 边 : 父.出向外部关系组) {
        if (边.类型 != 基础外部关系类型::父子 || 边.角色或顺序 != 0) continue;
        需(边.源节点 == 父.结构.节点.编码 && 有效(边.目标节点)
            && 边.目标节点 != 边.源节点 && 已见.insert(边.目标节点).second);
    }
    return {已见.begin(), 已见.end()};
}

void 核组织父(const 基础联合节点快照& 子, 稳定编码 父) {
    std::size_t n = 0;
    for (const auto& 边 : 子.入向外部关系组) {
        if (边.类型 != 基础外部关系类型::父子) continue;
        需(边.角色或顺序 == 0 && 边.源节点 == 父 && 边.目标节点 == 子.结构.节点.编码);
        ++n;
    }
    需(n == 1);
}

struct 关系键组 final {
    稳定编码 类型字段;
    std::array<稳定编码, 键数> 键{};
    std::optional<稳定编码> 登记根;
};

关系键组 定位键组(关系结构读取& 读) {
    关系键组 r;
    const auto 类型 = 读.自键(语言类型键);
    需(类型.has_value(), RS::依赖未就绪);
    r.类型字段 = *类型;
    for (std::size_t i = 0; i < 键数; ++i)
        r.键[i] = 读.自键(std::string(前缀) + std::string(后缀[i])).value_or(稳定编码{});
    r.登记根 = 读.自键(std::string(前缀) + "根");
    const auto n = std::count_if(r.键.begin(), r.键.begin() + 唯一见证键, 有效);
    需(n == 0 || n == 唯一见证键);
    需(!r.登记根 || n == 唯一见证键);
    return r;
}

const 统一关系角色规格& 核角色(const 统一关系定义& 定义, std::int64_t 位) {
    auto p = std::find_if(定义.角色.begin(), 定义.角色.end(), [&](const auto& r) {
        return r.逻辑位置 == 位;
    });
    需(p != 定义.角色.end());
    return *p;
}

std::int64_t 映射到本位(const 统一关系子项& 项, std::int64_t 位) {
    auto p = std::find_if(项.映射.begin(), 项.映射.end(), [&](const auto& m) {return m.子位 == 位;});
    需(p != 项.映射.end());
    return p->本位;
}

using 关系闭包 = std::map<稳定编码, 统一关系定义项>;

统一关系定义项 校验定义(稳定编码 身份, 统一关系定义 定义, const 关系闭包& 子定义) {
    std::sort(定义.角色.begin(), 定义.角色.end(), [](const auto& a, const auto& b) {
        return a.逻辑位置 < b.逻辑位置;
    });
    const auto* 基础 = std::get_if<统一关系基础体>(&定义.体);
    const bool 实际答复 = 基础 && 基础->选择器 == 选择器::语言问题实际答复消息;
    std::size_t 对外 = 0;
    for (std::size_t i = 0; i < 定义.角色.size(); ++i) {
        const auto& r = 定义.角色[i];
        if (实际答复) {
            需(r.逻辑位置 >= 0 && (i == 0 || 定义.角色[i - 1].逻辑位置 < r.逻辑位置));
        } else {
            需(r.逻辑位置 == static_cast<std::int64_t>(i));
        }
        需(r.可见性 == 统一关系可见性::对外 || r.可见性 == 统一关系可见性::内部);
        对外 += r.可见性 == 统一关系可见性::对外;
    }
    if (定义.唯一见证位) {
        using I = 统一关系信息类型;
        using V = 统一关系可见性;
        using C = 统一关系选择器;
        const std::vector<统一关系角色规格> 角色{
            {0,I::存在,V::对外,1,1},{1,I::正式特征类型,V::对外,1,1},
            {2,I::带单位I64,V::对外,1,1},{3,I::特征实例,V::内部,1,1}};
        auto* 子项 = std::get_if<std::vector<统一关系子项>>(&定义.体);
        需(*定义.唯一见证位 == 3 && 定义.角色 == 角色 && 子项 && 子项->size() == 3, RS::未支持);
        const std::array<C,3> 选择器{C::顶层特征持有,C::实例正式类型,C::直接I64当前准确值};
        const std::array<std::vector<统一关系参数映射>,3> 映射{{
            {{0,0},{1,3}}, {{0,3},{1,1}}, {{0,3},{1,2}}}};
        std::array<std::optional<统一关系子项>,3> 排序;
        for (auto& 子 : *子项) {
            const auto 已读 = 子定义.find(子.子关系);
            需(已读 != 子定义.end(), RS::定义未登记);
            const auto* 体 = std::get_if<统一关系基础体>(&已读->second.定义.体);
            需(体 != nullptr, RS::未支持);
            const auto p = std::find(选择器.begin(), 选择器.end(), 体->选择器);
            需(p != 选择器.end(), RS::未支持);
            const auto i = static_cast<std::size_t>(p - 选择器.begin());
            std::sort(子.映射.begin(), 子.映射.end());
            需(!排序[i] && 体->源位 == 0 && 体->目标位 == 1 && 子.映射 == 映射[i]);
            排序[i] = std::move(子);
        }
        for (std::size_t i = 0; i < 排序.size(); ++i) (*子项)[i] = std::move(*排序[i]);
        return {身份, std::move(定义), 0, 2, {}};
    }
    需(对外 == 2);
    if (const auto* 体 = std::get_if<统一关系基础体>(&定义.体)) {
        const auto& 规格 = 选择器规格(体->选择器);
        const auto& 源 = 核角色(定义, 体->源位);
        const auto& 目标 = 核角色(定义, 体->目标位);
        需(定义.角色.size() == 2 && 源.逻辑位置 != 目标.逻辑位置
            && 源.类型 == 规格.输入 && 目标.类型 == 规格.输出
            && 源.最小 == 1 && 源.最大 == 1 && 目标.最小 == 规格.输出最小 && 目标.最大 == 规格.输出最大);
        if (实际答复) {
            auto 规范源 = 源;
            auto 规范目标 = 目标;
            规范源.逻辑位置 = 0;
            规范目标.逻辑位置 = 1;
            定义.角色 = {规范源, 规范目标};
            定义.体 = 统一关系基础体{选择器::语言问题实际答复消息, 0, 1};
            return {身份, std::move(定义), 0, 1, {}};
        }
        return {身份, std::move(定义), 源.逻辑位置, 目标.逻辑位置, {}};
    }
    for (const auto& 角色 : 定义.角色) 需(角色.类型 == 信息类型::存在, RS::未支持);
    auto& 子项 = std::get<std::vector<统一关系子项>>(定义.体);
    需(子项.size() >= 2);
    std::vector<std::pair<std::int64_t, std::int64_t>> 方向;
    std::set<std::int64_t> 源集, 目标集;
    for (auto& 项 : 子项) {
        const auto p = 子定义.find(项.子关系);
        需(p != 子定义.end(), RS::定义未登记);
        需(项.映射.size() == 2);
        std::sort(项.映射.begin(), 项.映射.end());
        auto 源位 = 映射到本位(项, p->second.输入位);
        auto 目标位 = 映射到本位(项, p->second.输出位);
        需(核角色(p->second.定义, p->second.输入位).类型 == 信息类型::存在
            && 核角色(p->second.定义, p->second.输出位).类型 == 信息类型::存在, RS::未支持);
        const auto& 源 = 核角色(定义, 源位);
        const auto& 目标 = 核角色(定义, 目标位);
        // 每行只求一个成员，集合输出只能投影到最后一个对外角色。
        需(源位 != 目标位 && 源.最小 == 1 && 源.最大 == 1
            && (目标.可见性 == 统一关系可见性::内部
                ? (目标.最小 == 1 && 目标.最大 == 1)
                : (目标.最小 == 0 && 目标.最大 == -1)));
        需(源集.insert(源位).second && 目标集.insert(目标位).second, RS::未支持);
        方向.emplace_back(源位, 目标位);
    }
    std::optional<std::int64_t> 首, 尾;
    for (const auto& r : 定义.角色) {
        const bool 有输入 = 目标集.contains(r.逻辑位置);
        const bool 有输出 = 源集.contains(r.逻辑位置);
        需(有输入 || 有输出);
        if (有输入 && 有输出) 需(r.可见性 == 统一关系可见性::内部);
        else {
            需(r.可见性 == 统一关系可见性::对外);
            auto& 端 = 有输出 ? 首 : 尾;
            需(!端);
            端 = r.逻辑位置;
        }
    }
    需(首.has_value() && 尾.has_value());
    std::vector<统一关系子项> 拓扑子项;
    std::vector<std::size_t> 次序;
    auto 当前 = *首;
    while (当前 != *尾) {
        const auto it = std::find_if(方向.begin(), 方向.end(), [&](const auto& 边) {
            return 边.first == 当前;
        });
        需(it != 方向.end() && 次序.size() < 子项.size());
        次序.push_back(拓扑子项.size());
        拓扑子项.push_back(子项[static_cast<std::size_t>(it - 方向.begin())]);
        当前 = it->second;
    }
    需(次序.size() == 子项.size());
    子项 = std::move(拓扑子项);
    return {身份, std::move(定义), *首, *尾, std::move(次序)};
}


稳定编码 核登记根(关系结构读取& 读, const 关系键组& 键) {
    需(键.登记根.has_value(), RS::定义未登记);
    const auto& 根 = 读.取(*键.登记根);
    需(节点字段<稳定编码>(根, 键.类型字段) == 键.键[根型]);
    核已知字段(根, {键.类型字段}, true);

    需(根.入向外部关系组.size() == 1);
    const auto 父 = 根.入向外部关系组.front().源节点;
    核组织父(根, 父);
    const auto 类型 = 读.自键("HY-Ego/1100/语言结构/自然语言组织根类型/v1");
    需(类型.has_value());
    需(节点字段<稳定编码>(读.取(父), 键.类型字段) == *类型);
    return *键.登记根;
}

void 解码关系(关系结构读取& 读, const 关系键组& 键,
    稳定编码 根, 稳定编码 身份, std::set<稳定编码>& 路径, 关系闭包& 完成) {
    if (完成.contains(身份)) return;
    需(路径.insert(身份).second);
    const auto& 对象 = 读.取(身份);
    核组织父(对象, 根);
    const auto 类型 = 节点字段<稳定编码>(对象, 键.类型字段);
    需(类型 == 键.键[基础型] || 类型 == 键.键[复合型], RS::定义未登记);

    if (类型 == 键.键[基础型])
        核已知字段(对象, {键.类型字段, 键.键[选择器键], 键.键[源键], 键.键[目标键]}, true);
    else if (有效(键.键[唯一见证键]) && std::ranges::any_of(对象.结构.字段组,
        [&](const auto& f) { return f.字段节点 == 键.键[唯一见证键]; }))
        核已知字段(对象, {键.类型字段, 键.键[唯一见证键]}, true);
    else 核已知字段(对象, {键.类型字段}, true);
    const auto R自键 = std::find_if(对象.结构.字段组.begin(), 对象.结构.字段组.end(),
        [&](const auto& f) { return f.字段节点 == 身份; });
    if (R自键 != 对象.结构.字段组.end()) {
        const auto 文本 = 节点字段<std::string>(对象, 身份);
        需(文本.starts_with(前缀) && 读.自键(文本) == 身份);
    }

    std::map<稳定编码, std::int64_t> 角色位;
    std::vector<稳定编码> 子项节点;
    统一关系定义 d;
    for (auto n : 组织子节点(对象)) {
        const auto& 项 = 读.取(n);
        核组织父(项, 身份);
        const auto t = 节点字段<稳定编码>(项, 键.类型字段);
        if (t == 键.键[子项型] && 类型 == 键.键[复合型]) {
            子项节点.push_back(n);
            continue;
        }
        需(t == 键.键[角色型] && 组织子节点(项).empty());

        核已知字段(项, {键.类型字段, 键.键[位置键], 键.键[类别键], 键.键[可见键],
            键.键[最小键], 键.键[最大键]});

        const auto 位 = 节点字段<std::int64_t>(项, 键.键[位置键]);
        角色位.emplace(n, 位);
        d.角色.push_back({位,
            static_cast<统一关系信息类型>(节点字段<std::int64_t>(项, 键.键[类别键])),
            static_cast<统一关系可见性>(节点字段<std::int64_t>(项, 键.键[可见键])),
            节点字段<std::int64_t>(项, 键.键[最小键]),
            节点字段<std::int64_t>(项, 键.键[最大键])});
    }
    const auto 取位 = [](const auto& 表, 稳定编码 角色) {
        const auto it = 表.find(角色);
        需(it != 表.end());
        return it->second;
    };
    if (类型 == 键.键[基础型]) {
        d.体 = 统一关系基础体{读取选择器(节点字段<std::string>(对象, 键.键[选择器键])),
            取位(角色位, 节点字段<稳定编码>(对象, 键.键[源键])),
            取位(角色位, 节点字段<稳定编码>(对象, 键.键[目标键]))};
    } else {
        std::vector<统一关系子项> 子项;
        for (auto n : 子项节点) {
            const auto& 材料 = 读.取(n);
            核已知字段(材料, {键.类型字段, 键.键[子关系键]});

            const auto 子R = 节点字段<稳定编码>(材料, 键.键[子关系键]);
            解码关系(读, 键, 根, 子R, 路径, 完成);
            std::map<稳定编码, std::int64_t> 子位;
            for (auto 角色 : 组织子节点(读.取(子R))) {
                const auto& s = 读.取(角色);
                if (节点字段<稳定编码>(s, 键.类型字段) == 键.键[角色型])
                    子位.emplace(角色, 节点字段<std::int64_t>(s, 键.键[位置键]));
            }
            auto& 项 = 子项.emplace_back(统一关系子项{子R, {}});
            for (auto 映射 : 组织子节点(材料)) {
                const auto& m = 读.取(映射);
                核组织父(m, n);
                需(节点字段<稳定编码>(m, 键.类型字段) == 键.键[映射型]
                    && 组织子节点(m).empty());
                核已知字段(m, {键.类型字段, 键.键[子位键], 键.键[本位键]});

                项.映射.push_back({
                    取位(子位, 节点字段<稳定编码>(m, 键.键[子位键])),
                    取位(角色位, 节点字段<稳定编码>(m, 键.键[本位键]))});
            }
        }
        d.体 = std::move(子项);
        if (有效(键.键[唯一见证键]) && std::ranges::any_of(对象.结构.字段组,
            [&](const auto& f) { return f.字段节点 == 键.键[唯一见证键]; }))
            d.唯一见证位 = 节点字段<std::int64_t>(对象, 键.键[唯一见证键]);
    }
    完成.emplace(身份, 校验定义(身份, std::move(d), 完成));
    路径.erase(身份);
}

RS 追加状态(AS s) noexcept {
    switch (s) {
    case AS::已完成: return RS::已建立;
    case AS::资源失败: return RS::资源失败;
    case AS::预期不符: return RS::前提已变化;
    case AS::入口拒绝: return RS::写入拒绝;
    default: return RS::结构不一致;
    }
}

基础组内节点引用 增节点(基础节点组追加请求& 请求,
    std::vector<基础组内初始字段> 字段 = {}, std::optional<std::string> 自键 = {}) {
    const auto i = 请求.新节点组.size();
    请求.新节点组.push_back({std::move(字段), std::move(自键)});
    return {i};
}

using 关联槽 = std::variant<稳定编码, 基础组内节点引用>;
void 挂(基础节点组追加请求& 请求, 关联槽 父, 基础组内节点引用 子) {
    请求.追加外部关系组.push_back({父, 子, 基础外部关系类型::父子, 0});
}

void 编码定义(基础节点组追加请求& 请求, 关系结构读取& 读, const 关系键组& k,
    关联槽 根, const 统一关系定义& d, std::optional<std::string_view> 自键) {
    const auto* 基础 = std::get_if<统一关系基础体>(&d.体);
    const auto R = 增节点(请求, {{k.类型字段, k.键[基础 ? 基础型 : 复合型]}},
        自键 ? std::optional<std::string>(*自键) : std::nullopt);
    挂(请求, 根, R);
    std::map<std::int64_t, 基础组内节点引用> 位;
    for (const auto& r : d.角色) {
        const auto n = 增节点(请求, {{k.类型字段, k.键[角色型]},
            {k.键[位置键], 基础值{r.逻辑位置}}, {k.键[类别键], 基础值{std::int64_t(r.类型)}},
            {k.键[可见键], 基础值{std::int64_t(r.可见性)}},
            {k.键[最小键], 基础值{r.最小}}, {k.键[最大键], 基础值{r.最大}}});
        位.emplace(r.逻辑位置, n);
        挂(请求, R, n);
    }
    if (基础) {
        auto& 字段 = 请求.新节点组[R.索引].字段组;
        字段.push_back({k.键[选择器键], 基础值{std::string(选择器规格(基础->选择器).自键)}});
        字段.push_back({k.键[源键], 位.at(基础->源位)});
        字段.push_back({k.键[目标键], 位.at(基础->目标位)});
        return;
    }
    if (d.唯一见证位) {
        需(有效(k.键[唯一见证键]));
        请求.新节点组[R.索引].字段组.push_back({k.键[唯一见证键], 基础值{*d.唯一见证位}});
    }
    for (const auto& 项 : std::get<std::vector<统一关系子项>>(d.体)) {
        const auto n = 增节点(请求, {{k.类型字段, k.键[子项型]}, {k.键[子关系键], 项.子关系}});
        挂(请求, R, n);
        std::map<std::int64_t, 稳定编码> 子位;
        for (auto cand : 组织子节点(读.取(项.子关系))) {
            const auto& s = 读.取(cand);
            if (节点字段<稳定编码>(s, k.类型字段) == k.键[角色型])
                子位.emplace(节点字段<std::int64_t>(s, k.键[位置键]), cand);
        }
        for (const auto& m : 项.映射) {
            const auto pos = 子位.find(m.子位);
            需(pos != 子位.end());
            auto r = 增节点(请求, {{k.类型字段, k.键[映射型]},
                {k.键[子位键], pos->second}, {k.键[本位键], 位.at(m.本位)}});
            挂(请求, n, r);
        }
    }
}

void 核读据(const std::vector<基础联合节点快照>& 读据) {
    const auto 状态 = 全局基础数据集.核验联合节点预期(读据);
    if (状态 == AS::资源失败) throw RS::资源失败;
    if (状态 == AS::预期不符) throw RS::前提已变化;
    需(状态 == AS::已完成);
}
} // namespace


统一关系定义读取 关系概念类::读取关系定义(稳定编码 R) const noexcept {
    if (!有效(R)) return {RS::输入不合法};
    try {
        std::lock_guard 锁(互斥_);
        关系结构读取 读;
        const auto 键 = 定位键组(读);
        const auto 根 = 核登记根(读, 键);
        const auto 子 = 组织子节点(读.取(根));
        if (std::find(子.begin(), 子.end(), R) == 子.end()) {
            核读据(读.读据());
            return {RS::定义未登记};
        }
        关系闭包 闭包;
        std::set<稳定编码> 路径;
        解码关系(读, 键, 根, R, 路径, 闭包);
        统一关系定义读取 r{RS::已读取};
        for (auto& [_, 项] : 闭包) r.闭包.push_back(std::move(项));
        r.读据 = 读.读据();
        核读据(r.读据);
        return r;
    } catch (RS s) { return {s}; }
    catch (const std::bad_alloc&) { return {RS::资源失败}; }
    catch (const std::length_error&) { return {RS::资源失败}; }
    catch (...) { return {RS::结构不一致}; }
}


namespace {
constexpr std::string_view 特征取值自键 = "HY-Ego/7280/统一关系/定义/存在当前特征唯一取值";
constexpr std::string_view 直接组成自键 = "HY-Ego/7280/统一关系/定义/直接组成";
constexpr std::string_view 问题实际答复自键 = "HY-Ego/7280/统一关系/定义/语言问题实际答复";

统一关系定义 问题实际答复定义() {
    using V = 统一关系可见性;
    return {
        {{0, 信息类型::语言问题, V::对外, 1, 1}, {1, 信息类型::消息, V::对外, 0, 1}},
        统一关系基础体{选择器::语言问题实际答复消息, 0, 1}
    };
}
}

统一关系登记结果 关系概念类::登记首批特征取值定义(
    稳定编码 根) const noexcept {
    using C = 统一关系选择器;
    using I = 统一关系信息类型;
    using V = 统一关系可见性;
    try {
        const auto 建 = [&](C 选择器,I 入,I 出,std::int64_t 最小,std::int64_t 最大,std::string_view 键) {
            return 登记隔离关系定义(根,{{{0,入,V::对外,1,1},{1,出,V::对外,最小,最大}},
                统一关系基础体{选择器,0,1}},键);
        };
        const auto 持有 = 建(C::顶层特征持有,I::存在,I::特征实例,0,-1,"HY-Ego/7280/统一关系/定义/顶层特征持有");
        if (!持有.身份) return 持有;
        const auto 类型 = 建(C::实例正式类型,I::特征实例,I::正式特征类型,1,1,"HY-Ego/7280/统一关系/定义/实例正式类型");
        if (!类型.身份) return 类型;
        const auto 当前 = 建(C::直接I64当前准确值,I::特征实例,I::带单位I64,0,1,"HY-Ego/7280/统一关系/定义/直接I64当前准确值");
        if (!当前.身份) return 当前;
        return 登记隔离关系定义(根,{
            {{0,I::存在,V::对外,1,1},{1,I::正式特征类型,V::对外,1,1},
             {2,I::带单位I64,V::对外,1,1},{3,I::特征实例,V::内部,1,1}},
            std::vector<统一关系子项>{{*持有.身份,{{0,0},{1,3}}},
                {*类型.身份,{{0,3},{1,1}}},{*当前.身份,{{0,3},{1,2}}}},3},特征取值自键);
    } catch (const std::bad_alloc&) { return {RS::资源失败}; }
    catch (const std::length_error&) { return {RS::资源失败}; }
}

统一关系登记结果 关系概念类::读取首批特征取值身份() const noexcept {
    try {
        std::lock_guard 锁(互斥_);
        关系结构读取 读;
        const auto 键 = 定位键组(读);
        const auto 根 = 核登记根(读,键);
        const auto 自键身份 = 读.自键(特征取值自键);
        std::optional<稳定编码> 身份;
        std::set<稳定编码> 路径;
        关系闭包 闭包;
        for (auto R : 组织子节点(读.取(根))) {
            解码关系(读,键,根,R,路径,闭包);
            if (!闭包.at(R).定义.唯一见证位) continue;
            需(!身份,RS::定义冲突);
            身份 = R;
        }
        核读据(读.读据());
        需(!自键身份 || 自键身份 == 身份,RS::定义冲突);
        return {身份 ? RS::已读取 : RS::定义未登记,身份};
    } catch (RS s) { return {s}; }
    catch (const std::bad_alloc&) { return {RS::资源失败}; }
    catch (const std::length_error&) { return {RS::资源失败}; }
    catch (...) { return {RS::结构不一致}; }
}

统一关系登记结果 关系概念类::登记存在直接组成关系定义(稳定编码 组织根) const noexcept {
    using V = 统一关系可见性;
    try {
        std::lock_guard 锁(互斥_);
        const auto 登记 = 登记隔离关系定义(组织根, {
            {{0, 信息类型::存在, V::对外, 1, 1}, {1, 信息类型::存在, V::对外, 0, -1}},
            统一关系基础体{选择器::存在直接组成, 0, 1}
        }, 直接组成自键);
        if (登记.状态 != RS::已建立 && 登记.状态 != RS::已复用) return 登记;
        需(登记.身份.has_value());
        关系结构读取 读;
        if (读.自键(直接组成自键) != 登记.身份) return {RS::定义冲突};
        核读据(读.读据());
        return 登记;
    } catch (RS 状态) {
        return {状态};
    } catch (const std::bad_alloc&) {
        return {RS::资源失败};
    } catch (const std::length_error&) {
        return {RS::资源失败};
    } catch (...) {
        return {RS::结构不一致};
    }
}

统一关系登记结果 关系概念类::登记语言问题实际答复关系定义(稳定编码 组织根) const noexcept {
    try {
        return 登记隔离关系定义(组织根, 问题实际答复定义(), 问题实际答复自键);
    } catch (const std::bad_alloc&) { return {RS::资源失败}; }
    catch (const std::length_error&) { return {RS::资源失败}; }
}

统一关系定义读取 关系概念类::读取语言问题实际答复关系定义() const noexcept {
    try {
        std::lock_guard 锁(互斥_);
        需(有效(自然语言组织根节点), RS::依赖未就绪);
        关系结构读取 读;
        const auto 键 = 定位键组(读);
        const auto 自键身份 = 读.自键(问题实际答复自键);
        if (!键.登记根) {
            核读据(读.读据());
            return {自键身份 ? RS::定义冲突 : RS::定义未登记};
        }
        const auto 根 = 核登记根(读, 键);
        核组织父(读.取(根), 自然语言组织根节点);
        const auto 规范定义 = 问题实际答复定义();
        std::optional<稳定编码> 身份;
        std::set<稳定编码> 路径;
        关系闭包 候选;
        for (auto R : 组织子节点(读.取(根))) {
            解码关系(读, 键, 根, R, 路径, 候选);
            if (候选.at(R).定义 != 规范定义) continue;
            需(!身份, RS::定义冲突);
            身份 = R;
        }

        auto 读据 = 读.读据();
        核读据(读据);
        if (自键身份 && 自键身份 != 身份) return {RS::定义冲突};
        if (!身份) return {RS::定义未登记};
        统一关系定义读取 结果{RS::已读取};
        结果.闭包.push_back(std::move(候选.at(*身份)));
        结果.读据 = std::move(读据);
        return 结果;
    } catch (RS s) {
        return {s == RS::身份不存在 || s == RS::定义未登记 ? RS::结构不一致 : s};
    } catch (const std::bad_alloc&) { return {RS::资源失败}; }
    catch (const std::length_error&) { return {RS::资源失败}; }
    catch (...) { return {RS::结构不一致}; }
}

统一关系登记结果 关系概念类::登记隔离关系定义(稳定编码 组织根,
    const 统一关系定义& 声明, std::optional<std::string_view> 自键) const noexcept {
    if (!有效(组织根) || (自键 && (自键->empty() || !自键->starts_with(前缀))))
        return {RS::输入不合法};
    try {
        std::lock_guard 锁(互斥_);
        需(组织根 == 自然语言组织根节点, RS::写入拒绝);
        关系结构读取 初读;
        auto 初键 = 定位键组(初读);
        const auto 语言根类 = 初读.自键("HY-Ego/1100/语言结构/自然语言组织根类型/v1");
        需(语言根类 && 节点字段<稳定编码>(初读.取(组织根), 初键.类型字段) == *语言根类,
            RS::写入拒绝);
        if (!有效(初键.键[根型])) {
            // 必须先取得字段键的正式编码，后续定义才能引用这些键。
            需(std::holds_alternative<统一关系基础体>(声明.体), RS::定义未登记);
            校验定义({}, 声明, {});
            基础节点组追加请求 请求;
            for (auto 后 : 后缀) 增节点(请求, {}, std::string(前缀) + std::string(后));
            请求.预期联合节点组 = 初读.读据();
            const auto r = 全局基础数据集.原子追加节点组(请求);
            if (r.状态 != AS::已完成) return {追加状态(r.状态)};
        }
        else if (声明.唯一见证位 && !有效(初键.键[唯一见证键])) {
            基础节点组追加请求 请求;
            增节点(请求, {}, std::string(前缀) + std::string(后缀[唯一见证键]));
            请求.预期联合节点组 = 初读.读据();
            const auto r = 全局基础数据集.原子追加节点组(请求);
            if (r.状态 != AS::已完成) return {追加状态(r.状态)};
        }
        关系结构读取 读;
        const auto k = 定位键组(读);
        需(节点字段<稳定编码>(读.取(组织根), k.类型字段) == *语言根类, RS::写入拒绝);
        关系闭包 闭包;
        const auto 原身份 = 自键 ? 读.自键(*自键) : std::nullopt;
        std::optional<稳定编码> 同义;
        if (k.登记根) {
            const auto 根 = 核登记根(读, k);
            核组织父(读.取(根), 组织根);
            std::set<稳定编码> 路径;
            for (auto id : 组织子节点(读.取(根))) 解码关系(读, k, 根, id, 路径, 闭包);
        }
        const auto 定稿 = 校验定义({}, 声明, 闭包).定义;
        for (const auto& [id, 项] : 闭包) {
            if (项.定义 != 定稿) continue;
            if (同义) return {RS::定义冲突};
            同义 = id;
        }
        if (原身份 && 原身份 != 同义) return {RS::定义冲突};
        if (同义) {
            核读据(读.读据());
            return {RS::已复用, 同义};
        }
        基础节点组追加请求 请求;
        关联槽 根;
        if (k.登记根) 根 = *k.登记根;
        else {
            const auto n = 增节点(请求, {{k.类型字段, k.键[根型]}}, std::string(前缀) + "根");
            挂(请求, 组织根, n);
            根 = n;
        }
        const auto R位置 = 请求.新节点组.size();
        编码定义(请求, 读, k, 根, 定稿, 自键);
        请求.预期联合节点组 = 读.读据();
        const auto r = 全局基础数据集.原子追加节点组(请求);
        if (r.状态 != AS::已完成) return {追加状态(r.状态)};
        需(r.新节点组.size() > R位置);
        const auto R = r.新节点组[R位置];
        const auto 回读 = 读取关系定义(R);
        if (回读.状态 != RS::已读取) return {回读.状态};
        const auto 项 = std::find_if(回读.闭包.begin(), 回读.闭包.end(),
            [&](const auto& x) { return x.身份 == R; });
        需(项 != 回读.闭包.end() && 项->定义 == 定稿);
        return {RS::已建立, R};
    } catch (RS s) { return {s}; }
    catch (const std::bad_alloc&) { return {RS::资源失败}; }
    catch (const std::length_error&) { return {RS::资源失败}; }
    catch (...) { return {RS::结构不一致}; }
}

} // namespace 海中鱼巣
