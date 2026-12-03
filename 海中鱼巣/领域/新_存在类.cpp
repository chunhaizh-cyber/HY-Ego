#include "新_存在类.h"
#include "恢复.服务对象所有者.h"
#include "../核心/基础数据集.持久运行包.h"
#include "../核心/容错检查.h"

#include <algorithm>
#include <array>
#include <new>
#include <string_view>
#include <map>
#include <mutex>
#include <set>
#include <stdexcept>

namespace 海中鱼巣 {

namespace 领域同步内部 {
// 与特征实现共享私有同步域；E/F互相核验时不得形成两把锁的反序等待。
extern std::recursive_mutex 存在特征互斥;
}

namespace {

std::recursive_mutex& 新存在互斥 = 领域同步内部::存在特征互斥;

稳定编码 节点类型字段{};
稳定编码 存在节点类型{};
稳定编码 实例特征字段{};
稳定编码 专属存在概念字段{};
稳定编码 存在清理中字段{}, 存在清理中标记节点{};

struct 存在结构自键位置 final {
    std::string_view 标记;
    稳定编码* 节点;
};

// 字面结构身份不随代码标识符改名而改变。
constexpr std::array<存在结构自键位置, 6> 存在结构自键组{{
    {"HY-Ego/7150/节点类型字段/v1", &节点类型字段},
    {"HY-Ego/7150/存在节点类型/v1", &存在节点类型},
    {"HY-Ego/7150/实例特征字段/v1", &实例特征字段},
    {"HY-Ego/7150/专属存在概念字段/v1", &专属存在概念字段},
    {"HY-Ego/7150/存在清理中字段/v1", &存在清理中字段},
    {"HY-Ego/7150/存在清理中标记节点/v1", &存在清理中标记节点},
}};
bool 存在结构已发表 = false;

基础结构操作状态 发表存在结构自键() {
    std::array<基础自键定义, 存在结构自键组.size()> 定义{};
    for (std::size_t i = 0; i < 定义.size(); ++i)
        定义[i] = {存在结构自键组[i].标记, *存在结构自键组[i].节点};
    return 发表基础结构自键(全局基础数据集, 定义);
}

稳定编码 查找恢复存在结构键(const 基础结构自键读回& 读回, const 稳定编码* 位置) {
    const auto 项 = std::ranges::find(存在结构自键组, 位置, &存在结构自键位置::节点);
    return 项 == 存在结构自键组.end()
        ? 稳定编码{} : 读回.节点组[static_cast<std::size_t>(项 - 存在结构自键组.begin())];
}

constexpr std::array<std::string_view, 2> 自我单例角色自键{
    "HY-Ego/7150/项目自我单例角色/v1", "HY-Ego/7150/单例角色目标字段/v1"};
std::array<稳定编码, 2> 自我单例角色结构{};
const 新_存在类* 存在恢复所有者 = nullptr;

void 清除存在恢复绑定() noexcept {
    for (const auto& 项 : 存在结构自键组) *项.节点 = {};
    自我单例角色结构 = {};
    存在结构已发表 = false;
    存在恢复所有者 = nullptr;
}

constexpr std::int64_t 存在组成子存在关系角色 = 2;

bool 节点仍存在(稳定编码 节点) noexcept {
    return 有效(节点) && 全局基础数据集.查询节点(节点).has_value();
}

bool 结构已初始化() noexcept {
    return 存在结构已发表
        && std::ranges::all_of(存在结构自键组, [](const auto& 项) { return 有效(*项.节点); });
}

bool 结构仍存在() noexcept {
    return 结构已初始化()
        && std::ranges::all_of(存在结构自键组, [](const auto& 项) { return 节点仍存在(*项.节点); });
}

std::optional<稳定编码> 读取唯一节点字段(
    稳定编码 节点, 稳定编码 字段) {
    const auto 字段组 = 全局基础数据集.查询字段(节点, 字段);
    if (字段组.size() != 1) return std::nullopt;
    const auto* 目标 = std::get_if<稳定编码>(&字段组.front().内容);
    return 目标 ? std::optional<稳定编码>{*目标} : std::nullopt;
}

void 排序去重(std::vector<稳定编码>& 节点组) {
    std::sort(节点组.begin(), 节点组.end());
    节点组.erase(std::unique(节点组.begin(), 节点组.end()), 节点组.end());
}

std::vector<基础外部关系> 查询父存在关系(稳定编码 存在节点) {
    std::vector<基础外部关系> 结果;
    for (const auto& 关系 : 全局基础数据集.查询目标关系(
        存在节点, 基础外部关系类型::父子)) {
        if (关系.角色或顺序 == 存在组成子存在关系角色) 结果.push_back(关系);
    }
    return 结果;
}

std::vector<基础外部关系> 查询子存在关系(稳定编码 存在节点) {
    std::vector<基础外部关系> 结果;
    for (const auto& 关系 : 全局基础数据集.查询源关系(
        存在节点, 基础外部关系类型::父子)) {
        if (关系.角色或顺序 == 存在组成子存在关系角色) 结果.push_back(关系);
    }
    return 结果;
}

bool 子存在向下可达(稳定编码 起点, 稳定编码 目标) {
    std::vector<稳定编码> 待访问{起点};
    std::set<std::uint64_t> 已访问;
    while (!待访问.empty()) {
        const auto 当前 = 待访问.back();
        待访问.pop_back();
        if (当前 == 目标) return true;
        if (!已访问.insert(当前.值).second) continue;
        for (const auto& 关系 : 查询子存在关系(当前)) {
            待访问.push_back(关系.目标节点);
        }
    }
    return false;
}

bool 特征写入成功(const 新特征值添加结果& 结果) noexcept {
    return 结果.状态 == 新特征写入状态::已完成
        || 结果.状态 == 新特征写入状态::无变化;
}

bool 实例强时间有效(const 新状态强时间& 时间) noexcept {
    return 时间.语义 == 新状态时间语义::实例绝对UTC
        && 时间.纳秒 >= 0;
}

struct 匹配存在结构投影 final {
    稳定编码 存在节点, 专属存在概念节点;
    std::vector<稳定编码> 顶层特征节点组;
    friend bool operator==(const 匹配存在结构投影&, const 匹配存在结构投影&) = default;
};

std::optional<匹配存在结构投影> 读取匹配存在结构投影(稳定编码 节点) {
    std::lock_guard 锁(新存在互斥);
    if (!结构仍存在())
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取匹配存在结构投影", L"存在结构未初始化或已损坏。");
    if (!节点仍存在(节点)) return {};
    const auto 类型组 = 全局基础数据集.查询字段(节点, 节点类型字段);
    if (类型组.empty()) return {};
    const auto* 类型 = std::get_if<稳定编码>(&类型组.front().内容);
    if (类型组.size() != 1 || !类型 || !节点仍存在(*类型))
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取匹配存在结构投影", L"存在身份字段损坏或重复。");
    if (*类型 != 存在节点类型) return {};
    const auto 专属 = 读取唯一节点字段(节点, 专属存在概念字段);
    if (!专属 || !节点仍存在(*专属))
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取匹配存在结构投影", L"合法存在的专属概念引用不完整。");
    匹配存在结构投影 结果{节点, *专属, {}};
    std::set<稳定编码> 已见;
    for (const auto& 字段 : 全局基础数据集.查询字段(节点, 实例特征字段)) {
        const auto* F = std::get_if<稳定编码>(&字段.内容);
        if (!F || !节点仍存在(*F) || !已见.insert(*F).second)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取匹配存在结构投影", L"存在特征持有字段损坏或重复。");
        结果.顶层特征节点组.push_back(*F);
    }
    std::sort(结果.顶层特征节点组.begin(), 结果.顶层特征节点组.end());
    return 结果;
}

bool 匹配定义需要外部依据(const 新特征匹配定义快照& 定义) noexcept {
    return 定义.材料类型 == 特征概念材料物理类型::存在节点引用
        || 定义.比较规则 == 特征概念比较规则::存在身份精确
        || 定义.比较规则 == 特征概念比较规则::服务任务集合身份判等
        || 定义.比较规则 == 特征概念比较规则::存在集合身份判等
        || std::holds_alternative<特征概念存在集合值域>(定义.值域)
        || std::holds_alternative<特征概念任务集合值域>(定义.值域)
        || std::holds_alternative<特征概念存在引用值域>(定义.值域);
}

新存在概念匹配结果 比较存在匹配快照(const 新_特征类& 特征服务,
    const 新存在概念匹配材料& 材料, std::vector<稳定编码>* 尚缺固定依据) {
    if (!有效(材料.存在节点) || !有效(材料.专属存在概念节点) || !有效(材料.目标存在概念节点))
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"比较存在匹配快照", L"捕获材料缺少正式身份。");
    std::map<稳定编码, const 新特征匹配实例快照*> 实际索引;
    for (const auto& 实际 : 材料.实际特征组) {
        if (!有效(实际.特征节点) || !有效(实际.定义.概念节点) || !有效(实际.定义.特征类型根)
            || 实际.上级特征节点 || !实际索引.emplace(实际.定义.特征类型根, &实际).second)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"比较存在匹配快照", L"实际顶层特征结构非法或同类型重复。");
    }
    新存在概念匹配结果 结果;
    std::set<稳定编码> 已见必需;
    for (const auto& 必需 : 材料.必需特征组) {
        const auto FT = 必需.来源.特征类型概念;
        if (!有效(FT) || !有效(必需.来源.具体特征概念)
            || 必需.定义.特征类型根 != FT || 必需.定义.概念节点 != 必需.来源.具体特征概念
            || !已见必需.insert(FT).second)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"比较存在匹配快照", L"必需特征清单与捕获定义不一致。");
        const auto 位置 = 实际索引.find(FT);
        if (位置 == 实际索引.end() || (!位置->second->当前值 && !位置->second->实例区间值)) {
            结果.缺少特征类型组.push_back(FT);
            continue;
        }
        const auto& 实际 = *位置->second;
        const auto 比较 = 特征服务.比较捕获特征值域(实际, 必需.定义);
        if (比较.状态 == 新特征比较状态::规则不支持 || 比较.状态 == 新特征比较状态::单位不相容
            || 比较.状态 == 新特征比较状态::材料类型不相容 || 比较.状态 == 新特征比较状态::概念不相容) {
            结果.缺少特征类型组.push_back(FT);
            if (尚缺固定依据 && 比较.状态 == 新特征比较状态::规则不支持
                && (匹配定义需要外部依据(实际.定义) || 匹配定义需要外部依据(必需.定义)
                    || (实际.实例区间值 && (std::holds_alternative<特征概念任务集合值域>(*实际.实例区间值)
                        || std::holds_alternative<特征概念存在引用值域>(*实际.实例区间值)))))
                尚缺固定依据->push_back(FT);
            continue;
        }
        if (比较.状态 != 新特征比较状态::已完成 || !比较.关系编码)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"比较存在匹配快照", L"固定材料比较未完成。");
        const auto 关系 = static_cast<特征概念值域关系>(*比较.关系编码);
        if (关系 == 特征概念值域关系::相等 || 关系 == 特征概念值域关系::右包含左) continue;
        if (关系 != 特征概念值域关系::左包含右 && 关系 != 特征概念值域关系::相交
            && 关系 != 特征概念值域关系::分离)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"比较存在匹配快照", L"固定材料比较返回非法关系。");
        if (实际.当前值 || 关系 == 特征概念值域关系::分离) 结果.不符合特征类型组.push_back(FT);
        else 结果.缺少特征类型组.push_back(FT);
    }
    排序去重(结果.缺少特征类型组);
    排序去重(结果.不符合特征类型组);
    if (尚缺固定依据) 排序去重(*尚缺固定依据);
    结果.状态 = !结果.不符合特征类型组.empty() ? 新存在概念匹配状态::不符合
        : !结果.缺少特征类型组.empty() ? 新存在概念匹配状态::材料不足 : 新存在概念匹配状态::匹配;
    return 结果;
}

} // namespace

新_存在类::新_存在类(
    新_特征类& 特征服务,
    概念_存在类& 存在概念服务,
    新_状态类& 状态服务) noexcept
    : 特征服务_(特征服务),
      存在概念服务_(存在概念服务),
      状态服务_(状态服务) {}

新_存在类::~新_存在类() noexcept {
    std::lock_guard 锁(新存在互斥);
    if (存在恢复所有者 == this) 清除存在恢复绑定();
}

基础持久状态 新_存在类::恢复当前权威(const 基础持久视图& 视图, 稳定编码 自我,
    std::vector<稳定编码>& 顶层特征, bool 核同冷建实例) noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    using C = 特征概念规则状态;
    顶层特征.clear();
    const auto 映射 = [](B 状态) {
        if (状态 == B::资源失败) return S::资源失败;
        if (状态 == B::节点不存在) return S::材料不完整;
        return S::结构冲突;
    };
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return S::入口拒绝;
        if (会话->读取().get() != &视图) return S::前提已变化;
        const auto 结构 = 读取恢复服务存在结构(视图);
        const auto 角色 = 读取基础结构自键(视图, 自我单例角色自键);
        const auto [单例状态, E] = 读取恢复自我单例角色(视图);
        std::lock_guard 锁(新存在互斥);
        if (会话->读取().get() != &视图) return S::前提已变化;
        for (const auto 状态 : {结构.状态, 角色.状态, 单例状态})
            if (状态 != B::已完成) return 映射(状态);
        if (结构.节点组.size() != 存在结构自键组.size()
            || 角色.节点组.size() != 自我单例角色结构.size() || E != 自我) return S::结构冲突;

        if (存在恢复所有者 && 存在恢复所有者 != this) return S::结构冲突;
        const bool 首次 = !核同冷建实例 && !存在恢复所有者;
        if (首次 == 存在结构已发表) return S::结构冲突;
        for (std::size_t i = 0; i < 结构.节点组.size(); ++i)
            if (*存在结构自键组[i].节点 != (首次 ? 稳定编码{} : 结构.节点组[i])) return S::结构冲突;
        for (std::size_t i = 0; i < 自我单例角色结构.size(); ++i)
            if (自我单例角色结构[i] != (首次 ? 稳定编码{} : 角色.节点组[i])) return S::结构冲突;
        const auto 清理字段 = 查找恢复存在结构键(结构, &存在清理中字段);
        const auto 清理标记 = 查找恢复存在结构键(结构, &存在清理中标记节点);
        if (!全局基础数据集.查询目标字段(清理标记, 清理字段).empty())
            return 会话->读取().get() != &视图 ? S::前提已变化 : S::结构冲突;
        if (首次) {
            for (std::size_t i = 0; i < 结构.节点组.size(); ++i)
                *存在结构自键组[i].节点 = 结构.节点组[i];
            std::ranges::copy(角色.节点组, 自我单例角色结构.begin());
            存在结构已发表 = true;
        }

        std::vector<稳定编码> 候选;
        const auto 复核 = [&]() noexcept {
            try {
                const auto [锚点, 字段] = 自我单例角色结构;
                const auto 登记 = 全局基础数据集.查询字段(锚点, 字段);
                if (登记.size() != 1 || 登记.front().内容 != 基础字段内容{E}) return S::结构冲突;
                const auto 身份 = 读取存在身份保护可抛内部(E);
                if (身份.状态 != B::已完成) return 映射(身份.状态);
                if (!身份.信息 || 身份.信息->存在节点 != E || 身份.预期节点组.size() != 1)
                    return S::结构冲突;
                for (const auto& 项 : 身份.预期节点组.front().结构.字段组) {
                    if (项.字段节点 != 实例特征字段) continue;
                    const auto* F = std::get_if<稳定编码>(&项.内容);
                    if (!F || !有效(*F) || *F == E) return S::结构冲突;
                    候选.push_back(*F);
                }
                std::sort(候选.begin(), 候选.end());
                if (候选.empty() || std::adjacent_find(候选.begin(), 候选.end()) != 候选.end())
                    return S::结构冲突;
                const auto 成员 = 读取存在集合成员身份(E);
                if (成员.状态 == C::资源失败) return S::资源失败;
                if (成员.状态 == C::前提已变化) return S::前提已变化;
                if (成员.状态 != C::已完成 || 成员.存在节点 != E || 成员.引用存在根
                    || 成员.当前概念引用 != 身份.信息->专属存在概念节点) return S::结构冲突;
                return S::已读取;
            } catch (const std::bad_alloc&) { return S::资源失败; }
            catch (const std::length_error&) { return S::资源失败; }
            catch (...) { return S::结构冲突; }
        };
        const auto 结果 = 复核();
        const bool 视图变化 = 会话->读取().get() != &视图;
        if (视图变化 || 结果 != S::已读取) {
            if (首次) 清除存在恢复绑定();
            return 视图变化 ? S::前提已变化 : 结果;
        }
        存在恢复所有者 = this;
        顶层特征.swap(候选);
        return S::已读取;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::结构冲突; }
}

