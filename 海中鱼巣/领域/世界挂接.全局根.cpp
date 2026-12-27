#include "世界挂接.全局根.h"
#include "结构键.绑定.h"

#include "../核心/容错检查.h"

#include <algorithm>
#include <array>
#include <mutex>
#include <new>
#include <set>

namespace 海中鱼巣 {

稳定编码 全局根场景节点{};

namespace {

// 角色值与场景组成（3）、存在组成（2）等既有父子角色互不相同，
// 使场景与存在的父链过滤器不会把挂接边误读为组成或层级关系。
constexpr std::int64_t 世界类型登记关系角色 = 9101;
constexpr std::int64_t 世界根挂接关系角色 = 9102;
constexpr std::size_t 世界类型数 = static_cast<std::size_t>(世界类型登记键::抽象);
std::mutex 全局根互斥;
// 私有结构节点：只作字段键或类型值使用，不承载事实。
稳定编码 全局根类型字段{};
稳定编码 全局根类型{};
稳定编码 世界类型登记键字段{};
稳定编码 所属世界类型字段{};
std::array<稳定编码, 世界类型数> 世界类型节点{};

std::optional<std::size_t> 键序号(世界类型登记键 键) noexcept {
    const auto 值 = static_cast<std::int64_t>(键);
    if (值 < 1 || 值 > static_cast<std::int64_t>(世界类型数)) return std::nullopt;
    return static_cast<std::size_t>(值 - 1);
}

bool 节点存在(稳定编码 节点) {
    return 有效(节点) && 全局基础数据集.查询节点(节点).has_value();
}

std::optional<稳定编码> 唯一引用字段(稳定编码 节点, 稳定编码 字段, bool& 多项) {
    多项 = false;
    const auto 组 = 全局基础数据集.查询字段(节点, 字段);
    if (组.empty()) return std::nullopt;
    if (组.size() != 1) { 多项 = true; return std::nullopt; }
    const auto* 目标 = std::get_if<稳定编码>(&组.front().内容);
    if (!目标 || !节点存在(*目标)) { 多项 = true; return std::nullopt; }
    return *目标;
}

std::optional<std::int64_t> 唯一整数字段(const 基础数据集& 数据, 稳定编码 节点, 稳定编码 字段) {
    const auto 组 = 数据.查询字段(节点, 字段);
    if (组.size() != 1) return std::nullopt;
    const auto* 值 = std::get_if<基础值>(&组.front().内容);
    const auto* 数 = 值 ? std::get_if<std::int64_t>(&值->材料) : nullptr;
    return 数 ? std::optional<std::int64_t>{*数} : std::nullopt;
}

std::vector<基础外部关系> 角色出边(稳定编码 节点, std::int64_t 角色) {
    auto 组 = 全局基础数据集.查询源关系(节点, 基础外部关系类型::父子);
    std::erase_if(组, [&](const 基础外部关系& 边) { return 边.角色或顺序 != 角色; });
    return 组;
}

// 调用者持 全局根互斥。只核结构，不写入。
bool 全局根结构完整已加锁(
    稳定编码 根 = 全局根场景节点,
    const std::array<稳定编码, 世界类型数>& 类型表 = 世界类型节点) {
    if (!节点存在(根) || !节点存在(全局根类型字段) || !节点存在(全局根类型)
        || !节点存在(世界类型登记键字段) || !节点存在(所属世界类型字段)) return false;
    bool 多项 = false;
    const auto 类型 = 唯一引用字段(根, 全局根类型字段, 多项);
    if (!类型 || *类型 != 全局根类型) return false;
    for (const auto& 边 : 全局基础数据集.查询源关系(根, 基础外部关系类型::兄弟))
        if (有效(边.编码)) return false;
    for (const auto& 边 : 全局基础数据集.查询源关系(根, 基础外部关系类型::父子))
        if (边.角色或顺序 != 世界类型登记关系角色 && 边.角色或顺序 != 世界根挂接关系角色) return false;
    const auto 登记边 = 角色出边(根, 世界类型登记关系角色);
    if (登记边.size() != 世界类型数) return false;
    for (std::size_t i = 0; i < 世界类型数; ++i) {
        const auto 节点 = 类型表[i];
        if (!节点存在(节点)
            || 唯一整数字段(全局基础数据集, 节点, 世界类型登记键字段) != static_cast<std::int64_t>(i + 1))
            return false;
        if (std::count_if(登记边.begin(), 登记边.end(),
                [&](const 基础外部关系& 边) { return 边.目标节点 == 节点; }) != 1)
            return false;
    }
    return true;
}

// 调用者持 全局根互斥。读出全部挂接；发现同类型多根、类型字段缺失或错挂返回 false。
bool 读取挂接已加锁(std::vector<世界根挂接信息>& 输出,
    稳定编码 根 = 全局根场景节点,
    const std::array<稳定编码, 世界类型数>& 类型表 = 世界类型节点) {
    输出.clear();
    std::array<bool, 世界类型数> 已占{};
    std::set<稳定编码> 已挂;
    for (const auto& 边 : 角色出边(根, 世界根挂接关系角色)) {
        if (!节点存在(边.目标节点) || 边.目标节点 == 根
            || std::find(类型表.begin(), 类型表.end(), 边.目标节点) != 类型表.end()
            || !已挂.insert(边.目标节点).second) return false;
        bool 多项 = false;
        const auto 类型 = 唯一引用字段(边.目标节点, 所属世界类型字段, 多项);
        if (!类型) return false;
        const auto 位置 = std::find(类型表.begin(), 类型表.end(), *类型);
        if (位置 == 类型表.end()) return false;
        const auto 序号 = static_cast<std::size_t>(位置 - 类型表.begin());
        if (已占[序号]) return false;
        已占[序号] = true;
        输出.push_back({*类型, 边.目标节点, static_cast<std::int64_t>(序号 + 1)});
    }
    std::sort(输出.begin(), 输出.end(),
        [](const 世界根挂接信息& 左, const 世界根挂接信息& 右) { return 左.登记键 < 右.登记键; });
    return true;
}

全局根操作状态 映射追加状态(基础节点组追加状态 状态) noexcept {
    switch (状态) {
    case 基础节点组追加状态::已完成: return 全局根操作状态::已完成;
    case 基础节点组追加状态::资源失败: return 全局根操作状态::资源失败;
    default: return 全局根操作状态::结构不一致;
    }
}

[[noreturn]] void 全局根工程失败(const wchar_t* 入口, const wchar_t* 原因) noexcept {
    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, 入口, 原因);
}

} // namespace

