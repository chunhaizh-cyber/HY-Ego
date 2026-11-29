#include "新_动态类.h"
#include "../核心/容错检查.h"
#include "../核心/基础数据集.持久运行包.h"
#include <stdexcept>
#include "新_存在类.h"
#include "新_词类.h"
#include "新_语言类.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <limits>
#include <map>
#include <mutex>
#include <set>
#include <span>
#include <string_view>
#include <thread>
#include <type_traits>

namespace 海中鱼巣 {
namespace {

std::optional<稳定编码> 读取状态特征类型根(
    const 新状态信息& 状态, const 概念_特征类& 概念服务) noexcept {
    const auto 定位 = 概念服务.比较单特征概念(
        状态.特征类型概念节点, 状态.特征类型概念节点);
    if (定位.状态 != 特征概念规则状态::已完成 || !定位.特征类型根
        || !概念服务.获取特征概念(*定位.特征类型根)) return std::nullopt;
    return 定位.特征类型根;
}

std::recursive_mutex 新动态互斥;
// 只在该owner互斥内访问；阻止recursive_mutex允许的同线程重复准备/旧写口重入。
const void* 动态活动计数准备 = nullptr;
void 核对动态计数写入无准备() noexcept {
    if (动态活动计数准备)
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"动态计数写入", L"同线程不能在活动共同准备中再次修改计数");
}


稳定编码 动态节点类型字段{};
稳定编码 动态节点类型{};
稳定编码 动态种类字段{};
稳定编码 动态主题存在字段{};
稳定编码 动态状态项字段{};
稳定编码 动态状态项节点类型{};
稳定编码 动态状态项顺序字段{};
稳定编码 动态状态节点字段{};
稳定编码 动态概念字段{};
稳定编码 动态被引用次数字段{};

struct 动态结构自键 final {
    std::string_view 标记;
    稳定编码* 节点;
};

constexpr std::array<动态结构自键, 10> 原子动态自键组{{
    {"HY-Ego/4211/动态节点类型字段/v1", &动态节点类型字段},
    {"HY-Ego/4211/动态节点类型/v1", &动态节点类型},
    {"HY-Ego/4211/动态种类字段/v1", &动态种类字段},
    {"HY-Ego/4211/动态主题存在字段/v1", &动态主题存在字段},
    {"HY-Ego/4211/动态状态项字段/v1", &动态状态项字段},
    {"HY-Ego/4211/动态状态项节点类型/v1", &动态状态项节点类型},
    {"HY-Ego/4211/动态状态项顺序字段/v1", &动态状态项顺序字段},
    {"HY-Ego/4211/动态状态节点字段/v1", &动态状态节点字段},
    {"HY-Ego/4211/动态概念字段/v1", &动态概念字段},
    {"HY-Ego/4211/动态被引用次数字段/v1", &动态被引用次数字段},
}};
constexpr std::string_view 动态首次形成UTC标记 = "HY-Ego/4211/动态首次形成UTC字段/v1";

std::array<基础组内初始字段, 7> 首次数量动态字段(const 新候选首次数量动态结构& 结构,
    稳定编码 窗口, 基础组内字段内容 前项, 基础组内字段内容 后项, std::int64_t 首次形成UTC,
    std::int64_t 引用次数) {
    const auto& 键 = 结构.键;
    return {{{键[0], 键[1]}, {键[2], 基础值{static_cast<std::int64_t>(新动态种类::原子)}},
        {键[3], 窗口}, {键[4], std::move(前项)}, {键[4], std::move(后项)},
        {键[9], 基础值{引用次数}}, {结构.首次形成UTC键, 基础值{首次形成UTC}}}};
}

std::array<基础组内初始字段, 3> 首次数量状态项字段(const 新候选首次数量动态结构& 结构,
    std::int64_t 顺序, 基础组内字段内容 状态) {
    const auto& 键 = 结构.键;
    return {{{键[0], 键[5]}, {键[6], 基础值{顺序}}, {键[7], std::move(状态)}}};
}

bool 是数量状态对(const 新候选首次数量状态输入& 输入, const 新候选首次数量状态草案& 状态) noexcept {
    const auto& 发生 = 输入.发生;
    return 有效(发生.窗口) && 有效(发生.场景) && 有效(发生.原消息)
        && 有效(输入.数量特征) && 有效(输入.类型根) && 有效(输入.最终父概念)
        && 有效(状态.前状态) && 输入.数量特征 == 状态.数量特征
        && 状态.前事实时间.语义 == 新状态时间语义::实例绝对UTC && 状态.前事实时间.纳秒 >= 0
        && 状态.后事实时间 == 发生.事实时间 && 状态.后事实时间.语义 == 新状态时间语义::实例绝对UTC
        && 状态.后事实时间.纳秒 > 状态.前事实时间.纳秒 && 状态.后首次形成UTC >= 0;
}

bool 首次数量请求字段相符(const 基础组内新节点& 节点, std::span<const 基础组内初始字段> 预期) {
    if (节点.自键标记 || 节点.待解析U64字段 || 节点.字段组.size() != 预期.size()) return false;
    return std::ranges::all_of(预期, [&](const auto& 应有) {
        return std::ranges::count_if(节点.字段组, [&](const auto& 实际) {
            if (实际.字段节点 != 应有.字段节点) return false;
            return std::visit([&](const auto& 内容) {
                using T = std::decay_t<decltype(内容)>;
                const auto* 读回 = std::get_if<T>(&实际.内容);
                if constexpr (std::is_same_v<T, 基础组内节点引用>) return 读回 && 读回->索引 == 内容.索引;
                else return 读回 && *读回 == 内容;
            }, 应有.内容);
        }) == 1;
    });
}

bool 首次数量候选字段相符(const 基础节点结构& 节点, std::span<const 基础组内初始字段> 预期) {
    if (节点.字段组.size() != 预期.size()) return false;
    return std::ranges::all_of(预期, [&](const auto& 应有) {
        return std::ranges::count_if(节点.字段组, [&](const auto& 实际) {
            if (实际.所属节点 != 节点.节点.编码 || !有效(实际.编码) || 实际.字段节点 != 应有.字段节点)
                return false;
            return std::visit([&](const auto& 内容) {
                using T = std::decay_t<decltype(内容)>;
                if constexpr (std::is_same_v<T, 基础组内节点引用>) return false;
                else return 实际.内容 == 基础字段内容{内容};
            }, 应有.内容);
        }) == 1;
    });
}

std::size_t 首次数量请求槽引用数(const 基础节点组追加请求& 请求, 基础组内节点引用 目标) {
    const auto 指向目标 = [&](const auto& 内容) {
        const auto* 槽 = std::get_if<基础组内节点引用>(&内容);
        return 槽 && 槽->索引 == 目标.索引;
    };
    std::size_t 总数 = 0;
    for (const auto& 字段 : 请求.追加字段组) 总数 += 指向目标(字段.内容);
    for (const auto& 节点 : 请求.新节点组) {
        for (const auto& 字段 : 节点.字段组) 总数 += 指向目标(字段.内容);
        if (节点.待解析U64字段)
            for (const auto& 元素 : 节点.待解析U64字段->元素组) 总数 += 指向目标(元素);
    }
    for (const auto& 边 : 请求.追加外部关系组) 总数 += 指向目标(边.源节点) + 指向目标(边.目标节点);
    return 总数;
}

稳定编码 复合时间项字段{};
稳定编码 复合时间项节点类型{};
稳定编码 复合前状态字段{};
稳定编码 复合后状态字段{};
稳定编码 复合前特征类型字段{};
稳定编码 复合后特征类型字段{};
稳定编码 复合二次特征类型字段{};
稳定编码 复合结果值域字段{};
稳定编码 复合时间差字段{};
稳定编码 动作定义字段{};
稳定编码 动作来源字段{};
稳定编码 动作目标存在字段{};
稳定编码 动作目标词条字段{};
稳定编码 动作语言输入材料字段{};
稳定编码 动作目标种类字段{};
稳定编码 动作目标任务字段{};
稳定编码 动作目标虚拟存在字段{};
稳定编码 动作目标特征字段{};
稳定编码 动作目标状态特征字段{};
稳定编码 动作目标方法字段{}; // METHOD-LEARN-STATE：方法虚拟存在目标的方法引用。
稳定编码 动作时间语义字段{};
稳定编码 动作时间纳秒字段{};
稳定编码 动作已概念化字段{}, 动作冻结能力字段{}, 动作冻结抽象方法字段{};
稳定编码 动作冻结能力类别字段{};

constexpr std::array<动态结构自键, 26> 复合与动作动态自键组{{
    {"HY-Ego/4211/复合时间项字段/v1", &复合时间项字段},
    {"HY-Ego/4211/复合时间项节点类型/v1", &复合时间项节点类型},
    {"HY-Ego/4211/复合前状态字段/v1", &复合前状态字段},
    {"HY-Ego/4211/复合后状态字段/v1", &复合后状态字段},
    {"HY-Ego/4211/复合前特征类型字段/v1", &复合前特征类型字段},
    {"HY-Ego/4211/复合后特征类型字段/v1", &复合后特征类型字段},
    {"HY-Ego/4211/复合二次特征类型字段/v1", &复合二次特征类型字段},
    {"HY-Ego/4211/复合结果值域字段/v1", &复合结果值域字段},
    {"HY-Ego/4211/复合时间差字段/v1", &复合时间差字段},
    {"HY-Ego/4211/动作定义字段/v1", &动作定义字段},
    {"HY-Ego/4211/动作来源字段/v1", &动作来源字段},
    {"HY-Ego/4211/动作目标存在字段/v1", &动作目标存在字段},
    {"HY-Ego/4211/动作目标词条字段/v1", &动作目标词条字段},
    {"HY-Ego/4211/动作语言输入材料字段/v1", &动作语言输入材料字段},
    {"HY-Ego/4211/动作目标种类字段/v1", &动作目标种类字段},
    {"HY-Ego/4211/动作目标任务字段/v1", &动作目标任务字段},
    {"HY-Ego/4211/动作目标虚拟存在字段/v1", &动作目标虚拟存在字段},
    {"HY-Ego/4211/动作目标特征字段/v1", &动作目标特征字段},
    {"HY-Ego/4211/动作目标状态特征字段/v1", &动作目标状态特征字段},
    {"HY-Ego/4211/动作目标方法字段/v1", &动作目标方法字段},
    {"HY-Ego/4211/动作时间语义字段/v1", &动作时间语义字段},
    {"HY-Ego/4211/动作时间纳秒字段/v1", &动作时间纳秒字段},
    {"HY-Ego/4211/动作已概念化字段/v1", &动作已概念化字段},
    {"HY-Ego/4211/动作冻结能力字段/v1", &动作冻结能力字段},
    {"HY-Ego/4211/动作冻结抽象方法字段/v1", &动作冻结抽象方法字段},
    {"HY-Ego/4211/动作冻结能力类别字段/v1", &动作冻结能力类别字段},
}};

constexpr auto 完整动态自键组 = [] {
    std::array<动态结构自键, 原子动态自键组.size() + 复合与动作动态自键组.size()> 组{};
    std::ranges::copy(原子动态自键组, 组.begin());
    std::ranges::copy(复合与动作动态自键组, 组.begin() + 原子动态自键组.size());
    return 组;
}();

基础结构自键读回 读取恢复完整动态结构(const 基础持久视图& 视图) {
    using S = 基础结构操作状态;
    const auto 扩展 = 新_动态类::读取恢复复合与动作持久结构(视图);
    if (扩展.状态 != S::已完成) return {扩展.状态};
    auto 原子 = 新_动态类::读取恢复原子持久结构(视图);
    if (原子.状态 != S::已完成) return 原子;
    for (const auto 节点 : 扩展.节点组)
        if (std::ranges::find(原子.节点组, 节点) != 原子.节点组.end()) return {S::内部不一致};
    原子.节点组.insert(原子.节点组.end(), 扩展.节点组.begin(), 扩展.节点组.end());
    return 原子;
}

bool 节点仍存在(稳定编码 节点) noexcept {
    return 有效(节点) && 全局基础数据集.查询节点(节点).has_value();
}

std::int64_t 计算饱和时间差(
    std::int64_t 前纳秒, std::int64_t 后纳秒) noexcept {
    const auto 最小 = (std::numeric_limits<std::int64_t>::min)();
    const auto 最大 = (std::numeric_limits<std::int64_t>::max)();
    if (前纳秒 < 0 && 后纳秒 > 最大 + 前纳秒) return 最大;
    if (前纳秒 > 0 && 后纳秒 < 最小 + 前纳秒) return 最小;
    return 后纳秒 - 前纳秒;
}

bool 结构已初始化() noexcept {
    return std::ranges::all_of(完整动态自键组, [](const auto& 项) { return 有效(*项.节点); });
}

bool 结构仍存在() noexcept {
    return std::ranges::all_of(完整动态自键组, [](const auto& 项) { return 节点仍存在(*项.节点); });
}

std::optional<稳定编码> 读取唯一节点字段(
    稳定编码 节点, 稳定编码 字段) {
    const auto 字段组 = 全局基础数据集.查询字段(节点, 字段);
    if (字段组.size() != 1) return std::nullopt;
    const auto* 目标 = std::get_if<稳定编码>(&字段组.front().内容);
    return 目标 && 节点仍存在(*目标)
        ? std::optional<稳定编码>{*目标} : std::nullopt;
}

std::optional<std::pair<稳定编码, std::int64_t>> 读取唯一I64字段(
    稳定编码 节点, 稳定编码 字段) {
    const auto 字段组 = 全局基础数据集.查询字段(节点, 字段);
    if (字段组.size() != 1) return std::nullopt;
    const auto* 值 = std::get_if<基础值>(&字段组.front().内容);
    if (!值) return std::nullopt;
    const auto* I64 = std::get_if<std::int64_t>(&值->材料);
    return I64
        ? std::optional<std::pair<稳定编码, std::int64_t>>{
            std::pair{字段组.front().编码, *I64}}
        : std::nullopt;
}

struct 已建状态引用 final {
    稳定编码 节点;
    std::vector<稳定编码> 字段组;
    std::optional<稳定编码> 持有字段;
};

void 清理状态引用组(std::vector<已建状态引用>& 引用组) noexcept {
    for (auto 位置 = 引用组.rbegin(); 位置 != 引用组.rend(); ++位置) {
        if (位置->持有字段) (void)全局基础数据集.删除字段(*位置->持有字段);
        for (auto 字段 = 位置->字段组.rbegin(); 字段 != 位置->字段组.rend(); ++字段) {
            (void)全局基础数据集.删除字段(*字段);
        }
        (void)全局基础数据集.删除节点(位置->节点);
    }
}

std::optional<std::vector<已建状态引用>> 建立状态引用组(
    const std::vector<稳定编码>& 状态节点组) {
    std::vector<已建状态引用> 结果;
    for (std::size_t i = 0; i < 状态节点组.size(); ++i) {
        已建状态引用 已建;
        已建.节点 = 全局基础数据集.新建节点();
        if (!有效(已建.节点)) {
            清理状态引用组(结果);
            return std::nullopt;
        }
        auto 记录 = [&](稳定编码 字段) {
            if (!有效(字段)) return false;
            已建.字段组.push_back(字段);
            return true;
        };
        const bool 完整 =
            记录(全局基础数据集.添加字段节点(
                已建.节点, 动态节点类型字段, 动态状态项节点类型))
            && 记录(全局基础数据集.添加字段值(
                已建.节点, 动态状态项顺序字段,
                基础值{static_cast<std::int64_t>(i)}))
            && 记录(全局基础数据集.添加字段节点(
                已建.节点, 动态状态节点字段, 状态节点组[i]));
        结果.push_back(std::move(已建));
        if (!完整) {
            清理状态引用组(结果);
            return std::nullopt;
        }
    }
    return 结果;
}

std::optional<std::vector<稳定编码>> 读取有序状态组(稳定编码 动态节点) {
    std::vector<std::pair<std::int64_t, 稳定编码>> 排序项;
    for (const auto& 持有 : 全局基础数据集.查询字段(
        动态节点, 动态状态项字段)) {
        const auto* 项节点 = std::get_if<稳定编码>(&持有.内容);
        if (!项节点 || !节点仍存在(*项节点)) return std::nullopt;
        const auto 类型 = 读取唯一节点字段(*项节点, 动态节点类型字段);
        const auto 顺序 = 读取唯一I64字段(*项节点, 动态状态项顺序字段);
        const auto 状态 = 读取唯一节点字段(*项节点, 动态状态节点字段);
        if (!类型 || *类型 != 动态状态项节点类型
            || !顺序 || 顺序->second < 0 || !状态) return std::nullopt;
        排序项.push_back({顺序->second, *状态});
    }
    std::sort(排序项.begin(), 排序项.end(), [](const auto& 左, const auto& 右) {
        return 左.first < 右.first;
    });
    std::vector<稳定编码> 结果;
    结果.reserve(排序项.size());
    for (std::size_t i = 0; i < 排序项.size(); ++i) {
        if (排序项[i].first != static_cast<std::int64_t>(i)) return std::nullopt;
        结果.push_back(排序项[i].second);
    }
    return 结果;
}

std::vector<稳定编码> 读取复合成员组(稳定编码 动态节点) {
    std::vector<稳定编码> 结果;
    for (const auto& 关系 : 全局基础数据集.查询源关系(
        动态节点, 基础外部关系类型::父子)) {
        if (关系.角色或顺序 == 新复合动态成员关系角色) {
            结果.push_back(关系.目标节点);
        }
    }
    std::sort(结果.begin(), 结果.end());
    if (std::adjacent_find(结果.begin(), 结果.end()) != 结果.end()) {
        return {};
    }
    return 结果;
}

std::optional<新动作结果关系类型> 读取动作结果关系类型(
    std::int64_t 角色) noexcept {
    if (角色 == 新动作导致变化关系角色) {
        return 新动作结果关系类型::导致变化;
    }
    if (角色 == 新动作观察取得关系角色) {
        return 新动作结果关系类型::观察取得;
    }
    return std::nullopt;
}

std::int64_t 动作结果关系角色(新动作结果关系类型 类型) noexcept {
    return 类型 == 新动作结果关系类型::观察取得
        ? 新动作观察取得关系角色 : 新动作导致变化关系角色;
}

std::optional<std::vector<新动作结果关联>> 读取动作结果组(
    稳定编码 动作动态节点) {
    std::vector<新动作结果关联> 结果;
    std::set<std::pair<std::int64_t, std::uint64_t>> 唯一关系;
    for (const auto& 关系 : 全局基础数据集.查询源关系(
        动作动态节点, 基础外部关系类型::父子)) {
        const auto 类型 = 读取动作结果关系类型(关系.角色或顺序);
        if (!类型 || !节点仍存在(关系.目标节点)
            || !唯一关系.insert({关系.角色或顺序, 关系.目标节点.值}).second) {
            return std::nullopt;
        }
        结果.push_back({*类型, 关系.目标节点});
    }
    std::sort(结果.begin(), 结果.end(), [](const auto& 左, const auto& 右) {
        if (左.类型 != 右.类型) {
            return static_cast<std::int64_t>(左.类型)
                < static_cast<std::int64_t>(右.类型);
        }
        return 左.结果动态节点 < 右.结果动态节点;
    });
    return 结果;
}

struct 已建复合时间项 final {
    稳定编码 节点;
    std::vector<稳定编码> 字段组;
    std::optional<稳定编码> 持有字段;
};

void 清理复合时间项组(std::vector<已建复合时间项>& 项组) noexcept {
    for (auto 位置 = 项组.rbegin(); 位置 != 项组.rend(); ++位置) {
        if (位置->持有字段) (void)全局基础数据集.删除字段(*位置->持有字段);
        for (auto 字段 = 位置->字段组.rbegin(); 字段 != 位置->字段组.rend(); ++字段) {
            (void)全局基础数据集.删除字段(*字段);
        }
        (void)全局基础数据集.删除节点(位置->节点);
    }
}

std::optional<std::vector<已建复合时间项>> 建立复合时间项组(
    const std::vector<新动态跨特征时间项>& 时间组) {
    std::vector<已建复合时间项> 结果;
    for (const auto& 时间 : 时间组) {
        已建复合时间项 已建{全局基础数据集.新建节点(), {}};
        if (!有效(已建.节点)) {
            清理复合时间项组(结果);
            return std::nullopt;
        }
        auto 记节点 = [&](稳定编码 字段, 稳定编码 目标) {
            const auto 关系 = 全局基础数据集.添加字段节点(已建.节点, 字段, 目标);
            if (!有效(关系)) return false;
            已建.字段组.push_back(关系);
            return true;
        };
        auto 记值 = [&](稳定编码 字段, std::int64_t 值) {
            const auto 关系 = 全局基础数据集.添加字段值(
                已建.节点, 字段, 基础值{值});
            if (!有效(关系)) return false;
            已建.字段组.push_back(关系);
            return true;
        };
        const bool 完整 = 记节点(动态节点类型字段, 复合时间项节点类型)
            && 记节点(复合前状态字段, 时间.前状态节点)
            && 记节点(复合后状态字段, 时间.后状态节点)
            && 记节点(复合前特征类型字段, 时间.前特征类型概念节点)
            && 记节点(复合后特征类型字段, 时间.后特征类型概念节点)
            && 记节点(复合二次特征类型字段, 时间.二次特征类型概念节点)
            && 记节点(复合结果值域字段, 时间.结果值域概念节点)
            && 记值(复合时间差字段, 时间.时间差纳秒);
        结果.push_back(std::move(已建));
        if (!完整) {
            清理复合时间项组(结果);
            return std::nullopt;
        }
    }
    return 结果;
}

std::optional<std::vector<新动态跨特征时间项>> 读取复合时间组(
    稳定编码 动态节点) {
    std::vector<新动态跨特征时间项> 结果;
    for (const auto& 持有 : 全局基础数据集.查询字段(
        动态节点, 复合时间项字段)) {
        const auto* 项节点 = std::get_if<稳定编码>(&持有.内容);
        if (!项节点 || !节点仍存在(*项节点)) return std::nullopt;
        const auto 类型 = 读取唯一节点字段(*项节点, 动态节点类型字段);
        const auto 前状态 = 读取唯一节点字段(*项节点, 复合前状态字段);
        const auto 后状态 = 读取唯一节点字段(*项节点, 复合后状态字段);
        const auto 前类型 = 读取唯一节点字段(*项节点, 复合前特征类型字段);
        const auto 后类型 = 读取唯一节点字段(*项节点, 复合后特征类型字段);
        const auto 二次类型 = 读取唯一节点字段(*项节点, 复合二次特征类型字段);
        const auto 值域 = 读取唯一节点字段(*项节点, 复合结果值域字段);
        const auto 时间差 = 读取唯一I64字段(*项节点, 复合时间差字段);
        if (!类型 || *类型 != 复合时间项节点类型 || !前状态 || !后状态
            || !前类型 || !后类型 || !二次类型 || !值域 || !时间差) {
            return std::nullopt;
        }
        结果.push_back({*前状态, *后状态, *前类型, *后类型,
            *二次类型, *值域, 时间差->second});
    }
    std::sort(结果.begin(), 结果.end(), [](const auto& 左, const auto& 右) {
        if (左.前状态节点 != 右.前状态节点) {
            return 左.前状态节点 < 右.前状态节点;
        }
        return 左.后状态节点 < 右.后状态节点;
    });
    return 结果;
}

std::vector<稳定编码> 查询全部动态节点() {
    std::vector<稳定编码> 结果;
    for (const auto& 字段 : 全局基础数据集.查询目标字段(
        动态节点类型, 动态节点类型字段)) {
        if (节点仍存在(字段.所属节点)) 结果.push_back(字段.所属节点);
    }
    std::sort(结果.begin(), 结果.end());
    结果.erase(std::unique(结果.begin(), 结果.end()), 结果.end());
    return 结果;
}

void 清理动态基础字段(
    稳定编码 动态节点,
    const std::vector<稳定编码>& 已写字段,
    std::vector<已建状态引用>& 状态引用组) noexcept {
    for (auto 字段 = 已写字段.rbegin(); 字段 != 已写字段.rend(); ++字段) {
        (void)全局基础数据集.删除字段(*字段);
    }
    清理状态引用组(状态引用组);
    (void)全局基础数据集.删除节点(动态节点);
}

} // namespace