bool 新_存在类::初始化() noexcept {
    try {
        std::lock_guard 锁(新存在互斥);
        if (基础持久运行包::读取已绑定会话(全局基础数据集))
            return 存在恢复所有者 == this && 结构仍存在();
        if (!特征服务_.初始化() || !存在概念服务_.初始化()
            || !状态服务_.初始化()) return false;
        auto 建立 = [](稳定编码& 节点) {
            if (有效(节点)) return 节点仍存在(节点);
            节点 = 全局基础数据集.新建节点();
            return 有效(节点);
        };
        if (!建立(存在清理中字段) || !建立(存在清理中标记节点)) return false;
        const auto 残留 = 全局基础数据集.查询目标字段(存在清理中标记节点, 存在清理中字段);
        if (!残留.empty()) {
            // 只投影已经读到的门字段快照；不为日志新增业务读取或修复。
            std::string 诊断 = "cleanup-gates=" + std::to_string(残留.size());
            for (std::size_t i = 0; i < (std::min)(残留.size(), std::size_t{8}); ++i)
                诊断 += " E=" + std::to_string(残留[i].所属节点.值)
                    + "/field=" + std::to_string(残留[i].编码.值);
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"存在初始化",
                L"发现残留存在清理门，门字段快照见诊断；保留现场，人工修复后启动。", 诊断.c_str());
        }
        if (结构已初始化())
            return 结构仍存在() && 发表存在结构自键() == 基础结构操作状态::已完成;
        if (!std::ranges::all_of(存在结构自键组, [&](const auto& 项) { return 建立(*项.节点); }))
            return false;
        存在结构已发表 = 发表存在结构自键() == 基础结构操作状态::已完成;
        return 存在结构已发表;
    } catch (...) {
        return false;
    }
}

bool 新_存在类::装配存在集合成员保护字段(稳定编码 字段) noexcept {
    if (!有效(字段) || (有效(存在集合保护字段_) && 存在集合保护字段_ != 字段)) return false;
    存在集合保护字段_ = 字段;
    return true;
}
新主体身份批次结果 新_存在类::解码主体存在身份批次(
    稳定编码 E,std::span<const 基础联合节点读取项> 批次) const {
    using S=新主体身份批次状态;
    if(!结构已初始化() || !有效(存在清理中字段) || !有效(存在清理中标记节点))return {S::未初始化};
    if(!有效(E))return {S::不存在或非本类};
    const auto it=std::find_if(批次.begin(),批次.end(),[&](const auto& x){return x.查询节点==E;});
    if(it==批次.end())return {S::需补快照,{},{},{},{E}};
    if(!it->快照)return {S::不存在或非本类};
    const auto& snap=*it->快照;
    if(snap.结构.节点.编码!=E)return {S::结构不可解码};
    std::vector<基础字段关系> type,concepts,cleanup;
    for(const auto& f:snap.结构.字段组) {
        if(f.字段节点==节点类型字段)type.push_back(f);
        if(f.字段节点==专属存在概念字段)concepts.push_back(f);
        if(f.字段节点==存在清理中字段)cleanup.push_back(f);
    }
    if(!cleanup.empty()) {
        if(cleanup.size()!=1)return {S::结构不可解码};
        const auto mark=std::get_if<稳定编码>(&cleanup.front().内容);
        return {mark && *mark==存在清理中标记节点 ? S::清理中 : S::结构不可解码};
    }
    if(type.empty())return {S::不存在或非本类};
    if(type.size()!=1)return {S::结构不可解码};
    const auto t=std::get_if<稳定编码>(&type.front().内容);
    if(!t || !有效(*t))return {S::结构不可解码};
    if(*t!=存在节点类型)return {S::不存在或非本类};
    if(concepts.size()!=1)return {S::结构不可解码};
    const auto C=std::get_if<稳定编码>(&concepts.front().内容);
    if(!C || !有效(*C) || *C==E)return {S::结构不可解码};
    基础只读预期 p;
    for(const auto n:{E,节点类型字段,专属存在概念字段,存在清理中字段})p.节点组.push_back({n});
    p.字段集合组.push_back({E,节点类型字段,{},std::move(type)});
    p.字段集合组.push_back({E,专属存在概念字段,{},std::move(concepts)});
    p.字段集合组.push_back({E,存在清理中字段,{},std::move(cleanup)});
    return {S::已解码,E,*C,std::move(p),{}};
}

特征存在成员读取结果 新_存在类::读取存在集合成员身份(稳定编码 n) const noexcept {
    using S = 特征概念规则状态;
    try {
        // 只读冻结schema与L1；禁止取E/F/FC业务锁。
        if (!结构已初始化() || !有效(存在清理中字段)) return {S::读取接口未装配, {}, {}};
        if (!有效(n)) return {};
        const auto b = 全局基础数据集.查询节点组完整结构({n});
        if (b.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}, {}};
        if (b.状态 == 基础结构操作状态::节点不存在) return {S::值不存在, {}, {}};
        if (b.状态 != 基础结构操作状态::已完成 || b.节点组.size() != 1)
            return {S::内部不一致, {}, {}};
        if (!b.节点组[0].快照) return {S::值不存在, {}, {}};
        const auto& s = *b.节点组[0].快照;
        unsigned 类型数 = 0, 概念数 = 0;
        稳定编码 当前概念{};
        bool 正式 = false, 有实例特征 = false;
        for (const auto& f : s.结构.字段组) {
            if (f.字段节点 == 存在清理中字段) return {S::内部不一致, {}, {}};
            if (f.字段节点 == 节点类型字段) {
                ++类型数;
                const auto* t = std::get_if<稳定编码>(&f.内容);
                if (!t || !有效(*t)) return {S::内部不一致, {}, {}};
                正式 = *t == 存在节点类型;
            }
            if (f.字段节点 == 专属存在概念字段) {
                ++概念数;
                const auto* c = std::get_if<稳定编码>(&f.内容);
                if (!c || !有效(*c)) return {S::内部不一致, {}, {}};
                当前概念 = *c;
            }
            if (f.字段节点 == 实例特征字段) 有实例特征 = true;
        }
        if (!类型数) return {};
        if (类型数 != 1) return {S::内部不一致, {}, {}};
        if (!正式) return {};
        if (概念数 != 1) return {S::内部不一致, {}, {}};
        auto ec = 存在概念服务_.读取专属存在概念身份保护(当前概念, n, s);
        using ES = 专属存在概念身份读取状态;
        switch (ec.状态) {
        case ES::已完成:
            if (ec.专属概念节点 != 当前概念 || ec.对应存在节点 != n)
                return {S::内部不一致, {}, {}};
            return {S::已完成, n, std::move(ec.身份保护), 当前概念};
        case ES::结构不一致: {
            if (有实例特征) return {S::内部不一致};
            const auto 根 = 存在概念服务_.读取存在根概念保护();
            if (根.状态 == 正式概念读取状态::前提已变化) return {S::前提已变化};
            if (根.状态 == 正式概念读取状态::依赖未就绪) return {S::读取接口未装配};
            if (根.状态 != 正式概念读取状态::已读取 || !根.信息 || 根.信息->节点 != 当前概念)
                return {S::内部不一致};
            return {S::已完成, n, {s}, 当前概念, true};
        }
        case ES::输入拒绝: return {S::入口拒绝, {}, {}};
        case ES::提供者未就绪: return {S::读取接口未装配, {}, {}};
        case ES::节点不存在: return {S::值不存在, {}, {}};
        case ES::前提已变化: return {S::前提已变化, {}, {}};
        case ES::资源失败: return {S::资源失败, {}, {}};
        default: return {S::内部不一致, {}, {}};
        }
    } catch (const std::bad_alloc&) { return {S::资源失败, {}, {}}; }
    catch (...) { return {S::内部不一致, {}, {}}; }
}

bool 新_存在类::是自我单例角色目标(稳定编码 E) const {
    std::lock_guard 锁(新存在互斥);
    const auto [锚点, 字段] = 自我单例角色结构;
    if (!有效(锚点) || !有效(字段) || !是存在节点(E)) return false;
    const auto 引用 = 全局基础数据集.查询字段(锚点, 字段);
    return 引用.size() == 1 && 引用.front().内容 == 基础字段内容{E};
}

基础结构操作状态 新_存在类::准备自我单例角色目标(
    基础节点组追加请求& 请求, 稳定编码 E) const {
    using S = 基础结构操作状态;
    std::lock_guard 锁(新存在互斥);
    if (!是存在节点(E) || !全局基础数据集.查询字段(E, 存在清理中字段).empty())
        return S::入口拒绝;

    std::array<基础自键定义, 自我单例角色自键.size()> 定义{};
    for (std::size_t i = 0; i < 定义.size(); ++i) {
        if (!有效(自我单例角色结构[i])) 自我单例角色结构[i] = 全局基础数据集.新建节点();
        if (!有效(自我单例角色结构[i])) return S::资源失败;
        定义[i] = {自我单例角色自键[i], 自我单例角色结构[i]};
    }
    const auto 已登记 = 发表基础结构自键(全局基础数据集, 定义);
    if (已登记 != S::已完成) return 已登记;

    const auto [锚点, 字段] = 自我单例角色结构;
    const auto 保护 = 全局基础数据集.查询节点组完整结构({锚点});
    if (保护.状态 != S::已完成) return 保护.状态;
    if (保护.节点组.size() != 1 || !保护.节点组.front().快照) return S::内部不一致;
    const auto& 快照 = *保护.节点组.front().快照;
    if (std::ranges::any_of(快照.结构.字段组, [字段](const auto& 项) { return 项.字段节点 == 字段; }))
        return S::入口拒绝;
    请求.预期联合节点组.push_back(快照);
    请求.追加字段组.push_back({锚点, 字段, E});
    return S::已完成;
}

新存在操作状态 新_存在类::准备零特征存在追加(
    基础节点组追加请求& 请求, 基础组内节点引用 组内存在) const {
    using S = 新存在操作状态;
    if (组内存在.索引 >= 请求.新节点组.size() || !结构已初始化()) return S::入口拒绝;
    const auto 根 = 存在概念服务_.读取存在根概念保护();
    if (根.状态 == 正式概念读取状态::前提已变化 || 根.状态 == 正式概念读取状态::依赖未就绪)
        return S::前提已变化;
    if (根.状态 != 正式概念读取状态::已读取 || !根.信息 || !有效(根.信息->节点))
        return S::结构不一致;

    auto& 字段组 = 请求.新节点组[组内存在.索引].字段组;
    字段组.push_back({节点类型字段, 存在节点类型});
    字段组.push_back({专属存在概念字段, 根.信息->节点});
    请求.容许新增入向预期组.insert(请求.容许新增入向预期组.end(),
        根.完整保护组.begin(), 根.完整保护组.end());
    return S::已完成;
}

基础结构操作状态 新_存在类::核验持久状态来源存在(const 基础持久视图& 视图, 稳定编码 E) noexcept {
    using S = 基础结构操作状态;
    try {
        const auto 键组 = 读取恢复服务存在结构(视图);
        const auto 概念 = 读取恢复存在概念结构(视图);
        if (键组.状态 == S::资源失败 || 概念.状态 == S::资源失败) return S::资源失败;
        if (键组.状态 != S::已完成 || 概念.状态 != S::已完成) return S::内部不一致;
        const auto 键 = [&](const auto* 位置) { return 查找恢复存在结构键(键组, 位置); };
        const auto& 数据 = 视图.结构();
        const auto 类型组 = 数据.查询字段(E, 键(&节点类型字段));
        const auto 所属组 = 数据.查询字段(E, 键(&专属存在概念字段));
        if (类型组.size() != 1 || 类型组.front().内容 != 基础字段内容{键(&存在节点类型)}
            || 所属组.size() != 1 || !数据.查询字段(E, 键(&存在清理中字段)).empty())
            return S::内部不一致;
        const auto* EC = std::get_if<稳定编码>(&所属组.front().内容);
        return EC && 有效(*EC) && *EC != 概念.存在语义根 && 数据.查询节点(*EC)
            ? S::已完成 : S::内部不一致;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::内部不一致; }
}

基础持久状态 新_存在类::准备开窗存在(const 基础持久视图& 视图,
    基础节点组追加请求& 请求, const std::array<基础组内节点引用, 3>& 存在,
    const std::array<基础组内节点引用, 2>& 专属) const {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
    if (!会话) return S::入口拒绝;
    std::lock_guard 锁(新存在互斥);
    if (会话->读取().get() != &视图) return S::前提已变化;
    if (存在恢复所有者 != this) return S::入口拒绝;
    const auto 可写 = [&](auto 槽) {
        return 槽.索引 < 请求.新节点组.size() && 请求.新节点组[槽.索引].字段组.empty();
    };
    if (!std::ranges::all_of(存在, 可写) || 存在[0].索引 == 存在[1].索引
        || 存在[0].索引 == 存在[2].索引 || 存在[1].索引 == 存在[2].索引
        || 专属[0].索引 == 专属[1].索引) return S::入口拒绝;
    for (const auto 槽 : 专属) {
        if (槽.索引 >= 请求.新节点组.size() || std::ranges::any_of(存在,
            [&](auto E) { return E.索引 == 槽.索引; })) return S::入口拒绝;
    }

    const auto 键组 = 读取恢复服务存在结构(视图);
    const auto 概念 = 读取恢复存在概念结构(视图);
    if (键组.状态 == B::资源失败 || 概念.状态 == B::资源失败) return S::资源失败;
    if (键组.状态 != B::已完成 || 概念.状态 != B::已完成) return S::结构冲突;
    const auto 类型键 = 查找恢复存在结构键(键组, &节点类型字段);
    const auto 类型 = 查找恢复存在结构键(键组, &存在节点类型);
    const auto 专属键 = 查找恢复存在结构键(键组, &专属存在概念字段);
    auto 根组 = 视图.结构().查询节点组完整结构({概念.存在语义根});
    if (根组.状态 == B::资源失败) return S::资源失败;
    if (根组.状态 != B::已完成 || 根组.节点组.size() != 1 || !根组.节点组.front().快照)
        return S::结构冲突;
    if (会话->读取().get() != &视图) return S::前提已变化;

    for (std::size_t i = 0; i < 专属.size(); ++i)
        请求.新节点组[存在[i].索引].字段组 = {{类型键, 类型}, {专属键, 专属[i]}};
    请求.新节点组[存在[2].索引].字段组 = {{类型键, 类型}, {专属键, 概念.存在语义根}};
    请求.容许新增入向预期组.push_back(std::move(*根组.节点组.front().快照));
    for (const auto 节点 : {类型键, 类型, 专属键}) 请求.只读预期.节点组.push_back({节点});
    return S::已读取;
}

基础持久状态 新_存在类::准备任务治理场景存在(const 基础持久视图& 视图,
    基础节点组追加请求& 请求, 基础组内节点引用 场景, 基础组内节点引用 专属) const noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    std::shared_ptr<基础持久运行包> 会话;
    const auto 视图已变 = [&] { return 会话 && 会话->读取().get() != &视图; };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return S::入口拒绝;
        std::lock_guard 锁(新存在互斥);
        if (视图已变()) return S::前提已变化;
        if (存在恢复所有者 != this || 场景.索引 == 专属.索引
            || 场景.索引 >= 请求.新节点组.size() || 专属.索引 >= 请求.新节点组.size())
            return S::入口拒绝;
        auto& 候选 = 请求.新节点组[场景.索引];
        if (!候选.字段组.empty() || 候选.自键标记 || 候选.待解析U64字段) return S::入口拒绝;

        const auto 键组 = 读取恢复服务存在结构(视图);
        if (视图已变()) return S::前提已变化;
        if (键组.状态 == B::资源失败) return S::资源失败;
        if (键组.状态 != B::已完成) return S::结构冲突;
        const auto 已核同 = [&](const 稳定编码* 键) {
            return 有效(*键) && 查找恢复存在结构键(键组, 键) == *键;
        };
        if (!已核同(&节点类型字段) || !已核同(&存在节点类型) || !已核同(&专属存在概念字段))
            return S::结构冲突;

        候选.字段组 = {{节点类型字段, 存在节点类型}, {专属存在概念字段, 专属}};
        for (const auto 节点 : {节点类型字段, 存在节点类型, 专属存在概念字段})
            请求.只读预期.节点组.push_back({节点});
        return 视图已变() ? S::前提已变化 : S::已读取;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return 视图已变() ? S::前提已变化 : S::结构冲突; }
}