全局根操作状态 世界挂接内部::定位既有世界根(世界类型登记键 键, 稳定编码& 根) noexcept {
    using S = 全局根操作状态;
    if (!键序号(键)) return S::入口拒绝;
    const auto 初始化 = 新_全局根类::初始化();
    if (初始化 != S::已完成 && 初始化 != S::无变化) return 初始化;
    const auto 读 = 新_全局根类::完整读回();
    if (读.状态 != S::已完成) return 读.状态;
    auto 候选 = 根;
    for (const auto& 项 : 读.挂接组) {
        if (项.登记键 != static_cast<std::int64_t>(键)) {
            if (候选 == 项.世界根节点) return S::结构不一致;
            continue;
        }
        if (有效(根) && 根 != 项.世界根节点) return S::结构不一致;
        候选 = 项.世界根节点;
    }
    根 = 候选;
    return S::已完成;
}

全局根操作状态 新_全局根类::初始化() noexcept {
    try {
        std::lock_guard 锁(全局根互斥);
        if (有效(全局根场景节点))
            return 全局根结构完整已加锁() ? 全局根操作状态::无变化 : 全局根操作状态::结构不一致;
        constexpr std::array<结构键内部::键定义, 4> 结构键{{
            {"HY-Ego/4200/全局根类型字段/v1", &全局根类型字段},
            {"HY-Ego/4200/全局根类型/v1", &全局根类型},
            {"HY-Ego/4200/世界类型登记键字段/v1", &世界类型登记键字段},
            {"HY-Ego/4200/所属世界类型字段/v1", &所属世界类型字段}
        }};
        using S = 全局根操作状态;
        if (!结构键内部::绑定字段键(全局基础数据集, 结构键)) return S::结构不一致;
        const auto 原根 = 全局基础数据集.查询字段引用节点结构(全局根类型, 全局根类型字段);
        if (原根.状态 == 基础结构操作状态::资源失败) return S::资源失败;
        if (原根.状态 != 基础结构操作状态::已完成
            || 原根.来源节点组.size() != 原根.引用字段组.size() || 原根.来源节点组.size() > 1)
            return S::结构不一致;
        if (!原根.来源节点组.empty()) {
            const auto 根 = 原根.来源节点组.front().节点.编码;
            const auto 登记 = 角色出边(根, 世界类型登记关系角色);
            if (登记.size() != 世界类型数) return S::结构不一致;
            std::array<稳定编码, 世界类型数> 本次{};
            for (const auto& 边 : 登记) {
                const auto 键 = 唯一整数字段(全局基础数据集, 边.目标节点, 世界类型登记键字段);
                if (!键 || *键 < 1 || *键 > static_cast<std::int64_t>(世界类型数)
                    || 边.目标节点 == 根) return S::结构不一致;
                auto& 槽 = 本次[static_cast<std::size_t>(*键 - 1)];
                if (有效(槽)) return S::结构不一致;
                槽 = 边.目标节点;
            }
            std::vector<世界根挂接信息> 挂接;
            if (!全局根结构完整已加锁(根, 本次) || !读取挂接已加锁(挂接, 根, 本次)) return S::结构不一致;
            世界类型节点 = 本次;
            全局根场景节点 = 根;
            return S::无变化;
        }
        基础节点组追加请求 请求;
        请求.新节点组.push_back({{{全局根类型字段, 基础组内字段内容{全局根类型}}}});
        for (std::size_t i = 0; i < 世界类型数; ++i) {
            请求.新节点组.push_back({{{世界类型登记键字段,
                基础组内字段内容{基础值{static_cast<std::int64_t>(i + 1)}}}}});
            请求.追加外部关系组.push_back({基础组内节点引用{0}, 基础组内节点引用{i + 1},
                基础外部关系类型::父子, 世界类型登记关系角色});
        }
        const auto 结果 = 全局基础数据集.原子追加节点组(请求);
        if (结果.状态 != 基础节点组追加状态::已完成) return 映射追加状态(结果.状态);
        if (结果.新节点组.size() != 世界类型数 + 1)
            全局根工程失败(L"全局根初始化", L"原子追加回执节点数与请求不符。");
        全局根场景节点 = 结果.新节点组[0];
        for (std::size_t i = 0; i < 世界类型数; ++i) 世界类型节点[i] = 结果.新节点组[i + 1];
        if (!全局根结构完整已加锁())
            全局根工程失败(L"全局根初始化", L"全局根与世界类型登记发布后读回不符。");
        return 全局根操作状态::已完成;
    } catch (const std::bad_alloc&) {
        return 全局根操作状态::资源失败;
    } catch (...) {
        全局根工程失败(L"全局根初始化", L"全局根初始化发生未预期工程异常。");
    }
}

