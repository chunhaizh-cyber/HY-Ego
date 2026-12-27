#include "概念_动态类.h"
#include "结构键.绑定.h"
#include "关系概念类.h"
#include "../核心/日志系统.h"
#include "概念_存在类.h"
#include "新_方法类.h"
#include "../核心/容错检查.h"

#include <algorithm>
#include <array>
#include <mutex>
#include <set>
#include <limits>
#include <map>
#include <stdexcept>
#include <thread>

namespace 海中鱼巣 {

稳定编码 动态概念图根节点{};

namespace {

std::recursive_mutex 动态概念图互斥;

稳定编码 节点类型字段{};
稳定编码 名称关系字段{};
稳定编码 实例动态概念节点类型{};
稳定编码 聚合动态概念节点类型{};
稳定编码 对应动态字段{};
稳定编码 状态变化项字段{};
稳定编码 状态变化项节点类型{};
稳定编码 顺序字段{};
稳定编码 特征类型概念字段{};
稳定编码 前值域概念字段{};
稳定编码 后值域概念字段{};
稳定编码 相对时间字段{};
稳定编码 动态特征项字段{};
稳定编码 动态特征项节点类型{};
稳定编码 二次特征类型概念字段{};
稳定编码 动态特征准确结果字段{};
稳定编码 动态特征结果值域字段{};
稳定编码 前来源状态字段{};
稳定编码 后来源状态字段{};
// 动态根：专用“根”类别，登记在动态概念图根节点（CONCEPT-ROOT-CHAIN v0.2 §10.5）。
稳定编码 待完善动态类型{},待完善动态依据{},待完善动态词条{};
constexpr std::int64_t 待完善动态归属=0x4C510005;
稳定编码 动态根概念节点类型{};
稳定编码 动态语义根字段{};

稳定编码 定义类别字段{};
稳定编码 动作能力字段{}, 动作能力类别字段{}, 动作抽象方法字段{}, 动作主体概念字段{};
稳定编码 动作主体角色字段{}, 动作目标概念字段{}, 动作目标角色字段{};
稳定编码 动作目标类型字段{}, 动作规格形状字段{}, 动作规格引用字段{};
稳定编码 动作词条目标范围字段{};
稳定编码 变化主体范围字段{}, 实现配对字段{}, 本能声明字段{};

auto 动作字段组() noexcept {
    return std::array{&定义类别字段, &动作能力字段, &动作能力类别字段, &动作抽象方法字段,
        &动作主体概念字段, &动作主体角色字段, &动作目标概念字段,
        &动作目标角色字段, &动作目标类型字段, &动作规格形状字段, &动作规格引用字段, &动作词条目标范围字段,
        &变化主体范围字段, &实现配对字段, &本能声明字段};
}

bool 动作字段有效() noexcept {
    const auto 字段 = 动作字段组();
    return std::all_of(字段.begin(), 字段.end(),
        [](const auto* 编码) { return 有效(*编码)
            && 全局基础数据集.查询节点(*编码).has_value(); });
}

constexpr std::int64_t 组织归属关系角色 = 1;
constexpr std::int64_t 概念上下位关系角色 = 2;

bool 节点仍存在(稳定编码 节点) noexcept {
    return 有效(节点) && 全局基础数据集.查询节点(节点).has_value();
}

bool 结构已初始化() noexcept {
    return 有效(待完善动态类型) && 有效(待完善动态依据) && 有效(待完善动态词条)
        && 有效(动态概念图根节点)
        && 有效(名称关系字段)
        && 有效(节点类型字段)
        && 有效(实例动态概念节点类型)
        && 有效(聚合动态概念节点类型)
        && 有效(对应动态字段)
        && 有效(状态变化项字段)
        && 有效(状态变化项节点类型)
        && 有效(顺序字段)
        && 有效(特征类型概念字段)
        && 有效(前值域概念字段)
        && 有效(后值域概念字段)
        && 有效(相对时间字段)
        && 有效(动态特征项字段)
        && 有效(动态特征项节点类型)
        && 有效(二次特征类型概念字段)
        && 有效(动态特征准确结果字段)
        && 有效(动态特征结果值域字段)
        && 有效(前来源状态字段)
        && 有效(后来源状态字段)
        && 有效(动态根概念节点类型) && 有效(动态语义根字段)
        && 动作字段有效();
}

bool 结构仍存在() noexcept {
    return 结构已初始化()
        && 节点仍存在(待完善动态类型) && 节点仍存在(待完善动态依据) && 节点仍存在(待完善动态词条)
        && 节点仍存在(动态概念图根节点)
        && 节点仍存在(名称关系字段)
        && 节点仍存在(节点类型字段)
        && 节点仍存在(实例动态概念节点类型)
        && 节点仍存在(聚合动态概念节点类型)
        && 节点仍存在(对应动态字段)
        && 节点仍存在(状态变化项字段)
        && 节点仍存在(状态变化项节点类型)
        && 节点仍存在(顺序字段)
        && 节点仍存在(特征类型概念字段)
        && 节点仍存在(前值域概念字段)
        && 节点仍存在(后值域概念字段)
        && 节点仍存在(相对时间字段)
        && 节点仍存在(动态特征项字段)
        && 节点仍存在(动态特征项节点类型)
        && 节点仍存在(二次特征类型概念字段)
        && 节点仍存在(动态特征准确结果字段)
        && 节点仍存在(动态特征结果值域字段)
        && 节点仍存在(前来源状态字段)
        && 节点仍存在(后来源状态字段)
        && 节点仍存在(动态根概念节点类型) && 节点仍存在(动态语义根字段);
}

std::optional<稳定编码> 读取唯一节点字段(
    稳定编码 节点, 稳定编码 字段) {
    const auto 字段组 = 全局基础数据集.查询字段(节点, 字段);
    if (字段组.size() != 1) return std::nullopt;
    const auto* 目标 = std::get_if<稳定编码>(&字段组.front().内容);
    return 目标 && 节点仍存在(*目标)
        ? std::optional<稳定编码>{*目标} : std::nullopt;
}

std::optional<std::int64_t> 读取唯一I64字段(
    稳定编码 节点, 稳定编码 字段) {
    const auto 字段组 = 全局基础数据集.查询字段(节点, 字段);
    if (字段组.size() != 1) return std::nullopt;
    const auto* 值 = std::get_if<基础值>(&字段组.front().内容);
    if (!值) return std::nullopt;
    const auto* I64 = std::get_if<std::int64_t>(&值->材料);
    return I64 ? std::optional<std::int64_t>{*I64} : std::nullopt;
}

std::optional<std::optional<std::int64_t>> 读取可选I64字段(
    稳定编码 节点, 稳定编码 字段) {
    const auto 字段组 = 全局基础数据集.查询字段(节点, 字段);
    if (字段组.empty()) {
        return std::optional<std::optional<std::int64_t>>{
            std::in_place, std::nullopt};
    }
    if (字段组.size() != 1) return std::nullopt;
    const auto* 值 = std::get_if<基础值>(&字段组.front().内容);
    if (!值) return std::nullopt;
    const auto* I64 = std::get_if<std::int64_t>(&值->材料);
    if (!I64) return std::nullopt;
    return std::optional<std::optional<std::int64_t>>{
        std::in_place, std::optional<std::int64_t>{*I64}};
}

std::optional<std::optional<稳定编码>> 读取可选节点字段(
    稳定编码 节点, 稳定编码 字段) {
    const auto 字段组 = 全局基础数据集.查询字段(节点, 字段);
    if (字段组.empty()) return std::optional<std::optional<稳定编码>>{
        std::in_place, std::nullopt};
    if (字段组.size() != 1) return std::nullopt;
    const auto* 目标 = std::get_if<稳定编码>(&字段组.front().内容);
    if (!目标 || !节点仍存在(*目标)) return std::nullopt;
    return std::optional<std::optional<稳定编码>>{
        std::in_place, std::optional<稳定编码>{*目标}};
}

std::optional<动态概念种类> 读取概念种类(稳定编码 节点) {
    const auto 类型 = 读取唯一节点字段(节点, 节点类型字段);
    if (!类型) return std::nullopt;
    if (*类型 == 实例动态概念节点类型) return 动态概念种类::实例;
    if (*类型 == 聚合动态概念节点类型) return 动态概念种类::聚合;
    return std::nullopt;
}

std::vector<基础外部关系> 查询概念关系(
    稳定编码 节点, bool 查询上位) {
    std::vector<基础外部关系> 结果;
    const auto 关系组 = 查询上位
        ? 全局基础数据集.查询目标关系(节点, 基础外部关系类型::父子)
        : 全局基础数据集.查询源关系(节点, 基础外部关系类型::父子);
    for (const auto& 关系 : 关系组) {
        if (关系.角色或顺序 == 概念上下位关系角色) 结果.push_back(关系);
    }
    return 结果;
}

// 动态根只读唯一登记；根证明只核根本身，不展开下位（v0.2 §10.5）。
std::optional<稳定编码> 登记动态根() {
    const auto 根 = 读取唯一节点字段(动态概念图根节点, 动态语义根字段);
    if (!根 || 读取唯一节点字段(*根, 节点类型字段) != std::optional{动态根概念节点类型}) return std::nullopt;
    return 根;
}

// 新上位已覆盖来源时删除“动态根→来源”冗余直连边；失败保留多父。
void 删除被覆盖动态根边(稳定编码 来源) noexcept {
    try {
        const auto 根 = 登记动态根();
        if (!根) return;
        for (const auto& 关系 : 查询概念关系(来源, true))
            if (关系.源节点 == *根) { (void)全局基础数据集.删除关系(关系.编码); return; }
    } catch (...) {}
}

void 排序去重(std::vector<稳定编码>& 节点组) {
    std::sort(节点组.begin(), 节点组.end());
    节点组.erase(std::unique(节点组.begin(), 节点组.end()), 节点组.end());
}

std::optional<特征概念值域> 形成准确单值域(
    const 新状态信息& 状态) {
    if (const auto* I64 = (状态.固定准确值 ? std::get_if<std::int64_t>(&*状态.固定准确值) : nullptr)) {
        return 特征概念值域{
            std::vector<特征概念I64闭区间>{{*I64, *I64}}};
    }
    const auto* 节点 = (状态.固定准确值 ? std::get_if<稳定编码>(&*状态.固定准确值) : nullptr);
    return 节点 && 节点仍存在(*节点)
        ? std::optional<特征概念值域>{
            特征概念值域{std::vector<稳定编码>{*节点}}}
        : std::nullopt;
}

struct 状态值域取得结果 final {
    bool 可用于形成 = false;
    std::optional<稳定编码> 概念节点;
};

状态值域取得结果 取得准确值域概念(
    const 新状态信息& 状态,
    概念_特征类& 特征概念服务,
    const 新_特征值类& 特征值服务,
    概念_存在类* 范围服务,
    std::span<const 正式概念身份读取接口* const> 提供者组,const 特征存在成员读取接口* 实例读取) {
    // R98：未知没有可比较的准确值材料，不形成动态概念值域。
    if (!状态.固定准确值) return {};
    const auto 定位 = 特征概念服务.比较单特征概念(
        状态.特征类型概念节点, 状态.特征类型概念节点);
    if (定位.状态 != 特征概念规则状态::已完成
        || !定位.特征类型根) return {};
    const auto 根 = 特征概念服务.获取特征概念(*定位.特征类型根);
    if (!根) return {};
    if (根->材料类型==特征概念材料物理类型::存在节点引用) {
        // 保留引用身份。存在单值的范围是被引用实例的专属概念，不能按普通材料列表建域。
        const auto* E=std::get_if<稳定编码>(&*状态.固定准确值);
        if (!E || !实例读取 || 根->单位 || 根->比较规则!=特征概念比较规则::存在身份精确
            || !std::holds_alternative<特征概念存在引用值域>(根->值域)) return {};
        using S=特征概念规则状态;
        const auto ref=实例读取->读取存在集合成员身份(*E);
        if (ref.状态==S::资源失败) throw std::bad_alloc{};
        if (ref.状态!=S::已完成 || ref.存在节点!=*E || ref.引用存在根
            || !ref.当前概念引用 || ref.身份保护.empty()) return {};
        const 特征概念定义 one{根->材料类型,特征概念存在引用值域{*ref.当前概念引用},
            根->单位,根->比较规则,根->聚合规则};
        if (one.值域==根->值域) return {true,定位.特征类型根};
        const auto domain=特征概念服务.建立或取得特征概念强类型(one,特征值服务,*定位.特征类型根);
        if (domain.状态==S::资源失败) throw std::bad_alloc{};
        if (!domain.概念节点 || (domain.状态!=S::已完成 && domain.状态!=S::无变化)) return {};
        const auto check=实例读取->读取存在集合成员身份(*E);
        if (check.状态==S::资源失败) throw std::bad_alloc{};
        if (check.状态!=S::已完成 || check.存在节点!=*E || check.引用存在根
            || check.当前概念引用!=ref.当前概念引用) return {};
        return {true,domain.概念节点};
    }
    const auto* 引用域=std::get_if<特征概念信息引用值域>(&根->值域);
    if(根->材料类型==特征概念材料物理类型::信息节点引用
        && 根->比较规则==特征概念比较规则::信息引用身份精确
        && 引用域 && 引用域->语义==信息引用语义::概念定义) {
        const auto* C=std::get_if<稳定编码>(&*状态.固定准确值);
        if(!C || !有效(*C) || !范围服务)return {};
        for(;;) {
            const auto 单点=范围服务->建立或取得正式概念单点范围(*C,提供者组);
            if(单点.状态==正式结构操作状态::前提已变化){std::this_thread::yield();continue;}
            if((单点.状态!=正式结构操作状态::已建立 && 单点.状态!=正式结构操作状态::已复用)
                || !单点.信息)return {};
            const auto 域=特征概念服务.建立或取得概念引用子值域(*定位.特征类型根,单点.信息->节点);
            if(域.状态==特征概念规则状态::前提已变化){std::this_thread::yield();continue;}
            if(域.状态==特征概念规则状态::资源失败)throw std::bad_alloc{};
            if(域.状态!=特征概念规则状态::已完成 && 域.状态!=特征概念规则状态::无变化)
                return {};
            return {域.概念节点.has_value(), 域.概念节点};
        }
    }
    if (根->比较规则 == 特征概念比较规则::存在集合身份判等) {
        const auto* 材料 = (状态.固定准确值 ? std::get_if<稳定编码>(&*状态.固定准确值) : nullptr);
        if (!材料 || 特征概念服务.核验存在集合材料保护(
                *定位.特征类型根, *材料, 特征值服务) != 特征概念规则状态::已完成)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"取得准确值域概念",
                L"正式状态的存在集合材料保护核验未完成，禁止继续形成动态概念。");
    }
    auto 查找 = 特征概念服务.查找值对应的最具体概念(
        *定位.特征类型根, *状态.固定准确值, 根->单位, 特征值服务);
    while (查找.状态 == 特征概念查找状态::前提已变化) {
        std::this_thread::yield();
        查找 = 特征概念服务.查找值对应的最具体概念(
            *定位.特征类型根, *状态.固定准确值, 根->单位, 特征值服务);
    }
    if (查找.状态 != 特征概念查找状态::已找到 || !查找.概念节点) {
        try { (void)记录运行日志(L"动态概念", L"按值查找概念未找到",
            L"状态=" + std::to_wstring(状态.节点.值) + L"；类型根=" + std::to_wstring(定位.特征类型根->值)
            + L"；查找状态=" + std::to_wstring(static_cast<int>(查找.状态))
            + L"；候选数=" + std::to_wstring(查找.冲突候选.size())
            + [&]{
                std::wstring t;
                for (const auto c : 查找.冲突候选) {
                    t += L"；候选=" + std::to_wstring(c.值);
                    const auto 定义 = 特征概念服务.获取特征概念(c);
                    if (!定义) { t += L"(不可读)"; continue; }
                    t += L"(引用实例=" + std::to_wstring(定义->当前引用实例数量) + L"；名称数=" + std::to_wstring(定义->名称关系.size()) + L"；值域=";
                    if (const auto* 区间 = std::get_if<std::vector<特征概念I64闭区间>>(&定义->值域))
                        for (const auto& q : *区间) t += L"[" + std::to_wstring(q.下界) + L"," + std::to_wstring(q.上界) + L"]";
                    else t += L"非区间";
                    t += L")";
                }
                return t; }()); } catch (...) {}
        // 候选工具已确认有归类歧义。来源状态仍有准确值。
        return {查找.状态 == 特征概念查找状态::匹配冲突, {}};
    }
    const auto 单值域 = 形成准确单值域(状态);
    const auto 已有 = 特征概念服务.获取特征概念(*查找.概念节点);
    if (!单值域 || !已有) return {};
    if (已有->值域 == *单值域) return {true, 查找.概念节点};