新存在建立结果 新_存在类::初始化存在节点(
    稳定编码 存在节点,
    const 新存在建立请求& 请求,
    bool 允许空特征,
    const std::optional<新状态强时间>& 初始状态时间) noexcept {
    新存在建立结果 结果;
    try {
        std::lock_guard 锁(新存在互斥);
        if (!结构仍存在() || !节点仍存在(存在节点)
            || 是存在节点(存在节点)) return 结果;
        if (请求.父存在节点 && !是存在节点(*请求.父存在节点)) {
            结果.状态 = 新存在操作状态::父存在不合法;
            return 结果;
        }
        if (!允许空特征 && 请求.初始特征组.empty()) {
            结果.状态 = 新存在操作状态::初始特征不足;
            return 结果;
        }
        if (!请求.初始特征组.empty()
            && (!初始状态时间 || !实例强时间有效(*初始状态时间))) {
            结果.状态 = 新存在操作状态::状态时间不合法;
            return 结果;
        }
        for (const auto& 初始 : 请求.初始特征组) {
            const auto protection = 特征服务_.准备特征初值保护(初始.特征概念节点, 初始.初始值);
            if (protection != 新特征写入状态::已完成) {
                结果.状态 = protection == 新特征写入状态::前提已变化
                    ? 新存在操作状态::前提已变化 : protection == 新特征写入状态::资源失败
                        ? 新存在操作状态::资源失败 : 新存在操作状态::特征概念不合法;
                return 结果;
            }
        }
        std::vector<稳定编码> 已写字段;
        std::vector<稳定编码> 已写关系;
        std::vector<std::pair<稳定编码, 稳定编码>> 已建特征;
        std::vector<稳定编码> 已建状态;
        std::optional<稳定编码> 专属概念;

        const auto 回滚 = [&]() noexcept {
            for (auto 位置 = 已建状态.rbegin(); 位置 != 已建状态.rend(); ++位置) {
                (void)状态服务_.删除状态(*位置);
            }
            if (专属概念) {
                (void)存在概念服务_.撤销未绑定专属存在概念(
                    *专属概念, 存在节点);
            }
            for (auto 位置 = 已建特征.rbegin(); 位置 != 已建特征.rend(); ++位置) {
                (void)全局基础数据集.删除字段(位置->second);
                (void)特征服务_.删除特征(位置->first);
            }
            for (auto 位置 = 已写字段.rbegin(); 位置 != 已写字段.rend(); ++位置) {
                (void)全局基础数据集.删除字段(*位置);
            }
            for (auto 位置 = 已写关系.rbegin(); 位置 != 已写关系.rend(); ++位置) {
                (void)全局基础数据集.删除关系(*位置);
            }
        };

        const auto 类型关系 = 全局基础数据集.添加字段节点(
            存在节点, 节点类型字段, 存在节点类型);
        if (!有效(类型关系)) {
            回滚();
            结果.状态 = 新存在操作状态::资源失败;
            return 结果;
        }
        已写字段.push_back(类型关系);
        if (请求.父存在节点) {
            const auto 父子关系 = 全局基础数据集.添加关系(
                *请求.父存在节点, 存在节点,
                基础外部关系类型::父子, 存在组成子存在关系角色);
            if (!有效(父子关系)) {
                回滚();
                结果.状态 = 新存在操作状态::资源失败;
                return 结果;
            }
            已写关系.push_back(父子关系);
        }

        std::vector<稳定编码> 具体特征概念组;
        for (const auto& 初始特征 : 请求.初始特征组) {
            const auto 创建 = 特征服务_.建立特征强类型(
                初始特征.特征概念节点, 初始特征.初始值);
            const auto 特征节点 = 创建.特征节点.value_or(稳定编码{});
            if (!有效(特征节点)) {
                回滚();
                结果.状态 = 创建.状态 == 新特征写入状态::前提已变化
                    ? 新存在操作状态::前提已变化 : 新存在操作状态::特征概念不合法;
                return 结果;
            }
            const auto 持有字段 = 全局基础数据集.添加字段节点(
                存在节点, 实例特征字段, 特征节点);
            if (!有效(持有字段)) {
                (void)特征服务_.删除特征(特征节点);
                回滚();
                结果.状态 = 新存在操作状态::资源失败;
                return 结果;
            }
            已建特征.push_back({特征节点, 持有字段});
            const auto 写入结果 = 特征服务_.添加特征值(
                特征节点, 初始特征.初始值);
            const auto 特征信息 = 特征服务_.获取特征(特征节点);
            if (!特征写入成功(写入结果) || !特征信息) {
                回滚();
                结果.状态 = 新存在操作状态::资源失败;
                return 结果;
            }
            const auto 状态结果 = 状态服务_.建立状态(
                存在节点, 特征节点, *初始状态时间);
            if (状态结果.状态 != 新状态操作状态::已完成
                || !状态结果.状态节点) {
                回滚();
                结果.状态 = 新存在操作状态::资源失败;
                return 结果;
            }
            已建状态.push_back(*状态结果.状态节点);
            具体特征概念组.push_back(特征信息->特征概念节点);
        }

        const auto 概念结果 = 存在概念服务_.建立专属存在概念(
            存在节点, 具体特征概念组);
        if (概念结果.状态 != 存在概念操作状态::已建立
            || !概念结果.概念节点) {
            回滚();
            结果.状态 = 概念结果.状态
                    == 存在概念操作状态::特征概念不一致
                ? 新存在操作状态::特征类型重复
                : 新存在操作状态::专属概念失败;
            return 结果;
        }
        专属概念 = *概念结果.概念节点;
        const auto 概念字段 = 全局基础数据集.添加字段节点(
            存在节点, 专属存在概念字段, *专属概念);
        if (!有效(概念字段)) {
            回滚();
            结果.状态 = 新存在操作状态::资源失败;
            return 结果;
        }
        已写字段.push_back(概念字段);
        专属概念.reset();

        结果.状态 = 新存在操作状态::已完成;
        结果.存在节点 = 存在节点;
        结果.专属存在概念节点 = *概念结果.概念节点;
        结果.初始状态节点组 = std::move(已建状态);
        return 结果;
    } catch (...) {
        结果.状态 = 新存在操作状态::资源失败;
        return 结果;
    }
}

std::optional<新存在信息> 新_存在类::获取存在(
    稳定编码 存在节点) const noexcept {
    try {
        std::lock_guard 锁(新存在互斥);
        if (!是存在节点(存在节点)) return std::nullopt;
        const auto 父存在关系 = 查询父存在关系(存在节点);
        const auto 专属概念 = 读取唯一节点字段(
            存在节点, 专属存在概念字段);
        if (父存在关系.size() > 1 || !专属概念
            || !存在概念服务_.是专属存在概念节点(*专属概念)) {
            return std::nullopt;
        }
        const auto 概念信息 = 存在概念服务_.获取存在概念(*专属概念);
        if (!概念信息 || !概念信息->对应存在节点
            || *概念信息->对应存在节点 != 存在节点) {
            return std::nullopt;
        }

        新存在信息 结果;
        结果.节点 = 存在节点;
        if (!父存在关系.empty()) {
            if (!是存在节点(父存在关系.front().源节点)) return std::nullopt;
            结果.父存在节点 = 父存在关系.front().源节点;
        }
        结果.专属存在概念节点 = *专属概念;
        for (const auto& 字段 : 全局基础数据集.查询字段(
            存在节点, 实例特征字段)) {
            const auto* 特征节点 = std::get_if<稳定编码>(&字段.内容);
            if (!特征节点) {
                return std::nullopt;
            }
            const auto 特征信息 = 特征服务_.获取特征(*特征节点);
            if (!特征信息 || 特征信息->上级特征节点) return std::nullopt;
            结果.特征节点组.push_back(*特征节点);
        }
        排序去重(结果.特征节点组);
        结果.子存在节点组 = 查询直接子存在(存在节点);
        return 结果;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"新_存在类::获取存在",
            L"存在内容读取异常，未形成业务结果。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"新_存在类::获取存在",
            L"存在内容读取未知异常，未形成业务结果。");
    }
}

namespace {
// 唯一算法结论投影为旧匹配结果：冲突为不符合项，其余未证明项并入缺少项。
新存在概念匹配结果 投影存在概念匹配(const 存在概念信息比较结果& r) {
    新存在概念匹配结果 匹配;
    匹配.不符合特征类型组 = r.冲突特征类型组;
    for (const auto* 组 : {&r.缺少特征类型组, &r.材料不足特征类型组,
        &r.比较未支持特征类型组, &r.递归未能判定特征类型组})
        匹配.缺少特征类型组.insert(匹配.缺少特征类型组.end(), 组->begin(), 组->end());
    std::sort(匹配.缺少特征类型组.begin(), 匹配.缺少特征类型组.end());
    匹配.缺少特征类型组.erase(std::unique(匹配.缺少特征类型组.begin(), 匹配.缺少特征类型组.end()),
        匹配.缺少特征类型组.end());
    匹配.状态 = r.归属 == 特征成员概念归属::属于 ? 新存在概念匹配状态::匹配
        : r.归属 == 特征成员概念归属::不属于 ? 新存在概念匹配状态::不符合 : 新存在概念匹配状态::材料不足;
    return 匹配;
}
}


新存在概念匹配结果 新_存在类::匹配存在概念(稳定编码 存在节点, 稳定编码 概念节点) const noexcept {
    return 采集存在概念匹配材料(存在节点, 概念节点).匹配;
}

新存在概念匹配结果 新_存在类::比较存在概念匹配材料(
    const 新存在概念匹配材料& 材料) const noexcept {
    try {
        return 比较存在匹配快照(特征服务_, 材料, nullptr);
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"比较存在概念匹配材料", L"捕获材料比较异常。", 异常.what());
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"比较存在概念匹配材料", L"捕获材料比较未知异常。"); }
}

// CONCEPT-INFO-MEMBERSHIP：材料照旧采集；匹配结论改由唯一归属算法给出（实例关系或定义匹配）。
新存在概念匹配采集结果 新_存在类::采集存在概念匹配材料(
    稳定编码 存在节点, 稳定编码 概念节点) const noexcept {
    auto 结果 = 采集存在概念匹配材料内部(存在节点, 概念节点, false);
    if (结果.采集期间材料变化 || !结果.材料) return 结果;
    const auto r = 比较存在与概念信息(存在节点, 概念节点);
    if (r.状态 == 特征概念规则状态::资源失败)
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"采集存在概念匹配材料",
            L"存在归属判定资源不足，未形成匹配结论。");
    if (r.状态 == 特征概念规则状态::前提已变化) {
        结果.匹配 = {};
        结果.采集期间材料变化 = true;
        return 结果;
    }
    if (r.状态 != 特征概念规则状态::已完成)
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"采集存在概念匹配材料",
            L"材料已采集但归属判定入口不成立。");
    结果.匹配 = 投影存在概念匹配(r);
    结果.尚缺固定比较依据特征组 = r.比较未支持特征类型组;
    结果.尚缺固定比较依据特征组.insert(结果.尚缺固定比较依据特征组.end(),
        r.递归未能判定特征类型组.begin(), r.递归未能判定特征类型组.end());
    std::sort(结果.尚缺固定比较依据特征组.begin(), 结果.尚缺固定比较依据特征组.end());
    结果.尚缺固定比较依据特征组.erase(std::unique(结果.尚缺固定比较依据特征组.begin(),
        结果.尚缺固定比较依据特征组.end()), 结果.尚缺固定比较依据特征组.end());
    return 结果;
}

namespace {
// 采集期间所读专属概念、目标概念、特征定义或特征被并发删除：本地控制信号，落到“采集期间材料变化”。
struct 采集材料变化 final {};
}

新存在概念匹配采集结果 新_存在类::采集存在概念匹配材料内部(
    稳定编码 存在节点, 稳定编码 概念节点, bool 计算匹配) const noexcept {
    try {
        // 每一遍只取得参与计算的投影，不调用会隐含live归属判定的完整getter。
        const auto 采集 = [&]() -> std::optional<新存在概念匹配材料> {
            const auto 存在 = 读取匹配存在结构投影(存在节点);
            if (!存在) return {};
            const auto 专属 = 存在概念服务_.获取存在概念(存在->专属存在概念节点);
            if (!专属) throw 采集材料变化{};
            if (专属->种类 != 存在概念种类::专属 || 专属->对应存在节点 != 存在节点)
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"采集存在概念匹配材料", L"专属概念未绑定当前存在。");
            const auto 目标 = 概念节点 == 存在->专属存在概念节点
                ? 专属 : 存在概念服务_.获取存在概念(概念节点);
            if (!目标) throw 采集材料变化{};
            新存在概念匹配材料 材料{存在节点, 存在->专属存在概念节点, 概念节点, {}, {}};
            for (const auto& 必需 : 目标->特征组) {
                auto 定义 = 特征服务_.捕获特征匹配定义(必需.具体特征概念);
                if (!定义) throw 采集材料变化{};
                if (定义->特征类型根 != 必需.特征类型概念)
                    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"采集存在概念匹配材料", L"目标特征定义类型根不一致。");
                材料.必需特征组.push_back({必需, std::move(*定义)});
            }
            std::sort(材料.必需特征组.begin(), 材料.必需特征组.end(),
                [](const auto& 左, const auto& 右) { return 左.来源.特征类型概念 < 右.来源.特征类型概念; });
            for (const auto F : 存在->顶层特征节点组) {
                auto 实际 = 特征服务_.捕获特征匹配实例(F);
                if (!实际) throw 采集材料变化{};
                if (实际->上级特征节点)
                    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"采集存在概念匹配材料", L"存在持有的顶层特征带上级特征。");
                材料.实际特征组.push_back(std::move(*实际));
            }
            return 材料;
        };
        新存在概念匹配采集结果 结果;
        try {
            结果.材料 = 采集();
            if (!结果.材料) {
                结果.匹配.状态 = 新存在概念匹配状态::不符合;
                return 结果;
            }
            if (计算匹配)
                结果.匹配 = 比较存在匹配快照(特征服务_, *结果.材料, &结果.尚缺固定比较依据特征组);
            const auto 复核 = 采集();
            if (!复核 || *复核 != *结果.材料) {
                结果.匹配 = {};
                结果.尚缺固定比较依据特征组.clear();
                结果.采集期间材料变化 = true;
            }
        } catch (const 采集材料变化&) {
            结果.匹配 = {};
            结果.尚缺固定比较依据特征组.clear();
            结果.采集期间材料变化 = true;
        }
        return 结果;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"采集存在概念匹配材料", L"匹配采集异常。", 异常.what());
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"采集存在概念匹配材料", L"匹配采集未知异常。"); }
}

bool 新_存在类::是存在节点(稳定编码 节点) const noexcept {
    try {
        std::lock_guard 锁(新存在互斥);
        if (!结构仍存在() || !节点仍存在(节点)) return false;
        const auto 类型 = 读取唯一节点字段(节点, 节点类型字段);
        return 类型 && *类型 == 存在节点类型;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"新_存在类::是存在节点",
            L"存在身份读取发生C++异常，未形成业务结果。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"新_存在类::是存在节点",
            L"存在身份读取发生未知C++异常，未形成业务结果。");
    }
}

bool 新_存在类::是存在概念节点(稳定编码 概念节点) const noexcept {
    return 存在概念服务_.是存在概念节点(概念节点);
}

bool 新_存在类::存在概念包含(
    稳定编码 上位概念, 稳定编码 下位概念) const noexcept {
    try {
        std::lock_guard 锁(新存在互斥);
        if (!存在概念服务_.是存在概念节点(上位概念)
            || !存在概念服务_.是存在概念节点(下位概念)) {
            return false;
        }
        std::vector<稳定编码> 待访问{下位概念};
        std::set<std::uint64_t> 已访问;
        while (!待访问.empty()) {
            const auto 当前 = 待访问.back();
            待访问.pop_back();
            if (当前 == 上位概念) return true;
            if (!已访问.insert(当前.值).second) continue;
            const auto 上位组 = 存在概念服务_.查询上位存在概念(当前);
            待访问.insert(待访问.end(), 上位组.begin(), 上位组.end());
        }
        return false;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"新_存在类::存在概念包含",
            L"概念包含读取发生C++异常，未形成业务结果。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"新_存在类::存在概念包含",
            L"概念包含读取发生未知C++异常，未形成业务结果。");
    }
}