全局根操作状态 新_全局根类::挂接世界根(世界类型登记键 键, 稳定编码 世界根) noexcept {
    try {
        const auto 序号 = 键序号(键);
        std::lock_guard 锁(全局根互斥);
        if (!序号 || !有效(全局根场景节点) || !节点存在(世界根))
            return 全局根操作状态::入口拒绝;
        if (!全局根结构完整已加锁()) return 全局根操作状态::结构不一致;
        const auto 类型节点 = 世界类型节点[*序号];
        std::vector<世界根挂接信息> 现有;
        if (!读取挂接已加锁(现有)) return 全局根操作状态::结构不一致;
        for (const auto& 项 : 现有) {
            if (项.世界根节点 == 世界根)
                return 项.世界类型节点 == 类型节点
                    ? 全局根操作状态::无变化 : 全局根操作状态::结构不一致;
            if (项.世界类型节点 == 类型节点) return 全局根操作状态::结构不一致;
        }
        // 未挂接的根不得已带所属世界类型字段（否则是半结构或被其它路径写入）。
        if (!全局基础数据集.查询字段(世界根, 所属世界类型字段).empty())
            return 全局根操作状态::结构不一致;
        基础节点组追加请求 请求;
        请求.追加字段组.push_back({世界根, 所属世界类型字段, 基础组内字段内容{类型节点}});
        请求.追加外部关系组.push_back({全局根场景节点, 世界根,
            基础外部关系类型::父子, 世界根挂接关系角色});
        // 只读预期引用的宿主、字段键与对端节点须同时列入节点组（基础数据集规范化只读预期）。
        请求.只读预期.节点组.push_back({世界根});
        请求.只读预期.节点组.push_back({所属世界类型字段});
        请求.只读预期.节点组.push_back({全局根场景节点});
        请求.只读预期.字段集合组.push_back({世界根, 所属世界类型字段, {}, {}});
        请求.只读预期.外部关系集合组.push_back({全局根场景节点, true,
            基础外部关系类型::父子, 世界根挂接关系角色, 世界根, {}});
        // 追加字段宿主（世界根）与外部关系两端（全局根、世界根）须带联合快照；字段引用的世界类型节点列入只读节点组。
        {
            const auto 宿主 = 全局基础数据集.查询节点组完整结构({全局根场景节点, 世界根});
            if (宿主.状态 != 基础结构操作状态::已完成 || 宿主.节点组.size() != 2) return 全局根操作状态::结构不一致;
            for (const auto& 项 : 宿主.节点组) {
                if (!项.快照) return 全局根操作状态::结构不一致;
                请求.预期联合节点组.push_back(*项.快照);
            }
            请求.只读预期.节点组.push_back({类型节点});
        }
        const auto 结果 = 全局基础数据集.原子追加节点组(请求);
        if (结果.状态 != 基础节点组追加状态::已完成) return 映射追加状态(结果.状态);
        std::vector<世界根挂接信息> 读回;
        if (!读取挂接已加锁(读回)
            || std::count(读回.begin(), 读回.end(),
                世界根挂接信息{类型节点, 世界根, static_cast<std::int64_t>(*序号 + 1)}) != 1)
            全局根工程失败(L"世界根挂接", L"世界根挂接发布后读回不符。");
        return 全局根操作状态::已完成;
    } catch (const std::bad_alloc&) {
        return 全局根操作状态::资源失败;
    } catch (...) {
        全局根工程失败(L"世界根挂接", L"世界根挂接发生未预期工程异常。");
    }
}