新_动态类::新_动态类(
    新_状态类& 状态服务,
    概念_动态类& 动态概念服务,
    const 概念_特征类& 特征概念服务) noexcept
    : 状态服务_(状态服务), 动态概念服务_(动态概念服务),
      特征概念服务_(特征概念服务) {}

新_动态类::新_动态类(
    新_状态类& 状态服务,
    概念_动态类& 动态概念服务,
    新_存在类& 存在服务,
    新_二次特征类& 二次特征服务,
    const 概念_特征类& 特征概念服务) noexcept
    : 状态服务_(状态服务),
      动态概念服务_(动态概念服务),
      特征概念服务_(特征概念服务),
      存在服务_(&存在服务),
      二次特征服务_(&二次特征服务) {}

bool 新_动态类::初始化() noexcept {
    try {
        std::lock_guard 锁(新动态互斥);
        if (const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集)) {
            const auto 视图 = 会话->读取();
            return 视图 && 状态服务_.初始化() && 动态概念服务_.初始化()
                && 核验持久结构自键(*视图, true) == 基础结构操作状态::已完成
                && 会话->读取() == 视图;
        }
        if (!状态服务_.初始化() || !动态概念服务_.初始化()) return false;
        if (结构已初始化()) return 结构仍存在();
        return std::ranges::all_of(完整动态自键组, [](const auto& 项) {
            if (!有效(*项.节点)) *项.节点 = 全局基础数据集.新建节点();
            return 节点仍存在(*项.节点);
        });
    } catch (...) {
        return false;
    }
}
基础结构操作状态 新_动态类::发表已初始化原子持久自键() noexcept {
    using S = 基础结构操作状态;
    try {
        std::lock_guard 锁(新动态互斥);
        if (基础持久运行包::读取已绑定会话(全局基础数据集)) return S::入口拒绝;
        if (!结构仍存在()) return S::内部不一致;
        std::array<基础自键定义, 原子动态自键组.size()> 定义{};
        for (std::size_t i = 0; i < 定义.size(); ++i) {
            const auto& 项 = 原子动态自键组[i];
            定义[i] = {项.标记, *项.节点};
        }
        return 发表基础结构自键(全局基础数据集, 定义);
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::内部不一致; }
}

基础结构自键读回 新_动态类::读取恢复原子持久结构(const 基础持久视图& 视图) noexcept {
    using S = 基础结构操作状态;
    try {
        std::array<std::string_view, 原子动态自键组.size()> 标记{};
        for (std::size_t i = 0; i < 标记.size(); ++i) 标记[i] = 原子动态自键组[i].标记;
        auto 读回 = 读取基础结构自键(视图, 标记);
        if (读回.状态 != S::节点不存在) return 读回;
        const bool 有标记 = std::ranges::any_of(标记, [&](std::string_view 项) {
            return !视图.查询自键标记(项).empty();
        });
        return {有标记 ? S::内部不一致 : S::节点不存在};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::内部不一致}; }
}

基础结构操作状态 新_动态类::发表已初始化完整持久自键() noexcept {
    using S = 基础结构操作状态;
    try {
        std::lock_guard 锁(新动态互斥);
        if (基础持久运行包::读取已绑定会话(全局基础数据集)) return S::入口拒绝;
        if (!结构仍存在()) return S::内部不一致;
        std::array<基础自键定义, 复合与动作动态自键组.size()> 定义{};
        std::ranges::transform(复合与动作动态自键组, 定义.begin(), [](const auto& 项) {
            return 基础自键定义{项.标记, *项.节点};
        });
        return 发表基础结构自键(全局基础数据集, 定义);
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::内部不一致; }
}

基础结构自键读回 新_动态类::读取恢复复合与动作持久结构(const 基础持久视图& 视图) noexcept {
    using S = 基础结构操作状态;
    try {
        std::array<std::string_view, 复合与动作动态自键组.size()> 标记{};
        std::ranges::transform(复合与动作动态自键组, 标记.begin(), &动态结构自键::标记);
        return 读取基础结构自键(视图, 标记);
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::内部不一致}; }
}

基础结构操作状态 新_动态类::核验持久结构自键(const 基础持久视图& 视图,
    bool 与当前初始化登记核同) noexcept {
    using S = 基础结构操作状态;
    try {
        const auto 候选 = 读取恢复完整动态结构(视图);
        if (候选.状态 != S::已完成) return 候选.状态;
        if (与当前初始化登记核同) {
            std::lock_guard 锁(新动态互斥);
            if (!std::ranges::equal(完整动态自键组, 候选.节点组, {},
                    [](const auto& 项) { return *项.节点; })) return S::内部不一致;
        }
        return S::已完成;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::内部不一致; }
}

基础持久状态 新_动态类::恢复当前权威(const 基础持久视图& 视图) noexcept {
    bool 首次装入 = false;
    return 恢复当前权威(视图, 首次装入);
}

基础持久状态 新_动态类::恢复当前权威(const 基础持久视图& 视图, bool& 首次装入) noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    首次装入 = false;
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return S::入口拒绝;
        const auto 仍当前 = [&]() noexcept { return 会话->读取().get() == &视图; };
        if (!仍当前()) return S::前提已变化;
        const auto 候选 = 读取恢复完整动态结构(视图);
        std::lock_guard 锁(新动态互斥);
        if (!仍当前()) return S::前提已变化;
        if (候选.状态 == B::节点不存在) return S::材料不完整;
        if (候选.状态 == B::资源失败) return S::资源失败;
        if (候选.状态 != B::已完成 || 候选.节点组.size() != 完整动态自键组.size())
            return S::结构冲突;
        const bool 尚未装入 = std::ranges::none_of(完整动态自键组, [](const auto& 项) {
            return 有效(*项.节点);
        });
        if (!尚未装入 && !std::ranges::equal(完整动态自键组, 候选.节点组, {},
                [](const auto& 项) { return *项.节点; })) return S::结构冲突;
        if (尚未装入) {
            for (std::size_t i = 0; i < 完整动态自键组.size(); ++i)
                *完整动态自键组[i].节点 = 候选.节点组[i];
        }
        if (!仍当前()) {
            if (尚未装入)
                for (const auto& 项 : 完整动态自键组) *项.节点 = {};
            return S::前提已变化;
        }
        首次装入 = 尚未装入;
        return S::已读取;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::结构冲突; }
}

void 新_动态类::撤销首次恢复结构() noexcept {
    std::lock_guard 锁(新动态互斥);
    for (const auto& 项 : 完整动态自键组) *项.节点 = {};
}

基础结构操作状态 新_动态类::登记冷建动态首次形成UTC键() noexcept {
    using S = 基础结构操作状态;
    using A = 基础节点组追加状态;
    try {
        std::lock_guard 锁(新动态互斥);
        if (基础持久运行包::读取已绑定会话(全局基础数据集) || !结构仍存在()) return S::入口拒绝;
        基础节点组追加请求 请求;
        基础组内新节点 新键;
        新键.自键标记 = std::string(动态首次形成UTC标记);
        请求.新节点组.push_back(std::move(新键));
        const auto 已登记 = 全局基础数据集.原子追加节点组(请求);
        if (已登记.状态 == A::资源失败) return S::资源失败;
        if (已登记.状态 != A::已完成 || 已登记.新节点组.size() != 1
            || 已登记.新节点初始字段关系组.size() != 1
            || 已登记.新节点初始字段关系组.front().size() != 1) return S::内部不一致;
        const auto 键 = 已登记.新节点组.front();
        const auto 关系 = 已登记.新节点初始字段关系组.front().front();
        if (!有效(键) || !有效(关系)) return S::内部不一致;
        const auto 字段 = 全局基础数据集.查询字段(键, 键);
        if (字段.size() != 1 || 字段.front().编码 != 关系 || 字段.front().所属节点 != 键
            || 字段.front().字段节点 != 键
            || 字段.front().内容 != 基础字段内容{基础值{std::string(动态首次形成UTC标记)}})
            return S::内部不一致;
        return S::已完成;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::内部不一致; }
}

基础结构自键读回 新_动态类::读取动态首次形成UTC键(const 基础持久视图& 视图) noexcept {
    using S = 基础结构操作状态;
    try {
        const std::array 标记{动态首次形成UTC标记};
        return 读取基础结构自键(视图, 标记);
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::内部不一致}; }
}

std::pair<基础持久状态, std::optional<新候选首次数量动态结构>> 新_动态类::读取候选首次数量动态结构(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选) const noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    using R = std::pair<S, std::optional<新候选首次数量动态结构>>;
    if (!原视图) return {S::入口拒绝, {}};
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::入口拒绝, {}};
        const auto 基线 = 会话->核验候选基线(候选, 原视图);
        if (基线 != S::已读取) return {基线, {}};
        const auto 动态 = 读取恢复原子持久结构(*原视图);
        const auto 概念 = 概念_动态类::读取恢复原子持久结构(*原视图);
        const auto 时间键 = 读取动态首次形成UTC键(*原视图);
        const auto 完成 = [&](S 状态) -> R {
            const auto 末次 = 会话->核验候选基线(候选, 原视图);
            return {末次 == S::已读取 ? 状态 : 末次, {}};
        };
        const std::array 状态组{动态.状态, 概念.状态, 时间键.状态};
        if (std::ranges::find(状态组, B::资源失败) != 状态组.end()) return 完成(S::资源失败);
        if (std::ranges::any_of(状态组, [](B 状态) { return 状态 != B::已完成 && 状态 != B::节点不存在; }))
            return 完成(S::结构冲突);
        std::array<稳定编码, 25> 已见{};
        std::size_t 已见数量 = 0;
        const auto 核键 = [&](const 基础结构自键读回& 组, std::size_t 数量) {
            if (组.状态 == B::节点不存在) return 组.节点组.empty();
            if (组.节点组.size() != 数量) return false;
            for (const auto 编码 : 组.节点组) {
                const auto 当前组 = std::span{已见}.first(已见数量);
                if (!有效(编码) || std::ranges::find(当前组, 编码) != 当前组.end()) return false;
                已见[已见数量++] = 编码;
            }
            return true;
        };
        if (!核键(动态, 10) || !核键(概念, 14) || !核键(时间键, 1)) return 完成(S::结构冲突);
        if (已见数量 == 0 || (动态.状态 == B::已完成 && 概念.状态 == B::已完成 && 时间键.状态 == B::节点不存在))
            return 完成(S::材料不完整);
        if (已见数量 != 已见.size()) return 完成(S::结构冲突);
        const auto 末次 = 会话->核验候选基线(候选, 原视图);
        if (末次 != S::已读取) return {末次, {}};
        新候选首次数量动态结构 结果{};
        std::ranges::copy(动态.节点组, 结果.键.begin());
        结果.首次形成UTC键 = 时间键.节点组.front();
        return {S::已读取, 结果};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (const std::length_error&) { return {S::资源失败, {}}; }
    catch (...) { return {S::结构冲突, {}}; }
}

std::pair<基础持久状态, std::optional<新候选首次数量动态草案>> 新_动态类::准备候选首次数量动态(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选首次数量动态结构& 结构, const 新候选首次数量状态输入& 输入,
    const 新候选首次数量状态草案& 状态, 基础节点组追加请求& 请求) const noexcept {
    using S = 基础持久状态;
    if (!原视图 || !是数量状态对(输入, 状态) || 状态.后状态槽.索引 >= 请求.新节点组.size())
        return {S::入口拒绝, {}};
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::入口拒绝, {}};
        const auto 基线 = 会话->核验候选基线(候选, 原视图);
        if (基线 != S::已读取) return {基线, {}};
        if (!原视图->结构().查询节点(状态.前状态) || !原视图->结构().查询节点(输入.发生.窗口))
            return {S::结构冲突, {}};
        const auto UTC = std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        if (UTC < 0 || !std::in_range<std::int64_t>(UTC)) return {S::结构冲突, {}};
        const auto 首槽 = 请求.新节点组.size();
        if (请求.新节点组.max_size() - 首槽 < 3) return {S::资源失败, {}};
        新候选首次数量动态草案 草案{{首槽}, {首槽 + 1}, {首槽 + 2}, 结构.键[7], static_cast<std::int64_t>(UTC)};
        const auto 动态字段 = 首次数量动态字段(结构, 输入.发生.窗口, 草案.前态项槽, 草案.后态项槽, 草案.首次形成UTC, 0);
        const auto 前态项字段 = 首次数量状态项字段(结构, 0, 状态.前状态);
        const auto 后态项字段 = 首次数量状态项字段(结构, 1, 状态.后状态槽);
        std::array<基础组内新节点, 3> 新节点{};
        新节点[0].字段组.assign(动态字段.begin(), 动态字段.end());
        新节点[1].字段组.assign(前态项字段.begin(), 前态项字段.end());
        新节点[2].字段组.assign(后态项字段.begin(), 后态项字段.end());
        const auto 末次 = 会话->核验候选基线(候选, 原视图);
        if (末次 != S::已读取) return {末次, {}};
        const auto& 键 = 结构.键;
        for (const auto 编码 : {键[0], 键[1], 键[2], 键[3], 键[4], 键[5], 键[6], 键[7], 键[9], 结构.首次形成UTC键})
            请求.只读预期.节点组.push_back({编码});
        请求.新节点组.reserve(首槽 + 新节点.size());
        for (auto& 节点 : 新节点) 请求.新节点组.push_back(std::move(节点));
        return {S::已读取, 草案};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (const std::length_error&) { return {S::资源失败, {}}; }
    catch (...) { return {S::结构冲突, {}}; }
}