    特征概念定义 定义;
    定义.材料类型 = 根->材料类型;
    定义.值域 = *单值域;
    定义.单位 = 根->单位;
    定义.比较规则 = 根->比较规则;
    定义.聚合规则 = 根->聚合规则;
    const auto 新概念 = 特征概念服务.建立或取得特征概念(
        定义, 特征值服务, *查找.概念节点);
    if (!有效(新概念)) return {};
    return {true, 新概念};
}

std::optional<std::vector<动态概念状态项>> 形成状态变化组(
    const std::vector<新状态信息>& 状态组,
    概念_特征类& 特征概念服务,
    const 新_特征值类& 特征值服务,
    概念_存在类* 范围服务,
    std::span<const 正式概念身份读取接口* const> 提供者组,const 特征存在成员读取接口* 实例读取) {
    if (状态组.size() < 2) return std::nullopt;
    std::vector<动态概念状态项> 结果;
    结果.reserve(状态组.size() - 1);
    for (std::size_t i = 1; i < 状态组.size(); ++i) {
        const auto& 前 = 状态组[i - 1];
        const auto& 后 = 状态组[i];
        if (前.被描述存在节点 != 后.被描述存在节点
            || 前.强时间.语义 != 新状态时间语义::实例绝对UTC
            || 后.强时间.语义 != 新状态时间语义::实例绝对UTC
            || 后.强时间.纳秒 <= 前.强时间.纳秒) {
            return std::nullopt;
        }
        const auto 前特征定位 = 特征概念服务.比较单特征概念(
            前.特征类型概念节点, 前.特征类型概念节点);
        const auto 后特征定位 = 特征概念服务.比较单特征概念(
            后.特征类型概念节点, 后.特征类型概念节点);
        const auto 前值域 = 取得准确值域概念(
            前, 特征概念服务, 特征值服务, 范围服务, 提供者组, 实例读取);
        const auto 后值域 = 取得准确值域概念(
            后, 特征概念服务, 特征值服务, 范围服务, 提供者组, 实例读取);
        if (前特征定位.状态 != 特征概念规则状态::已完成
            || 后特征定位.状态 != 特征概念规则状态::已完成
            || !前特征定位.特征类型根 || !后特征定位.特征类型根
            || *前特征定位.特征类型根 != *后特征定位.特征类型根
            || !前值域.可用于形成 || !后值域.可用于形成) {
            return std::nullopt;
        }
        结果.push_back({*前特征定位.特征类型根, 前值域.概念节点, 后值域.概念节点,
            后.强时间.纳秒 - 前.强时间.纳秒});
    }
    return 结果;
}

struct 已建状态项 final {
    稳定编码 节点;
    std::vector<稳定编码> 字段组;
    std::optional<稳定编码> 持有字段;
};

void 清理状态项组(std::vector<已建状态项>& 项组) noexcept {
    for (auto 位置 = 项组.rbegin(); 位置 != 项组.rend(); ++位置) {
        if (位置->持有字段) (void)全局基础数据集.删除字段(*位置->持有字段);
        for (auto 字段 = 位置->字段组.rbegin(); 字段 != 位置->字段组.rend(); ++字段) {
            (void)全局基础数据集.删除字段(*字段);
        }
        (void)全局基础数据集.删除节点(位置->节点);
    }
}

struct 已建动态特征项 final {
    稳定编码 节点;
    std::vector<稳定编码> 字段组;
    std::optional<稳定编码> 持有字段;
};

void 清理动态特征项组(std::vector<已建动态特征项>& 项组) noexcept {
    for (auto 位置 = 项组.rbegin(); 位置 != 项组.rend(); ++位置) {
        if (位置->持有字段) {
            (void)全局基础数据集.删除字段(*位置->持有字段);
        }
        for (auto 字段 = 位置->字段组.rbegin();
            字段 != 位置->字段组.rend(); ++字段) {
            (void)全局基础数据集.删除字段(*字段);
        }
        (void)全局基础数据集.删除节点(位置->节点);
    }
}

bool 动态特征组有效(
    const std::vector<动态概念特征项>& 特征组,
    const 概念_二次特征类& 二次特征概念服务,
    bool 允许省略准确结果 = false) {
    if (特征组.empty()) return false;
    std::set<std::pair<std::int64_t, std::uint64_t>> 唯一项;
    for (const auto& 项 : 特征组) {
        if (项.状态间位置 < 0
            || !有效(项.二次特征类型概念节点)
            || !有效(项.结果值域概念节点)
            || (!项.准确结果 && !允许省略准确结果)
            || 项.前来源状态节点.has_value()
                != 项.后来源状态节点.has_value()
            || (!项.准确结果 && 项.前来源状态节点)
            || (项.前来源状态节点
                && (!节点仍存在(*项.前来源状态节点)
                    || !节点仍存在(*项.后来源状态节点)))
            || !唯一项.insert({项.状态间位置,
                项.二次特征类型概念节点.值}).second) {
            return false;
        }
        const auto 类型 = 二次特征概念服务.获取二次特征概念(
            项.二次特征类型概念节点);
        const auto 值域 = 二次特征概念服务.获取二次特征概念(
            项.结果值域概念节点);
        if (!类型
            || 类型->二次特征类型根节点 != 项.二次特征类型概念节点
            || !值域
            || 值域->二次特征类型根节点 != 项.二次特征类型概念节点) {
            return false;
        }
        if (项.准确结果) {
            const auto* I64值域 = std::get_if<std::vector<特征概念I64闭区间>>(
                &值域->输出特征概念.值域);
            if (!I64值域 || std::none_of(I64值域->begin(), I64值域->end(),
                    [&](const auto& 区间) {
                        return 区间.下界 <= *项.准确结果
                            && *项.准确结果 <= 区间.上界;
                    })) {
                return false;
            }
        }
    }
    return true;
}

std::optional<std::vector<已建动态特征项>> 建立动态特征项组(
    const std::vector<动态概念特征项>& 特征组) {
    std::vector<已建动态特征项> 结果;
    结果.reserve(特征组.size());
    for (const auto& 项 : 特征组) {
        已建动态特征项 已建;
        已建.节点 = 全局基础数据集.新建节点();
        if (!有效(已建.节点)) {
            清理动态特征项组(结果);
            return std::nullopt;
        }
        auto 记录 = [&](稳定编码 字段) {
            if (!有效(字段)) return false;
            已建.字段组.push_back(字段);
            return true;
        };
        bool 完整 =
            记录(全局基础数据集.添加字段节点(
                已建.节点, 节点类型字段, 动态特征项节点类型))
            && 记录(全局基础数据集.添加字段值(
                已建.节点, 顺序字段, 基础值{项.状态间位置}))
            && 记录(全局基础数据集.添加字段节点(
                已建.节点, 二次特征类型概念字段,
                项.二次特征类型概念节点));
        if (完整 && 项.准确结果) {
            完整 = 记录(全局基础数据集.添加字段值(
                已建.节点, 动态特征准确结果字段,
                基础值{*项.准确结果}));
        }
        完整 = 完整
            && 记录(全局基础数据集.添加字段节点(
                已建.节点, 动态特征结果值域字段,
                项.结果值域概念节点));
        if (完整 && 项.前来源状态节点) {
            完整 = 记录(全局基础数据集.添加字段节点(
                    已建.节点, 前来源状态字段,
                    *项.前来源状态节点))
                && 记录(全局基础数据集.添加字段节点(
                    已建.节点, 后来源状态字段,
                    *项.后来源状态节点));
        }
        结果.push_back(std::move(已建));
        if (!完整) {
            清理动态特征项组(结果);
            return std::nullopt;
        }
    }
    return 结果;
}

std::optional<std::vector<动态概念特征项>> 读取动态特征组(
    稳定编码 概念节点,
    const 概念_二次特征类& 二次特征概念服务) {
    std::vector<动态概念特征项> 结果;
    for (const auto& 持有 : 全局基础数据集.查询字段(
        概念节点, 动态特征项字段)) {
        const auto* 项节点 = std::get_if<稳定编码>(&持有.内容);
        if (!项节点 || !节点仍存在(*项节点)) return std::nullopt;
        const auto 类型 = 读取唯一节点字段(*项节点, 节点类型字段);
        const auto 位置 = 读取唯一I64字段(*项节点, 顺序字段);
        const auto 二次类型 = 读取唯一节点字段(
            *项节点, 二次特征类型概念字段);
        const auto 准确结果 = 读取可选I64字段(
            *项节点, 动态特征准确结果字段);
        const auto 结果值域 = 读取唯一节点字段(
            *项节点, 动态特征结果值域字段);
        const auto 前来源 = 读取可选节点字段(*项节点, 前来源状态字段);
        const auto 后来源 = 读取可选节点字段(*项节点, 后来源状态字段);
        if (!类型 || *类型 != 动态特征项节点类型
            || !位置 || !二次类型 || !准确结果 || !结果值域
            || !前来源 || !后来源) {
            return std::nullopt;
        }
        结果.push_back({*位置, *二次类型, *准确结果, *结果值域,
            *前来源, *后来源});
    }
    std::sort(结果.begin(), 结果.end(), [](const auto& 左, const auto& 右) {
        if (左.状态间位置 != 右.状态间位置) {
            return 左.状态间位置 < 右.状态间位置;
        }
        return 左.二次特征类型概念节点.值
            < 右.二次特征类型概念节点.值;
    });
    if (!结果.empty()
        && !动态特征组有效(结果, 二次特征概念服务, true)) {
        return std::nullopt;
    }
    return 结果;
}

std::optional<std::vector<已建状态项>> 建立状态项组(
    const std::vector<动态概念状态项>& 状态变化组) {
    std::vector<已建状态项> 结果;
    for (std::size_t i = 0; i < 状态变化组.size(); ++i) {
        const auto& 项 = 状态变化组[i];
        已建状态项 已建;
        已建.节点 = 全局基础数据集.新建节点();
        if (!有效(已建.节点)) {
            清理状态项组(结果);
            return std::nullopt;
        }
        auto 记录 = [&](稳定编码 字段) {
            if (!有效(字段)) return false;
            已建.字段组.push_back(字段);
            return true;
        };
        bool 完整 =
            记录(全局基础数据集.添加字段节点(
                已建.节点, 节点类型字段, 状态变化项节点类型))
            && 记录(全局基础数据集.添加字段值(
                已建.节点, 顺序字段, 基础值{static_cast<std::int64_t>(i)}))
            && 记录(全局基础数据集.添加字段节点(
                已建.节点, 特征类型概念字段, 项.特征类型概念节点));
        if (完整 && 项.前值域概念节点) {
            完整 = 记录(全局基础数据集.添加字段节点(
                已建.节点, 前值域概念字段, *项.前值域概念节点));
        }
        if (完整 && 项.后值域概念节点) {
            完整 = 记录(全局基础数据集.添加字段节点(
                已建.节点, 后值域概念字段, *项.后值域概念节点));
        }
        if (完整 && 项.相对纳秒) {
            完整 = 记录(全局基础数据集.添加字段值(
                已建.节点, 相对时间字段, 基础值{*项.相对纳秒}));
        }
        结果.push_back(std::move(已建));
        if (!完整) {
            清理状态项组(结果);
            return std::nullopt;
        }
    }
    return 结果;
}

std::optional<std::vector<动态概念状态项>> 读取状态变化组(
    稳定编码 概念节点,
    概念_特征类& 特征概念服务) {
    std::vector<std::pair<std::int64_t, 动态概念状态项>> 排序项;
    for (const auto& 持有 : 全局基础数据集.查询字段(
        概念节点, 状态变化项字段)) {
        const auto* 项节点 = std::get_if<稳定编码>(&持有.内容);
        if (!项节点 || !节点仍存在(*项节点)) return std::nullopt;
        const auto 类型 = 读取唯一节点字段(*项节点, 节点类型字段);
        const auto 顺序 = 读取唯一I64字段(*项节点, 顺序字段);
        const auto 特征类型 = 读取唯一节点字段(*项节点, 特征类型概念字段);
        const auto 前值域 = 读取可选节点字段(*项节点, 前值域概念字段);
        const auto 后值域 = 读取可选节点字段(*项节点, 后值域概念字段);
        const auto 时间 = 读取可选I64字段(*项节点, 相对时间字段);
        if (!类型 || *类型 != 状态变化项节点类型 || !顺序 || *顺序 < 0
            || !特征类型 || !前值域 || !后值域 || !时间
            || (时间->has_value() && **时间 <= 0)
            || !特征概念服务.是特征概念节点(*特征类型)
            || (*前值域 && !特征概念服务.是特征概念节点(**前值域))
            || (*后值域 && !特征概念服务.是特征概念节点(**后值域))) {
            return std::nullopt;
        }
        排序项.push_back({*顺序,
            {*特征类型, *前值域, *后值域, *时间}});
    }
    std::sort(排序项.begin(), 排序项.end(), [](const auto& 左, const auto& 右) {
        return 左.first < 右.first;
    });
    std::vector<动态概念状态项> 结果;
    结果.reserve(排序项.size());
    for (std::size_t i = 0; i < 排序项.size(); ++i) {
        if (排序项[i].first != static_cast<std::int64_t>(i)) return std::nullopt;
        结果.push_back(排序项[i].second);
    }
    return 结果;
}

std::optional<稳定编码> 共同上位特征概念(
    稳定编码 左,
    稳定编码 右,
    概念_特征类& 特征概念服务) {
    const auto 比较 = 特征概念服务.比较单特征概念(左, 右);
    if (比较.状态 != 特征概念规则状态::已完成 || !比较.关系) {
        return std::nullopt;
    }
    switch (*比较.关系) {
    case 单特征概念关系::同一:
    case 单特征概念关系::左为上位:
        return 左;
    case 单特征概念关系::右为上位:
        return 右;
    case 单特征概念关系::具有共同上位:
        return 比较.最近共同上位;
    case 单特征概念关系::无可比关系:
        return std::nullopt;
    }
    return std::nullopt;
}

bool 状态变化可由上位包含(
    const std::vector<动态概念状态项>& 上位,
    const std::vector<动态概念状态项>& 下位,
    概念_特征类& 特征概念服务) {
    if (上位.size() != 下位.size()) return false;
    for (std::size_t i = 0; i < 上位.size(); ++i) {
        if (上位[i].特征类型概念节点 != 下位[i].特征类型概念节点
            || (上位[i].相对纳秒
                && 上位[i].相对纳秒 != 下位[i].相对纳秒)) return false;
        for (const auto 对 : {
            std::pair{上位[i].前值域概念节点, 下位[i].前值域概念节点},
            std::pair{上位[i].后值域概念节点, 下位[i].后值域概念节点}}) {
            if (!对.first) continue;
            if (!对.second) return false;
            const auto 比较 = 特征概念服务.比较单特征概念(*对.first, *对.second);
            if (比较.状态 != 特征概念规则状态::已完成 || !比较.关系
                || (*比较.关系 != 单特征概念关系::同一
                    && *比较.关系 != 单特征概念关系::左为上位)) return false;
        }
    }
    return true;
}

bool 动态特征可由上位包含(
    const std::vector<动态概念特征项>& 上位,
    const std::vector<动态概念特征项>& 下位,
    概念_特征类& 特征概念服务) {
    if (上位.size() != 下位.size()) return false;
    for (std::size_t i = 0; i < 上位.size(); ++i) {
        if (上位[i].状态间位置 != 下位[i].状态间位置
            || 上位[i].二次特征类型概念节点
                != 下位[i].二次特征类型概念节点) {
            return false;
        }
        const auto 上位值域 = 特征概念服务.获取特征概念(
            上位[i].结果值域概念节点);
        const auto 下位值域 = 特征概念服务.获取特征概念(
            下位[i].结果值域概念节点);
        if (!上位值域 || !下位值域
            || 上位值域->材料类型 != 下位值域->材料类型) {
            return false;
        }
        const auto 上位比较域 = 上位[i].准确结果
            ? 特征概念值域{std::vector<特征概念I64闭区间>{
                {*上位[i].准确结果, *上位[i].准确结果}}}
            : 上位值域->值域;
        const auto 下位比较域 = 下位[i].准确结果
            ? 特征概念值域{std::vector<特征概念I64闭区间>{
                {*下位[i].准确结果, *下位[i].准确结果}}}
            : 下位值域->值域;
        const auto 比较 = 特征概念服务.比较值域(
            上位值域->材料类型, 上位比较域, 下位比较域);
        if (比较.状态 != 特征概念规则状态::已完成 || !比较.关系
            || (*比较.关系 != 特征概念值域关系::相等
                && *比较.关系 != 特征概念值域关系::左包含右)) {
            return false;
        }
    }
    return true;
}

std::optional<std::vector<动态概念特征项>> 聚合动态特征组(
    const std::vector<std::vector<动态概念特征项>>& 来源特征组,
    概念_二次特征类& 二次特征概念服务) {
    if (来源特征组.size() < 2 || 来源特征组.front().empty()) {
        return std::nullopt;
    }
    const auto 数量 = 来源特征组.front().size();
    for (const auto& 特征组 : 来源特征组) {
        if (特征组.size() != 数量) return std::nullopt;
    }

    std::vector<动态概念特征项> 结果;
    结果.reserve(数量);
    for (std::size_t 位置 = 0; 位置 < 数量; ++位置) {
        const auto 状态间位置 = 来源特征组.front()[位置].状态间位置;
        const auto 类型根 =
            来源特征组.front()[位置].二次特征类型概念节点;
        const auto 类型 = 二次特征概念服务.获取二次特征概念(类型根);
        if (!类型 || 类型->二次特征类型根节点 != 类型根) return std::nullopt;
        if (类型->算法 == 二次特征算法::服务任务集合判等) {
            bool 有不同 = false;
            bool 有相同 = false;
            const auto 收集值 = [&](std::int64_t 值) {
                if (值 == 0) 有不同 = true;
                else if (值 == 10000) 有相同 = true;
                else return false;
                return true;
            };
            for (const auto& 特征组 : 来源特征组) {
                const auto& 项 = 特征组[位置];
                if (项.状态间位置 != 状态间位置
                    || 项.二次特征类型概念节点 != 类型根) return std::nullopt;
                if (项.准确结果) {
                    if (!收集值(*项.准确结果)) return std::nullopt;
                    continue;
                }
                const auto 域 = 二次特征概念服务.获取二次特征概念(项.结果值域概念节点);
                if (!域 || 域->二次特征类型根节点 != 类型根) return std::nullopt;
                const auto* 区间组 = std::get_if<std::vector<特征概念I64闭区间>>(
                    &域->输出特征概念.值域);
                if (!区间组 || 区间组->empty()) return std::nullopt;
                for (const auto& 区间 : *区间组) {
                    if (区间.下界 != 区间.上界 || !收集值(区间.下界)) return std::nullopt;
                }
            }
            std::vector<特征概念I64闭区间> 离散域;
            if (有不同) 离散域.push_back({0, 0});
            if (有相同) 离散域.push_back({10000, 10000});
            const auto 已确保 = 二次特征概念服务.建立或取得结果值域概念(
                类型根, 特征概念值域{离散域});
            if ((已确保.状态 != 二次特征概念操作状态::已建立
                    && 已确保.状态 != 二次特征概念操作状态::已复用)
                || !已确保.概念节点) return std::nullopt;
            结果.push_back({状态间位置, 类型根, std::nullopt,
                *已确保.概念节点, std::nullopt, std::nullopt});
            continue;
        }
        std::optional<std::int64_t> 最小值;
        std::optional<std::int64_t> 最大值;
        for (const auto& 特征组 : 来源特征组) {
            const auto& 项 = 特征组[位置];
            if (项.状态间位置 != 状态间位置
                || 项.二次特征类型概念节点 != 类型根) {
                return std::nullopt;
            }
            if (项.准确结果) {
                最小值 = 最小值
                    ? std::min(*最小值, *项.准确结果) : *项.准确结果;
                最大值 = 最大值
                    ? std::max(*最大值, *项.准确结果) : *项.准确结果;
                continue;
            }
            const auto 值域 = 二次特征概念服务.获取二次特征概念(
                项.结果值域概念节点);
            if (!值域 || 值域->二次特征类型根节点 != 类型根
                || 值域->输出特征概念.材料类型
                    != 特征概念材料物理类型::I64标量) {
                return std::nullopt;
            }
            const auto* 区间组 = std::get_if<std::vector<特征概念I64闭区间>>(
                &值域->输出特征概念.值域);
            if (!区间组 || 区间组->empty()) return std::nullopt;
            for (const auto& 区间 : *区间组) {
                最小值 = 最小值 ? std::min(*最小值, 区间.下界) : 区间.下界;
                最大值 = 最大值 ? std::max(*最大值, 区间.上界) : 区间.上界;
            }
        }
        if (!最小值 || !最大值) return std::nullopt;
        const auto 已确保 = 二次特征概念服务.建立或取得结果值域概念(
            类型根,
            特征概念值域{std::vector<特征概念I64闭区间>{
                {*最小值, *最大值}}});
        if ((已确保.状态 != 二次特征概念操作状态::已建立
                && 已确保.状态 != 二次特征概念操作状态::已复用)
            || !已确保.概念节点) {
            return std::nullopt;
        }
        结果.push_back({状态间位置, 类型根, std::nullopt,
            *已确保.概念节点, std::nullopt, std::nullopt});
    }
    return 结果;
}

bool 向下可达(稳定编码 起点, 稳定编码 目标) {
    std::vector<稳定编码> 待访问{起点};
    std::set<std::uint64_t> 已访问;
    while (!待访问.empty()) {
        const auto 当前 = 待访问.back();
        待访问.pop_back();
        if (当前 == 目标) return true;
        if (!已访问.insert(当前.值).second) continue;
        for (const auto& 关系 : 查询概念关系(当前, false)) {
            待访问.push_back(关系.目标节点);
        }
    }
    return false;
}

} // namespace

概念_动态类::概念_动态类(
    概念_特征类& 特征概念服务,
    const 新_特征值类& 特征值服务,
    概念_二次特征类& 二次特征概念服务,
    概念_存在类* 动作存在概念读取) noexcept
    : 特征概念服务_(特征概念服务),
      特征值服务_(特征值服务),
      动作存在概念读取_(动作存在概念读取),
      二次特征概念服务_(二次特征概念服务) {}

bool 概念_动态类::初始化() noexcept {
    try {
        std::lock_guard 锁(动态概念图互斥);
        if (!二次特征概念服务_.初始化()) return false;
        constexpr std::array<结构键内部::键定义, 40> 定义{{
            {"HY-Ego/7190/定义类别字段/v1", &定义类别字段},
            {"HY-Ego/7190/动作能力字段/v1", &动作能力字段},
            {"HY-Ego/7190/动作能力类别字段/v1", &动作能力类别字段},
            {"HY-Ego/7190/动作抽象方法字段/v1", &动作抽象方法字段},
            {"HY-Ego/7190/动作主体概念字段/v1", &动作主体概念字段},
            {"HY-Ego/7190/动作主体角色字段/v1", &动作主体角色字段},
            {"HY-Ego/7190/动作目标概念字段/v1", &动作目标概念字段},
            {"HY-Ego/7190/动作目标角色字段/v1", &动作目标角色字段},
            {"HY-Ego/7190/动作目标类型字段/v1", &动作目标类型字段},
            {"HY-Ego/7190/动作规格形状字段/v1", &动作规格形状字段},
            {"HY-Ego/7190/动作规格引用字段/v1", &动作规格引用字段},
            {"HY-Ego/7190/动作词条目标范围字段/v1", &动作词条目标范围字段},
            {"HY-Ego/7190/变化主体范围字段/v1", &变化主体范围字段},
            {"HY-Ego/7190/实现配对字段/v1", &实现配对字段},
            {"HY-Ego/7190/本能声明字段/v1", &本能声明字段},
            {"HY-Ego/7190/动态概念图根节点/v1", &动态概念图根节点, true},
            {"HY-Ego/7190/名称关系字段/v1", &名称关系字段},
            {"HY-Ego/7190/节点类型字段/v1", &节点类型字段},
            {"HY-Ego/7190/实例动态概念节点类型/v1", &实例动态概念节点类型},
            {"HY-Ego/7190/聚合动态概念节点类型/v1", &聚合动态概念节点类型},
            {"HY-Ego/7190/对应动态字段/v1", &对应动态字段},
            {"HY-Ego/7190/状态变化项字段/v1", &状态变化项字段},
            {"HY-Ego/7190/状态变化项节点类型/v1", &状态变化项节点类型},
            {"HY-Ego/7190/顺序字段/v1", &顺序字段},
            {"HY-Ego/7190/特征类型概念字段/v1", &特征类型概念字段},
            {"HY-Ego/7190/前值域概念字段/v1", &前值域概念字段},
            {"HY-Ego/7190/后值域概念字段/v1", &后值域概念字段},
            {"HY-Ego/7190/相对时间字段/v1", &相对时间字段},
            {"HY-Ego/7190/动态特征项字段/v1", &动态特征项字段},
            {"HY-Ego/7190/动态特征项节点类型/v1", &动态特征项节点类型},
            {"HY-Ego/7190/二次特征类型概念字段/v1", &二次特征类型概念字段},
            {"HY-Ego/7190/动态特征准确结果字段/v1", &动态特征准确结果字段},
            {"HY-Ego/7190/动态特征结果值域字段/v1", &动态特征结果值域字段},
            {"HY-Ego/7190/前来源状态字段/v1", &前来源状态字段},
            {"HY-Ego/7190/后来源状态字段/v1", &后来源状态字段},
            {"HY-Ego/7190/待完善动态类型/v1", &待完善动态类型},
            {"HY-Ego/7190/待完善动态依据/v1", &待完善动态依据},
            {"HY-Ego/7190/待完善动态词条/v1", &待完善动态词条},
            {"HY-Ego/7190/动态根概念节点类型/v1", &动态根概念节点类型},
            {"HY-Ego/7190/动态语义根字段/v1", &动态语义根字段},
        }};
        if (!结构已初始化() && !结构键内部::绑定字段键(全局基础数据集, 定义)) return false;
        if (!结构仍存在()) return false;
        // 动态根先天建立，早于任何动态概念；专用根类别，不参与聚合与匹配（v0.2 §10.5）。
        const auto 登记组 = 全局基础数据集.查询字段(动态概念图根节点, 动态语义根字段);
        if (登记组.size() > 1) return false;
        if (登记组.size() == 1) return 登记动态根().has_value();
        基础节点组追加请求 请求;
        请求.新节点组.push_back({{{节点类型字段, 基础组内字段内容{动态根概念节点类型}}}});
        请求.追加外部关系组.push_back({动态概念图根节点, 基础组内节点引用{0},
            基础外部关系类型::父子, 组织归属关系角色});
        请求.追加字段组.push_back({动态概念图根节点, 动态语义根字段,
            基础组内字段内容{基础组内节点引用{0}}});
        // 追加字段与外部关系的既有宿主须带联合快照；新节点字段引用的既有类型节点列入只读节点组（基础数据集封存请求规则）。
        {
            const auto 宿主 = 全局基础数据集.查询节点组完整结构({动态概念图根节点});
            if (宿主.状态 != 基础结构操作状态::已完成 || 宿主.节点组.size() != 1 || !宿主.节点组[0].快照) return false;
            请求.预期联合节点组.push_back(*宿主.节点组[0].快照);
            请求.只读预期.节点组.push_back({动态根概念节点类型});
        }
        const auto 发布 = 全局基础数据集.原子追加节点组(请求);
        if (发布.状态 != 基础节点组追加状态::已完成 || 发布.新节点组.size() != 1) return false;
        const auto 根 = 登记动态根();
        return 根 && *根 == 发布.新节点组.front();
    } catch (...) {
        return false;
    }
}