// CONCEPT-INFO-MEMBERSHIP：集合成员判定返回唯一算法的状态与归属三态。
特征成员概念归属结果 新_存在类::判定存在集合成员概念(
    稳定编码 存在节点, 稳定编码 概念节点) const noexcept {
    const auto r = 比较存在与概念信息(存在节点, 概念节点);
    return {r.状态, r.归属};
}

// 存在概念信息比较：实现自然语言“是”在“存在 是 存在概念”中的意义。
// 两条归属路径：实例关系（已是C的实例）或定义匹配（满足并覆盖C的全部要求）；
// 专属概念只按身份。缺少、材料不足、比较未支持、递归未能判定都只是未能证明，只有冲突是否定依据。
存在概念信息比较结果 新_存在类::比较存在与概念信息(
    稳定编码 存在节点, 稳定编码 概念节点, bool 需要依据保护) const noexcept {
    try {
        std::lock_guard 锁(新存在互斥);
        std::set<稳定编码> 依据节点;
        std::vector<基础联合节点快照> 定义保护;
        auto r = 比较存在与概念信息内部(存在节点, 概念节点,
            需要依据保护 ? &依据节点 : nullptr, 需要依据保护 ? &定义保护 : nullptr);
        if (需要依据保护 && r.状态 == 特征概念规则状态::已完成) {
            const auto 查询 = 全局基础数据集.查询节点组完整结构({依据节点.begin(), 依据节点.end()});
            if (查询.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
            bool 变化 = 查询.状态 != 基础结构操作状态::已完成 || 查询.节点组.size() != 依据节点.size();
            if (!变化)
                for (const auto& 项 : 查询.节点组) {
                    if (!项.快照) { 变化 = true; break; }
                    r.依据保护.push_back(*项.快照);
                }
            if (变化) {
                存在概念信息比较结果 已变化;
                已变化.状态 = 特征概念规则状态::前提已变化;
                return 已变化;
            }
            r.依据保护.insert(r.依据保护.end(), 定义保护.begin(), 定义保护.end());
        }
        return r;
    } catch (const std::bad_alloc&) {
        存在概念信息比较结果 r;
        r.状态 = 特征概念规则状态::资源失败;
        return r;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"新_存在类::比较存在与概念信息",
            L"存在概念信息比较发生工程错误，未形成业务结论。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"新_存在类::比较存在与概念信息",
            L"存在概念信息比较发生未知工程错误，未形成业务结论。");
    }
}

存在概念信息比较结果 新_存在类::比较存在与概念信息内部(
    稳定编码 存在节点, 稳定编码 概念节点, std::set<稳定编码>* 读,
    std::vector<基础联合节点快照>* 定义保护) const {
    using 规则 = 特征概念规则状态;
    using 归属 = 特征成员概念归属;
    存在概念信息比较结果 r;
    if (!是存在节点(存在节点)) return r;
    if (!存在概念服务_.是存在概念节点(概念节点)) {
        using S = 待完善存在概念状态;
        auto 待完善 = 存在概念服务_.读取待完善存在概念(概念节点);
        if (待完善.状态 == S::资源失败) r.状态 = 规则::资源失败;
        if (待完善.状态 == S::前提已变化) r.状态 = 规则::前提已变化;
        if (待完善.状态 == S::结构不一致)
            throw std::logic_error("pending existence concept identity inconsistent");
        if (待完善.状态 != S::已读取) return r;
        r.状态 = 规则::已完成;
        if (读) 读->insert(存在节点);
        if (定义保护)
            定义保护->insert(定义保护->end(), 待完善.完整保护组.begin(), 待完善.完整保护组.end());
        return r;
    }
    r.状态 = 规则::已完成;
    if (读) { 读->insert(存在节点); 读->insert(概念节点); }

    // 第2步 实例关系：E的专属概念沿上位链到达C。零特征存在没有专属概念，由定义匹配判定。
    const auto 专属 = 查询专属存在概念(存在节点);
    if (专属) {
        std::vector<稳定编码> 待访问{*专属};
        std::set<稳定编码> 已访问;
        while (!待访问.empty()) {
            const auto 当前 = 待访问.back();
            待访问.pop_back();
            if (!已访问.insert(当前).second) continue;
            if (读) 读->insert(当前);
            if (当前 == 概念节点) {
                r.归属 = 归属::属于;
                r.路径 = 存在概念归属路径::实例关系;
                return r;
            }
            const auto 上位组 = 存在概念服务_.查询上位存在概念(当前);
            待访问.insert(待访问.end(), 上位组.begin(), 上位组.end());
        }
    }
    const auto 目标 = 存在概念服务_.获取存在概念(概念节点);
    if (!目标) {
        // 目标概念在判定期间被并发删除。
        r.状态 = 规则::前提已变化;
        r.归属 = 归属::未知;
        return r;
    }
    // 第3步 身份：另一存在的专属概念只按身份判定。
    if (目标->种类 == 存在概念种类::专属) {
        r.归属 = 归属::不属于;
        r.路径 = 存在概念归属路径::身份;
        return r;
    }
    r.路径 = 存在概念归属路径::定义匹配;
    // 第4步 嵌套防护：防止存在引用循环导致无限递归。
    正式嵌套判定防护 防护(存在节点, 概念节点);
    if (!防护.允许()) {
        r.归属 = 归属::未知;
        r.递归受限 = true;
        return r;
    }
    if (定义保护) {
        const auto 定义 = 存在概念服务_.读取普通存在概念定义保护(概念节点);
        if (定义.状态 == 正式概念读取状态::前提已变化) {
            r.状态 = 规则::前提已变化;
            r.归属 = 归属::未知;
            return r;
        }
        if (定义.状态 == 正式概念读取状态::已读取)
            定义保护->insert(定义保护->end(), 定义.完整保护组.begin(), 定义.完整保护组.end());
    }
    // 第6步 子存在约束：现行概念定义类型没有已知子存在概念组；定义类型增加该组时须在此读取，
    // 遇到即置 r.子存在约束未支持 = true（结论最高为未知）。
    // 第5步 取材料。
    std::vector<新存在概念必需特征快照> 必需;
    std::vector<新特征匹配实例快照> 实际;
    if (专属) {
        auto 采集 = 采集存在概念匹配材料内部(存在节点, 概念节点, false);
        if (采集.采集期间材料变化) {
            r.状态 = 规则::前提已变化;
            r.归属 = 归属::未知;
            return r;
        }
        if (!采集.材料) throw std::logic_error("存在概念匹配材料采集未完成");
        必需 = 采集.材料->必需特征组;
        实际 = 采集.材料->实际特征组;
        r.采集 = std::move(采集);
    } else {
        for (const auto& 项 : 目标->特征组) {
            auto 定义 = 特征服务_.捕获特征匹配定义(项.具体特征概念);
            if (!定义) {
                // 目标特征定义在判定期间被并发删除。
                r.状态 = 规则::前提已变化;
                r.归属 = 归属::未知;
                return r;
            }
            if (定义->特征类型根 != 项.特征类型概念)
                throw std::logic_error("目标特征定义类型根不一致");
            必需.push_back({项, std::move(*定义)});
        }
    }
    const auto 加缺口 = [&](稳定编码 FT, 稳定编码 K, 存在概念认知缺口种类 种类) {
        r.认知缺口组.push_back({存在节点, 概念节点, FT, K, {}, 种类});
    };
    const auto 并入递归缺口 = [&](const 存在概念信息比较结果& 子, 稳定编码 FT) {
        r.递归受限 = r.递归受限 || 子.递归受限;
        r.子存在约束未支持 = r.子存在约束未支持 || 子.子存在约束未支持;
        for (auto 缺口 : 子.认知缺口组) {
            缺口.引用路径.insert(缺口.引用路径.begin(), FT);
            r.认知缺口组.push_back(std::move(缺口));
        }
    };
    // 递归判定被引用存在；前提已变化或资源失败时整次判定按该状态返回。
    const auto 递归 = [&](稳定编码 X, 稳定编码 K概念) -> std::optional<存在概念信息比较结果> {
        auto 子 = 比较存在与概念信息内部(X, K概念, 读, 定义保护);
        if (子.状态 == 规则::前提已变化 || 子.状态 == 规则::资源失败) {
            r.状态 = 子.状态;
            r.归属 = 归属::未知;
            return std::nullopt;
        }
        if (子.状态 != 规则::已完成) throw std::logic_error("存在引用值不是合法存在或目标不是存在概念");
        return 子;
    };
    // 第7步 逐项比较特征约束。
    for (const auto& 项 : 必需) {
        const auto FT = 项.来源.特征类型概念;
        const auto K = 项.来源.具体特征概念;
        const auto 位置 = std::find_if(实际.begin(), 实际.end(),
            [&](const auto& x) { return x.定义.特征类型根 == FT; });
        if (位置 == 实际.end()) {
            r.缺少特征类型组.push_back(FT);
            加缺口(FT, K, 存在概念认知缺口种类::缺少特征类型);
            continue;
        }
        const auto& 实 = *位置;
        if (读) { 读->insert(实.特征节点); 读->insert(K); }
        if (!实.当前值 && !实.实例区间值) {
            r.材料不足特征类型组.push_back(FT);
            加缺口(FT, K, 存在概念认知缺口种类::材料不足);
            continue;
        }
        if (std::holds_alternative<特征概念全材料值域>(项.定义.值域)) continue; // 该类型任意值
        if (const auto* 域 = std::get_if<特征概念存在引用值域>(&项.定义.值域)) {
            const auto* X = 实.当前值 ? std::get_if<稳定编码>(&*实.当前值) : nullptr;
            if (!X || 实.定义.材料类型 != 特征概念材料物理类型::存在节点引用) {
                r.比较未支持特征类型组.push_back(FT);
                continue;
            }
            const auto 子 = 递归(*X, 域->存在概念节点);
            if (!子) return r;
            if (子->归属 == 归属::不属于) r.冲突特征类型组.push_back(FT);
            else if (子->归属 == 归属::未知) { r.递归未能判定特征类型组.push_back(FT); 并入递归缺口(*子, FT); }
            continue;
        }
        if (const auto* 域 = std::get_if<特征概念存在集合值域>(&项.定义.值域)) {
            if (!实.当前值) { r.材料不足特征类型组.push_back(FT); 加缺口(FT, K, 存在概念认知缺口种类::材料不足); continue; }
            const auto* 数组 = 实.当前完整材料
                ? std::get_if<std::vector<std::uint64_t>>(&实.当前完整材料->材料) : nullptr;
            if (!数组 || 实.定义.比较规则 != 特征概念比较规则::存在集合身份判等) {
                r.比较未支持特征类型组.push_back(FT);
                continue;
            }
            std::vector<稳定编码> 成员;
            for (const auto 编码 : *数组) 成员.push_back(稳定编码{编码});
            std::sort(成员.begin(), 成员.end());
            成员.erase(std::unique(成员.begin(), 成员.end()), 成员.end());
            bool 冲突 = !std::includes(成员.begin(), 成员.end(),
                域->必含存在节点组.begin(), 域->必含存在节点组.end())
                || (域->至少一个存在 && 成员.empty());
            bool 未知 = false;
            std::vector<存在概念信息比较结果> 未知成员;
            for (const auto C2 : 域->含概念成员组) {
                bool 有属于 = false, 有未知 = false;
                std::vector<存在概念信息比较结果> 本组未知;
                for (const auto m : 成员) {
                    auto 子 = 递归(m, C2);
                    if (!子) return r;
                    if (子->归属 == 归属::属于) { 有属于 = true; break; }
                    if (子->归属 == 归属::未知) { 有未知 = true; 本组未知.push_back(std::move(*子)); }
                }
                if (有属于) continue;
                if (有未知) { 未知 = true; for (auto& x : 本组未知) 未知成员.push_back(std::move(x)); }
                else 冲突 = true;
            }
            for (const auto D : 域->全部属于概念组) {
                bool 有不属于 = false;
                std::vector<存在概念信息比较结果> 本组未知;
                for (const auto m : 成员) {
                    auto 子 = 递归(m, D);
                    if (!子) return r;
                    if (子->归属 == 归属::不属于) { 有不属于 = true; break; }
                    if (子->归属 == 归属::未知) 本组未知.push_back(std::move(*子));
                }
                if (有不属于) 冲突 = true;
                else if (!本组未知.empty()) { 未知 = true; for (auto& x : 本组未知) 未知成员.push_back(std::move(x)); }
            }
            if (冲突) r.冲突特征类型组.push_back(FT);
            else if (未知) {
                r.递归未能判定特征类型组.push_back(FT);
                for (const auto& x : 未知成员) 并入递归缺口(x, FT);
            }
            continue;
        }
        const auto 比较 = 特征服务_.比较捕获特征值域(实, 项.定义);
        if (比较.状态 == 新特征比较状态::值不存在) {
            r.材料不足特征类型组.push_back(FT);
            加缺口(FT, K, 存在概念认知缺口种类::材料不足);
            continue;
        }
        if (比较.状态 == 新特征比较状态::规则不支持 || 比较.状态 == 新特征比较状态::单位不相容
            || 比较.状态 == 新特征比较状态::材料类型不相容 || 比较.状态 == 新特征比较状态::概念不相容) {
            r.比较未支持特征类型组.push_back(FT);
            continue;
        }
        if (比较.状态 != 新特征比较状态::已完成 || !比较.关系编码)
            throw std::logic_error("固定材料比较未完成");
        const auto 关系 = static_cast<特征概念值域关系>(*比较.关系编码);
        if (关系 == 特征概念值域关系::相等 || 关系 == 特征概念值域关系::右包含左) continue;
        if (关系 != 特征概念值域关系::左包含右 && 关系 != 特征概念值域关系::相交
            && 关系 != 特征概念值域关系::分离)
            throw std::logic_error("固定材料比较返回非法关系");
        if (实.当前值 || 关系 == 特征概念值域关系::分离) r.冲突特征类型组.push_back(FT);
        else {
            r.材料不足特征类型组.push_back(FT);
            加缺口(FT, K, 存在概念认知缺口种类::材料不足);
        }
    }
    // 第8步 合取。
    for (auto* 组 : {&r.冲突特征类型组, &r.缺少特征类型组, &r.材料不足特征类型组,
        &r.比较未支持特征类型组, &r.递归未能判定特征类型组}) {
        std::sort(组->begin(), 组->end());
        组->erase(std::unique(组->begin(), 组->end()), 组->end());
    }
    const bool 有未证明 = !r.缺少特征类型组.empty() || !r.材料不足特征类型组.empty()
        || !r.比较未支持特征类型组.empty() || !r.递归未能判定特征类型组.empty()
        || r.递归受限 || r.子存在约束未支持;
    r.归属 = !r.冲突特征类型组.empty() ? 归属::不属于 : 有未证明 ? 归属::未知 : 归属::属于;
    if (r.采集) r.采集->匹配 = 投影存在概念匹配(r); // 采集材料随结果携带，匹配与本算法同口径
    return r;
}

新存在概念匹配状态 新_存在类::判定存在概念匹配状态(
    稳定编码 存在节点, 稳定编码 概念节点) const noexcept {
    const auto r = 比较存在与概念信息(存在节点, 概念节点);
    if (r.状态 == 特征概念规则状态::资源失败)
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"新_存在类::判定存在概念匹配状态",
            L"存在归属判定资源不足，不能以匹配状态冒充业务结论。");
    if (r.状态 == 特征概念规则状态::入口拒绝) return 新存在概念匹配状态::不符合;
    if (r.状态 != 特征概念规则状态::已完成) return 新存在概念匹配状态::材料不足;
    return r.归属 == 特征成员概念归属::属于 ? 新存在概念匹配状态::匹配
        : r.归属 == 特征成员概念归属::不属于 ? 新存在概念匹配状态::不符合
        : 新存在概念匹配状态::材料不足;
}

// 只表示“已证明属于”；假值不得用于证明不属于、分离或冲突（CONCEPT-INFO-MEMBERSHIP §4.1）。
bool 新_存在类::存在节点属于概念(
    稳定编码 存在节点, 稳定编码 概念节点) const noexcept {
    const auto r = 比较存在与概念信息(存在节点, 概念节点);
    if (r.状态 == 特征概念规则状态::资源失败)
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"新_存在类::存在节点属于概念",
            L"存在归属判定资源不足，不能以假值冒充未证明属于。");
    return r.状态 == 特征概念规则状态::已完成 && r.归属 == 特征成员概念归属::属于;
}