基础持久状态 新_动态类::确认候选首次数量动态挂接(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选首次数量动态结构& 结构, const 新候选首次数量状态输入& 输入,
    const 新候选首次数量状态草案& 状态, const 新候选首次数量动态草案& 草案,
    稳定编码 动态列表键, 基础节点组追加请求& 请求) const noexcept {
    using S = 基础持久状态;
    if (!原视图 || !是数量状态对(输入, 状态) || !有效(动态列表键)) return S::入口拒绝;
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return S::入口拒绝;
        const auto 基线 = 会话->核验候选基线(候选, 原视图);
        if (基线 != S::已读取) return 基线;
        const auto 槽数 = 请求.新节点组.size();
        const auto& 键 = 结构.键;
        if (状态.后状态槽.索引 >= 草案.动态槽.索引 || 草案.动态槽.索引 >= 槽数
            || 草案.前态项槽.索引 != 草案.动态槽.索引 + 1 || 草案.前态项槽.索引 >= 槽数
            || 草案.后态项槽.索引 != 草案.前态项槽.索引 + 1 || 草案.后态项槽.索引 >= 槽数
            || 草案.首次形成UTC < 0 || 草案.状态引用键 != 键[7]) return S::结构冲突;
        auto& 动态 = 请求.新节点组[草案.动态槽.索引];
        const auto 动态字段 = 首次数量动态字段(结构, 输入.发生.窗口, 草案.前态项槽, 草案.后态项槽, 草案.首次形成UTC, 0);
        const auto 前项字段 = 首次数量状态项字段(结构, 0, 状态.前状态);
        const auto 后项字段 = 首次数量状态项字段(结构, 1, 状态.后状态槽);
        if (!首次数量请求字段相符(动态, 动态字段)
            || !首次数量请求字段相符(请求.新节点组[草案.前态项槽.索引], 前项字段)
            || !首次数量请求字段相符(请求.新节点组[草案.后态项槽.索引], 后项字段)) return S::结构冲突;
        const auto 挂接数 = std::ranges::count_if(请求.追加字段组, [&](const auto& 字段) {
            const auto* 槽 = std::get_if<基础组内节点引用>(&字段.内容);
            return 字段.所属节点 == 输入.发生.场景 && 字段.字段节点 == 动态列表键
                && 槽 && 槽->索引 == 草案.动态槽.索引;
        });
        if (挂接数 != 1 || 首次数量请求槽引用数(请求, 草案.动态槽) != 1
            || 首次数量请求槽引用数(请求, 草案.前态项槽) != 1
            || 首次数量请求槽引用数(请求, 草案.后态项槽) != 1) return S::结构冲突;
        const auto 末次 = 会话->核验候选基线(候选, 原视图);
        if (末次 != S::已读取) return 末次;
        const auto 计数 = std::ranges::find(动态.字段组, 键[9], &基础组内初始字段::字段节点);
        计数->内容 = 基础值{std::int64_t{1}};
        return S::已读取;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::结构冲突; }
}

基础持久状态 新_动态类::读取候选首次数量动态(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选首次数量动态结构& 结构, const 新候选首次数量状态输入& 输入,
    const 新候选首次数量状态草案& 状态, const 新候选首次数量动态草案& 草案,
    const 基础候选节点凭据& 后状态, const 基础候选节点凭据& 动态,
    const std::array<基础候选节点凭据, 2>& 状态项,
    std::optional<稳定编码> 实例概念, 稳定编码 动态列表键) const noexcept {
    using S = 基础持久状态;
    if (!原视图 || !是数量状态对(输入, 状态)) return S::入口拒绝;
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return S::入口拒绝;
        const auto 基线 = 会话->核验候选基线(候选, 原视图);
        if (基线 != S::已读取) return 基线;
        const auto D = 动态.编码(), 前项 = 状态项[0].编码(), 后项 = 状态项[1].编码(), 后态 = 后状态.编码();
        const std::vector<稳定编码> 节点组{D, 前项, 后项, 后态};
        if (草案.首次形成UTC < 0 || 草案.状态引用键 != 结构.键[7] || !原视图->结构().查询节点(状态.前状态)
            || std::ranges::any_of(节点组, [&](稳定编码 节点) {
                return !有效(节点) || 原视图->结构().查询节点(节点) || std::ranges::count(节点组, 节点) != 1;
            })) return S::结构冲突;
        const auto [读取状态, 读取] = 会话->读取候选节点组(候选, 节点组);
        if (读取状态 != S::已读取) return 读取状态;
        if (读取.节点组.size() != 节点组.size()) return S::结构冲突;
        const auto 取快照 = [&](稳定编码 节点) -> const 基础联合节点快照& {
            const auto 项 = std::ranges::find(读取.节点组, 节点, &基础联合节点读取项::查询节点);
            if (项 == 读取.节点组.end() || !项->快照 || 项->快照->结构.节点.编码 != 节点) throw S::结构冲突;
            return *项->快照;
        };
        const auto& 实际D = 取快照(D);
        const auto& 实际前项 = 取快照(前项);
        const auto& 实际后项 = 取快照(后项);
        (void)取快照(后态);
        const auto 原字段 = 首次数量动态字段(结构, 输入.发生.窗口, 前项, 后项, 草案.首次形成UTC, 1);
        std::array<基础组内初始字段, 8> 完整字段{};
        std::ranges::copy(原字段, 完整字段.begin());
        if (实例概念) 完整字段.back() = {结构.键[8], *实例概念};
        const auto D字段 = std::span<const 基础组内初始字段>{完整字段}.first(原字段.size() + 实例概念.has_value());
        const auto 前项字段 = 首次数量状态项字段(结构, 0, 状态.前状态);
        const auto 后项字段 = 首次数量状态项字段(结构, 1, 后态);
        if (!首次数量候选字段相符(实际D.结构, D字段) || !首次数量候选字段相符(实际前项.结构, 前项字段)
            || !首次数量候选字段相符(实际后项.结构, 后项字段)) return S::结构冲突;
        const auto 独占持有 = [&](稳定编码 项节点, const 基础联合节点快照& 项) {
            if (项.入向字段组.size() != 1 || !项.入向外部关系组.empty() || !项.出向外部关系组.empty()) return false;
            const auto& 持有 = 项.入向字段组.front();
            return 有效(持有.编码) && 持有.所属节点 == D && 持有.字段节点 == 结构.键[4]
                && 持有.内容 == 基础字段内容{项节点} && std::ranges::count(实际D.结构.字段组, 持有) == 1;
        };
        const auto& 入向 = 实际D.入向字段组;
        const auto 匹配来源 = [&](稳定编码 源, 稳定编码 键) {
            return std::ranges::count_if(入向, [&](const auto& 字段) {
                return 有效(字段.编码) && 字段.所属节点 == 源
                    && (!有效(键) || 字段.字段节点 == 键) && 字段.内容 == 基础字段内容{D};
            }) == 1;
        };
        if (!实际D.入向外部关系组.empty() || !实际D.出向外部关系组.empty()
            || 入向.size() != 1u + 实例概念.has_value()
            || !匹配来源(输入.发生.场景, 动态列表键)
            || (实例概念 && (!有效(动态列表键) || *实例概念 == 输入.发生.场景 || !匹配来源(*实例概念, {})))
            || !独占持有(前项, 实际前项) || !独占持有(后项, 实际后项)) return S::结构冲突;
        return 会话->核验候选基线(候选, 原视图);
    } catch (S 状态码) { return 状态码; }
    catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::结构冲突; }
}

std::pair<基础持久状态, std::optional<基础候选节点凭据>> 新_动态类::绑定候选首次数量实例动态概念(
    const std::shared_ptr<const 基础持久视图>& 原视图, 基础持久追加候选& 候选,
    const 新候选首次数量动态结构& 结构, const 新候选首次数量状态输入& 输入,
    const 新候选首次数量状态草案& 状态, const 新候选首次数量动态草案& 草案,
    const 基础候选节点凭据& 后状态, const 基础候选节点凭据& 动态,
    const std::array<基础候选节点凭据, 2>& 状态项, 稳定编码 动态列表键) const noexcept {
    using S = 基础持久状态;
    using A = 基础节点组追加状态;
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话 || !原视图 || !有效(动态列表键)) return {S::入口拒绝, {}};
        const auto 原读回 = 读取候选首次数量动态(原视图, 候选, 结构, 输入, 状态, 草案,
            后状态, 动态, 状态项, std::nullopt, 动态列表键);
        if (原读回 != S::已读取) return {原读回, {}};
        // 原读回已经证明两端为非负实例绝对时刻，且后态严格晚于前态。
        const auto 相对纳秒 = 状态.后事实时间.纳秒 - 状态.前事实时间.纳秒;
        const auto [概念状态, 概念片段] = 动态概念服务_.封存候选首次数量实例DC(
            原视图, 候选, 动态, 输入.类型根, 相对纳秒);
        if (概念状态 != S::已读取) return {概念状态, {}};
        if (!概念片段) return {S::结构冲突, {}};
        const auto 应用 = [&](const 基础候选封存片段& 片段) {
            const auto 基线 = 会话->核验候选基线(候选, 原视图);
            if (基线 != S::已读取) return 基线;
            const auto 结果 = 会话->追加候选阶段(候选, std::span{&片段, 1});
            if (会话->读取() != 原视图) return S::前提已变化;
            if (结果 == A::入口拒绝) return S::入口拒绝;
            if (结果 == A::资源失败) return S::资源失败;
            return 结果 == A::已完成 ? 会话->核验候选基线(候选, 原视图) : S::结构冲突;
        };
        const auto 应用概念 = 应用(*概念片段);
        if (应用概念 != S::已读取) return {应用概念, {}};
        const auto [概念凭据状态, 概念] = 会话->读取候选新节点(候选, *概念片段, 0);
        const auto [项凭据状态, 项] = 会话->读取候选新节点(候选, *概念片段, 1);
        if (会话->读取() != 原视图) return {S::前提已变化, {}};
        if (概念凭据状态 == A::入口拒绝 || 项凭据状态 == A::入口拒绝) return {S::入口拒绝, {}};
        if (概念凭据状态 == A::资源失败 || 项凭据状态 == A::资源失败) return {S::资源失败, {}};
        if (概念凭据状态 != A::已完成 || 项凭据状态 != A::已完成 || !概念 || !项)
            return {S::结构冲突, {}};

        std::optional<基础候选封存片段> 回指片段;
        {
            std::lock_guard 锁(新动态互斥);
            const auto D = 动态.编码(), DC = 概念->编码();
            const auto [读取状态, 读取] = 会话->读取候选节点组(候选, {D});
            if (读取状态 != S::已读取) return {读取状态, {}};
            if (读取.节点组.size() != 1 || !读取.节点组.front().快照) return {S::结构冲突, {}};
            const auto& 快照 = *读取.节点组.front().快照;
            const auto D字段 = 首次数量动态字段(结构, 输入.发生.窗口, 状态项[0].编码(),
                状态项[1].编码(), 草案.首次形成UTC, 1);
            const auto 原列表 = std::ranges::count_if(快照.入向字段组, [&](const auto& 字段) {
                return 有效(字段.编码) && 字段.所属节点 == 输入.发生.场景
                    && 字段.字段节点 == 动态列表键 && 字段.内容 == 基础字段内容{D};
            });
            const auto 概念回指 = std::ranges::count_if(快照.入向字段组, [&](const auto& 字段) {
                return 有效(字段.编码) && 字段.所属节点 == DC && 字段.内容 == 基础字段内容{D};
            });
            if (快照.结构.节点.编码 != D || !首次数量候选字段相符(快照.结构, D字段)
                || !快照.入向外部关系组.empty() || !快照.出向外部关系组.empty()
                || 快照.入向字段组.size() != 2 || 原列表 != 1 || 概念回指 != 1)
                return {S::结构冲突, {}};
            基础节点组追加请求 请求;
            请求.预期联合节点组.push_back(快照);
            请求.追加字段组.push_back({D, 结构.键[8], DC});
            const std::array 凭据{动态, *概念};
            auto [封存, 片段] = 会话->封存候选片段(候选, 请求, 凭据);
            const auto 基线 = 会话->核验候选基线(候选, 原视图);
            if (基线 != S::已读取) return {基线, {}};
            if (封存 == A::入口拒绝) return {S::入口拒绝, {}};
            if (封存 == A::资源失败) return {S::资源失败, {}};
            if (封存 != A::已完成 || !片段) return {S::结构冲突, {}};
            回指片段 = std::move(片段);
        }
        const auto 应用回指 = 应用(*回指片段);
        if (应用回指 != S::已读取) return {应用回指, {}};
        const auto 动态读回 = 读取候选首次数量动态(原视图, 候选, 结构, 输入, 状态, 草案,
            后状态, 动态, 状态项, 概念->编码(), 动态列表键);
        if (动态读回 != S::已读取) return {动态读回, {}};
        const auto 概念读回 = 动态概念服务_.读取候选首次数量实例DC(
            原视图, 候选, 动态, 输入.类型根, 相对纳秒, *概念, *项);
        if (概念读回 != S::已读取) return {概念读回, {}};
        return {S::已读取, 概念};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (const std::length_error&) { return {S::资源失败, {}}; }
    catch (...) { return {S::结构冲突, {}}; }
}

新动态建立结果 新_动态类::建立原子动态(
    稳定编码 主题存在节点,
    稳定编码 前状态节点,
    稳定编码 后状态节点) noexcept {
    新动态建立结果 结果;
    try {
        std::lock_guard 锁(新动态互斥);
        const std::vector<稳定编码> 状态节点组{前状态节点, 后状态节点};
        if (!结构仍存在() || !节点仍存在(主题存在节点)) return 结果;
        std::set<std::uint64_t> 唯一状态;
        std::vector<新状态信息> 状态信息组;
        状态信息组.reserve(状态节点组.size());
        for (const auto 状态节点 : 状态节点组) {
            if (!唯一状态.insert(状态节点.值).second) {
                结果.状态 = 新动态操作状态::状态重复;
                return 结果;
            }
            const auto 状态 = 状态服务_.获取状态(状态节点);
            if (!状态) {
                结果.状态 = 新动态操作状态::状态不存在;
                return 结果;
            }
            if (状态->被描述存在节点 != 主题存在节点) {
                结果.状态 = 新动态操作状态::主题不一致;
                return 结果;
            }
            // R98/4211：未知材料本版不形成原子动态，尚未写入任何动态事实。
            if (!状态->固定准确值) return 结果;
            状态信息组.push_back(*状态);
        }
        for (std::size_t i = 0; i < 状态信息组.size(); ++i) {
            if (状态信息组[i].强时间.语义 != 新状态时间语义::实例绝对UTC
                || (i > 0 && 状态信息组[i].强时间.纳秒
                    <= 状态信息组[i - 1].强时间.纳秒)) {
                结果.状态 = 新动态操作状态::时间不合法;
                return 结果;
            }
        }
        const auto 前根 = 读取状态特征类型根(状态信息组[0], 特征概念服务_);
        const auto 后根 = 读取状态特征类型根(状态信息组[1], 特征概念服务_);
        if (!前根 || !后根) {
            结果.状态 = 新动态操作状态::结构不一致;
            return 结果;
        }
        if (前根 != 后根) {
            结果.状态 = 新动态操作状态::特征类型不一致;
            return 结果;
        }
        auto 状态引用组 = 建立状态引用组(状态节点组);
        if (!状态引用组) {
            结果.状态 = 新动态操作状态::资源失败;
            return 结果;
        }
        const auto 动态节点 = 全局基础数据集.新建节点();
        std::vector<稳定编码> 已写字段;
        if (!有效(动态节点)) {
            清理状态引用组(*状态引用组);
            结果.状态 = 新动态操作状态::资源失败;
            return 结果;
        }
        auto 记录 = [&](稳定编码 字段) {
            if (!有效(字段)) return false;
            已写字段.push_back(字段);
            return true;
        };
        bool 完整 = 记录(全局基础数据集.添加字段节点(
                动态节点, 动态节点类型字段, 动态节点类型))
            && 记录(全局基础数据集.添加字段值(
                动态节点, 动态种类字段,
                基础值{static_cast<std::int64_t>(新动态种类::原子)}))
            && 记录(全局基础数据集.添加字段节点(
                动态节点, 动态主题存在字段, 主题存在节点))
            && 记录(全局基础数据集.添加字段值(
                动态节点, 动态被引用次数字段, 基础值{std::int64_t{0}}));
        for (auto& 引用 : *状态引用组) {
            if (!完整) break;
            const auto 字段 = 全局基础数据集.添加字段节点(
                动态节点, 动态状态项字段, 引用.节点);
            if (!有效(字段)) {
                完整 = false;
                break;
            }
            引用.持有字段 = 字段;
        }
        if (!完整) {
            清理动态基础字段(动态节点, 已写字段, *状态引用组);
            结果.状态 = 新动态操作状态::资源失败;
            return 结果;
        }
        std::vector<稳定编码> 已增加引用;
        for (const auto 状态节点 : 状态节点组) {
            if (状态服务_.增加引用(状态节点) != 新状态操作状态::已完成) {
                for (auto 位置 = 已增加引用.rbegin();
                    位置 != 已增加引用.rend(); ++位置) {
                    (void)状态服务_.撤销增加引用(*位置);
                }
                清理动态基础字段(动态节点, 已写字段, *状态引用组);
                结果.状态 = 新动态操作状态::资源失败;
                return 结果;
            }
            已增加引用.push_back(状态节点);
        }
        const auto 概念结果 = 动态概念服务_.建立实例动态概念(
            动态节点, 状态信息组);
        if (概念结果.状态 != 动态概念操作状态::已建立
            || !概念结果.概念节点) {
            for (auto 位置 = 已增加引用.rbegin();
                位置 != 已增加引用.rend(); ++位置) {
                (void)状态服务_.撤销增加引用(*位置);
            }
            清理动态基础字段(动态节点, 已写字段, *状态引用组);
            结果.状态 = 新动态操作状态::实例概念失败;
            return 结果;
        }
        const auto 概念字段关系 = 全局基础数据集.添加字段节点(
            动态节点, 动态概念字段, *概念结果.概念节点);
        if (!有效(概念字段关系)) {
            (void)动态概念服务_.删除实例动态概念(
                *概念结果.概念节点, 动态节点);
            for (auto 位置 = 已增加引用.rbegin();
                位置 != 已增加引用.rend(); ++位置) {
                (void)状态服务_.撤销增加引用(*位置);
            }
            清理动态基础字段(动态节点, 已写字段, *状态引用组);
            结果.状态 = 新动态操作状态::资源失败;
            return 结果;
        }
        已写字段.push_back(概念字段关系);
        const auto 读回 = 获取动态(动态节点);
        if (!读回 || 读回->种类 != 新动态种类::原子
            || 读回->主题存在节点 != 主题存在节点
            || 读回->状态节点组 != 状态节点组
            || 读回->动态概念节点 != 概念结果.概念节点
            || 读回->被引用次数 != 0) {
            (void)全局基础数据集.删除字段(概念字段关系);
            已写字段.pop_back();
            (void)动态概念服务_.删除实例动态概念(
                *概念结果.概念节点, 动态节点);
            for (auto 位置 = 已增加引用.rbegin();
                位置 != 已增加引用.rend(); ++位置) {
                (void)状态服务_.撤销增加引用(*位置);
            }
            清理动态基础字段(动态节点, 已写字段, *状态引用组);
            结果.状态 = 新动态操作状态::结构不一致;
            return 结果;
        }
        结果.状态 = 新动态操作状态::已完成;
        结果.动态节点 = 动态节点;
        结果.动态概念节点 = *概念结果.概念节点;
        return 结果;
    } catch (...) {
        结果.状态 = 新动态操作状态::资源失败;
        结果.动态节点.reset();
        结果.动态概念节点.reset();
        return 结果;
    }
}