namespace {

bool 动作对象类别合法(动作参数对象类别 类别) noexcept {
    switch (类别) {
    case 动作参数对象类别::普通世界:
    case 动作参数对象类别::任务虚拟存在:
    case 动作参数对象类别::服务要求来源人类:
    case 动作参数对象类别::服务要求目标存在:
    case 动作参数对象类别::服务要求目标特征类型:
    case 动作参数对象类别::服务要求目标定义:
    case 动作参数对象类别::服务要求确认:
    case 动作参数对象类别::方法虚拟存在:
    case 动作参数对象类别::词条:
    case 动作参数对象类别::语言材料范围: return true;
    }
    return false;
}
// 任务或方法虚拟存在：作用对象由参数角色给出，不带现实存在概念（METHOD-LEARN-STATE 7190）。
bool 虚拟对象类别(动作参数对象类别 类别) noexcept {
    return 类别 == 动作参数对象类别::任务虚拟存在 || 类别 == 动作参数对象类别::方法虚拟存在;
}

struct 动作类别前提变化 final {};
enum class 动作定义读取方式 { 完整保护, 普通语义 };

正式结构概念保护结果 读取动作词条范围(const 概念_存在类& 存在) {
    auto r=存在.读取词条身份范围概念保护();
    if(r.状态==正式结构操作状态::前提已变化)throw 动作类别前提变化{};
    if(r.状态!=正式结构操作状态::已读取||!r.信息||r.完整保护组.empty())
        throw std::runtime_error("word action range unavailable");
    return r;
}
bool 动作含词条(const 动作概念定义& 定义) {
    return 定义.作用目标.对象类别==动作参数对象类别::词条
        ||std::any_of(定义.参数规格组.begin(),定义.参数规格组.end(),[](const auto& p){
            return p.有序规格&&p.有序规格->信息类型==新方法参数信息类型::词条;
        });
}


// 仅供普通语义读取（获取动态概念）：获取只取值、不判定是否变化，范围owner报告并发变化时不再核对。
void 核对有序存在范围语义(稳定编码 范围, const 概念_存在类& 存在) {
    const auto 普通 = 存在.读取存在范围语义保护(范围);
    if (普通.状态 == 正式概念读取状态::前提已变化) throw 动作类别前提变化{};
    if (普通.状态 == 正式概念读取状态::已读取 && 普通.信息) return;
    if (普通.状态 != 正式概念读取状态::非本提供者概念)
        throw std::runtime_error("ordered existence semantic range owner read failed");
    // 正式信息结构仍由其owner解释，不在动作类猜测schema或退化成节点存在判断。
    const auto 信息 = 存在.读取正式结构概念(范围);
    if (信息.状态 == 正式结构操作状态::前提已变化) throw 动作类别前提变化{};
    if (信息.状态 != 正式结构操作状态::已读取 || !信息.信息
        || !std::holds_alternative<信息结构概念定义>(信息.信息->定义))
        throw std::runtime_error("ordered semantic information range is not a formal information structure");
}

std::vector<基础联合节点快照> 读取有序存在范围保护(稳定编码 范围,const 概念_存在类& 存在) {
    const auto 普通=存在.读取普通存在概念定义保护(范围);
    if(普通.状态==正式概念读取状态::前提已变化)throw 动作类别前提变化{};
    if(普通.状态==正式概念读取状态::已读取&&普通.信息&&!普通.完整保护组.empty())return 普通.完整保护组;
    if(普通.状态!=正式概念读取状态::非本提供者概念)
        throw std::runtime_error("ordered existence range owner read failed");
    const auto 信息=存在.读取正式结构概念保护(范围);
    if(信息.状态==正式结构操作状态::前提已变化)throw 动作类别前提变化{};
    if(信息.状态!=正式结构操作状态::已读取||!信息.信息||信息.完整保护组.empty()
        ||!std::holds_alternative<信息结构概念定义>(信息.信息->定义))
        throw std::runtime_error("ordered information range is not a formal information structure");
    return 信息.完整保护组;
}
void 核验信息关系动作规格(const 动作概念定义& 定义) {
    if (!定义.信息关系规格) return;
    const auto& 规格 = *定义.信息关系规格;
    std::vector<std::int64_t> 预期角色, 预期结果;
    switch (规格.操作) {
    case 新信息关系治理操作::自我采用正式请求:
        预期角色 = {1,2,3,4,5,6,8,9};
        预期结果 = {1,2,3,4,9,5,6,8};
        break;
    case 新信息关系治理操作::管理关联唯一任务:
        预期角色 = {1,2,3,4,5,6,7,8,9};
        预期结果 = {6,7};
        break;
    default: throw std::runtime_error("invalid information relation action operation");
    }
    if (定义.能力类别 != 动作能力定义类别::内部治理能力 || 定义.抽象方法节点
        || 定义.目标特征类型概念节点 || !定义.参数规格组.empty()
        || 定义.执行主体.对象类别 != 动作参数对象类别::普通世界
        || 定义.作用目标.对象类别 != 动作参数对象类别::普通世界
        || !定义.执行主体.存在概念节点
        || 定义.执行主体.存在概念节点 != 定义.作用目标.存在概念节点
        || 定义.执行主体.参数角色节点 || 定义.作用目标.参数角色节点
        || !节点仍存在(规格.结果关系概念)
        || 规格.角色范围组.size() != 预期角色.size() || 规格.结果角色组 != 预期结果)
        throw std::runtime_error("invalid information relation action shape");
    // 这里只核定义范围及其存活；尚待实际动作引入的Ds/T不是调用前实例。
    for (std::size_t i = 0; i < 预期角色.size(); ++i)
        if (规格.角色范围组[i].first != 预期角色[i]
            || !节点仍存在(规格.角色范围组[i].second))
            throw std::runtime_error("invalid information relation action role range");
}

// 7190：取材操作由声明指定正式关系，位置由该关系定义确定。无关联 M 也可核同。
// 普通动作按独立操作依据、角色和参数核同。只有调用投影时，能力依据仍是原 M。
bool 动作同义(const 动作概念定义& a, const 动作概念定义& b) {
    if (a.能力类别 != b.能力类别) return false;
    if (a.能力类别 == 动作能力定义类别::内部治理能力) return a == b;
    if (a.能力类别 == 动作能力定义类别::关系取材) {
        if (a.抽象方法节点 || b.抽象方法节点) return false;
    } else if (a.能力类别 != 动作能力定义类别::方法能力) return false;
    return 有效(a.能力定义节点) && a.能力定义节点 == b.能力定义节点
        && a.执行主体 == b.执行主体 && a.作用目标 == b.作用目标
        && a.目标特征类型概念节点 == b.目标特征类型概念节点
        && a.参数规格组 == b.参数规格组 && !a.信息关系规格 && !b.信息关系规格;
}

void 合并动作类别保护(std::vector<基础联合节点快照>&,const std::vector<基础联合节点快照>&);
std::optional<特征取值位置> 读取操作位置(稳定编码 R, std::vector<基础联合节点快照>& proof) {
    const auto r = 关系概念类{}.读取关系定义(R);
    if (r.状态 == 统一关系状态::前提已变化) throw 动作类别前提变化{};
    if (r.状态 == 统一关系状态::资源失败) throw std::bad_alloc{};
    if (r.状态 != 统一关系状态::已读取 || r.读据.empty()) throw std::runtime_error("action relation unavailable");
    if (r.闭包.size()!=1 || r.闭包.front().身份!=R) return {};
    const auto& body = r.闭包.front().定义.体;
    const auto* b = std::get_if<统一关系基础体>(&body);
    const auto* d = std::get_if<统一关系声明体>(&body);
    std::optional<特征取值位置> pos;
    if (b && b->选择器 == 统一关系选择器::直接I64当前准确值) pos = 特征取值位置::当前值;
    if (d && d->底册编号 == "B025-4") pos = 特征取值位置::历史不同值;
    if (pos) 合并动作类别保护(proof,r.读据);
    return pos;
}

动作概念定义 规范化动作定义(动作概念定义 定义,
    const 概念_特征类& 特征, const 概念_二次特征类& 二次,
    const 概念_存在类* 存在, 动作定义读取方式 方式 = 动作定义读取方式::完整保护) {
    if (!存在) throw std::runtime_error("action existence concept reader not configured");
    const auto 校验存在C = [&](const auto& C) {
        if (C && !存在->获取存在概念(*C)) throw std::runtime_error("action role is not an existence concept");
    };
    校验存在C(定义.执行主体.存在概念节点);
    const bool 词条目标=定义.作用目标.对象类别==动作参数对象类别::词条;
    const bool 语言目标 = 定义.作用目标.对象类别 == 动作参数对象类别::语言材料范围;
    if (语言目标) {
        const auto 范围 = 存在->读取语言材料范围参数概念();
        if (范围.状态 != 正式结构操作状态::已读取 || !范围.信息
            || 定义.作用目标.存在概念节点 != 范围.信息->节点
            || 定义.作用目标.参数角色节点 || !定义.目标特征类型概念节点)
            throw std::runtime_error("invalid language range action role shape");
    } else {
        校验存在C(定义.作用目标.存在概念节点);
    }
    if(定义.执行主体.词条范围概念节点
        ||(!词条目标&&定义.作用目标.词条范围概念节点)
        ||(词条目标&&(!定义.作用目标.词条范围概念节点||定义.作用目标.存在概念节点
            ||定义.作用目标.参数角色节点)))
        throw std::runtime_error("invalid word action role shape");
    if(词条目标&&读取动作词条范围(*存在).信息->节点!=*定义.作用目标.词条范围概念节点)
        throw std::runtime_error("word action target range mismatch");
    const auto 特征根 = [&](稳定编码 C) {
        const auto 根 = 特征.比较单特征概念(C, C);
        if (根.状态 != 特征概念规则状态::已完成 || !根.特征类型根)
            throw std::runtime_error("action feature concept type is not readable");
        return *根.特征类型根;
    };
    const auto 可选存在 = [](const auto& 节点) { return !节点 || 节点仍存在(*节点); };
    const bool 方法能力 = 定义.能力类别 == 动作能力定义类别::方法能力;
    const bool 治理能力 = 定义.能力类别 == 动作能力定义类别::内部治理能力;
    核验信息关系动作规格(定义);
    const bool 普通治理形状 = 定义.执行主体.对象类别 == 动作参数对象类别::普通世界
        && 定义.作用目标.对象类别 == 动作参数对象类别::普通世界
        && 定义.执行主体.存在概念节点
        && 定义.执行主体.存在概念节点 == 定义.作用目标.存在概念节点
        && !定义.执行主体.参数角色节点 && !定义.作用目标.参数角色节点
        && 定义.目标特征类型概念节点 && 定义.参数规格组.empty();
    const bool 虚拟治理形状 = 虚拟对象类别(定义.作用目标.对象类别)
        && 定义.参数规格组.size() == 1;
    const bool 取材 = 定义.能力类别 == 动作能力定义类别::关系取材;
    if (取材) {
        const auto& a = 定义.参数规格组;
        const auto f = 定义.目标特征类型概念节点;
        if (!f || 定义.抽象方法节点 || 定义.信息关系规格
            || 定义.执行主体.参数角色节点 || 定义.作用目标.参数角色节点
            || !定义.作用目标.存在概念节点 || 定义.作用目标.对象类别 != 动作参数对象类别::普通世界
            || a.size()!=2 || a[0].有序规格 != 新方法有序参数规格{1,新方法参数信息类型::存在,*定义.作用目标.存在概念节点,{*f}}
            || a[1].有序规格 != 新方法有序参数规格{2,新方法参数信息类型::特征,*f,{},1})
            throw std::runtime_error("invalid read operation roles");
    }
    if ((!方法能力 && !治理能力 && !取材)
        || (方法能力 && !可选存在(定义.抽象方法节点))
        || (治理能力 && (定义.抽象方法节点
            || (!普通治理形状 && !虚拟治理形状 && !定义.信息关系规格))))
        throw std::runtime_error("invalid action capability kind or method identity");
    if (!节点仍存在(定义.能力定义节点)
        || !定义.执行主体.存在概念节点
        || !可选存在(定义.执行主体.存在概念节点)
        || !可选存在(定义.执行主体.参数角色节点)
        || !可选存在(定义.作用目标.存在概念节点)
        || !可选存在(定义.作用目标.参数角色节点)
        || 定义.执行主体.对象类别 != 动作参数对象类别::普通世界
        || (定义.作用目标.对象类别 != 动作参数对象类别::普通世界
            && !词条目标 && !语言目标 && !虚拟对象类别(定义.作用目标.对象类别))
        || (定义.作用目标.对象类别 == 动作参数对象类别::普通世界
            && !定义.作用目标.存在概念节点)
        || (虚拟对象类别(定义.作用目标.对象类别)
            && (定义.作用目标.存在概念节点 || !定义.作用目标.参数角色节点)))
        throw std::runtime_error("invalid action concept roles");
    if (定义.目标特征类型概念节点 && 特征根(*定义.目标特征类型概念节点) != *定义.目标特征类型概念节点)
        throw std::runtime_error("invalid action target feature concept");
    std::set<稳定编码> 角色;
    const bool 有序参数 = !定义.参数规格组.empty() && 定义.参数规格组.front().有序规格.has_value();
    if ((动作含词条(定义) || 语言目标) && (!有序参数 || !方法能力))
        throw std::runtime_error("information action requires ordered method parameters");
    std::size_t 参数位置 = 0;
    for (auto& 规格 : 定义.参数规格组) {
        ++参数位置;
        if (规格.有序规格.has_value() != 有序参数)
            throw std::runtime_error("mixed action parameter formats");
        if (规格.有序规格) {
            const auto& 有序 = *规格.有序规格;
            if (有序.序号 != 参数位置 || 有效(规格.参数角色节点) || 规格.存在概念节点
                || 规格.要求场景 || !规格.特征规格组.empty()
                || 规格.对象类别 != 动作参数对象类别::普通世界)
                throw std::runtime_error("invalid ordered action parameter");
            switch (有序.信息类型) {
            case 新方法参数信息类型::存在:
                if (方式 == 动作定义读取方式::普通语义)
                    核对有序存在范围语义(有序.范围概念节点, *存在);
                else (void)读取有序存在范围保护(有序.范围概念节点,*存在);
                break;
            case 新方法参数信息类型::词条:
                if(读取动作词条范围(*存在).信息->节点!=有序.范围概念节点)
                    throw std::runtime_error("ordered word range mismatch");
                break;
            case 新方法参数信息类型::特征:
                if (!特征.获取特征概念(有序.范围概念节点))
                    throw std::runtime_error("invalid ordered feature concept");
                break;
            default: throw std::runtime_error("invalid ordered action information type");
            }
            continue;
        }
        if (规格.对象类别 == 动作参数对象类别::词条
            || 规格.对象类别 == 动作参数对象类别::语言材料范围)
            throw std::runtime_error("information action parameter requires ordered format");
        校验存在C(规格.存在概念节点);
        if (!节点仍存在(规格.参数角色节点) || !角色.insert(规格.参数角色节点).second
            || !可选存在(规格.存在概念节点) || !动作对象类别合法(规格.对象类别))
            throw std::runtime_error("invalid action parameter role");
        if (虚拟对象类别(规格.对象类别)
            && (规格.存在概念节点 || 规格.要求场景 || 规格.特征规格组.empty()
                || 规格.特征规格组.size() > 2))
            throw std::runtime_error("invalid virtual action parameter");
        if (规格.对象类别 != 动作参数对象类别::普通世界
            && !虚拟对象类别(规格.对象类别)
            && (规格.存在概念节点 || 规格.要求场景 || !规格.特征规格组.empty()))
            throw std::runtime_error("invalid service material parameter");
        std::sort(规格.特征规格组.begin(), 规格.特征规格组.end(),
            [](const auto& a, const auto& b) { return a.特征类型概念节点 < b.特征类型概念节点; });
        std::set<稳定编码> 类型组;
        for (auto& 项 : 规格.特征规格组) {
            const auto 类型 = 特征.获取特征概念(项.特征类型概念节点);
            if (!类型 || 特征根(项.特征类型概念节点) != 项.特征类型概念节点
                || !类型组.insert(项.特征类型概念节点).second)
                throw std::runtime_error("invalid action feature specification");
            if (项.值域概念节点) {
                const auto 域关系 = 特征.比较单特征概念(项.特征类型概念节点, *项.值域概念节点);
                if (域关系.状态 != 特征概念规则状态::已完成 || 域关系.特征类型根 != 项.特征类型概念节点)
                    throw std::runtime_error("invalid action parameter domain");
            }
            排序去重(项.二次特征概念组);
            for (const auto 概念 : 项.二次特征概念组)
                if (!二次.获取二次特征概念(概念))
                    throw std::runtime_error("invalid secondary action parameter concept");
        }
    }
    if (虚拟对象类别(定义.作用目标.对象类别)) {
        const auto 项 = std::find_if(定义.参数规格组.begin(), 定义.参数规格组.end(),
            [&](const auto& 规格) { return 规格.参数角色节点 == 定义.作用目标.参数角色节点; });
        if (项 == 定义.参数规格组.end() || 项->对象类别 != 定义.作用目标.对象类别
            || !定义.目标特征类型概念节点
            || 项->特征规格组.front().特征类型概念节点 != 定义.目标特征类型概念节点)
            throw std::runtime_error("virtual action target does not match declared role");
    }
    return 定义;
}

std::int64_t 形状数量(std::size_t 数量) {
    if (数量 > static_cast<std::size_t>((std::numeric_limits<std::int64_t>::max)()))
        throw std::length_error("action specification exceeds I64 shape");
    return static_cast<std::int64_t>(数量);
}

struct 动作参数类别保护 final {
    新方法参数信息类型 分派类型;
    稳定编码 类别概念;
    std::vector<基础联合节点快照> 完整保护组;
};

void 合并动作类别保护(std::vector<基础联合节点快照>& 目标,
    const std::vector<基础联合节点快照>& 输入) {
    for (const auto& n : 输入) {
        const auto old = std::find_if(目标.begin(), 目标.end(),
            [&](const auto& p) { return p.结构.节点 == n.结构.节点; });
        if (old == 目标.end()) 目标.push_back(n);
        // 同一owner节点保留首次材料；是否仍可发布由L1预期裁决，不跨次整快照互证。
    }
}

动作参数类别保护 读取动作参数类别保护(
    新方法参数信息类型 类型, const 概念_存在类& 存在, const 概念_特征类& 特征) {
    动作参数类别保护 r{类型, {}, {}};
    if (类型 == 新方法参数信息类型::存在) {
        const auto p = 存在.读取存在根概念保护();
        if (p.状态 == 正式概念读取状态::前提已变化) throw 动作类别前提变化{};
        if (p.状态 != 正式概念读取状态::已读取 || !p.信息 || p.完整保护组.empty())
            throw std::runtime_error("action parameter existence category root unavailable");
        r.类别概念 = p.信息->节点; r.完整保护组 = p.完整保护组;
    } else if (类型 == 新方法参数信息类型::特征) {
        const auto p = 特征.读取特征类别根概念保护();
        if (p.状态 == 正式概念读取状态::前提已变化) throw 动作类别前提变化{};
        if (p.状态 != 正式概念读取状态::已读取 || !p.信息 || p.完整保护组.empty())
            throw std::runtime_error("action parameter feature category root unavailable");
        r.类别概念 = p.信息->节点; r.完整保护组 = p.完整保护组;
    } else if(类型==新方法参数信息类型::词条) {
        const auto p=读取动作词条范围(存在);
        r.类别概念=p.信息->节点;r.完整保护组=p.完整保护组;
    } else throw std::runtime_error("action parameter dispatch hint invalid");
    return r;
}

动作参数类别保护 解析动作参数类别保护(
    稳定编码 C, const 概念_存在类& 存在, const 概念_特征类& 特征, bool 允许词条) {
    auto e = 读取动作参数类别保护(新方法参数信息类型::存在, 存在, 特征);
    auto f = 读取动作参数类别保护(新方法参数信息类型::特征, 存在, 特征);
    if (e.类别概念 == f.类别概念) throw std::runtime_error("action parameter category roots collide");
    if (C == e.类别概念) return e;
    if (C == f.类别概念) return f;
    if(允许词条){
        auto w=读取动作参数类别保护(新方法参数信息类型::词条,存在,特征);
        if(w.类别概念==e.类别概念||w.类别概念==f.类别概念)
            throw std::runtime_error("word action category roots collide");
        if(C==w.类别概念)return w;
    }
    throw std::runtime_error("action parameter category is not an admitted owner root");
}

std::vector<基础节点初始字段> 编码动作定义(const 动作概念定义& 定义,
    const 概念_存在类* 存在, const 概念_特征类& 特征,
    std::vector<基础联合节点快照>& 类别保护) {
    std::vector<基础节点初始字段> 字段{
        {节点类型字段, 聚合动态概念节点类型},
        {定义类别字段, 基础值{static_cast<std::int64_t>(动态概念定义类别::动作)}},
        {动作能力字段, 定义.能力定义节点},
        {动作能力类别字段, 基础值{static_cast<std::int64_t>(定义.能力类别)}},
        {动作主体概念字段, *定义.执行主体.存在概念节点}};
    const auto 可选 = [&](稳定编码 键, const auto& 值) { if (值) 字段.push_back({键, *值}); };
    可选(动作抽象方法字段, 定义.抽象方法节点);
    可选(动作主体角色字段, 定义.执行主体.参数角色节点);
    可选(动作目标概念字段, 定义.作用目标.存在概念节点);
    可选(动作目标角色字段, 定义.作用目标.参数角色节点);
    可选(动作目标类型字段, 定义.目标特征类型概念节点);
    可选(动作词条目标范围字段,定义.作用目标.词条范围概念节点);
    if(定义.作用目标.词条范围概念节点){
        if(!存在)throw std::runtime_error("word target range reader unavailable");
        const auto w=读取动作词条范围(*存在);
        合并动作类别保护(类别保护,w.完整保护组);
    }
    std::vector<std::int64_t> 形状{
        static_cast<std::int64_t>(定义.执行主体.对象类别),
        static_cast<std::int64_t>(定义.作用目标.对象类别),
        定义.执行主体.参数角色节点.has_value(), 定义.作用目标.存在概念节点.has_value(),
        定义.作用目标.参数角色节点.has_value(), 定义.目标特征类型概念节点.has_value(),
        形状数量(定义.参数规格组.size())};
    const bool 有序参数 = !定义.参数规格组.empty() && 定义.参数规格组.front().有序规格.has_value();
    // 旧形状首项为正的对象类别；负标记与版本仅用于新布局，旧记录不插字段。
    if (定义.信息关系规格) 形状.insert(形状.begin(), {-2, 1});
    // 版本4（R97）：每个有序参数在序号后追加必需特征类型数与所属存在位置。
    else if (有序参数) {
        const bool 含词条=动作含词条(定义);
        形状.insert(形状.begin(), {-1, 含词条 ? 5 : 4});
        if(含词条)形状.push_back(定义.作用目标.词条范围概念节点.has_value());
    }
    const auto 引用 = [&](稳定编码 值) { 字段.push_back({动作规格引用字段, 值}); };
    if (定义.信息关系规格) {
        const auto& 规格 = *定义.信息关系规格;
        形状.insert(形状.end(), {static_cast<std::int64_t>(规格.操作),
            形状数量(规格.角色范围组.size()), 形状数量(规格.结果角色组.size())});
        引用(规格.结果关系概念);
        for (const auto& [角色, 范围] : 规格.角色范围组) {
            形状.push_back(角色); 引用(范围);
        }
        形状.insert(形状.end(), 规格.结果角色组.begin(), 规格.结果角色组.end());
    }
    for (const auto& 规格 : 定义.参数规格组) {
        if (有序参数) {
            const auto& 有序 = *规格.有序规格;
            if (!存在) throw std::runtime_error("action parameter category provider unavailable");
            const auto p = 读取动作参数类别保护(有序.信息类型, *存在, 特征);
            合并动作类别保护(类别保护, p.完整保护组);
            if(有序.信息类型==新方法参数信息类型::存在)
                合并动作类别保护(类别保护,读取有序存在范围保护(有序.范围概念节点,*存在));
            形状.push_back(static_cast<std::int64_t>(有序.序号));
            形状.push_back(形状数量(有序.必需特征类型组.size()));
            形状.push_back(static_cast<std::int64_t>(有序.所属存在位置));
            引用(p.类别概念);
            引用(有序.范围概念节点);
            for (const auto 类型 : 有序.必需特征类型组) 引用(类型);
            continue;
        }
        形状.insert(形状.end(), {static_cast<std::int64_t>(规格.对象类别),
            规格.存在概念节点.has_value(), 规格.要求场景, 形状数量(规格.特征规格组.size())});
        引用(规格.参数角色节点);
        if (规格.存在概念节点) 引用(*规格.存在概念节点);
        for (const auto& 项 : 规格.特征规格组) {
            形状.insert(形状.end(), {项.值域概念节点.has_value(), 形状数量(项.二次特征概念组.size())});
            引用(项.特征类型概念节点);
            if (项.值域概念节点) 引用(*项.值域概念节点);
            for (const auto 二次 : 项.二次特征概念组) 引用(二次);
        }
    }
    字段.push_back({动作规格形状字段, 基础值{std::move(形状)}});
    return 字段;
}

动作概念定义 解码动作定义(稳定编码 节点,
    const 概念_存在类* 存在, const 概念_特征类& 特征,
    std::vector<基础联合节点快照>& 类别保护, 动作定义读取方式 方式) {
    const auto 能力 = 读取唯一节点字段(节点, 动作能力字段);
    const auto 方法 = 读取可选节点字段(节点, 动作抽象方法字段);
    const auto 能力类别 = 读取可选I64字段(节点, 动作能力类别字段);
    const auto 主体 = 读取唯一节点字段(节点, 动作主体概念字段);
    const auto 主体角色 = 读取可选节点字段(节点, 动作主体角色字段);
    const auto 目标 = 读取可选节点字段(节点, 动作目标概念字段);
    const auto 目标角色 = 读取可选节点字段(节点, 动作目标角色字段);
    const auto 目标类型 = 读取可选节点字段(节点, 动作目标类型字段);
    const auto 词条范围 = 读取可选节点字段(节点,动作词条目标范围字段);
    if (!能力 || !方法 || !能力类别 || !主体 || !主体角色 || !目标 || !目标角色 || !目标类型 || !词条范围)
        throw std::runtime_error("incomplete action concept references");
    // 旧动作只有合法 M 才可按方法能力解释；缺失 M 不能推定治理能力。
    if (!*能力类别 && !*方法)
        throw std::runtime_error("legacy action concept lacks method identity");
    const auto 形状字段 = 全局基础数据集.查询字段(节点, 动作规格形状字段);
    const auto* 值 = 形状字段.size() == 1 ? std::get_if<基础值>(&形状字段.front().内容) : nullptr;
    const auto* 形状 = 值 ? std::get_if<std::vector<std::int64_t>>(&值->材料) : nullptr;
    if (!形状 || 形状->size() < 7) throw std::runtime_error("invalid action concept shape");
    auto 引用字段 = 全局基础数据集.查询字段(节点, 动作规格引用字段);
    std::sort(引用字段.begin(), 引用字段.end(), [](const auto& a, const auto& b) { return a.编码 < b.编码; });
    std::size_t si = 0, ri = 0;
    const bool 有序参数 = 形状->front() == -1;
    const bool 信息关系 = 形状->front() == -2;
    std::int64_t 版本 = 0;
    if (信息关系) {
        if (形状->size() < 12 || (*形状)[1] != 1)
            throw std::runtime_error("unsupported information relation action version");
        si = 2;
    } else if (有序参数) {
        if (形状->size() < 9 || ((*形状)[1] != 2 && (*形状)[1] != 3 && (*形状)[1] != 4 && (*形状)[1] != 5))
            throw std::runtime_error("unsupported ordered action specification version");
        版本 = (*形状)[1];
        si = 2;
    }
    const auto 数字 = [&]() { return 形状->at(si++); };
    const auto 对象类别 = [&]() {
        const auto v = 数字();
        const auto c = static_cast<动作参数对象类别>(v);
        if (static_cast<std::int64_t>(c) != v || !动作对象类别合法(c)
            || (c == 动作参数对象类别::词条 && 版本 != 5)
            || (c == 动作参数对象类别::语言材料范围 && 版本 != 4 && 版本 != 5))
            throw std::runtime_error("invalid action object category");
        return c;
    };
    const auto 布尔 = [&]() { const auto v = 数字(); if (v != 0 && v != 1) throw std::runtime_error("invalid action shape bool"); return v != 0; };
    const auto 数量 = [&]() { const auto v = 数字(); if (v < 0 || static_cast<std::uint64_t>(v) > 引用字段.size()) throw std::runtime_error("invalid action shape count"); return static_cast<std::size_t>(v); };
    const auto 引用 = [&]() { const auto* v = std::get_if<稳定编码>(&引用字段.at(ri++).内容); if (!v || !节点仍存在(*v)) throw std::runtime_error("invalid action concept specification reference"); return *v; };
    动作概念定义 定义;
    定义.能力定义节点 = *能力; 定义.抽象方法节点 = *方法;
    定义.能力类别 = *能力类别
        ? static_cast<动作能力定义类别>(**能力类别) : 动作能力定义类别::方法能力;
    if (*能力类别 && static_cast<std::int64_t>(定义.能力类别) != **能力类别)
        throw std::runtime_error("invalid action capability category encoding");
    定义.执行主体 = {*主体, *主体角色, 对象类别()};
    定义.作用目标 = {*目标, *目标角色, 对象类别()};
    const auto 有主体角色 = 布尔(), 有目标 = 布尔(), 有目标角色 = 布尔(), 有类型 = 布尔();
    if (有主体角色 != 主体角色->has_value() || 有目标 != 目标->has_value()
        || 有目标角色 != 目标角色->has_value() || 有类型 != 目标类型->has_value())
        throw std::runtime_error("action concept shape/reference mismatch");
    定义.目标特征类型概念节点 = *目标类型;
    const auto 规格数 = 数量();
    if(版本==5){
        if(形状->size()<10)throw std::runtime_error("word action shape header incomplete");
        if(布尔()!=词条范围->has_value())throw std::runtime_error("word action range flag mismatch");
        定义.作用目标.词条范围概念节点=*词条范围;
        if(*词条范围){
            if(!存在)throw std::runtime_error("word action range reader unavailable");
            const auto w=读取动作词条范围(*存在);
            if(w.信息->节点!=**词条范围)throw std::runtime_error("word action range mismatch");
            if(方式==动作定义读取方式::完整保护)合并动作类别保护(类别保护,w.完整保护组);
        }
    }else if(*词条范围)throw std::runtime_error("legacy action contains word range field");
    if (有序参数 && 规格数 == 0) throw std::runtime_error("empty ordered action specification");
    if (信息关系) {
        if (规格数 != 0) throw std::runtime_error("mixed information relation action parameters");
        新信息关系治理动作规格 规格;
        const auto 操作 = 数字();
        if (操作 != static_cast<std::int64_t>(新信息关系治理操作::自我采用正式请求)
            && 操作 != static_cast<std::int64_t>(新信息关系治理操作::管理关联唯一任务))
            throw std::runtime_error("invalid information relation action operation encoding");
        规格.操作 = static_cast<新信息关系治理操作>(操作);
        const auto 角色数 = 数量(), 结果角色数 = 数量();
        规格.结果关系概念 = 引用();
        for (std::size_t i = 0; i < 角色数; ++i)
            规格.角色范围组.emplace_back(数字(), 引用());
        for (std::size_t i = 0; i < 结果角色数; ++i)
            规格.结果角色组.push_back(数字());
        定义.信息关系规格 = std::move(规格);
        核验信息关系动作规格(定义);
    }
    // 普通getter只解释本次参数的类别，不拼接不同时间的全树写入保护。
    std::optional<动作参数类别保护> 存在类别, 特征类别, 词条类别;
    for (std::size_t i = 0; i < 规格数; ++i) {
        动作参数规格 规格;
        if (有序参数) {
            const auto 序号 = 数字();
            if (序号 <= 0 || static_cast<std::uint64_t>(序号) > (std::numeric_limits<std::uint32_t>::max)()
                || static_cast<std::uint64_t>(序号) != i + 1)
                throw std::runtime_error("invalid ordered action parameter position");
            std::size_t 必需数 = 0; std::uint32_t 所属位置 = 0;
            if (版本 == 4 || 版本 == 5) {
                必需数 = 数量();
                const auto 所属 = 数字();
                if (所属 < 0 || static_cast<std::uint64_t>(所属) > (std::numeric_limits<std::uint32_t>::max)())
                    throw std::runtime_error("invalid ordered action owner position");
                所属位置 = static_cast<std::uint32_t>(所属);
            }
            新方法参数信息类型 类型;
            if (版本 == 2) {
                const auto hint = 数字();
                if (hint != 1 && hint != 2) throw std::runtime_error("invalid ordered action parameter type");
                类型 = static_cast<新方法参数信息类型>(hint);
            } else {
                if (!存在) throw std::runtime_error("action category provider unavailable");
                const auto 类别节点 = 引用();
                if (方式 == 动作定义读取方式::普通语义) {
                    if (!存在类别) {
                        存在类别 = 读取动作参数类别保护(新方法参数信息类型::存在, *存在, 特征);
                        特征类别 = 读取动作参数类别保护(新方法参数信息类型::特征, *存在, 特征);
                        if (存在类别->类别概念 == 特征类别->类别概念)
                            throw std::runtime_error("action parameter category roots collide");
                    }
                    if (类别节点 == 存在类别->类别概念) 类型 = 新方法参数信息类型::存在;
                    else if (类别节点 == 特征类别->类别概念) 类型 = 新方法参数信息类型::特征;
                    else if(版本==5){
                        if(!词条类别)词条类别=读取动作参数类别保护(新方法参数信息类型::词条,*存在,特征);
                        if(词条类别->类别概念==存在类别->类别概念||词条类别->类别概念==特征类别->类别概念
                            ||类别节点!=词条类别->类别概念)
                            throw std::runtime_error("word action parameter category mismatch");
                        类型=新方法参数信息类型::词条;
                    }else throw std::runtime_error("action parameter category is not an admitted owner root");
                } else {
                    const auto p = 解析动作参数类别保护(类别节点, *存在, 特征,版本==5);
                    类型 = p.分派类型;
                    合并动作类别保护(类别保护, p.完整保护组);
                }
            }
            规格.有序规格 = 新方法有序参数规格{static_cast<std::uint32_t>(序号), 类型, 引用()};
            for (std::size_t k = 0; k < 必需数; ++k) 规格.有序规格->必需特征类型组.push_back(引用());
            规格.有序规格->所属存在位置 = 所属位置;
            if(类型==新方法参数信息类型::存在) {
                if(!存在)throw std::runtime_error("ordered existence range provider missing");
                if (方式 == 动作定义读取方式::普通语义)
                    核对有序存在范围语义(规格.有序规格->范围概念节点, *存在);
                else 合并动作类别保护(类别保护,读取有序存在范围保护(规格.有序规格->范围概念节点,*存在));
            }
            if(类型==新方法参数信息类型::词条){
                if(版本!=5||!存在)throw std::runtime_error("word parameter outside format five");
                const auto w=读取动作词条范围(*存在);
                if(w.信息->节点!=规格.有序规格->范围概念节点)throw std::runtime_error("word parameter range mismatch");
                if(方式==动作定义读取方式::完整保护)合并动作类别保护(类别保护,w.完整保护组);
            }
            定义.参数规格组.push_back(std::move(规格));
            continue;
        }
        规格.对象类别 = 对象类别();
        const auto 有存在 = 布尔(); 规格.要求场景 = 布尔(); const auto 特征数 = 数量();
        规格.参数角色节点 = 引用(); if (有存在) 规格.存在概念节点 = 引用();
        for (std::size_t j = 0; j < 特征数; ++j) {
            动作参数特征规格 项;
            const auto 有域 = 布尔(); const auto 二次数 = 数量();
            项.特征类型概念节点 = 引用(); if (有域) 项.值域概念节点 = 引用();
            for (std::size_t k = 0; k < 二次数; ++k) 项.二次特征概念组.push_back(引用());
            规格.特征规格组.push_back(std::move(项));
        }
        定义.参数规格组.push_back(std::move(规格));
    }
    if(版本==5&&!动作含词条(定义))throw std::runtime_error("word format without word target or parameter");
    if (si != 形状->size() || ri != 引用字段.size()) throw std::runtime_error("trailing action concept specification data");
    return 定义;
}

struct 动作概念读取材料 final {
    动态概念信息 信息;
    std::vector<基础联合节点快照> 类别保护组;
};

// 形状及合法性规则共用；普通读取不取得可供正式写入使用的完整保护。
std::vector<稳定编码> 读取动态名称(稳定编码 C) {
    std::vector<稳定编码> 名称;
    for (const auto& 字段 : 全局基础数据集.查询字段(C, 名称关系字段))
        名称.push_back(std::get<稳定编码>(字段.内容));
    std::sort(名称.begin(), 名称.end());
    return 名称;
}

动作概念读取材料 读取动作概念材料(稳定编码 C,
    const 概念_特征类& 特征, const 概念_二次特征类& 二次,
    const 概念_存在类* 存在, 动作定义读取方式 方式 = 动作定义读取方式::完整保护) {
    if (!结构仍存在() || !节点仍存在(C)
        || 读取概念种类(C) != std::optional{动态概念种类::聚合}
        || 读取唯一I64字段(C, 定义类别字段)
            != std::optional{static_cast<std::int64_t>(动态概念定义类别::动作)})
        throw std::runtime_error("action concept identity or owner unavailable");
    if (!全局基础数据集.查询字段(C, 对应动态字段).empty()
        || !全局基础数据集.查询字段(C, 状态变化项字段).empty()
        || !全局基础数据集.查询字段(C, 动态特征项字段).empty()
        || !查询概念关系(C, false).empty())
        throw std::runtime_error("mixed action/change concept structure");
    // 动作概念以动态根为唯一直接上位（v0.2 §10.5）；无其它上下位。
    {
        const auto 根 = 登记动态根();
        const auto 上位 = 查询概念关系(C, true);
        if (!根 || 上位.size() != 1 || 上位.front().源节点 != *根)
            throw std::runtime_error("action concept dynamic root parent mismatch");
    }
    const auto 归属 = 全局基础数据集.查询目标关系(C, 基础外部关系类型::父子);
    if (std::count_if(归属.begin(), 归属.end(), [&](const auto& r) {
            return r.源节点 == 动态概念图根节点 && r.角色或顺序 == 0;
        }) != 1) throw std::runtime_error("action concept root membership mismatch");
    动作概念读取材料 r;
    const auto d = 解码动作定义(C, 存在, 特征, r.类别保护组, 方式);
    if (规范化动作定义(d, 特征, 二次, 存在, 方式) != d)
        throw std::runtime_error("noncanonical action concept definition");
    r.信息.节点 = C; r.信息.种类 = 动态概念种类::聚合;
    if (d.能力类别 == 动作能力定义类别::关系取材 && !读取操作位置(d.能力定义节点,r.类别保护组))
        throw std::runtime_error("unrecognized read operation");
    r.信息.定义类别 = 动态概念定义类别::动作; r.信息.动作定义 = d;
    r.信息.名称关系 = 读取动态名称(C);
    return r;
}

} // namespace

