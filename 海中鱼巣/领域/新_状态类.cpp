#include "新_状态类.h"
#include "新_场景类.h"
#include "新_特征值.恢复.h"
#include "数据操作.执行结果参与.h"
#include "恢复.服务对象所有者.h"
#include "../核心/容错检查.h"
#include "../核心/基础数据集.持久运行包.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <limits>
#include <map>
#include <mutex>
#include <set>
#include <thread>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace 海中鱼巣 {
namespace {

std::recursive_mutex 新状态互斥;
// 只在该owner互斥内访问；阻止recursive_mutex允许的同线程重复准备/旧写口重入。
const void* 状态活动计数准备 = nullptr;
void 核对状态计数写入无准备() noexcept {
    if (状态活动计数准备)
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"状态计数写入", L"同线程不能在活动共同准备中再次修改计数");
}


稳定编码 状态节点类型字段{};
稳定编码 状态节点类型{};
稳定编码 状态被描述存在字段{};
稳定编码 状态来源实例特征字段{};
稳定编码 状态特征类型字段{};
稳定编码 状态固定准确值字段{};
稳定编码 状态强时间字段{};
稳定编码 状态被引用次数字段{};
稳定编码 状态首次形成UTC字段{};
constexpr std::string_view 首次形成UTC标记 = "HY-Ego/1160/状态首次形成UTC字段/v1";

struct 状态自键 final {
    std::string_view 标记;
    稳定编码* 节点;
};

constexpr std::array<状态自键, 8> 状态自键组{{
    {"HY-Ego/1160/状态节点类型字段/v1", &状态节点类型字段},
    {"HY-Ego/1160/状态节点类型/v1", &状态节点类型},
    {"HY-Ego/1160/状态被描述存在字段/v1", &状态被描述存在字段},
    {"HY-Ego/1160/状态来源实例特征字段/v1", &状态来源实例特征字段},
    {"HY-Ego/1160/状态特征类型字段/v1", &状态特征类型字段},
    {"HY-Ego/1160/状态固定准确值字段/v1", &状态固定准确值字段},
    {"HY-Ego/1160/状态强时间字段/v1", &状态强时间字段},
    {"HY-Ego/1160/状态被引用次数字段/v1", &状态被引用次数字段},
}};

基础结构操作状态 发表状态结构键() {
    std::array<基础自键定义, 状态自键组.size()> 定义{};
    for (std::size_t i = 0; i < 定义.size(); ++i) {
        const auto& 项 = 状态自键组[i];
        定义[i] = {项.标记, *项.节点};
    }
    return 发表基础结构自键(全局基础数据集, 定义);
}

bool 节点仍存在(稳定编码 节点) noexcept {
    return 有效(节点) && 全局基础数据集.查询节点(节点).has_value();
}

bool 结构已初始化() noexcept {
    return 有效(状态节点类型字段)
        || 有效(状态节点类型)
        || 有效(状态被描述存在字段)
        || 有效(状态来源实例特征字段)
        || 有效(状态特征类型字段)
        || 有效(状态固定准确值字段)
        || 有效(状态强时间字段)
        || 有效(状态被引用次数字段);
}

bool 结构仍存在() noexcept {
    return 节点仍存在(状态节点类型字段)
        && 节点仍存在(状态节点类型)
        && 节点仍存在(状态被描述存在字段)
        && 节点仍存在(状态来源实例特征字段)
        && 节点仍存在(状态特征类型字段)
        && 节点仍存在(状态固定准确值字段)
        && 节点仍存在(状态强时间字段)
        && 节点仍存在(状态被引用次数字段);
}

bool 强时间有效(const 新状态强时间& 时间) noexcept {
    return (时间.语义 == 新状态时间语义::实例绝对UTC
            || 时间.语义 == 新状态时间语义::抽象相对)
        && 时间.纳秒 >= 0;
}

基础值 编码强时间(const 新状态强时间& 时间) {
    return 基础值{std::vector<std::int64_t>{
        static_cast<std::int64_t>(时间.语义), 时间.纳秒}};
}

std::optional<新状态强时间> 解码强时间(const 基础字段关系& 字段) {
    const auto* 值 = std::get_if<基础值>(&字段.内容);
    if (!值) return std::nullopt;
    const auto* 分量 = std::get_if<std::vector<std::int64_t>>(&值->材料);
    if (!分量 || 分量->size() != 2) return std::nullopt;
    const 新状态强时间 时间{
        static_cast<新状态时间语义>((*分量)[0]), (*分量)[1]};
    return 强时间有效(时间)
        ? std::optional<新状态强时间>{时间} : std::nullopt;
}

std::optional<稳定编码> 读取唯一节点字段(
    const 基础数据集& 数据, 稳定编码 节点, 稳定编码 字段节点) {
    const auto 字段组 = 数据.查询字段(节点, 字段节点);
    if (字段组.size() != 1) return std::nullopt;
    const auto* 目标 = std::get_if<稳定编码>(&字段组.front().内容);
    return 目标 && 有效(*目标) && 数据.查询节点(*目标)
        ? std::optional<稳定编码>{*目标} : std::nullopt;
}

// 返回false表示结构损坏；成功且值为空表示未知，不能混为读取失败。
bool 读取准确值字段(const 基础数据集& 数据, 稳定编码 节点,
    稳定编码 字段键, std::optional<新特征准确值>& 准确值) {
    准确值.reset();
    const auto 字段组 = 数据.查询字段(节点, 字段键);
    if (字段组.empty()) return true;
    if (字段组.size() != 1) return false;
    if (const auto* 目标 = std::get_if<稳定编码>(&字段组.front().内容)) {
        if (!有效(*目标) || !数据.查询节点(*目标)) return false;
        准确值 = 新特征准确值{*目标};
        return true;
    }
    const auto* 值 = std::get_if<基础值>(&字段组.front().内容);
    const auto* I64 = 值 ? std::get_if<std::int64_t>(&值->材料) : nullptr;
    if (!I64) return false;
    准确值 = 新特征准确值{*I64};
    return true;
}

std::optional<std::pair<稳定编码, std::int64_t>> 读取唯一I64字段(
    稳定编码 节点, 稳定编码 字段节点, const 基础数据集& 数据 = 全局基础数据集) {
    const auto 字段组 = 数据.查询字段(节点, 字段节点);
    if (字段组.size() != 1) return std::nullopt;
    const auto* 值 = std::get_if<基础值>(&字段组.front().内容);
    if (!值) return std::nullopt;
    const auto* I64 = std::get_if<std::int64_t>(&值->材料);
    return I64
        ? std::optional<std::pair<稳定编码, std::int64_t>>{
            std::pair{字段组.front().编码, *I64}}
        : std::nullopt;
}

std::optional<新状态信息> 解码状态内容(const 基础数据集& 数据,
    std::span<const 稳定编码> 键, 稳定编码 节点) {
    const auto 存在 = 读取唯一节点字段(数据, 节点, 键[2]);
    const auto 来源特征 = 读取唯一节点字段(数据, 节点, 键[3]);
    const auto 特征类型 = 读取唯一节点字段(数据, 节点, 键[4]);
    std::optional<新特征准确值> 准确值;
    const bool 准确值有效 = 读取准确值字段(数据, 节点, 键[5], 准确值);
    const auto 时间字段 = 数据.查询字段(节点, 键[6]);
    const auto 时间 = 时间字段.size() == 1 ? 解码强时间(时间字段.front()) : std::nullopt;
    const auto 引用次数 = 读取唯一I64字段(节点, 键[7], 数据);
    if (!存在 || !来源特征 || !特征类型 || !准确值有效 || !时间
        || !引用次数 || 引用次数->second < 0) return std::nullopt;
    return 新状态信息{节点, *存在, *来源特征, *特征类型, 准确值, *时间, 引用次数->second};
}

新状态持久读取状态 映射状态结构读回(const 基础结构自键读回& 读回) noexcept {
    using S = 新状态持久读取状态;
    using B = 基础结构操作状态;
    if (读回.状态 == B::节点不存在) return S::材料不完整;
    if (读回.状态 == B::资源失败) return S::资源失败;
    return 读回.状态 == B::已完成 && 读回.节点组.size() == 状态自键组.size()
        ? S::已读取 : S::结构不一致;
}

新状态持久读取状态 读取持久状态身份(const 基础数据集& 数据,
    std::span<const 稳定编码> 键, 稳定编码 节点) {
    using S = 新状态持久读取状态;
    if (!有效(节点) || !数据.查询节点(节点)) return S::状态不存在;
    const auto 类型组 = 数据.查询字段(节点, 键[0]);
    if (类型组.empty()) return S::状态不存在;
    const auto* 类型 = 类型组.size() == 1 ? std::get_if<稳定编码>(&类型组.front().内容) : nullptr;
    if (!类型 || !有效(*类型) || !数据.查询节点(*类型)) return S::结构不一致;
    return *类型 == 键[1] ? S::已读取 : S::状态不存在;
}

enum class 持久状态形状 { 旧, 新, 异常 };

持久状态形状 读取持久状态形状(const 基础数据集& 数据, std::span<const 稳定编码> 键,
    稳定编码 形成键, 稳定编码 节点) {
    using S = 持久状态形状;
    const auto E = 数据.查询字段(节点, 键[2]).size();
    const auto FC = 数据.查询字段(节点, 键[4]).size();
    const auto 形成 = 有效(形成键) ? 数据.查询字段(节点, 形成键).size() : 0;
    if (E == 1 && FC == 1 && 形成 == 0) return S::旧;
    if (E == 0 && FC == 0 && 形成 == 1) return S::新;
    return S::异常;
}

新状态持久读取状态 映射持久状态依赖(基础持久状态 状态) noexcept {
    using S = 新状态持久读取状态;
    switch (状态) {
    case 基础持久状态::前提已变化: return S::前提已变化;
    case 基础持久状态::资源失败: return S::资源失败;
    default: return S::结构不一致;
    }
}

稳定编码 写入准确值字段(
    稳定编码 状态节点, const 新特征准确值& 值) noexcept {
    if (const auto* I64 = std::get_if<std::int64_t>(&值)) {
        return 全局基础数据集.添加字段值(
            状态节点, 状态固定准确值字段, 基础值{*I64});
    }
    const auto* 值节点 = std::get_if<稳定编码>(&值);
    return 值节点 && 节点仍存在(*值节点)
        ? 全局基础数据集.添加字段节点(
            状态节点, 状态固定准确值字段, *值节点)
        : 稳定编码{};
}

void 回滚状态节点(
    稳定编码 状态节点, const std::vector<稳定编码>& 已写字段) noexcept {
    for (auto 位置 = 已写字段.rbegin(); 位置 != 已写字段.rend(); ++位置) {
        (void)全局基础数据集.删除字段(*位置);
    }
    (void)全局基础数据集.删除节点(状态节点);
}

std::vector<稳定编码> 查询全部状态节点() {
    std::vector<稳定编码> 结果;
    for (const auto& 字段 : 全局基础数据集.查询目标字段(
        状态节点类型, 状态节点类型字段)) {
        if (节点仍存在(字段.所属节点)) 结果.push_back(字段.所属节点);
    }
    std::sort(结果.begin(), 结果.end());
    结果.erase(std::unique(结果.begin(), 结果.end()), 结果.end());
    return 结果;
}

template<class 判定>
std::vector<稳定编码> 筛选状态(判定&& 接受) {
    std::vector<稳定编码> 结果;
    for (const auto 状态节点 : 查询全部状态节点()) {
        if (接受(状态节点)) 结果.push_back(状态节点);
    }
    return 结果;
}

bool 恢复状态字段(const 新状态信息& 信息) noexcept {
    std::vector<稳定编码> 已恢复;
    auto 记录 = [&](稳定编码 字段) {
        if (!有效(字段)) return false;
        已恢复.push_back(字段);
        return true;
    };
    if (记录(全局基础数据集.添加字段节点(
            信息.节点, 状态节点类型字段, 状态节点类型))
        && 记录(全局基础数据集.添加字段节点(
            信息.节点, 状态被描述存在字段, 信息.被描述存在节点))
        && 记录(全局基础数据集.添加字段节点(
            信息.节点, 状态来源实例特征字段,
            信息.来源实例特征节点))
        && 记录(全局基础数据集.添加字段节点(
            信息.节点, 状态特征类型字段, 信息.特征类型概念节点))
        && (!信息.固定准确值 || 记录(写入准确值字段(信息.节点, *信息.固定准确值)))
        && 记录(全局基础数据集.添加字段值(
            信息.节点, 状态强时间字段, 编码强时间(信息.强时间)))
        && 记录(全局基础数据集.添加字段值(
            信息.节点, 状态被引用次数字段,
            基础值{信息.被引用次数}))) {
        return true;
    }
    for (auto 位置 = 已恢复.rbegin(); 位置 != 已恢复.rend(); ++位置) {
        (void)全局基础数据集.删除字段(*位置);
    }
    return false;
}

} // namespace

新_状态类::新_状态类(新_特征类& 特征服务) noexcept
    : 特征服务_(特征服务) {}

基础结构自键读回 读取恢复服务状态结构(const 基础持久视图& 视图) {
    std::array<std::string_view, 状态自键组.size()> 标记{};
    for (std::size_t i = 0; i < 标记.size(); ++i) 标记[i] = 状态自键组[i].标记;
    return 读取基础结构自键(视图, 标记);
}

std::pair<基础结构操作状态, 稳定编码>
新_状态类::读取持久状态首次形成UTC键(const 基础持久视图& 视图) const noexcept {
    using S = 基础结构操作状态;
    const std::array 标记{首次形成UTC标记};
    try {
        const auto 读回 = 读取基础结构自键(视图, 标记);
        if (读回.状态 != S::已完成) return {读回.状态, {}};
        if (读回.节点组.size() != 1 || !有效(读回.节点组.front())) return {S::内部不一致, {}};
        return {S::已完成, 读回.节点组.front()};
    } catch (const std::bad_alloc&) {
        return {S::资源失败, {}};
    } catch (const std::length_error&) {
        return {S::资源失败, {}};
    } catch (...) {
        return {S::内部不一致, {}};
    }
}