新动态建立结果 新_动态类::建立动态(
    稳定编码 主题存在节点,
    const std::vector<稳定编码>& 状态节点组) noexcept {
    if (状态节点组.size() != 2) {
        新动态建立结果 结果;
        结果.状态 = 新动态操作状态::状态数量不合法;
        return 结果;
    }
    return 建立原子动态(
        主题存在节点, 状态节点组.front(), 状态节点组.back());
}

新动态建立结果 新_动态类::建立动作动态(
    const 新动作动态建立请求& 请求) noexcept {
    return 建立已核验动作动态(请求, std::nullopt);
}
新动态建立结果 新_动态类::建立动作动态(
    const 新动作动态建立请求& 请求, 新事实追加保护增量& 增量) noexcept {
    增量 = {};
    return 建立已核验动作动态(请求, std::nullopt, &增量);
}

void 新_动态类::装配词条读取(const 新_词类& 词,稳定编码 范围) noexcept {
    std::lock_guard 锁(新动态互斥);
    if (!有效(范围) || (词条读取_ && (词条读取_ != &词 || 词条范围概念_ != 范围)))
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"装配词条读取",
            L"词条读取所有者及正式范围必须有效，且运行期不能更换。");
    // 范围由概念owner的槽516正式登记持有引用，动态服务只借用固定身份。
    词条读取_ = &词;
    词条范围概念_ = 范围;
}
新动态建立结果 新_动态类::建立词条动作动态(const 新词条动作动态建立请求& 请求) noexcept {
    return 建立已核验动作动态({请求.执行主体节点,请求.动作定义节点,请求.动作来源节点,
        {},请求.目标特征节点,请求.动作时间},std::nullopt,nullptr,std::nullopt,请求.目标词条节点);
}

void 新_动态类::装配语言范围读取(const 新_语言类& 语言, 稳定编码 参数结构范围) noexcept {
    std::lock_guard 锁(新动态互斥);
    if (!有效(参数结构范围)
        || (语言范围读取_ && (语言范围读取_ != &语言 || 语言参数结构范围_ != 参数结构范围)))
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"装配语言范围读取",
            L"语言读取所有者及参数结构范围必须有效，且运行期不能更换。");
    语言范围读取_ = &语言;
    语言参数结构范围_ = 参数结构范围;
}

新动态建立结果 新_动态类::建立语言范围动作动态(
    const 新语言范围动作动态建立请求& 请求) noexcept {
    return 建立已核验动作动态({请求.执行主体节点, 请求.动作定义节点, 请求.动作来源节点,
        请求.目标语言范围节点, 请求.目标特征节点, 请求.动作时间},
        std::nullopt, nullptr, std::nullopt, std::nullopt, true, 请求.语言输入材料节点);
}

void 新_动态类::设置动作方法定义提供者(const 动作方法定义只读提供者& 提供者,
    const 新_特征类& 特征读取) noexcept {
    try {
        std::lock_guard 锁(新动态互斥);
        if (动作方法定义提供者_ && (动作方法定义提供者_ != &提供者 || 动作特征读取_ != &特征读取))
            throw std::runtime_error("action projection owner conflict");
        动作方法定义提供者_ = &提供者;
        动作特征读取_ = &特征读取;
    } catch (const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"装配动作概念投影", L"动作投影依赖装配异常。", e.what());
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"装配动作概念投影", L"未知工程异常。"); }
}

动态概念建立结果 新_动态类::确保动作定义概念(
    const 动作方法投影请求& 请求) noexcept {
    try {
        const 动作方法定义只读提供者* 提供者 = nullptr;
        {
            std::lock_guard 锁(新动态互斥);
            if (!结构仍存在() || !动作方法定义提供者_)
                throw std::logic_error("action definition initialization provider unavailable");
            提供者 = 动作方法定义提供者_;
        }
        // 完整投影可能读取task/method；不得持动态锁跨owner回调。
        const auto 投影 = 提供者->读取动作方法投影(请求);
        if (投影.能力类别 == 动作能力定义类别::内部治理能力
            && (投影.能力定义节点 != 请求.动作定义节点 || 投影.抽象方法节点
                || (!请求.任务虚拟目标 && !提供者->核验普通治理动作定义(投影))))
            throw std::logic_error("action definition governance projection mismatch");
        const auto 发布 = 动态概念服务_.建立或取得动作概念(投影);
        if (!发布.概念节点 || (发布.状态 != 动态概念操作状态::已建立
                && 发布.状态 != 动态概念操作状态::已复用))
            throw std::logic_error("action definition concept publication failed");
        // 词条动作消费本次正式发表回执；后来定义变化由调用方重读，不能否定已发表结果。
        if (请求.词条目标范围概念节点) return 发布;
        const auto 读回 = 动态概念服务_.获取动态概念(*发布.概念节点);
        if (!读回 || 读回->定义类别 != 动态概念定义类别::动作
            || 读回->动作定义 != std::optional<动作概念定义>{投影})
            throw std::logic_error("action definition concept readback mismatch");
        return 发布;
    } catch (const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"确保动作定义概念",
            L"动作概念初始化未完成；不生成动作发生。", e.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"确保动作定义概念", L"未知工程异常。");
    }
}

新动态建立结果 新_动态类::建立内部治理动作动态(
    const 新内部治理动作动态建立请求& 请求,
    const 新内部治理对象读取接口& 目标读取服务) noexcept {
    // 回调必须在动态锁外，避免 dynamic -> task 的逆向锁序。
    if (目标读取服务.读取任务贡献动作定义(请求.动作定义节点))
        return {新动态操作状态::动作信息不合法, std::nullopt, std::nullopt};
    const auto 目标 = 目标读取服务.读取任务虚拟存在引用(请求.目标);
    if (!目标 || 目标->引用 != 请求.目标
        || !节点仍存在(目标->状态特征类型概念节点)
        || !节点仍存在(请求.目标.任务节点)
        || !节点仍存在(请求.目标.虚拟存在节点)
        || !节点仍存在(请求.目标.状态特征节点)) {
        新动态建立结果 结果;
        结果.状态 = 新动态操作状态::动作信息不合法;
        return 结果;
    }
    return 建立已核验动作动态({请求.执行主体节点, 请求.动作定义节点,
        请求.动作来源节点, {}, 请求.目标.状态特征节点, 请求.动作时间},
        请求.目标);
}

新动态建立结果 新_动态类::建立内部治理特征动作动态(
    const 新内部治理特征动作动态建立请求& 请求,
    const 新内部治理对象读取接口& 目标读取服务) noexcept {
    try {
        // J 与目标特征均由 task owner 核验，禁止在动态锁内反向读取任务。
        const auto 阶段 = 目标读取服务.读取任务贡献动作阶段(请求.动作来源节点);
        const auto 定义 = 目标读取服务.读取任务贡献动作定义(请求.动作定义节点);
        const auto 特征组 = 目标读取服务.读取任务虚拟存在特征组(请求.目标.任务引用);
        if (!阶段 || !定义 || !特征组
            || 阶段->节点 != 请求.动作来源节点 || 阶段->目标 != 请求.目标
            || 阶段->动作定义节点 != 请求.动作定义节点
            || 阶段->执行主体节点 != 请求.执行主体节点 || 阶段->动作时间 != 请求.动作时间
            || 定义->节点 != 请求.动作定义节点 || 定义->种类 != 阶段->种类
            || 特征组->引用 != 请求.目标.任务引用
            || 特征组->状态.特征节点 != 请求.目标.任务引用.状态特征节点)
            throw std::runtime_error("contribution action does not match formal stage and target feature");
        const 新任务虚拟存在特征读回* 目标特征 = nullptr;
        const auto 匹配 = [&](const 新任务虚拟存在特征读回& 候选) {
            if (候选.特征节点 != 请求.目标.特征节点
                && 候选.特征类型概念节点 != 定义->目标特征类型概念节点) return;
            if (目标特征 || 候选.特征节点 != 请求.目标.特征节点
                || 候选.特征类型概念节点 != 定义->目标特征类型概念节点)
                throw std::runtime_error("contribution action target feature identity/type is ambiguous");
            目标特征 = &候选;
        };
        匹配(特征组->状态);
        if (特征组->服务值) 匹配(*特征组->服务值);
        const 新任务虚拟存在特征读回* 应有特征 = nullptr;
        switch (阶段->种类) {
        case 新任务贡献动作种类::来源计值:
        case 新任务贡献动作种类::直接接收:
        case 新任务贡献动作种类::权威迁移:
            if (特征组->服务值) 应有特征 = &*特征组->服务值;
            break;
        case 新任务贡献动作种类::直属结算收尾:
        case 新任务贡献动作种类::最终结算收尾:
            应有特征 = &特征组->状态;
            break;
        default:
            throw std::runtime_error("unknown contribution action kind");
        }
        if (!目标特征 || 目标特征 != 应有特征)
            throw std::runtime_error("contribution action target feature does not match its kind");
        return 建立已核验动作动态({请求.执行主体节点, 请求.动作定义节点,
            请求.动作来源节点, {}, 请求.目标.特征节点, 请求.动作时间}, 请求.目标.任务引用);
    } catch (const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"建立内部治理特征动作", L"正式贡献阶段或特征引用不一致。", e.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"建立内部治理特征动作", L"未知工程异常。");
    }
}

新动态建立结果 新_动态类::建立内部治理方法动作动态(
    const 新内部治理方法动作动态建立请求& 请求,
    const 新方法治理对象读取接口& 目标读取服务) noexcept {
    try {
        // 学习记录、定义与目标特征均由方法owner核验，禁止在动态锁内反向读取方法。
        const auto 记录 = 目标读取服务.读取方法学习记录(请求.动作来源节点);
        const auto 定义 = 目标读取服务.读取方法状态变化定义(请求.动作定义节点);
        const auto 方法 = 目标读取服务.读取方法虚拟存在引用(请求.目标);
        if (!记录 || !定义 || !方法 || 方法->引用 != 请求.目标
            || 记录->节点 != 请求.动作来源节点 || 记录->方法引用 != 请求.目标
            || 记录->动作定义节点 != 请求.动作定义节点 || 记录->特征节点 != 请求.目标特征节点
            || 记录->执行主体节点 != 请求.执行主体节点 || 记录->动作时间 != 请求.动作时间
            || 定义->节点 != 请求.动作定义节点 || 定义->学习种类 != 记录->学习种类
            || 定义->特征种类 != 记录->特征种类 || !方法->含方法特征(请求.目标特征节点)
            || !节点仍存在(请求.目标.方法节点) || !节点仍存在(请求.目标.虚拟存在节点)
            || !节点仍存在(请求.目标.启用特征节点))
            throw std::runtime_error("method governance action does not match its learning record and target");
        return 建立已核验动作动态({请求.执行主体节点, 请求.动作定义节点,
            请求.动作来源节点, {}, 请求.目标特征节点, 请求.动作时间}, std::nullopt, nullptr, 请求.目标);
    } catch (const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"建立内部治理方法动作", L"学习记录或方法目标不一致。", e.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"建立内部治理方法动作", L"未知工程异常。");
    }
}

新动态动作来源查询结果 新_动态类::按来源查询动作(
    稳定编码 来源节点) const noexcept {
    新动态动作来源查询结果 结果;
    try {
        std::lock_guard 锁(新动态互斥);
        if (!结构已初始化()) { 结果.状态 = 新动态操作状态::依赖未配置; return 结果; }
        if (!结构仍存在()) { 结果.状态 = 新动态操作状态::结构不一致; return 结果; }
        if (!节点仍存在(来源节点)) return 结果;
        const auto 引用组 = 全局基础数据集.查询目标字段(来源节点, 动作来源字段);
        if (引用组.size() > 1) {
            结果.状态 = 新动态操作状态::结构不一致;
            return 结果;
        }
        if (!引用组.empty()) {
            结果.动作 = 获取动态(引用组.front().所属节点);
            if (!结果.动作 || 结果.动作->种类 != 新动态种类::动作
                || 结果.动作->动作来源节点 != 来源节点) {
                结果.动作.reset();
                结果.状态 = 新动态操作状态::结构不一致;
                return 结果;
            }
        }
        结果.状态 = 新动态操作状态::已完成;
    } catch (...) {
        结果.动作.reset();
        结果.状态 = 新动态操作状态::资源失败;
    }
    return 结果;
}