动态概念建立结果 概念_动态类::建立或取得动作概念(const 动作概念定义& 输入) noexcept {
    新事实追加保护增量 忽略;
    return 建立或取得动作概念(输入, 忽略);
}
动态概念建立结果 概念_动态类::建立或取得动作概念(
    const 动作概念定义& 输入, 新事实追加保护增量& 增量) noexcept {
    增量 = {};
    if (输入.能力类别==动作能力定义类别::方法能力 && !输入.抽象方法节点)
        return {动态概念操作状态::来源不足};
    return 发布动作概念(输入,增量,nullptr);
}

动态概念建立结果 概念_动态类::完善动作概念(
    const 待完善动态概念信息& 原,const 动作概念定义& 声明) noexcept {
    if (!原.已明示动作 || 原.名称关系.empty() || 声明.能力类别!=动作能力定义类别::方法能力
        || 声明.抽象方法节点 || !有效(原.来源) || 原.来源!=声明.能力定义节点
        || !声明.执行主体.存在概念节点 || !声明.作用目标.存在概念节点
        || 声明.执行主体.对象类别!=动作参数对象类别::普通世界
        || 声明.作用目标.对象类别!=动作参数对象类别::普通世界 || 声明.信息关系规格)
        return {动态概念操作状态::来源不足};
    新事实追加保护增量 忽略;
    return 发布动作概念(声明,忽略,&原);
}

动态概念建立结果 概念_动态类::发布动作概念(
    const 动作概念定义& 输入, 新事实追加保护增量& 增量,const 待完善动态概念信息* 输入占位) noexcept {
    增量 = {};
    for(;;) {
    bool 已发布=false;
    try {
        std::lock_guard 锁(动态概念图互斥);
        if (!结构仍存在()) throw std::runtime_error("action concept owner not initialized");
        const auto 当前=输入占位 ? 读取待完善动态概念(输入占位->节点) : std::optional<待完善动态概念信息>{};
        const auto* 原=当前 ? &*当前 : nullptr;
        if (输入占位 && (!原 || !原->已明示动作 || 原->来源!=输入占位->来源 || 原->词条!=输入占位->词条
            || 原->名称关系.empty() || 原->名称关系!=输入占位->名称关系))
            return {动态概念操作状态::前提变化};
        const auto 定义 = 规范化动作定义(输入, 特征概念服务_, 二次特征概念服务_, 动作存在概念读取_);
        std::vector<基础联合节点快照> 类别保护;
        if (定义.能力类别 == 动作能力定义类别::关系取材) {
            if (!读取操作位置(定义.能力定义节点,类别保护)) return {动态概念操作状态::来源不足};
            const auto f = 特征概念服务_.读取特征概念定义保护(*定义.目标特征类型概念节点);
            if (f.前提已变化) return {动态概念操作状态::前提变化};
            if (f.状态 == 基础结构操作状态::资源失败) return {动态概念操作状态::资源失败};
            if (!f.信息 || f.预期节点组.empty() || f.信息->定义.材料类型!=特征概念材料物理类型::I64标量)
                return {动态概念操作状态::来源不足};
            合并动作类别保护(类别保护,f.预期节点组);
            for (auto id : {*定义.作用目标.存在概念节点,*定义.执行主体.存在概念节点})
                合并动作类别保护(类别保护,读取有序存在范围保护(id,*动作存在概念读取_));
        }
        // 不经公开枚举：该入口会先调用noexcept getter，吞掉专门前提变化路径。
        // 先完整核对原范围的全部成员，再按节点排序查重，不能命中后跳过后部损坏。
        std::map<稳定编码, 动态概念信息> 已有概念组;
        const auto 动态根 = 登记动态根();
        if (!动态根) throw std::runtime_error("dynamic semantic root not registered");
        for (const auto& 关系 : 全局基础数据集.查询源关系(动态概念图根节点, 基础外部关系类型::父子)) {
            if (关系.角色或顺序 != 组织归属关系角色 && 关系.角色或顺序 != 0) continue;
            const auto 节点 = 关系.目标节点;
            if (节点 == *动态根) continue;
            std::optional<动态概念信息> 已有;
            if (读取唯一I64字段(节点, 定义类别字段)
                == std::optional{static_cast<std::int64_t>(动态概念定义类别::动作)})
                已有 = 读取动作概念材料(节点, 特征概念服务_, 二次特征概念服务_, 动作存在概念读取_).信息;
            else 已有 = 获取动态概念(节点);
            if (!已有) throw std::runtime_error("dynamic concept root contains incomplete definition");
            if (关系.角色或顺序 == 组织归属关系角色 || 已有->定义类别 == 动态概念定义类别::动作) {
                const auto [old, added] = 已有概念组.emplace(节点, *已有);
                if (!added && old->second != *已有) throw 动作类别前提变化{};
            }
        }
        for (const auto& [节点, 已有] : 已有概念组) {
            if (已有.定义类别 == 动态概念定义类别::动作 && 已有.动作定义 && 动作同义(*已有.动作定义, 定义)) {
                if (原 && 节点!=原->节点) return {动态概念操作状态::入口拒绝};
                return {动态概念操作状态::已复用, 节点};
            }
        }
        const auto 字段请求 = 编码动作定义(定义, 动作存在概念读取_, 特征概念服务_, 类别保护);
        新事实追加保护增量 回执;
        回执.新增字段组.reserve(字段请求.size());
        回执.新建节点组.reserve(1);
        回执.新增外部关系组.reserve(2);
        基础节点组追加请求 发布请求;
        基础组内新节点 C;
        // 动态根是本次追加外部关系的既有端点，基础数据集要求其联合快照；开销与既有组织根同阶。
        std::set<稳定编码> 端点{动态概念图根节点, *动态根};
        for (const auto& f : 字段请求) {
            C.字段组.push_back({f.字段节点, std::visit([](const auto& v)->基础组内字段内容 { return v; }, f.内容)});
            端点.insert(f.字段节点);
            if (const auto* ref = std::get_if<稳定编码>(&f.内容)) 端点.insert(*ref);
        }
        if (原) {
            合并动作类别保护(类别保护,{原->快照});
            for (auto id:{待完善动态类型,待完善动态依据,待完善动态词条,原->词条}) 端点.insert(id);
            for (auto id:{*定义.执行主体.存在概念节点,*定义.作用目标.存在概念节点})
                合并动作类别保护(类别保护,读取有序存在范围保护(id,*动作存在概念读取_));
        }
        for(const auto& p:类别保护)端点.erase(p.结构.节点.编码);
        const auto 端点读取 = 全局基础数据集.查询节点组完整结构({端点.begin(), 端点.end()});
        if(端点读取.状态==基础结构操作状态::资源失败)return {动态概念操作状态::资源失败,{}};
        if (端点读取.状态 != 基础结构操作状态::已完成 || 端点读取.节点组.size() != 端点.size())
            throw std::runtime_error("action publication endpoint capture failed");
        发布请求.预期联合节点组 = 类别保护;
        for (const auto& n : 端点读取.节点组) {
            if (!n.快照) throw std::runtime_error("action publication endpoint missing");
            合并动作类别保护(发布请求.预期联合节点组, {*n.快照});
        }
        if (原) {
            // 只替换占位结构，保留 C、原操作依据和全部名称边。名称从未充当操作定义。
            const auto id=原->节点;
            for (const auto& f:原->快照.结构.字段组) {
                if (f.字段节点==节点类型字段) 发布请求.替换字段组.push_back({f.编码,聚合动态概念节点类型});
                if (f.字段节点==待完善动态依据 || f.字段节点==待完善动态词条)
                    发布请求.删除字段关系组.push_back(f.编码);
            }
            for (const auto& f:C.字段组)
                if (f.字段节点!=节点类型字段 && f.字段节点!=定义类别字段)
                    发布请求.追加字段组.push_back({id,f.字段节点,f.内容});
            发布请求.删除外部关系组.push_back(原->快照.入向外部关系组.at(0).编码);
            发布请求.追加外部关系组={{动态概念图根节点,id,基础外部关系类型::父子,0},
                {*动态根,id,基础外部关系类型::父子,概念上下位关系角色}};
            const auto r=全局基础数据集.原子追加节点组(发布请求);
            using S=基础节点组追加状态;
            if (r.状态==S::预期不符) return {动态概念操作状态::前提变化};
            if (r.状态==S::资源失败) return {动态概念操作状态::资源失败};
            if (r.状态!=S::已完成) throw std::logic_error("action completion publication failed");
            return {动态概念操作状态::已建立,id};
        }
        发布请求.新节点组.push_back(std::move(C));
        发布请求.追加外部关系组.push_back({动态概念图根节点, 基础组内节点引用{0}, 基础外部关系类型::父子, 0});
        发布请求.追加外部关系组.push_back({*动态根, 基础组内节点引用{0}, 基础外部关系类型::父子, 概念上下位关系角色});
        // 回执载荷先分配；发布后只填L1返回的稳定编码，不重读互证或重放发布。
        回执.新建节点组.resize(1);
        回执.新增外部关系组.resize(2);
        回执.新增字段组.reserve(字段请求.size());
        for(const auto& f:字段请求)回执.新增字段组.push_back({{},{},f.字段节点,f.内容});
        const auto 新建 = 全局基础数据集.原子追加节点组(发布请求);
        if (新建.状态 == 基础节点组追加状态::预期不符) throw 动作类别前提变化{};
        if(新建.状态==基础节点组追加状态::资源失败)return {动态概念操作状态::资源失败,{}};
        if (新建.状态 != 基础节点组追加状态::已完成 || 新建.新节点组.size() != 1)
            throw std::runtime_error("atomic action concept publication failed");
        已发布=true;
        const auto 新C = 新建.新节点组.front();
        if(新建.新节点初始字段关系组.size()!=1
            ||新建.新节点初始字段关系组.front().size()!=字段请求.size()
            ||新建.追加外部关系组.size()!=2)
            throw std::runtime_error("action concept L1 receipt shape invalid");
        for(std::size_t i=0;i<字段请求.size();++i){
            回执.新增字段组[i].编码=新建.新节点初始字段关系组.front()[i];
            回执.新增字段组[i].所属节点=新C;
        }
        回执.新增外部关系组[0]={新建.追加外部关系组[0],动态概念图根节点,新C,基础外部关系类型::父子,0};
        回执.新增外部关系组[1]={新建.追加外部关系组[1],*动态根,新C,基础外部关系类型::父子,概念上下位关系角色};
        回执.新建节点组.front()=新C;
        增量 = std::move(回执);
        return {动态概念操作状态::已建立, 新C};
    } catch (const 动作类别前提变化&) {
        if(已发布)工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"动作概念发布",L"已发布动作概念不得重放");
    } catch(const std::bad_alloc&) {
        if(已发布)工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"动作概念发布",L"发布后回执资源故障，保留事实");
        return {动态概念操作状态::资源失败,{}};
    } catch (const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"动作概念发布", L"动作概念定义或原子发布异常。", e.what());
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"动作概念发布", L"未知工程异常。"); }
    std::this_thread::yield();
    }
}