新_状态类::首次形成UTC键登记结果 新_状态类::确认或登记持久状态首次形成UTC键() const noexcept {
    using S = 首次形成UTC键登记状态;
    using B = 基础结构操作状态;
    using A = 基础节点组追加状态;
    using P = 基础持久状态;
    bool 已提交 = false;
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::入口拒绝};
        const auto 原视图 = 会话->读取();
        if (!原视图) return {S::入口拒绝};
        const auto 仍当前 = [&](const auto& 视图) {
            return 基础持久运行包::读取已绑定会话(全局基础数据集) == 会话 && 会话->读取() == 视图;
        };
        const auto 原键组 = 读取恢复服务状态结构(*原视图);
        if (!仍当前(原视图)) return {S::前提已变化};
        if (原键组.状态 == B::资源失败) return {S::资源失败};
        if (原键组.状态 != B::已完成 || 原键组.节点组.size() != 状态自键组.size())
            return {S::结构冲突};
        const auto 与原键互异 = [&](稳定编码 目标) {
            return std::ranges::find(原键组.节点组, 目标) == 原键组.节点组.end();
        };
        const auto [读取状态, 已有键] = 读取持久状态首次形成UTC键(*原视图);
        if (!仍当前(原视图)) return {S::前提已变化};
        if (读取状态 == B::已完成) {
            if (!与原键互异(已有键)) return {S::结构冲突};
            return {S::已存在, 已有键, 原视图};
        }
        if (读取状态 == B::资源失败) return {S::资源失败};
        if (读取状态 != B::节点不存在) return {S::结构冲突};

        基础节点组追加请求 请求;
        请求.新节点组.push_back({{}, std::string(首次形成UTC标记)});
        const auto 封存 = 会话->封存追加(请求);
        if (封存.状态 == A::资源失败) return {S::资源失败};
        if (封存.状态 != A::已完成 || !封存.片段) return {S::结构冲突};
        if (!仍当前(原视图)) return {S::前提已变化};
        const auto 提交 = 会话->提交追加(原视图, {*封存.片段});
        if (提交.持久状态 == P::发布结果未知) return {S::发布结果未知};
        if (提交.持久状态 == P::提交占用) return {S::提交占用};
        if (提交.持久状态 == P::前提已变化
            || (提交.持久状态 == P::结构拒绝 && 提交.结构状态 == A::预期不符 && !仍当前(原视图)))
            return {S::前提已变化};
        if (提交.持久状态 == P::资源失败) return {S::资源失败};
        if (提交.持久状态 != P::已提交) return {S::结构冲突};
        已提交 = true;

        const auto& 回执组 = 提交.回执组;
        if (回执组.size() != 1 || !回执组.front().对应片段(*封存.片段))
            return {S::发布后内部不一致};
        const auto& 回执 = 回执组.front();
        const auto& 字段码组 = 回执.新节点初始字段关系组();
        if (回执.新节点组().size() != 1 || 字段码组.size() != 1 || 字段码组.front().size() != 1)
            return {S::发布后内部不一致};
        const auto 后视图 = 会话->读取();
        if (!后视图 || 后视图 == 原视图 || !仍当前(后视图)) return {S::发布后内部不一致};
        const auto [回读状态, 键] = 读取持久状态首次形成UTC键(*后视图);
        if (回读状态 != B::已完成 || 键 != 回执.新节点组().front() || !与原键互异(键))
            return {S::发布后内部不一致};
        const auto 自字段 = 后视图->结构().查询字段(键, 键);
        if (自字段.size() != 1 || 自字段.front().编码 != 字段码组.front().front() || !仍当前(后视图))
            return {S::发布后内部不一致};
        return {S::已登记, 键, 后视图};
    } catch (const std::bad_alloc&) {
        return {已提交 ? S::发布后内部不一致 : S::资源失败};
    } catch (const std::length_error&) {
        return {已提交 ? S::发布后内部不一致 : S::资源失败};
    } catch (...) {
        return {已提交 ? S::发布后内部不一致 : S::结构冲突};
    }
}

基础持久状态 新_状态类::准备开窗首状态(const 基础持久视图& 视图,
    基础节点组追加请求& 请求, const std::array<基础组内节点引用, 2>& 主体,
    const std::array<基础组内节点引用, 9>& 特征, const std::array<新状态强时间, 4>& 事实时间,
    std::array<基础组内节点引用, 7>& 状态, std::int64_t& 首次形成UTC) const {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    const auto 结构 = 读取恢复服务状态结构(视图);
    const auto [形成状态, 形成键] = 读取持久状态首次形成UTC键(视图);
    if (结构.状态 == B::资源失败 || 形成状态 == B::资源失败) return S::资源失败;
    if (结构.状态 != B::已完成 || 结构.节点组.size() != 状态自键组.size()
        || 形成状态 != B::已完成
        || std::ranges::find(结构.节点组, 形成键) != 结构.节点组.end()) return S::结构冲突;
    if (std::ranges::any_of(事实时间, [](const auto& 项) {
            return 项.语义 != 新状态时间语义::实例绝对UTC || 项.纳秒 < 0;
        })) return S::入口拒绝;
    std::array<新开窗候选首值, 7> 首值;
    const auto 读取 = 特征服务_.读取开窗候选首值(视图, 请求, 主体, 特征, 首值);
    if (读取 != S::已读取) return 读取;
    const auto 形成时间 = std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    if (形成时间 < 0) return S::结构冲突;
    const auto& 键 = 结构.节点组;
    for (const auto n : {键[0], 键[1], 键[3], 键[5], 键[6], 键[7], 形成键})
        请求.只读预期.节点组.push_back({n});
    for (std::size_t i = 0; i < 首值.size(); ++i) {
        const auto& 项 = 首值[i];
        const auto 值 = std::visit([](auto 内容) -> 基础组内字段内容 {
            if constexpr (std::is_same_v<decltype(内容), std::int64_t>) return 基础值{内容};
            else return 内容;
        }, 项.准确值);
        if (const auto* n = std::get_if<稳定编码>(&值)) 请求.只读预期.节点组.push_back({*n});
        状态[i] = {请求.新节点组.size()};
        请求.新节点组.push_back({{{键[0], 键[1]}, {键[3], 项.特征}, {键[5], 值},
            {键[6], 编码强时间(事实时间[i < 4 ? 0 : i - 3])}, {形成键, 基础值{形成时间}},
            {键[7], 基础值{std::int64_t{0}}}}});
    }
    首次形成UTC = 形成时间;
    return S::已读取;
}

基础持久状态 新_状态类::确认开窗首状态挂接(const 基础持久视图& 视图, 基础节点组追加请求& 请求,
    const 新_场景类& 场景, const 新开窗首状态挂接证明& 证明) const {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
    if (!会话 || 会话->读取().get() != &视图) return S::前提已变化;
    if (证明.场景所有者 != &场景 || 证明.请求 != &请求 || 证明.视图 != &视图
        || 证明.场景.索引 >= 请求.新节点组.size()) return S::入口拒绝;
    const auto 结构 = 读取恢复服务状态结构(视图);
    if (结构.状态 != B::已完成) return 结构.状态 == B::资源失败 ? S::资源失败 : S::结构冲突;
    const auto 计数键 = 结构.节点组[7];
    std::set<std::size_t> 已定位;
    std::array<std::int64_t*, 7> 计数{};
    for (std::size_t i = 0; i < 证明.状态.size(); ++i) {
        const auto 槽 = 证明.状态[i].索引;
        if (槽 == 证明.场景.索引 || 槽 >= 请求.新节点组.size() || !已定位.insert(槽).second)
            return S::结构冲突;
        auto& 字段 = 请求.新节点组[槽].字段组;
        const auto 位置 = std::ranges::find(字段, 计数键, &基础组内初始字段::字段节点);
        if (位置 == 字段.end() || std::ranges::count(字段, 计数键, &基础组内初始字段::字段节点) != 1)
            return S::结构冲突;
        auto* 值 = std::get_if<基础值>(&位置->内容);
        计数[i] = 值 ? std::get_if<std::int64_t>(&值->材料) : nullptr;
        if (!计数[i] || *计数[i] != 0) return S::结构冲突;
    }
    if (会话->读取().get() != &视图) return S::前提已变化;
    for (auto* n : 计数) *n = 1;
    return S::已读取;
}

namespace {
using 首次接收状态字段组 = std::array<std::pair<稳定编码, 基础字段内容>, 6>;

首次接收状态字段组 首次接收状态字段(std::span<const 稳定编码> 键, 稳定编码 形成键,
    稳定编码 来源特征, 基础字段内容 固定值, const 新状态强时间& 时间,
    std::int64_t 形成UTC, std::int64_t 引用数) {
    return {{{键[0], 键[1]}, {键[3], 来源特征}, {键[5], std::move(固定值)},
        {键[6], 编码强时间(时间)}, {形成键, 基础值{形成UTC}}, {键[7], 基础值{引用数}}}};
}

首次接收状态字段组 首次正文状态字段(std::span<const 稳定编码> 键, 稳定编码 形成键,
    const 新候选首次正文状态草案& 状态, std::int64_t 引用数) {
    return 首次接收状态字段(键, 形成键, 状态.来源特征, 状态.正文值,
        状态.事实时间, 状态.首次形成UTC, 引用数);
}

首次接收状态字段组 首次数量状态字段(std::span<const 稳定编码> 键, 稳定编码 形成键,
    const 新候选首次数量状态草案& 状态, std::int64_t 引用数) {
    return 首次接收状态字段(键, 形成键, 状态.数量特征, 基础值{std::int64_t{1}},
        状态.后事实时间, 状态.后首次形成UTC, 引用数);
}

基础持久状态 首次接收状态键检查(const 基础结构自键读回& 结构,
    基础结构操作状态 形成状态, 稳定编码 形成键) {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    if (结构.状态 == B::资源失败 || 形成状态 == B::资源失败) return S::资源失败;
    if (结构.状态 != B::已完成 || 结构.节点组.size() != 状态自键组.size()
        || 形成状态 != B::已完成 || std::ranges::find(结构.节点组, 形成键) != 结构.节点组.end())
        return S::结构冲突;
    return S::已读取;
}

const 基础联合节点快照* 取指定联合快照(const 基础联合节点查询结果& 批, 稳定编码 节点) {
    const auto 项 = std::ranges::find(批.节点组, 节点, &基础联合节点读取项::查询节点);
    return 项 != 批.节点组.end() && 项->快照 && 项->快照->结构.节点.编码 == 节点
        ? &*项->快照 : nullptr;
}

bool 状态联合快照相同(const 基础联合节点快照& 原, const 基础联合节点快照& 候选) {
    return 原.结构.节点 == 候选.结构.节点 && 原.结构.字段组 == 候选.结构.字段组
        && 原.入向字段组 == 候选.入向字段组
        && 原.入向外部关系组 == 候选.入向外部关系组
        && 原.出向外部关系组 == 候选.出向外部关系组;
}

const 基础字段关系* 取唯一状态物理字段(const 基础联合节点快照& 快照, 稳定编码 键) {
    const auto& 字段 = 快照.结构.字段组;
    const auto 项 = std::ranges::find(字段, 键, &基础字段关系::字段节点);
    if (项 == 字段.end() || std::ranges::count(字段, 键, &基础字段关系::字段节点) != 1
        || 项->所属节点 != 快照.结构.节点.编码 || !有效(项->编码)) return nullptr;
    return &*项;
}

基础持久状态 核验旧数量状态闭包(const 基础持久视图& 视图,
    const 基础联合节点快照& 快照, std::int64_t 数量) {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    if (!std::cmp_equal(快照.入向字段组.size(), 数量)) return S::结构冲突;
    std::vector<稳定编码> 自有字段, 入向字段, 结构外部关系;
    for (const auto& 项 : 快照.结构.字段组) 自有字段.push_back(项.编码);
    for (const auto& 项 : 快照.入向字段组) 入向字段.push_back(项.编码);
    for (const auto& 项 : 快照.入向外部关系组) 结构外部关系.push_back(项.编码);
    for (const auto& 项 : 快照.出向外部关系组)
        if (std::ranges::find(结构外部关系, 项.编码) == 结构外部关系.end())
            结构外部关系.push_back(项.编码);
    const auto 闭包 = 视图.结构().检查节点结构引用闭包(
        {快照.结构.节点.编码}, 自有字段, 结构外部关系, 入向字段);
    if (闭包 == B::资源失败) return S::资源失败;
    return 闭包 == B::已完成 ? S::已读取 : S::结构冲突;
}
}