新动态建立结果 新_动态类::建立已核验动作动态(
    const 新动作动态建立请求& 请求,
    const std::optional<新任务虚拟存在引用>& 内部目标,
    新事实追加保护增量* 增量,
    const std::optional<新方法虚拟存在引用>& 方法目标, std::optional<稳定编码> 词条目标,
    bool 语言范围目标, std::optional<稳定编码> 语言输入材料) noexcept {
    新动态建立结果 结果;
    // 任务或方法虚拟目标都不是普通存在目标；二者互斥。
    const bool 虚拟目标 = 内部目标.has_value() || 方法目标.has_value();
    const bool 信息目标 = 词条目标.has_value() || 语言范围目标;
    const bool 普通目标 = !虚拟目标 && !信息目标;
    const auto 目标种类 = 内部目标 ? 新动作目标种类::任务虚拟存在
        : 方法目标 ? 新动作目标种类::方法虚拟存在
        : 词条目标 ? 新动作目标种类::词条
        : 语言范围目标 ? 新动作目标种类::语言材料范围 : 新动作目标种类::普通存在;
    try {
        if ((内部目标 && 方法目标) || (信息目标 && 虚拟目标) || (词条目标 && 语言范围目标)
            || (语言输入材料 && (!语言范围目标 || !有效(*语言输入材料))))
            return {新动态操作状态::动作信息不合法, {}, {}};
        if (信息目标) {
            if (!有效(请求.执行主体节点) || !有效(请求.动作定义节点) || !有效(请求.动作来源节点)
                || !有效(词条目标.value_or(请求.目标存在节点))
                || (语言范围目标 && !请求.目标特征节点)
                || (请求.目标特征节点 && !有效(*请求.目标特征节点))
                || 请求.动作时间.语义 != 新状态时间语义::实例绝对UTC || 请求.动作时间.纳秒 < 0)
                return {新动态操作状态::动作信息不合法, {}, {}};
            if (!存在服务_) return {新动态操作状态::依赖未配置, {}, {}};
        }
        // 先识别同源重放，不能为了重放补造一次概念形成或动作。
        const auto 来源 = 按来源查询动作(请求.动作来源节点);
        if (来源.状态 == 新动态操作状态::已完成 && 来源.动作) {
            const auto& 已有 = *来源.动作;
            if (已有.主题存在节点 == 请求.执行主体节点
                && 已有.动作目标种类 == 目标种类
                && 已有.动作定义节点 == 请求.动作定义节点
                && 已有.动作目标任务虚拟存在 == 内部目标
                && 已有.动作目标方法虚拟存在 == 方法目标
                && 已有.动作目标词条节点 == 词条目标
                && 已有.动作语言输入材料节点 == 语言输入材料
                && 已有.动作目标存在节点 == (虚拟目标||词条目标 ? std::nullopt : std::optional<稳定编码>{请求.目标存在节点})
                && 已有.动作目标特征节点 == 请求.目标特征节点 && 已有.动作时间 == 请求.动作时间) {
                return {新动态操作状态::无变化, 已有.节点, 已有.动态概念节点};
            }
            return {新动态操作状态::动作来源冲突, std::nullopt, std::nullopt};
        }
        if (来源.状态 != 新动态操作状态::已完成) {
            if (信息目标) {
                if (来源.状态 == 新动态操作状态::入口拒绝 && !节点仍存在(请求.动作来源节点))
                    return {新动态操作状态::动作前提已变化, {}, {}};
                return {来源.状态, {}, {}};
            }
            if (来源.状态 == 新动态操作状态::入口拒绝
                || 来源.状态 == 新动态操作状态::资源失败) { 结果.状态 = 来源.状态; return 结果; }
            throw std::runtime_error("action source read failed before concept formation");
        }
        if (信息目标 && (!节点仍存在(请求.动作定义节点) || !节点仍存在(请求.动作来源节点)))
            return {新动态操作状态::动作前提已变化, {}, {}};
        if (!存在服务_ || !节点仍存在(请求.动作定义节点) || !节点仍存在(请求.动作来源节点)
            || 请求.动作时间.语义 != 新状态时间语义::实例绝对UTC || 请求.动作时间.纳秒 < 0)
            return {新动态操作状态::动作信息不合法, std::nullopt, std::nullopt};
        std::optional<新词条特征信息> W;
        if(词条目标){
            if(!词条读取_||!有效(词条范围概念_))return {新动态操作状态::依赖未配置,{},{}};
            const auto r=词条读取_->读取词条特征信息(*词条目标);
            if(r.状态==新词条查询状态::资源失败)return {新动态操作状态::资源失败,{},{}};
            if(r.状态!=新词条查询状态::已找到||!r.信息)
                return {节点仍存在(*词条目标) ? 新动态操作状态::结构不一致 : 新动态操作状态::动作前提已变化,{},{}};
            W=r.信息;
            if(请求.目标特征节点 && std::none_of(W->特征组.begin(), W->特征组.end(),
                [&](const auto& 项) { return 项.特征节点 == *请求.目标特征节点; }))
                return {新动态操作状态::动作前提已变化,{},{}};
        }
        std::optional<稳定编码> 语言目标FT;
        稳定编码 语言目标结构;
        if (语言范围目标) {
            const 新_语言类* 语言;
            {
                std::lock_guard 锁(新动态互斥);
                语言 = 语言范围读取_;
                语言目标结构 = 语言参数结构范围_;
            }
            if (!语言 || !有效(语言目标结构)) return {新动态操作状态::依赖未配置, {}, {}};
            const auto 范围 = 语言->读取材料范围特征(请求.目标存在节点);
            using 状态 = 新语言分界工程状态;
            switch (范围.状态) {
            case 状态::已完成: break;
            case 状态::未初始化: return {新动态操作状态::依赖未配置, {}, {}};
            case 状态::资源失败: return {新动态操作状态::资源失败, {}, {}};
            case 状态::未找到:
            case 状态::材料未就绪:
            case 状态::前提已变化: return {新动态操作状态::动作前提已变化, {}, {}};
            default: return {新动态操作状态::结构不一致, {}, {}};
            }
            if (!范围.信息) return {新动态操作状态::结构不一致, {}, {}};
            const auto& 特征组 = 范围.信息->范围.特征节点组;
            const auto 位置 = std::find(特征组.begin(), 特征组.end(), *请求.目标特征节点);
            if (位置 == 特征组.end()) return {新动态操作状态::动作前提已变化, {}, {}};
            const auto 槽 = static_cast<std::size_t>(位置 - 特征组.begin());
            语言目标FT = 范围.信息->特征类型组[槽];
            using 范围特征 = 新语言范围特征种类;
            const bool 形成有效分界 = 槽 == static_cast<std::size_t>(范围特征::有效分界结果);
            const bool 形成准入 = 槽 == static_cast<std::size_t>(范围特征::词条准入结果);
            if (语言输入材料.has_value() != (形成有效分界 || 形成准入))
                return {新动态操作状态::动作信息不合法, {}, {}};
            if (语言输入材料) {
                const auto 输入 = 语言->读取分界材料(*语言输入材料);
                switch (输入.状态) {
                case 状态::已完成: break;
                case 状态::未初始化: return {新动态操作状态::依赖未配置, {}, {}};
                case 状态::资源失败: return {新动态操作状态::资源失败, {}, {}};
                case 状态::未找到:
                    return {节点仍存在(*语言输入材料) ? 新动态操作状态::动作信息不合法
                        : 新动态操作状态::动作前提已变化, {}, {}};
                case 状态::材料未就绪:
                case 状态::前提已变化: return {新动态操作状态::动作前提已变化, {}, {}};
                default: return {新动态操作状态::动作信息不合法, {}, {}};
                }
                if (!输入.信息) return {新动态操作状态::结构不一致, {}, {}};
                if (输入.信息->所属范围 != 请求.目标存在节点
                    || (形成有效分界
                        ? !std::holds_alternative<新语言分界依据定义>(输入.信息->定义)
                        : !std::holds_alternative<新语言有效分界定义>(输入.信息->定义)))
                    return {新动态操作状态::动作信息不合法, {}, {}};
            }
        }
        const auto 概念主体 = 存在服务_->获取存在(请求.执行主体节点);
        const auto 概念目标 = 普通目标 ? 存在服务_->获取存在(请求.目标存在节点) : std::nullopt;
        if (信息目标 && !概念主体)
            return {节点仍存在(请求.执行主体节点) ? 新动态操作状态::结构不一致 : 新动态操作状态::动作前提已变化, {}, {}};
        if (!概念主体 || (普通目标 && !概念目标))
            return {新动态操作状态::动作信息不合法, std::nullopt, std::nullopt};
        const 动作方法定义只读提供者* 提供者;
        const 新_特征类* 特征读取;
        { std::lock_guard 锁(新动态互斥); 提供者 = 动作方法定义提供者_; 特征读取 = 动作特征读取_; }
        if (!提供者 || !特征读取) throw std::runtime_error("action method projection not configured");
        动作方法投影请求 投影请求;
        投影请求.动作定义节点 = 请求.动作定义节点;
        投影请求.执行主体概念节点 = 概念主体->专属存在概念节点;
        if (概念目标) 投影请求.普通目标概念节点 = 概念目标->专属存在概念节点;
        投影请求.任务虚拟目标 = 内部目标.has_value();
        投影请求.方法虚拟目标 = 方法目标.has_value();
        if(词条目标)投影请求.词条目标范围概念节点=词条范围概念_;
        if (语言范围目标) {
            投影请求.语言范围目标概念节点 = 语言目标结构;
            投影请求.目标特征类型概念节点 = 语言目标FT;
        } else if (请求.目标特征节点) {
            if (普通目标 && std::find(概念目标->特征节点组.begin(), 概念目标->特征节点组.end(),
                    *请求.目标特征节点) == 概念目标->特征节点组.end())
                return {新动态操作状态::动作信息不合法, std::nullopt, std::nullopt};
            const auto 特征 = 特征读取->获取特征(*请求.目标特征节点);
            if (词条目标 && !特征)
                return {节点仍存在(*请求.目标特征节点) ? 新动态操作状态::结构不一致 : 新动态操作状态::动作前提已变化, {}, {}};
            if (!特征) throw std::runtime_error("action target feature not readable");
            const auto 定位 = 特征概念服务_.比较单特征概念(特征->特征概念节点, 特征->特征概念节点);
            if (定位.状态 != 特征概念规则状态::已完成 || !定位.特征类型根)
                throw std::runtime_error("action target feature type not readable");
            投影请求.目标特征类型概念节点 = 定位.特征类型根;
        }
        // 方法/任务读取及概念发布都在动态锁外；其定义局部冻结后再进入发布。
        // 动作概念发布期间概念类别材料被并发改变（状态不一致、未写任何材料）时，按实时读取重新投影并重试；
        // 不以发布时刻的快照差异终止（2026-11-09用户裁决：随时变化是应该的，以实时读取为准）。
        动作概念定义 投影;
        新事实追加保护增量 概念增量;
        动态概念建立结果 动作概念;
        {
            投影 = 提供者->读取动作方法投影(投影请求);
            if (投影.能力类别 == 动作能力定义类别::内部治理能力
                && (投影.能力定义节点 != 请求.动作定义节点 || 投影.抽象方法节点
                    || (!虚拟目标 && (!请求.目标特征节点
                        || !提供者->核验普通治理动作定义(投影)))))
                throw std::runtime_error("action governance projection is not the formal definition");
            概念增量 = {};
            动作概念 = 增量
                ? 动态概念服务_.建立或取得动作概念(投影, 概念增量)
                : 动态概念服务_.建立或取得动作概念(投影);
            if(动作概念.状态==动态概念操作状态::资源失败)
                return {新动态操作状态::资源失败,{},{}};
        }
        if (!动作概念.概念节点) throw std::runtime_error("action concept not published");
        std::lock_guard 锁(新动态互斥);
        if (信息目标) {
            if (!结构已初始化() || !存在服务_) return {新动态操作状态::依赖未配置, {}, {}};
            if (!结构仍存在()) return {新动态操作状态::结构不一致, {}, {}};
            if (!节点仍存在(请求.动作定义节点) || !节点仍存在(请求.动作来源节点))
                return {新动态操作状态::动作前提已变化, {}, {}};
        }
        if (!结构仍存在() || !存在服务_
            || !有效(请求.执行主体节点)
            || (!虚拟目标 && !词条目标 && !有效(请求.目标存在节点))
            || !节点仍存在(请求.动作定义节点)
            || !节点仍存在(请求.动作来源节点)) {
            结果.状态 = 新动态操作状态::动作信息不合法;
            return 结果;
        }
        const auto 主体 = 语言范围目标 ? 概念主体 : 存在服务_->获取存在(请求.执行主体节点);
        const auto 目标 = 普通目标 ? 存在服务_->获取存在(请求.目标存在节点) : std::nullopt;
        if (词条目标 && !主体)
            return {节点仍存在(请求.执行主体节点) ? 新动态操作状态::结构不一致 : 新动态操作状态::动作前提已变化, {}, {}};
        if (!主体 || (普通目标 && !目标)) {
            结果.状态 = 新动态操作状态::动作信息不合法;
            return 结果;
        }
        if (普通目标 && 请求.目标特征节点
            && std::find(目标->特征节点组.begin(), 目标->特征节点组.end(),
                *请求.目标特征节点) == 目标->特征节点组.end()) {
            结果.状态 = 新动态操作状态::动作信息不合法;
            return 结果;
        }

        const auto 来源引用 = 全局基础数据集.查询目标字段(
            请求.动作来源节点, 动作来源字段);
        if (来源引用.size() > 1) {
            结果.状态 = 新动态操作状态::结构不一致;
            return 结果;
        }
        if (来源引用.size() == 1) {
            const auto 已有 = 获取动态(来源引用.front().所属节点);
            if (!已有 || 已有->种类 != 新动态种类::动作
                || !已有->动作定义节点 || !已有->动作来源节点
                || !已有->动作时间) {
                结果.状态 = 新动态操作状态::结构不一致;
                return 结果;
            }
            if (已有->主题存在节点 == 请求.执行主体节点
                && *已有->动作定义节点 == 请求.动作定义节点
                && *已有->动作来源节点 == 请求.动作来源节点
                && 已有->动作目标种类 == 目标种类
                && 已有->动作目标任务虚拟存在 == 内部目标
                && 已有->动作目标方法虚拟存在 == 方法目标
                && 已有->动作目标词条节点 == 词条目标
                && 已有->动作语言输入材料节点 == 语言输入材料
                && 已有->动作目标存在节点 == (虚拟目标||词条目标
                    ? std::nullopt : std::optional<稳定编码>{请求.目标存在节点})
                && 已有->动作目标特征节点 == 请求.目标特征节点
                && *已有->动作时间 == 请求.动作时间) {
                结果.状态 = 新动态操作状态::无变化;
                结果.动态节点 = 已有->节点;
                结果.动态概念节点 = 已有->动态概念节点;
                return 结果;
            }
            结果.状态 = 新动态操作状态::动作来源冲突;
            return 结果;
        }

        基础节点建立请求 原子请求;
        原子请求.字段组 = {{动态节点类型字段, 动态节点类型},
            {动态种类字段, 基础值{static_cast<std::int64_t>(新动态种类::动作)}},
            {动态主题存在字段, 请求.执行主体节点}, {动态被引用次数字段, 基础值{std::int64_t{0}}},
            {动作定义字段, 请求.动作定义节点}, {动作来源字段, 请求.动作来源节点},
            {动态概念字段, *动作概念.概念节点},
            {动作已概念化字段, 基础值{std::int64_t{1}}},
            {动作冻结能力字段, 投影.能力定义节点},
            {动作冻结能力类别字段, 基础值{static_cast<std::int64_t>(投影.能力类别)}},
            {动作目标种类字段, 基础值{static_cast<std::int64_t>(目标种类)}},
            {动作时间语义字段, 基础值{static_cast<std::int64_t>(请求.动作时间.语义)}},
            {动作时间纳秒字段, 基础值{请求.动作时间.纳秒}}};
        if (投影.抽象方法节点)
            原子请求.字段组.push_back({动作冻结抽象方法字段, *投影.抽象方法节点});
        if (内部目标) {
            原子请求.字段组.push_back({动作目标任务字段, 内部目标->任务节点});
            原子请求.字段组.push_back({动作目标虚拟存在字段, 内部目标->虚拟存在节点});
            原子请求.字段组.push_back({动作目标状态特征字段, 内部目标->状态特征节点});
        } else if (方法目标) {
            // 方法三字段引用：方法、Vm与启用F（引用身份）；实际目标F另记于动作目标特征字段。
            原子请求.字段组.push_back({动作目标方法字段, 方法目标->方法节点});
            原子请求.字段组.push_back({动作目标虚拟存在字段, 方法目标->虚拟存在节点});
            原子请求.字段组.push_back({动作目标状态特征字段, 方法目标->启用特征节点});
        } else if(词条目标)原子请求.字段组.push_back({动作目标词条字段,*词条目标});
        else 原子请求.字段组.push_back({动作目标存在字段, 请求.目标存在节点});
        if (请求.目标特征节点) 原子请求.字段组.push_back({动作目标特征字段, *请求.目标特征节点});
        if (语言输入材料) 原子请求.字段组.push_back({动作语言输入材料字段, *语言输入材料});
        基础节点组追加请求 发布请求;
        发布请求.新节点组.resize(1);
        for (const auto& 字段 : 原子请求.字段组)
            std::visit([&](const auto& 内容) {
                发布请求.新节点组.front().字段组.push_back({字段.字段节点, 内容});
            }, 字段.内容);
        // 在发布前完成回执材料的分配。成功后只填L1返回的身份，不再比较当前快照。
        新事实追加保护增量 回执;
        if (增量) {
            回执 = std::move(概念增量);
            回执.新建节点组.reserve(回执.新建节点组.size() + 1);
            回执.新增字段组.reserve(回执.新增字段组.size() + 原子请求.字段组.size());
            for (const auto& 字段 : 原子请求.字段组)
                回执.新增字段组.push_back({{}, {}, 字段.字段节点, 字段.内容});
        }
        const auto 新建 = 全局基础数据集.原子追加节点组(发布请求);
        if (新建.状态 == 基础节点组追加状态::资源失败)
            return {新动态操作状态::资源失败, {}, {}};
        if (信息目标 && 新建.状态 == 基础节点组追加状态::引用不存在) {
            // A尚未发表。只区分固定结构损坏与调用引用退出，不核同旧业务快照。
            // 字段键逐一取自本次请求，覆盖结构仍存在未枚举的词条动作字段。
            if (!节点仍存在(动态节点类型) || !节点仍存在(*动作概念.概念节点)
                || std::any_of(原子请求.字段组.begin(), 原子请求.字段组.end(),
                    [](const auto& 字段) { return !节点仍存在(字段.字段节点); }))
                return {新动态操作状态::结构不一致, {}, {}};
            return {新动态操作状态::动作前提已变化, {}, {}};
        }
        if (新建.状态 != 基础节点组追加状态::已完成 || 新建.新节点组.size() != 1)
            throw std::runtime_error("atomic action instance publication failed");
        const auto 动态节点 = 新建.新节点组.front();
        结果.状态 = 新动态操作状态::已完成;
        结果.动态节点 = 动态节点;
        结果.动态概念节点 = 动作概念.概念节点;
        if (增量) {
            const auto 起点 = 回执.新增字段组.size() - 原子请求.字段组.size();
            for (std::size_t i = 0; i < 原子请求.字段组.size(); ++i) {
                回执.新增字段组[起点 + i].编码 = 新建.新节点初始字段关系组.front()[i];
                回执.新增字段组[起点 + i].所属节点 = 动态节点;
            }
            回执.新建节点组.push_back(动态节点);
            *增量 = std::move(回执);
        }
        return 结果;
    } catch (const std::bad_alloc& e) {
        if (语言范围目标) return {新动态操作状态::资源失败, {}, {}};
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"建立动作动态", L"动作资源分配失败。", e.what());
    } catch (const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"建立动作动态", L"动作概念投影或动作发布异常。", e.what());
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"建立动作动态", L"未知工程异常。"); }
}

新动态操作状态 新_动态类::关联动作结果(
    稳定编码 动作动态节点,
    稳定编码 结果动态节点,
    新动作结果关系类型 关系类型) noexcept {
    try {
        std::lock_guard 锁(新动态互斥);
        const auto 动作 = 获取动态(动作动态节点);
        const auto 结果 = 获取动态(结果动态节点);
        if (!动作) return 节点仍存在(动作动态节点)
            ? 新动态操作状态::结构不一致 : 新动态操作状态::动态不存在;
        if (动作->种类 != 新动态种类::动作 || !动作->动作时间)
            return 新动态操作状态::不是动作动态;
        稳定编码 目标主体;
        if (动作->动作目标种类 == 新动作目标种类::任务虚拟存在) {
            if (!动作->动作目标任务虚拟存在 || 动作->动作目标存在节点
                || !动作->动作目标特征节点)
                throw std::runtime_error("internal action target reference mismatch");
            目标主体 = 动作->动作目标任务虚拟存在->虚拟存在节点;
        } else if (动作->动作目标种类 == 新动作目标种类::方法虚拟存在) {
            if (!动作->动作目标方法虚拟存在 || 动作->动作目标存在节点
                || 动作->动作目标任务虚拟存在 || !动作->动作目标特征节点)
                throw std::runtime_error("method action target reference mismatch");
            目标主体 = 动作->动作目标方法虚拟存在->虚拟存在节点;
        } else if ((动作->动作目标种类 == 新动作目标种类::普通存在
                || 动作->动作目标种类 == 新动作目标种类::语言材料范围)
            && 动作->动作目标存在节点 && !动作->动作目标任务虚拟存在) {
            目标主体 = *动作->动作目标存在节点;
        } else if(动作->动作目标种类==新动作目标种类::词条&&动作->动作目标词条节点
            &&!动作->动作目标存在节点&&!动作->动作目标任务虚拟存在&&!动作->动作目标方法虚拟存在){
            目标主体=*动作->动作目标词条节点;
        } else throw std::runtime_error("action target kind mismatch");
        if (!结果 || 结果->种类 == 新动态种类::动作
            || 结果->状态节点组.empty()) {
            return 新动态操作状态::动作结果不匹配;
        }

        std::int64_t 最早时间 = (std::numeric_limits<std::int64_t>::max)();
        std::int64_t 最晚时间 = (std::numeric_limits<std::int64_t>::min)();
        bool 命中目标特征 = !动作->动作目标特征节点.has_value();
        bool 命中目标存在 = false;
        for (const auto 状态节点 : 结果->状态节点组) {
            const auto 状态 = 状态服务_.获取状态(状态节点);
            if (!状态 || 状态->强时间.语义 != 新状态时间语义::实例绝对UTC) {
                return 新动态操作状态::结构不一致;
            }
            最早时间 = (std::min)(最早时间, 状态->强时间.纳秒);
            最晚时间 = (std::max)(最晚时间, 状态->强时间.纳秒);
            if (状态->被描述存在节点 == 目标主体) {
                命中目标存在 = true;
                if (动作->动作目标特征节点
                    && 状态->来源实例特征节点 == *动作->动作目标特征节点) {
                    命中目标特征 = true;
                }
            }
        }
        if (!命中目标存在 || !命中目标特征) {
            return 新动态操作状态::动作结果不匹配;
        }
        const auto 动作时间 = 动作->动作时间->纳秒;
        const bool 时间成立 = 关系类型 == 新动作结果关系类型::导致变化
            ? 最早时间 <= 动作时间 && 动作时间 <= 最晚时间
            : 最晚时间 <= 动作时间;
        if (!时间成立) return 新动态操作状态::时间不合法;

        const auto 目标角色 = 动作结果关系角色(关系类型);
        for (const auto& 关系 : 全局基础数据集.查询源关系(
            动作动态节点, 基础外部关系类型::父子)) {
            const auto 已有类型 = 读取动作结果关系类型(关系.角色或顺序);
            if (!已有类型) return 新动态操作状态::结构不一致;
            if (关系.目标节点 == 结果动态节点) {
                return 关系.角色或顺序 == 目标角色
                    ? 新动态操作状态::无变化
                    : 新动态操作状态::动作关系冲突;
            }
        }

        const auto 增加引用结果 = 增加引用(结果动态节点);
        if (增加引用结果 != 新动态操作状态::已完成) {
            return 增加引用结果;
        }
        const auto 关系 = 全局基础数据集.添加关系(
            动作动态节点, 结果动态节点, 基础外部关系类型::父子, 目标角色);
        if (!有效(关系)) {
            (void)撤销增加引用(结果动态节点);
            return 新动态操作状态::资源失败;
        }
        // L1已建立正式关系；后续读取只观察当前事实，不能撤销成功发表。
        return 新动态操作状态::已完成;
    } catch (const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"关联动作结果", L"动作目标或结果关联发生工程异常。", e.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"关联动作结果", L"动作目标或结果关联发生未知工程异常。");
    }
}