bool 概念_动态类::是动作概念节点(稳定编码 节点) const noexcept {
    const auto 信息 = 获取动态概念(节点);
    return 信息 && 信息->定义类别 == 动态概念定义类别::动作;
}

动态概念建立结果 概念_动态类::建立或取得变化模式(稳定编码 主体, const 动态概念状态项& 位置,
    const 动态概念特征项& 比较) {
    using S = 动态概念操作状态;
    std::lock_guard 锁(动态概念图互斥);
    const auto 根 = 登记动态根();
    if (!根 || !动作存在概念读取_ || 位置.相对纳秒 || 比较.状态间位置 != 0 || 比较.准确结果
        || 比较.前来源状态节点 || 比较.后来源状态节点
        || !动态特征组有效({比较}, 二次特征概念服务_, true)) return {S::入口拒绝};
    const auto F = 位置.特征类型概念节点;
    const auto role = 动作存在概念读取_->读取普通存在概念定义保护(主体);
    if (role.状态 != 正式概念读取状态::已读取 || !role.信息 || role.完整保护组.empty())
        return {S::来源不足};
    基础节点组追加请求 q;
    q.预期联合节点组 = role.完整保护组;
    for (auto id : {std::optional{F}, 位置.前值域概念节点, 位置.后值域概念节点}) {
        if (!id) continue;
        const auto r = 特征概念服务_.读取特征概念定义保护(*id);
        if (r.前提已变化) return {S::前提变化};
        if (r.状态 == 基础结构操作状态::资源失败) return {S::资源失败};
        if (r.状态 != 基础结构操作状态::已完成 || !r.信息 || r.信息->类型根 != F
            || r.预期节点组.empty()) return {S::值域概念不存在};
        合并动作类别保护(q.预期联合节点组, r.预期节点组);
    }
    const auto RC = 二次特征概念服务_.读取二次特征定义保护(比较.结果值域概念节点);
    if (RC.前提已变化) return {S::前提变化};
    if (RC.状态 == 基础结构操作状态::资源失败) return {S::资源失败};
    if (RC.状态 != 基础结构操作状态::已完成 || RC.预期节点组.empty()) return {S::结构不一致};
    合并动作类别保护(q.预期联合节点组, RC.预期节点组);
    const auto& T = RC.信息;
    if (!T || T->二次特征类型根节点 != 比较.二次特征类型概念节点
        || T->算法 != 二次特征算法::有向特征差值 || T->参照特征概念节点 || T->输入定义组.size() != 2
        || T->输入定义组[0].角色 != 二次特征输入角色::左输入
        || T->输入定义组[1].角色 != 二次特征输入角色::右输入
        || !std::ranges::all_of(T->输入定义组, [&](const auto& x) {
            return x.来源种类 == 二次特征输入来源种类::特征准确值 && x.特征类型概念节点 == F;
        })) return {S::状态不一致};
    std::optional<稳定编码> 命中;
    for (const auto& r : 全局基础数据集.查询源关系(动态概念图根节点, 基础外部关系类型::父子)) {
        if (r.角色或顺序 != 组织归属关系角色 || r.目标节点 == *根) continue;
        const auto c = 获取动态概念(r.目标节点);
        if (!c) return {S::结构不一致};
        if (c->主体范围 != 主体 || c->状态变化组.size() != 1 || c->状态变化组[0] != 位置
            || c->动态特征组.size() != 1 || c->动态特征组[0] != 比较) continue;
        if (命中) return {S::结构不一致};
        命中 = c->节点;
    }
    if (命中) {
        const auto s = 全局基础数据集.核验联合节点预期(q.预期联合节点组);
        if (s == 基础节点组追加状态::资源失败) return {S::资源失败};
        if (s != 基础节点组追加状态::已完成) return {S::前提变化};
        return {S::已复用, 命中};
    }
    q.新节点组.resize(3);
    q.新节点组[0].字段组 = {{节点类型字段, 聚合动态概念节点类型}, {变化主体范围字段, 主体},
        {定义类别字段, 基础值{static_cast<std::int64_t>(动态概念定义类别::变化)}},
        {状态变化项字段, 基础组内节点引用{1}}, {动态特征项字段, 基础组内节点引用{2}}};
    auto& a = q.新节点组[1].字段组;
    a = {{节点类型字段, 状态变化项节点类型}, {顺序字段, 基础值{std::int64_t{0}}}, {特征类型概念字段, F}};
    if (位置.前值域概念节点) a.push_back({前值域概念字段, *位置.前值域概念节点});
    if (位置.后值域概念节点) a.push_back({后值域概念字段, *位置.后值域概念节点});
    q.新节点组[2].字段组 = {{节点类型字段, 动态特征项节点类型}, {顺序字段, 基础值{std::int64_t{0}}},
        {二次特征类型概念字段, 比较.二次特征类型概念节点}, {动态特征结果值域字段, 比较.结果值域概念节点}};
    q.追加外部关系组 = {{动态概念图根节点, 基础组内节点引用{0}, 基础外部关系类型::父子, 组织归属关系角色},
        {*根, 基础组内节点引用{0}, 基础外部关系类型::父子, 概念上下位关系角色}};
    std::set<稳定编码> 端点{动态概念图根节点, *根};
    for (const auto& n : q.新节点组) for (const auto& f : n.字段组) {
        端点.insert(f.字段节点);
        if (const auto* ref = std::get_if<稳定编码>(&f.内容)) 端点.insert(*ref);
    }
    for (const auto& x : q.预期联合节点组) 端点.erase(x.结构.节点.编码);
    auto 读 = 全局基础数据集.查询节点组完整结构({端点.begin(), 端点.end()});
    if (读.状态 == 基础结构操作状态::资源失败) return {S::资源失败};
    if (读.状态 != 基础结构操作状态::已完成 || 读.节点组.size() != 端点.size()) return {S::结构不一致};
    for (auto& x : 读.节点组) {
        if (!x.快照) return {S::来源不足};
        q.预期联合节点组.push_back(std::move(*x.快照));
    }
    const auto r = 全局基础数据集.原子追加节点组(q);
    if (r.状态 == 基础节点组追加状态::资源失败) return {S::资源失败};
    if (r.状态 == 基础节点组追加状态::预期不符) return {S::前提变化};
    if (r.状态 != 基础节点组追加状态::已完成 || r.新节点组.size() != 3) return {S::结构不一致};
    return {S::已建立, r.新节点组.front()};
}

namespace {
using 实现状态 = 动态实现状态;
using 方法闭包 = 新_方法类::执行结构读取结果;

// 单参数、单位置证明。结果可直接指向整个定义；若只给出有向差值，
// 必须是同一对象、特征及结果域，且不能丢失任何前、后端约束。
std::optional<动态实现投影> 核实变化实现(const 动态概念信息& c, const 新方法信息& m,
    const 新方法条件结果信息& p) {
    if (!c.主体范围 || c.状态变化组.size() != 1 || c.动态特征组.size() != 1
        || m.来源方法节点 || m.实例根节点 || !有效(m.方法虚拟存在节点)
        || m.作用域 != 新方法作用域::普通世界 || m.参数规格组.size() != 1
        || !m.参数规格组.front().有序规格 || p.来源配对节点
        || p.结果.关系规则 != 新方法项关系规则::单项 || p.结果.结果项组.size() != 1)
        return {};
    const auto& a = *m.参数规格组[0].有序规格;
    const auto& t = p.结果.结果项组[0];
    const auto f = c.状态变化组[0].特征类型概念节点;
    if (a.信息类型 != 新方法参数信息类型::存在 || a.范围概念节点 != c.主体范围
        || std::ranges::find(a.必需特征类型组, f) == a.必需特征类型组.end()
        || !t.主要结果 || t.参数序号 != a.序号 || t.取值位置 != 特征取值位置::当前值
        || (t.特征类型概念节点 && t.特征类型概念节点 != f) || t.结果作用存在
        || t.特征值域概念节点 || t.精确数值域
        || t.被动需求目标 || t.引用内容结果 || t.任务成员变量序号)
        return {};
    if (t.状态或动态概念节点) {
        if (t.状态或动态概念节点 != c.节点 || t.变化方向概念节点) return {};
    } else {
        const auto& pos = c.状态变化组.front();
        if (pos.前值域概念节点 || pos.后值域概念节点 || pos.相对纳秒
            || t.特征类型概念节点 != f || t.变化方向概念节点 != c.动态特征组[0].结果值域概念节点)
            return {};
    }
    const bool 装配 = m.启用状态 == 新方法启用状态::启用 && m.实现方式 == 新方法实现方式::本能
        && m.本能函数登记名 && !m.本能函数登记名->empty();
    return 动态实现投影{c.节点, m.节点, a, p, 装配};
}

const 新方法信息* 抽象根(const 方法闭包& r) {
    if (r.状态 != 新_方法类::执行结构读取状态::已读取 || r.根方法节点组.size() != 1
        || r.完整保护组.empty()) return nullptr;
    auto it = std::ranges::find(r.方法组, r.根方法节点组.front(), &新方法信息::节点);
    return it == r.方法组.end() ? nullptr : &*it;
}

实现状态 保护实现端点(std::vector<基础联合节点快照>& proof, 稳定编码 id) {
    if (std::ranges::any_of(proof, [&](const auto& n) {return n.结构.节点.编码 == id;}))
        return 实现状态::已读取;
    auto r = 全局基础数据集.查询节点组完整结构({id});
    if (r.状态 == 基础结构操作状态::资源失败) return 实现状态::资源失败;
    if (r.状态 != 基础结构操作状态::已完成 || r.节点组.size() != 1 || !r.节点组[0].快照)
        return 实现状态::读取失败;
    proof.push_back(std::move(*r.节点组[0].快照));
    return 实现状态::已读取;
}

实现状态 实现预期状态(基础节点组追加状态 s) {
    using S = 基础节点组追加状态;
    if (s == S::已完成) return 实现状态::已读取;
    if (s == S::预期不符) return 实现状态::前提变化;
    return s == S::资源失败 ? 实现状态::资源失败 : 实现状态::读取失败;
}

// M/P 已经由方法所有者独立读回。此处仅复核已有显式声明的映射，不能从效果建立关联。
std::optional<动态实现投影> 核实实现(const 动态概念信息& c,const 新方法信息& m,
    const 新方法条件结果信息& p,std::vector<基础联合节点快照>& proof,const 方法闭包& graph) {
    if (c.定义类别 == 动态概念定义类别::变化) return 核实变化实现(c,m,p);
    if (c.动作定义 && c.动作定义->能力类别==动作能力定义类别::方法能力
        && m.实现方式==新方法实现方式::组合) {
        const auto& d=*c.动作定义;
        // 直接投影整个组合方法时，证据是同一抽象 M 和各实际位置，不按结果相同推断其它实现。
        if(d.作用目标.对象类别==动作参数对象类别::普通世界&&d.能力定义节点==m.节点
            &&d.抽象方法节点==m.节点) {
            if(m.来源方法节点||m.实例根节点||p.来源配对节点||m.作用域!=新方法作用域::普通世界||
                !新_方法类::组合调用结构闭合(graph)||d.参数规格组.size()!=m.参数规格组.size()||
                d.参数规格组.size()<4||d.执行主体.参数角色节点||d.作用目标.参数角色节点||
                d.信息关系规格||!d.目标特征类型概念节点||p.结果.结果项组.size()!=1)return {};
            for(std::size_t i=0;i<m.参数规格组.size();++i) {
                const auto& a=m.参数规格组[i].有序规格;
                if(!a||a->序号!=i+1||d.参数规格组[i].有序规格!=a)return {};
            }
            const auto& actor=*m.参数规格组.back().有序规格;
            const auto& target=*m.参数规格组.front().有序规格;
            const auto& attr=*m.参数规格组[1].有序规格;
            const auto& term=p.结果.结果项组.front();
            if(actor.信息类型!=新方法参数信息类型::存在||target.信息类型!=新方法参数信息类型::存在
                ||actor.范围概念节点!=d.执行主体.存在概念节点||target.范围概念节点!=d.作用目标.存在概念节点
                ||attr.信息类型!=新方法参数信息类型::特征||attr.所属存在位置!=target.序号
                ||attr.范围概念节点!=d.目标特征类型概念节点||term.参数序号!=attr.序号
                ||term.特征类型概念节点!=attr.范围概念节点||!term.精确数值域)return {};
            // 组合调用已有模拟证据。没有正式 X 的执行提供者时不得向筹办交付为已装配。
            return 动态实现投影{c.节点,m.节点,actor,p,false,{}};
        }
        // R165。按正式入口、分支和每步外参映射核对同一操作。不得仅凭整体结果相同建立关联。
        if (m.组合步骤组.empty() || m.结果转移组.size()+1!=m.组合步骤组.size()
            || m.组合入口步骤节点!=m.组合步骤组.front().步骤节点 || m.来源方法节点 || m.实例根节点
            || m.作用域!=新方法作用域::普通世界 || m.参数规格组.empty()
            || !m.参数规格组.front().有序规格 || m.条件结果组.size()!=1
            || p.配对节点!=m.条件结果组.front().配对节点 || p.结果.结果项组.size()!=1
            || (d.作用目标.对象类别!=动作参数对象类别::普通世界
                && d.作用目标.对象类别!=动作参数对象类别::语言材料范围)) return {};
        const auto& target=*m.参数规格组.front().有序规格;
        const auto& result=p.结果.结果项组.front();
        if (target.序号!=1 || target.信息类型!=新方法参数信息类型::存在
            || target.范围概念节点!=d.作用目标.存在概念节点 || result.参数序号!=target.序号
            || !d.目标特征类型概念节点 || d.目标特征类型概念节点!=result.特征类型概念节点) return {};
        bool ready=m.启用状态==新方法启用状态::启用;
        std::set<稳定编码> visited;
        for (std::size_t i=0;i<m.组合步骤组.size();++i) {
            const auto& s=m.组合步骤组[i];
            const auto it=std::ranges::find(graph.方法组,s.调用方法节点,&新方法信息::节点);
            if (!visited.insert(s.步骤节点).second || it==graph.方法组.end() || it->作用域!=m.作用域
                || it->来源方法节点 || it->实例根节点 || it->实现方式!=新方法实现方式::本能
                || !it->本能函数登记名 || it->本能函数登记名->empty() || it->参数规格组.size()!=s.外参位置.size()
                || s.外参位置.empty() || s.外参位置.front()!=target.序号) return {};
            const auto hit=std::ranges::find(it->条件结果组,s.来源配对节点,&新方法条件结果信息::配对节点);
            if (hit==it->条件结果组.end() || (!i && hit->条件!=p.条件)) return {};
            std::set<std::uint32_t> used;
            for(std::size_t k=0;k<s.外参位置.size();++k) {
                const auto pos=s.外参位置[k];
                if(!pos || pos>m.参数规格组.size() || !used.insert(pos).second || (!i && pos!=k+1)) return {};
                const auto& inner=it->参数规格组[k].有序规格;
                const auto& outer=m.参数规格组[pos-1].有序规格;
                if(!inner || !outer || inner->序号!=k+1 || outer->序号!=pos || inner->信息类型!=outer->信息类型
                    || inner->范围概念节点!=outer->范围概念节点 || inner->所属存在位置>s.外参位置.size()
                    || outer->所属存在位置!=(inner->所属存在位置 ? s.外参位置[inner->所属存在位置-1] : 0)
                    || !std::ranges::all_of(inner->必需特征类型组,[&](const auto type) {
                        return std::ranges::find(outer->必需特征类型组,type)!=outer->必需特征类型组.end();
                    })) return {};
            }
            if(i+1<m.组合步骤组.size()) {
                if(std::ranges::count_if(m.结果转移组,[&](const auto& tr) {
                    return tr.当前步骤节点==s.步骤节点 && tr.当前结果节点==hit->结果节点
                        && !tr.匹配结果概念节点 && tr.下一步骤节点==m.组合步骤组[i+1].步骤节点;
                })!=1) return {};
            } else {
                if (d.抽象方法节点!=it->节点 || d.能力定义节点!=it->节点 || hit->结果!=p.结果
                    || it->参数规格组.size()!=d.参数规格组.size()) return {};
                for (std::size_t k=0;k<d.参数规格组.size();++k)
                    if (d.参数规格组[k].有序规格!=it->参数规格组[k].有序规格) return {};
            }
            ready=ready && it->启用状态==新方法启用状态::启用;
        }
        return 动态实现投影{c.节点,m.节点,target,p,ready,{}};
    }
    if (!c.动作定义 || c.动作定义->能力类别 != 动作能力定义类别::关系取材
        || m.作用域 != 新方法作用域::普通世界 || m.行为 != 新方法行为::读取
        || m.来源方法节点 || m.实例根节点 || !有效(m.方法虚拟存在节点) || p.来源配对节点
        || m.参数规格组.size()!=2 || p.结果.关系规则!=新方法项关系规则::单项
        || p.结果.结果项组.size()!=1 || !p.结果.参数关系组.empty() || !p.结果.场景事实限定组.empty())
        return {};
    const auto& d = *c.动作定义;
    for (std::size_t i=0;i<2;++i)
        if (m.参数规格组[i].有序规格 != d.参数规格组[i].有序规格) return {};
    const auto& t = p.结果.结果项组.front();
    if (!t.主要结果 || t.参数序号!=2 || t.特征类型概念节点!=d.目标特征类型概念节点
        || t.变化方向概念节点 || t.状态或动态概念节点 || t.被动需求目标 || t.结果作用存在
        || t.引用内容结果 || t.任务成员变量序号 || t.取值位置!=读取操作位置(d.能力定义节点,proof)) return {};
    const bool ready = m.启用状态==新方法启用状态::启用 && m.实现方式==新方法实现方式::本能
        && m.本能函数登记名 && !m.本能函数登记名->empty();
    return 动态实现投影{c.节点,m.节点,*d.参数规格组[0].有序规格,p,ready,d.参数规格组[1].有序规格};
}

实现状态 修改实现(const 概念_动态类& owner, const 新_方法类& methods,
    稳定编码 C, 稳定编码 M, 稳定编码 P, bool 解除, const 动作概念定义* 声明=nullptr) {
    // 先读方法闭包再进概念锁；只通过 L1 联合预期交接，不反向嵌套方法锁。
    auto r = methods.读取抽象方法配对保护(P);
    const auto* m = 抽象根(r);
    if (!m) return 实现状态::读取失败;
    if (m->节点 != M) return 实现状态::依据不符;
    auto p = std::ranges::find(m->条件结果组, P, &新方法条件结果信息::配对节点);
    if (p == m->条件结果组.end()) return 实现状态::读取失败;
    std::lock_guard 锁(动态概念图互斥);
    if (owner.读取待完善动态概念(C)) return 实现状态::待完善;
    const auto c = owner.获取动态概念(C);
    if (!c) return 实现状态::读取失败;
    if (!解除) {
        if (c->动作定义) {
            if (声明 ? !动作同义(*声明,*c->动作定义)
                     : (m->实现方式!=新方法实现方式::组合 || c->动作定义->能力类别!=动作能力定义类别::方法能力))
                return 实现状态::依据不符;
        } else if (声明) return 实现状态::依据不符;
        if (!核实实现(*c,*m,*p,r.完整保护组,r)) return 实现状态::依据不符;
    }
    基础节点组追加请求 q;
    q.预期联合节点组 = std::move(r.完整保护组);
    for (auto id : {C, P, 实现配对字段}) {
        const auto s = 保护实现端点(q.预期联合节点组, id);
        if (s != 实现状态::已读取) return s;
    }
    std::optional<稳定编码> 边;
    for (const auto& e : 全局基础数据集.查询字段(C, 实现配对字段)) {
        const auto* id = std::get_if<稳定编码>(&e.内容);
        if (!id) return 实现状态::读取失败;
        if (*id != P) continue;
        if (边) return 实现状态::读取失败;
        边 = e.编码;
    }
    if (边.has_value() != 解除) {
        const auto s = 实现预期状态(全局基础数据集.核验联合节点预期(q.预期联合节点组));
        return s == 实现状态::已读取 ? 实现状态::无变化 : s;
    }
    if (解除) q.删除字段关系组.push_back(*边);
    else q.追加字段组.push_back({C, 实现配对字段, P});
    const auto s = 实现预期状态(全局基础数据集.原子追加节点组(q).状态);
    if (s != 实现状态::已读取) return s;
    return 解除 ? 实现状态::已解除 : 实现状态::已关联;
}

动态实现读取结果 完成实现读取(动态实现读取结果 r, const std::vector<基础联合节点快照>& proof) {
    const auto s = 实现预期状态(全局基础数据集.核验联合节点预期(proof));
    if (s != 实现状态::已读取) return {s};
    if (r.关联组.empty()) return {实现状态::尚无关联};
    std::ranges::sort(r.关联组, {}, [](const auto& x) {
        return std::tuple{x.概念.值, x.方法.值, x.分支.配对节点.值};
    });
    r.状态 = std::ranges::any_of(r.关联组, &动态实现投影::实现已装配)
        ? 实现状态::已读取 : 实现状态::全部暂不可用;
    return r;
}
}

动态实现状态 概念_动态类::关联本能声明(稳定编码 C,稳定编码 M,const 动作概念定义& d,
    const std::string& key,const 新_方法类& methods) {
    // 仅限装配方同时给出的操作声明和已登记入口。名称和结果类型均不用于发现实现。
    const auto index=methods.查询本能登记(key);
    if (!有效(C) || !有效(M) || key.empty() || index.方法节点!=M) return 实现状态::依据不符;
    auto graph=methods.读取方法执行结构闭包({M});
    if (graph.状态==新_方法类::执行结构读取状态::前提已变化) return 实现状态::前提变化;
    const auto* m=抽象根(graph);
    if (!m || m->节点!=M || m->实现方式!=新方法实现方式::本能 || m->本能函数登记名!=key
        || m->作用域!=新方法作用域::普通世界 || m->来源方法节点 || m->实例根节点
        || m->启用状态!=新方法启用状态::启用 || !m->初始必要条件 || !有效(m->方法虚拟存在节点)
        || d.能力类别!=动作能力定义类别::方法能力 || d.抽象方法节点 || d.信息关系规格
        || !d.目标特征类型概念节点 || !d.作用目标.存在概念节点 || !d.执行主体.存在概念节点
        || m->参数规格组.empty() || m->参数规格组.size()!=d.参数规格组.size()
        || m->登记结果组.size()!=1) return 实现状态::依据不符;
    for (std::size_t i=0;i<m->参数规格组.size();++i) {
        const auto& x=m->参数规格组[i].有序规格;
        if (!x || x->序号!=i+1 || x!=d.参数规格组[i].有序规格) return 实现状态::依据不符;
    }
    const auto& result=m->登记结果组.front();
    if (result.特征类型概念节点!=*d.目标特征类型概念节点 || !result.参数序号
        || result.参数序号>m->参数规格组.size()) return 实现状态::依据不符;
    const auto& dst=*m->参数规格组[result.参数序号-1].有序规格;
    if (dst.信息类型!=新方法参数信息类型::存在 || dst.范围概念节点!=*d.作用目标.存在概念节点
        || std::ranges::find(dst.必需特征类型组,result.特征类型概念节点)==dst.必需特征类型组.end())
        return 实现状态::依据不符;
    std::lock_guard 锁(动态概念图互斥);
    const auto c=获取动态概念(C);
    if (!c || !c->动作定义 || *c->动作定义!=d) return 实现状态::依据不符;
    基础节点组追加请求 q;
    q.预期联合节点组=std::move(graph.完整保护组);
    for (const auto id:{C,M,本能声明字段}) {
        const auto status=保护实现端点(q.预期联合节点组,id);
        if (status!=实现状态::已读取) return status;
    }
    std::set<稳定编码> seen;
    for (const auto& item:全局基础数据集.查询字段(C,本能声明字段)) {
        const auto* id=std::get_if<稳定编码>(&item.内容);
        if (!id || !有效(*id) || !seen.insert(*id).second) return 实现状态::读取失败;
    }
    if (seen.contains(M)) {
        const auto s=实现预期状态(全局基础数据集.核验联合节点预期(q.预期联合节点组));
        return s==实现状态::已读取 ? 实现状态::无变化 : s;
    }
    q.追加字段组.push_back({C,本能声明字段,M});
    const auto s=实现预期状态(全局基础数据集.原子追加节点组(q).状态);
    return s==实现状态::已读取 ? 实现状态::已关联 : s;
}