新候选首次正文状态准备结果 新_状态类::准备候选首次正文状态(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选首次正文状态输入& 输入, const 新候选接收顶层特征材料& 顶层,
    const 新候选首次正文具体概念材料& 概念, 基础节点组追加请求& 请求) const noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    using R = 新状态持久读取状态;
    using V = 新特征值保护读取状态;
    if (!原视图 || !有效(输入.窗口) || !有效(输入.场景) || !有效(输入.原消息)
        || 输入.窗口 != 顶层.窗口 || 输入.原消息 != 顶层.原消息
        || 输入.事实时间.语义 != 新状态时间语义::实例绝对UTC || 输入.事实时间.纳秒 < 0)
        return {S::入口拒绝};
    std::shared_ptr<基础持久运行包> 会话;
    const auto 失败 = [&](S 状态) -> 新候选首次正文状态准备结果 {
        return {会话 && 会话->读取() != 原视图 ? S::前提已变化 : 状态};
    };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return 失败(S::入口拒绝);
        const auto 基线 = 会话->核验候选基线(候选, 原视图);
        if (基线 != S::已读取) return 失败(基线);
        const auto& 正文 = 顶层.特征组[1];
        const auto* 稳定正文 = std::get_if<稳定编码>(&输入.正文值);
        const auto 正文值 = 稳定正文 ? *稳定正文 : std::get<基础候选节点凭据>(输入.正文值).编码();
        if (!有效(正文值) || 正文.原当前值 || !正文.当前值变化 || 正文值 != 概念.正文值
            || 正文.当前值 != 新特征准确值{正文值}
            || 原视图->结构().查询节点(正文值).has_value() != (稳定正文 != nullptr)) return 失败(S::结构冲突);
        const auto 来源 = 特征服务_.读取候选首次正文特征概念绑定(原视图, 候选, 顶层, 概念);
        if (来源 != S::已读取) return 失败(来源);

        const auto 值键 = 读取恢复特征值结构(*原视图);
        if (值键.状态 != V::已读取) return 失败(值键.状态 == V::资源失败 ? S::资源失败 : S::结构冲突);
        const auto [值状态, 值批] = 会话->读取候选节点组(候选, {正文值});
        if (值状态 != S::已读取) return 失败(值状态);
        if (值批.节点组.size() != 1 || 值批.节点组.front().查询节点 != 正文值 || !值批.节点组.front().快照)
            return 失败(S::结构冲突);
        const auto 值 = 新_特征值类::解码特征值快照(值批.节点组.front().快照->结构, 值键.解码结构());
        if (值.状态 != 新特征值快照解码状态::已解码 || !值.信息 || 值.信息->节点 != 正文值
            || 值.信息->物理类型 != 材料物理类型::UTF8字符串) return 失败(S::结构冲突);

        const auto 结构 = 读取恢复服务状态结构(*原视图);
        const auto [形成状态, 形成键] = 读取持久状态首次形成UTC键(*原视图);
        const auto 键状态 = 首次接收状态键检查(结构, 形成状态, 形成键);
        if (键状态 != S::已读取) return 失败(键状态);
        const auto& 键 = 结构.节点组;
        const auto& 数据 = 原视图->结构();
        const auto 原关系 = 数据.查询目标字段(正文.特征, 键[3]);
        const auto [关系状态, 实际关系] = 会话->读取候选目标字段(候选, 正文.特征, 键[3]);
        if (关系状态 != S::已读取) return 失败(关系状态);
        if (原关系 != 实际关系) return 失败(S::结构冲突);
        std::optional<新候选正文已核未知前态> 最新;
        bool 最新已知 = false;
        bool 最新并列 = false;
        for (const auto& 字段 : 原关系) {
            const auto 状态 = 读取持久状态节点(*原视图, 键, 形成键, 字段.所属节点);
            if (状态.状态 == R::资源失败) return 失败(S::资源失败);
            if (状态.状态 == R::前提已变化) return 失败(S::前提已变化);
            if (状态.状态 != R::已读取 || !状态.信息 || 状态.信息->节点 != 字段.所属节点
                || 状态.信息->来源实例特征节点 != 正文.特征 || 状态.信息->被描述存在节点 != 输入.窗口
                || 状态.信息->强时间.语义 != 新状态时间语义::实例绝对UTC) return 失败(S::结构冲突);
            const auto 旧概念 = 特征服务_.特征概念服务_.读取特征概念定义保护(状态.信息->特征类型概念节点);
            if (旧概念.前提已变化) return 失败(S::前提已变化);
            if (旧概念.状态 == B::资源失败) return 失败(S::资源失败);
            if (旧概念.状态 != B::已完成 || !旧概念.信息 || 旧概念.信息->类型根 != 正文.类型根)
                return 失败(S::结构冲突);
            const auto [场景状态, 场景] = 新_场景类::读取持久状态发生场景(*原视图, 字段.所属节点);
            if (场景状态 != S::已读取) return 失败(场景状态);
            const auto 批 = 数据.查询节点组完整结构({字段.所属节点});
            if (批.状态 == B::资源失败) return 失败(S::资源失败);
            if (批.状态 != B::已完成 || 批.节点组.size() != 1 || !批.节点组.front().快照)
                return 失败(S::结构冲突);
            const auto& 快照 = *批.节点组.front().快照;
            if (!快照.入向外部关系组.empty() || !快照.出向外部关系组.empty()
                || !std::cmp_equal(快照.入向字段组.size(), 状态.信息->被引用次数)) return 失败(S::结构冲突);
            std::vector<稳定编码> 自有字段, 入向字段;
            for (const auto& 项 : 快照.结构.字段组) 自有字段.push_back(项.编码);
            for (const auto& 项 : 快照.入向字段组) 入向字段.push_back(项.编码);
            const auto 闭包 = 数据.检查节点结构引用闭包({字段.所属节点}, 自有字段, {}, 入向字段);
            if (闭包 != B::已完成) return 失败(闭包 == B::资源失败 ? S::资源失败 : S::结构冲突);
            const auto 时间 = 状态.信息->强时间;
            if (!最新 || 时间.纳秒 > 最新->事实时间.纳秒) {
                最新 = 新候选正文已核未知前态{字段.所属节点, 场景, 正文.特征, 时间};
                最新已知 = 状态.信息->固定准确值.has_value();
                最新并列 = false;
            } else if (时间.纳秒 == 最新->事实时间.纳秒) {
                最新并列 = true;
            }
        }
        if (最新) {
            if (最新已知 || 最新并列 || 最新->事实时间.纳秒 >= 输入.事实时间.纳秒) return 失败(S::结构冲突);
            const auto 末次基线 = 会话->核验候选基线(候选, 原视图);
            return 末次基线 == S::已读取 ? 新候选首次正文状态准备结果{S::无变化, {}, 最新} : 失败(末次基线);
        }

        const auto 形成时间 = std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        if (形成时间 < 0) return 失败(S::结构冲突);
        新候选首次正文状态草案 草案{{请求.新节点组.size()}, 正文.特征, 正文值, 输入.事实时间, 形成时间};
        基础组内新节点 节点;
        const auto 字段组 = 首次正文状态字段(键, 形成键, 草案, 0);
        节点.字段组.reserve(字段组.size());
        for (const auto& [字段键, 内容] : 字段组)
            std::visit([&](const auto& 值材料) { 节点.字段组.push_back({字段键, 值材料}); }, 内容);
        const auto 末次基线 = 会话->核验候选基线(候选, 原视图);
        if (末次基线 != S::已读取) return 失败(末次基线);
        请求.只读预期.节点组.push_back({键[1]});
        请求.新节点组.push_back(std::move(节点));
        return {S::已读取, 草案};
    } catch (const std::bad_alloc&) { return 失败(S::资源失败); }
    catch (const std::length_error&) { return 失败(S::资源失败); }
    catch (...) { return 失败(S::结构冲突); }
}

基础持久状态 新_状态类::确认候选首次正文状态挂接(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    基础节点组追加请求& 请求, 稳定编码 场景, 稳定编码 状态列表键,
    const 新候选首次正文状态草案& 状态) const noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    if (!原视图 || !有效(场景) || !有效(状态列表键) || 状态.槽.索引 >= 请求.新节点组.size())
        return S::入口拒绝;
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return S::入口拒绝;
        const auto 基线 = 会话->核验候选基线(候选, 原视图);
        if (基线 != S::已读取) return 基线;
        const auto 场景键 = 读取恢复服务场景结构(*原视图);
        constexpr std::size_t 场景列表键位置 = 4;
        if (场景键.状态 == B::资源失败) return S::资源失败;
        if (场景键.状态 != B::已完成 || 场景键.节点组.size() <= 场景列表键位置
            || 场景键.节点组[场景列表键位置] != 状态列表键) return S::结构冲突;
        const auto 结构 = 读取恢复服务状态结构(*原视图);
        const auto [形成状态, 形成键] = 读取持久状态首次形成UTC键(*原视图);
        const auto 键状态 = 首次接收状态键检查(结构, 形成状态, 形成键);
        if (键状态 != S::已读取) return 键状态;
        const auto& 键 = 结构.节点组;
        auto& 节点 = 请求.新节点组[状态.槽.索引];
        const auto 预期 = 首次正文状态字段(键, 形成键, 状态, 0);
        if (节点.字段组.size() != 预期.size() || 节点.自键标记 || 节点.待解析U64字段) return S::结构冲突;
        for (const auto& [字段键, 内容] : 预期) {
            const auto 实际 = std::ranges::find(节点.字段组, 字段键, &基础组内初始字段::字段节点);
            if (实际 == 节点.字段组.end()) return S::结构冲突;
            const bool 相符 = std::visit([&](const auto& 预期内容) {
                const auto* 实际内容 = std::get_if<std::decay_t<decltype(预期内容)>>(&实际->内容);
                return 实际内容 && *实际内容 == 预期内容;
            }, 内容);
            if (!相符) return S::结构冲突;
        }
        const auto 是状态槽 = [&](const auto& 引用) {
            const auto* 槽 = std::get_if<基础组内节点引用>(&引用);
            return 槽 && 槽->索引 == 状态.槽.索引;
        };
        bool 已挂接 = false;
        for (const auto& 字段 : 请求.追加字段组) {
            if (!是状态槽(字段.内容)) continue;
            if (已挂接 || 字段.所属节点 != 场景 || 字段.字段节点 != 状态列表键) return S::结构冲突;
            已挂接 = true;
        }
        if (!已挂接) return S::结构冲突;
        for (const auto& 新节点 : 请求.新节点组)
            if (std::ranges::any_of(新节点.字段组, [&](const auto& 字段) { return 是状态槽(字段.内容); }))
                return S::结构冲突;
        if (std::ranges::any_of(请求.追加外部关系组, [&](const auto& 边) {
                return 是状态槽(边.源节点) || 是状态槽(边.目标节点);
            })) return S::结构冲突;
        const auto 末次基线 = 会话->核验候选基线(候选, 原视图);
        if (末次基线 != S::已读取) return 末次基线;
        const auto 计数 = std::ranges::find(节点.字段组, 键[7], &基础组内初始字段::字段节点);
        计数->内容 = 基础值{std::int64_t{1}};
        return S::已读取;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::结构冲突; }
}

基础持久状态 新_状态类::读取候选首次正文状态(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    稳定编码 状态节点, const 新候选首次正文状态草案& 草案) const noexcept {
    using S = 基础持久状态;
    if (!原视图 || !有效(状态节点)) return S::入口拒绝;
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return S::入口拒绝;
        const auto 基线 = 会话->核验候选基线(候选, 原视图);
        if (基线 != S::已读取) return 基线;
        if (原视图->结构().查询节点(状态节点)) return S::结构冲突;
        const auto 结构 = 读取恢复服务状态结构(*原视图);
        const auto [形成状态, 形成键] = 读取持久状态首次形成UTC键(*原视图);
        const auto 键状态 = 首次接收状态键检查(结构, 形成状态, 形成键);
        if (键状态 != S::已读取) return 键状态;
        const auto [读回状态, 批] = 会话->读取候选节点组(候选, {状态节点});
        if (读回状态 != S::已读取) return 读回状态;
        if (批.节点组.size() != 1 || 批.节点组.front().查询节点 != 状态节点 || !批.节点组.front().快照)
            return S::结构冲突;
        const auto& 快照 = *批.节点组.front().快照;
        const auto 预期 = 首次正文状态字段(结构.节点组, 形成键, 草案, 1);
        const auto& 字段组 = 快照.结构.字段组;
        if (快照.结构.节点.编码 != 状态节点 || 字段组.size() != 预期.size()
            || !快照.入向外部关系组.empty() || !快照.出向外部关系组.empty()) return S::结构冲突;
        for (const auto& [键, 内容] : 预期) {
            const auto 实际 = std::ranges::find(字段组, 键, &基础字段关系::字段节点);
            if (实际 == 字段组.end() || 实际->所属节点 != 状态节点 || !有效(实际->编码) || 实际->内容 != 内容)
                return S::结构冲突;
        }
        return 会话->核验候选基线(候选, 原视图);
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::结构冲突; }
}

新候选首次数量状态准备结果 新_状态类::准备候选首次数量状态(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选首次数量状态输入& 输入, 基础节点组追加请求& 请求) const noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    using R = 新状态持久读取状态;
    const auto& 发生 = 输入.发生;
    if (!原视图 || !有效(发生.窗口) || !有效(发生.场景) || !有效(发生.原消息)
        || !有效(输入.数量特征) || !有效(输入.类型根) || !有效(输入.最终父概念)
        || 发生.事实时间.语义 != 新状态时间语义::实例绝对UTC || !强时间有效(发生.事实时间))
        return {S::入口拒绝};
    std::shared_ptr<基础持久运行包> 会话;
    const auto 失败 = [&](S 状态) -> 新候选首次数量状态准备结果 {
        return {会话 && 会话->读取() != 原视图 ? S::前提已变化 : 状态};
    };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return 失败(S::入口拒绝);
        const auto 基线 = 会话->核验候选基线(候选, 原视图);
        if (基线 != S::已读取) return 失败(基线);
        const auto F = 输入.数量特征;
        const 新特征准确值 零{std::int64_t{0}};
        新持久状态来源特征 来源;
        const auto 来源状态 = 特征服务_.读取持久状态来源特征(*原视图, F, 来源);
        if (来源状态 != S::已读取) return 失败(来源状态);
        if (来源.存在 != 发生.窗口 || 来源.类型根 != 输入.类型根 || 来源.当前值 != 零
            || 来源.材料类型 != 特征概念材料物理类型::I64标量) return 失败(S::结构冲突);
        constexpr std::array<std::string_view, 2> 特征标记{
            "HY-Ego/1130/当前值字段/v1", "HY-Ego/1130/特征概念字段/v1"};
        const auto 特征键 = 读取基础结构自键(*原视图, 特征标记);
        if (特征键.状态 == B::资源失败) return 失败(S::资源失败);
        if (特征键.状态 != B::已完成 || 特征键.节点组.size() != 特征标记.size()
            || 特征键.节点组[0] == 特征键.节点组[1]) return 失败(S::结构冲突);
        const auto [特征状态, 特征批] = 会话->读取候选节点组(候选, {F});
        if (特征状态 != S::已读取) return 失败(特征状态);
        const auto* 特征快照 = 取指定联合快照(特征批, F);
        if (!特征快照) return 失败(S::结构冲突);
        const auto* 当前值 = 取唯一状态物理字段(*特征快照, 特征键.节点组[0]);
        const auto* 当前概念 = 取唯一状态物理字段(*特征快照, 特征键.节点组[1]);
        if (!当前值 || 当前值->内容 != 基础字段内容{基础值{std::int64_t{1}}}
            || !当前概念 || 当前概念->内容 != 基础字段内容{输入.最终父概念}) return 失败(S::结构冲突);

        const auto 结构 = 读取恢复服务状态结构(*原视图);
        const auto [形成状态, 形成键] = 读取持久状态首次形成UTC键(*原视图);
        const auto 键状态 = 首次接收状态键检查(结构, 形成状态, 形成键);
        if (键状态 != S::已读取) return 失败(键状态);
        const auto& 键 = 结构.节点组;
        const auto& 数据 = 原视图->结构();
        const auto 原关系 = 数据.查询目标字段(F, 键[3]);
        const auto [关系状态, 候选关系] = 会话->读取候选目标字段(候选, F, 键[3]);
        if (关系状态 != S::已读取) return 失败(关系状态);
        if (原关系.empty() || 原关系 != 候选关系) return 失败(S::结构冲突);
        std::vector<稳定编码> 旧状态组;
        旧状态组.reserve(原关系.size());
        for (const auto& 字段 : 原关系) 旧状态组.push_back(字段.所属节点);
        const auto 原批 = 数据.查询节点组完整结构(旧状态组);
        if (原批.状态 == B::资源失败) return 失败(S::资源失败);
        if (原批.状态 != B::已完成 || 原批.节点组.size() != 旧状态组.size()) return 失败(S::结构冲突);
        const auto [旧状态, 候选批] = 会话->读取候选节点组(候选, 旧状态组);
        if (旧状态 != S::已读取) return 失败(旧状态);
        if (候选批.节点组.size() != 旧状态组.size()) return 失败(S::结构冲突);
        std::optional<新状态信息> 最新;
        const 基础联合节点快照* 最新快照 = nullptr;
        稳定编码 最新场景{};
        bool 最新并列 = false;
        for (const auto& 字段 : 原关系) {
            const auto 节点 = 字段.所属节点;
            const auto* 原 = 取指定联合快照(原批, 节点);
            const auto* 现场 = 取指定联合快照(候选批, 节点);
            if (!原 || !现场 || !状态联合快照相同(*原, *现场)) return 失败(S::结构冲突);
            const auto* 来源字段 = 取唯一状态物理字段(*原, 键[3]);
            if (!来源字段 || *来源字段 != 字段 || 字段.内容 != 基础字段内容{F}) return 失败(S::结构冲突);
            const auto 状态 = 读取持久状态节点(*原视图, 键, 形成键, 节点);
            if (状态.状态 == R::资源失败) return 失败(S::资源失败);
            if (状态.状态 == R::前提已变化) return 失败(S::前提已变化);
            if (状态.状态 != R::已读取 || !状态.信息 || 状态.信息->节点 != 节点
                || 状态.信息->来源实例特征节点 != F || 状态.信息->被描述存在节点 != 发生.窗口
                || 状态.信息->强时间.语义 != 新状态时间语义::实例绝对UTC
                || !强时间有效(状态.信息->强时间)) return 失败(S::结构冲突);
            const auto [场景状态, 场景] = 新_场景类::读取持久状态发生场景(*原视图, 节点);
            if (场景状态 != S::已读取) return 失败(场景状态);
            const auto 闭包 = 核验旧数量状态闭包(*原视图, *原, 状态.信息->被引用次数);
            if (闭包 != S::已读取) return 失败(闭包);
            const auto 时间 = 状态.信息->强时间.纳秒;
            if (!最新 || 时间 > 最新->强时间.纳秒) {
                最新 = 状态.信息;
                最新快照 = 现场;
                最新场景 = 场景;
                最新并列 = false;
            } else if (时间 == 最新->强时间.纳秒) {
                最新并列 = true;
            }
        }
        if (!最新 || !最新快照 || 最新并列 || !最新->持久派生 || 最新场景 != 发生.场景
            || 最新->持久派生->特征类型根 != 输入.类型根 || 最新->固定准确值 != 零
            || 最新->强时间.纳秒 >= 发生.事实时间.纳秒 || 最新->被引用次数 < 0
            || 最新->被引用次数 == (std::numeric_limits<std::int64_t>::max)()) return 失败(S::结构冲突);
        const auto* 计数 = 取唯一状态物理字段(*最新快照, 键[7]);
        if (!计数 || 计数->内容 != 基础字段内容{基础值{最新->被引用次数}}) return 失败(S::结构冲突);
        const auto 形成时间 = std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        if (!std::in_range<std::int64_t>(形成时间) || 形成时间 < 0) return 失败(S::结构冲突);
        新候选首次数量状态草案 草案{最新->节点, F, {请求.新节点组.size()}, 最新->强时间,
            发生.事实时间, static_cast<std::int64_t>(形成时间), 最新->被引用次数, *计数};
        基础组内新节点 节点;
        const auto 字段组 = 首次数量状态字段(键, 形成键, 草案, 0);
        节点.字段组.reserve(字段组.size());
        for (const auto& [字段键, 内容] : 字段组)
            std::visit([&](const auto& 材料) { 节点.字段组.push_back({字段键, 材料}); }, 内容);
        const auto 末次基线 = 会话->核验候选基线(候选, 原视图);
        if (末次基线 != S::已读取) return 失败(末次基线);
        for (const auto* 快照 : {特征快照, 最新快照}) {
            const auto 已保护 = std::ranges::find_if(请求.预期联合节点组, [&](const auto& 项) {
                return 项.结构.节点 == 快照->结构.节点;
            });
            if (已保护 == 请求.预期联合节点组.end()) 请求.预期联合节点组.push_back(*快照);
            else if (!状态联合快照相同(*已保护, *快照)) return 失败(S::结构冲突);
        }
        for (const auto n : {键[0], 键[1], 键[3], 键[5], 键[6], 键[7], 形成键}) {
            if (std::ranges::find(请求.只读预期.节点组, n, &基础节点::编码) == 请求.只读预期.节点组.end())
                请求.只读预期.节点组.push_back({n});
        }
        请求.新节点组.push_back(std::move(节点));
        return {S::已读取, 草案};
    } catch (const std::bad_alloc&) { return 失败(S::资源失败); }
    catch (const std::length_error&) { return 失败(S::资源失败); }
    catch (...) { return 失败(S::结构冲突); }
}