bool 新_存在类::存在概念相交(
    稳定编码 左概念, 稳定编码 右概念) const noexcept {
    try {
        std::lock_guard 锁(新存在互斥);
        if (!存在概念服务_.是存在概念节点(左概念)
            || !存在概念服务_.是存在概念节点(右概念)) {
            return false;
        }
        std::set<std::uint64_t> 左域;
        std::vector<稳定编码> 待访问{左概念};
        while (!待访问.empty()) {
            const auto 当前 = 待访问.back();
            待访问.pop_back();
            if (!左域.insert(当前.值).second) continue;
            const auto 下位组 = 存在概念服务_.查询下位存在概念(当前);
            待访问.insert(待访问.end(), 下位组.begin(), 下位组.end());
        }

        待访问.push_back(右概念);
        std::set<std::uint64_t> 右侧已访问;
        while (!待访问.empty()) {
            const auto 当前 = 待访问.back();
            待访问.pop_back();
            if (左域.contains(当前.值)) return true;
            if (!右侧已访问.insert(当前.值).second) continue;
            const auto 下位组 = 存在概念服务_.查询下位存在概念(当前);
            待访问.insert(待访问.end(), 下位组.begin(), 下位组.end());
        }
        return false;
    } catch (...) {
        return false;
    }
}

新存在特征添加结果 新_存在类::添加特征(
    稳定编码 存在节点,
    稳定编码 特征概念节点,
    const 新特征准确值& 初始值,
    const 新状态强时间& 强时间) noexcept {
    新存在特征添加结果 结果;
    try {
        std::lock_guard 锁(新存在互斥);
        if (!实例强时间有效(强时间)) {
            结果.状态 = 新存在操作状态::状态时间不合法;
            return 结果;
        }
        const auto 存在信息 = 获取存在(存在节点);
        if (!存在信息) {
            结果.状态 = 新存在操作状态::存在不存在;
            return 结果;
        }
        const auto 创建 = 特征服务_.建立特征强类型(特征概念节点, 初始值);
        const auto 特征节点 = 创建.特征节点.value_or(稳定编码{});
        if (!有效(特征节点)) {
            switch (创建.状态) {
            case 新特征写入状态::前提已变化:
                结果.状态 = 新存在操作状态::前提已变化;
                break;
            case 新特征写入状态::资源失败:
                结果.状态 = 新存在操作状态::资源失败;
                break;
            case 新特征写入状态::结构不一致:
                结果.状态 = 新存在操作状态::结构不一致;
                break;
            case 新特征写入状态::联合更新占用:
                结果.状态 = 新存在操作状态::特征联合更新占用;
                break;
            case 新特征写入状态::入口拒绝:
                结果.状态 = 新存在操作状态::入口拒绝;
                break;
            case 新特征写入状态::概念不存在:
            case 新特征写入状态::材料类型不相容:
            case 新特征写入状态::特征不存在:
                结果.状态 = 新存在操作状态::特征概念不合法;
                break;
            case 新特征写入状态::已完成:
            case 新特征写入状态::无变化:
            case 新特征写入状态::值已更新但聚合未完成:
                // 建立接口若未返回节点却报告写入成功，属于结构错误，不能冒充概念不合法。
                结果.状态 = 新存在操作状态::结构不一致;
                break;
            }
            return 结果;
        }
        const auto 持有字段 = 全局基础数据集.添加字段节点(
            存在节点, 实例特征字段, 特征节点);
        if (!有效(持有字段)) {
            (void)特征服务_.删除特征(特征节点);
            结果.状态 = 新存在操作状态::资源失败;
            return 结果;
        }
        const auto 写入结果 = 特征服务_.添加特征值(特征节点, 初始值);
        const auto 特征信息 = 特征服务_.获取特征(特征节点);
        if (!特征写入成功(写入结果) || !特征信息) {
            (void)全局基础数据集.删除字段(持有字段);
            (void)特征服务_.删除特征(特征节点);
            结果.状态 = 新存在操作状态::资源失败;
            return 结果;
        }

        std::vector<稳定编码> 概念组;
        for (const auto 已有特征 : 存在信息->特征节点组) {
            const auto 已有信息 = 特征服务_.获取特征(已有特征);
            if (!已有信息) {
                (void)全局基础数据集.删除字段(持有字段);
                (void)特征服务_.删除特征(特征节点);
                结果.状态 = 新存在操作状态::结构不一致;
                return 结果;
            }
            概念组.push_back(已有信息->特征概念节点);
        }
        概念组.push_back(特征信息->特征概念节点);
        const auto 更新状态 = 存在概念服务_.更新专属存在概念(
            存在信息->专属存在概念节点, 概念组);
        if (更新状态 != 存在概念操作状态::已更新) {
            (void)全局基础数据集.删除字段(持有字段);
            (void)特征服务_.删除特征(特征节点);
            结果.状态 = 更新状态
                    == 存在概念操作状态::特征概念不一致
                ? 新存在操作状态::特征类型重复
                : 新存在操作状态::专属概念失败;
            return 结果;
        }
        结果.特征节点 = 特征节点;
        结果.状态结果 = 状态服务_.建立状态(
            存在节点, 特征节点, 强时间);
        if (结果.状态结果->状态 != 新状态操作状态::已完成
            || !结果.状态结果->状态节点) {
            结果.状态 = 新存在操作状态::特征已更新但状态未完成;
            return 结果;
        }
        结果.状态 = 新存在操作状态::已完成;
        return 结果;
    } catch (...) {
        结果.状态 = 新存在操作状态::资源失败;
        return 结果;
    }
}

新存在特征添加结果 新_存在类::添加特征区间值(
    稳定编码 存在节点,
    稳定编码 特征概念节点,
    const 特征概念值域& 区间值) noexcept {
    return 添加无当前值特征核心(存在节点, 特征概念节点, 区间值);
}
新存在特征添加结果 新_存在类::添加无当前值特征(
    稳定编码 存在节点, 稳定编码 特征概念节点) noexcept {
    return 添加无当前值特征核心(存在节点, 特征概念节点, std::nullopt);
}
新存在特征添加结果 新_存在类::添加无当前值特征核心(
    稳定编码 存在节点, 稳定编码 特征概念节点,
    const std::optional<特征概念值域>& 区间值) noexcept {
    新存在特征添加结果 结果;
    try {
        std::lock_guard 锁(新存在互斥);
        const auto 存在信息 = 获取存在(存在节点);
        if (!存在信息) {
            结果.状态 = 新存在操作状态::存在不存在;
            return 结果;
        }
        const auto 特征节点 = 区间值
            ? 特征服务_.建立区间值特征(特征概念节点, *区间值)
            : 特征服务_.建立特征强类型(特征概念节点).特征节点.value_or(稳定编码{});
        if (!有效(特征节点)) {
            结果.状态 = 新存在操作状态::特征概念不合法;
            return 结果;
        }
        const auto 持有字段 = 全局基础数据集.添加字段节点(
            存在节点, 实例特征字段, 特征节点);
        if (!有效(持有字段)) {
            (void)特征服务_.删除特征(特征节点);
            结果.状态 = 新存在操作状态::资源失败;
            return 结果;
        }
        const auto 特征信息 = 特征服务_.获取特征(特征节点);
        if (!特征信息) {
            (void)全局基础数据集.删除字段(持有字段);
            (void)特征服务_.删除特征(特征节点);
            结果.状态 = 新存在操作状态::结构不一致;
            return 结果;
        }

        std::vector<稳定编码> 概念组;
        for (const auto 已有特征 : 存在信息->特征节点组) {
            const auto 已有信息 = 特征服务_.获取特征(已有特征);
            if (!已有信息) {
                (void)全局基础数据集.删除字段(持有字段);
                (void)特征服务_.删除特征(特征节点);
                结果.状态 = 新存在操作状态::结构不一致;
                return 结果;
            }
            概念组.push_back(已有信息->特征概念节点);
        }
        概念组.push_back(特征信息->特征概念节点);
        const auto 更新状态 = 存在概念服务_.更新专属存在概念(
            存在信息->专属存在概念节点, 概念组);
        if (更新状态 != 存在概念操作状态::已更新) {
            (void)全局基础数据集.删除字段(持有字段);
            (void)特征服务_.删除特征(特征节点);
            结果.状态 = 更新状态
                    == 存在概念操作状态::特征概念不一致
                ? 新存在操作状态::特征类型重复
                : 新存在操作状态::专属概念失败;
            return 结果;
        }
        结果.特征节点 = 特征节点;
        结果.状态 = 新存在操作状态::已完成;
        return 结果;
    } catch (...) {
        结果.状态 = 新存在操作状态::资源失败;
        return 结果;
    }
}

新存在特征值更新结果 新_存在类::更新特征值(
    稳定编码 存在节点,
    稳定编码 特征节点,
    const 新特征准确值& 新值,
    const 新状态强时间& 强时间) noexcept {
    新存在特征值更新结果 结果;
    try {
        std::lock_guard 锁(新存在互斥);
        if (!实例强时间有效(强时间)) {
            结果.状态 = 新存在操作状态::状态时间不合法;
            return 结果;
        }
        const auto 存在信息 = 获取存在(存在节点);
        if (!存在信息) {
            结果.状态 = 新存在操作状态::存在不存在;
            return 结果;
        }
        if (std::find(存在信息->特征节点组.begin(),
            存在信息->特征节点组.end(), 特征节点)
            == 存在信息->特征节点组.end()) {
            结果.状态 = 新存在操作状态::入口拒绝;
            return 结果;
        }

        结果.特征结果 = 特征服务_.添加特征值(特征节点, 新值);
        if (结果.特征结果->状态 == 新特征写入状态::前提已变化) {
            结果.状态 = 新存在操作状态::前提已变化;
            return 结果;
        }
        const bool 特征事实已更新 =
            结果.特征结果->状态 == 新特征写入状态::已完成
            || 结果.特征结果->状态 == 新特征写入状态::无变化
            || 结果.特征结果->状态
                == 新特征写入状态::值已更新但聚合未完成;
        if (!特征事实已更新) {
            结果.状态 = 新存在操作状态::资源失败;
            return 结果;
        }
        if (结果.特征结果->当前值已改变) {
            结果.状态结果 = 状态服务_.建立状态(
                存在节点, 特征节点, 强时间);
            if (结果.状态结果->状态 != 新状态操作状态::已完成
                || !结果.状态结果->状态节点) {
                结果.状态 = 新存在操作状态::特征已更新但状态未完成;
                return 结果;
            }
        }

        std::vector<稳定编码> 概念组;
        for (const auto 当前特征 : 存在信息->特征节点组) {
            const auto 特征信息 = 特征服务_.获取特征(当前特征);
            if (!特征信息) {
                结果.状态 = 新存在操作状态::特征已更新但专属概念未完成;
                return 结果;
            }
            概念组.push_back(特征信息->特征概念节点);
        }
        结果.专属概念结果 = 存在概念服务_.更新专属存在概念(
            存在信息->专属存在概念节点, 概念组);
        const bool 专属概念已同步 =
            *结果.专属概念结果 == 存在概念操作状态::已更新
            || *结果.专属概念结果 == 存在概念操作状态::无变化;

        if (!专属概念已同步) {
            结果.状态 = 新存在操作状态::特征已更新但专属概念未完成;
            return 结果;
        }
        结果.状态 = 结果.特征结果->当前值已改变
            ? 新存在操作状态::已完成
            : 新存在操作状态::无变化;
        return 结果;
    } catch (...) {
        结果.状态 = 新存在操作状态::资源失败;
        return 结果;
    }
}

新存在特征值更新结果 新_存在类::建立当前I64特征状态(
    稳定编码 存在节点, 稳定编码 特征节点,
    稳定编码 预期特征类型概念节点, std::int64_t 预期当前值,
    const 新状态强时间& 强时间) noexcept {
    return 建立当前准确特征状态(存在节点, 特征节点, 预期特征类型概念节点,
        新特征准确值{预期当前值}, false, 强时间);
}

新存在特征值更新结果 新_存在类::建立当前引用集合特征状态(
    稳定编码 存在, 稳定编码 特征, 稳定编码 类型, 稳定编码 材料, const 新状态强时间& 时间,
    新事实追加保护增量& 增量) noexcept {
    增量 = {};
    return 建立当前准确特征状态(存在, 特征, 类型, 新特征准确值{材料}, true, 时间, &增量);
}

新存在特征值更新结果 新_存在类::建立当前准确特征状态(
    稳定编码 存在节点, 稳定编码 特征节点, 稳定编码 预期特征类型概念节点,
    const 新特征准确值& 预期当前值, bool 引用集合, const 新状态强时间& 强时间,
    新事实追加保护增量* 增量) noexcept {
    新存在特征值更新结果 结果;
    结果.状态 = 新存在操作状态::结构不一致;
    try {
        if (!实例强时间有效(强时间) || !有效(预期特征类型概念节点)) return 结果;
        const auto 原结构 = 读取匹配存在结构投影(存在节点);
        if (!原结构 || !std::binary_search(原结构->顶层特征节点组.begin(),
            原结构->顶层特征节点组.end(), 特征节点)) return 结果;
        const auto 原特征 = 特征服务_.获取特征(特征节点);
        if (!原特征 || 原特征->上级特征节点
            || 原特征->当前值 != std::optional<新特征准确值>{新特征准确值{预期当前值}})
            return 结果;
        const auto 原定义 = 特征服务_.捕获特征匹配定义(原特征->特征概念节点);
        if (!原定义 || 原定义->特征类型根 != 预期特征类型概念节点
            || (引用集合 ? (原定义->比较规则 != 特征概念比较规则::需求集合身份判等 && 原定义->比较规则 != 特征概念比较规则::存在集合身份判等)
                : 原定义->材料类型 != 特征概念材料物理类型::I64标量)) return 结果;
        const auto 原概念 = 存在概念服务_.获取存在概念(原结构->专属存在概念节点);
        if (!原概念 || 原概念->种类 != 存在概念种类::专属
            || 原概念->对应存在节点 != std::optional<稳定编码>{存在节点}
            || std::count(原概念->特征组.begin(), 原概念->特征组.end(),
                存在概念特征项{预期特征类型概念节点, 原特征->特征概念节点}) != 1)
            return 结果;

        // 调用状态owner取真实当前值，不制造一次同值特征更新。
        结果.状态结果 = 增量 ? 状态服务_.建立状态(存在节点, 特征节点, 强时间, *增量)
            : 状态服务_.建立状态(存在节点, 特征节点, 强时间);
        if (结果.状态结果->状态 != 新状态操作状态::已完成
            || !结果.状态结果->状态节点) return 结果;
        const auto 状态 = 状态服务_.获取状态(*结果.状态结果->状态节点);
        if (!状态 || 状态->被描述存在节点 != 存在节点
            || 状态->来源实例特征节点 != 特征节点
            || 状态->特征类型概念节点 != 原特征->特征概念节点
            || 状态->固定准确值 != 新特征准确值{预期当前值}
            || 状态->强时间 != 强时间
            || 特征服务_.获取特征(特征节点) != 原特征
            || 特征服务_.捕获特征匹配定义(原特征->特征概念节点) != 原定义
            || 存在概念服务_.获取存在概念(原结构->专属存在概念节点) != 原概念
            || 读取匹配存在结构投影(存在节点) != 原结构) return 结果;
        结果.状态 = 新存在操作状态::已完成;
        return 结果;
    } catch (...) {
        结果.状态 = 新存在操作状态::资源失败;
        return 结果;
    }
}

新存在特征值更新结果 新_存在类::完成已提交I64特征变化(
    稳定编码 存在节点, 稳定编码 特征节点,
    const 新特征值添加结果& 已提交特征结果,
    稳定编码 预期特征类型概念节点, std::int64_t 预期当前值,
    const 新状态强时间& 强时间) noexcept {
    return 完成已提交准确特征变化(存在节点, 特征节点, 已提交特征结果,
        预期特征类型概念节点, 新特征准确值{预期当前值}, 已提交准确值类别::I64, 强时间);
}

新存在特征值更新结果 新_存在类::完成已提交引用集合特征变化(
    稳定编码 存在, 稳定编码 特征, const 新特征值添加结果& 结果,
    稳定编码 类型, 稳定编码 材料, const 新状态强时间& 时间) noexcept {
    return 完成已提交准确特征变化(存在, 特征, 结果, 类型, 新特征准确值{材料}, 已提交准确值类别::引用集合, 时间);
}
新存在特征值更新结果 新_存在类::完成已提交存在引用特征变化(
    稳定编码 主体, 稳定编码 特征, const 新特征值添加结果& 结果,
    稳定编码 类型, 稳定编码 目标, const 新状态强时间& 时间) noexcept {
    return 完成已提交准确特征变化(主体, 特征, 结果, 类型, 新特征准确值{目标}, 已提交准确值类别::存在引用, 时间);
}