动态实现状态 概念_动态类::关联实现(稳定编码 c, 稳定编码 m, 稳定编码 p, const 新_方法类& methods) {
    return 修改实现(*this, methods, c, m, p, false);
}
动态实现状态 概念_动态类::关联先天取材实现(稳定编码 c,稳定编码 m,稳定编码 p,
    const 动作概念定义& 声明,const 新_方法类& methods) {
    return 修改实现(*this,methods,c,m,p,false,&声明);
}
动态实现状态 概念_动态类::解除实现(稳定编码 c, 稳定编码 m, 稳定编码 p, const 新_方法类& methods) {
    return 修改实现(*this, methods, c, m, p, true);
}

动态实现读取结果 概念_动态类::按概念读取实现(稳定编码 C, const 新_方法类& methods) const {
    std::vector<基础联合节点快照> proof;
    std::optional<动态概念信息> c;
    {
        std::lock_guard 锁(动态概念图互斥);
        if (读取待完善动态概念(C)) return {实现状态::待完善};
        c = 获取动态概念(C);
        if (!c) return {};
        const auto s = 保护实现端点(proof, C);
        if (s != 实现状态::已读取) return {s};
    }
    动态实现读取结果 out;
    std::set<稳定编码> seen;
    const auto fields = proof.front().结构.字段组;
    for (const auto& e : fields) {
        if (e.字段节点 != 实现配对字段) continue;
        const auto* P = std::get_if<稳定编码>(&e.内容);
        if (!P || !seen.insert(*P).second) return {};
        auto r = methods.读取抽象方法配对保护(*P);
        const auto* m = 抽象根(r);
        if (!m) return {};
        const auto p = std::ranges::find(m->条件结果组, *P, &新方法条件结果信息::配对节点);
        if (p == m->条件结果组.end()) return {};
        auto item = 核实实现(*c, *m, *p, proof,r);
        if (!item) return {实现状态::依据不符};
        out.关联组.push_back(std::move(*item));
        合并动作类别保护(proof, r.完整保护组);
    }
    return 完成实现读取(std::move(out), proof);
}

动态实现读取结果 概念_动态类::按方法读取关联概念(稳定编码 M, const 新_方法类& methods) const {
    auto r = methods.读取方法执行结构闭包({M});
    const auto* m = 抽象根(r);
    if (!m || m->节点 != M) return {};
    std::lock_guard 锁(动态概念图互斥);
    动态实现读取结果 out;
    auto& proof = r.完整保护组;
    for (const auto& p : m->条件结果组) {
        const auto s = 保护实现端点(proof, p.配对节点);
        if (s != 实现状态::已读取) return {s};
        std::set<稳定编码> seen;
        for (const auto& e : 全局基础数据集.查询目标字段(p.配对节点, 实现配对字段)) {
            if (!seen.insert(e.所属节点).second) return {};
            const auto sc = 保护实现端点(proof, e.所属节点);
            if (sc != 实现状态::已读取) return {sc};
            const auto c = 获取动态概念(e.所属节点);
            if (!c) return {};
            auto item = 核实实现(*c, *m, p, proof,r);
            if (!item) return {实现状态::依据不符};
            out.关联组.push_back(std::move(*item));
        }
    }
    return 完成实现读取(std::move(out), proof);
}

动态概念建立结果 概念_动态类::建立实例动态概念(
    稳定编码 实际动态节点,
    const std::vector<新状态信息>& 有序状态组,const 特征存在成员读取接口* 实例读取) noexcept {
    动态概念建立结果 结果;
    try {
        std::lock_guard 锁(动态概念图互斥);
        if (!结构仍存在() || !节点仍存在(实际动态节点)) return 结果;
        if (有序状态组.size() != 2) {
            结果.状态 = 动态概念操作状态::状态数量不合法;
            return 结果;
        }
        const std::array<const 正式概念身份读取接口*, 4> 提供者组{
            动作存在概念读取_, &特征概念服务_, &二次特征概念服务_, this};
        const auto 状态变化 = 形成状态变化组(
            有序状态组, 特征概念服务_, 特征值服务_, 动作存在概念读取_, 提供者组, 实例读取);
        if (!状态变化) {
            // 诊断：如实记录状态对不一致的材料（主体、时间、特征类型、值域是否可取）。
            try {
                const auto& 前 = 有序状态组[0]; const auto& 后 = 有序状态组[1];
                const auto 前根 = 特征概念服务_.比较单特征概念(前.特征类型概念节点, 前.特征类型概念节点).特征类型根;
                const auto 后根 = 特征概念服务_.比较单特征概念(后.特征类型概念节点, 后.特征类型概念节点).特征类型根;
                const bool 前域 = 取得准确值域概念(前, 特征概念服务_, 特征值服务_, 动作存在概念读取_, 提供者组, 实例读取).概念节点.has_value();
                const bool 后域 = 取得准确值域概念(后, 特征概念服务_, 特征值服务_, 动作存在概念读取_, 提供者组, 实例读取).概念节点.has_value();
                (void)记录运行日志(L"动态概念", L"实例动态概念状态不一致",
                    L"动态=" + std::to_wstring(实际动态节点.值) + L"；前状态=" + std::to_wstring(前.节点.值) + L"；后状态=" + std::to_wstring(后.节点.值)
                    + L"；主体同=" + std::to_wstring(前.被描述存在节点 == 后.被描述存在节点 ? 1 : 0)
                    + L"；前时=" + std::to_wstring(前.强时间.纳秒) + L"；后时=" + std::to_wstring(后.强时间.纳秒)
                    + L"；前语义=" + std::to_wstring(static_cast<int>(前.强时间.语义)) + L"；后语义=" + std::to_wstring(static_cast<int>(后.强时间.语义))
                    + L"；前根=" + std::to_wstring(前根 ? 前根->值 : 0) + L"；后根=" + std::to_wstring(后根 ? 后根->值 : 0)
                    + L"；前域=" + std::to_wstring(前域 ? 1 : 0) + L"；后域=" + std::to_wstring(后域 ? 1 : 0)
                    + L"；前有值=" + std::to_wstring(前.固定准确值 ? 1 : 0)
                    + L"；前值=" + std::to_wstring(前.固定准确值 && std::holds_alternative<std::int64_t>(*前.固定准确值) ? std::get<std::int64_t>(*前.固定准确值) : -999)
                    + L"；后值=" + std::to_wstring(后.固定准确值 && std::holds_alternative<std::int64_t>(*后.固定准确值) ? std::get<std::int64_t>(*后.固定准确值) : -999));
            } catch (...) {}
            结果.状态 = 动态概念操作状态::状态不一致;
            return 结果;
        }
        auto 已建项 = 建立状态项组(*状态变化);
        if (!已建项) {
            结果.状态 = 动态概念操作状态::资源失败;
            return 结果;
        }
        const auto 概念节点 = 全局基础数据集.新建节点();
        std::vector<稳定编码> 已写字段;
        std::optional<稳定编码> 组织关系;
        std::optional<稳定编码> 根关系;
        auto 失败清理 = [&]() noexcept {
            if (根关系) (void)全局基础数据集.删除关系(*根关系);
            if (组织关系) (void)全局基础数据集.删除关系(*组织关系);
            for (auto 字段 = 已写字段.rbegin(); 字段 != 已写字段.rend(); ++字段) {
                (void)全局基础数据集.删除字段(*字段);
            }
            if (有效(概念节点)) (void)全局基础数据集.删除节点(概念节点);
            清理状态项组(*已建项);
        };
        if (!有效(概念节点)) {
            失败清理();
            结果.状态 = 动态概念操作状态::资源失败;
            return 结果;
        }
        auto 记录 = [&](稳定编码 字段) {
            if (!有效(字段)) return false;
            已写字段.push_back(字段);
            return true;
        };
        bool 完整 = 记录(全局基础数据集.添加字段节点(
                概念节点, 节点类型字段, 实例动态概念节点类型))
            && 记录(全局基础数据集.添加字段节点(
                概念节点, 对应动态字段, 实际动态节点));
        for (auto& 项 : *已建项) {
            if (!完整) break;
            const auto 字段 = 全局基础数据集.添加字段节点(
                概念节点, 状态变化项字段, 项.节点);
            if (!有效(字段)) {
                完整 = false;
                break;
            }
            项.持有字段 = 字段;
        }
        if (完整) {
            const auto 关系 = 全局基础数据集.添加关系(
                动态概念图根节点, 概念节点,
                基础外部关系类型::父子, 组织归属关系角色);
            if (有效(关系)) 组织关系 = 关系;
            else 完整 = false;
        }
        if (完整) {
            // 新实例动态概念以动态根为直接上位（新节点无下位，不会成环；v0.2 §10.5）。
            const auto 动态根 = 登记动态根();
            const auto 关系 = 动态根 ? 全局基础数据集.添加关系(
                *动态根, 概念节点,
                基础外部关系类型::父子, 概念上下位关系角色) : 稳定编码{};
            if (有效(关系)) 根关系 = 关系;
            else 完整 = false;
        }
        if (!完整) {
            失败清理();
            结果.状态 = 动态概念操作状态::资源失败;
            return 结果;
        }
        const auto 读回 = 获取动态概念(概念节点);
        if (!读回 || 读回->种类 != 动态概念种类::实例
            || 读回->对应动态节点 != 实际动态节点
            || 读回->状态变化组 != *状态变化) {
            失败清理();
            结果.状态 = 动态概念操作状态::结构不一致;
            return 结果;
        }
        结果.状态 = 动态概念操作状态::已建立;
        结果.概念节点 = 概念节点;
        return 结果;
    } catch (...) {
        结果.状态 = 动态概念操作状态::资源失败;
        结果.概念节点.reset();
        return 结果;
    }
}

动态概念建立结果 概念_动态类::建立复合实例动态概念(
    稳定编码 实际动态节点,
    const std::vector<稳定编码>& 有序成员动态概念组,
    const std::vector<动态概念特征项>& 跨特征时间特征组) noexcept {
    动态概念建立结果 结果;
    try {
        std::lock_guard 锁(动态概念图互斥);
        if (!结构仍存在() || !节点仍存在(实际动态节点)) return 结果;
        if (有序成员动态概念组.size() < 2) {
            结果.状态 = 动态概念操作状态::来源不足;
            return 结果;
        }

        std::vector<动态概念状态项> 状态变化组;
        状态变化组.reserve(有序成员动态概念组.size());
        for (const auto 成员概念节点 : 有序成员动态概念组) {
            if(读取唯一I64字段(成员概念节点,定义类别字段)==static_cast<std::int64_t>(动态概念定义类别::动作)){
                结果.状态=动态概念操作状态::概念不存在;return 结果;
            }
            const auto 成员概念 = 获取动态概念(成员概念节点);
            if (!成员概念 || 成员概念->定义类别 != 动态概念定义类别::变化) {
                结果.状态 = 动态概念操作状态::概念不存在;
                return 结果;
            }
            if (成员概念->状态变化组.size() != 1) {
                结果.状态 = 动态概念操作状态::状态数量不合法;
                return 结果;
            }
            状态变化组.push_back(成员概念->状态变化组.front());
        }

        auto 规范特征组 = 跨特征时间特征组;
        std::sort(规范特征组.begin(), 规范特征组.end(),
            [](const auto& 左, const auto& 右) {
                if (左.状态间位置 != 右.状态间位置) {
                    return 左.状态间位置 < 右.状态间位置;
                }
                return 左.二次特征类型概念节点.值
                    < 右.二次特征类型概念节点.值;
            });
        if (!动态特征组有效(规范特征组, 二次特征概念服务_)) {
            结果.状态 = 动态概念操作状态::入口拒绝;
            return 结果;
        }

        auto 已建状态项组 = 建立状态项组(状态变化组);
        if (!已建状态项组) {
            结果.状态 = 动态概念操作状态::资源失败;
            return 结果;
        }
        auto 已建特征项组 = 建立动态特征项组(规范特征组);
        if (!已建特征项组) {
            清理状态项组(*已建状态项组);
            结果.状态 = 动态概念操作状态::资源失败;
            return 结果;
        }

        const auto 概念节点 = 全局基础数据集.新建节点();
        std::vector<稳定编码> 已写字段;
        std::optional<稳定编码> 组织关系;
        std::optional<稳定编码> 根关系;
        auto 失败清理 = [&]() noexcept {
            if (根关系) (void)全局基础数据集.删除关系(*根关系);
            if (组织关系) (void)全局基础数据集.删除关系(*组织关系);
            清理动态特征项组(*已建特征项组);
            清理状态项组(*已建状态项组);
            for (auto 字段 = 已写字段.rbegin(); 字段 != 已写字段.rend(); ++字段) {
                (void)全局基础数据集.删除字段(*字段);
            }
            if (有效(概念节点)) (void)全局基础数据集.删除节点(概念节点);
        };
        if (!有效(概念节点)) {
            失败清理();
            结果.状态 = 动态概念操作状态::资源失败;
            return 结果;
        }
        auto 记录 = [&](稳定编码 字段) {
            if (!有效(字段)) return false;
            已写字段.push_back(字段);
            return true;
        };
        bool 完整 = 记录(全局基础数据集.添加字段节点(
                概念节点, 节点类型字段, 实例动态概念节点类型))
            && 记录(全局基础数据集.添加字段节点(
                概念节点, 对应动态字段, 实际动态节点));
        for (auto& 项 : *已建状态项组) {
            if (!完整) break;
            const auto 字段 = 全局基础数据集.添加字段节点(
                概念节点, 状态变化项字段, 项.节点);
            if (!有效(字段)) 完整 = false;
            else 项.持有字段 = 字段;
        }
        for (auto& 项 : *已建特征项组) {
            if (!完整) break;
            const auto 字段 = 全局基础数据集.添加字段节点(
                概念节点, 动态特征项字段, 项.节点);
            if (!有效(字段)) 完整 = false;
            else 项.持有字段 = 字段;
        }
        if (完整) {
            const auto 关系 = 全局基础数据集.添加关系(
                动态概念图根节点, 概念节点,
                基础外部关系类型::父子, 组织归属关系角色);
            if (有效(关系)) 组织关系 = 关系;
            else 完整 = false;
        }
        if (完整) {
            // 新实例动态概念以动态根为直接上位（新节点无下位，不会成环；v0.2 §10.5）。
            const auto 动态根 = 登记动态根();
            const auto 关系 = 动态根 ? 全局基础数据集.添加关系(
                *动态根, 概念节点,
                基础外部关系类型::父子, 概念上下位关系角色) : 稳定编码{};
            if (有效(关系)) 根关系 = 关系;
            else 完整 = false;
        }
        if (!完整) {
            失败清理();
            结果.状态 = 动态概念操作状态::资源失败;
            return 结果;
        }

        const auto 读回 = 获取动态概念(概念节点);
        if (!读回 || 读回->种类 != 动态概念种类::实例
            || 读回->对应动态节点 != 实际动态节点
            || 读回->状态变化组 != 状态变化组
            || 读回->动态特征组 != 规范特征组) {
            失败清理();
            结果.状态 = 动态概念操作状态::结构不一致;
            return 结果;
        }
        结果.状态 = 动态概念操作状态::已建立;
        结果.概念节点 = 概念节点;
        return 结果;
    } catch (...) {
        结果.状态 = 动态概念操作状态::资源失败;
        结果.概念节点.reset();
        return 结果;
    }
}

bool 概念_动态类::删除实例动态概念(
    稳定编码 实例概念节点,
    稳定编码 实际动态节点) noexcept {
    const auto 结果 = 删除实例概念及动态结构(实例概念节点, 实际动态节点, {}, {}, {});
    if (结果 == 基础结构操作状态::内部不一致 || 结果 == 基础结构操作状态::资源失败)
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"删除实例动态概念", L"私有删除结构损坏或工程操作失败。");
    return 结果 == 基础结构操作状态::已完成;
}

基础结构操作状态 概念_动态类::删除实例概念及动态结构(
    稳定编码 实例概念节点, 稳定编码 实际动态节点,
    const std::vector<稳定编码>& 动态私有节点组,
    const std::vector<稳定编码>& 动态字段关系组,
    const std::vector<稳定编码>& 动态外部关系组) noexcept {
    try {
        std::lock_guard 锁(动态概念图互斥);
        if(读取唯一I64字段(实例概念节点,定义类别字段)==static_cast<std::int64_t>(动态概念定义类别::动作))
            return 基础结构操作状态::入口拒绝;
        const auto 信息 = 获取动态概念(实例概念节点);
        if (!信息 || 信息->种类 != 动态概念种类::实例
            || 信息->对应动态节点 != 实际动态节点) {
            return 基础结构操作状态::入口拒绝;
        }
        const bool 联合删除 = !动态私有节点组.empty();
        if (联合删除 && std::find(动态私有节点组.begin(), 动态私有节点组.end(), 实际动态节点)
            == 动态私有节点组.end()) return 基础结构操作状态::入口拒绝;
        if (全局基础数据集.有入向字段引用(实例概念节点, 联合删除 ? 实际动态节点 : 稳定编码{}))
            return 基础结构操作状态::引用仍存在;
        auto 删除节点组 = 动态私有节点组;
        auto 删除字段组 = 动态字段关系组;
        auto 删除关系组 = 动态外部关系组;
        删除节点组.push_back(实例概念节点);
        for (const auto& 关系 : 查询概念关系(实例概念节点, true)) {
            删除关系组.push_back(关系.编码);
        }
        for (const auto& 关系 : 查询概念关系(实例概念节点, false)) {
            删除关系组.push_back(关系.编码);
        }
        for (const auto& 关系 : 全局基础数据集.查询源关系(
            动态概念图根节点, 基础外部关系类型::父子)) {
            if (关系.目标节点 == 实例概念节点
                && 关系.角色或顺序 == 组织归属关系角色) {
                删除关系组.push_back(关系.编码);
            }
        }
        for (const auto& 持有 : 全局基础数据集.查询字段(
            实例概念节点, 状态变化项字段)) {
            const auto* 项节点 = std::get_if<稳定编码>(&持有.内容);
            if (!项节点) return 基础结构操作状态::内部不一致;
            删除字段组.push_back(持有.编码);
            删除节点组.push_back(*项节点);
            for (const auto 字段 : {节点类型字段, 顺序字段, 特征类型概念字段, 相对时间字段}) {
                const auto 项字段组 = 全局基础数据集.查询字段(*项节点, 字段);
                if (项字段组.size() != 1) return 基础结构操作状态::内部不一致;
                删除字段组.push_back(项字段组.front().编码);
            }
            for (const auto 字段 : {前值域概念字段, 后值域概念字段}) {
                const auto 项字段组 = 全局基础数据集.查询字段(*项节点, 字段);
                if (项字段组.size() > 1) return 基础结构操作状态::内部不一致;
                if (!项字段组.empty()) 删除字段组.push_back(项字段组.front().编码);
            }
        }
        for (const auto& 持有 : 全局基础数据集.查询字段(
            实例概念节点, 动态特征项字段)) {
            const auto* 项节点 = std::get_if<稳定编码>(&持有.内容);
            if (!项节点) return 基础结构操作状态::内部不一致;
            删除字段组.push_back(持有.编码);
            删除节点组.push_back(*项节点);
            for (const auto 字段 : std::array{
                节点类型字段, 顺序字段, 二次特征类型概念字段,
                动态特征准确结果字段, 动态特征结果值域字段}) {
                const auto 项字段组 = 全局基础数据集.查询字段(*项节点, 字段);
                if (项字段组.size() != 1) return 基础结构操作状态::内部不一致;
                删除字段组.push_back(项字段组.front().编码);
            }
            for (const auto 字段 : {前来源状态字段, 后来源状态字段}) {
                const auto 项字段组 = 全局基础数据集.查询字段(*项节点, 字段);
                if (项字段组.size() > 1) return 基础结构操作状态::内部不一致;
                if (!项字段组.empty()) 删除字段组.push_back(项字段组.front().编码);
            }
        }
        for (const auto 字段 : {节点类型字段, 对应动态字段}) {
            const auto 字段组 = 全局基础数据集.查询字段(实例概念节点, 字段);
            if (字段组.size() != 1) return 基础结构操作状态::内部不一致;
            删除字段组.push_back(字段组.front().编码);
        }
        const auto 类别字段组 = 全局基础数据集.查询字段(实例概念节点, 定义类别字段);
        if (类别字段组.size() > 1) return 基础结构操作状态::内部不一致;
        if (!类别字段组.empty()) 删除字段组.push_back(类别字段组.front().编码);
        std::sort(删除关系组.begin(), 删除关系组.end());
        删除关系组.erase(std::unique(删除关系组.begin(), 删除关系组.end()), 删除关系组.end());
        const auto 删除结果 = 全局基础数据集.原子删除节点结构(删除节点组, 删除字段组, 删除关系组);
        if (删除结果 == 基础结构操作状态::引用仍存在) return 删除结果;
        if (删除结果 != 基础结构操作状态::已完成)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"删除实例动态概念", L"完整结构删除失败。");
        return 删除结果;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"删除实例动态概念", L"收集或删除概念结构发生工程异常。");
    }
}