基础持久状态 新_状态类::确认候选首次数量状态引用(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选首次数量状态输入& 输入, 稳定编码 状态列表键,
    const 新候选首次数量状态草案& 状态, const 新候选首次数量动态草案& 动态,
    基础节点组追加请求& 请求) const noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    if (!原视图 || !有效(状态列表键) || !有效(状态.前状态) || !有效(动态.状态引用键))
        return S::入口拒绝;
    std::shared_ptr<基础持久运行包> 会话;
    const auto 失败 = [&](S 状态码) { return 会话 && 会话->读取() != 原视图 ? S::前提已变化 : 状态码; };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return 失败(S::入口拒绝);
        const auto 基线 = 会话->核验候选基线(候选, 原视图);
        if (基线 != S::已读取) return 失败(基线);
        const auto 后态槽 = 状态.后状态槽.索引;
        const auto 前项槽 = 动态.前态项槽.索引;
        const auto 后项槽 = 动态.后态项槽.索引;
        const auto 动态槽 = 动态.动态槽.索引;
        const auto 槽数 = 请求.新节点组.size();
        if (后态槽 >= 槽数 || 前项槽 >= 槽数 || 后项槽 >= 槽数 || 动态槽 >= 槽数
            || 后态槽 == 前项槽 || 后态槽 == 后项槽 || 后态槽 == 动态槽 || 前项槽 == 后项槽
            || 前项槽 == 动态槽 || 后项槽 == 动态槽 || 状态.数量特征 != 输入.数量特征
            || 状态.后事实时间 != 输入.发生.事实时间 || 状态.原引用次数 < 0
            || 状态.原引用次数 == (std::numeric_limits<std::int64_t>::max)()) return 失败(S::结构冲突);
        constexpr std::size_t 场景状态列表位置 = 4;
        const auto 场景结构 = 读取恢复服务场景结构(*原视图);
        if (场景结构.状态 == B::资源失败) return 失败(S::资源失败);
        if (场景结构.状态 != B::已完成 || 场景结构.节点组.size() <= 场景状态列表位置
            || 场景结构.节点组[场景状态列表位置] != 状态列表键 || 状态列表键 == 动态.状态引用键)
            return 失败(S::结构冲突);
        const auto 结构 = 读取恢复服务状态结构(*原视图);
        const auto [形成状态, 形成键] = 读取持久状态首次形成UTC键(*原视图);
        const auto 键状态 = 首次接收状态键检查(结构, 形成状态, 形成键);
        if (键状态 != S::已读取) return 失败(键状态);
        const auto& 键 = 结构.节点组;
        auto& 后态 = 请求.新节点组[后态槽];
        const auto 预期 = 首次数量状态字段(键, 形成键, 状态, 0);
        if (后态.字段组.size() != 预期.size() || 后态.自键标记 || 后态.待解析U64字段)
            return 失败(S::结构冲突);
        for (const auto& [字段键, 内容] : 预期) {
            const auto 字段 = std::ranges::find(后态.字段组, 字段键, &基础组内初始字段::字段节点);
            if (字段 == 后态.字段组.end()) return 失败(S::结构冲突);
            const bool 相符 = std::visit([&](const auto& 值) {
                const auto* 实际 = std::get_if<std::decay_t<decltype(值)>>(&字段->内容);
                return 实际 && *实际 == 值;
            }, 内容);
            if (!相符) return 失败(S::结构冲突);
        }
        const auto 指向前态 = [&](const auto& 内容) {
            const auto* 节点 = std::get_if<稳定编码>(&内容);
            return 节点 && *节点 == 状态.前状态;
        };
        const auto 指向后态 = [&](const auto& 内容) {
            const auto* 槽 = std::get_if<基础组内节点引用>(&内容);
            return 槽 && 槽->索引 == 后态槽;
        };
        std::size_t 前项引用 = 0, 后项引用 = 0, 场景引用 = 0;
        for (std::size_t i = 0; i < 槽数; ++i) {
            const auto& 节点 = 请求.新节点组[i];
            for (const auto& 字段 : 节点.字段组) {
                if (字段.字段节点 == 状态.前状态) return 失败(S::结构冲突);
                if (指向前态(字段.内容) && (i != 前项槽 || 字段.字段节点 != 动态.状态引用键 || ++前项引用 != 1))
                    return 失败(S::结构冲突);
                if (指向后态(字段.内容) && (i != 后项槽 || 字段.字段节点 != 动态.状态引用键 || ++后项引用 != 1))
                    return 失败(S::结构冲突);
            }
            if (节点.待解析U64字段 && (节点.待解析U64字段->字段节点 == 状态.前状态
                || std::ranges::any_of(节点.待解析U64字段->元素组, [&](const auto& 项) {
                    return 指向前态(项) || 指向后态(项);
                }))) return 失败(S::结构冲突);
        }
        for (const auto& 字段 : 请求.追加字段组) {
            if (字段.所属节点 == 状态.前状态 || 字段.字段节点 == 状态.前状态 || 指向前态(字段.内容))
                return 失败(S::结构冲突);
            if (指向后态(字段.内容) && (字段.所属节点 != 输入.发生.场景 || 字段.字段节点 != 状态列表键
                || ++场景引用 != 1)) return 失败(S::结构冲突);
        }
        if (前项引用 != 1 || 后项引用 != 1 || 场景引用 != 1
            || std::ranges::any_of(请求.追加外部关系组, [&](const auto& 边) {
                return 指向前态(边.源节点) || 指向前态(边.目标节点)
                    || 指向后态(边.源节点) || 指向后态(边.目标节点);
            })) return 失败(S::结构冲突);
        if (!请求.删除字段关系组.empty() || !请求.删除节点组.empty() || !请求.删除外部关系组.empty()
            || !请求.当前字段赋值组.empty() || !请求.当前整数递增组.empty() || !请求.当前追加字段键组.empty()
            || !请求.窄写字段键组.empty() || !请求.窄关系端点组.empty()) return 失败(S::结构冲突);
        const auto [读回状态, 批] = 会话->读取候选节点组(候选, {状态.前状态});
        if (读回状态 != S::已读取) return 失败(读回状态);
        const auto* 前态 = 取指定联合快照(批, 状态.前状态);
        if (!前态) return 失败(S::结构冲突);
        const auto 已保护 = std::ranges::find_if(请求.预期联合节点组, [&](const auto& 项) {
            return 项.结构.节点.编码 == 状态.前状态;
        });
        if (已保护 == 请求.预期联合节点组.end() || !状态联合快照相同(*前态, *已保护))
            return 失败(S::结构冲突);
        const auto* 前计数 = 取唯一状态物理字段(*前态, 键[7]);
        const auto 闭包 = 核验旧数量状态闭包(*原视图, *前态, 状态.原引用次数);
        if (闭包 != S::已读取) return 失败(闭包);
        if (!前计数 || *前计数 != 状态.前计数字段 || 前计数->内容 != 基础字段内容{基础值{状态.原引用次数}})
            return 失败(S::结构冲突);
        for (const auto& 替换 : 请求.替换字段组) {
            const auto 原字段 = 原视图->结构().查询字段关系(替换.字段关系);
            if (指向前态(替换.新内容) || !原字段 || 原字段->所属节点 == 状态.前状态
                || 原字段->字段节点 == 状态.前状态 || 指向前态(原字段->内容)) return 失败(S::结构冲突);
        }
        const auto 末次基线 = 会话->核验候选基线(候选, 原视图);
        if (末次基线 != S::已读取) return 失败(末次基线);
        请求.替换字段组.push_back({前计数->编码, 基础值{状态.原引用次数 + 1}});
        const auto 后计数 = std::ranges::find(后态.字段组, 键[7], &基础组内初始字段::字段节点);
        后计数->内容 = 基础值{std::int64_t{2}};
        return S::已读取;
    } catch (const std::bad_alloc&) { return 失败(S::资源失败); }
    catch (const std::length_error&) { return 失败(S::资源失败); }
    catch (...) { return 失败(S::结构冲突); }
}

基础持久状态 新_状态类::读取候选首次数量状态(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选首次数量状态草案& 状态, const 基础候选节点凭据& 后状态,
    稳定编码 实际前态项, 稳定编码 实际后态项, 稳定编码 实际场景, 稳定编码 状态列表键) const noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    const auto S0 = 状态.前状态;
    const auto S1 = 后状态.编码();
    if (!原视图 || !有效(S0) || !有效(S1) || !有效(实际前态项) || !有效(实际后态项)
        || !有效(实际场景) || !有效(状态列表键)) return S::入口拒绝;
    std::shared_ptr<基础持久运行包> 会话;
    const auto 失败 = [&](S 状态码) { return 会话 && 会话->读取() != 原视图 ? S::前提已变化 : 状态码; };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return 失败(S::入口拒绝);
        const auto 基线 = 会话->核验候选基线(候选, 原视图);
        if (基线 != S::已读取) return 失败(基线);
        const auto& 数据 = 原视图->结构();
        if (S0 == S1 || S1 == 实际前态项 || S1 == 实际后态项 || 实际前态项 == 实际后态项
            || 数据.查询节点(S1) || 数据.查询节点(实际前态项) || 数据.查询节点(实际后态项)
            || 状态.原引用次数 < 0 || 状态.原引用次数 == (std::numeric_limits<std::int64_t>::max)()
            || 状态.前事实时间.语义 != 新状态时间语义::实例绝对UTC
            || 状态.后事实时间.语义 != 新状态时间语义::实例绝对UTC
            || !强时间有效(状态.前事实时间) || !强时间有效(状态.后事实时间)
            || 状态.前事实时间.纳秒 >= 状态.后事实时间.纳秒 || 状态.后首次形成UTC < 0)
            return 失败(S::结构冲突);
        const auto 结构 = 读取恢复服务状态结构(*原视图);
        const auto [形成状态, 形成键] = 读取持久状态首次形成UTC键(*原视图);
        const auto 键状态 = 首次接收状态键检查(结构, 形成状态, 形成键);
        if (键状态 != S::已读取) return 失败(键状态);
        const auto& 键 = 结构.节点组;
        constexpr std::size_t 场景状态列表位置 = 4, 动态状态引用位置 = 7;
        const auto 场景结构 = 读取恢复服务场景结构(*原视图);
        const auto 动态结构 = 新_动态类::读取恢复原子持久结构(*原视图);
        if (场景结构.状态 == B::资源失败 || 动态结构.状态 == B::资源失败) return 失败(S::资源失败);
        if (场景结构.状态 != B::已完成 || 场景结构.节点组.size() <= 场景状态列表位置
            || 场景结构.节点组[场景状态列表位置] != 状态列表键 || 动态结构.状态 != B::已完成
            || 动态结构.节点组.size() <= 动态状态引用位置) return 失败(S::结构冲突);
        const auto 状态引用键 = 动态结构.节点组[动态状态引用位置];
        const auto 原批 = 数据.查询节点组完整结构({S0});
        if (原批.状态 == B::资源失败) return 失败(S::资源失败);
        const auto* 原前态 = 取指定联合快照(原批, S0);
        if (原批.状态 != B::已完成 || !原前态) return 失败(S::结构冲突);
        const auto [现场状态, 现场批] = 会话->读取候选节点组(候选, {S0, S1});
        if (现场状态 != S::已读取) return 失败(现场状态);
        const auto* 现场前态 = 取指定联合快照(现场批, S0);
        const auto* 现场后态 = 取指定联合快照(现场批, S1);
        if (!现场前态 || !现场后态) return 失败(S::结构冲突);
        const auto 前计数 = 取唯一状态物理字段(*原前态, 键[7]);
        const auto 后计数 = 取唯一状态物理字段(*现场前态, 键[7]);
        const auto 前来源 = 取唯一状态物理字段(*原前态, 键[3]);
        const auto 前时间 = 取唯一状态物理字段(*原前态, 键[6]);
        const auto 前值 = 取唯一状态物理字段(*原前态, 键[5]);
        if (!前计数 || *前计数 != 状态.前计数字段
            || 前计数->内容 != 基础字段内容{基础值{状态.原引用次数}}
            || !后计数 || 后计数->编码 != 前计数->编码
            || 后计数->内容 != 基础字段内容{基础值{状态.原引用次数 + 1}}
            || !前来源 || 前来源->内容 != 基础字段内容{状态.数量特征}
            || !前时间 || 前时间->内容 != 基础字段内容{编码强时间(状态.前事实时间)}
            || !前值 || 前值->内容 != 基础字段内容{基础值{std::int64_t{0}}}
            || !std::cmp_equal(原前态->入向字段组.size(), 状态.原引用次数)
            || !std::cmp_equal(现场前态->入向字段组.size(), 状态.原引用次数 + 1))
            return 失败(S::结构冲突);
        const auto 是实际引用 = [](const 基础字段关系& 字段, 稳定编码 宿主, 稳定编码 字段键, 稳定编码 目标) {
            return 有效(字段.编码) && 字段.所属节点 == 宿主 && 字段.字段节点 == 字段键
                && 字段.内容 == 基础字段内容{目标};
        };
        auto 前态预期 = *原前态;
        auto 前比对 = *现场前态;
        const auto 新前态引用 = std::ranges::find_if(前比对.入向字段组, [&](const auto& 字段) {
            return 是实际引用(字段, 实际前态项, 状态引用键, S0);
        });
        if (新前态引用 == 前比对.入向字段组.end()) return 失败(S::结构冲突);
        前比对.入向字段组.erase(新前态引用);
        const auto 预期计数 = std::ranges::find(前态预期.结构.字段组, 前计数->编码, &基础字段关系::编码);
        预期计数->内容 = 后计数->内容;
        if (!状态联合快照相同(前比对, 前态预期)) return 失败(S::结构冲突);
        const auto 预期 = 首次数量状态字段(键, 形成键, 状态, 2);
        if (现场后态->结构.字段组.size() != 预期.size() || 现场后态->入向字段组.size() != 2
            || !现场后态->入向外部关系组.empty() || !现场后态->出向外部关系组.empty())
            return 失败(S::结构冲突);
        for (const auto& [字段键, 内容] : 预期) {
            const auto* 字段 = 取唯一状态物理字段(*现场后态, 字段键);
            if (!字段 || 字段->内容 != 内容) return 失败(S::结构冲突);
        }
        const auto& 引用 = 现场后态->入向字段组;
        if (std::ranges::count_if(引用, [&](const auto& 字段) {
                return 是实际引用(字段, 实际后态项, 状态引用键, S1);
            }) != 1 || std::ranges::count_if(引用, [&](const auto& 字段) {
                return 是实际引用(字段, 实际场景, 状态列表键, S1);
            }) != 1) return 失败(S::结构冲突);
        return 会话->核验候选基线(候选, 原视图);
    } catch (const std::bad_alloc&) { return 失败(S::资源失败); }
    catch (const std::length_error&) { return 失败(S::资源失败); }
    catch (...) { return 失败(S::结构冲突); }
}