新存在特征值更新结果 新_存在类::完成已提交需求引用特征变化(
    稳定编码 E, 稳定编码 F, const 新特征值添加结果& 结果,
    稳定编码 FT, 稳定编码 D, const 新状态强时间& 时间) noexcept {
    return 完成已提交准确特征变化(E, F, 结果, FT, 新特征准确值{D}, 已提交准确值类别::需求引用, 时间);
}

新存在特征值更新结果 新_存在类::完成已恢复需求引用特征变化(
    稳定编码 E, 稳定编码 F, 稳定编码 FT, 稳定编码 D, const 新状态强时间& 时间) noexcept {
    // 世界已核验恢复凭据且保持F占用；此入口不重复添加或增加命中。
    新特征值添加结果 已恢复;
    已恢复.状态 = 新特征写入状态::已完成;
    return 完成已提交准确特征变化(E, F, 已恢复, FT, 新特征准确值{D}, 已提交准确值类别::恢复需求引用, 时间);
}

新存在特征值更新结果 新_存在类::完成已提交同值需求发生(
    稳定编码 H,稳定编码 F,const 新特征值添加结果& 已提交,稳定编码 FT,稳定编码 D,const 新状态强时间& 时间) noexcept {
    return 完成已提交准确特征变化(H,F,已提交,FT,新特征准确值{D},已提交准确值类别::同值需求发生,时间);
}

新存在特征值更新结果 新_存在类::完成已提交准确特征变化(
    稳定编码 存在节点, 稳定编码 特征节点, const 新特征值添加结果& 已提交特征结果,
    稳定编码 预期特征类型概念节点, const 新特征准确值& 预期当前值,
    已提交准确值类别 类别, const 新状态强时间& 强时间) noexcept {
    新存在特征值更新结果 结果;
    结果.特征结果 = 已提交特征结果;
    结果.状态 = 新存在操作状态::特征已更新但专属概念未完成;
    try {
        if (!实例强时间有效(强时间)
            || 已提交特征结果.状态 != 新特征写入状态::已完成
            || (类别 == 已提交准确值类别::同值需求发生 && (已提交特征结果.当前值已改变 || !已提交特征结果.命中次数已增加))
            || (类别 != 已提交准确值类别::恢复需求引用 && 类别 != 已提交准确值类别::同值需求发生 && (!已提交特征结果.当前值已改变
                || !已提交特征结果.命中次数已增加))
            || !有效(预期特征类型概念节点)) return 结果;

        // 这里只读E自己的物理成员。不能用持E锁的获取存在包住F/EC/S调用。
        const auto 原结构 = 读取匹配存在结构投影(存在节点);
        if (!原结构 || !std::binary_search(原结构->顶层特征节点组.begin(),
            原结构->顶层特征节点组.end(), 特征节点)) return 结果;

        std::map<稳定编码, 新特征信息> 特征投影组;
        std::map<稳定编码, 稳定编码> 概念投影;
        std::vector<稳定编码> 概念组;
        for (const auto F : 原结构->顶层特征节点组) {
            const auto 信息 = 特征服务_.获取特征(F);
            if (!信息 || 信息->节点 != F || 信息->上级特征节点) return 结果;
            const auto 定义 = 特征服务_.捕获特征匹配定义(信息->特征概念节点);
            if (!定义 || !概念投影.emplace(定义->特征类型根, 信息->特征概念节点).second)
                return 结果;
            if (F == 特征节点 && (定义->特征类型根 != 预期特征类型概念节点
                || (类别 == 已提交准确值类别::引用集合 ? (定义->比较规则 != 特征概念比较规则::需求集合身份判等 && 定义->比较规则 != 特征概念比较规则::存在集合身份判等
                    && 定义->比较规则 != 特征概念比较规则::消息集合身份判等)
                    : 定义->材料类型 != (类别 == 已提交准确值类别::I64 ? 特征概念材料物理类型::I64标量
                        : 类别 == 已提交准确值类别::存在引用 ? 特征概念材料物理类型::存在节点引用
                        : 特征概念材料物理类型::需求节点引用))
                || ((类别 == 已提交准确值类别::需求引用 || 类别 == 已提交准确值类别::恢复需求引用 || 类别 == 已提交准确值类别::同值需求发生)
                    && (定义->比较规则 != 特征概念比较规则::需求身份精确 || 定义->单位 || 信息->实例单位))
                || 信息->当前值 != std::optional<新特征准确值>{新特征准确值{预期当前值}}))
                return 结果;
            if (F == 特征节点 && (类别 == 已提交准确值类别::需求引用 || 类别 == 已提交准确值类别::恢复需求引用 || 类别 == 已提交准确值类别::同值需求发生)) {
                if (std::find(信息->历史不同值.begin(), 信息->历史不同值.end(), 预期当前值) == 信息->历史不同值.end()) return 结果;
                for (const auto& v : 信息->历史不同值) {
                    if (!std::holds_alternative<稳定编码>(v)) return 结果;
                    const auto 核验 = 特征服务_.按概念比较特征值(预期特征类型概念节点, v, v);
                    if (核验.状态 != 新特征比较状态::已完成 || 核验.比较值 != 10000) return 结果;
                }
            }
            特征投影组.emplace(F, *信息);
            概念组.push_back(信息->特征概念节点);
        }
        const auto 旧概念 = 存在概念服务_.获取存在概念(原结构->专属存在概念节点);
        if (!旧概念 || 旧概念->种类 != 存在概念种类::专属
            || 旧概念->对应存在节点 != std::optional<稳定编码>{存在节点}) return 结果;
        结果.专属概念结果 = 存在概念服务_.更新专属存在概念(
            原结构->专属存在概念节点, 概念组);
        if (*结果.专属概念结果 != 存在概念操作状态::已更新
            && *结果.专属概念结果 != 存在概念操作状态::无变化) return 结果;

        结果.状态 = 新存在操作状态::特征已更新但状态未完成;
        结果.状态结果 = 状态服务_.建立状态(存在节点, 特征节点, 强时间);
        if (结果.状态结果->状态 != 新状态操作状态::已完成
            || !结果.状态结果->状态节点) return 结果;
        const auto 状态 = 状态服务_.获取状态(*结果.状态结果->状态节点);
        if (!状态 || 状态->被描述存在节点 != 存在节点
            || 状态->来源实例特征节点 != 特征节点
            || 状态->特征类型概念节点 != 特征投影组.at(特征节点).特征概念节点
            || 状态->固定准确值 != 新特征准确值{预期当前值}
            || 状态->强时间 != 强时间) return 结果;

        // 新S的入边是本次真实派生，不能把旧L1入边快照当作不变条件。
        // 比较完整F信息投影与E成员；另一F并发改变时不交付假完整EC。
        结果.状态 = 新存在操作状态::特征已更新但专属概念未完成;
        for (const auto& [F, 原投影] : 特征投影组) {
            const auto 当前 = 特征服务_.获取特征(F);
            if (!当前 || *当前 != 原投影) return 结果;
            const auto 定义 = 特征服务_.捕获特征匹配定义(当前->特征概念节点);
            if (!定义 || !概念投影.contains(定义->特征类型根)
                || 概念投影.at(定义->特征类型根) != 当前->特征概念节点) return 结果;
        }
        const auto 最终概念 = 存在概念服务_.获取存在概念(原结构->专属存在概念节点);
        if (!最终概念 || 最终概念->种类 != 存在概念种类::专属
            || 最终概念->对应存在节点 != std::optional<稳定编码>{存在节点}
            || 最终概念->特征组.size() != 概念投影.size()) return 结果;
        auto 待读回项 = 概念投影;
        for (const auto& 项 : 最终概念->特征组) {
            const auto 位置 = 待读回项.find(项.特征类型概念);
            if (位置 == 待读回项.end() || 位置->second != 项.具体特征概念) return 结果;
            待读回项.erase(位置);
        }
        if (!待读回项.empty() || 读取匹配存在结构投影(存在节点) != 原结构) return 结果;
        结果.状态 = 新存在操作状态::已完成;
        return 结果;
    } catch (...) {
        // 独立派生工程状态由world唯一诊断边界消费，不成为业务运行结果。
        结果.状态 = 新存在操作状态::资源失败;
        return 结果;
    }
}

std::vector<稳定编码> 新_存在类::查询全部特征(
    稳定编码 存在节点) const noexcept {
    try {
        std::lock_guard 锁(新存在互斥);
        std::vector<稳定编码> 结果;
        if (!是存在节点(存在节点)) return 结果;
        for (const auto& 字段 : 全局基础数据集.查询字段(
            存在节点, 实例特征字段)) {
            const auto* 特征节点 = std::get_if<稳定编码>(&字段.内容);
            if (!特征节点 || !特征服务_.是特征节点(*特征节点)) return {};
            结果.push_back(*特征节点);
        }
        排序去重(结果);
        return 结果;
    } catch (...) {
        return {};
    }
}

新存在操作状态 新_存在类::清理存在节点内容(稳定编码 存在节点) noexcept {
    using S = 新存在操作状态;
    try {
        std::lock_guard 锁(新存在互斥);
        if (!有效(存在集合保护字段_))
            throw std::logic_error("existence protection schema not wired");
        if (!全局基础数据集.查询字段(存在节点, 存在清理中字段).empty())
            throw std::logic_error("reentry with cleanup gate");
        const auto 信息 = 获取存在(存在节点);
        if (!信息) return S::存在不存在;
        if (!状态服务_.按存在查询状态(存在节点).empty()) return S::仍被状态引用;
        if (!信息->子存在节点组.empty()) return S::仍有子存在;
        const auto 概念 = 存在概念服务_.获取存在概念(信息->专属存在概念节点);
        // 专属概念先天以存在根为直接上位；可释放条件为无上位或上位恰为存在根，且无下位（CONCEPT-ROOT-CHAIN v0.2 §10.4）。
        // 本函数持有与概念owner同一把存在特征互斥，根读取不会观察到并发概念写入。
        const auto 存在根 = 存在概念服务_.读取存在根概念保护();
        if (!存在根.信息) throw std::logic_error("existence semantic root unavailable");
        if (!概念 || !概念->下位概念组.empty()
            || (!概念->上位概念组.empty()
                && 概念->上位概念组 != std::vector<稳定编码>{存在根.信息->节点}))
            throw std::logic_error("exclusive concept not releasable");
        const auto 父 = 查询父存在关系(存在节点);
        if (父.size() > 1) throw std::logic_error("duplicate parent existence");
        const auto 特征字段 = 全局基础数据集.查询字段(存在节点, 实例特征字段);
        const auto 概念字段 = 全局基础数据集.查询字段(存在节点, 专属存在概念字段);
        const auto 类型字段 = 全局基础数据集.查询字段(存在节点, 节点类型字段);
        if (概念字段.size() != 1 || 类型字段.size() != 1)
            throw std::logic_error("invalid existence identity fields");
        std::vector<稳定编码> 根, 允许;
        for (const auto& f : 特征字段) {
            const auto* n = std::get_if<稳定编码>(&f.内容);
            if (!n) throw std::logic_error("invalid owned feature");
            根.push_back(*n); 允许.push_back(f.编码);
        }
        auto 准备 = 特征服务_.准备特征组清理(根, 允许);
        if (准备.状态 == 新特征清理准备状态::联合更新占用) return S::特征联合更新占用;
        if (准备.状态 == 新特征清理准备状态::仍被外部引用) return S::特征仍被外部引用;
        if (准备.状态 != 新特征清理准备状态::已准备 || !准备.准备)
            throw std::logic_error("feature group cleanup preparation failed");
        // F锁在整个门与F消费期间保留；这里只调用L1，不重入EC或E服务。
        const auto b = 全局基础数据集.查询节点组完整结构({存在节点});
        if (b.状态 != 基础结构操作状态::已完成 || b.节点组.size() != 1 || !b.节点组[0].快照)
            throw std::logic_error("existence cleanup snapshot failed");
        const auto& snap = *b.节点组[0].快照;
        for (const auto& f : snap.入向字段组)
            if (f.字段节点 == 存在集合保护字段_) return S::仍被存在集合引用;
        const auto 补齐引用端点预期 = [](基础字段组合变化请求& 请求,
            const std::vector<稳定编码>& 目标组) {
            std::vector<稳定编码> 缺少端点;
            for (const auto 目标 : 目标组) {
                if (!有效(目标)) throw std::logic_error("cleanup reference endpoint invalid");
                if (std::none_of(请求.预期节点组.begin(), 请求.预期节点组.end(),
                        [&](const auto& 已有) { return 已有.结构.节点.编码 == 目标; }))
                    缺少端点.push_back(目标);
            }
            排序去重(缺少端点);
            if (缺少端点.empty()) return;
            const auto 端点 = 全局基础数据集.查询节点组完整结构(缺少端点);
            if (端点.状态 != 基础结构操作状态::已完成
                || 端点.节点组.size() != 缺少端点.size())
                throw std::logic_error("cleanup reference endpoint snapshot failed");
            for (const auto& 项 : 端点.节点组) {
                if (!项.快照) throw std::logic_error("cleanup reference endpoint missing");
                请求.预期节点组.push_back(*项.快照);
            }
        };
        基础字段组合变化请求 gate;
        gate.预期节点组 = {snap};
        gate.追加字段组.push_back({存在节点, 存在清理中字段, 存在清理中标记节点});
        补齐引用端点预期(gate, {存在清理中标记节点});
        const auto g = 全局基础数据集.原子比较变更字段组(gate);
        if (g.状态 == 基础字段组合变化状态::预期不符) return S::清理前提已变化;
        if (g.状态 != 基础字段组合变化状态::已完成 || g.追加字段关系组.size() != 1)
            throw std::logic_error("existence cleanup gate publication failed");
        for (const auto& f : 特征字段)
            if (!全局基础数据集.删除字段(f.编码)) throw std::logic_error("owned feature detach failed");
        特征服务_.执行已准备特征组清理(*准备.准备);
        // F消费释放锁以后才能进入EC。
        if (!父.empty() && !全局基础数据集.删除关系(父.front().编码))
            throw std::logic_error("parent existence detach failed");
        if (!全局基础数据集.删除字段(概念字段.front().编码)
            || !存在概念服务_.撤销未绑定专属存在概念(信息->专属存在概念节点, 存在节点))
            throw std::logic_error("exclusive concept cleanup failed");
        const auto tail = 全局基础数据集.查询节点组完整结构({存在节点});
        if (tail.状态 != 基础结构操作状态::已完成 || tail.节点组.size() != 1 || !tail.节点组[0].快照)
            throw std::logic_error("cleanup tail snapshot failed");
        基础字段组合变化请求 end;
        end.预期节点组 = {*tail.节点组[0].快照};
        end.删除字段关系组 = {类型字段.front().编码, g.追加字段关系组.front()};
        const auto* 类型目标 = std::get_if<稳定编码>(&类型字段.front().内容);
        if (!类型目标) throw std::logic_error("cleanup existence type target invalid");
        补齐引用端点预期(end, {*类型目标, 存在清理中标记节点});
        const auto done = 全局基础数据集.原子比较变更字段组(end);
        if (done.状态 != 基础字段组合变化状态::已完成
            || !全局基础数据集.查询字段(存在节点, 节点类型字段).empty()
            || !全局基础数据集.查询字段(存在节点, 存在清理中字段).empty())
            throw std::logic_error("existence cleanup final readback failed");
        return S::已完成;
    } catch (const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"存在内容清理",
            L"清理工程故障；保留清理门与已发生事实，禁止业务继续。", e.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"存在内容清理", L"清理发生未知工程故障。");
    }
}

std::optional<稳定编码> 新_存在类::查询专属存在概念(
    稳定编码 存在节点) const noexcept {
    try {
        std::lock_guard 锁(新存在互斥);
        if (!是存在节点(存在节点)) return std::nullopt;
        const auto 概念 = 读取唯一节点字段(存在节点, 专属存在概念字段);
        return 概念 && 存在概念服务_.是专属存在概念节点(*概念)
            ? 概念 : std::nullopt;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"新_存在类::查询专属存在概念",
            L"专属概念读取发生C++异常，未形成业务结果。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"新_存在类::查询专属存在概念",
            L"专属概念读取发生未知C++异常，未形成业务结果。");
    }
}