新动态建立结果 新_动态类::建立复合动态(
    稳定编码 主题存在节点,
    const std::vector<稳定编码>& 成员动态组) noexcept {
    新动态建立结果 结果;
    try {
        std::lock_guard 锁(新动态互斥);
        if (!结构仍存在()) return 结果;
        if (!存在服务_ || !二次特征服务_) {
            结果.状态 = 新动态操作状态::依赖未配置;
            return 结果;
        }
        if (成员动态组.size() < 2) {
            结果.状态 = 新动态操作状态::复合成员不足;
            return 结果;
        }
        if (!存在服务_->获取存在(主题存在节点)) {
            结果.状态 = 新动态操作状态::主题不属于存在树;
            return 结果;
        }

        std::set<std::uint64_t> 主题树{主题存在节点.值};
        std::vector<稳定编码> 待展开{主题存在节点};
        for (std::size_t i = 0; i < 待展开.size(); ++i) {
            for (const auto 子存在 : 存在服务_->查询直接子存在(待展开[i])) {
                if (主题树.insert(子存在.值).second) 待展开.push_back(子存在);
            }
        }

        auto 规范成员 = 成员动态组;
        std::sort(规范成员.begin(), 规范成员.end());
        if (std::adjacent_find(规范成员.begin(), 规范成员.end())
            != 规范成员.end()) {
            结果.状态 = 新动态操作状态::状态重复;
            return 结果;
        }

        struct 时间状态 final {
            新状态信息 状态;
        };
        struct 原子成员材料 final {
            新动态信息 动态;
            新状态信息 前状态;
            新状态信息 后状态;
        };
        std::map<std::uint64_t, 时间状态> 唯一状态;
        std::map<std::pair<std::uint64_t, std::uint64_t>,
            std::vector<原子成员材料>> 串行通道;
        std::set<std::uint64_t> 特征类型组;
        std::vector<稳定编码> 有序成员动态概念组;
        有序成员动态概念组.reserve(规范成员.size());
        for (const auto 成员节点 : 规范成员) {
            const auto 成员 = 获取动态(成员节点);
            if (!成员) {
                结果.状态 = 新动态操作状态::动态不存在;
                return 结果;
            }
            if (成员->种类 != 新动态种类::原子
                || 成员->状态节点组.size() != 2
                || !成员->动态概念节点) {
                结果.状态 = 新动态操作状态::不是原子动态;
                return 结果;
            }
            const auto 成员概念 = 动态概念服务_.获取动态概念(
                *成员->动态概念节点);
            if (!成员概念 || 成员概念->状态变化组.size() != 1) {
                结果.状态 = 新动态操作状态::概念不合法;
                return 结果;
            }
            有序成员动态概念组.push_back(*成员->动态概念节点);
            if (!主题树.contains(成员->主题存在节点.值)) {
                结果.状态 = 新动态操作状态::主题不属于存在树;
                return 结果;
            }
            const auto 前状态 = 状态服务_.获取状态(成员->状态节点组[0]);
            const auto 后状态 = 状态服务_.获取状态(成员->状态节点组[1]);
            if (!前状态 || !后状态) {
                结果.状态 = 新动态操作状态::状态不存在;
                return 结果;
            }
            if (前状态->被描述存在节点 != 成员->主题存在节点
                || 后状态->被描述存在节点 != 成员->主题存在节点) {
                结果.状态 = 新动态操作状态::主题不一致;
                return 结果;
            }
            const auto 前根 = 读取状态特征类型根(*前状态, 特征概念服务_);
            const auto 后根 = 读取状态特征类型根(*后状态, 特征概念服务_);
            if (!前根 || !后根) {
                结果.状态 = 新动态操作状态::结构不一致;
                return 结果;
            }
            if (前根 != 后根) {
                结果.状态 = 新动态操作状态::特征类型不一致;
                return 结果;
            }
            if (前状态->强时间.语义 != 新状态时间语义::实例绝对UTC
                || 后状态->强时间.语义 != 新状态时间语义::实例绝对UTC
                || 后状态->强时间.纳秒 <= 前状态->强时间.纳秒) {
                结果.状态 = 新动态操作状态::时间不合法;
                return 结果;
            }
            for (const auto* 状态指针 : {&*前状态, &*后状态}) {
                const auto& 状态 = *状态指针;
                const auto [位置, 新增] = 唯一状态.emplace(
                    状态.节点.值, 时间状态{状态});
                if (!新增 && 位置->second.状态 != 状态) {
                    结果.状态 = 新动态操作状态::结构不一致;
                    return 结果;
                }
            }
            const auto 特征类型 = *前根;
            特征类型组.insert(特征类型.值);
            串行通道[{成员->主题存在节点.值, 特征类型.值}].push_back(
                {*成员, *前状态, *后状态});
        }
        for (auto& [_, 通道] : 串行通道) {
            std::sort(通道.begin(), 通道.end(), [](const auto& 左, const auto& 右) {
                if (左.前状态.强时间.纳秒 != 右.前状态.强时间.纳秒) {
                    return 左.前状态.强时间.纳秒 < 右.前状态.强时间.纳秒;
                }
                return 左.动态.节点 < 右.动态.节点;
            });
            for (std::size_t i = 1; i < 通道.size(); ++i) {
                if (通道[i - 1].后状态.节点 != 通道[i].前状态.节点) {
                    结果.状态 = 新动态操作状态::端点不连续;
                    return 结果;
                }
            }
        }
        if (特征类型组.size() < 2) {
            结果.状态 = 新动态操作状态::跨特征不足;
            return 结果;
        }

        std::vector<新状态信息> 时间轴;
        时间轴.reserve(唯一状态.size());
        for (const auto& [_, 项] : 唯一状态) 时间轴.push_back(项.状态);
        std::sort(时间轴.begin(), 时间轴.end(), [](const auto& 左, const auto& 右) {
            if (左.强时间.纳秒 != 右.强时间.纳秒) {
                return 左.强时间.纳秒 < 右.强时间.纳秒;
            }
            return 左.节点 < 右.节点;
        });

        std::vector<std::pair<std::size_t, std::size_t>> 时间组;
        for (std::size_t 开始 = 0; 开始 < 时间轴.size();) {
            auto 结束 = 开始 + 1;
            while (结束 < 时间轴.size()
                && 时间轴[结束].强时间.纳秒 == 时间轴[开始].强时间.纳秒) {
                ++结束;
            }
            时间组.push_back({开始, 结束});
            开始 = 结束;
        }

        std::vector<新动态跨特征时间项> 跨特征时间组;
        std::set<std::pair<std::uint64_t, std::uint64_t>> 已比较;
        const auto 计算一对 = [&](const 新状态信息& 前,
            const 新状态信息& 后) -> bool {
            const auto 前根 = 读取状态特征类型根(前, 特征概念服务_);
            const auto 后根 = 读取状态特征类型根(后, 特征概念服务_);
            if (!前根 || !后根) return false;
            if (前根 == 后根) return true;
            const auto 键 = std::pair{前.节点.值, 后.节点.值};
            if (!已比较.insert(键).second) return true;
            const auto 计算 = 二次特征服务_->比较状态出现时间(
                {前.节点, *前根, 前.强时间.纳秒},
                {后.节点, *后根, 后.强时间.纳秒});
            if (计算.状态 != 新二次特征计算状态::已完成
                || !计算.二次特征类型概念节点
                || !计算.结果值域概念节点 || !计算.结果值) {
                return false;
            }
            跨特征时间组.push_back({前.节点, 后.节点,
                *前根, *后根,
                *计算.二次特征类型概念节点,
                *计算.结果值域概念节点, *计算.结果值});
            return true;
        };
        for (std::size_t g = 0; g < 时间组.size(); ++g) {
            const auto [开始, 结束] = 时间组[g];
            for (auto i = 开始; i < 结束; ++i) {
                for (auto j = i + 1; j < 结束; ++j) {
                    if (!计算一对(时间轴[i], 时间轴[j])) {
                        结果.状态 = 新动态操作状态::二次特征计算失败;
                        return 结果;
                    }
                }
            }
            if (g + 1 == 时间组.size()) continue;
            const auto [下开始, 下结束] = 时间组[g + 1];
            for (auto i = 开始; i < 结束; ++i) {
                for (auto j = 下开始; j < 下结束; ++j) {
                    if (!计算一对(时间轴[i], 时间轴[j])) {
                        结果.状态 = 新动态操作状态::二次特征计算失败;
                        return 结果;
                    }
                }
            }
        }
        if (跨特征时间组.empty()) {
            结果.状态 = 新动态操作状态::跨特征不足;
            return 结果;
        }
        std::sort(跨特征时间组.begin(), 跨特征时间组.end(),
            [](const auto& 左, const auto& 右) {
                if (左.前状态节点 != 右.前状态节点) {
                    return 左.前状态节点 < 右.前状态节点;
                }
                return 左.后状态节点 < 右.后状态节点;
            });

        auto 时间项组 = 建立复合时间项组(跨特征时间组);
        if (!时间项组) {
            结果.状态 = 新动态操作状态::资源失败;
            return 结果;
        }
        const auto 动态节点 = 全局基础数据集.新建节点();
        std::vector<稳定编码> 已写字段;
        std::vector<稳定编码> 已写关系;
        std::vector<稳定编码> 已增加引用;
        std::optional<稳定编码> 已建实例概念;
        std::optional<稳定编码> 已写概念字段;
        auto 失败清理 = [&]() noexcept {
            if (已写概念字段) {
                (void)全局基础数据集.删除字段(*已写概念字段);
                已写概念字段.reset();
            }
            if (已建实例概念) {
                (void)动态概念服务_.删除实例动态概念(
                    *已建实例概念, 动态节点);
                已建实例概念.reset();
            }
            for (auto 关系 = 已写关系.rbegin(); 关系 != 已写关系.rend(); ++关系) {
                (void)全局基础数据集.删除关系(*关系);
            }
            for (auto 引用 = 已增加引用.rbegin(); 引用 != 已增加引用.rend(); ++引用) {
                (void)撤销增加引用(*引用);
            }
            for (auto 字段 = 已写字段.rbegin(); 字段 != 已写字段.rend(); ++字段) {
                (void)全局基础数据集.删除字段(*字段);
            }
            清理复合时间项组(*时间项组);
            if (有效(动态节点)) (void)全局基础数据集.删除节点(动态节点);
        };
        if (!有效(动态节点)) {
            失败清理();
            结果.状态 = 新动态操作状态::资源失败;
            return 结果;
        }
        auto 记录 = [&](稳定编码 字段) {
            if (!有效(字段)) return false;
            已写字段.push_back(字段);
            return true;
        };
        bool 完整 = 记录(全局基础数据集.添加字段节点(
                动态节点, 动态节点类型字段, 动态节点类型))
            && 记录(全局基础数据集.添加字段值(
                动态节点, 动态种类字段,
                基础值{static_cast<std::int64_t>(新动态种类::复合)}))
            && 记录(全局基础数据集.添加字段节点(
                动态节点, 动态主题存在字段, 主题存在节点))
            && 记录(全局基础数据集.添加字段值(
                动态节点, 动态被引用次数字段, 基础值{std::int64_t{0}}));
        for (auto& 时间项 : *时间项组) {
            if (!完整) break;
            const auto 字段 = 全局基础数据集.添加字段节点(
                动态节点, 复合时间项字段, 时间项.节点);
            if (!有效(字段)) 完整 = false;
            else 时间项.持有字段 = 字段;
        }
        if (!完整) {
            失败清理();
            结果.状态 = 新动态操作状态::资源失败;
            return 结果;
        }
        for (const auto 成员节点 : 规范成员) {
            if (增加引用(成员节点) != 新动态操作状态::已完成) {
                失败清理();
                结果.状态 = 新动态操作状态::资源失败;
                return 结果;
            }
            已增加引用.push_back(成员节点);
            const auto 关系 = 全局基础数据集.添加关系(
                动态节点, 成员节点, 基础外部关系类型::父子,
                新复合动态成员关系角色);
            if (!有效(关系)) {
                失败清理();
                结果.状态 = 新动态操作状态::资源失败;
                return 结果;
            }
            已写关系.push_back(关系);
        }

        std::vector<动态概念特征项> 概念特征组;
        概念特征组.reserve(跨特征时间组.size());
        for (std::size_t i = 0; i < 跨特征时间组.size(); ++i) {
            const auto& 时间项 = 跨特征时间组[i];
            概念特征组.push_back({static_cast<std::int64_t>(i),
                时间项.二次特征类型概念节点, 时间项.时间差纳秒,
                时间项.结果值域概念节点,
                时间项.前状态节点, 时间项.后状态节点});
        }
        const auto 概念结果 = 动态概念服务_.建立复合实例动态概念(
            动态节点, 有序成员动态概念组, 概念特征组);
        if (概念结果.状态 != 动态概念操作状态::已建立
            || !概念结果.概念节点) {
            失败清理();
            结果.状态 = 新动态操作状态::实例概念失败;
            return 结果;
        }
        已建实例概念 = *概念结果.概念节点;
        const auto 概念字段 = 全局基础数据集.添加字段节点(
            动态节点, 动态概念字段, *概念结果.概念节点);
        if (!有效(概念字段)) {
            失败清理();
            结果.状态 = 新动态操作状态::资源失败;
            return 结果;
        }
        已写概念字段 = 概念字段;

        const auto 读回 = 获取动态(动态节点);
        if (!读回 || 读回->种类 != 新动态种类::复合
            || 读回->主题存在节点 != 主题存在节点
            || 读回->成员动态节点组 != 规范成员
            || 读回->状态节点组.size() != 时间轴.size()
            || 读回->跨特征时间组 != 跨特征时间组
            || 读回->动态概念节点 != 概念结果.概念节点
            || 读回->被引用次数 != 0) {
            失败清理();
            结果.状态 = 新动态操作状态::结构不一致;
            return 结果;
        }
        结果.状态 = 新动态操作状态::已完成;
        结果.动态节点 = 动态节点;
        结果.动态概念节点 = *概念结果.概念节点;
        return 结果;
    } catch (...) {
        结果.状态 = 新动态操作状态::资源失败;
        结果.动态节点.reset();
        结果.动态概念节点.reset();
        return 结果;
    }
}