基础持久状态 新_状态类::恢复当前权威(const 基础持久视图& 视图) noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return S::入口拒绝;
        if (会话->读取().get() != &视图) return S::前提已变化;
        const auto 候选 = 读取恢复服务状态结构(视图);
        const auto [形成状态, 形成键] = 读取持久状态首次形成UTC键(视图);
        std::lock_guard 锁(新状态互斥);
        if (会话->读取().get() != &视图) return S::前提已变化;
        if (候选.状态 == B::节点不存在) return S::材料不完整;
        if (候选.状态 == B::资源失败) return S::资源失败;
        if (候选.状态 != B::已完成 || 候选.节点组.size() != 状态自键组.size())
            return S::结构冲突;
        if (形成状态 == B::资源失败) return S::资源失败;
        if (形成状态 != B::已完成 && 形成状态 != B::节点不存在) return S::结构冲突;
        if (形成状态 == B::已完成 && !有效(形成键)) return S::结构冲突;

        const bool 首次 = !结构已初始化();
        if (!首次 && !结构仍存在()) return S::结构冲突;
        for (std::size_t i = 0; i < 候选.节点组.size(); ++i) {
            const auto 已有 = *状态自键组[i].节点;
            if (已有 != (首次 ? 稳定编码{} : 候选.节点组[i])) return S::结构冲突;
        }
        const auto 原形成 = 状态首次形成UTC字段;
        if (!首次) {
            if (形成状态 == B::已完成 && 有效(原形成) && 原形成 != 形成键)
                return S::结构冲突;
            return S::已读取;
        }
        for (std::size_t i = 0; i < 候选.节点组.size(); ++i)
            *状态自键组[i].节点 = 候选.节点组[i];
        if (形成状态 == B::已完成) 状态首次形成UTC字段 = 形成键;
        const bool 前提已变 = 会话->读取().get() != &视图;
        if (前提已变 || !结构仍存在()) {
            for (const auto& 项 : 状态自键组) *项.节点 = {};
            状态首次形成UTC字段 = 原形成;
            return 前提已变 ? S::前提已变化 : S::结构冲突;
        }
        return S::已读取;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::结构冲突; }
}
bool 新_状态类::初始化() noexcept {
    try {
        if (基础持久运行包::读取已绑定会话(全局基础数据集)) {
            std::lock_guard 锁(新状态互斥);
            return 结构已初始化() && 结构仍存在();
        }
        std::lock_guard 锁(新状态互斥);
        if (!特征服务_.初始化()) return false;
        auto 建立 = [](稳定编码& 节点) {
            if (有效(节点)) return 节点仍存在(节点);
            节点 = 全局基础数据集.新建节点();
            return 有效(节点);
        };
        const bool 原八键齐备 = 结构已初始化()
            ? 结构仍存在()
            : std::ranges::all_of(状态自键组, [&](const auto& 项) { return 建立(*项.节点); });
        if (!原八键齐备 || 发表状态结构键() != 基础结构操作状态::已完成 || !建立(状态首次形成UTC字段))
            return false;
        const std::array 首次形成定义{基础自键定义{首次形成UTC标记, 状态首次形成UTC字段}};
        return 发表基础结构自键(全局基础数据集, 首次形成定义) == 基础结构操作状态::已完成;
    } catch (...) {
        return false;
    }
}

新特征状态构造绑定 新_状态类::取得特征状态构造绑定() const {
    std::lock_guard 锁(新状态互斥);
    新特征状态构造绑定 绑定;
    绑定.owner_ = this;
    for (std::size_t i = 0; i < 状态自键组.size(); ++i)
        绑定.字段_[i] = *状态自键组[i].节点;
    if (std::any_of(绑定.字段_.begin(), 绑定.字段_.end(),
        [](稳定编码 n) { return !有效(n); }))
        throw std::logic_error("feature state binding before state initialization");
    return 绑定;
}

std::optional<基础组内节点引用> 新_状态类::准备局部组成首状态(
    基础节点组追加请求& 请求, 稳定编码 子, 基础组内节点引用 特征, 稳定编码 类型,
    稳定编码 父, const 新状态强时间& 时间) const {
    if (特征.索引 >= 请求.新节点组.size() ||
        时间.语义 != 新状态时间语义::实例绝对UTC || 时间.纳秒 < 0) return {};
    const auto 绑定 = 取得特征状态构造绑定();
    const auto& 键 = 绑定.字段_;
    const 基础组内节点引用 状态{请求.新节点组.size()};
    请求.新节点组.push_back({{{键[0], 键[1]}, {键[2], 子}, {键[3], 特征},
        {键[4], 类型}, {键[5], 父}, {键[6], 编码强时间(时间)}, {键[7], 基础值{std::int64_t{2}}}}});
    for (const auto n : 键) 请求.只读预期.节点组.push_back({n});
    for (const auto n : {子, 类型, 父}) 请求.只读预期.节点组.push_back({n});
    return 状态;
}

基础节点组追加状态 新_状态类::准备指代关系状态组(
    const 新特征状态构造绑定& 绑定, 新指代关系初建准备& 准备, const 新状态强时间& 时间) const {
    using A = 基础节点组追加状态;
    if (绑定.owner_ != this || !准备.owner_ || 准备.状态已准备_
        || 准备.提交已尝试_ || 准备.业务片段_
        || 时间.语义 != 新状态时间语义::实例绝对UTC || 时间.纳秒 < 0) return A::入口拒绝;
    try {
        // 本步骤只写本次追加请求。失败时不会污染原准备材料。
        auto 请求 = 准备.请求_;
        std::vector<基础组内节点引用> 状态组;
        const auto& k = 绑定.字段_;
        for (const auto& 项 : 准备.项组_) {
            if (!项.值已改变) continue;
            状态组.push_back(基础组内节点引用{请求.新节点组.size()});
            const auto 端点 = [](const auto& x) -> 基础组内字段内容 { return x; };
            基础组内新节点 状态{{{k[0], k[1]},
                {k[2], std::visit(端点, 项.宿主)}, {k[3], std::visit(端点, 项.特征)}, {k[4], 准备.概念_},
                {k[6], 编码强时间(时间)}, {k[7], 基础值{std::int64_t{1}}}}};
            if (项.值) {
                状态.字段组.push_back({k[5], *项.值});
                请求.只读预期.节点组.push_back({*项.值});
            }
            请求.新节点组.push_back(std::move(状态));
        }
        if (!状态组.empty()) {
            for (const auto f : k) 请求.只读预期.节点组.push_back({f});
            请求.只读预期.节点组.push_back({准备.概念_});
        }
        准备.请求_ = std::move(请求);
        准备.状态槽组_ = std::move(状态组);
        准备.状态已准备_ = true;
        return A::已完成;
    } catch (const std::bad_alloc&) {
        return A::资源失败;
    } catch (const std::length_error&) {
        return A::资源失败;
    }
}

std::optional<基础组内节点引用> 新_状态类::准备服务权限首状态(基础节点组追加请求& 请求,
    稳定编码 对端, 基础组内节点引用 特征, 稳定编码 类型,
    const std::variant<稳定编码, 基础组内节点引用>& 值, const 新状态强时间& 时间) const {
    const auto* 值槽 = std::get_if<基础组内节点引用>(&值);
    if (特征.索引 >= 请求.新节点组.size() || (值槽 && 值槽->索引 >= 特征.索引)
        || 时间.语义 != 新状态时间语义::实例绝对UTC || 时间.纳秒 < 0) return {};
    const auto 值字段 = std::visit([](const auto& 引用) -> 基础组内字段内容 { return 引用; }, 值);
    const auto keys = 取得特征状态构造绑定();
    const auto& k = keys.字段_;
    const 基础组内节点引用 状态{请求.新节点组.size()};
    请求.新节点组.push_back({{{k[0], k[1]}, {k[2], 对端}, {k[3], 特征},
        {k[4], 类型}, {k[5], 值字段}, {k[6], 编码强时间(时间)}, {k[7], 基础值{std::int64_t{1}}}}});
    for (const auto key : k) 请求.只读预期.节点组.push_back({key});
    for (const auto n : {对端, 类型}) 请求.只读预期.节点组.push_back({n});
    if (const auto* 节点 = std::get_if<稳定编码>(&值)) 请求.只读预期.节点组.push_back({*节点});
    return 状态;
}

新特征状态参与材料 新_状态类::准备特征状态(
    const 新特征状态构造绑定& 绑定, const 新特征当前值候选& 候选,
    const std::variant<稳定编码, 基础组内节点引用>& 持有者,
    const 新状态强时间& 时间, 基础节点组追加请求 附加请求) const {
    // 不取状态锁、不读取F；准备资格由特征owner维护，值只来自本次候选。
    if (绑定.owner_ != this || !候选.准备_ || !候选.已改变_)
        throw std::logic_error("state requires a changed prepared current value");
    if (时间.语义 != 新状态时间语义::实例绝对UTC || 时间.纳秒 < 0)
        throw std::logic_error("formal state requires actual UTC time");
    新特征状态参与材料 参与;
    参与.owner_ = this;
    参与.本轮状态_ = {{}, std::get_if<稳定编码>(&持有者) ? std::get<稳定编码>(持有者) : 稳定编码{},
        候选.特征_, 候选.概念_, 候选.当前值_, 时间, 1};
    参与.请求_ = std::move(附加请求);
    参与.状态槽_ = 参与.请求_.新节点组.size();
    const auto& k = 绑定.字段_;
    基础组内新节点 状态;
    状态.字段组 = {{k[0], k[1]},
        {k[2], std::visit([](const auto& x) -> 基础组内字段内容 { return x; }, 持有者)},
        {k[3], 候选.特征_}, {k[4], 候选.概念_},
        {k[6], 编码强时间(时间)}, {k[7], 基础值{std::int64_t{1}}}};
    if (候选.当前值_) 状态.字段组.push_back({k[5], std::visit([](const auto& x) -> 基础组内字段内容 {
        if constexpr (std::is_same_v<std::decay_t<decltype(x)>, 稳定编码>) return x;
        else return 基础值{x};
    }, *候选.当前值_)});
    for (const auto n : {k[1], 候选.特征_, 候选.概念_})
        参与.请求_.只读预期.节点组.push_back({n});
    if (const auto* w = std::get_if<稳定编码>(&持有者))
        参与.请求_.只读预期.节点组.push_back({*w});
    if (候选.当前值_) if (const auto* v = std::get_if<稳定编码>(&*候选.当前值_))
        参与.请求_.只读预期.节点组.push_back({*v});
    参与.请求_.新节点组.push_back(std::move(状态));
    return 参与;
}

void 新_状态类::合并结果引用(新特征状态参与材料& 材料,
    const 新状态结果引用参与接口& 参与者) const {
    if (材料.owner_ != this || 材料.结果引用已合并_ || !有效(材料.本轮状态_.被描述存在节点))
        throw std::logic_error("state result composition owner or stage mismatch");
    材料.结果引用已合并_ = true; // 已消费本轮参与资格；失败后丢弃整份准备。
    const auto& s = 材料.本轮状态_;
    // 一次纯构造；不读取F、场景或结果owner，不平移已约定的绝对槽位。
    auto 构造 = 参与者.构造同组状态引用({基础组内节点引用{材料.状态槽_},
        s.被描述存在节点, s.来源实例特征节点, s.特征类型概念节点,
        s.固定准确值, s.强时间, 材料.请求_.新节点组.size()});
    const auto 增量 = static_cast<std::int64_t>(构造.新增状态保持数);
    if (增量 > (std::numeric_limits<std::int64_t>::max)() - s.被引用次数)
        throw std::overflow_error("new state reference count overflow");
    // 先在私有副本中拼接；资源失败不暴露半成品，更不重放结果构造。
    auto 请求 = 材料.请求_;
    合并同组结果构造(请求, std::move(构造.追加请求));
    auto& 字段 = 请求.新节点组.at(材料.状态槽_).字段组;
    const auto i = std::find_if(字段.begin(), 字段.end(),
        [](const auto& f) { return f.字段节点 == 状态被引用次数字段; });
    if (i == 字段.end()) throw std::logic_error("prepared state reference count missing");
    i->内容 = 基础值{s.被引用次数 + 增量};
    材料.请求_ = std::move(请求);
    材料.本轮状态_.被引用次数 += 增量;
}