动态概念聚合结果 概念_动态类::聚合共同动态概念(
    const std::vector<稳定编码>& 来源概念组) noexcept {
    动态概念聚合结果 结果;
    try {
        std::lock_guard 锁(动态概念图互斥);
        if (!结构仍存在()) return 结果;
        auto 来源 = 来源概念组;
        排序去重(来源);
        if (来源.size() < 2) {
            结果.状态 = 动态概念操作状态::来源不足;
            return 结果;
        }
        std::vector<std::vector<动态概念状态项>> 来源变化组;
        std::vector<std::vector<动态概念特征项>> 来源特征组;
        for (const auto 来源概念 : 来源) {
            if(读取唯一I64字段(来源概念,定义类别字段)==static_cast<std::int64_t>(动态概念定义类别::动作)){
                结果.状态=动态概念操作状态::概念不存在;return 结果;
            }
            const auto 信息 = 获取动态概念(来源概念);
            if (!信息 || 信息->定义类别 != 动态概念定义类别::变化) {
                结果.状态 = 动态概念操作状态::概念不存在;
                return 结果;
            }
            if (信息->动态特征组.empty()) {
                结果.状态 = 动态概念操作状态::状态不足;
                return 结果;
            }
            if (信息->主体范围) return {动态概念操作状态::入口拒绝}; // 实例聚合不得抹掉显式角色范围。
            来源变化组.push_back(信息->状态变化组);
            来源特征组.push_back(信息->动态特征组);
        }
        const auto 数量 = 来源变化组.front().size();
        if (数量 == 0) {
            结果.状态 = 动态概念操作状态::无共同点;
            return 结果;
        }
        for (const auto& 变化组 : 来源变化组) {
            if (变化组.size() != 数量) {
                结果.状态 = 动态概念操作状态::无共同点;
                return 结果;
            }
        }
        const auto 合入共同值域 = [&](std::optional<稳定编码>& 当前, std::optional<稳定编码> 项) {
            if (!当前 || !项) {
                当前.reset();
                return true;
            }
            当前 = 共同上位特征概念(*当前, *项, 特征概念服务_);
            return 当前.has_value();
        };
        for (std::size_t 位置 = 0; 位置 < 数量; ++位置) {
            auto 共同项 = 来源变化组.front()[位置];
            for (std::size_t i = 1; i < 来源变化组.size(); ++i) {
                const auto& 项 = 来源变化组[i][位置];
                if (项.特征类型概念节点 != 共同项.特征类型概念节点
                    || !合入共同值域(共同项.前值域概念节点, 项.前值域概念节点)
                    || !合入共同值域(共同项.后值域概念节点, 项.后值域概念节点)) {
                    结果.共同状态变化组.clear();
                    结果.状态 = 动态概念操作状态::无共同点;
                    return 结果;
                }
                if (项.相对纳秒 != 共同项.相对纳秒) 共同项.相对纳秒.reset();
            }
            结果.共同状态变化组.push_back(共同项);
        }
        const auto 共同动态特征 = 聚合动态特征组(
            来源特征组, 二次特征概念服务_);
        if (!共同动态特征) {
            结果.状态 = 动态概念操作状态::无共同点;
            return 结果;
        }
        结果.共同动态特征组 = *共同动态特征;

        std::optional<稳定编码> 聚合节点;
        for (const auto& 组织关系 : 全局基础数据集.查询源关系(
            动态概念图根节点, 基础外部关系类型::父子)) {
            if (组织关系.角色或顺序 != 组织归属关系角色) continue;
            if(读取唯一I64字段(组织关系.目标节点,定义类别字段)==static_cast<std::int64_t>(动态概念定义类别::动作))continue;
            const auto 已有 = 获取动态概念(组织关系.目标节点);
            if (已有 && !已有->主体范围 && 已有->种类 == 动态概念种类::聚合
                && 已有->状态变化组 == 结果.共同状态变化组
                && 已有->动态特征组 == 结果.共同动态特征组) {
                if (聚合节点) {
                    结果.状态 = 动态概念操作状态::结构不一致;
                    return 结果;
                }
                聚合节点 = 组织关系.目标节点;
            }
        }

        bool 新建 = false;
        std::optional<std::vector<已建状态项>> 新建状态项组;
        std::optional<std::vector<已建动态特征项>> 新建特征项组;
        std::optional<稳定编码> 新建类型字段;
        std::optional<稳定编码> 新建组织关系;
        std::optional<稳定编码> 新建根关系;
        if (!聚合节点) {
            新建状态项组 = 建立状态项组(结果.共同状态变化组);
            if (!新建状态项组) {
                结果.状态 = 动态概念操作状态::资源失败;
                return 结果;
            }
            新建特征项组 = 建立动态特征项组(结果.共同动态特征组);
            if (!新建特征项组) {
                清理状态项组(*新建状态项组);
                结果.状态 = 动态概念操作状态::资源失败;
                return 结果;
            }
            const auto 节点 = 全局基础数据集.新建节点();
            bool 完整 = 有效(节点);
            if (完整) {
                const auto 字段 = 全局基础数据集.添加字段节点(
                    节点, 节点类型字段, 聚合动态概念节点类型);
                if (有效(字段)) 新建类型字段 = 字段;
                else 完整 = false;
            }
            for (auto& 项 : *新建状态项组) {
                if (!完整) break;
                const auto 字段 = 全局基础数据集.添加字段节点(
                    节点, 状态变化项字段, 项.节点);
                if (!有效(字段)) {
                    完整 = false;
                    break;
                }
                项.持有字段 = 字段;
            }
            for (auto& 项 : *新建特征项组) {
                if (!完整) break;
                const auto 字段 = 全局基础数据集.添加字段节点(
                    节点, 动态特征项字段, 项.节点);
                if (!有效(字段)) {
                    完整 = false;
                    break;
                }
                项.持有字段 = 字段;
            }
            if (完整) {
                const auto 关系 = 全局基础数据集.添加关系(
                    动态概念图根节点, 节点,
                    基础外部关系类型::父子, 组织归属关系角色);
                if (有效(关系)) 新建组织关系 = 关系;
                else 完整 = false;
            }
            if (完整) {
                // 新聚合以动态根为直接上位（v0.2 §10.5）。
                const auto 动态根 = 登记动态根();
                const auto 关系 = 动态根 ? 全局基础数据集.添加关系(
                    *动态根, 节点,
                    基础外部关系类型::父子, 概念上下位关系角色) : 稳定编码{};
                if (有效(关系)) 新建根关系 = 关系;
                else 完整 = false;
            }
            if (!完整) {
                if (新建根关系) (void)全局基础数据集.删除关系(*新建根关系);
                if (新建组织关系) {
                    (void)全局基础数据集.删除关系(*新建组织关系);
                }
                if (新建类型字段) {
                    (void)全局基础数据集.删除字段(*新建类型字段);
                }
                清理动态特征项组(*新建特征项组);
                清理状态项组(*新建状态项组);
                if (有效(节点)) (void)全局基础数据集.删除节点(节点);
                结果.状态 = 动态概念操作状态::资源失败;
                return 结果;
            }
            聚合节点 = 节点;
            新建 = true;
        }

        std::vector<稳定编码> 本次新增关系;
        const auto 回滚新增聚合 = [&]() noexcept {
            for (auto 关系 = 本次新增关系.rbegin();
                关系 != 本次新增关系.rend(); ++关系) {
                (void)全局基础数据集.删除关系(*关系);
            }
            if (!新建) return;
            if (新建根关系) (void)全局基础数据集.删除关系(*新建根关系);
            if (新建组织关系) {
                (void)全局基础数据集.删除关系(*新建组织关系);
            }
            if (新建类型字段) {
                (void)全局基础数据集.删除字段(*新建类型字段);
            }
            if (新建特征项组) 清理动态特征项组(*新建特征项组);
            if (新建状态项组) 清理状态项组(*新建状态项组);
            if (聚合节点) (void)全局基础数据集.删除节点(*聚合节点);
        };

        const auto 聚合读回 = 获取动态概念(*聚合节点);
        if (!聚合读回
            || 聚合读回->状态变化组 != 结果.共同状态变化组
            || 聚合读回->动态特征组 != 结果.共同动态特征组) {
            回滚新增聚合();
            结果.状态 = 动态概念操作状态::结构不一致;
            结果.聚合概念节点.reset();
            return 结果;
        }
        for (const auto 来源概念 : 来源) {
            if (来源概念 == *聚合节点) continue;
            bool 已存在 = false;
            for (const auto& 关系 : 查询概念关系(*聚合节点, false)) {
                if (关系.目标节点 == 来源概念) {
                    已存在 = true;
                    break;
                }
            }
            if (已存在) continue;
            const auto 来源信息 = 获取动态概念(来源概念);
            const bool 会成环 = 向下可达(来源概念, *聚合节点);
            if (!来源信息
                || !状态变化可由上位包含(
                    结果.共同状态变化组, 来源信息->状态变化组,
                    特征概念服务_)
                || !动态特征可由上位包含(
                    结果.共同动态特征组, 来源信息->动态特征组,
                    特征概念服务_)
                || 会成环) {
                回滚新增聚合();
                结果.状态 = 会成环
                    ? 动态概念操作状态::会形成环
                    : 动态概念操作状态::层级不成立;
                return 结果;
            }
            const auto 关系 = 全局基础数据集.添加关系(
                *聚合节点, 来源概念,
                基础外部关系类型::父子, 概念上下位关系角色);
            if (!有效(关系)) {
                回滚新增聚合();
                结果.状态 = 动态概念操作状态::资源失败;
                return 结果;
            }
            本次新增关系.push_back(关系);
        }
        // 全部“聚合→来源”边成功后删除被覆盖的“动态根→来源”冗余边（7110 口径，v0.2 §10.5）。
        for (const auto 来源概念 : 来源)
            if (来源概念 != *聚合节点) 删除被覆盖动态根边(来源概念);
        结果.状态 = 新建
            ? 动态概念操作状态::已建立
            : 动态概念操作状态::已复用;
        结果.聚合概念节点 = *聚合节点;
        return 结果;
    } catch (...) {
        结果.状态 = 动态概念操作状态::资源失败;
        return 结果;
    }
}

动态概念包含结果 概念_动态类::判断动态概念包含(
    稳定编码 上位概念节点,
    稳定编码 下位概念节点) const noexcept {
    动态概念包含结果 结果;
    try {
        // 比较使用各自公开读回的值，不持本域锁调用会重读的动作getter。
        if (!有效(上位概念节点) || !有效(下位概念节点)) return 结果;
        const auto 上位 = 获取动态概念(上位概念节点);
        const auto 下位 = 获取动态概念(下位概念节点);
        if (!上位 || !下位) {
            结果.状态 = 动态概念操作状态::概念不存在;
            return 结果;
        }
        if (上位->定义类别 != 下位->定义类别) {
            结果.状态 = 动态概念操作状态::层级不成立;
            return 结果;
        }
        if (上位->定义类别 == 动态概念定义类别::动作) {
            结果.包含 = 上位->动作定义 && 下位->动作定义 && 动作同义(*上位->动作定义,*下位->动作定义);
            结果.状态 = 动态概念操作状态::已判断;
            return 结果;
        }
        结果.包含 = (!上位->主体范围 || 上位->主体范围 == 下位->主体范围)
            && 状态变化可由上位包含(
                上位->状态变化组, 下位->状态变化组, 特征概念服务_)
            && 动态特征可由上位包含(
                上位->动态特征组, 下位->动态特征组, 特征概念服务_);
        结果.状态 = 动态概念操作状态::已判断;
        return 结果;
    } catch (...) {
        结果.状态 = 动态概念操作状态::资源失败;
        结果.包含.reset();
        return 结果;
    }
}

std::vector<稳定编码> 概念_动态类::查询全部动态概念() const noexcept {
    std::vector<稳定编码> 结果;
    try {
        std::vector<基础外部关系> 成员;
        std::optional<稳定编码> 动态根;
        {
            std::lock_guard 锁(动态概念图互斥);
            if(!结构仍存在())return 结果;
            动态根=登记动态根();
            成员=全局基础数据集.查询源关系(动态概念图根节点,基础外部关系类型::父子);
        }
        for(const auto& 关系:成员){
            if(关系.角色或顺序!=组织归属关系角色&&关系.角色或顺序!=0)continue;
            if(动态根&&关系.目标节点==*动态根)continue;
            const auto 信息=获取动态概念(关系.目标节点);
            if(!信息){
                if(!节点仍存在(关系.目标节点))continue;
                throw std::runtime_error("dynamic concept root contains incomplete definition");
            }
            if(关系.角色或顺序==组织归属关系角色
                ||信息->定义类别==动态概念定义类别::动作)结果.push_back(关系.目标节点);
        }
        排序去重(结果);
    }catch(const std::exception& e){
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"枚举动态概念",L"概念枚举读取异常。",e.what());
    }catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"枚举动态概念",L"未知工程异常。");}
    return 结果;
}

动态概念操作状态 概念_动态类::保存动态特征(
    稳定编码 概念节点,
    const std::vector<动态概念特征项>& 动态特征组) noexcept {
    try {
        std::lock_guard 锁(动态概念图互斥);
        if (!结构仍存在() || !节点仍存在(概念节点)
            || !动态特征组有效(动态特征组, 二次特征概念服务_)) {
            return 动态概念操作状态::入口拒绝;
        }
        if(读取唯一I64字段(概念节点,定义类别字段)==static_cast<std::int64_t>(动态概念定义类别::动作))
            return 动态概念操作状态::层级不成立;
        const auto 信息 = 获取动态概念(概念节点);
        if (!信息) return 动态概念操作状态::概念不存在;
        if (信息->定义类别 != 动态概念定义类别::变化) return 动态概念操作状态::层级不成立;
        auto 规范组 = 动态特征组;
        std::sort(规范组.begin(), 规范组.end(), [](const auto& 左, const auto& 右) {
            if (左.状态间位置 != 右.状态间位置) {
                return 左.状态间位置 < 右.状态间位置;
            }
            return 左.二次特征类型概念节点.值
                < 右.二次特征类型概念节点.值;
        });
        if (信息->动态特征组 == 规范组) {
            return 动态概念操作状态::无变化;
        }
        // 动态概念定义不在本入口原地改义；已有不同特征必须由上层形成
        // 新概念，而不是覆盖已经发布的概念内容。
        if (!信息->动态特征组.empty()) {
            return 动态概念操作状态::层级不成立;
        }

        auto 已建项 = 建立动态特征项组(规范组);
        if (!已建项) return 动态概念操作状态::资源失败;
        bool 完整 = true;
        for (auto& 项 : *已建项) {
            const auto 字段 = 全局基础数据集.添加字段节点(
                概念节点, 动态特征项字段, 项.节点);
            if (!有效(字段)) {
                完整 = false;
                break;
            }
            项.持有字段 = 字段;
        }
        if (!完整) {
            清理动态特征项组(*已建项);
            return 动态概念操作状态::资源失败;
        }
        const auto 读回 = 获取动态概念(概念节点);
        if (!读回 || 读回->动态特征组 != 规范组) {
            清理动态特征项组(*已建项);
            return 动态概念操作状态::结构不一致;
        }
        return 动态概念操作状态::已更新;
    } catch (...) {
        return 动态概念操作状态::资源失败;
    }
}