基础片段封存结果 新_存在类::准备存在权限首建(基础节点组追加请求& 请求,
    稳定编码 对端, 稳定编码 类型,
    const std::variant<稳定编码, 基础组内节点引用>& 值, 基础组内节点引用& F) const {
    using S = 基础节点组追加状态;
    std::lock_guard 锁(新存在互斥);
    const auto E = 读取存在身份保护可抛内部(对端);
    if (E.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
    if (E.状态 != 基础结构操作状态::已完成 || E.前提已变化 || !E.信息
        || E.预期节点组.size() != 1) return {S::预期不符, {}};
    for (const auto& f : E.预期节点组.front().结构.字段组) {
        if (f.字段节点 != 实例特征字段) continue;
        const auto* n = std::get_if<稳定编码>(&f.内容);
        if (!n) return {S::内部不一致, {}};
        const auto 类型结果 = 特征服务_.读取当前特征类型(*n);
        if (类型结果.状态 != 新特征类型读取状态::已读取 || !类型结果.特征类型根)
            return {S::预期不符, {}};
        if (类型结果.特征类型根 == 类型) return {S::预期不符, {}};
    }
    const auto 专属 = 存在概念服务_.准备服务权限专属特征(请求,
        E.信息->专属存在概念节点, 对端, 类型);
    if (专属 != S::已完成) return {专属, {}};
    auto 计数 = 特征服务_.准备服务权限首值追加(请求, 类型, 值, F);
    if (计数.状态 != S::已完成 || !计数.片段) return 计数;
    请求.预期联合节点组.push_back(E.预期节点组.front());
    请求.追加字段组.push_back({对端, 实例特征字段, F});
    请求.只读预期.节点组.push_back({实例特征字段});
    return 计数;
}

bool 新_存在类::核对局部组成专属概念(稳定编码 子, 稳定编码 专属, 稳定编码 类型) const {
    const auto 概念 = 存在概念服务_.获取存在概念(专属);
    const auto 槽 = 特征服务_.读取所属整体类型();
    return 槽.状态 == 特征概念规则状态::已完成 && 槽.类型根 == 类型
        && 概念 && 概念->种类 == 存在概念种类::专属 && 概念->对应存在节点 == 子
        && std::ranges::count(概念->特征组, 存在概念特征项{类型, 类型}) == 1;
}

基础节点组追加状态 新_存在类::发布首次局部组成(
    基础节点组追加请求 请求, 稳定编码 父, 稳定编码 子, 稳定编码 场景,
    稳定编码 状态列表键, 稳定编码 组成状态键, const 新状态强时间& 时间) {
    using A = 基础节点组追加状态;
    using S = 基础结构操作状态;
    using T = 特征概念规则状态;
    std::lock_guard 锁(新存在互斥);
    if (父 == 子 || !是存在节点(父) || !是存在节点(子) || !实例强时间有效(时间))
        return A::入口拒绝;
    const auto 子身份 = 读取存在身份保护可抛内部(子);
    const auto 根 = 存在概念服务_.读取存在根概念保护();
    if (根.状态 == 正式概念读取状态::前提已变化) return A::预期不符;
    if (子身份.状态 == S::资源失败) return A::资源失败;
    if (子身份.状态 == S::节点不存在 || 子身份.前提已变化) return A::预期不符;
    if (子身份.状态 != S::已完成 || !子身份.信息 || 子身份.预期节点组.size() != 1
        || !根.信息 || 根.状态 != 正式概念读取状态::已读取) return A::内部不一致;
    const auto& 子快照 = 子身份.预期节点组.front();
    const auto& 子字段 = 子快照.结构.字段组;
    if (子身份.信息->专属存在概念节点 != 根.信息->节点
        || std::ranges::any_of(子字段, [](const auto& 项) { return 项.字段节点 == 实例特征字段; })
        || std::ranges::any_of(子快照.入向外部关系组, [](const auto& 边) {
            return 边.类型 == 基础外部关系类型::父子 && 边.角色或顺序 == 存在组成子存在关系角色;
        }) || 子存在向下可达(子, 父)) return A::入口拒绝;
    const auto 父身份 = 读取存在身份保护可抛内部(父);
    if (父身份.状态 == S::资源失败) return A::资源失败;
    if (父身份.状态 != S::已完成 || 父身份.预期节点组.size() != 1) return A::预期不符;
    请求.预期联合节点组.push_back(子快照);
    请求.预期联合节点组.push_back(父身份.预期节点组.front());
    const auto 旧概念 = std::ranges::find(子字段, 专属存在概念字段, &基础字段关系::字段节点);
    if (旧概念 == 子字段.end() || 旧概念->内容 != 基础字段内容{根.信息->节点})
        return A::内部不一致;
    const auto 类型 = 特征服务_.读取所属整体类型();
    if (类型.状态 == T::资源失败) return A::资源失败;
    if (类型.状态 == T::前提已变化) return A::预期不符;
    if (类型.状态 != T::已完成 || !类型.类型根) return A::内部不一致;

    基础组内节点引用 特征{}, 专属{};
    const auto 计数 = 特征服务_.准备所属整体首值追加(请求, *类型.类型根, 父, 特征);
    if (计数.状态 != A::已完成) return 计数.状态;
    if (!计数.片段) return A::内部不一致;
    const auto 专属准备 = 存在概念服务_.准备局部组成首个专属概念(请求, 子, *类型.类型根, 专属);
    if (专属准备 != A::已完成) return 专属准备;
    const auto 状态 = 状态服务_.准备局部组成首状态(请求, 子, 特征, *类型.类型根, 父, 时间);
    if (!状态) return A::内部不一致;

    请求.删除字段关系组.push_back(旧概念->编码);
    请求.追加字段组.push_back({子, 实例特征字段, 特征});
    请求.追加字段组.push_back({子, 专属存在概念字段, 专属});
    请求.追加字段组.push_back({子, 组成状态键, *状态});
    请求.追加字段组.push_back({场景, 状态列表键, *状态});
    请求.追加外部关系组.push_back({父, 子, 基础外部关系类型::父子, 存在组成子存在关系角色});
    for (const auto n : {实例特征字段, 专属存在概念字段, 组成状态键, 状态列表键, 场景})
        请求.只读预期.节点组.push_back({n});
    const auto 业务 = 全局基础数据集.封存原子追加片段(请求);
    if (业务.状态 != A::已完成) return 业务.状态;
    if (!业务.片段) return A::内部不一致;
    return 全局基础数据集.原子追加封存片段组({*业务.片段, *计数.片段}).状态;
}

新存在操作状态 新_存在类::添加子存在(
    稳定编码 父存在节点,
    稳定编码 子存在节点) noexcept {
    try {
        std::lock_guard 锁(新存在互斥);
        if (!是存在节点(父存在节点) || !是存在节点(子存在节点)
            || 父存在节点 == 子存在节点) {
            return 新存在操作状态::入口拒绝;
        }
        const auto 已有父关系 = 查询父存在关系(子存在节点);
        for (const auto& 关系 : 已有父关系) {
            if (关系.源节点 == 父存在节点) return 新存在操作状态::无变化;
        }
        if (!已有父关系.empty()) return 新存在操作状态::父存在不合法;
        if (子存在向下可达(子存在节点, 父存在节点)) {
            return 新存在操作状态::会形成环;
        }
        const auto 关系 = 全局基础数据集.添加关系(
            父存在节点, 子存在节点,
            基础外部关系类型::父子, 存在组成子存在关系角色);
        return 有效(关系)
            ? 新存在操作状态::已完成
            : 新存在操作状态::资源失败;
    } catch (...) {
        return 新存在操作状态::资源失败;
    }
}

新存在操作状态 新_存在类::移除子存在(
    稳定编码 父存在节点,
    稳定编码 子存在节点) noexcept {
    try {
        std::lock_guard 锁(新存在互斥);
        if (!是存在节点(父存在节点) || !是存在节点(子存在节点)) {
            return 新存在操作状态::入口拒绝;
        }
        std::optional<稳定编码> 目标关系;
        for (const auto& 关系 : 查询父存在关系(子存在节点)) {
            if (关系.源节点 == 父存在节点) {
                if (目标关系) return 新存在操作状态::结构不一致;
                目标关系 = 关系.编码;
            }
        }
        if (!目标关系) return 新存在操作状态::无变化;
        return 全局基础数据集.删除关系(*目标关系)
            ? 新存在操作状态::已完成
            : 新存在操作状态::资源失败;
    } catch (...) {
        return 新存在操作状态::资源失败;
    }
}

std::vector<稳定编码> 新_存在类::查询直接子存在(
    稳定编码 存在节点) const noexcept {
    try {
        std::lock_guard 锁(新存在互斥);
        std::vector<稳定编码> 结果;
        if (!是存在节点(存在节点)) return 结果;
        for (const auto& 关系 : 查询子存在关系(存在节点)) {
            if (!是存在节点(关系.目标节点)) return {};
            结果.push_back(关系.目标节点);
        }
        排序去重(结果);
        return 结果;
    } catch (...) {
        return {};
    }
}

新存在身份保护结果 新_存在类::读取存在身份保护可抛内部(
    稳定编码 节点, const 基础数据集& 数据) const {
    const auto 读 = 数据.查询节点组完整结构({节点});
    if (读.状态 != 基础结构操作状态::已完成) return {读.状态, {}, {}, false};
    if (读.节点组.size() != 1 || !读.节点组.front().快照)
        return {基础结构操作状态::节点不存在, {}, {}, false};
    const auto& s = *读.节点组.front().快照;
    std::optional<稳定编码> 类型, 概念;
    for (const auto& f : s.结构.字段组) {
        if (f.字段节点 != 节点类型字段 && f.字段节点 != 专属存在概念字段) continue;
        const auto* n = std::get_if<稳定编码>(&f.内容);
        auto& v = f.字段节点 == 节点类型字段 ? 类型 : 概念;
        if (!n || !有效(*n) || v) return {基础结构操作状态::内部不一致, {}, {}, false};
        v = *n;
    }
    if (类型 != 存在节点类型 || !概念)
        return {基础结构操作状态::内部不一致, {}, {}, false};
    return {基础结构操作状态::已完成, 新存在身份保护信息{节点, *概念}, {s}, false};
}

std::pair<基础持久状态, std::vector<稳定编码>> 新_存在类::读取当前权威专属存在顶层(
    const 基础持久视图& 视图, 稳定编码 目标) const noexcept {
    auto [状态, 顶层] = 读取当前权威存在顶层(视图, 目标, false);
    return {状态, 顶层 ? std::move(顶层->特征组) : std::vector<稳定编码>{}};
}

std::pair<基础持久状态, std::optional<新持久外设存在顶层>> 新_存在类::读取当前权威外设存在顶层(
    const 基础持久视图& 视图, 稳定编码 E, bool 允许根占位) const noexcept {
    return 读取当前权威存在顶层(视图, E, 允许根占位);
}

std::pair<基础持久状态, std::optional<新持久外设存在顶层>> 新_存在类::读取当前权威存在顶层(
    const 基础持久视图& 视图, 稳定编码 目标, bool 允许根占位) const noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    using C = 新主体身份批次状态;
    std::shared_ptr<基础持久运行包> 会话;
    const auto 失败 = [&](S 状态) -> std::pair<S, std::optional<新持久外设存在顶层>> {
        return {会话 && 会话->读取().get() != &视图 ? S::前提已变化 : 状态, {}};
    };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::入口拒绝, {}};
        std::lock_guard 锁(新存在互斥);
        if (会话->读取().get() != &视图) return {S::前提已变化, {}};
        if (存在恢复所有者 != this || !有效(目标)) return 失败(S::入口拒绝);
        if (!结构已初始化()) return 失败(S::结构冲突);

        const auto 身份 = 读取存在身份保护可抛内部(目标, 视图.结构());
        if (身份.状态 == B::资源失败) return 失败(S::资源失败);
        if (身份.前提已变化) return 失败(S::前提已变化);
        if (身份.状态 != B::已完成 || !身份.信息 || 身份.信息->存在节点 != 目标
            || 身份.预期节点组.size() != 1 || 身份.预期节点组.front().结构.节点.编码 != 目标)
            return 失败(S::结构冲突);
        const auto& 快照 = 身份.预期节点组.front();
        新持久外设存在顶层 顶层;
        for (const auto& 字段 : 快照.结构.字段组) {
            if (字段.字段节点 == 存在清理中字段) return 失败(S::结构冲突);
            if (字段.字段节点 != 实例特征字段) continue;
            const auto* F = std::get_if<稳定编码>(&字段.内容);
            if (!F || !有效(*F) || *F == 目标) return 失败(S::结构冲突);
            顶层.特征组.push_back(*F);
        }
        std::sort(顶层.特征组.begin(), 顶层.特征组.end());
        if (std::adjacent_find(顶层.特征组.begin(), 顶层.特征组.end()) != 顶层.特征组.end())
            return 失败(S::结构冲突);
        const auto 是存在父子边 = [](const 基础外部关系& 边) {
            return 边.类型 == 基础外部关系类型::父子 && 边.角色或顺序 == 存在组成子存在关系角色;
        };
        顶层.有存在父子边 = std::ranges::any_of(快照.入向外部关系组, 是存在父子边)
            || std::ranges::any_of(快照.出向外部关系组, 是存在父子边);

        const auto EC = 身份.信息->专属存在概念节点;
        const auto 概念批次 = 视图.结构().查询节点组完整结构({EC});
        if (概念批次.状态 == B::资源失败) return 失败(S::资源失败);
        if (概念批次.状态 != B::已完成 || 概念批次.节点组.size() != 1)
            return 失败(S::结构冲突);
        const auto 概念 = 存在概念服务_.解码专属存在概念身份批次(EC, 目标, 概念批次.节点组);
        if (概念.状态 != C::已解码 || 概念.专属概念节点 != EC || 概念.存在节点 != 目标) {
            if (!允许根占位 || !顶层.特征组.empty()) return 失败(S::结构冲突);
            const auto 根 = 读取恢复存在概念结构(视图);
            if (根.状态 == B::资源失败) return 失败(S::资源失败);
            if (根.状态 != B::已完成 || 根.存在语义根 != EC) return 失败(S::结构冲突);
        }
        if (会话->读取().get() != &视图) return {S::前提已变化, {}};
        return {S::已读取, std::move(顶层)};
    } catch (const std::bad_alloc&) { return 失败(S::资源失败); }
    catch (const std::length_error&) { return 失败(S::资源失败); }
    catch (...) { return 失败(S::结构冲突); }
}

新存在身份保护结果 新_存在类::读取存在身份保护(稳定编码 节点) const noexcept {
    try {
        std::lock_guard 锁(新存在互斥);
        return 读取存在身份保护可抛内部(节点);
    } catch (const std::bad_alloc&) { return {基础结构操作状态::资源失败, {}, {}, false}; }
    catch (const std::length_error&) { return {基础结构操作状态::资源失败, {}, {}, false}; }
    catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取存在身份保护",
            L"存在身份读取发生工程异常。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取存在身份保护",
            L"存在身份读取发生未知工程异常。");
    }
}

namespace {
新存在直接组成保护结果 收束存在直接组成(稳定编码 父, 新存在身份保护结果 身份) {
    using S = 基础结构操作状态;
    if (身份.状态 != S::已完成 || 身份.前提已变化)
        return {身份.状态, {}, {}, 身份.前提已变化};
    if (!身份.信息 || 身份.预期节点组.size() != 1)
        return {S::内部不一致};
    std::vector<稳定编码> 子存在;
    for (const auto& 边 : 身份.预期节点组.front().出向外部关系组) {
        if (边.类型 != 基础外部关系类型::父子 || 边.角色或顺序 != 存在组成子存在关系角色)
            continue;
        if (边.源节点 != 父 || !有效(边.目标节点) || 边.目标节点 == 父)
            return {S::内部不一致};
        子存在.push_back(边.目标节点);
    }
    std::sort(子存在.begin(), 子存在.end());
    if (std::adjacent_find(子存在.begin(), 子存在.end()) != 子存在.end())
        return {S::内部不一致};
    return {S::已完成, std::move(子存在), std::move(身份.预期节点组)};
}
} // namespace