std::optional<新状态信息> 新_状态类::读取词条前状态(
    稳定编码 词条, 稳定编码 特征, const 新特征准确值& 旧值) const {
    // 在特征准备之前调用；按F反向索引限定读取范围。
    std::lock_guard 锁(新状态互斥);
    std::optional<新状态信息> 结果;
    for (const auto& 引用 : 全局基础数据集.查询目标字段(特征, 状态来源实例特征字段)) {
        const auto 状态 = 获取状态(引用.所属节点);
        if (!状态) throw std::logic_error("indexed word state is unreadable");
        if (状态->被描述存在节点 != 词条 || 状态->来源实例特征节点 != 特征
            || 状态->固定准确值 != std::optional<新特征准确值>{旧值}
            || 状态->强时间.语义 != 新状态时间语义::实例绝对UTC) continue;
        if (!结果 || 状态->强时间.纳秒 > 结果->强时间.纳秒) 结果 = *状态;
    }
    return 结果;
}

新状态建立结果 新_状态类::建立状态(
    稳定编码 被描述存在节点,
    稳定编码 特征节点,
    const 新状态强时间& 强时间) noexcept {
    新事实追加保护增量 未消费;
    return 建立状态(被描述存在节点, 特征节点, 强时间, 未消费);
}

新状态建立结果 新_状态类::建立状态(
    稳定编码 被描述存在节点, 稳定编码 特征节点,
    const 新状态强时间& 强时间, 新事实追加保护增量& 增量) noexcept {
    增量 = {};
    新状态建立结果 结果;
    try {
        std::lock_guard 锁(新状态互斥);
        if (!结构仍存在() || !有效(被描述存在节点)
            || !有效(特征节点)) {
            return 结果;
        }
        if (!节点仍存在(被描述存在节点)) {
            结果.状态 = 新状态操作状态::存在不存在;
            return 结果;
        }
        if (!强时间有效(强时间)) {
            结果.状态 = 新状态操作状态::时间不合法;
            return 结果;
        }
        const auto 特征 = 特征服务_.获取特征(特征节点);
        if (!特征) {
            结果.状态 = 新状态操作状态::特征不存在;
            return 结果;
        }
        if (!特征->当前值) {
            结果.状态 = 新状态操作状态::特征当前值不存在;
            return 结果;
        }

        增量.新建节点组.reserve(1);
        增量.新增字段组.reserve(7);
        const auto 状态节点 = 全局基础数据集.新建节点();
        if (!有效(状态节点)) {
            结果.状态 = 新状态操作状态::资源失败;
            return 结果;
        }
        std::vector<稳定编码> 已写字段;
        auto 记录 = [&](稳定编码 字段) {
            if (!有效(字段)) return false;
            已写字段.push_back(字段);
            return true;
        };
        const bool 已写完整 =
            记录(全局基础数据集.添加字段节点(
                状态节点, 状态节点类型字段, 状态节点类型))
            && 记录(全局基础数据集.添加字段节点(
                状态节点, 状态被描述存在字段, 被描述存在节点))
            && 记录(全局基础数据集.添加字段节点(
                状态节点, 状态来源实例特征字段, 特征节点))
            && 记录(全局基础数据集.添加字段节点(
                状态节点, 状态特征类型字段, 特征->特征概念节点))
            && 记录(写入准确值字段(状态节点, *特征->当前值))
            && 记录(全局基础数据集.添加字段值(
                状态节点, 状态强时间字段, 编码强时间(强时间)))
            && 记录(全局基础数据集.添加字段值(
                状态节点, 状态被引用次数字段, 基础值{std::int64_t{0}}));
        if (!已写完整) {
            回滚状态节点(状态节点, 已写字段);
            结果.状态 = 新状态操作状态::资源失败;
            return 结果;
        }
        const auto 读回 = 获取状态(状态节点);
        if (!读回
            || 读回->被描述存在节点 != 被描述存在节点
            || 读回->来源实例特征节点 != 特征节点
            || 读回->特征类型概念节点 != 特征->特征概念节点
            || 读回->固定准确值 != 特征->当前值
            || 读回->强时间 != 强时间
            || 读回->被引用次数 != 0) {
            回滚状态节点(状态节点, 已写字段);
            结果.状态 = 新状态操作状态::结构不一致;
            return 结果;
        }
        结果.状态 = 新状态操作状态::已完成;
        结果.状态节点 = 状态节点;
        结果.状态信息 = *读回;
        增量.新建节点组.push_back(状态节点);
        for (const auto 编码 : 已写字段) {
            const auto 字段 = 全局基础数据集.查询字段关系(编码);
            if (!字段 || 字段->所属节点 != 状态节点)
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"状态追加回执", L"已发布状态的字段回执不符");
            增量.新增字段组.push_back(*字段);
        }
        return 结果;
    } catch (...) {
        结果.状态 = 新状态操作状态::资源失败;
        结果.状态节点.reset();
        结果.状态信息.reset();
        return 结果;
    }
}

新状态建立结果 新_状态类::建立变为未知状态(
    稳定编码 被描述存在节点, 稳定编码 特征节点,
    const 新状态强时间& 强时间) noexcept {
    新事实追加保护增量 未消费;
    return 建立变为未知状态(被描述存在节点, 特征节点, 强时间, 未消费);
}

新状态建立结果 新_状态类::建立变为未知状态(
    稳定编码 被描述存在节点, 稳定编码 特征节点,
    const 新状态强时间& 强时间, 新事实追加保护增量& 增量) noexcept {
    增量 = {};
    新状态建立结果 结果;
    try {
        std::lock_guard 锁(新状态互斥);
        if (!结构仍存在() || !有效(被描述存在节点)
            || !有效(特征节点)) {
            return 结果;
        }
        if (!节点仍存在(被描述存在节点)) {
            结果.状态 = 新状态操作状态::存在不存在;
            return 结果;
        }
        if (!强时间有效(强时间)) {
            结果.状态 = 新状态操作状态::时间不合法;
            return 结果;
        }
        const auto 特征 = 特征服务_.获取特征(特征节点);
        if (!特征) {
            结果.状态 = 新状态操作状态::特征不存在;
            return 结果;
        }
        if (特征->当前值) {
            结果.状态 = 新状态操作状态::入口拒绝;
            return 结果;
        }

        增量.新建节点组.reserve(1);
        增量.新增字段组.reserve(6);
        const auto 状态节点 = 全局基础数据集.新建节点();
        if (!有效(状态节点)) {
            结果.状态 = 新状态操作状态::资源失败;
            return 结果;
        }
        std::vector<稳定编码> 已写字段;
        auto 记录 = [&](稳定编码 字段) {
            if (!有效(字段)) return false;
            已写字段.push_back(字段);
            return true;
        };
        const bool 已写完整 =
            记录(全局基础数据集.添加字段节点(
                状态节点, 状态节点类型字段, 状态节点类型))
            && 记录(全局基础数据集.添加字段节点(
                状态节点, 状态被描述存在字段, 被描述存在节点))
            && 记录(全局基础数据集.添加字段节点(
                状态节点, 状态来源实例特征字段, 特征节点))
            && 记录(全局基础数据集.添加字段节点(
                状态节点, 状态特征类型字段, 特征->特征概念节点))
            // R98：未知状态不写准确值字段，不写任何替代值。
            && 记录(全局基础数据集.添加字段值(
                状态节点, 状态强时间字段, 编码强时间(强时间)))
            && 记录(全局基础数据集.添加字段值(
                状态节点, 状态被引用次数字段, 基础值{std::int64_t{0}}));
        if (!已写完整) {
            回滚状态节点(状态节点, 已写字段);
            结果.状态 = 新状态操作状态::资源失败;
            return 结果;
        }
        const auto 读回 = 获取状态(状态节点);
        if (!读回
            || 读回->被描述存在节点 != 被描述存在节点
            || 读回->来源实例特征节点 != 特征节点
            || 读回->特征类型概念节点 != 特征->特征概念节点
            || 读回->固定准确值 != 特征->当前值
            || 读回->强时间 != 强时间
            || 读回->被引用次数 != 0) {
            回滚状态节点(状态节点, 已写字段);
            结果.状态 = 新状态操作状态::结构不一致;
            return 结果;
        }
        结果.状态 = 新状态操作状态::已完成;
        结果.状态节点 = 状态节点;
        结果.状态信息 = *读回;
        增量.新建节点组.push_back(状态节点);
        for (const auto 编码 : 已写字段) {
            const auto 字段 = 全局基础数据集.查询字段关系(编码);
            if (!字段 || 字段->所属节点 != 状态节点)
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"状态追加回执", L"已发布状态的字段回执不符");
            增量.新增字段组.push_back(*字段);
        }
        return 结果;
    } catch (...) {
        结果.状态 = 新状态操作状态::资源失败;
        结果.状态节点.reset();
        结果.状态信息.reset();
        return 结果;
    }
}

新状态持久读取结果 新_状态类::读取持久状态节点(const 基础持久视图& 视图,
    std::span<const 稳定编码> 键, 稳定编码 形成键, 稳定编码 节点) const {
    using S = 新状态持久读取状态;
    using B = 基础结构操作状态;
    using P = 基础持久状态;
    const auto& 数据 = 视图.结构();
    const auto 身份 = 读取持久状态身份(数据, 键, 节点);
    if (身份 != S::已读取) return {身份};
    const auto 形状 = 读取持久状态形状(数据, 键, 形成键, 节点);
    if (形状 == 持久状态形状::旧) {
        auto 信息 = 解码状态内容(数据, 键, 节点);
        if (!信息) return {S::结构不一致};
        return {S::已读取, std::move(信息)};
    }
    if (形状 != 持久状态形状::新) return {S::结构不一致};
    const auto F = 读取唯一节点字段(数据, 节点, 键[3]);
    const auto 形成 = 读取唯一I64字段(节点, 形成键, 数据);
    const auto 计数 = 读取唯一I64字段(节点, 键[7], 数据);
    const auto 时间字段 = 数据.查询字段(节点, 键[6]);
    const auto 时间 = 时间字段.size() == 1 ? 解码强时间(时间字段.front()) : std::nullopt;
    std::optional<新特征准确值> 值;
    if (!F || !形成 || 形成->second < 0 || !计数 || 计数->second < 0 || !时间
        || 时间->语义 != 新状态时间语义::实例绝对UTC || !读取准确值字段(数据, 节点, 键[5], 值))
        return {S::结构不一致};
    新持久状态来源特征 来源;
    const auto 来源状态 = 特征服务_.读取持久状态来源特征(视图, *F, 来源);
    if (来源状态 != P::已读取) return {映射持久状态依赖(来源状态)};
    using M = 特征概念材料物理类型;
    if (来源.材料类型 != M::I64标量 && 来源.材料类型 != M::UTF8字符串 && 来源.材料类型 != M::U64数组)
        return {S::结构不一致};
    if (值 && 来源.材料类型 == M::I64标量 && !std::holds_alternative<std::int64_t>(*值))
        return {S::结构不一致};
    if (值 && 来源.材料类型 != M::I64标量) {
        const auto* V = std::get_if<稳定编码>(&*值);
        if (!V) return {S::结构不一致};
        const auto 值键 = 读取恢复特征值结构(视图);
        using V状态 = 新特征值保护读取状态;
        if (值键.状态 == V状态::资源失败) return {S::资源失败};
        if (值键.状态 != V状态::已读取) return {S::结构不一致};
        const auto 批 = 数据.查询节点组完整结构({*V});
        if (批.状态 == B::资源失败) return {S::资源失败};
        if (批.状态 != B::已完成 || 批.节点组.size() != 1 || !批.节点组.front().快照)
            return {S::结构不一致};
        const auto 材料 = 新_特征值类::解码特征值快照(批.节点组.front().快照->结构, 值键.解码结构());
        const auto 预期物理 = 来源.材料类型 == M::UTF8字符串 ? 材料物理类型::UTF8字符串 : 材料物理类型::U64数组;
        if (材料.状态 != 新特征值快照解码状态::已解码 || !材料.信息
            || 材料.信息->节点 != *V || 材料.信息->物理类型 != 预期物理) return {S::结构不一致};
    }
    const auto [场景状态, 场景] = 新_场景类::读取持久状态发生场景(视图, 节点);
    if (场景状态 != P::已读取) return {映射持久状态依赖(场景状态)};
    if (计数->second == 0) return {S::结构不一致};
    return {S::已读取, 新状态信息{节点, 来源.存在, *F, 来源.当前概念, 值, *时间, 计数->second,
        新状态持久派生信息{来源.类型根, 场景, 形成->second}}};
}

新状态持久读取结果 新_状态类::读取当前权威状态(稳定编码 状态节点) const noexcept {
    using S = 新状态持久读取状态;
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::未绑定};
        for (;;) {
            const auto 视图 = 会话->读取();
            if (!视图) return {S::结构不一致};
            auto 结果 = 读取当前权威状态(*视图, 状态节点);
            if (结果.状态 != S::前提已变化 || 会话->读取() == 视图) return 结果;
            std::this_thread::yield();
        }
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::结构不一致}; }
}

新状态持久读取结果 新_状态类::读取当前权威状态(const 基础持久视图& 视图,
    稳定编码 状态节点) const noexcept {
    using S = 新状态持久读取状态;
    using B = 基础结构操作状态;
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::未绑定};
        if (会话->读取().get() != &视图) return {S::前提已变化};
        const auto 结构 = 读取恢复服务状态结构(视图);
        const auto 键状态 = 映射状态结构读回(结构);
        if (键状态 != S::已读取) return {键状态};
        const auto [形成状态, 形成键] = 读取持久状态首次形成UTC键(视图);
        if (形成状态 == B::资源失败) return {S::资源失败};
        if (形成状态 != B::已完成 && 形成状态 != B::节点不存在) return {S::结构不一致};
        auto 结果 = 读取持久状态节点(视图, 结构.节点组, 形成键, 状态节点);
        return 会话->读取().get() == &视图 ? 结果 : 新状态持久读取结果{S::前提已变化};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::结构不一致}; }
}