std::optional<新动态信息> 新_动态类::获取动态(
    稳定编码 动态节点) const noexcept {
    bool 已概念化动作读取 = false;
    try {
        std::lock_guard 锁(新动态互斥);
        if (!是动态节点(动态节点)) return std::nullopt;
        const auto 种类值 = 读取唯一I64字段(动态节点, 动态种类字段);
        const auto 主题 = 读取唯一节点字段(动态节点, 动态主题存在字段);
        const auto 引用 = 读取唯一I64字段(动态节点, 动态被引用次数字段);
        if (!种类值 || !主题 || !引用 || 引用->second < 0) return std::nullopt;

        if (种类值->second == static_cast<std::int64_t>(新动态种类::原子)) {
            const auto 状态组 = 读取有序状态组(动态节点);
            const auto 概念 = 读取唯一节点字段(动态节点, 动态概念字段);
            const auto 概念信息 = 概念
                ? 动态概念服务_.获取动态概念(*概念) : std::nullopt;
            if (!状态组 || 状态组->size() != 2
                || !读取复合成员组(动态节点).empty()
                || !全局基础数据集.查询字段(
                    动态节点, 复合时间项字段).empty()
                || !概念信息
                || (概念信息->种类 == 动态概念种类::实例
                    && 概念信息->对应动态节点 != 动态节点)) {
                return std::nullopt;
            }
            新动态信息 信息;
            信息.节点 = 动态节点;
            信息.种类 = 新动态种类::原子;
            信息.主题存在节点 = *主题;
            信息.状态节点组 = *状态组;
            信息.动态概念节点 = *概念;
            信息.被引用次数 = 引用->second;
            return 信息;
        }
        if (种类值->second == static_cast<std::int64_t>(新动态种类::动作)) {
            const auto 标志组 = 全局基础数据集.查询字段(动态节点, 动作已概念化字段);
            const auto 标志 = 读取唯一I64字段(动态节点, 动作已概念化字段);
            const auto 冻结能力 = 读取唯一节点字段(动态节点, 动作冻结能力字段);
            const auto 冻结方法 = 读取唯一节点字段(动态节点, 动作冻结抽象方法字段);
            const auto 冻结方法组 = 全局基础数据集.查询字段(动态节点, 动作冻结抽象方法字段);
            const auto 能力类别组 = 全局基础数据集.查询字段(动态节点, 动作冻结能力类别字段);
            const auto 能力类别值 = 读取唯一I64字段(动态节点, 动作冻结能力类别字段);
            const bool 旧能力编码 = 能力类别组.empty();
            const auto 能力类别 = 能力类别值
                ? static_cast<动作能力定义类别>(能力类别值->second) : 动作能力定义类别::方法能力;
            const bool 方法能力 = 能力类别 == 动作能力定义类别::方法能力;
            const bool 治理能力 = 能力类别 == 动作能力定义类别::内部治理能力;
            const auto C字段组 = 全局基础数据集.查询字段(动态节点, 动态概念字段);
            const bool 已概念化 = !标志组.empty();
            已概念化动作读取 = 已概念化;
            if (已概念化) {
                if (!标志 || 标志->second != 1 || C字段组.size() != 1 || !冻结能力
                    || (!旧能力编码 && !能力类别值) || (!方法能力 && !治理能力)
                    || (方法能力 && !冻结方法) || (治理能力 && !冻结方法组.empty()))
                    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取动作动态", L"已概念化动作缺少完整冻结身份或概念。");
            } else if (!C字段组.empty()
                || !全局基础数据集.查询字段(动态节点, 动作冻结能力字段).empty()
                || !冻结方法组.empty() || !能力类别组.empty()
                || !全局基础数据集.查询字段(动态节点, 动作目标状态特征字段).empty())
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取动作动态", L"动作概念化标志缺失，不能伪装旧动作。");
            const auto 读取动作 = [&]() -> std::optional<新动态信息> {
            const auto 定义 = 读取唯一节点字段(动态节点, 动作定义字段);
            const auto 来源 = 读取唯一节点字段(动态节点, 动作来源字段);
            const auto 目标存在 = 读取唯一节点字段(动态节点, 动作目标存在字段);
            const auto 词条字段组=全局基础数据集.查询字段(动态节点,动作目标词条字段);
            const auto 目标词条=读取唯一节点字段(动态节点,动作目标词条字段);
            const auto 目标种类组 = 全局基础数据集.查询字段(动态节点, 动作目标种类字段);
            const auto 目标种类值 = 读取唯一I64字段(动态节点, 动作目标种类字段);
            if (目标种类组.size() > 1
                || (!目标种类组.empty() && !目标种类值)) return std::nullopt;
            const auto 目标种类 = 目标种类值 ? 目标种类值->second
                : static_cast<std::int64_t>(新动作目标种类::普通存在);
            if (目标种类 != static_cast<std::int64_t>(新动作目标种类::普通存在)
                && 目标种类 != static_cast<std::int64_t>(新动作目标种类::任务虚拟存在)
                && 目标种类 != static_cast<std::int64_t>(新动作目标种类::方法虚拟存在)
                && 目标种类 != static_cast<std::int64_t>(新动作目标种类::词条)
                && 目标种类 != static_cast<std::int64_t>(新动作目标种类::语言材料范围)) {
                return std::nullopt;
            }
            const bool 内部目标 = 目标种类
                == static_cast<std::int64_t>(新动作目标种类::任务虚拟存在);
            const bool 方法目标 = 目标种类
                == static_cast<std::int64_t>(新动作目标种类::方法虚拟存在);
            const bool 虚拟目标 = 内部目标 || 方法目标;
            const bool 词条目标=目标种类==static_cast<std::int64_t>(新动作目标种类::词条);
            const bool 语言范围目标 = 目标种类 == static_cast<std::int64_t>(新动作目标种类::语言材料范围);
            if (语言范围目标 && (!已概念化 || !方法能力)) return std::nullopt;
            std::optional<稳定编码> 语言输入材料;
            const auto 输入字段组 = 全局基础数据集.查询字段(动态节点, 动作语言输入材料字段);
            if (!输入字段组.empty()) {
                if (!语言范围目标 || 输入字段组.size() != 1) return std::nullopt;
                const auto* 编码 = std::get_if<稳定编码>(&输入字段组.front().内容);
                if (!编码 || !有效(*编码)) return std::nullopt;
                语言输入材料 = *编码;
            }
            if((!词条目标&&!词条字段组.empty())||(词条目标&&(!已概念化||!方法能力
                ||词条字段组.size()!=1||!目标词条)))return std::nullopt;
            const auto 目标方法 = 读取唯一节点字段(动态节点, 动作目标方法字段);
            const auto 目标任务 = 读取唯一节点字段(动态节点, 动作目标任务字段);
            const auto 目标虚拟存在 = 读取唯一节点字段(动态节点, 动作目标虚拟存在字段);
            const auto 状态特征组 = 全局基础数据集.查询字段(动态节点, 动作目标状态特征字段);
            auto 状态特征 = 读取唯一节点字段(动态节点, 动作目标状态特征字段);
            if ((!状态特征组.empty() && !状态特征)
                || (旧能力编码 && !状态特征组.empty())) return std::nullopt;
            if (!方法目标 && !全局基础数据集.查询字段(动态节点, 动作目标方法字段).empty())
                return std::nullopt;
            if (内部目标) {
                if (!目标任务 || !目标虚拟存在
                    || (!旧能力编码 && !状态特征)
                    || !全局基础数据集.查询字段(动态节点, 动作目标存在字段).empty()) {
                    return std::nullopt;
                }
            } else if (方法目标) {
                if (!目标方法 || !目标虚拟存在 || !状态特征 || 旧能力编码
                    || !全局基础数据集.查询字段(动态节点, 动作目标存在字段).empty()
                    || !全局基础数据集.查询字段(动态节点, 动作目标任务字段).empty())
                    return std::nullopt;
            } else if (词条目标) {
                if(!全局基础数据集.查询字段(动态节点,动作目标存在字段).empty()
                    ||!全局基础数据集.查询字段(动态节点,动作目标任务字段).empty()
                    ||!全局基础数据集.查询字段(动态节点,动作目标虚拟存在字段).empty()
                    ||!状态特征组.empty())return std::nullopt;
            } else if (!目标存在
                || !全局基础数据集.查询字段(动态节点, 动作目标任务字段).empty()
                || !全局基础数据集.查询字段(动态节点, 动作目标虚拟存在字段).empty()
                || !状态特征组.empty()) {
                return std::nullopt;
            }
            const auto 目标特征组 = 全局基础数据集.查询字段(
                动态节点, 动作目标特征字段);
            const auto 时间语义 = 读取唯一I64字段(动态节点, 动作时间语义字段);
            const auto 时间纳秒 = 读取唯一I64字段(动态节点, 动作时间纳秒字段);
            const auto 结果组 = 读取动作结果组(动态节点);
            const auto 直接状态组 = 读取有序状态组(动态节点);
            if (!定义 || !来源
                || 目标特征组.size() > 1 || !时间语义 || !时间纳秒
                || 时间语义->second
                    != static_cast<std::int64_t>(新状态时间语义::实例绝对UTC)
                || 时间纳秒->second < 0 || !结果组
                || !直接状态组 || !直接状态组->empty()
                || !读取复合成员组(动态节点).empty()
                || !全局基础数据集.查询字段(
                    动态节点, 复合时间项字段).empty()
                || 全局基础数据集.查询字段(动态节点, 动态概念字段).size() > 1) {
                return std::nullopt;
            }
            std::optional<稳定编码> 目标特征;
            if (!目标特征组.empty()) {
                const auto* 节点 = std::get_if<稳定编码>(
                    &目标特征组.front().内容);
                // 历史动作的目标特征后来被删除时照样返回记录：只给编码，类型以冻结的动作定义为准（2026-11-11用户裁决）。
                if (!节点) return std::nullopt;
                目标特征 = *节点;
            }
            if ((虚拟目标 || 语言范围目标) && !目标特征) return std::nullopt;
            // 旧内部动作入口仅表达状态动作；新能力必须独立记录 stateF，不能从目标 F 猜测。
            if (内部目标 && 旧能力编码 && 方法能力) 状态特征 = 目标特征;
            if (内部目标 && !状态特征) return std::nullopt;
            const auto 概念字段组 = 全局基础数据集.查询字段(动态节点, 动态概念字段);
            std::optional<稳定编码> 动作概念;
            if (!概念字段组.empty()) {
                const auto 编码 = 读取唯一节点字段(动态节点, 动态概念字段);
                const auto 概念 = 编码 ? 动态概念服务_.获取动态概念(*编码) : std::nullopt;
                if (!概念 || 概念->定义类别 != 动态概念定义类别::动作 || !概念->动作定义
                    || 概念->动作定义->能力定义节点 != 冻结能力
                    || 概念->动作定义->能力类别 != 能力类别
                    || 概念->动作定义->抽象方法节点 != 冻结方法
                    || (治理能力 && 概念->动作定义->能力定义节点 != *定义)
                    || (方法能力 && 概念->动作定义->能力定义节点 != 概念->动作定义->抽象方法节点
                        && (!内部目标 || 概念->动作定义->能力定义节点 != *定义))
                    || 概念->动作定义->作用目标.对象类别 != (内部目标
                        ? 动作参数对象类别::任务虚拟存在 : 方法目标
                        ? 动作参数对象类别::方法虚拟存在 : 词条目标
                        ? 动作参数对象类别::词条 : 语言范围目标
                        ? 动作参数对象类别::语言材料范围 : 动作参数对象类别::普通世界))
                    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取动作动态", L"动作概念类别或角色不一致。");
                if (治理能力 && !虚拟目标) {
                    // 包含按来源去重和组合读回的递归入口；动态锁内禁止完整投影反调task锁。
                    if (!动作方法定义提供者_ || !存在服务_ || !动作特征读取_ || !目标特征
                        || !动作方法定义提供者_->核验普通治理动作定义(*概念->动作定义))
                        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取动作动态",
                            L"普通治理动作缺少正式不可变定义、实际目标特征或读取提供者。");
                }
                // 历史动作是已发生的事实：读取只核记录本身与冻结定义，不按目标存在当前特征组
                // 或主体/目标当前专属概念核对；目标后续删特征或概念归属变化不改变这条记录。
                if (!语言范围目标 && 目标特征 && 动作特征读取_ && 节点仍存在(*目标特征)) {
                    const auto f = 动作特征读取_->获取特征(*目标特征);
                    const auto ft = f ? 特征概念服务_.比较单特征概念(f->特征概念节点, f->特征概念节点) : 单特征概念关系结果{};
                    if (ft.状态 != 特征概念规则状态::已完成
                        || 概念->动作定义->目标特征类型概念节点 != ft.特征类型根)
                        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取动作动态", L"动作目标特征类型不一致。");
                } else if (!目标特征 && 概念->动作定义->目标特征类型概念节点)
                    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取动作动态", L"无目标特征的动作携带目标类型约束。");
                动作概念 = 编码;
            }
            for (const auto& 关联 : *结果组) {
                if (关联.结果动态节点 == 动态节点) return std::nullopt;
                const auto 结果种类 = 读取唯一I64字段(
                    关联.结果动态节点, 动态种类字段);
                if (!结果种类
                    || 结果种类->second
                        == static_cast<std::int64_t>(新动态种类::动作)
                    || !获取动态(关联.结果动态节点)) {
                    return std::nullopt;
                }
            }
            新动态信息 信息;
            信息.节点 = 动态节点;
            信息.种类 = 新动态种类::动作;
            信息.主题存在节点 = *主题;
            信息.动作定义节点 = *定义;
            信息.动作来源节点 = *来源;
            信息.动作目标种类 = static_cast<新动作目标种类>(目标种类);
            if (内部目标) {
                信息.动作目标任务虚拟存在 = 新任务虚拟存在引用{
                    *目标任务, *目标虚拟存在, *状态特征};
            } else if (方法目标) {
                信息.动作目标方法虚拟存在 = 新方法虚拟存在引用{
                    *目标方法, *目标虚拟存在, *状态特征};
            } else if(词条目标){
                信息.动作目标词条节点=*目标词条;
            } else {
                信息.动作目标存在节点 = *目标存在;
            }
            信息.动作目标特征节点 = 目标特征;
            信息.动作语言输入材料节点 = 语言输入材料;
            信息.动作时间 = 新状态强时间{
                新状态时间语义::实例绝对UTC, 时间纳秒->second};
            信息.动作结果组 = *结果组;
            信息.动态概念节点 = 动作概念;
            信息.被引用次数 = 引用->second;
            return 信息;
            };
            const auto 信息 = 读取动作();
            if (已概念化 && !信息)
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取动作动态", L"已概念化动作的正式实例结构不完整。");
            return 信息;
        }
        if (种类值->second != static_cast<std::int64_t>(新动态种类::复合)) {
            return std::nullopt;
        }
        const auto 直接状态组 = 读取有序状态组(动态节点);
        const auto 成员组 = 读取复合成员组(动态节点);
        const auto 时间特征组 = 读取复合时间组(动态节点);
        const auto 概念 = 读取唯一节点字段(动态节点, 动态概念字段);
        const auto 概念信息 = 概念
            ? 动态概念服务_.获取动态概念(*概念) : std::nullopt;
        if (!直接状态组 || !直接状态组->empty()
            || 成员组.size() < 2 || !时间特征组 || 时间特征组->empty()
            || !概念信息
            || (概念信息->种类 == 动态概念种类::实例
                && 概念信息->对应动态节点 != 动态节点)) {
            return std::nullopt;
        }
        std::map<std::uint64_t, 新状态信息> 状态索引;
        std::set<std::uint64_t> 特征类型组;
        std::map<std::pair<std::uint64_t, std::uint64_t>,
            std::vector<std::pair<新状态信息, 新状态信息>>> 串行通道;
        for (const auto 成员节点 : 成员组) {
            const auto 成员 = 获取动态(成员节点);
            if (!成员 || 成员->种类 != 新动态种类::原子
                || 成员->状态节点组.size() != 2
                || !成员->动态概念节点) return std::nullopt;
            const auto 前状态 = 状态服务_.获取状态(成员->状态节点组[0]);
            const auto 后状态 = 状态服务_.获取状态(成员->状态节点组[1]);
            if (!前状态 || !后状态
                || 前状态->被描述存在节点 != 成员->主题存在节点
                || 后状态->被描述存在节点 != 成员->主题存在节点
                || 前状态->强时间.语义 != 新状态时间语义::实例绝对UTC
                || 后状态->强时间.语义 != 新状态时间语义::实例绝对UTC
                || 后状态->强时间.纳秒 <= 前状态->强时间.纳秒) {
                return std::nullopt;
            }
            for (const auto* 状态指针 : {&*前状态, &*后状态}) {
                const auto& 状态 = *状态指针;
                const auto [位置, 新增] = 状态索引.emplace(状态.节点.值, 状态);
                if (!新增 && 位置->second != 状态) return std::nullopt;
            }
            const auto 前根 = 读取状态特征类型根(*前状态, 特征概念服务_);
            const auto 后根 = 读取状态特征类型根(*后状态, 特征概念服务_);
            if (!前根 || !后根 || 前根 != 后根) return std::nullopt;
            const auto 特征类型 = *前根;
            特征类型组.insert(特征类型.值);
            串行通道[{成员->主题存在节点.值, 特征类型.值}].push_back(
                {*前状态, *后状态});
        }
        if (特征类型组.size() < 2) return std::nullopt;
        for (auto& [_, 通道] : 串行通道) {
            std::sort(通道.begin(), 通道.end(), [](const auto& 左, const auto& 右) {
                if (左.first.强时间.纳秒 != 右.first.强时间.纳秒) {
                    return 左.first.强时间.纳秒 < 右.first.强时间.纳秒;
                }
                return 左.first.节点 < 右.first.节点;
            });
            for (std::size_t i = 1; i < 通道.size(); ++i) {
                if (通道[i - 1].second.节点 != 通道[i].first.节点) {
                    return std::nullopt;
                }
            }
        }
        for (const auto& 时间 : *时间特征组) {
            const auto 前 = 状态索引.find(时间.前状态节点.值);
            const auto 后 = 状态索引.find(时间.后状态节点.值);
            if (前 == 状态索引.end() || 后 == 状态索引.end()) return std::nullopt;
            const auto 前根 = 读取状态特征类型根(前->second, 特征概念服务_);
            const auto 后根 = 读取状态特征类型根(后->second, 特征概念服务_);
            if (!前根 || !后根 || 前根 != 时间.前特征类型概念节点
                || 后根 != 时间.后特征类型概念节点 || 前根 == 后根
                || 计算饱和时间差(前->second.强时间.纳秒,
                    后->second.强时间.纳秒) != 时间.时间差纳秒) {
                return std::nullopt;
            }
        }
        std::vector<const 新状态信息*> 排序状态;
        for (const auto& [_, 状态] : 状态索引) 排序状态.push_back(&状态);
        std::sort(排序状态.begin(), 排序状态.end(), [](const auto* 左, const auto* 右) {
            if (左->强时间.纳秒 != 右->强时间.纳秒) {
                return 左->强时间.纳秒 < 右->强时间.纳秒;
            }
            return 左->节点 < 右->节点;
        });
        新动态信息 信息;
        信息.节点 = 动态节点;
        信息.种类 = 新动态种类::复合;
        信息.主题存在节点 = *主题;
        for (const auto* 状态 : 排序状态) 信息.状态节点组.push_back(状态->节点);
        信息.成员动态节点组 = 成员组;
        信息.跨特征时间组 = *时间特征组;
        信息.动态概念节点 = *概念;
        信息.被引用次数 = 引用->second;
        return 信息;
    } catch (...) {
        if (已概念化动作读取)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取动作动态", L"已概念化动作读取发生工程异常。");
        return std::nullopt;
    }
}

bool 新_动态类::是动态节点(稳定编码 节点) const noexcept {
    try {
        std::lock_guard 锁(新动态互斥);
        if (!结构仍存在() || !节点仍存在(节点)) return false;
        const auto 类型 = 读取唯一节点字段(节点, 动态节点类型字段);
        return 类型 && *类型 == 动态节点类型;
    } catch (...) {
        return false;
    }
}

std::vector<稳定编码> 新_动态类::按主题查询动态(
    稳定编码 主题存在节点) const noexcept {
    std::vector<稳定编码> 结果;
    try {
        std::lock_guard 锁(新动态互斥);
        for (const auto 节点 : 查询全部动态节点()) {
            const auto 信息 = 获取动态(节点);
            if (信息 && 信息->主题存在节点 == 主题存在节点) 结果.push_back(节点);
        }
    } catch (...) {}
    return 结果;
}

std::vector<稳定编码> 新_动态类::按状态查询动态(
    稳定编码 状态节点) const noexcept {
    std::vector<稳定编码> 结果;
    try {
        std::lock_guard 锁(新动态互斥);
        if (!结构仍存在())
            throw std::runtime_error("dynamic state query schema unavailable");
        // 直接核对正式登记，不能沿容错枚举跳过已登记但损坏的动态。
        std::set<稳定编码> 已读;
        for (const auto& 登记 : 全局基础数据集.查询目标字段(
            动态节点类型, 动态节点类型字段)) {
            const auto 节点 = 登记.所属节点;
            if (!节点仍存在(节点))
                throw std::runtime_error("registered dynamic node is missing");
            if (!已读.insert(节点).second) continue;
            const auto 信息 = 获取动态(节点);
            if (!信息)
                throw std::runtime_error("registered dynamic cannot be read by state query");
            if (std::find(信息->状态节点组.begin(),
                信息->状态节点组.end(), 状态节点) != 信息->状态节点组.end()) {
                结果.push_back(节点);
            }
        }
        std::sort(结果.begin(), 结果.end());
    } catch (const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"按状态查询动态",
            L"正式动态读取异常，不能将故障解释为无动态证据。", e.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"按状态查询动态",
            L"未知工程读取异常，不能返回无证据结果。");
    }
    return 结果;
}

std::vector<稳定编码> 新_动态类::按概念查询动态(
    稳定编码 动态概念节点) const noexcept {
    std::vector<稳定编码> 结果;
    try {
        std::lock_guard 锁(新动态互斥);
        for (const auto 节点 : 查询全部动态节点()) {
            const auto 信息 = 获取动态(节点);
            if (信息 && 信息->动态概念节点
                && *信息->动态概念节点 == 动态概念节点) 结果.push_back(节点);
        }
    } catch (...) {}
    return 结果;
}