新存在直接组成保护结果 新_存在类::读取存在直接组成保护(稳定编码 父) const noexcept {
    using S = 基础结构操作状态;
    try {
        return 收束存在直接组成(父, 读取存在身份保护(父));
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
}

新存在身份保护结果 新_存在类::读取存在身份保护(
    const 基础持久视图& 视图, 稳定编码 节点) const noexcept {
    using S = 基础结构操作状态;
    try {
        std::lock_guard 锁(新存在互斥);
        if (!结构已初始化() || !有效(节点)) return {S::入口拒绝};
        const auto 读取 = 视图.结构().查询节点组完整结构({节点});
        if (读取.状态 != S::已完成) return {读取.状态};
        if (读取.节点组.size() != 1 || 读取.节点组.front().查询节点 != 节点)
            return {S::内部不一致};
        const auto& 快照 = 读取.节点组.front().快照;
        if (!快照) return {S::节点不存在};
        std::optional<稳定编码> 类型;
        for (const auto& f : 快照->结构.字段组) {
            if (f.字段节点 != 节点类型字段) continue;
            const auto* id = std::get_if<稳定编码>(&f.内容);
            if (类型 || !id || !有效(*id)) return {S::内部不一致};
            类型 = *id;
        }
        if (!类型) {
            const bool 有存在材料 = std::any_of(快照->结构.字段组.begin(), 快照->结构.字段组.end(),
                [](const auto& f) { return f.字段节点 == 专属存在概念字段; });
            return {有存在材料 ? S::内部不一致 : S::入口拒绝};
        }
        if (*类型 != 存在节点类型) return {S::入口拒绝};
        return 读取存在身份保护可抛内部(节点, 视图.结构());
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::内部不一致}; }
}

新存在直接组成保护结果 新_存在类::读取存在直接组成保护(
    const 基础持久视图& 视图, 稳定编码 父) const noexcept {
    using S = 基础结构操作状态;
    try {
        return 收束存在直接组成(父, 读取存在身份保护(视图, 父));
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::内部不一致}; }
}

新存在顶层特征定位结果 新_存在类::读取存在顶层特征定位保护(
    const 基础持久视图& 视图, 稳定编码 E) const noexcept {
    using S = 新存在顶层特征定位状态;
    using B = 基础结构操作状态;
    try {
        const auto 身份 = 读取存在身份保护(视图, E);
        if (身份.前提已变化) return {S::前提已变化};
        switch (身份.状态) {
        case B::入口拒绝: return {S::输入不适用};
        case B::节点不存在: return {S::存在不存在};
        case B::资源失败: return {S::资源失败};
        case B::已完成: break;
        default: return {S::结构不一致};
        }
        if (!身份.信息 || 身份.预期节点组.size() != 1) return {S::范围未完成};
        std::lock_guard 锁(新存在互斥);
        const auto& 数据 = 视图.结构();
        const auto& 对象 = 身份.预期节点组.front();
        const auto EC = 身份.信息->专属存在概念节点;
        新存在顶层特征定位信息 信息{E, EC, {}};
        for (const auto& f : 对象.结构.字段组) {
            if (f.字段节点 == 存在清理中字段) return {S::依赖未就绪};
            if (f.字段节点 != 实例特征字段) continue;
            const auto* F = std::get_if<稳定编码>(&f.内容);
            if (!F || !有效(*F) || *F == E) return {S::结构不一致};
            信息.顶层特征节点组.push_back(*F);
        }
        auto& 成员 = 信息.顶层特征节点组;
        std::sort(成员.begin(), 成员.end());
        if (std::adjacent_find(成员.begin(), 成员.end()) != 成员.end()) return {S::结构不一致};

        std::vector<稳定编码> 节点{E, EC, 实例特征字段, 节点类型字段, 存在节点类型, 专属存在概念字段, 存在清理中字段};
        节点.insert(节点.end(), 成员.begin(), 成员.end());
        std::vector<稳定编码> 父边目标;
        for (const auto& 边 : 对象.出向外部关系组) {
            if (边.类型 != 基础外部关系类型::父子 || 边.角色或顺序 != 0) continue;
            if (边.源节点 != E || !有效(边.目标节点) || 边.目标节点 == E) return {S::结构不一致};
            父边目标.push_back(边.目标节点);
        }
        稳定编码 特征类型{};
        if (!父边目标.empty()) {
            const auto 标记 = 视图.查询自键标记("HY-Ego/1130/特征节点类型/v1");
            if (标记.size() != 1 || !有效(标记.front().所属节点)) return {S::范围未完成};
            特征类型 = 标记.front().所属节点;
            节点.push_back(特征类型);
            节点.insert(节点.end(), 父边目标.begin(), 父边目标.end());
        }
        std::sort(节点.begin(), 节点.end());
        节点.erase(std::unique(节点.begin(), 节点.end()), 节点.end());
        auto 批 = 数据.查询节点组完整结构(节点);
        if (批.状态 == B::资源失败) return {S::资源失败};
        if (批.状态 != B::已完成 || 批.节点组.size() != 节点.size()) return {S::范围未完成};
        const auto 概念 = 存在概念服务_.解码专属存在概念身份批次(EC, E, 批.节点组);
        if (概念.状态 == 新主体身份批次状态::未初始化) return {S::依赖未就绪};
        if (概念.状态 != 新主体身份批次状态::已解码) return {S::结构不一致};
        std::vector<基础联合节点快照> 证据;
        for (auto& 项 : 批.节点组) {
            if (!项.快照) return {S::结构不一致};
            if (std::binary_search(成员.begin(), 成员.end(), 项.查询节点)) {
                const auto& 入向 = 项.快照->入向字段组;
                const auto 是持有 = [&](const 基础字段关系& f) { return f.字段节点 == 实例特征字段; };
                if (std::ranges::count_if(入向, 是持有) != 1
                    || std::ranges::find_if(入向, 是持有)->所属节点 != E) return {S::结构不一致};
            }
            if (std::find(父边目标.begin(), 父边目标.end(), 项.查询节点) != 父边目标.end()) {
                std::optional<稳定编码> 类型;
                for (const auto& f : 项.快照->结构.字段组) {
                    if (f.字段节点 != 节点类型字段) continue;
                    const auto* n = std::get_if<稳定编码>(&f.内容);
                    if (!n || !有效(*n) || 类型) return {S::结构不一致};
                    类型 = *n;
                }
                if (!类型) return {S::范围未完成};
                if (类型 == 特征类型) return {S::形状未支持};
            }
            证据.push_back(std::move(*项.快照));
        }
        return {S::已读取, std::move(信息), std::move(证据)};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::结构不一致}; }
}

新存在顶层特征定位结果 新_存在类::读取存在顶层特征定位保护(稳定编码 节点) const noexcept {
    using 状态 = 新存在顶层特征定位状态;
    try {
        if (!有效(节点)) return {状态::输入不适用, {}, {}};
        std::lock_guard 锁(新存在互斥);
        if (!结构已初始化()) return {状态::依赖未就绪, {}, {}};
        const auto 要求 = [](bool 成立) {
            if (!成立) throw std::logic_error("existence top-level feature location invariant");
        };
        const auto 相同 = [](const 基础联合节点快照& 左, const 基础联合节点快照& 右) {
            return 左.结构.节点 == 右.结构.节点 && 左.结构.字段组 == 右.结构.字段组
                && 左.入向字段组 == 右.入向字段组
                && 左.入向外部关系组 == 右.入向外部关系组
                && 左.出向外部关系组 == 右.出向外部关系组;
        };
        std::vector<稳定编码> 首读节点组{节点类型字段, 存在节点类型, 实例特征字段, 专属存在概念字段, 节点};
        std::sort(首读节点组.begin(), 首读节点组.end());
        首读节点组.erase(std::unique(首读节点组.begin(), 首读节点组.end()), 首读节点组.end());
        const auto 首读 = 全局基础数据集.查询节点组完整结构(首读节点组);
        if (首读.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
        要求(首读.状态 == 基础结构操作状态::已完成 && 首读.节点组.size() == 首读节点组.size());
        std::map<稳定编码, 基础联合节点快照> 保护;
        bool 存在缺失 = false;
        for (std::size_t 序号 = 0; 序号 < 首读节点组.size(); ++序号) {
            const auto& 项 = 首读.节点组[序号];
            要求(项.查询节点 == 首读节点组[序号]);
            if (!项.快照) {
                // 初始化后的schema不能被解释为尚未装配。
                要求(项.查询节点 == 节点);
                存在缺失 = true;
                continue;
            }
            要求(项.快照->结构.节点.编码 == 项.查询节点);
            保护.emplace(项.查询节点, *项.快照);
        }
        if (存在缺失) return {状态::存在不存在, {}, {}};
        const auto 核同 = [&]() {
            std::vector<稳定编码> 节点组;
            节点组.reserve(保护.size());
            for (const auto& [编码, 快照] : 保护) 节点组.push_back(编码);
            const auto 当前 = 全局基础数据集.查询节点组完整结构(节点组);
            if (当前.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
            要求(当前.状态 == 基础结构操作状态::已完成 && 当前.节点组.size() == 节点组.size());
            for (std::size_t 序号 = 0; 序号 < 节点组.size(); ++序号) {
                const auto& 项 = 当前.节点组[序号];
                要求(项.查询节点 == 节点组[序号]);
                if (!项.快照 || !相同(保护.at(项.查询节点), *项.快照)) return false;
            }
            return true;
        };
        const auto 合并 = [&](const std::vector<基础联合节点快照>& 批) {
            for (const auto& 快照 : 批) {
                要求(有效(快照.结构.节点.编码));
                const auto [位置, 新增] = 保护.emplace(快照.结构.节点.编码, 快照);
                if (!新增 && !相同(位置->second, 快照)) return false;
            }
            return true;
        };
        const auto 身份 = 读取存在身份保护可抛内部(节点);
        if (身份.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
        if (身份.前提已变化) return {状态::前提已变化, {}, {}};
        if (身份.状态 != 基础结构操作状态::已完成) {
            if (!核同()) return {状态::前提已变化, {}, {}};
            要求(false);
        }
        要求(身份.信息 && 身份.信息->存在节点 == 节点
            && 有效(身份.信息->专属存在概念节点) && 身份.预期节点组.size() == 1);
        if (!合并(身份.预期节点组)) return {状态::前提已变化, {}, {}};
        新存在顶层特征定位信息 信息{节点, 身份.信息->专属存在概念节点, {}};
        std::set<稳定编码> 已见;
        for (const auto& 字段 : 保护.at(节点).结构.字段组) {
            if (字段.字段节点 != 实例特征字段) continue;
            const auto* 特征 = std::get_if<稳定编码>(&字段.内容);
            if (!特征 || !有效(*特征) || !已见.insert(*特征).second) {
                if (!核同()) return {状态::前提已变化, {}, {}};
                要求(false);
            }
            信息.顶层特征节点组.push_back(*特征);
        }
        std::sort(信息.顶层特征节点组.begin(), 信息.顶层特征节点组.end());
        const auto 概念 = 存在概念服务_.读取专属存在概念身份保护(
            信息.专属存在概念节点, 节点, 保护.at(节点));
        switch (概念.状态) {
        case 专属存在概念身份读取状态::资源失败: throw std::bad_alloc{};
        case 专属存在概念身份读取状态::提供者未就绪: return {状态::依赖未就绪, {}, {}};
        case 专属存在概念身份读取状态::前提已变化: return {状态::前提已变化, {}, {}};
        case 专属存在概念身份读取状态::已完成: break;
        case 专属存在概念身份读取状态::节点不存在:
        case 专属存在概念身份读取状态::结构不一致:
            if (!核同()) return {状态::前提已变化, {}, {}};
            要求(false);
            break;
        default: 要求(false);
        }
        要求(概念.专属概念节点 == 信息.专属存在概念节点 && 概念.对应存在节点 == 节点
            && !概念.身份保护.empty());
        if (!合并(概念.身份保护) || !核同()) return {状态::前提已变化, {}, {}};
        std::vector<基础联合节点快照> 完整保护;
        完整保护.reserve(保护.size());
        for (auto& [编码, 快照] : 保护) 完整保护.push_back(std::move(快照));
        return {状态::已读取, std::move(信息), std::move(完整保护)};
    } catch (const std::bad_alloc&) { return {状态::资源失败, {}, {}}; }
    catch (const std::length_error&) { return {状态::资源失败, {}, {}}; }
    catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取存在顶层特征定位保护",
            L"存在身份或顶层持有结构读取发生工程异常。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取存在顶层特征定位保护",
            L"存在身份或顶层持有结构读取发生未知工程异常。");
    }
}

基础结构自键读回 读取恢复服务存在结构(const 基础持久视图& 视图) {
    std::array<std::string_view, 存在结构自键组.size()> 标记{};
    for (std::size_t i = 0; i < 标记.size(); ++i)
        标记[i] = 存在结构自键组[i].标记;
    return 读取基础结构自键(视图, 标记);
}

std::pair<基础结构操作状态, 稳定编码> 读取恢复自我单例角色(const 基础持久视图& 视图) {
    using S = 基础结构操作状态;
    try {
        const auto 角色 = 读取基础结构自键(视图, 自我单例角色自键);
        if (角色.状态 != S::已完成) return {角色.状态, {}};
        const auto 存在 = 读取恢复服务存在结构(视图);
        if (存在.状态 != S::已完成) return {存在.状态, {}};
        const auto 键 = [&](const 稳定编码* 位置) { return 查找恢复存在结构键(存在, 位置); };
        const auto& 数据 = 视图.结构();
        const auto 引用 = 数据.查询字段(角色.节点组[0], 角色.节点组[1]);
        if (引用.empty()) return {S::节点不存在, {}};
        const auto* E = 引用.size() == 1 ? std::get_if<稳定编码>(&引用.front().内容) : nullptr;
        if (!E || !有效(*E) || *E == 角色.节点组[0] || *E == 角色.节点组[1])
            return {S::内部不一致, {}};
        const auto 类型 = 数据.查询字段(*E, 键(&节点类型字段));
        const auto 概念 = 数据.查询字段(*E, 键(&专属存在概念字段));
        const auto* C = 概念.size() == 1 ? std::get_if<稳定编码>(&概念.front().内容) : nullptr;
        if (类型.size() != 1 || 类型.front().内容 != 基础字段内容{键(&存在节点类型)}
            || !C || !有效(*C) || *C == *E || !数据.查询节点(*C)
            || !数据.查询字段(*E, 键(&存在清理中字段)).empty())
            return {S::内部不一致, {}};
        return {S::已完成, *E};
    } catch (const std::bad_alloc&) {
        return {S::资源失败, {}};
    } catch (const std::length_error&) {
        return {S::资源失败, {}};
    }
}

基础结构操作状态 核验恢复自我服务特征持有(const 基础持久视图& 视图,
    const 基础结构自键读回& 键组, 稳定编码 E, 稳定编码 F) {
    using S = 基础结构操作状态;
    if (!有效(E) || !有效(F) || E == F) return S::入口拒绝;
    if (键组.状态 != S::已完成) return 键组.状态;
    try {
        const auto 实际键组 = 读取恢复服务存在结构(视图);
        if (实际键组.状态 != S::已完成) return 实际键组.状态;
        if (键组.节点组 != 实际键组.节点组) return S::内部不一致;
        const auto 键 = [&](const 稳定编码* 位置) { return 查找恢复存在结构键(实际键组, 位置); };
        const auto& 数据 = 视图.结构();
        const auto 读取 = 数据.查询完整节点结构(E);
        if (读取.状态 != S::已完成) return 读取.状态;
        if (!读取.结构 || 读取.结构->节点.编码 != E) return S::内部不一致;
        const auto 类型 = 数据.查询字段(E, 键(&节点类型字段));
        if (类型.size() != 1 || 类型.front().内容 != 基础字段内容{键(&存在节点类型)}
            || !数据.查询字段(E, 键(&存在清理中字段)).empty())
            return S::内部不一致;
        const auto 概念 = 数据.查询字段(E, 键(&专属存在概念字段));
        const auto* C = 概念.size() == 1 ? std::get_if<稳定编码>(&概念.front().内容) : nullptr;
        if (!C || !有效(*C) || *C == E) return S::内部不一致;
        const auto 持有 = 数据.查询目标字段(F, 键(&实例特征字段));
        return 持有.size() == 1 && 持有.front().所属节点 == E ? S::已完成 : S::内部不一致;
    } catch (const std::bad_alloc&) {
        return S::资源失败;
    } catch (const std::length_error&) {
        return S::资源失败;
    }
}

基础结构操作状态 核验恢复外设父边特征无旧持有(const 基础持久视图& 视图,
    const 基础结构自键读回& 键组, 稳定编码 F) {
    using S = 基础结构操作状态;
    if (!有效(F)) return S::入口拒绝;
    if (键组.状态 != S::已完成) return 键组.状态;
    try {
        const auto 持有键 = 查找恢复存在结构键(键组, &实例特征字段);
        if (!有效(持有键)) return S::内部不一致;
        return 视图.结构().查询目标字段(F, 持有键).empty() ? S::已完成 : S::内部不一致;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
}

} // namespace 海中鱼巣