新存在状态持久读取结果 新_状态类::读取当前权威存在状态(
    const 基础持久视图& 预期, 稳定编码 E) const noexcept {
    using S = 新状态持久读取状态;
    std::shared_ptr<基础持久运行包> 会话;
    新存在状态持久读取结果 结果;
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::未绑定};
        const auto 视图 = 会话->读取();
        if (!视图) return {S::结构不一致};
        if (视图.get() != &预期) return {S::前提已变化};
        using B = 基础结构操作状态;
        const auto 结构 = 读取恢复服务状态结构(*视图);
        const auto 键状态 = 映射状态结构读回(结构);
        if (键状态 != S::已读取) return {键状态};
        const auto [形成状态, 形成键] = 读取持久状态首次形成UTC键(*视图);
        if (形成状态 == B::资源失败) return {S::资源失败};
        if (形成状态 != B::已完成 && 形成状态 != B::节点不存在) return {S::结构不一致};
        const auto& 数据 = 视图->结构();
        if (!有效(E) || !数据.查询节点(E)) return {S::材料不完整};
        std::map<稳定编码, bool> 候选;
        for (const auto& 项 : 数据.查询目标字段(E, 结构.节点组[2])) 候选.emplace(项.所属节点, false);
        if (有效(形成键)) {
            std::vector<稳定编码> 特征;
            const auto 枚举 = 特征服务_.枚举持久状态来源特征(*视图, E, 特征);
            if (枚举 != 基础持久状态::已读取) return {映射持久状态依赖(枚举)};
            for (const auto F : 特征)
                for (const auto& 项 : 数据.查询目标字段(F, 结构.节点组[3])) 候选[项.所属节点] = true;
        }
        结果.状态 = S::已读取;
        for (const auto& [节点, 来自F] : 候选) {
            auto 项 = 读取持久状态节点(*视图, 结构.节点组, 形成键, 节点);
            if (项.状态 == S::状态不存在 && !来自F) continue;
            if (项.状态 != S::已读取) return {项.状态 == S::状态不存在 ? S::结构不一致 : 项.状态};
            if (!项.信息 || 项.信息->被描述存在节点 != E) return {S::结构不一致};
            结果.信息组.push_back(std::move(*项.信息));
        }
    } catch (const std::bad_alloc&) { 结果.状态 = S::资源失败; }
    catch (const std::length_error&) { 结果.状态 = S::资源失败; }
    catch (...) { 结果.状态 = S::结构不一致; }
    if (会话 && 会话->读取().get() != &预期) return {S::前提已变化};
    return 结果;
}

std::optional<新状态信息> 新_状态类::获取状态(
    稳定编码 状态节点) const noexcept {
    try {
        using S = 新状态持久读取状态;
        auto 持久 = 读取当前权威状态(状态节点);
        if (持久.状态 == S::已读取) return std::move(持久.信息);
        if (持久.状态 == S::状态不存在) return std::nullopt;
        if (持久.状态 != S::未绑定)
            throw std::logic_error("persistent state read failed");

        std::lock_guard 锁(新状态互斥);
        const std::array 结构节点组{状态节点类型字段, 状态节点类型,
            状态被描述存在字段, 状态来源实例特征字段, 状态特征类型字段,
            状态固定准确值字段, 状态强时间字段, 状态被引用次数字段};
        if (std::none_of(结构节点组.begin(), 结构节点组.end(),
                [](稳定编码 节点) { return 有效(节点); })) return std::nullopt;
        if (std::any_of(结构节点组.begin(), 结构节点组.end(),
                [](稳定编码 节点) { return !有效(节点) || !全局基础数据集.查询节点(节点); }))
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"获取状态", L"状态owner元结构不完整");
        if (!有效(状态节点) || !全局基础数据集.查询节点(状态节点)) return std::nullopt;
        const auto 类型组 = 全局基础数据集.查询字段(状态节点, 状态节点类型字段);
        if (类型组.empty()) return std::nullopt;
        const auto* 类型 = 类型组.size() == 1
            ? std::get_if<稳定编码>(&类型组.front().内容) : nullptr;
        if (!类型 || !有效(*类型) || !全局基础数据集.查询节点(*类型))
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"获取状态", L"状态类型字段损坏");
        if (*类型 != 状态节点类型) return std::nullopt;
        return 解码状态内容(全局基础数据集, 结构节点组, 状态节点);
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"获取状态", L"状态读取抛出工程异常");
    }
}

bool 新_状态类::是状态节点(稳定编码 节点) const noexcept {
    try {
        if (const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集)) {
            const auto 视图 = 会话->读取();
            if (!视图) return false;
            const auto 结构 = 读取恢复服务状态结构(*视图);
            return 映射状态结构读回(结构) == 新状态持久读取状态::已读取
                && 读取持久状态身份(视图->结构(), 结构.节点组, 节点) == 新状态持久读取状态::已读取
                && 会话->读取() == 视图;
        }
        std::lock_guard 锁(新状态互斥);
        if (!结构仍存在() || !节点仍存在(节点)) return false;
        const auto 类型组 = 全局基础数据集.查询字段(
            节点, 状态节点类型字段);
        const auto* 类型 = 类型组.size() == 1
            ? std::get_if<稳定编码>(&类型组.front().内容) : nullptr;
        return 类型 && *类型 == 状态节点类型;
    } catch (...) {
        return false;
    }
}

std::vector<稳定编码> 新_状态类::按存在查询状态(
    稳定编码 被描述存在节点) const noexcept {
    try {
        if (const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集)) {
            using S = 新状态持久读取状态;
            for (;;) {
                const auto 视图 = 会话->读取();
                if (!视图) throw std::runtime_error("bound state view is missing");
                if (!有效(被描述存在节点) || !视图->结构().查询节点(被描述存在节点)) return {};
                const auto 持久 = 读取当前权威存在状态(*视图, 被描述存在节点);
                if (持久.状态 == S::前提已变化 && 会话->读取() != 视图) {
                    std::this_thread::yield();
                    continue;
                }
                if (持久.状态 != S::已读取) throw std::runtime_error("bound state query by existence failed");
                std::vector<稳定编码> 结果;
                结果.reserve(持久.信息组.size());
                for (const auto& 信息 : 持久.信息组) 结果.push_back(信息.节点);
                return 结果;
            }
        }
        std::lock_guard 锁(新状态互斥);
        const std::array 结构节点组{状态节点类型字段, 状态节点类型,
            状态被描述存在字段, 状态来源实例特征字段, 状态特征类型字段,
            状态固定准确值字段, 状态强时间字段, 状态被引用次数字段};
        if (std::none_of(结构节点组.begin(), 结构节点组.end(),
                [](稳定编码 节点) { return 有效(节点); })) return {};
        if (std::any_of(结构节点组.begin(), 结构节点组.end(),
                [](稳定编码 节点) { return !有效(节点) || !全局基础数据集.查询节点(节点); }))
            throw std::runtime_error("state existence query schema is incomplete");
        if (!有效(被描述存在节点) || !全局基础数据集.查询节点(被描述存在节点)) return {};

        // 迁移/删除依赖完整状态证据，不得经容错枚举跳过坏登记。
        std::vector<稳定编码> 登记节点组;
        for (const auto& 登记 : 全局基础数据集.查询目标字段(
            状态节点类型, 状态节点类型字段)) {
            const auto 节点 = 登记.所属节点;
            if (!有效(节点) || !全局基础数据集.查询节点(节点))
                throw std::runtime_error("registered state node is missing");
            登记节点组.push_back(节点);
        }
        std::sort(登记节点组.begin(), 登记节点组.end());
        登记节点组.erase(std::unique(登记节点组.begin(), 登记节点组.end()), 登记节点组.end());
        std::vector<稳定编码> 结果;
        for (const auto 节点 : 登记节点组) {
            const auto 类型组 = 全局基础数据集.查询字段(节点, 状态节点类型字段);
            const auto* 类型 = 类型组.size() == 1
                ? std::get_if<稳定编码>(&类型组.front().内容) : nullptr;
            if (!类型 || *类型 != 状态节点类型)
                throw std::runtime_error("registered state type field is invalid or duplicated");
            const auto 信息 = 获取状态(节点);
            if (!信息)
                throw std::runtime_error("registered state cannot be read by existence query");
            if (信息->被描述存在节点 == 被描述存在节点) 结果.push_back(节点);
        }
        return 结果;
    } catch (const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"按存在查询状态",
            L"正式状态读取异常，不能将故障解释为无历史状态证据。", e.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"按存在查询状态",
            L"未知工程读取异常，不能返回无证据结果。");
    }
}

std::vector<稳定编码> 新_状态类::按实例特征查询状态(
    稳定编码 来源实例特征节点) const noexcept {
    try {
        if (const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集)) {
            using S = 新状态持久读取状态;
            using B = 基础结构操作状态;
            for (;;) {
                const auto 视图 = 会话->读取();
                if (!视图) throw std::runtime_error("bound state view is missing");
                const auto& 数据 = 视图->结构();
                if (!有效(来源实例特征节点) || !数据.查询节点(来源实例特征节点)) return {};
                const auto 结构 = 读取恢复服务状态结构(*视图);
                const auto [形成状态, 形成键] = 读取持久状态首次形成UTC键(*视图);
                if (映射状态结构读回(结构) != S::已读取
                    || (形成状态 != B::已完成 && 形成状态 != B::节点不存在))
                    throw std::runtime_error("bound state schema cannot be read");
                std::set<稳定编码> 结果;
                for (const auto& 字段 : 数据.查询目标字段(来源实例特征节点, 结构.节点组[3])) {
                    const auto 状态 = 读取持久状态节点(*视图, 结构.节点组, 形成键, 字段.所属节点);
                    if (会话->读取() != 视图) break;
                    if (状态.状态 != S::已读取 || !状态.信息 || 状态.信息->来源实例特征节点 != 来源实例特征节点)
                        throw std::runtime_error("bound state source index cannot be read");
                    结果.insert(字段.所属节点);
                }
                if (会话->读取() == 视图) return {结果.begin(), 结果.end()};
                std::this_thread::yield();
            }
        }
        std::lock_guard 锁(新状态互斥);
        const std::array 结构节点组{状态节点类型字段, 状态节点类型,
            状态被描述存在字段, 状态来源实例特征字段, 状态特征类型字段,
            状态固定准确值字段, 状态强时间字段, 状态被引用次数字段};
        if (std::none_of(结构节点组.begin(), 结构节点组.end(),
                [](稳定编码 节点) { return 有效(节点); })) return {};
        if (std::any_of(结构节点组.begin(), 结构节点组.end(),
                [](稳定编码 节点) { return !有效(节点) || !全局基础数据集.查询节点(节点); }))
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"按实例特征查询状态", L"状态owner元结构不完整");
        if (!有效(来源实例特征节点) || !全局基础数据集.查询节点(来源实例特征节点)) return {};
        return 筛选状态([&](稳定编码 节点) {
            const auto 信息 = 获取状态(节点);
            if (!信息)
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"按实例特征查询状态", L"登记状态节点不可读");
            return 信息->来源实例特征节点 == 来源实例特征节点;
        });
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"按实例特征查询状态", L"状态查询抛出工程异常");
    }
}

std::vector<稳定编码> 新_状态类::按特征类型查询状态(
    稳定编码 特征类型概念节点) const noexcept {
    try {
        std::lock_guard 锁(新状态互斥);
        if (!节点仍存在(特征类型概念节点)) return {};
        return 筛选状态([&](稳定编码 节点) {
            const auto 信息 = 获取状态(节点);
            return 信息 && 信息->特征类型概念节点 == 特征类型概念节点;
        });
    } catch (...) {
        return {};
    }
}

std::vector<稳定编码> 新_状态类::按准确值查询状态(
    const 新特征准确值& 固定准确值) const noexcept {
    try {
        std::lock_guard 锁(新状态互斥);
        if (const auto* 节点 = std::get_if<稳定编码>(&固定准确值);
            节点 && !节点仍存在(*节点)) return {};
        return 筛选状态([&](稳定编码 节点) {
            const auto 信息 = 获取状态(节点);
            return 信息 && 信息->固定准确值 == 固定准确值;
        });
    } catch (...) {
        return {};
    }
}

std::vector<稳定编码> 新_状态类::按强时间查询状态(
    const 新状态强时间& 强时间) const noexcept {
    try {
        std::lock_guard 锁(新状态互斥);
        if (!强时间有效(强时间)) return {};
        return 筛选状态([&](稳定编码 节点) {
            const auto 信息 = 获取状态(节点);
            return 信息 && 信息->强时间 == 强时间;
        });
    } catch (...) {
        return {};
    }
}

std::vector<稳定编码> 新_状态类::查找完全相同状态(
    稳定编码 被描述存在节点,
    稳定编码 来源实例特征节点,
    稳定编码 特征类型概念节点,
    const 新特征准确值& 固定准确值,
    const 新状态强时间& 强时间) const noexcept {
    try {
        std::lock_guard 锁(新状态互斥);
        if (!节点仍存在(被描述存在节点)
            || !节点仍存在(来源实例特征节点)
            || !节点仍存在(特征类型概念节点)
            || !强时间有效(强时间)) return {};
        return 筛选状态([&](稳定编码 节点) {
            const auto 信息 = 获取状态(节点);
            return 信息
                && 信息->被描述存在节点 == 被描述存在节点
                && 信息->来源实例特征节点 == 来源实例特征节点
                && 信息->特征类型概念节点 == 特征类型概念节点
                && 信息->固定准确值 == 固定准确值
                && 信息->强时间 == 强时间;
        });
    } catch (...) {
        return {};
    }
}


// 引用计数与引用边须共同发表。原独立写口仍使用同一互斥，准备期间不能穿插其读回/回滚。
struct 新状态计数准备::实现 final {
    const 新_状态类* owner = nullptr;
    std::thread::id 线程 = std::this_thread::get_id();
    std::unique_lock<std::recursive_mutex> 锁{新状态互斥};
    基础节点组追加请求 请求;
    bool 已封存 = false, 已结束 = false;
    std::optional<基础封存追加片段> 片段;
    std::optional<基础片段发布回执> 回执;

    实现() {
        核对状态计数写入无准备();
        状态活动计数准备 = this;
    }
    void 释放锁() noexcept {
        if (!锁.owns_lock()) return;
        if (线程 != std::this_thread::get_id() || 状态活动计数准备 != this)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"状态计数参与", L"计数准备释放资格不符");
        状态活动计数准备 = nullptr;
        锁.unlock();
    }
    void 核对(const 新_状态类* o) const noexcept {
        if (owner != o || 线程 != std::this_thread::get_id())
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"状态计数参与", L"准备跨owner或跨线程使用");
    }
    ~实现() noexcept {
        if (锁.owns_lock() && 线程 != std::this_thread::get_id())
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"状态计数参与", L"持锁准备不能跨线程销毁");
        // 未发表仅释放准备；已发表从不恢复旧计数或撤销事实。
        释放锁();
    }
};
新状态计数准备::新状态计数准备(std::unique_ptr<实现> p) noexcept : 实现_(std::move(p)) {}
新状态计数准备::~新状态计数准备() = default;
新状态计数准备::新状态计数准备(新状态计数准备&&) noexcept = default;
新状态计数准备& 新状态计数准备::operator=(新状态计数准备&&) noexcept = default;