新动态操作状态 新_动态类::采用聚合动态概念(
    稳定编码 动态节点,
    稳定编码 聚合动态概念节点) noexcept {
    try {
        std::lock_guard 锁(新动态互斥);
        const auto 动态信息 = 获取动态(动态节点);
        if (!动态信息) return 节点仍存在(动态节点)
            ? 新动态操作状态::结构不一致 : 新动态操作状态::动态不存在;
        if (动态信息->种类 == 新动态种类::动作) {
            return 新动态操作状态::概念不合法;
        }
        if (!动态信息->动态概念节点) {
            return 新动态操作状态::概念不合法;
        }
        const auto 原概念 = 动态概念服务_.获取动态概念(
            *动态信息->动态概念节点);
        const auto 新概念 = 动态概念服务_.获取动态概念(
            聚合动态概念节点);
        if (!原概念 || 原概念->种类 != 动态概念种类::实例
            || 原概念->对应动态节点 != 动态节点
            || !新概念 || 新概念->种类 != 动态概念种类::聚合
            || 原概念->定义类别 != 动态概念定义类别::变化
            || 新概念->定义类别 != 动态概念定义类别::变化) {
            return 新动态操作状态::概念不合法;
        }
        const auto 上位 = 动态概念服务_.查询上位动态概念(
            *动态信息->动态概念节点);
        if (std::find(上位.begin(), 上位.end(), 聚合动态概念节点)
            == 上位.end()) return 新动态操作状态::概念不合法;

        const auto 字段组 = 全局基础数据集.查询字段(动态节点, 动态概念字段);
        if (字段组.size() != 1) return 新动态操作状态::结构不一致;
        const auto* 原目标 = std::get_if<稳定编码>(&字段组.front().内容);
        if (!原目标 || *原目标 != *动态信息->动态概念节点) {
            return 新动态操作状态::结构不一致;
        }
        if (!全局基础数据集.修改字段节点(
            字段组.front().编码, 聚合动态概念节点)) {
            return 新动态操作状态::资源失败;
        }
        const auto 更新后 = 获取动态(动态节点);
        if (!更新后 || !更新后->动态概念节点
            || *更新后->动态概念节点 != 聚合动态概念节点) {
            (void)全局基础数据集.修改字段节点(
                字段组.front().编码, *动态信息->动态概念节点);
            return 新动态操作状态::结构不一致;
        }
        if (!全局基础数据集.有入向字段引用(*动态信息->动态概念节点)
            && !动态概念服务_.删除实例动态概念(*动态信息->动态概念节点, 动态节点)
            && !全局基础数据集.有入向字段引用(*动态信息->动态概念节点)) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"采用聚合动态概念", L"旧实例概念没有外部引用却无法完整删除。");
        }
        return 新动态操作状态::已完成;
    } catch (...) {
        return 新动态操作状态::资源失败;
    }
}


// 引用计数与引用边须共同发表。原独立写口仍使用同一互斥，准备期间不能穿插其读回/回滚。
struct 新动态计数准备::实现 final {
    const 新_动态类* owner = nullptr;
    std::thread::id 线程 = std::this_thread::get_id();
    std::unique_lock<std::recursive_mutex> 锁{新动态互斥};
    基础节点组追加请求 请求;
    bool 已封存 = false, 已结束 = false;
    std::optional<基础封存追加片段> 片段;
    std::optional<基础片段发布回执> 回执;

    实现() {
        核对动态计数写入无准备();
        动态活动计数准备 = this;
    }
    void 释放锁() noexcept {
        if (!锁.owns_lock()) return;
        if (线程 != std::this_thread::get_id() || 动态活动计数准备 != this)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"动态计数参与", L"计数准备释放资格不符");
        动态活动计数准备 = nullptr;
        锁.unlock();
    }
    void 核对(const 新_动态类* o) const noexcept {
        if (owner != o || 线程 != std::this_thread::get_id())
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"动态计数参与", L"准备跨owner或跨线程使用");
    }
    ~实现() noexcept {
        if (锁.owns_lock() && 线程 != std::this_thread::get_id())
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"动态计数参与", L"持锁准备不能跨线程销毁");
        // 未发表仅释放准备；已发表从不恢复旧计数或撤销事实。
        释放锁();
    }
};
新动态计数准备::新动态计数准备(std::unique_ptr<实现> p) noexcept : 实现_(std::move(p)) {}
新动态计数准备::~新动态计数准备() = default;
新动态计数准备::新动态计数准备(新动态计数准备&&) noexcept = default;
新动态计数准备& 新动态计数准备::operator=(新动态计数准备&&) noexcept = default;

新动态计数准备结果 新_动态类::准备引用计数参与(
    const std::vector<新引用计数变化>& 输入) noexcept {
    using S = 新动态操作状态;
    try {
        if (输入.empty()) return {S::入口拒绝, {}};
        std::map<稳定编码, std::int64_t> 合并;
        const auto 最大 = (std::numeric_limits<std::int64_t>::max)();
        const auto 最小 = (std::numeric_limits<std::int64_t>::min)();
        for (const auto& x : 输入) {
            if (!有效(x.节点)) return {S::入口拒绝, {}};
            auto& v = 合并[x.节点];
            if ((x.增量 > 0 && v > 最大 - x.增量)
                || (x.增量 < 0 && v < 最小 - x.增量)) return {S::引用计数溢出, {}};
            v += x.增量;
        }
        std::vector<稳定编码> 节点组;
        for (const auto& [n, d] : 合并) if (d != 0) 节点组.push_back(n);
        if (节点组.empty()) return {S::入口拒绝, {}};
        auto p = std::make_unique<新动态计数准备::实现>();
        p->owner = this;
        if (!有效(动态节点类型) || !有效(动态节点类型字段) || !有效(动态被引用次数字段))
            return {S::入口拒绝, {}};
        // 本轮一次L1读取；发布时由L1判断是否仍适用，封存/完成不再核同旧快照。
        const auto 批 = 全局基础数据集.查询节点组完整结构(节点组);
        if (批.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
        if (批.状态 == 基础结构操作状态::节点不存在) return {S::动态不存在, {}};
        if (批.状态 != 基础结构操作状态::已完成 || 批.节点组.size() != 节点组.size())
            return {S::结构不一致, {}};
        for (const auto& item : 批.节点组) {
            if (!item.快照) return {S::动态不存在, {}};
            const auto& n = *item.快照;
            const 基础字段关系* 计数 = nullptr;
            const 基础字段关系* 类型 = nullptr;
            for (const auto& f : n.结构.字段组) {
                if (f.字段节点 == 动态被引用次数字段) {
                    if (计数) return {S::结构不一致, {}};
                    计数 = &f;
                }
                if (f.字段节点 == 动态节点类型字段) {
                    if (类型) return {S::结构不一致, {}};
                    类型 = &f;
                }
            }
            if (!类型 || 类型->内容 != 基础字段内容{动态节点类型} || !计数)
                return {S::结构不一致, {}};
            const auto* material = std::get_if<基础值>(&计数->内容);
            const auto* count = material ? std::get_if<std::int64_t>(&material->材料) : nullptr;
            if (!count || *count < 0) return {S::结构不一致, {}};
            const auto d = 合并.at(item.查询节点);
            if ((d > 0 && *count > 最大 - d) || (d < 0 && *count < 最小 - d))
                return {S::引用计数溢出, {}};
            const auto 新计数 = *count + d;
            if (新计数 < 0) return {S::入口拒绝, {}};
            p->请求.预期联合节点组.push_back(n);
            // 本叶终结减持时Δ仍由场景保持；归零退出及递归回收不属于本参与入口。
            if (新计数 == 0) return {S::入口拒绝, {}};
            p->请求.替换字段组.push_back({计数->编码, 基础值{新计数}});
        }
        return {S::已完成, 新动态计数准备{std::move(p)}};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (const std::length_error&) { return {S::资源失败, {}}; }
    catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"准备动态计数参与", L"引用计数构造发生未解释工程异常");
    }
}
基础封存追加片段 新_动态类::封存计数参与(新动态计数准备& 准备) const {
    if (!准备.实现_) throw std::logic_error("reference count preparation is absent");
    auto& p = *准备.实现_;
    p.核对(this);
    if (!p.锁.owns_lock() || p.已封存 || p.已结束)
        throw std::logic_error("reference count preparation is not sealable");
    p.已封存 = true;
    const auto 封存 = 全局基础数据集.封存原子追加片段(p.请求);
    if (封存.状态 != 基础节点组追加状态::已完成) throw 封存.状态;
    if (!封存.片段) throw std::logic_error("reference count seal has no fragment");
    p.片段 = *封存.片段;
    return *p.片段;
}
void 新_动态类::登记计数发表(
    新动态计数准备& 准备, const 基础片段发布回执& 回执) noexcept {
    if (!准备.实现_)
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"登记动态计数发表", L"计数准备缺失");
    auto& p = *准备.实现_;
    p.核对(this);
    if (!p.锁.owns_lock() || p.已结束 || p.回执 || !p.片段 || !回执.对应片段(*p.片段))
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"登记动态计数发表", L"回执不对应本次尚未完成的准备");
    p.回执 = 回执; // 无分配、无读回；先登记所有参与者，再完成。
}
void 新_动态类::完成计数参与(新动态计数准备& 准备) noexcept {
    if (!准备.实现_) return;
    auto& p = *准备.实现_;
    p.核对(this);
    if (p.已结束) return;
    if (!p.回执 || !p.锁.owns_lock())
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"完成动态计数参与", L"未发表准备不能完成");
    p.已结束 = true;
    p.释放锁();
}
void 新_动态类::取消计数参与(新动态计数准备& 准备) noexcept {
    if (!准备.实现_) return;
    auto& p = *准备.实现_;
    p.核对(this);
    if (p.已结束) return;
    if (p.回执)
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"取消动态计数参与", L"已发表计数不能取消或回滚");
    p.已结束 = true;
    p.释放锁();
}

新动态操作状态 新_动态类::增加引用(稳定编码 动态节点) noexcept {
    新事实追加保护增量 忽略;
    return 增加引用(动态节点, 忽略);
}

新动态操作状态 新_动态类::增加引用(
    稳定编码 动态节点, 新事实追加保护增量& 增量) noexcept {
    增量 = {};
    try {
        std::lock_guard 锁(新动态互斥);
        核对动态计数写入无准备();
        const auto 引用 = 读取唯一I64字段(动态节点, 动态被引用次数字段);
        if (!引用 || 引用->second < 0) return 节点仍存在(动态节点)
            ? 新动态操作状态::结构不一致 : 新动态操作状态::动态不存在;
        if (引用->second == (std::numeric_limits<std::int64_t>::max)()) {
            return 新动态操作状态::引用计数溢出;
        }
        const auto 新计数 = 引用->second + 1;
        const auto 修改前 = 全局基础数据集.查询字段关系(引用->first);
        if (!修改前) return 新动态操作状态::结构不一致;
        增量.字段变化组.reserve(1);
        if (!全局基础数据集.修改字段值(引用->first, 基础值{新计数})) {
            return 新动态操作状态::资源失败;
        }
        const auto 读回 = 获取动态(动态节点);
        if (读回 && 读回->被引用次数 == 新计数) {
            const auto 修改后 = 全局基础数据集.查询字段关系(引用->first);
            auto 预期 = *修改前;
            预期.内容 = 基础值{新计数};
            if (!修改后 || *修改后 != 预期) return 新动态操作状态::结构不一致;
            增量.字段变化组.push_back({*修改前, *修改后});
            return 新动态操作状态::已完成;
        }
        (void)全局基础数据集.修改字段值(引用->first, 基础值{引用->second});
        return 新动态操作状态::结构不一致;
    } catch (...) {
        return 新动态操作状态::资源失败;
    }
}

新动态操作状态 新_动态类::撤销增加引用(稳定编码 动态节点) noexcept {
    try {
        std::lock_guard 锁(新动态互斥);
        核对动态计数写入无准备();
        const auto 引用 = 读取唯一I64字段(动态节点, 动态被引用次数字段);
        if (!引用 || 引用->second <= 0) return 节点仍存在(动态节点)
            ? 新动态操作状态::结构不一致 : 新动态操作状态::动态不存在;
        const auto 新计数 = 引用->second - 1;
        if (!全局基础数据集.修改字段值(引用->first, 基础值{新计数})) {
            return 新动态操作状态::资源失败;
        }
        const auto 读回 = 获取动态(动态节点);
        if (读回 && 读回->被引用次数 == 新计数) {
            return 新动态操作状态::已完成;
        }
        (void)全局基础数据集.修改字段值(引用->first, 基础值{引用->second});
        return 新动态操作状态::结构不一致;
    } catch (...) {
        return 新动态操作状态::资源失败;
    }
}

新动态操作状态 新_动态类::减少组成引用(稳定编码 动态节点) noexcept {
    // 复合关系只是多父组成关系。关系退出只减少引用，不能据此取得成员
    // 动态的删除所有权。
    return 撤销增加引用(动态节点);
}

新动态操作状态 新_动态类::减少引用(稳定编码 动态节点) noexcept {
    try {
        std::lock_guard 锁(新动态互斥);
        核对动态计数写入无准备();
        const auto 引用 = 读取唯一I64字段(动态节点, 动态被引用次数字段);
        if (!引用) return 节点仍存在(动态节点)
            ? 新动态操作状态::结构不一致 : 新动态操作状态::动态不存在;
        if (引用->second <= 0) return 新动态操作状态::结构不一致;
        const auto 新计数 = 引用->second - 1;
        if (!全局基础数据集.修改字段值(引用->first, 基础值{新计数})) {
            return 新动态操作状态::资源失败;
        }
        const auto 读回 = 获取动态(动态节点);
        if (!读回 || 读回->被引用次数 != 新计数) {
            (void)全局基础数据集.修改字段值(引用->first, 基础值{引用->second});
            return 新动态操作状态::结构不一致;
        }
        if (新计数 != 0) return 新动态操作状态::已完成;
        const auto 删除结果 = 删除动态(动态节点);
        if (删除结果 == 新动态操作状态::已完成) return 删除结果;
        const auto 恢复字段 = 读取唯一I64字段(
            动态节点, 动态被引用次数字段);
        if (!恢复字段 || !全局基础数据集.修改字段值(
            恢复字段->first, 基础值{引用->second})) {
            return 新动态操作状态::结构不一致;
        }
        return 删除结果;
    } catch (...) {
        return 新动态操作状态::资源失败;
    }
}

新动态操作状态 新_动态类::删除动态(稳定编码 动态节点) noexcept {
    try {
        std::lock_guard 锁(新动态互斥);
        核对动态计数写入无准备();
        const auto 信息 = 获取动态(动态节点);
        if (!信息) return 节点仍存在(动态节点)
            ? 新动态操作状态::结构不一致 : 新动态操作状态::动态不存在;
        if (信息->被引用次数 != 0) return 新动态操作状态::动态仍被引用;
        if (全局基础数据集.有入向字段引用(
                动态节点, 信息->动态概念节点.value_or(稳定编码{})))
            return 新动态操作状态::动态仍被引用;

        std::vector<稳定编码> 删除节点组, 删除字段组, 删除关系组;
        const auto 收集节点 = [&](稳定编码 节点, const auto& 合法字段组) {
            const auto 结构 = 全局基础数据集.查询完整节点结构(节点);
            if (结构.状态 != 基础结构操作状态::已完成 || !结构.结构)
                throw std::runtime_error("动态删除结构读取失败");
            删除节点组.push_back(节点);
            for (const auto& 字段 : 结构.结构->字段组) {
                if (std::find(合法字段组.begin(), 合法字段组.end(), 字段.字段节点)
                    == 合法字段组.end()) throw std::runtime_error("动态私有节点含未知字段");
                删除字段组.push_back(字段.编码);
            }
        };
        收集节点(动态节点, std::array{
            动态节点类型字段, 动态种类字段, 动态主题存在字段, 动态被引用次数字段,
            动态概念字段, 动态状态项字段, 复合时间项字段, 动作定义字段,
            动作来源字段, 动作目标存在字段, 动作目标种类字段, 动作目标任务字段,
            动作目标虚拟存在字段, 动作目标特征字段, 动作时间语义字段,
            动作时间纳秒字段, 动作已概念化字段, 动作冻结能力字段, 动作冻结抽象方法字段,
            动作冻结能力类别字段, 动作目标状态特征字段, 动作目标方法字段, 动作目标词条字段,
            动作语言输入材料字段});
        if (信息->种类 == 新动态种类::原子) {
            for (const auto& 字段 : 全局基础数据集.查询字段(动态节点, 动态状态项字段)) {
                const auto* 项节点 = std::get_if<稳定编码>(&字段.内容);
                if (!项节点) throw std::runtime_error("动态状态项身份错误");
                收集节点(*项节点, std::array{
                    动态节点类型字段, 动态状态项顺序字段, 动态状态节点字段});
            }
        } else if (信息->种类 == 新动态种类::复合) {
            for (const auto& 字段 : 全局基础数据集.查询字段(动态节点, 复合时间项字段)) {
                const auto* 项节点 = std::get_if<稳定编码>(&字段.内容);
                if (!项节点) throw std::runtime_error("复合时间项身份错误");
                收集节点(*项节点, std::array{
                    动态节点类型字段, 复合前状态字段, 复合后状态字段,
                    复合前特征类型字段, 复合后特征类型字段,
                    复合二次特征类型字段, 复合结果值域字段, 复合时间差字段});
            }
        }
        for (const auto& 关系 : 全局基础数据集.查询源关系(
                动态节点, 基础外部关系类型::父子)) {
            if (信息->种类 == 新动态种类::动作) {
                if (!读取动作结果关系类型(关系.角色或顺序))
                    throw std::runtime_error("动作含未知结果关系");
            } else if (信息->种类 != 新动态种类::复合
                || 关系.角色或顺序 != 新复合动态成员关系角色) {
                throw std::runtime_error("动态含未知组成关系");
            }
            删除关系组.push_back(关系.编码);
        }

        auto 删除结果 = 基础结构操作状态::入口拒绝;
        if (信息->种类 != 新动态种类::动作) {
            if (!信息->动态概念节点) throw std::runtime_error("变化动态缺概念");
            const auto 概念 = 动态概念服务_.获取动态概念(*信息->动态概念节点);
            if (!概念) throw std::runtime_error("变化动态概念读取失败");
            if (概念->种类 == 动态概念种类::实例) {
                删除结果 = 动态概念服务_.删除实例概念及动态结构(
                    *信息->动态概念节点, 动态节点, 删除节点组, 删除字段组, 删除关系组);
            } else {
                删除结果 = 全局基础数据集.原子删除节点结构(删除节点组, 删除字段组, 删除关系组);
            }
        } else {
            // 动作C是共享定义，不随实例删除。
            删除结果 = 全局基础数据集.原子删除节点结构(删除节点组, 删除字段组, 删除关系组);
        }
        if (删除结果 == 基础结构操作状态::引用仍存在)
            return 新动态操作状态::动态仍被引用;
        if (删除结果 != 基础结构操作状态::已完成)
            throw std::runtime_error("动态完整原子删除失败");

        // 先冻结的来源只在完整删除成功后释放；失败不重建已删除事实。
        if (信息->种类 == 新动态种类::原子) {
            for (const auto 状态节点 : 信息->状态节点组)
                if (状态服务_.减少引用(状态节点) != 新状态操作状态::已完成)
                    throw std::runtime_error("动态删除后状态引用释放失败");
        } else if (信息->种类 == 新动态种类::复合) {
            for (const auto 成员节点 : 信息->成员动态节点组)
                if (减少组成引用(成员节点) != 新动态操作状态::已完成)
                    throw std::runtime_error("动态删除后成员引用释放失败");
        } else {
            for (const auto& 关联 : 信息->动作结果组)
                if (减少组成引用(关联.结果动态节点) != 新动态操作状态::已完成)
                    throw std::runtime_error("动作删除后结果引用释放失败");
        }
        return 新动态操作状态::已完成;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"删除动态", L"完整删除或后续引用释放异常。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"删除动态", L"未知工程异常。");
    }
}

} // namespace 海中鱼巣