std::optional<动态概念信息> 概念_动态类::获取动态概念(
    稳定编码 概念节点) const noexcept {
    for(;;) {
    try {
        std::lock_guard 锁(动态概念图互斥);
        if (!结构仍存在() || !节点仍存在(概念节点)) return std::nullopt;
        const auto 种类 = 读取概念种类(概念节点);
        if (!种类) return std::nullopt;
        const auto 类别字段组 = 全局基础数据集.查询字段(概念节点, 定义类别字段);
        const auto 类别 = 读取唯一I64字段(概念节点, 定义类别字段);
        const auto 根归属组 = 全局基础数据集.查询目标关系(概念节点, 基础外部关系类型::父子);
        if (类别字段组.empty() && std::any_of(根归属组.begin(), 根归属组.end(), [&](const auto& r) {
                return r.源节点 == 动态概念图根节点 && r.角色或顺序 == 0;
            })) throw std::runtime_error("action concept definition category missing");
        if (!类别字段组.empty()) {
            if (!类别 || (*类别 != static_cast<std::int64_t>(动态概念定义类别::动作)
                && *类别 != static_cast<std::int64_t>(动态概念定义类别::变化)))
                throw std::runtime_error("invalid dynamic concept definition category");
            if (*类别 == static_cast<std::int64_t>(动态概念定义类别::动作)) {
                return 读取动作概念材料(概念节点, 特征概念服务_, 二次特征概念服务_,
                    动作存在概念读取_, 动作定义读取方式::普通语义).信息;
            }
        }
        std::optional<稳定编码> 对应动态;
        const auto 对应字段组 = 全局基础数据集.查询字段(概念节点, 对应动态字段);
        if (*种类 == 动态概念种类::实例) {
            if (对应字段组.size() != 1) return std::nullopt;
            const auto* 目标 = std::get_if<稳定编码>(&对应字段组.front().内容);
            if (!目标 || !节点仍存在(*目标)) return std::nullopt;
            对应动态 = *目标;
        } else if (!对应字段组.empty()) return std::nullopt;
        const auto 状态变化 = 读取状态变化组(概念节点, 特征概念服务_);
        if (!状态变化 || 状态变化->empty()) return std::nullopt;
        const auto 动态特征 = 读取动态特征组(
            概念节点, 二次特征概念服务_);
        if (!动态特征) return std::nullopt;
        if (*种类 == 动态概念种类::实例) {
            if (std::any_of(状态变化->begin(), 状态变化->end(),
                    [](const auto& 项) { return !项.相对纳秒; })
                || std::any_of(动态特征->begin(), 动态特征->end(),
                    [](const auto& 项) { return !项.准确结果; })) {
                return std::nullopt;
            }
        }
        std::vector<稳定编码> 上位;
        std::vector<稳定编码> 下位;
        for (const auto& 关系 : 查询概念关系(概念节点, true)) 上位.push_back(关系.源节点);
        for (const auto& 关系 : 查询概念关系(概念节点, false)) 下位.push_back(关系.目标节点);
        排序去重(上位);
        排序去重(下位);
        动态概念信息 信息{概念节点, *种类, 对应动态,
            *状态变化, *动态特征, std::move(上位), std::move(下位)};
        const auto 范围 = 读取可选节点字段(概念节点, 变化主体范围字段);
        if (!范围 || (类别 && !*范围) || (*范围 && (*种类 != 动态概念种类::聚合
            || !动作存在概念读取_ || !动作存在概念读取_->获取存在概念(**范围)))) return std::nullopt;
        信息.主体范围 = *范围;
        信息.名称关系 = 读取动态名称(概念节点);
        return 信息;
    } catch (const 动作类别前提变化&) {
        // 本轮材料已释放；正常变化无固定次数终止出口。
    } catch (const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取动态概念", L"概念结构读取异常。", e.what());
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取动态概念", L"未知工程异常。"); }
    std::this_thread::yield();
    }
}

std::optional<稳定编码> 概念_动态类::读取动态二次特征项身份(
    稳定编码 C,std::int64_t 位置,稳定编码 二次类型) const noexcept {
    try {
        if (!有效(C) || 位置 < 0 || !有效(二次类型)) return {};
        std::lock_guard 锁(动态概念图互斥);
        const auto info = 获取动态概念(C);
        if (!info || info->定义类别 != 动态概念定义类别::变化
            || std::ranges::none_of(info->动态特征组,[&](const auto& x){
                return x.状态间位置 == 位置 && x.二次特征类型概念节点 == 二次类型;
            })) return {};
        std::optional<稳定编码> id;
        for (const auto& f : 全局基础数据集.查询字段(C,动态特征项字段)) {
            const auto* n = std::get_if<稳定编码>(&f.内容);
            if (!n || !有效(*n)) return {};
            if (读取唯一I64字段(*n,顺序字段) != 位置
                || 读取唯一节点字段(*n,二次特征类型概念字段) != 二次类型) continue;
            if (id || 读取唯一节点字段(*n,节点类型字段) != 动态特征项节点类型) return {};
            id = *n;
        }
        return id;
    } catch (...) { return {}; }
}

基础结构操作状态 概念_动态类::读取实例动态二次特征完整保护(
    稳定编码 C,稳定编码 Δ,bool& 是本实例,
    std::vector<动态概念特征项>& 组,
    std::vector<基础联合节点快照>& p) const noexcept {
    using S = 基础结构操作状态;
    try {
        if (!有效(C) || !有效(Δ)) return S::入口拒绝;
        std::lock_guard 锁(动态概念图互斥);
        if (!结构仍存在()) return S::内部不一致;
        auto r = 全局基础数据集.查询节点组完整结构({C});
        if (r.状态 != S::已完成) return r.状态;
        if (r.节点组.size()!=1 || r.节点组.front().查询节点!=C) return S::内部不一致;
        if (!r.节点组.front().快照) return S::节点不存在;
        auto const info = 获取动态概念(C);
        if (!info || info->节点!=C || info->定义类别!=动态概念定义类别::变化) return S::内部不一致;
        std::vector<基础联合节点快照> 结果;
        结果.push_back(std::move(*r.节点组.front().快照));
        std::vector<稳定编码> ids;
        for (auto const& f: 结果.front().结构.字段组) {
            if (f.字段节点!=动态特征项字段) continue;
            auto const* item=std::get_if<稳定编码>(&f.内容);
            if (f.所属节点!=C || !item || !有效(*item) ||
                std::ranges::find(ids,*item)!=ids.end()) return S::内部不一致;
            ids.push_back(*item);
        }
        if (ids.size()!=info->动态特征组.size()) return S::内部不一致;
        std::vector<动态概念特征项> 读取项;
        const bool 本实例 = info->种类==动态概念种类::实例 && info->对应动态节点==Δ;
        if (info->种类==动态概念种类::实例 && !本实例) return S::内部不一致;
        if (本实例) for (auto const id: ids) {
            稳定编码 所属{};
            动态概念特征项 item{};
            std::vector<基础联合节点快照> 片;
            auto const s=读取动态二次特征项保护(id,所属,item,片);
            if (s!=S::已完成) return s;
            if (所属!=C || 片.empty() ||
                std::ranges::find(info->动态特征组,item)==info->动态特征组.end() ||
                std::ranges::find(读取项,item)!=读取项.end()) return S::内部不一致;
            读取项.push_back(item);
            for (auto& x:片) {
                auto const pos=std::ranges::find_if(结果,[&](auto const& old){
                    return old.结构.节点.编码==x.结构.节点.编码;
                });
                if (pos==结果.end()) 结果.push_back(std::move(x));
                else if (pos->结构.节点!=x.结构.节点 || pos->结构.字段组!=x.结构.字段组 || pos->入向字段组!=x.入向字段组 || pos->入向外部关系组!=x.入向外部关系组 || pos->出向外部关系组!=x.出向外部关系组) return S::内部不一致;
            }
        }
        const auto check=全局基础数据集.核验联合节点预期(结果);
        if (check==基础节点组追加状态::资源失败) return S::资源失败;
        if (check!=基础节点组追加状态::已完成) return S::内部不一致;
        是本实例=本实例;
        组=std::move(读取项);
        p=std::move(结果);
        return S::已完成;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (...) { return S::内部不一致; }
}

基础结构操作状态 概念_动态类::读取动态二次特征项保护(
    稳定编码 id,稳定编码& 所属,动态概念特征项& 项,
    std::vector<基础联合节点快照>& 保护) const noexcept {
    using S = 基础结构操作状态;
    try {
        if (!有效(id)) return S::入口拒绝;
        std::lock_guard 锁(动态概念图互斥);
        if (!结构仍存在()) return S::内部不一致;
        std::vector<基础联合节点快照> p;
        const auto 捕获 = [&](稳定编码 n) {
            if (std::ranges::any_of(p,[&](const auto& x){return x.结构.节点.编码 == n;})) return;
            auto batch = 全局基础数据集.查询节点组完整结构({n});
            if (batch.状态 != S::已完成) throw batch.状态;
            if (batch.节点组.size() != 1 || batch.节点组.front().查询节点 != n) throw S::内部不一致;
            if (!batch.节点组.front().快照) throw S::节点不存在;
            p.push_back(std::move(*batch.节点组.front().快照));
        };
        捕获(id);
        if (读取唯一节点字段(id,节点类型字段) != 动态特征项节点类型) return S::入口拒绝;
        std::optional<基础字段关系> link;
        for (const auto& f : p.front().入向字段组) {
            if (f.字段节点 != 动态特征项字段) continue;
            if (link || !有效(f.所属节点) || f.内容 != 基础字段内容{id}) return S::内部不一致;
            link = f;
        }
        if (!link) return S::内部不一致;
        const auto C = link->所属节点;
        捕获(C);
        if (std::ranges::count(p.back().结构.字段组,*link) != 1) return S::内部不一致;
        const auto 序位 = 读取唯一I64字段(id,顺序字段);
        const auto 类型 = 读取唯一节点字段(id,二次特征类型概念字段);
        const auto 信息 = 获取动态概念(C);
        if (!信息 || 信息->定义类别 != 动态概念定义类别::变化 || !序位 || *序位 < 0 || !类型
            || 读取动态二次特征项身份(C,*序位,*类型) != id) return S::内部不一致;
        const auto it = std::ranges::find_if(信息->动态特征组,[&](const auto& x){
            return x.状态间位置 == *序位 && x.二次特征类型概念节点 == *类型;
        });
        if (it == 信息->动态特征组.end()) return S::内部不一致;
        for (const auto n : {std::optional{*类型},std::optional{it->结果值域概念节点},
            it->前来源状态节点,it->后来源状态节点}) if (n) 捕获(*n);
        const auto check = 全局基础数据集.核验联合节点预期(p);
        if (check == 基础节点组追加状态::资源失败) return S::资源失败;
        if (check != 基础节点组追加状态::已完成) return S::内部不一致;
        所属 = C;
        项 = *it;
        保护 = std::move(p);
        return S::已完成;
    } catch (S s) { return s; }
    catch (const std::bad_alloc&) { return S::资源失败; }
    catch (...) { return S::内部不一致; }
}

std::optional<稳定编码> 概念_动态类::读取状态变化项身份(稳定编码 C,std::size_t 顺位) const noexcept {
    try {
        std::lock_guard 锁(动态概念图互斥);
        const auto info = 获取动态概念(C);
        if (!info || info->定义类别 != 动态概念定义类别::变化 || 顺位 >= info->状态变化组.size()) return {};
        std::optional<稳定编码> id;
        for (const auto& f : 全局基础数据集.查询字段(C,状态变化项字段)) {
            const auto* n = std::get_if<稳定编码>(&f.内容);
            if (!n) return {};
            if (读取唯一I64字段(*n,顺序字段) != static_cast<std::int64_t>(顺位)) continue;
            if (id) return {};
            id = *n;
        }
        return id;
    } catch (...) { return {}; }
}

特征概念规则状态 概念_动态类::读取单段变化定义保护(
    稳定编码 C, std::optional<稳定编码>& 主体范围, 动态概念状态项& 变化,
    std::vector<动态概念特征项>& 条件,
    std::vector<基础联合节点快照>& 保护) const noexcept {
    using S = 特征概念规则状态;
    using B = 基础结构操作状态;
    try {
        std::lock_guard 锁(动态概念图互斥);
        if (!结构仍存在()) return S::读取接口未装配;
        auto 定义 = 获取动态概念(C);
        if (!定义 || 定义->节点 != C) return S::值不存在;
        if (定义->定义类别 != 动态概念定义类别::变化 || 定义->状态变化组.size() != 1)
            return S::规则不支持;
        const auto id = 读取状态变化项身份(C, 0);
        if (!id) return S::内部不一致;
        std::vector<基础联合节点快照> 读据;
        稳定编码 宿主{};
        std::size_t 顺位{};
        动态概念状态项 项{};
        const auto r = 读取动态定义项保护(*id, 项, 读据, &宿主, &顺位);
        if (r == B::资源失败) return S::资源失败;
        if (r != B::已完成 || 宿主 != C || 顺位 != 0 || 项 != 定义->状态变化组.front()
            || 读据.empty()) return S::内部不一致;
        for (const auto& 约束 : 定义->动态特征组) {
            if (约束.状态间位置 != 0) return S::规则不支持;
            const auto 子 = 读取动态二次特征项身份(C, 0, 约束.二次特征类型概念节点);
            if (!子) return S::内部不一致;
            动态概念特征项 实读{};
            std::vector<基础联合节点快照> 片;
            const auto s = 读取动态二次特征项保护(*子, 宿主, 实读, 片);
            if (s == B::资源失败) return S::资源失败;
            if (s != B::已完成 || 宿主 != C || 实读 != 约束 || 片.empty()) return S::内部不一致;
            for (auto& p : 片) 读据.push_back(std::move(p));
        }
        主体范围 = 定义->主体范围;
        变化 = 项;
        条件 = std::move(定义->动态特征组);
        保护 = std::move(读据);
        return S::已完成;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::内部不一致; }
}

基础结构操作状态 概念_动态类::读取动态定义项保护(
    稳定编码 id,动态概念状态项& 项,std::vector<基础联合节点快照>& 输出,
    稳定编码* 所属定义,std::size_t* 逻辑顺位) const noexcept {
    using S = 基础结构操作状态;
    try {
        if (!有效(id)) return S::入口拒绝;
        std::lock_guard 锁(动态概念图互斥);
        if (!结构仍存在()) return S::内部不一致;
        std::vector<基础联合节点快照> P;
        const auto 捕获 = [&](稳定编码 n) {
            auto b = 全局基础数据集.查询节点组完整结构({n});
            if (b.状态 != S::已完成) throw b.状态;
            if (b.节点组.size() != 1 || b.节点组.front().查询节点 != n) throw S::内部不一致;
            if (!b.节点组.front().快照) throw S::节点不存在;
            P.push_back(std::move(*b.节点组.front().快照));
        };
        捕获(id);
        if (读取唯一节点字段(id,节点类型字段) != 状态变化项节点类型) return S::入口拒绝;
        std::optional<基础字段关系> 归属;
        for (const auto& f : P.front().入向字段组) {
            if (f.字段节点 != 状态变化项字段) continue;
            if (归属 || !有效(f.所属节点) || f.内容 != 基础字段内容{id}) return S::内部不一致;
            归属 = f;
        }
        if (!归属) return S::内部不一致;
        const auto C = 归属->所属节点;
        捕获(C);
        if (std::ranges::count(P.back().结构.字段组,*归属) != 1) return S::内部不一致;
        const auto 顺序 = 读取唯一I64字段(id,顺序字段);
        const auto 信息 = 获取动态概念(C);
        if (!信息 || 信息->定义类别 != 动态概念定义类别::变化 || !顺序 || *顺序 < 0
            || static_cast<std::size_t>(*顺序) >= 信息->状态变化组.size()) return S::内部不一致;
        if (读取状态变化项身份(C,static_cast<std::size_t>(*顺序)) != id) return S::内部不一致;
        for (const auto n : {信息->状态变化组[*顺序].前值域概念节点,信息->状态变化组[*顺序].后值域概念节点}) {
            if (!n) continue;
            auto d = 特征概念服务_.读取特征概念定义保护(*n);
            if (d.状态 != S::已完成 || d.前提已变化 || !d.信息 || d.预期节点组.empty())
                return d.状态 == S::资源失败 ? S::资源失败 : S::内部不一致;
            P.insert(P.end(),d.预期节点组.begin(),d.预期节点组.end());
        }
        项 = 信息->状态变化组[*顺序];
        if (所属定义) *所属定义 = C;
        if (逻辑顺位) *逻辑顺位 = static_cast<std::size_t>(*顺序);
        输出 = std::move(P);
        return S::已完成;
    } catch (S s) { return s; }
    catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::内部不一致; }
}

bool 概念_动态类::是动态概念节点(稳定编码 节点) const noexcept {
    return 获取动态概念(节点).has_value();
}

namespace {
std::optional<待完善动态概念信息> 解码待完善动态(const 基础联合节点快照& v) {
    const auto C=v.结构.节点.编码;
    if (!有效(待完善动态类型) || !std::ranges::any_of(v.结构.字段组,[](const auto& f){
        return f.字段节点==节点类型字段 && f.内容==基础字段内容{待完善动态类型};
    })) return {};
    待完善动态概念信息 d{C,{},{},{},v};
    bool 类型=false;
    for (const auto& f:v.结构.字段组) {
        if (f.字段节点==定义类别字段) {
            const auto* x=std::get_if<基础值>(&f.内容);
            const auto* kind=x ? std::get_if<std::int64_t>(&x->材料) : nullptr;
            if (!kind || *kind!=static_cast<std::int64_t>(动态概念定义类别::动作) || d.已明示动作)
                throw std::logic_error("invalid pending action category");
            d.已明示动作=true;
            continue;
        }
        const auto* id=std::get_if<稳定编码>(&f.内容);
        if (!id || !有效(*id)) throw std::logic_error("invalid pending dynamic reference");
        if (f.字段节点==节点类型字段 && !类型 && *id==待完善动态类型) 类型=true;
        else if (f.字段节点==待完善动态依据 && !有效(d.来源)) d.来源=*id;
        else if (f.字段节点==待完善动态词条 && !有效(d.词条)) d.词条=*id;
        else if (f.字段节点==名称关系字段 && std::ranges::find(d.名称关系,*id)==d.名称关系.end())
            d.名称关系.push_back(*id);
        else throw std::logic_error("invalid pending dynamic field");
    }
    if (!有效(d.来源) || !有效(d.词条) || v.入向外部关系组.size()!=1)
        throw std::logic_error("pending dynamic evidence incomplete");
    const auto& e=v.入向外部关系组.front();
    if (e.类型!=基础外部关系类型::父子 || e.角色或顺序!=待完善动态归属
        || e.目标节点!=C || e.源节点!=登记动态根()) throw std::logic_error("pending dynamic parent invalid");
    return d;
}
}

std::optional<待完善动态概念信息> 概念_动态类::读取待完善动态概念(稳定编码 C) const {
    if (!有效(C) || !结构已初始化()) return {};
    const auto b=全局基础数据集.查询节点组完整结构({C});
    if (b.状态==基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (b.状态!=基础结构操作状态::已完成 || b.节点组.size()!=1 || b.节点组.front().查询节点!=C)
        throw std::logic_error("pending dynamic read incomplete");
    if (!b.节点组.front().快照) return {};
    return 解码待完善动态(*b.节点组.front().快照);
}

std::optional<待完善动态概念信息> 概念_动态类::按来源读取待完善动态概念(稳定编码 来源) const {
    std::lock_guard 锁(动态概念图互斥);
    if (!有效(来源) || !结构已初始化()) throw std::logic_error("pending dynamic owner unavailable");
    std::optional<待完善动态概念信息> d;
    for (const auto& f:全局基础数据集.查询目标字段(来源,待完善动态依据)) {
        if (d) throw std::logic_error("duplicate pending dynamic");
        d=读取待完善动态概念(f.所属节点);
        if (!d || d->来源!=来源) throw std::logic_error("pending dynamic origin mismatch");
    }
    return d;
}

std::optional<稳定编码> 概念_动态类::按声明读取动作概念(稳定编码 来源) const {
    std::lock_guard 锁(动态概念图互斥);
    if (!有效(来源) || !结构已初始化()) throw std::logic_error("action declaration unavailable");
    std::optional<稳定编码> result;
    for (const auto& f:全局基础数据集.查询目标字段(来源,动作能力字段)) {
        const auto c=获取动态概念(f.所属节点);
        if (!c || !c->动作定义 || c->动作定义->能力定义节点!=来源)
            throw std::logic_error("action declaration mismatch");
        if (c->动作定义->能力类别!=动作能力定义类别::方法能力 || c->动作定义->抽象方法节点) continue;
        if (result) throw std::logic_error("ambiguous action declaration");
        result=c->节点;
    }
    return result;
}

std::optional<稳定编码> 概念_动态类::建立或取得待完善动态概念(稳定编码 来源,稳定编码 W,
    const std::vector<基础联合节点快照>& 保护,bool 已明示动作) {
    std::lock_guard 锁(动态概念图互斥);
    for (auto id:{来源,W}) if (!有效(id) || !std::ranges::any_of(保护,[&](const auto& n){
        return n.结构.节点.编码==id;
    })) throw std::logic_error("unprotected dynamic concept source");
    if (已明示动作 && 按声明读取动作概念(来源)) return {};
    if (auto old=按来源读取待完善动态概念(来源)) {
        if (old->词条!=W || old->已明示动作!=已明示动作) throw std::logic_error("pending dynamic word conflict");
        return old->节点;
    }
    const auto 根=登记动态根();
    if (!根) throw std::logic_error("missing dynamic root");
    基础节点组追加请求 req;
    req.预期联合节点组=保护;
    req.只读预期.节点组={{节点类型字段},{待完善动态类型},{待完善动态依据},{待完善动态词条},{*根}};
    req.窄关系端点组.push_back(*根);
    req.新节点组.push_back({{{节点类型字段,待完善动态类型},{待完善动态依据,来源},{待完善动态词条,W}}});
    if (已明示动作) {
        req.只读预期.节点组.push_back({定义类别字段});
        req.新节点组.front().字段组.push_back({定义类别字段,基础值{static_cast<std::int64_t>(动态概念定义类别::动作)}});
    }
    req.追加外部关系组.push_back({*根,基础组内节点引用{0},基础外部关系类型::父子,待完善动态归属});
    const auto p=全局基础数据集.原子追加节点组(req);
    using S=基础节点组追加状态;
    if (p.状态==S::资源失败) throw std::bad_alloc{};
    if (p.状态==S::预期不符 || p.状态==S::节点不存在 || p.状态==S::引用不存在) return {};
    if (p.状态!=S::已完成 || p.新节点组.size()!=1) throw std::logic_error("dynamic concept publication failed");
    const auto back=按来源读取待完善动态概念(来源);
    if (!back || back->节点!=p.新节点组.front() || back->词条!=W || back->已明示动作!=已明示动作)
        throw std::logic_error("pending dynamic concept readback failed");
    return back->节点;
}

正式概念身份读取结果 概念_动态类::读取正式概念身份保护(稳定编码 节点) const noexcept {
    try {
        // 此口可能由特征owner调用；只使用L1联合快照，不取得动态业务锁。
        if(!结构已初始化())return {正式概念读取状态::依赖未就绪,{}};
        if(!有效(节点))return {};
        const auto 批=全局基础数据集.查询节点组完整结构({节点});
        if(批.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
        if(批.状态!=基础结构操作状态::已完成 || 批.节点组.size()!=1)
            throw std::runtime_error("dynamic concept identity query failed");
        if(!批.节点组.front().快照)return {};
        const auto& 快照=*批.节点组.front().快照;
        std::optional<稳定编码> 类型;
        for(const auto& 字段:快照.结构.字段组)if(字段.字段节点==节点类型字段) {
            const auto* 引用=std::get_if<稳定编码>(&字段.内容);
            if(!引用 || 类型)throw std::logic_error("dynamic concept identity type malformed");
            类型=*引用;
        }
        if (类型==待完善动态类型 && 解码待完善动态(快照))
            return {正式概念读取状态::已读取,正式概念身份保护{节点,{快照},true}};
        if (类型 != 实例动态概念节点类型 && 类型 != 聚合动态概念节点类型) return {};
        return {正式概念读取状态::已读取,正式概念身份保护{节点,{快照}}};
    } catch(const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取动态概念身份",L"动态概念身份读取工程异常。",e.what());
    } catch(...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取动态概念身份",L"未知工程异常。");
    }
}

动作概念定义保护结果 概念_动态类::读取动作概念定义保护(稳定编码 C) const noexcept {
    for(;;) {
    try {
        std::lock_guard 锁(动态概念图互斥);
        if(!节点仍存在(C))return {};
        if (const auto d=读取待完善动态概念(C)) {
            if (!d->已明示动作) return {};
            return {动作概念定义保护状态::待完善,{}, {d->快照}};
        }
        const auto 材料 = 读取动作概念材料(C, 特征概念服务_, 二次特征概念服务_, 动作存在概念读取_);
        std::set<稳定编码> 身份{C,动态概念图根节点,节点类型字段,聚合动态概念节点类型};
        for(const auto* f:动作字段组())身份.insert(*f);
        const auto 局部=全局基础数据集.查询完整节点结构(C);
        if(!局部.结构)throw std::runtime_error("action concept protection node unavailable");
        for(const auto& f:局部.结构->字段组) {
            身份.insert(f.字段节点);
            if (const auto* ref = std::get_if<稳定编码>(&f.内容)) 身份.insert(*ref);
        }
        for (const auto& n : 材料.类别保护组) 身份.erase(n.结构.节点.编码);
        const std::vector<稳定编码> 请求{身份.begin(),身份.end()};
        const auto 读=全局基础数据集.查询节点组完整结构(请求);
        if(读.状态!=基础结构操作状态::已完成||读.节点组.size()!=请求.size())
            throw std::runtime_error("action concept protection capture failed");
        动作概念定义保护结果 结果;
        结果.完整保护组 = 材料.类别保护组;
        for(const auto& n:读.节点组) {
            if(!n.快照)throw std::runtime_error("action concept protection snapshot missing");
            合并动作类别保护(结果.完整保护组, {*n.快照});
        }
        // 概念本域由owner锁稳定读取，外域保护沿owner读回交L1；不再追加尾部整DTO/全集互证。
        for (const auto& edge:局部.结构->字段组) if (edge.字段节点==本能声明字段) {
            const auto* id=std::get_if<稳定编码>(&edge.内容);
            auto& links=结果.本能声明方法组;
            if (!id || !有效(*id) || std::ranges::find(links,*id)!=links.end())
                throw std::logic_error("invalid declared action link");
            links.push_back(*id);
        }
        结果.状态=动作概念定义保护状态::已读取;结果.信息=材料.信息;
        return 结果;
    } catch (const 动作类别前提变化&) {
    } catch(const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取动作概念定义保护",L"正式动作概念保护读取异常。",e.what());
    } catch(...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取动作概念定义保护",L"未知工程异常。");
    }
    std::this_thread::yield();
    }
}

bool 概念_动态类::是实例动态概念节点(稳定编码 节点) const noexcept {
    const auto 信息 = 获取动态概念(节点);
    return 信息 && 信息->种类 == 动态概念种类::实例;
}

bool 概念_动态类::是聚合动态概念节点(稳定编码 节点) const noexcept {
    const auto 信息 = 获取动态概念(节点);
    return 信息 && 信息->种类 == 动态概念种类::聚合;
}

基础节点组追加状态 概念_动态类::判断登记上位动态概念保护(
    稳定编码 下,稳定编码 上,bool& 匹配,std::vector<基础联合节点快照>& 保护) const noexcept {
    using S = 基础节点组追加状态;
    using Q = 基础结构操作状态;
    try {
        if (!有效(下) || !有效(上)) return S::入口拒绝;
        std::lock_guard 锁(动态概念图互斥);
        if (!结构仍存在()) return S::内部不一致;
        const auto 根 = 登记动态根();
        if (!根) return S::内部不一致;
        const auto 低项 = 获取动态概念(下);
        if (!低项) return 节点仍存在(下) ? S::入口拒绝 : S::节点不存在;
        if (上 != *根) {
            const auto 高项 = 获取动态概念(上);
            if (!高项) return 节点仍存在(上) ? S::入口拒绝 : S::节点不存在;
            if (低项->定义类别 != 高项->定义类别) return S::入口拒绝;
        }
        // 动作概念的公开投影不提供上位组；不把空投影视作否定。
        if (低项->定义类别 != 动态概念定义类别::变化) return S::入口拒绝;
        const std::set<稳定编码> ids{下,上,*根,动态概念图根节点,节点类型字段,实例动态概念节点类型,
            聚合动态概念节点类型,定义类别字段,动态根概念节点类型,动态语义根字段};
        auto batch = 全局基础数据集.查询节点组完整结构({ids.begin(),ids.end()});
        if (batch.状态 != Q::已完成)
            return batch.状态 == Q::资源失败 ? S::资源失败 : S::内部不一致;
        if (batch.节点组.size() != ids.size()) return S::内部不一致;
        std::vector<基础联合节点快照> proof;
        for (auto& i : batch.节点组) {
            if (!i.快照) return S::节点不存在;
            proof.push_back(std::move(*i.快照));
        }
        const auto 低 = std::ranges::find_if(proof,[&](const auto& p) { return p.结构.节点.编码 == 下; });
        const auto 高 = std::ranges::find_if(proof,[&](const auto& p) { return p.结构.节点.编码 == 上; });
        if (低 == proof.end() || 高 == proof.end()) return S::内部不一致;
        const auto 此边 = [&](const 基础外部关系& x) {
            return x.类型 == 基础外部关系类型::父子 && x.角色或顺序 == 概念上下位关系角色
                && x.源节点 == 上 && x.目标节点 == 下;
        };
        const auto 入 = std::ranges::count_if(低->入向外部关系组,此边);
        const auto 出 = std::ranges::count_if(高->出向外部关系组,此边);
        if (入 != 出 || 入 > 1 || (入 != 0 && 上 == 下)) return S::内部不一致;
        if (登记动态根() != 根 || 获取动态概念(下) != 低项
            || (std::ranges::find(低项->上位概念组,上) != 低项->上位概念组.end()) != (入 == 1))
            return S::预期不符;
        const auto check = 全局基础数据集.核验联合节点预期(proof);
        if (check == 基础节点组追加状态::资源失败) return S::资源失败;
        if (check != 基础节点组追加状态::已完成) return S::预期不符;
        匹配 = 入 == 1;
        保护 = std::move(proof);
        return S::已完成;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (...) { return S::内部不一致; }
}

std::vector<稳定编码> 概念_动态类::查询上位动态概念(
    稳定编码 概念节点) const noexcept {
    const auto 信息 = 获取动态概念(概念节点);
    return 信息 ? 信息->上位概念组 : std::vector<稳定编码>{};
}

std::vector<稳定编码> 概念_动态类::查询下位动态概念(
    稳定编码 概念节点) const noexcept {
    const auto 信息 = 获取动态概念(概念节点);
    return 信息 ? 信息->下位概念组 : std::vector<稳定编码>{};
}


基础片段封存结果 概念_动态类::封存建立名称参与(
    const 基础节点组追加请求& 名称请求, std::size_t 名称槽, 稳定编码 概念) const {
    std::lock_guard 锁(动态概念图互斥);
    auto 请求 = 名称请求;
    const auto 读取 = 全局基础数据集.查询节点组完整结构({概念});
    if (读取.状态 == 基础结构操作状态::资源失败)
        return {基础节点组追加状态::资源失败, {}};
    if (读取.状态 == 基础结构操作状态::节点不存在
        || (读取.状态 == 基础结构操作状态::已完成 && 读取.节点组.size() == 1
            && !读取.节点组.front().快照)) return {基础节点组追加状态::节点不存在, {}};
    if (读取.状态 != 基础结构操作状态::已完成 || 读取.节点组.size() != 1)
        throw std::logic_error("concept name publication host read failed");
    const auto& 当前=*读取.节点组.front().快照;
    const auto 前=std::ranges::find_if(请求.预期联合节点组,[&](const auto& x){return x.结构.节点.编码==概念;});
    if (前==请求.预期联合节点组.end()) 请求.预期联合节点组.push_back(当前);
    else if (前->结构.节点!=当前.结构.节点 || 前->结构.字段组!=当前.结构.字段组
        || 前->入向字段组!=当前.入向字段组 || 前->入向外部关系组!=当前.入向外部关系组
        || 前->出向外部关系组!=当前.出向外部关系组) return {基础节点组追加状态::预期不符,{}};
    请求.追加字段组.push_back({概念, 名称关系字段, 基础组内节点引用{名称槽}});
    return 全局基础数据集.封存原子追加片段(请求);
}

基础片段封存结果 概念_动态类::封存删除名称参与(稳定编码 概念, 稳定编码 名称) const {
    std::lock_guard 锁(动态概念图互斥);
    const auto 读取 = 全局基础数据集.查询节点组完整结构({概念, 名称});
    if (读取.状态 == 基础结构操作状态::资源失败)
        return {基础节点组追加状态::资源失败, {}};
    if (读取.状态 == 基础结构操作状态::节点不存在)
        return {基础节点组追加状态::节点不存在, {}};
    if (读取.状态 != 基础结构操作状态::已完成 || 读取.节点组.size() != 2)
        throw std::logic_error("concept name removal host read failed");
    基础节点组追加请求 请求;
    for (const auto& 项 : 读取.节点组) {
        if (!项.快照) return {基础节点组追加状态::节点不存在, {}};
        请求.预期联合节点组.push_back(*项.快照);
        if (项.查询节点 != 概念) continue;
        for (const auto& 字段 : 项.快照->结构.字段组)
            if (字段.字段节点 == 名称关系字段
                && std::get<稳定编码>(字段.内容) == 名称)
                请求.删除字段关系组.push_back(字段.编码);
    }
    if (请求.删除字段关系组.size() != 1)
        throw std::logic_error("concept name removal requires its current backlink");
    return 全局基础数据集.封存原子追加片段(请求);
}
} // namespace 海中鱼巣