std::optional<新状态操作状态> 新_状态类::核验旧写状态形状(
    const 基础持久视图& 视图, 稳定编码 节点, bool 删除) const {
    using S = 新状态操作状态;
    using R = 新状态持久读取状态;
    using B = 基础结构操作状态;
    const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
    if (!会话 || 会话->读取().get() != &视图) return S::入口拒绝;
    const auto 结构 = 读取恢复服务状态结构(视图);
    const auto 键状态 = 映射状态结构读回(结构);
    if (键状态 != R::已读取) return 键状态 == R::资源失败 ? S::资源失败 : S::结构不一致;
    const auto& 数据 = 视图.结构();
    const auto& 键 = 结构.节点组;
    const auto 身份 = 读取持久状态身份(数据, 键, 节点);
    if (身份 == R::状态不存在) return std::nullopt;
    if (身份 != R::已读取) return S::结构不一致;
    const auto [形成状态, 形成键] = 读取持久状态首次形成UTC键(视图);
    if (形成状态 == B::资源失败) return S::资源失败;
    if (形成状态 != B::已完成 && 形成状态 != B::节点不存在) return S::结构不一致;
    const auto 形状 = 读取持久状态形状(数据, 键, 形成键, 节点);
    if (会话->读取().get() != &视图) return S::入口拒绝;
    if (形状 == 持久状态形状::旧) return std::nullopt;
    if (形状 != 持久状态形状::新) return S::结构不一致;
    const auto F = 读取唯一节点字段(数据, 节点, 键[3]);
    const auto 形成 = 读取唯一I64字段(节点, 形成键, 数据);
    const auto 计数 = 读取唯一I64字段(节点, 键[7], 数据);
    const auto 时间字段 = 数据.查询字段(节点, 键[6]);
    const auto 时间 = 时间字段.size() == 1 ? 解码强时间(时间字段.front()) : std::nullopt;
    std::optional<新特征准确值> 值;
    if (!F || !数据.查询节点(*F) || !形成 || 形成->second < 0 || !计数 || 计数->second < 0
        || !时间 || 时间->语义 != 新状态时间语义::实例绝对UTC
        || !读取准确值字段(数据, 节点, 键[5], 值)) return S::结构不一致;
    if (!删除) return S::入口拒绝;
    const auto [场景状态, 场景] = 新_场景类::读取持久状态发生场景(视图, 节点);
    if (会话->读取().get() != &视图) return S::入口拒绝;
    if (场景状态 == 基础持久状态::资源失败) return S::资源失败;
    if (场景状态 != 基础持久状态::已读取 || !有效(场景) || 计数->second == 0)
        return S::结构不一致;
    return S::状态仍被引用;
}

新状态计数准备结果 新_状态类::准备引用计数参与(
    const std::vector<新引用计数变化>& 输入) noexcept {
    using S = 新状态操作状态;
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
        if (const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集)) {
            const auto 视图 = 会话->读取();
            if (!视图) return {S::结构不一致, {}};
            for (const auto& [节点, 增量] : 合并)
                if (const auto 拒绝 = 核验旧写状态形状(*视图, 节点, false)) return {*拒绝, {}};
            if (会话->读取() != 视图) return {S::入口拒绝, {}};
        }
        std::vector<稳定编码> 节点组;
        for (const auto& [n, d] : 合并) if (d != 0) 节点组.push_back(n);
        if (节点组.empty()) return {S::入口拒绝, {}};
        auto p = std::make_unique<新状态计数准备::实现>();
        p->owner = this;
        if (!有效(状态节点类型) || !有效(状态节点类型字段) || !有效(状态被引用次数字段))
            return {S::入口拒绝, {}};
        // 本轮一次L1读取；发布时由L1判断是否仍适用，封存/完成不再核同旧快照。
        const auto 批 = 全局基础数据集.查询节点组完整结构(节点组);
        if (批.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
        if (批.状态 == 基础结构操作状态::节点不存在) return {S::状态不存在, {}};
        if (批.状态 != 基础结构操作状态::已完成 || 批.节点组.size() != 节点组.size())
            return {S::结构不一致, {}};
        std::vector<稳定编码> 删除引用目标;
        for (const auto& item : 批.节点组) {
            if (!item.快照) return {S::状态不存在, {}};
            const auto& n = *item.快照;
            const 基础字段关系* 计数 = nullptr;
            const 基础字段关系* 类型 = nullptr;
            for (const auto& f : n.结构.字段组) {
                if (f.字段节点 == 状态被引用次数字段) {
                    if (计数) return {S::结构不一致, {}};
                    计数 = &f;
                }
                if (f.字段节点 == 状态节点类型字段) {
                    if (类型) return {S::结构不一致, {}};
                    类型 = &f;
                }
            }
            if (!类型 || 类型->内容 != 基础字段内容{状态节点类型} || !计数)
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
            if (新计数 == 0) {
                // 只删除状态自有字段和节点。组合中仍有外部引用时L1拒绝整个删除，保留原事实。
                const std::array 自有键{状态节点类型字段, 状态被描述存在字段,
                    状态来源实例特征字段, 状态特征类型字段, 状态固定准确值字段,
                    状态强时间字段, 状态被引用次数字段};
                for (const auto& f : n.结构.字段组) {
                    if (std::find(自有键.begin(), 自有键.end(), f.字段节点) == 自有键.end())
                        return {S::结构不一致, {}};
                    p->请求.删除字段关系组.push_back(f.编码);
                    if (const auto* ref = std::get_if<稳定编码>(&f.内容);
                        ref && std::find(节点组.begin(), 节点组.end(), *ref) == 节点组.end()
                        && std::find(删除引用目标.begin(), 删除引用目标.end(), *ref) == 删除引用目标.end())
                        删除引用目标.push_back(*ref);
                }
                p->请求.删除节点组.push_back(item.查询节点);
            } else p->请求.替换字段组.push_back({计数->编码, 基础值{新计数}});
        }
        // L1删除引用字段要求旧目标也在本片段联合宿主中。只补真实目标材料，不递归扩展或修改目标。
        if (!删除引用目标.empty()) {
            const auto targets = 全局基础数据集.查询节点组完整结构(删除引用目标);
            if (targets.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
            if (targets.状态 != 基础结构操作状态::已完成 || targets.节点组.size() != 删除引用目标.size())
                return {S::结构不一致, {}};
            for (const auto& target : targets.节点组) {
                if (!target.快照) return {S::结构不一致, {}};
                p->请求.预期联合节点组.push_back(*target.快照);
            }
        }
        return {S::已完成, 新状态计数准备{std::move(p)}};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (const std::length_error&) { return {S::资源失败, {}}; }
    catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"准备状态计数参与", L"引用计数构造发生未解释工程异常");
    }
}
基础封存追加片段 新_状态类::封存计数参与(新状态计数准备& 准备) const {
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
void 新_状态类::登记计数发表(
    新状态计数准备& 准备, const 基础片段发布回执& 回执) noexcept {
    if (!准备.实现_)
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"登记状态计数发表", L"计数准备缺失");
    auto& p = *准备.实现_;
    p.核对(this);
    if (!p.锁.owns_lock() || p.已结束 || p.回执 || !p.片段 || !回执.对应片段(*p.片段))
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"登记状态计数发表", L"回执不对应本次尚未完成的准备");
    p.回执 = 回执; // 无分配、无读回；先登记所有参与者，再完成。
}
void 新_状态类::完成计数参与(新状态计数准备& 准备) noexcept {
    if (!准备.实现_) return;
    auto& p = *准备.实现_;
    p.核对(this);
    if (p.已结束) return;
    if (!p.回执 || !p.锁.owns_lock())
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"完成状态计数参与", L"未发表准备不能完成");
    p.已结束 = true;
    p.释放锁();
}
void 新_状态类::取消计数参与(新状态计数准备& 准备) noexcept {
    if (!准备.实现_) return;
    auto& p = *准备.实现_;
    p.核对(this);
    if (p.已结束) return;
    if (p.回执)
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"取消状态计数参与", L"已发表计数不能取消或回滚");
    p.已结束 = true;
    p.释放锁();
}

新状态操作状态 新_状态类::增加引用(稳定编码 状态节点) noexcept {
    新事实追加保护增量 忽略;
    return 增加引用(状态节点, 忽略);
}

新状态操作状态 新_状态类::增加引用(
    稳定编码 状态节点, 新事实追加保护增量& 增量) noexcept {
    增量 = {};
    try {
        if (const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集)) {
            const auto 视图 = 会话->读取();
            if (!视图) return 新状态操作状态::结构不一致;
            if (const auto 拒绝 = 核验旧写状态形状(*视图, 状态节点, false)) return *拒绝;
        }
        std::lock_guard 锁(新状态互斥);
        核对状态计数写入无准备();
        const auto 引用字段 = 读取唯一I64字段(
            状态节点, 状态被引用次数字段);
        if (!引用字段 || 引用字段->second < 0) {
            return 节点仍存在(状态节点)
                ? 新状态操作状态::结构不一致
                : 新状态操作状态::状态不存在;
        }
        if (引用字段->second == (std::numeric_limits<std::int64_t>::max)()) {
            return 新状态操作状态::引用计数溢出;
        }
        const auto 新计数 = 引用字段->second + 1;
        const auto 修改前 = 全局基础数据集.查询字段关系(引用字段->first);
        if (!修改前) return 新状态操作状态::结构不一致;
        增量.字段变化组.reserve(1);
        if (!全局基础数据集.修改字段值(
            引用字段->first, 基础值{新计数})) {
            return 新状态操作状态::资源失败;
        }
        const auto 读回 = 获取状态(状态节点);
        if (读回 && 读回->被引用次数 == 新计数) {
            const auto 修改后 = 全局基础数据集.查询字段关系(引用字段->first);
            auto 预期 = *修改前;
            预期.内容 = 基础值{新计数};
            if (!修改后 || *修改后 != 预期) return 新状态操作状态::结构不一致;
            增量.字段变化组.push_back({*修改前, *修改后});
            return 新状态操作状态::已完成;
        }
        (void)全局基础数据集.修改字段值(
            引用字段->first, 基础值{引用字段->second});
        return 新状态操作状态::结构不一致;
    } catch (...) {
        return 新状态操作状态::资源失败;
    }
}

新状态操作状态 新_状态类::减少引用(稳定编码 状态节点) noexcept {
    try {
        if (const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集)) {
            const auto 视图 = 会话->读取();
            if (!视图) return 新状态操作状态::结构不一致;
            if (const auto 拒绝 = 核验旧写状态形状(*视图, 状态节点, false)) return *拒绝;
        }
        std::lock_guard 锁(新状态互斥);
        核对状态计数写入无准备();
        const auto 引用字段 = 读取唯一I64字段(
            状态节点, 状态被引用次数字段);
        if (!引用字段) {
            return 节点仍存在(状态节点)
                ? 新状态操作状态::结构不一致
                : 新状态操作状态::状态不存在;
        }
        if (引用字段->second <= 0) return 新状态操作状态::结构不一致;
        const auto 新计数 = 引用字段->second - 1;
        if (!全局基础数据集.修改字段值(
            引用字段->first, 基础值{新计数})) {
            return 新状态操作状态::资源失败;
        }
        const auto 读回 = 获取状态(状态节点);
        if (!读回 || 读回->被引用次数 != 新计数) {
            (void)全局基础数据集.修改字段值(
                引用字段->first, 基础值{引用字段->second});
            return 新状态操作状态::结构不一致;
        }
        if (新计数 != 0) return 新状态操作状态::已完成;

        const auto 删除结果 = 删除状态(状态节点);
        if (删除结果 == 新状态操作状态::已完成) return 删除结果;
        const auto 恢复字段 = 读取唯一I64字段(
            状态节点, 状态被引用次数字段);
        if (!恢复字段 || !全局基础数据集.修改字段值(
            恢复字段->first, 基础值{引用字段->second})) {
            return 新状态操作状态::结构不一致;
        }
        const auto 恢复读回 = 获取状态(状态节点);
        return 恢复读回 && 恢复读回->被引用次数 == 引用字段->second
            ? 删除结果
            : 新状态操作状态::结构不一致;
    } catch (...) {
        return 新状态操作状态::资源失败;
    }
}

新状态操作状态 新_状态类::撤销增加引用(稳定编码 状态节点) noexcept {
    try {
        if (const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集)) {
            const auto 视图 = 会话->读取();
            if (!视图) return 新状态操作状态::结构不一致;
            if (const auto 拒绝 = 核验旧写状态形状(*视图, 状态节点, false)) return *拒绝;
        }
        std::lock_guard 锁(新状态互斥);
        核对状态计数写入无准备();
        const auto 引用字段 = 读取唯一I64字段(
            状态节点, 状态被引用次数字段);
        if (!引用字段) {
            return 节点仍存在(状态节点)
                ? 新状态操作状态::结构不一致
                : 新状态操作状态::状态不存在;
        }
        if (引用字段->second <= 0) return 新状态操作状态::结构不一致;
        const auto 新计数 = 引用字段->second - 1;
        if (!全局基础数据集.修改字段值(
            引用字段->first, 基础值{新计数})) {
            return 新状态操作状态::资源失败;
        }
        const auto 读回 = 获取状态(状态节点);
        if (读回 && 读回->被引用次数 == 新计数) {
            return 新状态操作状态::已完成;
        }
        (void)全局基础数据集.修改字段值(
            引用字段->first, 基础值{引用字段->second});
        return 新状态操作状态::结构不一致;
    } catch (...) {
        return 新状态操作状态::资源失败;
    }
}

新状态操作状态 新_状态类::删除状态(稳定编码 状态节点) noexcept {
    try {
        if (const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集)) {
            const auto 视图 = 会话->读取();
            if (!视图) return 新状态操作状态::结构不一致;
            if (const auto 拒绝 = 核验旧写状态形状(*视图, 状态节点, true)) return *拒绝;
        }
        std::lock_guard 锁(新状态互斥);
        核对状态计数写入无准备();
        const auto 信息 = 获取状态(状态节点);
        if (!信息) {
            return 节点仍存在(状态节点)
                ? 新状态操作状态::结构不一致
                : 新状态操作状态::状态不存在;
        }
        if (信息->被引用次数 != 0) {
            return 新状态操作状态::状态仍被引用;
        }
        std::vector<稳定编码> 字段关系组;
        for (const auto 字段节点 : std::array{
            状态节点类型字段, 状态被描述存在字段,
            状态来源实例特征字段, 状态特征类型字段,
            状态固定准确值字段, 状态强时间字段,
            状态被引用次数字段}) {
            const auto 字段组 = 全局基础数据集.查询字段(状态节点, 字段节点);
            // R98：未知状态没有准确值字段，其余固定字段仍各恰一。
            if (字段节点 == 状态固定准确值字段 && 字段组.empty()) continue;
            if (字段组.size() != 1) return 新状态操作状态::结构不一致;
            字段关系组.push_back(字段组.front().编码);
        }
        for (const auto 字段关系 : 字段关系组) {
            if (!全局基础数据集.删除字段(字段关系)) {
                return 新状态操作状态::资源失败;
            }
        }
        if (全局基础数据集.删除节点(状态节点)) {
            return 新状态操作状态::已完成;
        }
        return 恢复状态字段(*信息)
            ? 新状态操作状态::状态仍被引用
            : 新状态操作状态::结构不一致;
    } catch (...) {
        return 新状态操作状态::资源失败;
    }
}

} // namespace 海中鱼巣
