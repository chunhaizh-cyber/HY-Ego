#include "关系概念类.h"
#include "新_语言类.h"


#include "../核心/基础数据集.h"
#include "../核心/日志系统.h"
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
    基础选择器规格{选择器::语言问题实际答复消息, "7280/语言/问题实际答复消息", 信息类型::语言问题, 信息类型::消息, 0, 1},
    基础选择器规格{选择器::需求目标存在, "7280/需求/目标存在保护", 信息类型::需求, 信息类型::存在, 1, 1},
    基础选择器规格{选择器::确认正式采用需求, "7280/确认/实际采用需求保护", 信息类型::声明材料, 信息类型::需求, 1, 1},
    基础选择器规格{选择器::任务服务需求集, "7280/任务/正式服务需求集保护", 信息类型::声明材料, 信息类型::需求, 1, -1},
    基础选择器规格{选择器::实例专属存在概念, "7280/存在/专属概念身份保护", 信息类型::存在, 信息类型::存在概念, 0, 1}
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
    最小键, 最大键, 选择器键, 源键, 目标键, 子关系键, 子位键, 本位键, 唯一见证键, 声明型, 底册编号键, 正式依据键, 声明角色名键, 声明材料类型键, 存在见证键, 合取共享输出键,
    先天句型型, 句型引用键, 句型所属关系键, 句型用途键, 句型待求位键, 键数
};
constexpr std::array<std::string_view, 键数> 后缀{
    "类型/登记根", "类型/基础定义", "类型/复合定义", "类型/参数角色", "类型/复合子项",
    "类型/参数映射", "字段/角色逻辑位置", "字段/角色信息类别", "字段/角色可见性",
    "字段/最小基数", "字段/最大基数", "字段/基础选择器", "字段/源角色", "字段/目标角色",
    "字段/子关系R", "字段/子参数角色", "字段/本定义参数角色", "字段/唯一见证角色位",
    "类型/只声明定义", "字段/底册编号", "字段/正式定义依据", "字段/声明角色名", "字段/声明材料类型", "字段/存在见证角色位", "字段/合取共享输出角色位",
    "类型/先天关系句型", "字段/先天句型引用", "字段/句型所属关系", "字段/句型用途", "字段/句型待求角色位"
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
        return 核自键(文本, r.节点组.front());
    }

    稳定编码 核自键(std::string_view 文本, 稳定编码 id) {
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
    std::initializer_list<稳定编码> 允许, bool 可有自键 = false, 稳定编码 多值引用键 = {}) {
    std::set<稳定编码> 已见, 引用组;
    for (const auto& f : 材料.结构.字段组) {
        if (有效(多值引用键) && f.字段节点 == 多值引用键) {
            const auto* n = std::get_if<稳定编码>(&f.内容);
            需(n && 有效(*n) && 引用组.insert(*n).second);
            continue;
        }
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
    HY_EGO_TIME_FUNCTION(L"定位关系键组");
    关系键组 r;
    // 固定标记随程序定义，只复用文本。身份仍由本次基础结构读回并逐项纳入读据。
    static const auto 标记 = [] {
        std::array<std::string, 键数 + 2> 组;
        组.front() = 语言类型键;
        for (std::size_t i = 0; i < 键数; ++i)
            组[i + 1] = std::string(前缀) + std::string(后缀[i]);
        组.back() = std::string(前缀) + "根";
        return 组;
    }();
    std::array<std::string_view, 键数 + 2> 名组;
    std::copy(标记.begin(), 标记.end(), 名组.begin());
    const auto 批 = 读取基础结构自键(全局基础数据集, 名组);
    if (批.状态 == BS::资源失败) throw RS::资源失败;
    // 首次装配时部分键尚未建立。批读不返回缺项位置，仍须逐项区分必需和可选。
    const bool 缺项 = 批.状态 == BS::节点不存在;
    需(缺项 || (批.状态 == BS::已完成 && 批.节点组.size() == 名组.size()));
    const auto 取键 = [&](std::size_t i) -> std::optional<稳定编码> {
        if (缺项) return 读.自键(名组[i]);
        return 读.核自键(名组[i], 批.节点组[i]);
    };
    const auto 类型 = 取键(0);
    需(类型.has_value(), RS::依赖未就绪);
    r.类型字段 = *类型;
    for (std::size_t i = 0; i < 键数; ++i) {
        r.键[i] = 取键(i + 1).value_or(稳定编码{});
        if (有效(r.键[i])) 需(读.取(r.键[i]).结构.字段组.size() == 1);
    }
    r.登记根 = 取键(名组.size() - 1);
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
    if (auto* 声明 = std::get_if<统一关系声明体>(&定义.体)) {
        需(!定义.唯一见证位 && !定义.角色.empty()
            && !声明->底册编号.empty() && !声明->正式依据.empty());
        bool 有外参 = false;
        std::set<std::string> 角色名;
        for (std::size_t i = 0; i < 定义.角色.size(); ++i) {
            const auto& r = 定义.角色[i];
            需(r.逻辑位置 == static_cast<std::int64_t>(i) && r.类型 == 信息类型::声明材料
                && !r.声明角色名.empty() && 角色名.insert(r.声明角色名).second
                && !r.声明类型.empty() && r.最小 >= 0
                && (r.最大 == -1 || r.最大 >= r.最小)
                && (r.可见性 == 统一关系可见性::对外 || r.可见性 == 统一关系可见性::内部));
            有外参 |= r.可见性 == 统一关系可见性::对外;
        }
        需(有外参 && ((声明->底册编号.front() == 'B' && 声明->子项.empty())
            || (声明->底册编号.front() == 'C' && 声明->子项.size() >= 2)
            || (声明->底册编号.front() == 'I' && 声明->子项.size() >= 2
                && !声明->基础读口 && !声明->存在见证位 && !声明->合取共享输出位
                && 定义.角色.front().可见性==统一关系可见性::对外
                && std::ranges::count(定义.角色,统一关系可见性::对外,&统一关系角色规格::可见性)==1)));
        if (声明->基础读口) {
            const auto 口 = *声明->基础读口;
            const bool 专属 = 口 == 选择器::实例专属存在概念;
            需((口 == 选择器::需求目标存在 || 口 == 选择器::确认正式采用需求 || 口 == 选择器::任务服务需求集
                    || (专属 && 声明->底册编号 == "B002-1"))
                && 声明->子项.empty() && !声明->存在见证位 && 定义.角色.size() == 2);
            const auto& 入 = 核角色(定义, 0);
            const auto& 出 = 核角色(定义, 1);
            需(入.声明类型 == (专属 ? "E" : 口 == 选择器::需求目标存在 ? "D" : 口 == 选择器::确认正式采用需求 ? "I" : "T")
                && 出.声明类型 == (专属 ? "EC" : 口 == 选择器::需求目标存在 ? "E" : "D")
                && 入.可见性 == 统一关系可见性::对外 && 出.可见性 == 统一关系可见性::对外
                && 入.最小 == 1 && 入.最大 == 1 && 出.最小 == (专属 ? 0 : 1)
                && 出.最大 == (口 == 选择器::任务服务需求集 ? -1 : 1));
        }
        if (声明->合取共享输出位) {
            const auto& 输出 = 核角色(定义,*声明->合取共享输出位);
            需(!声明->存在见证位 && !声明->基础读口 && 声明->子项.size() >= 2
                && 输出.可见性 == 统一关系可见性::对外);
        }
        if (声明->存在见证位) {
            const auto& 见证 = 核角色(定义, *声明->存在见证位);
            需(见证.可见性 == 统一关系可见性::内部 && !声明->子项.empty());
        }
        for (auto& 项 : 声明->子项) {
            const auto 子 = 子定义.find(项.子关系);
            需(子 != 子定义.end(), RS::定义未登记);
            std::set<std::int64_t> 已映射;
            const auto& 子D = 子->second.定义;
            for (const auto& m : 项.映射) {
                const auto& 子R = 核角色(子D, m.子位);
                const auto& 本R = 核角色(定义, m.本位);
                需(子R.可见性 == 统一关系可见性::对外 && 已映射.insert(m.子位).second);
                if (子R.类型 == 信息类型::声明材料) 需(子R.声明类型 == 本R.声明类型);
            }
            需(static_cast<std::ptrdiff_t>(已映射.size()) == std::ranges::count_if(子D.角色,
                [](const auto& r){ return r.可见性 == 统一关系可见性::对外; }));
            std::sort(项.映射.begin(), 项.映射.end());
        }
        const bool 有定向读口 = 声明->基础读口.has_value();
        return {身份, std::move(定义), 有定向读口 ? 0 : -1, 有定向读口 ? 1 : -1, {}};
    }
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
    const bool 类型投影 = std::ranges::any_of(定义.角色,[](const auto& r) {
        return r.类型 != 信息类型::存在;
    });
    if (类型投影) 需(定义.角色.size() == 3, RS::未支持);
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
        const auto& 入 = 核角色(p->second.定义, p->second.输入位);
        const auto& 出 = 核角色(p->second.定义, p->second.输出位);
        const auto& 源 = 核角色(定义, 源位);
        const auto& 目标 = 核角色(定义, 目标位);
        需(源.类型 == 入.类型 && 目标.类型 == 出.类型, RS::未支持);
        if (类型投影) {
            const auto* b = std::get_if<统一关系基础体>(&p->second.定义.体);
            需(b && ((b->选择器 == 选择器::顶层特征持有 && 源.可见性 == 统一关系可见性::对外
                    && 目标.可见性 == 统一关系可见性::内部)
                || (b->选择器 == 选择器::实例正式类型 && 源.可见性 == 统一关系可见性::内部
                    && 目标.可见性 == 统一关系可见性::对外)), RS::未支持);
        }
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
    需(有效(自然语言组织根节点) && 父 == 自然语言组织根节点);
    核组织父(根, 父);
    const auto 反查 = 全局基础数据集.查询字段引用节点结构(键.键[根型], 键.类型字段);
    if (反查.状态 == BS::资源失败) throw RS::资源失败;
    需(反查.状态 == BS::已完成 && 反查.引用字段组.size() == 1
        && 反查.引用字段组.front().所属节点 == *键.登记根);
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
    const bool 声明 = 有效(键.键[声明型]) && 类型 == 键.键[声明型];
    需(声明 || 类型 == 键.键[基础型] || 类型 == 键.键[复合型], RS::定义未登记);

    if (类型 == 键.键[基础型])
        核已知字段(对象, {键.类型字段, 键.键[选择器键], 键.键[源键], 键.键[目标键]}, true, 键.键[句型引用键]);
    else if (声明) {
        if (有效(键.键[存在见证键]) && std::ranges::any_of(对象.结构.字段组,
            [&](const auto& f) { return f.字段节点 == 键.键[存在见证键]; }))
            核已知字段(对象, {键.类型字段, 键.键[底册编号键], 键.键[正式依据键], 键.键[存在见证键]}, true, 键.键[句型引用键]);
        else if (std::ranges::any_of(对象.结构.字段组,
            [&](const auto& f) { return f.字段节点 == 键.键[选择器键]; }))
            核已知字段(对象, {键.类型字段, 键.键[底册编号键], 键.键[正式依据键], 键.键[选择器键]}, true, 键.键[句型引用键]);
        else if (有效(键.键[合取共享输出键]) && std::ranges::any_of(对象.结构.字段组,
            [&](const auto& f) { return f.字段节点 == 键.键[合取共享输出键]; }))
            核已知字段(对象, {键.类型字段, 键.键[底册编号键], 键.键[正式依据键], 键.键[合取共享输出键]}, true, 键.键[句型引用键]);
        else
            核已知字段(对象, {键.类型字段, 键.键[底册编号键], 键.键[正式依据键]}, true, 键.键[句型引用键]);
    }
    else if (有效(键.键[唯一见证键]) && std::ranges::any_of(对象.结构.字段组,
        [&](const auto& f) { return f.字段节点 == 键.键[唯一见证键]; }))
        核已知字段(对象, {键.类型字段, 键.键[唯一见证键]}, true, 键.键[句型引用键]);
    else 核已知字段(对象, {键.类型字段}, true, 键.键[句型引用键]);
    // 声明型下文按底册编号核对完整标记、唯一身份及本次快照，无须先按原文再查一次。
    if (!声明 && std::ranges::find(对象.结构.字段组, 身份, &基础字段关系::字段节点)
        != 对象.结构.字段组.end()) {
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
        if (t == 键.键[子项型] && (声明 || 类型 == 键.键[复合型])) {
            子项节点.push_back(n);
            continue;
        }
        需(t == 键.键[角色型] && 组织子节点(项).empty());

        if (声明)
            核已知字段(项, {键.类型字段, 键.键[位置键], 键.键[可见键],
                键.键[最小键], 键.键[最大键], 键.键[声明角色名键], 键.键[声明材料类型键]});
        else
            核已知字段(项, {键.类型字段, 键.键[位置键], 键.键[类别键], 键.键[可见键],
                键.键[最小键], 键.键[最大键]});

        const auto 位 = 节点字段<std::int64_t>(项, 键.键[位置键]);
        角色位.emplace(n, 位);
        d.角色.push_back({位,
            声明 ? 信息类型::声明材料 : static_cast<统一关系信息类型>(节点字段<std::int64_t>(项, 键.键[类别键])),
            static_cast<统一关系可见性>(节点字段<std::int64_t>(项, 键.键[可见键])),
            节点字段<std::int64_t>(项, 键.键[最小键]),
            节点字段<std::int64_t>(项, 键.键[最大键]),
            声明 ? 节点字段<std::string>(项, 键.键[声明角色名键]) : std::string{},
            声明 ? 节点字段<std::string>(项, 键.键[声明材料类型键]) : std::string{}});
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
        if (声明) {
            const auto 编号 = 节点字段<std::string>(对象, 键.键[底册编号键]);
            需(读.自键(std::string(前缀) + "底册定义/" + 编号) == 身份);
            std::optional<std::int64_t> 存在见证;
            if (有效(键.键[存在见证键]) && std::ranges::any_of(对象.结构.字段组,
                [&](const auto& f) { return f.字段节点 == 键.键[存在见证键]; }))
                存在见证 = 节点字段<std::int64_t>(对象, 键.键[存在见证键]);
            std::optional<选择器> 基础读口;
            if (std::ranges::any_of(对象.结构.字段组,
                [&](const auto& f) { return f.字段节点 == 键.键[选择器键]; }))
                基础读口 = 读取选择器(节点字段<std::string>(对象, 键.键[选择器键]));
            std::optional<std::int64_t> 合取输出;
            if (有效(键.键[合取共享输出键]) && std::ranges::any_of(对象.结构.字段组,
                [&](const auto& f) { return f.字段节点 == 键.键[合取共享输出键]; }))
                合取输出 = 节点字段<std::int64_t>(对象, 键.键[合取共享输出键]);
            d.体 = 统一关系声明体{编号, 节点字段<std::string>(对象, 键.键[正式依据键]),
                std::move(子项), 存在见证, 基础读口, 合取输出};
        } else d.体 = std::move(子项);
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

namespace {
// 只索引可由登记定义内部追加的形态。底册声明由独立批登记维护，不能成为这种候选。
// 有序链已拓扑排序，按首次出现对局部位重新编号。最终仍须解码核对，不能以键代替等价。
using 结构签名 = std::vector<std::uint64_t>;
结构签名 取登记签名(const 统一关系定义& d) {
    结构签名 key{d.体.index(), d.角色.size(), d.唯一见证位.has_value()};
    std::map<std::int64_t, std::size_t> positions;
    const auto put = [&](std::int64_t p) {
        const auto& r = 核角色(d,p);
        key.push_back(positions.emplace(p,positions.size()).first->second);
        key.push_back(static_cast<std::uint64_t>(r.类型));
        key.push_back(static_cast<std::uint64_t>(r.可见性));
        key.push_back(static_cast<std::uint64_t>(r.最小));
        key.push_back(static_cast<std::uint64_t>(r.最大));
    };
    if (auto b = std::get_if<统一关系基础体>(&d.体)) {
        key.push_back(static_cast<std::uint64_t>(b->选择器));
        put(b->源位);
        put(b->目标位);
    } else if (auto chain = std::get_if<std::vector<统一关系子项>>(&d.体)) {
        for (const auto& item : *chain) {
            key.push_back(item.子关系.值);
            key.push_back(item.映射.size());
            for (const auto& m : item.映射) {
                key.push_back(static_cast<std::uint64_t>(m.子位));
                put(m.本位);
            }
        }
    }
    return key;
}

struct 登记定位表 {
    稳定编码 根{};
    std::vector<稳定编码> 成员;
    std::map<结构签名, std::vector<稳定编码>> 桶;
};
// 所有登记入口共用互斥。当前定义只追加，句型引用不改变定义。重装、换根或非追加变化整表失效。
// 先构造临时增量，经联合核验再替换。失败保留原表，下一次仍按正式登记根回源。
登记定位表& 登记定位() {
    static 登记定位表 表;
    return 表;
}

void 同步登记定位(稳定编码 根, const std::vector<稳定编码>& 成员) {
    auto& old = 登记定位();
    if (old.根 == 根 && old.成员 == 成员) return;
    const bool extend = old.根 == 根 && 成员.size() > old.成员.size()
        && std::equal(old.成员.begin(), old.成员.end(), 成员.begin());
    auto next = extend ? old : 登记定位表{};
    关系结构读取 读;
    const auto k = 定位键组(读);
    需(核登记根(读,k) == 根 && 组织子节点(读.取(根)) == 成员,RS::前提已变化);
    关系闭包 部分;
    std::set<稳定编码> 路径;
    for (auto i = next.成员.size(); i < 成员.size(); ++i) {
        const auto id = 成员[i];
        const auto& 头 = 读.取(id);
        核组织父(头,根);
        if (节点字段<稳定编码>(头,k.类型字段) == k.键[声明型]) continue;
        解码关系(读,k,根,id,路径,部分);
        next.桶[取登记签名(部分.at(id).定义)].push_back(id);
    }
    核读据(读.读据());
    next.根 = 根;
    next.成员 = 成员;
    old = std::move(next);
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
        const auto 成员 = 组织子节点(读.取(根));
        for (auto R : 成员) {
            解码关系(读,键,根,R,路径,闭包);
            if (!闭包.at(R).定义.唯一见证位) continue;
            需(!身份,RS::定义冲突);
            身份 = R;
        }
        需(闭包.size() == 成员.size());
        需(自键身份 == 身份, RS::定义冲突);
        核读据(读.读据());
        // 原正式读口已经独读整棵定义树。只用这次完整核过的定义恢复定位，
        // 底册声明不进入可追加定义桶，后续登记仍按原规则解码候选、查同义。
        auto& 表 = 登记定位();
        if (表.根 != 根 || 表.成员 != 成员) {
            登记定位表 新表{根, 成员, {}};
            for (const auto id : 成员) {
                const auto& 定义 = 闭包.at(id).定义;
                if (!std::holds_alternative<统一关系声明体>(定义.体))
                    新表.桶[取登记签名(定义)].push_back(id);
            }
            表 = std::move(新表);
        }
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
        const auto 登记 = 登记定义内部(组织根, {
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
        return 登记定义内部(组织根, 问题实际答复定义(), 问题实际答复自键);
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


namespace {
constexpr std::array<std::pair<std::string_view, std::string_view>, 6> 底册复用键{{
    {"B001-1", 直接组成自键},
    {"B021-1", "HY-Ego/7280/统一关系/定义/顶层特征持有"},
    {"B023-1", "HY-Ego/7280/统一关系/定义/实例正式类型"},
    {"B025-1", "HY-Ego/7280/统一关系/定义/直接I64当前准确值"},
    {"B108-3", 问题实际答复自键},
    {"C030-1", 特征取值自键}
}};
std::string 底册关系自键(std::string_view 编号) {
    const auto p = std::ranges::find_if(底册复用键, [&](const auto& v){return v.first == 编号;});
    if (p != 底册复用键.end()) return std::string(p->second);
    return std::string(前缀) + "底册定义/" + std::string(编号);
}
struct 底册角色材料 final {
    std::string 名称;
    std::string_view 类型;
    bool 对外;
    std::int64_t 最少, 最多;
};
struct 底册子项材料 final {
    std::string_view 编号;
    std::vector<统一关系参数映射> 映射;
};
struct 底册材料 final {
    std::string_view 编号, 依据;
    std::vector<底册角色材料> 角色;
    std::vector<底册子项材料> 子项;
    std::optional<std::int64_t> 存在见证位;
    std::optional<选择器> 基础读口;
    std::optional<std::int64_t> 合取共享输出位;
};
// 7280 §2.8。声明是信息结构的定义，无实例输入，也不把可选分支解释为同时成立。
constexpr std::size_t 信息级项数 = 18;
void 追加信息级定义(std::vector<底册材料>& 底册) {
    using V = std::string_view;
    const auto 原项 = [&](V 编号) -> const 底册材料& {
        const auto it = std::ranges::find(底册,编号,&底册材料::编号);
        需(it != 底册.end(),RS::定义未登记);
        return *it;
    };
    // 原生二参定义没有声明角色名，基数取自同一读口规格。
    struct 原生端 { V 编号; 选择器 口; V 宿主, 成员, 类型; };
    constexpr 原生端 原生[]{
        {"B001-1",选择器::存在直接组成,"E","直接部分","E"},
        {"B021-1",选择器::顶层特征持有,"E","持有特征","F"},
        {"B023-1",选择器::实例正式类型,"F","正式类型","FT"},
        {"B025-1",选择器::直接I64当前准确值,"F","当前准确值","带单位I64"}
    };
    const auto 结构 = [&](V 编号, V 依据, V 宿主, std::initializer_list<V> 连接,
                          std::initializer_list<std::pair<V,V>> 下层 = {}) {
        底册材料 项{编号,依据,{{"宿主",宿主,true,1,1}},{}};
        std::map<V,std::int64_t> 成员;
        for (const auto id : 连接) {
            const auto& 子 = 原项(id);
            底册子项材料 项边{id,{{0,0}}};
            const auto 加 = [&](std::int64_t 位,V 名称,V 类型,std::int64_t 最小,std::int64_t 最大) {
                const auto 本位 = static_cast<std::int64_t>(项.角色.size());
                项.角色.push_back({std::string(id)+"/"+std::string(名称),类型,false,最小,最大});
                项边.映射.push_back({位,本位});
                if (位==1) 需(成员.emplace(id,本位).second);
            };
            if (子.依据.empty()) {
                const auto p = std::ranges::find(原生,id,&原生端::编号);
                需(p!=std::end(原生) && p->宿主==宿主);
                const auto& 口=选择器规格(p->口);
                加(1,p->成员,p->类型,口.输出最小,口.输出最大);
            } else {
                需(!子.角色.empty() && 子.角色.front().对外 && 子.角色.front().类型==宿主);
                for (std::size_t i=1;i<子.角色.size();++i) {
                    const auto& r=子.角色[i];
                    if (r.对外) 加(static_cast<std::int64_t>(i),r.名称,r.类型,r.最少,r.最多);
                }
            }
            项.子项.push_back(std::move(项边));
        }
        // 下层只暴露其宿主。同一类型的两个端点各自成项，不能按类型合并或把组展开成笛卡尔积。
        for (const auto& [来源,子号] : 下层) {
            const auto& 子 = 原项(子号);
            需(成员.contains(来源) && 子号.starts_with("I") && !子.角色.empty());
            const auto 位 = 成员.at(来源);
            需(子.角色.front().类型==项.角色.at(位).类型);
            项.子项.push_back({子号,{{0,位}}});
        }
        底册.push_back(std::move(项));
    };
    结构("I001-1","7280 §2.8 存在信息","E",
        {"B001-1","B002-1","B003-1","B021-1","B034-1"});
    结构("I013-1","7280 §2.8 场景信息","S",
        {"B013-1","B014-1","B015-1","B016-1","B016-2"});
    结构("I021-1","7280 §2.8 特征信息","F",
        {"B022-1","B023-1","B024-1","B025-1","B025-2","B025-3","B025-4","B025-5","B028-1"});
    结构("I033-1","7280 §2.8 状态信息","St",
        {"B033-1","B033-2","B033-3","B033-4","B033-5"});
    结构("I035-1","7280 §2.8 原子动态信息","Δ",
        {"B035-1","B035-2","B037-1","B041-1","B041-2"},
        {{"B035-1","I033-1"},{"B035-2","I033-1"}});
    结构("I036-1","7280 §2.8 复合动态信息","Δ",
        {"B036-1","B037-1","B041-1","B041-2"},
        {{"B036-1","I035-1"}});
    结构("I038-1","7280 §2.8 动作动态信息","A",
        {"B038-1","B038-2","B038-3","B038-4","B038-5","B039-1","B040-1","B208-4"});
    结构("I046-1","7280 §2.8 具体因果信息","K",
        {"B046-1","B046-2","B047-1","B048-1","B048-2","B050-1","B050-2"});
    结构("I051-1","7280 §2.8 关系先天因果信息","K",
        {"B051-1","B051-2"});
    结构("I053-1","7280 §2.8 概念因果信息","K",
        {"B053-1","B053-2","B053-3"});
    结构("I054-1","7280 §2.8 需求信息","D",
        {"B009-1","B054-1","B055-1","B056-1","B056-2","B057-1","B057-2","B057-3","B058-1","B059-1","B059-2","B060-1","B060-2","B205-1","B205-3","B205-5","B205-6","B205-7","B205-8","B205-9"});
    结构("I070-1","7280 §2.8 条件结果对信息","I",
        {"B070-2","B070-3"});
    结构("I071-1","7280 §2.8 执行步骤信息","步骤",
        {"B071-3","B072-1"});
    结构("I068-1","7280 §2.8 方法信息","M",
        {"B009-3","B018-2","B068-1","B068-2","B069-1","B070-1","B071-1","B071-2","B073-1","B073-2","B073-3","B074-1","B074-2","B074-3","B076-1","B207-1","B207-2","B207-3","B207-4","B207-8"},
        {{"B070-1","I070-1"},{"B071-2","I071-1"}});
    结构("I063-1","7280 §2.8 执行实例信息","X",
        {"B062-4","B063-1","B063-2","B065-2","B065-3","B069-2","B093-1","B206-3","B206-4","B206-6","B206-7","B206-8","B206-9"},
        {{"B063-2","I068-1"}});
    结构("I062-1","7280 §2.8 任务信息","T",
        {"B009-2","B018-1","B062-1","B062-2","B062-3","B063-3","B064-1","B064-2","B064-3","B065-1","B066-1","B066-2","B091-2","B206-1","B206-2","B206-10"},
        {{"B062-2","I054-1"},{"B063-3","I063-1"}});
    结构("I085-1","7280 §2.8 消息信息","Msg",
        {"B085-1","B085-2","B085-3","B085-4","B086-1","B086-2","B086-3","B088-2","B104-1","B105-1","B108-1"});
    结构("I209-1","7280 §2.8 词条信息","W",
        {"B209-1","B209-2"});
}

std::vector<底册材料> 全量底册材料(bool 含信息级) {
    std::vector<底册材料> r;
    r.reserve(252 + (含信息级 ? 信息级项数 : 0));
    const auto 复用 = [&](std::string_view 编号, std::string_view 自键) {
        需(底册关系自键(编号) == 自键);
        r.push_back({编号, {}, {}, {}});
    };
    const auto 声明 = [&](std::string_view 编号, std::string_view 依据,
        std::vector<底册角色材料> 角色, std::vector<底册子项材料> 子项,
        std::optional<std::int64_t> 存在见证位 = {}, std::optional<选择器> 基础读口 = {},
        std::optional<std::int64_t> 合取共享输出位 = {}) {
        r.push_back({编号, 依据, std::move(角色), std::move(子项), 存在见证位, 基础读口, 合取共享输出位});
    };
#include "关系概念.底册声明.inc"
    需(r.size()==252);
    if (含信息级) 追加信息级定义(r);
    return r;
}
struct 底册编码端点 final {
    关联槽 R;
    std::map<std::int64_t, 关联槽> 位;
};
基础组内字段内容 作为内字段(const 关联槽& x) {
    return std::visit([](auto id)->基础组内字段内容 { return id; }, x);
}
} // namespace

统一关系定义读取 关系概念类::按底册编号读取关系定义(std::string_view 编号) const noexcept {
    if (编号.empty()) return {RS::输入不合法};
    try {
        std::lock_guard 锁(互斥_);
        关系结构读取 读;
        const auto R = 读.自键(底册关系自键(编号));
        if (!R) return {RS::定义未登记};
        return 读取关系定义(*R);
    } catch (RS s) { return {s}; }
    catch (const std::bad_alloc&) { return {RS::资源失败}; }
    catch (const std::length_error&) { return {RS::资源失败}; }
    catch (...) { return {RS::结构不一致}; }
}

统一关系状态 关系概念类::初始化底册关系定义(稳定编码 组织根) const noexcept {
    try {
        std::unique_lock 锁(互斥_);
        需(有效(组织根) && 组织根 == 自然语言组织根节点, RS::写入拒绝);
        const auto 材料 = 全量底册材料(true);
        需(材料.size() == 252 + 信息级项数);
        关系结构读取 读;
        const auto k = 定位键组(读);
        const auto 根 = 核登记根(读, k);
        核组织父(读.取(根), 组织根);
        for (std::size_t i = 声明型; i < 先天句型型; ++i) 需(有效(k.键[i]), RS::依赖未就绪);
        std::map<std::string_view,底册编码端点> 端点;
        基础节点组追加请求 请求;
        std::size_t 已有声明 = 0, 新声明 = 0;
        for (const auto& 项 : 材料) {
            const auto 自键 = 底册关系自键(项.编号);
            需(项.编号 != "B007-2" && !端点.contains(项.编号));
            if (auto 已有 = 读.自键(自键)) {
                const auto& R节点 = 读.取(*已有);
                核组织父(R节点, 根);
                const auto 类 = 节点字段<稳定编码>(R节点, k.类型字段);
                需(项.依据.empty() ? (类 == k.键[基础型] || 类 == k.键[复合型]) : (类 == k.键[声明型]),
                    RS::定义冲突);
                已有声明 += !项.依据.empty();
                auto& 登记 = 端点.try_emplace(项.编号, 底册编码端点{*已有,{}}).first->second;
                for (auto n : 组织子节点(R节点)) {
                    const auto& 字段 = 读.取(n);
                    if (节点字段<稳定编码>(字段,k.类型字段) == k.键[角色型])
                        需(登记.位.emplace(节点字段<std::int64_t>(字段,k.键[位置键]),n).second);
                }
                continue;
            }
            需(!项.依据.empty() && !项.角色.empty(), RS::定义未登记);
            const auto R = 增节点(请求, {{k.类型字段,k.键[声明型]},
                {k.键[底册编号键],基础值{std::string(项.编号)}},
                {k.键[正式依据键],基础值{std::string(项.依据)}}}, 自键);
            if (项.存在见证位)
                请求.新节点组[R.索引].字段组.push_back({k.键[存在见证键], 基础值{*项.存在见证位}});
            if (项.基础读口)
                请求.新节点组[R.索引].字段组.push_back({k.键[选择器键], 基础值{std::string(选择器规格(*项.基础读口).自键)}});
            if (项.合取共享输出位)
                请求.新节点组[R.索引].字段组.push_back({k.键[合取共享输出键], 基础值{*项.合取共享输出位}});
            挂(请求, 根, R);
            auto& 登记 = 端点.try_emplace(项.编号, 底册编码端点{R,{}}).first->second;
            for (std::size_t i = 0; i < 项.角色.size(); ++i) {
                const auto& r = 项.角色[i];
                const auto 位 = static_cast<std::int64_t>(i);
                需(!r.名称.empty() && !r.类型.empty() && r.最少 >= 0
                    && (r.最多 == -1 || r.最多 >= r.最少));
                const auto 槽 = 增节点(请求, {{k.类型字段,k.键[角色型]},
                    {k.键[位置键],基础值{位}},
                    {k.键[可见键],基础值{std::int64_t(r.对外 ? 统一关系可见性::对外 : 统一关系可见性::内部)}},
                    {k.键[最小键],基础值{r.最少}}, {k.键[最大键],基础值{r.最多}},
                    {k.键[声明角色名键],基础值{std::string(r.名称)}},
                    {k.键[声明材料类型键],基础值{std::string(r.类型)}}});
                登记.位.emplace(位, 槽);
                挂(请求, R, 槽);
            }
            for (const auto& 子 : 项.子项) {
                需(子.编号 != 项.编号 && 端点.contains(子.编号), RS::定义未登记);
                const auto& 子端 = 端点.at(子.编号);
                const auto 子节点 = 增节点(请求, {{k.类型字段,k.键[子项型]},
                    {k.键[子关系键],作为内字段(子端.R)}});
                挂(请求, R, 子节点);
                for (const auto& m : 子.映射) {
                    需(子端.位.contains(m.子位) && 登记.位.contains(m.本位));
                    const auto 映射 = 增节点(请求, {{k.类型字段,k.键[映射型]},
                        {k.键[子位键],作为内字段(子端.位.at(m.子位))},
                        {k.键[本位键],作为内字段(登记.位.at(m.本位))}});
                    挂(请求, 子节点, 映射);
                }
            }
            ++新声明;
        }
        需(已有声明 + 新声明 == 246 + 信息级项数 && (!已有声明 || !新声明), RS::定义冲突);
        if (新声明) {
            请求.预期联合节点组 = 读.读据();
            const auto r = 全局基础数据集.原子追加节点组(请求);
            if (r.状态 != AS::已完成) return 追加状态(r.状态);
        }

        // 独立按自键和根回读，不把发表回执计作读回，也不在读回时求值。
        关系结构读取 回读;
        const auto 回读键 = 定位键组(回读);
        const auto 回读根 = 核登记根(回读, 回读键);
        关系闭包 闭包;
        std::set<稳定编码> 路径, 实际身份;
        for (const auto& 项 : 材料) {
            const auto R = 回读.自键(底册关系自键(项.编号));
            需(R && 实际身份.insert(*R).second);
            解码关系(回读, 回读键, 回读根, *R, 路径, 闭包);
            const auto& 定义 = 闭包.at(*R).定义;
            if (项.依据.empty()) continue;
            const auto* 体 = std::get_if<统一关系声明体>(&定义.体);
            需(体 && 体->底册编号 == 项.编号 && 体->正式依据 == 项.依据
                && 体->存在见证位 == 项.存在见证位 && 体->基础读口 == 项.基础读口
                && 体->合取共享输出位 == 项.合取共享输出位
                && 定义.角色.size() == 项.角色.size() && 体->子项.size() == 项.子项.size());
            for (std::size_t i = 0; i < 项.角色.size(); ++i) {
                const auto& a = 项.角色[i];
                const auto& b = 定义.角色[i];
                需(a.名称 == b.声明角色名 && a.类型 == b.声明类型
                    && a.最少 == b.最小 && a.最多 == b.最大
                    && a.对外 == (b.可见性 == 统一关系可见性::对外));
            }
            for (std::size_t i = 0; i < 项.子项.size(); ++i) {
                const auto& a = 项.子项[i];
                const auto& b = 体->子项[i];
                auto 预期 = a.映射;
                std::sort(预期.begin(), 预期.end());
                需(回读.自键(底册关系自键(a.编号)) == b.子关系 && b.映射 == 预期);
            }
        }
        需(实际身份.size() == 材料.size() && 闭包.size()==实际身份.size());
        核读据(回读.读据());
        // 底册不包含后天定义。用正式登记根的全部成员更新原定位表，保留已核对的后天身份。
        同步登记定位(回读根, 组织子节点(回读.取(回读根)));
        锁.unlock();
        // 仅投影已独立解码且逐项比对通过的正式身份，不用登记请求作为回读证据。
        try {
            for (const auto& [id,记录] : 闭包) {
                const auto* 体=std::get_if<统一关系声明体>(&记录.定义.体);
                if (!体 || !体->底册编号.starts_with("I")) continue;
                std::wstring 行(体->底册编号.begin(),体->底册编号.end());
                行+=L" R="+std::to_wstring(id.值)+L" 角色="+std::to_wstring(记录.定义.角色.size())
                    +L" 子项="+std::to_wstring(体->子项.size());
                for (const auto& 子 : 体->子项) {
                    const auto* 下=std::get_if<统一关系声明体>(&闭包.at(子.子关系).定义.体);
                    if (下 && 下->底册编号.starts_with("I"))
                        行+=L" 下层="+std::to_wstring(子.子关系.值)+L"@"+std::to_wstring(子.映射.front().本位);
                }
                (void)记录运行日志(L"关系概念",L"先天信息结构独读",行);
            }
        } catch (...) { /* 诊断失败不影响已核实的正式定义。 */ }
        return 新声明 ? RS::已建立 : RS::已复用;
    } catch (RS s) { return s; }
    catch (const std::bad_alloc&) { return RS::资源失败; }
    catch (const std::length_error&) { return RS::资源失败; }
    catch (...) { return RS::结构不一致; }
}


namespace {
struct 句型结构规格 final {
    新表达用途 用途;
    std::vector<std::int64_t> 待求;
    bool operator==(const 句型结构规格&) const = default;
};

std::vector<句型结构规格> 底册句型材料(std::string_view 编号) {
    using U = 新表达用途;
    // 三种用途共用原关系；祈使仅请求核查，不表示动作或写入能力。
    std::vector<句型结构规格> 材料{{U::陈述,{}}, {U::疑问,{}}, {U::祈使,{}}};
    const auto 补查询 = [&](std::int64_t 位) {
        材料.push_back({U::疑问,{位}});
        材料.push_back({U::祈使,{位}});
    };
    // 只选有明确方向的求取形状。未开放求值不妨碍声明句型。
    if (编号 == "B001-1" || 编号 == "B002-1" || 编号 == "B021-1"
        || 编号 == "B023-1" || 编号 == "B025-1" || 编号 == "B055-1"
        || 编号 == "B062-2" || 编号 == "B082-1" || 编号 == "B108-3"
        || 编号 == "C061-1" || 编号 == "C082-1")
        补查询(1);
    if (编号 == "B062-2") 补查询(0);
    if (编号 == "B070-1" || 编号 == "B070-2" || 编号 == "B070-3"
        || 编号 == "B071-1" || 编号 == "B071-2" || 编号 == "B071-3")
        补查询(1);
    if (编号 == "B069-1" || 编号 == "B072-1" || 编号 == "C030-1") 补查询(2);
    return 材料;
}

std::string 先天句型自键(std::string_view 底册号, const 句型结构规格& 结构) {
    auto s = std::string(前缀) + "先天句型/" + std::string(底册号)
        + "/" + std::to_string(static_cast<int>(结构.用途)) + "/待求";
    for (auto 位 : 结构.待求) s += "/" + std::to_string(位);
    return s;
}

void 核先天句型结构(const 统一关系定义& 定义, const 句型结构规格& 结构) {
    需(结构.用途 == 新表达用途::陈述 || 结构.用途 == 新表达用途::疑问
        || 结构.用途 == 新表达用途::祈使);
    需(结构.待求.empty() || 结构.用途 != 新表达用途::陈述);
    需(std::ranges::is_sorted(结构.待求)
        && std::adjacent_find(结构.待求.begin(),结构.待求.end()) == 结构.待求.end());
    for (auto 位 : 结构.待求) 需(核角色(定义,位).可见性 == 统一关系可见性::对外);
}

// 同组都是必需标记。一次共享锁内查全，自键和联合读据仍逐项核实。
// 不用于尚可缺失的句型，也不将写前的身份带到发表后的独立读回。
std::vector<稳定编码> 批核底册必需自键(关系结构读取& 读,
    const std::vector<std::string>& 标记, RS 缺失) {
    const std::vector<std::string_view> 名组(标记.begin(), 标记.end());
    auto 批 = 读取基础结构自键(全局基础数据集, 名组);
    if (批.状态 == BS::资源失败) throw RS::资源失败;
    if (批.状态 == BS::节点不存在) throw 缺失;
    需(批.状态 == BS::已完成 && 批.节点组.size() == 标记.size());
    for (std::size_t i = 0; i < 标记.size(); ++i)
        读.核自键(标记[i], 批.节点组[i]);
    return std::move(批.节点组);
}

std::vector<先天关系句型项> 解码句型组(关系结构读取& 读, const 关系键组& k,
    稳定编码 R, const 统一关系定义& 定义) {
    std::vector<先天关系句型项> 结果;
    if (!有效(k.键[句型引用键])) return 结果;
    std::vector<统一关系角色规格> 对外;
    for (const auto& 位 : 定义.角色)
        if (位.可见性 == 统一关系可见性::对外) 对外.push_back(位);
    需(!对外.empty());
    const auto& 关系 = 读.取(R);
    std::vector<句型结构规格> 已见;
    std::vector<std::string> 标记;
    for (const auto& f : 关系.结构.字段组) {
        if (f.字段节点 != k.键[句型引用键]) continue;
        const auto* id = std::get_if<稳定编码>(&f.内容);
        需(id && 有效(*id));
        const auto& 项 = 读.取(*id);
        核已知字段(项, {k.类型字段,k.键[句型所属关系键],k.键[句型用途键],k.键[句型待求位键]},true);
        需(节点字段<稳定编码>(项,k.类型字段) == k.键[先天句型型]
            && 节点字段<稳定编码>(项,k.键[句型所属关系键]) == R
            && 项.出向外部关系组.empty() && 项.入向外部关系组.empty());
        const auto 标签 = 节点字段<std::int64_t>(项,k.键[句型用途键]);
        需(标签 >= static_cast<int>(新表达用途::陈述) && 标签 <= static_cast<int>(新表达用途::祈使));
        句型结构规格 结构{static_cast<新表达用途>(标签),
            节点字段<std::vector<std::int64_t>>(项,k.键[句型待求位键])};
        核先天句型结构(定义,结构);
        需(std::ranges::find(已见,结构) == 已见.end(),RS::定义冲突);
        已见.push_back(结构);
        标记.push_back(节点字段<std::string>(项,*id));
        需(标记.back().starts_with(std::string(前缀) + "先天句型/"));
        std::vector<std::int64_t> 输入;
        for (const auto& 位 : 对外)
            if (!std::ranges::binary_search(结构.待求, 位.逻辑位置)) 输入.push_back(位.逻辑位置);
        结果.push_back({*id,R,结构.用途,std::move(结构.待求),对外,std::move(输入)});
    }
    if (!标记.empty()) {
        // 先按引用次序对齐每个实际标记与身份，确认后才按身份排序。
        const auto 身份 = 批核底册必需自键(读,标记,RS::结构不一致);
        for (std::size_t i = 0; i < 身份.size(); ++i) 需(身份[i] == 结果[i].身份);
    }
    std::sort(结果.begin(),结果.end(),[](const auto& a,const auto& b){return a.身份 < b.身份;});
    return 结果;
}

std::vector<先天关系句型项> 解码已登记句型组(关系结构读取& 读, const 关系键组& k,
    稳定编码 根, const std::vector<稳定编码>& 定义组, 稳定编码 R) {
    // 组织子节点按稳定编码升序返回，同批共享根的成员范围。
    if (!std::binary_search(定义组.begin(),定义组.end(),R)) {
        核读据(读.读据());
        throw RS::定义未登记;
    }
    关系闭包 闭包;
    std::set<稳定编码> 路径;
    解码关系(读,k,根,R,路径,闭包);
    return 解码句型组(读,k,R,闭包.at(R).定义);
}

void 核底册句型组(关系结构读取& 读, std::string_view 编号,
    const std::vector<先天关系句型项>& 实际) {
    const auto 预期 = 底册句型材料(编号);
    需(实际.size() == 预期.size(), RS::定义冲突);
    // 解码句型组已逐项核过实际自键的唯一身份，再用同一快照比对底册要求的标记。
    for (const auto& s : 预期) {
        const auto i = std::ranges::find_if(实际,[&](const auto& v){
            return v.用途 == s.用途 && v.待求角色位 == s.待求;
        });
        需(i != 实际.end() && 节点字段<std::string>(读.取(i->身份),i->身份)
            == 先天句型自键(编号,s), RS::定义冲突);
    }
}
} // namespace

统一关系状态 关系概念类::初始化底册先天句型(稳定编码 组织根) const noexcept {
    HY_EGO_TIME_FUNCTION(L"初始化底册先天句型");
    try {
        std::lock_guard 锁(互斥_);
        需(有效(组织根) && 组织根 == 自然语言组织根节点, RS::写入拒绝);
        // 只在原有初始化写入口建立 schema；正式读取从不补建。
        {
            关系结构读取 读;
            const auto k = 定位键组(读);
            const auto 根 = 核登记根(读,k);
            核组织父(读.取(根),组织根);
            基础节点组追加请求 请求;
            for (std::size_t i = 先天句型型; i < 键数; ++i)
                if (!有效(k.键[i])) 增节点(请求,{},std::string(前缀)+std::string(后缀[i]));
            if (!请求.新节点组.empty()) {
                请求.预期联合节点组 = 读.读据();
                const auto s = 全局基础数据集.原子追加节点组(请求).状态;
                if (s != AS::已完成) return 追加状态(s);
            }
        }

        关系结构读取 读;
        const auto k = 定位键组(读);
        const auto 根 = 核登记根(读,k);
        核组织父(读.取(根),组织根);
        基础节点组追加请求 请求;
        const auto 底册 = 全量底册材料(false);
        std::vector<std::string> 关系标记;
        关系标记.reserve(底册.size());
        for (const auto& 项 : 底册) 关系标记.push_back(底册关系自键(项.编号));
        const auto 关系组 = 批核底册必需自键(读,关系标记,RS::定义未登记);
        std::set<稳定编码> 核过关系;
        for (std::size_t i = 0; i < 底册.size(); ++i) {
            const auto 编号 = 底册[i].编号;
            const auto R = 关系组[i];
            std::set<稳定编码> 路径;
            关系闭包 闭包;
            需(核过关系.insert(R).second, RS::定义冲突);
            解码关系(读,k,根,R,路径,闭包);
            const auto& 定义 = 闭包.at(R).定义;
            const auto 实际 = 解码句型组(读,k,R,定义);
            const auto 预期 = 底册句型材料(编号);
            for (const auto& 已绑定 : 实际) {
                const 句型结构规格 结构{已绑定.用途,已绑定.待求角色位};
                // 解码已核实际标记的唯一身份。这里只核同一份快照的标记是否符合底册。
                需(std::ranges::find(预期,结构) != 预期.end()
                    && 节点字段<std::string>(读.取(已绑定.身份),已绑定.身份)
                        == 先天句型自键(编号,结构),RS::定义冲突);
            }
            for (const auto& s : 预期) {
                if (std::ranges::any_of(实际,[&](const auto& v){
                    return v.用途 == s.用途 && v.待求角色位 == s.待求;
                })) continue;
                核先天句型结构(定义,s);
                auto key = 先天句型自键(编号,s);
                需(!读.自键(key),RS::定义冲突);
                const auto id = 增节点(请求,{{k.类型字段,k.键[先天句型型]},
                    {k.键[句型所属关系键],R},{k.键[句型用途键],基础值{static_cast<std::int64_t>(s.用途)}},
                    {k.键[句型待求位键],基础值{s.待求}}},std::move(key));
                请求.追加字段组.push_back({R,k.键[句型引用键],id});
            }
        }
        if (请求.新节点组.empty()) {
            核读据(读.读据());
            return RS::已复用;
        }
        请求.预期联合节点组 = 读.读据();
        const auto s = 全局基础数据集.原子追加节点组(请求).状态;
        if (s != AS::已完成) return 追加状态(s);

        // 发布后重新定位一次。整批读据包含键、登记根、关系闭包与句型，返回前一并核同。
        关系结构读取 回读;
        const auto 回读关系组 = 批核底册必需自键(回读,关系标记,RS::定义未登记);
        const auto 回读键 = 定位键组(回读);
        const auto 回读根 = 核登记根(回读,回读键);
        const auto 定义组 = 组织子节点(回读.取(回读根));
        for (std::size_t i = 0; i < 底册.size(); ++i) {
            const auto 实际 = 解码已登记句型组(回读,回读键,回读根,定义组,回读关系组[i]);
            核底册句型组(回读,底册[i].编号,实际);
        }
        核读据(回读.读据());
        return RS::已建立;
    } catch (RS s) { return s; }
    catch (const std::bad_alloc&) { return RS::资源失败; }
    catch (const std::length_error&) { return RS::资源失败; }
    catch (...) { return RS::结构不一致; }
}

先天关系句型读取结果 关系概念类::读取先天句型组(稳定编码 R) const noexcept {
    if (!有效(R)) return {RS::输入不合法};
    try {
        std::lock_guard 锁(互斥_);
        关系结构读取 读;
        const auto k = 定位键组(读);
        const auto 根 = 核登记根(读,k);
        const auto 定义组 = 组织子节点(读.取(根));
        auto 结果 = 解码已登记句型组(读,k,根,定义组,R);
        auto 读据 = 读.读据();
        核读据(读据);
        return {RS::已读取,std::move(结果),std::move(读据)};
    } catch (RS s) { return {s}; }
    catch (const std::bad_alloc&) { return {RS::资源失败}; }
    catch (const std::length_error&) { return {RS::资源失败}; }
    catch (...) { return {RS::结构不一致}; }
}

统一关系登记结果 关系概念类::登记隔离关系定义(稳定编码 组织根,
    const 统一关系定义& 声明, std::optional<std::string_view> 自键) const noexcept {
    return 登记定义内部(组织根,声明,自键);
}

// 两条链均已被校验定义规整为从源到目标的唯一拓扑次序。
// 逐边核同一子定义和同一子位，局部位置只允许双射重命名。
static bool 同一学习链(const 统一关系定义& a,const 统一关系定义& b) {
    using 链=std::vector<统一关系子项>;
    const auto* x=std::get_if<链>(&a.体);
    const auto* y=std::get_if<链>(&b.体);
    if (!x || !y || a.唯一见证位 || b.唯一见证位 || x->size()!=y->size()
        || a.角色.size()!=b.角色.size()) return false;
    std::map<std::int64_t,std::int64_t> 正,逆;
    for (std::size_t i=0;i<x->size();++i) {
        const auto& p=(*x)[i];
        const auto& q=(*y)[i];
        if (p.子关系!=q.子关系 || p.映射.size()!=q.映射.size()) return false;
        for (std::size_t j=0;j<p.映射.size();++j) {
            const auto u=p.映射[j],v=q.映射[j];
            if (u.子位!=v.子位 || 正.emplace(u.本位,v.本位).first->second!=v.本位
                || 逆.emplace(v.本位,u.本位).first->second!=u.本位) return false;
            auto r=核角色(a,u.本位);
            r.逻辑位置=v.本位;
            if (r!=核角色(b,v.本位)) return false;
        }
    }
    return 正.size()==a.角色.size();
}


统一关系登记结果 关系概念类::登记学习组合(const 统一关系定义& d,
    const std::vector<基础联合节点快照>& 保护) const noexcept {
    if (保护.empty() || d.唯一见证位 || !std::holds_alternative<std::vector<统一关系子项>>(d.体))
        return {RS::写入拒绝};
    return 登记定义内部(自然语言组织根节点,d,{},&保护);
}

统一关系登记结果 关系概念类::登记定义内部(稳定编码 组织根,
    const 统一关系定义& 声明, std::optional<std::string_view> 自键,
    const std::vector<基础联合节点快照>* 学习依据) const noexcept {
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
        std::vector<稳定编码> 成员;
        std::set<稳定编码> 路径;
        if (k.登记根) {
            const auto 根 = 核登记根(读, k);
            核组织父(读.取(根), 组织根);
            成员 = 组织子节点(读.取(根));
            同步登记定位(根,成员);
            if (auto chain = std::get_if<std::vector<统一关系子项>>(&声明.体)) {
                for (const auto& child : *chain) {
                    需(std::binary_search(成员.begin(),成员.end(),child.子关系),RS::定义未登记);
                    解码关系(读,k,根,child.子关系,路径,闭包);
                }
            }
        }
        if (学习依据) {
            for (const auto& n:*学习依据) {
                const auto& 实=读.取(n.结构.节点.编码);
                需(实.结构.节点==n.结构.节点 && 实.结构.字段组==n.结构.字段组 && 实.入向字段组==n.入向字段组
                    && 实.入向外部关系组==n.入向外部关系组 && 实.出向外部关系组==n.出向外部关系组,
                    RS::前提已变化);
            }
        }
        const auto 定稿 = 校验定义({}, 声明, 闭包).定义;
        std::optional<稳定编码> 同义;
        if (k.登记根) {
            const auto& buckets = 登记定位().桶;
            const auto hit = buckets.find(取登记签名(定稿));
            if (hit != buckets.end()) for (const auto id : hit->second) {
                解码关系(读,k,*k.登记根,id,路径,闭包);
                const auto& def = 闭包.at(id).定义;
                if (def != 定稿 && !(学习依据 && 同一学习链(def,定稿))) continue;
                if (同义) return {RS::定义冲突};
                同义 = id;
            }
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