std::optional<稳定编码> 新_全局根类::查询世界根(世界类型登记键 键) noexcept {
    const auto 读回 = 完整读回();
    if (读回.状态 != 全局根操作状态::已完成) return std::nullopt;
    for (const auto& 项 : 读回.挂接组)
        if (项.登记键 == static_cast<std::int64_t>(键)) return 项.世界根节点;
    return std::nullopt;
}

全局根读回结果 新_全局根类::完整读回(std::vector<基础联合节点快照>* 保护) noexcept {
    全局根读回结果 结果;
    try {
        std::lock_guard 锁(全局根互斥);
        if (!有效(全局根场景节点)) return 结果;
        if (!全局根结构完整已加锁() || !读取挂接已加锁(结果.挂接组)) {
            结果.挂接组.clear();
            结果.状态 = 全局根操作状态::结构不一致;
            return 结果;
        }
        if (保护) {
            std::set<稳定编码> ids{全局根场景节点,全局根类型字段,全局根类型,世界类型登记键字段,所属世界类型字段};
            ids.insert(世界类型节点.begin(),世界类型节点.end());
            for (const auto& g : 结果.挂接组) ids.insert(g.世界根节点);
            auto batch = 全局基础数据集.查询节点组完整结构({ids.begin(),ids.end()});
            if (batch.状态 != 基础结构操作状态::已完成) {
                return {batch.状态 == 基础结构操作状态::资源失败
                    ? 全局根操作状态::资源失败 : 全局根操作状态::结构不一致};
            }
            std::vector<基础联合节点快照> proof;
            for (auto& i : batch.节点组) {
                if (!i.快照) return {全局根操作状态::结构不一致};
                proof.push_back(std::move(*i.快照));
            }
            std::vector<世界根挂接信息> 再读;
            if (proof.size() != ids.size() || !全局根结构完整已加锁()
                || !读取挂接已加锁(再读) || 再读 != 结果.挂接组) return {全局根操作状态::结构不一致};
            const auto check = 全局基础数据集.核验联合节点预期(proof);
            if (check != 基础节点组追加状态::已完成) return {映射追加状态(check)};
            *保护 = std::move(proof);
        }
        结果.全局根节点 = 全局根场景节点;
        结果.状态 = 全局根操作状态::已完成;
        return 结果;
    } catch (const std::bad_alloc&) {
        结果 = {};
        结果.状态 = 全局根操作状态::资源失败;
        return 结果;
    } catch (...) {
        全局根工程失败(L"全局根读回", L"全局根读回发生未预期工程异常。");
    }
}

} // namespace 海中鱼巣
