#include "概念_名称关系类.h"

#include "新_词类.h"
#include "新_存在类.h"
#include "概念_存在类.h"
#include "概念_特征类.h"
#include "概念_动态类.h"
#include "../核心/基础数据集.持久运行包.h"
#include "../核心/容错检查.h"

#include <algorithm>
#include <array>
#include <map>
#include <mutex>
#include <new>
#include <ranges>
#include <set>
#include <stdexcept>
#include <tuple>
#include <thread>
#include <utility>

namespace 海中鱼巣 {

稳定编码 概念名称关系根节点{};

namespace {

std::recursive_mutex 概念名称关系互斥;

稳定编码 节点类型字段{};
稳定编码 名称关系根类型{};
稳定编码 名称关系节点类型{};
稳定编码 被命名概念字段{};
稳定编码 目标词条字段{};
std::array<稳定编码, 3> 指代名称键{};
constexpr std::array 指代名称暖结构标记{
    std::string_view{"HY-Ego/普通应用暖装配/指代名称/角色/v1"},
    std::string_view{"HY-Ego/普通应用暖装配/指代名称/语言/v1"},
    std::string_view{"HY-Ego/普通应用暖装配/指代名称/来源/v1"},
};
static_assert(指代名称暖结构标记.size() == 3);
std::array<稳定编码, 3> 指代名称待核验键{};
constexpr std::size_t 角色键 = 0, 语言键 = 1, 来源键 = 2;

constexpr std::array 名称结构键组{
    &节点类型字段, &名称关系根类型, &名称关系节点类型, &被命名概念字段, &目标词条字段
};
constexpr std::array<std::string_view, 名称结构键组.size()> 名称结构标记组{
    "HY-Ego/2210/名称关系结构/节点类型字段/v1",
    "HY-Ego/2210/名称关系结构/名称关系根类型/v1",
    "HY-Ego/2210/名称关系结构/名称关系节点类型/v1",
    "HY-Ego/2210/名称关系结构/被命名概念字段/v1",
    "HY-Ego/2210/名称关系结构/目标词条字段/v1"
};
const 概念_名称关系类* 名称恢复所有者 = nullptr;

bool 名称结构自键相符(const 基础节点结构& 结构, std::string_view 标记) {
    if (结构.字段组.size() != 1) return false;
    const auto& 字段 = 结构.字段组.front();
    const auto* 直接值 = std::get_if<基础值>(&字段.内容);
    const auto* 字符串 = 直接值 ? std::get_if<std::string>(&直接值->材料) : nullptr;
    return 字段.所属节点 == 结构.节点.编码 && 字段.字段节点 == 结构.节点.编码
        && 字符串 && *字符串 == 标记;
}

bool 指代名称暖键可识别(const 基础节点结构& 结构, std::string_view 标记) noexcept {
    if (结构.字段组.empty()) return true;
    if (结构.字段组.size() != 1) return false;
    const auto& 字段 = 结构.字段组.front();
    const auto* 值 = std::get_if<基础值>(&字段.内容);
    const auto* 文本 = 值 ? std::get_if<std::string>(&值->材料) : nullptr;
    return 字段.所属节点 == 结构.节点.编码 && 字段.字段节点 == 结构.节点.编码
        && 文本 && *文本 == 标记;
}

指代名称读取状态 指代名称键状态() {
    using 状态 = 指代名称读取状态;
    if (std::all_of(指代名称键.begin(), 指代名称键.end(),
        [](稳定编码 值) { return !有效(值); }))
        return 状态::依赖缺失;
    std::set<稳定编码> 身份;
    for (std::size_t i = 0; i < 指代名称键.size(); ++i) {
        const auto 键 = 指代名称键[i];
        if (!有效(键) || !身份.insert(键).second) return 状态::结构不一致;
        const auto 读取 = 全局基础数据集.查询完整节点结构(键);
        if (读取.状态 == 基础结构操作状态::资源失败)
            return 状态::资源失败;
        if (读取.状态 != 基础结构操作状态::已完成
            || !读取.结构 || !指代名称暖键可识别(*读取.结构, 指代名称暖结构标记[i]))
            return 状态::结构不一致;
    }
    return 状态::已读取;
}

bool 节点仍存在(稳定编码 节点) noexcept {
    return 有效(节点) && 全局基础数据集.查询节点(节点).has_value();
}

std::optional<稳定编码> 读取唯一节点字段(
    稳定编码 节点, 稳定编码 字段) {
    const auto 字段组 = 全局基础数据集.查询字段(节点, 字段);
    if (字段组.size() != 1) return std::nullopt;
    const auto* 目标 = std::get_if<稳定编码>(&字段组.front().内容);
    return 目标 ? std::optional<稳定编码>{*目标} : std::nullopt;
}

bool 有唯一父节点(稳定编码 节点, 稳定编码 父节点) {
    const auto 关系组 = 全局基础数据集.查询目标关系(
        节点, 基础外部关系类型::父子);
    return 关系组.size() == 1
        && 关系组.front().源节点 == 父节点
        && 关系组.front().角色或顺序 == 0;
}

bool 类型为(稳定编码 节点, 稳定编码 类型) {
    const auto 实际类型 = 读取唯一节点字段(节点, 节点类型字段);
    return 实际类型 && *实际类型 == 类型;
}

bool 结构句柄完整() noexcept {
    const std::array 节点组{
        自然语言组织根节点, 概念名称关系根节点, 节点类型字段,
        名称关系根类型, 名称关系节点类型, 被命名概念字段,
        目标词条字段};
    return std::all_of(节点组.begin(), 节点组.end(), 有效);
}

bool 结构仍存在() {
    if (!结构句柄完整()) return false;
    const std::vector<稳定编码> 节点组{
        自然语言组织根节点, 概念名称关系根节点, 节点类型字段,
        名称关系根类型, 名称关系节点类型, 被命名概念字段,
        目标词条字段};
    return std::all_of(节点组.begin(), 节点组.end(), 节点仍存在)
        && 类型为(概念名称关系根节点, 名称关系根类型)
        && 有唯一父节点(概念名称关系根节点, 自然语言组织根节点);
}

enum class 概念类别 : std::uint8_t {
    特征 = 1,
    存在 = 2,
    信息定义 = 3,
    特征类别根 = 4,
    动态 = 5
};
struct 名称正式读取上下文;
正式结构概念结果 读取名称用正式定义(稳定编码,
    const 概念_存在类&,名称正式读取上下文*);

std::optional<概念类别> 识别概念类别(
    稳定编码 概念节点,
    const 概念_特征类& 特征概念服务,
    const 概念_存在类& 存在概念服务, const 概念_动态类& 动态概念服务,名称正式读取上下文* 上下文=nullptr) {
    if (动态概念服务.获取动态概念(概念节点)) return 概念类别::动态;
    const bool 是存在 = 存在概念服务.是存在概念节点(概念节点);
    const bool 是特征 = 特征概念服务.是特征概念节点(概念节点)
        || (!是存在 && 特征概念服务.是待完善特征概念节点(概念节点));
    // 类别根不具有FT值域；其owner证明独立于存在结构schema是否就绪。
    if(!是特征&&!是存在) {
        const auto 根=特征概念服务.读取特征类别根概念保护();
        if(根.状态==正式概念读取状态::已读取&&根.信息&&根.信息->节点==概念节点)
            return 概念类别::特征类别根;
        if(根.状态==正式概念读取状态::前提已变化)return std::nullopt;
        using S = 待完善存在概念状态;
        const auto 待完善 = 存在概念服务.读取待完善存在概念(概念节点);
        if (待完善.状态 == S::资源失败) throw std::bad_alloc{};
        if (待完善.状态 == S::结构不一致) throw std::logic_error("pending existence name target invalid");
        if (待完善.状态 == S::已读取 && 待完善.信息) return 概念类别::存在;
        if (待完善.状态 == S::前提已变化) return std::nullopt;
    }
    const auto 正式定义 = 读取名称用正式定义(概念节点,存在概念服务,上下文);
    if (!是特征 && !是存在 && (正式定义.状态 == 正式结构操作状态::前提已变化
        || 正式定义.状态 == 正式结构操作状态::依赖未就绪)) return std::nullopt;
    const bool 是信息定义 = 正式定义.状态 == 正式结构操作状态::已读取 && 正式定义.信息.has_value();
    if (static_cast<unsigned>(是特征) + static_cast<unsigned>(是存在)
            + static_cast<unsigned>(是信息定义) > 1)
        throw std::logic_error("concept identity shapes overlap");
    if (是特征) return 概念类别::特征;
    if (是存在) return 概念类别::存在;
    if (是信息定义) return 概念类别::信息定义;
    return std::nullopt;
}

std::optional<概念名称关系信息> 读取关系端点(
    稳定编码 节点,
    const 新_词类& 词服务,
    const 概念_特征类& 特征概念服务,
    const 概念_存在类& 存在概念服务, const 概念_动态类& 动态概念服务,名称正式读取上下文* 上下文=nullptr) {
    if (!节点仍存在(节点) || !类型为(节点, 名称关系节点类型)
        || !有唯一父节点(节点, 概念名称关系根节点)) {
        return std::nullopt;
    }
    const auto 概念节点 = 读取唯一节点字段(节点, 被命名概念字段);
    const auto 词条节点 = 读取唯一节点字段(节点, 目标词条字段);
    if (!概念节点 || !词条节点
        || !识别概念类别(
            *概念节点, 特征概念服务, 存在概念服务, 动态概念服务,上下文)
        || !词服务.是词条节点(*词条节点)) {
        return std::nullopt;
    }
    return 概念名称关系信息{节点, *概念节点, *词条节点};
}

bool 概念持有关系(
    const 概念名称关系信息& 信息,
    const 概念_特征类& 特征概念服务,
    const 概念_存在类& 存在概念服务, const 概念_动态类& 动态概念服务,名称正式读取上下文* 上下文=nullptr) {
    std::vector<稳定编码> 关系组;
    if (const auto 特征 = 特征概念服务.获取特征概念(信息.概念节点)) {
        关系组 = 特征->名称关系;
    } else if (const auto 存在 = 存在概念服务.获取存在概念(信息.概念节点)) {
        关系组 = 存在->名称关系;
    } else if (const auto 动态 = 动态概念服务.获取动态概念(信息.概念节点)) {
        关系组 = 动态->名称关系;
    } else if (特征概念服务.是待完善特征概念节点(信息.概念节点)) {
        const auto 待完善 = 特征概念服务.按节点读取待完善特征概念(信息.概念节点);
        if (!待完善.信息 || 待完善.信息->已完善) return false;
        关系组 = 待完善.信息->名称关系;
    } else {
        using S = 待完善存在概念状态;
        const auto 待完善 = 存在概念服务.读取待完善存在概念(信息.概念节点);
        if (待完善.状态 == S::资源失败) throw std::bad_alloc{};
        if (待完善.状态 == S::结构不一致) throw std::logic_error("pending existence name holder invalid");
        if (待完善.状态 == S::前提已变化) return false;
        if (待完善.状态 == S::已读取 && 待完善.信息)
            return std::count(待完善.信息->名称关系.begin(), 待完善.信息->名称关系.end(), 信息.节点) == 1;
        const auto 根=特征概念服务.读取特征类别根概念保护();
        if(根.状态==正式概念读取状态::前提已变化)return false;
        if(根.状态==正式概念读取状态::已读取&&根.信息&&根.信息->节点==信息.概念节点)
            return std::count(根.信息->名称关系.begin(),根.信息->名称关系.end(),信息.节点)==1;
        const auto 正式定义 = 读取名称用正式定义(信息.概念节点,存在概念服务,上下文);
        if (正式定义.状态 != 正式结构操作状态::已读取 || !正式定义.信息) return false;
        关系组 = 正式定义.信息->名称关系;
    }
    return std::count(关系组.begin(), 关系组.end(), 信息.节点) == 1;
}

// 名称端点或持有核对未通过时，区分读取期间发生并发变化（读取漂移）与名称结构确实不一致：
// 全集核验逐项读取概念与正式定义时不持有其它owner的锁，并发写入可使首读落在中间状态
// （再读即通过），信息定义概念的受保护读取也会返回前提已变化/依赖未就绪；这些属于正常变化，
// 不能当作名称结构不一致（调用方据此按读取漂移重读或零动作）。只有再读仍不通过才是结构不一致。
bool 名称端点读取期间变化(
    稳定编码 节点, 稳定编码 概念节点, 稳定编码 词条节点,
    const 新_词类& 词服务, const 概念_特征类& 特征概念服务,
    const 概念_存在类& 存在概念服务, const 概念_动态类& 动态概念服务,名称正式读取上下文* 上下文) {
    if (!节点仍存在(节点)) return true;
    if (!有效(概念节点)) return false;
    // 复核：同一名称关系再读时端点与持有核对已通过，说明首读落在并发写入的中间状态。
    if (const auto 再读 = 读取关系端点(节点, 词服务, 特征概念服务, 存在概念服务, 动态概念服务, 上下文);
        再读 && 再读->概念节点 == 概念节点 && 再读->词条节点 == 词条节点
        && 概念持有关系(*再读, 特征概念服务, 存在概念服务, 动态概念服务, 上下文))
        return true;
    if (特征概念服务.是特征概念节点(概念节点) || 存在概念服务.是存在概念节点(概念节点)) return false;
    using S = 待完善存在概念状态;
    const auto 待完善 = 存在概念服务.读取待完善存在概念(概念节点);
    if (待完善.状态 == S::资源失败) throw std::bad_alloc{};
    if (待完善.状态 == S::前提已变化) return true;
    if (待完善.状态 == S::已读取) return false;
    const auto 根=特征概念服务.读取特征类别根概念保护();
    if(根.状态==正式概念读取状态::前提已变化)return true;
    if(根.状态==正式概念读取状态::已读取&&根.信息&&根.信息->节点==概念节点)return false;
    const auto 正式定义 = 读取名称用正式定义(概念节点,存在概念服务,上下文);
    return 正式定义.状态 == 正式结构操作状态::前提已变化
        || 正式定义.状态 == 正式结构操作状态::依赖未就绪;
}



bool 同一联合节点(const 基础联合节点快照& 左,
    const 基础联合节点快照& 右) {
    return 左.结构.节点 == 右.结构.节点
        && 左.结构.字段组 == 右.结构.字段组
        && 左.入向外部关系组 == 右.入向外部关系组
        && 左.出向外部关系组 == 右.出向外部关系组
        && 左.入向字段组 == 右.入向字段组;
}

// 只在一次名称调用的栈上存活；每次复用仍真实复核全部保护。
struct 名称正式读取上下文 final {
    std::map<稳定编码,正式结构概念保护结果> 已成功读取;
};
正式结构概念结果 读取名称用正式定义(稳定编码 节点,
    const 概念_存在类& 服务,名称正式读取上下文* 上下文) {
    if(!上下文)return 服务.读取正式结构概念(节点);
    try {
    const auto old=上下文->已成功读取.find(节点);
    if(old!=上下文->已成功读取.end()) {
        std::map<稳定编码,const 基础联合节点快照*> 保护;
        for(const auto& s:old->second.完整保护组) {
            if(!有效(s.结构.节点.编码))工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"名称正式读取复用",L"缓存保护身份无效。");
            const auto [it,added]=保护.emplace(s.结构.节点.编码,&s);
            if(!added&&!同一联合节点(*it->second,s))工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"名称正式读取复用",L"缓存保护内容冲突。");
        }
        if(保护.empty())工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"名称正式读取复用",L"缓存完整保护缺失。");
        std::vector<稳定编码> 身份;身份.reserve(保护.size());
        for(const auto& [n,s]:保护)身份.push_back(n);
        const auto 当前=全局基础数据集.查询节点组完整结构(身份);
        if(当前.状态!=基础结构操作状态::已完成||当前.节点组.size()!=身份.size())
            工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"名称正式读取复用",L"完整保护批量读取失败。");
        bool 相同=true;
        for(std::size_t i=0;i<身份.size();++i) {
            const auto& item=当前.节点组[i];
            if(item.查询节点!=身份[i]||(item.快照&&item.快照->结构.节点.编码!=身份[i]))
                工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"名称正式读取复用",L"完整保护批量回执身份无效。");
            if(!item.快照||!同一联合节点(*保护.at(身份[i]),*item.快照))相同=false;
        }
        if(相同)return {old->second.状态,old->second.信息};
    }
    // 正常变化不解释为否定；回到原正式owner完整读取并刷新本调用缓存。
    auto 当前=服务.读取正式结构概念保护(节点);
    if(当前.状态==正式结构操作状态::已读取) {
        if(!当前.信息||当前.信息->节点!=节点||当前.完整保护组.empty())
            工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"名称正式读取复用",L"正式读取成功但身份或完整保护缺失。");
        上下文->已成功读取.insert_or_assign(节点,当前);
    } else 上下文->已成功读取.erase(节点);
    return {当前.状态,std::move(当前.信息)};
    } catch(const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"名称正式读取复用",L"调用内正式读取复用发生工程异常。",异常.what());
    } catch(...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"名称正式读取复用",L"调用内正式读取复用发生未知工程异常。");
    }
}

struct 名称原始项 final {
    基础联合节点快照 快照;
    稳定编码 概念, 词条;
    std::optional<指代名称角色> 角色;
    稳定编码 语言, 来源;
};
struct 名称原始全集 final {
    指代名称读取状态 状态 = 指代名称读取状态::结构不一致;
    std::array<稳定编码, 3> 指代键快照{};
    std::vector<基础联合节点快照> 快照组;
    std::vector<名称原始项> 项组;
    bool 命中未恢复的指代结构 = false;
};
std::optional<稳定编码> 唯一字段引用(
    const 基础联合节点快照& 快照, 稳定编码 键) {
    std::optional<稳定编码> 值;
    for (const auto& 字段 : 快照.结构.字段组) if (字段.字段节点 == 键) {
        if (值) return std::nullopt;
        const auto* 引用 = std::get_if<稳定编码>(&字段.内容);
        if (!引用 || !有效(*引用)) return std::nullopt;
        值 = *引用;
    }
    return 值;
}
std::optional<std::int64_t> 唯一字段I64(
    const 基础联合节点快照& 快照, 稳定编码 键) {
    std::optional<std::int64_t> 值;
    for (const auto& 字段 : 快照.结构.字段组) if (字段.字段节点 == 键) {
        if (值) return std::nullopt;
        const auto* 原始 = std::get_if<基础值>(&字段.内容);
        const auto* 整数 = 原始 ? std::get_if<std::int64_t>(&原始->材料) : nullptr;
        if (!整数) return std::nullopt;
        值 = *整数;
    }
    return 值;
}
// 写入只读取当前目标范围；不对名称全集作前后互证。
基础联合节点快照 读取名称宿主(稳定编码 节点) {
    const auto 读 = 全局基础数据集.查询节点组完整结构({节点});
    if (读.状态 == 基础结构操作状态::资源失败) throw 基础节点组追加状态::资源失败;
    if (读.状态 == 基础结构操作状态::节点不存在) throw 基础节点组追加状态::节点不存在;
    if (读.状态 != 基础结构操作状态::已完成 || 读.节点组.size() != 1)
        throw std::logic_error("name host read incomplete");
    if (!读.节点组.front().快照) throw 基础节点组追加状态::节点不存在;
    return *读.节点组.front().快照;
}
名称原始项 读取当前名称(稳定编码 N) {
    名称原始项 项;
    项.快照 = 读取名称宿主(N);
    项.概念 = 唯一字段引用(项.快照, 被命名概念字段).value();
    项.词条 = 唯一字段引用(项.快照, 目标词条字段).value();
    if (const auto 角色 = 唯一字段I64(项.快照, 指代名称键[角色键])) {
        项.角色 = static_cast<指代名称角色>(*角色);
        项.语言 = 唯一字段引用(项.快照, 指代名称键[语言键]).value();
        项.来源 = 唯一字段引用(项.快照, 指代名称键[来源键]).value();
    }
    return 项;
}
std::vector<名称原始项> 读取当前词条名称(稳定编码 W) {
    std::vector<名称原始项> 结果;
    for (const auto& 引用 : 全局基础数据集.查询目标字段(W, 目标词条字段))
        结果.push_back(读取当前名称(引用.所属节点));
    return 结果;
}
std::vector<稳定编码> 当前概念集合(const std::vector<名称原始项>& 名称,
    std::optional<稳定编码> 新概念 = std::nullopt,
    std::optional<稳定编码> 删除名称 = std::nullopt) {
    std::set<稳定编码> 集合;
    for (const auto& 项 : 名称)
        if (!删除名称 || 项.快照.结构.节点.编码 != *删除名称) 集合.insert(项.概念);
    if (新概念) 集合.insert(*新概念);
    return {集合.begin(), 集合.end()};
}
基础节点组追加请求 构造名称建立(稳定编码 C, 稳定编码 W,
    std::optional<指代名称角色> 角色 = std::nullopt,
    稳定编码 语言 = {}, 稳定编码 来源 = {}) {
    基础节点组追加请求 请求;
    请求.预期联合节点组.push_back(读取名称宿主(概念名称关系根节点));
    基础组内新节点 新名;
    新名.字段组 = {{节点类型字段, 名称关系节点类型},
        {被命名概念字段, C}, {目标词条字段, W}};
    if (角色) {
        新名.字段组.push_back({指代名称键[角色键], 基础值{static_cast<std::int64_t>(*角色)}});
        新名.字段组.push_back({指代名称键[语言键], 语言});
        新名.字段组.push_back({指代名称键[来源键], 来源});
    }
    for (const auto& 字段 : 新名.字段组)
        if (const auto* 引用 = std::get_if<稳定编码>(&字段.内容))
            请求.只读预期.节点组.push_back({*引用});
    请求.新节点组.push_back(std::move(新名));
    请求.追加外部关系组.push_back({概念名称关系根节点, 基础组内节点引用{0}, 基础外部关系类型::父子, 0});
    return 请求;
}
基础片段封存结果 封存名称删除(const 名称原始项& 项) {
    基础节点组追加请求 请求;
    const auto N = 项.快照.结构.节点.编码;
    请求.预期联合节点组.push_back(项.快照);
    std::set<稳定编码> 宿主{N};
    const auto 添加宿主 = [&](稳定编码 节点) {
        if (宿主.insert(节点).second) 请求.预期联合节点组.push_back(读取名称宿主(节点));
    };
    for (const auto& 字段 : 项.快照.结构.字段组) {
        请求.删除字段关系组.push_back(字段.编码);
        if (const auto* 引用 = std::get_if<稳定编码>(&字段.内容)) 添加宿主(*引用);
    }
    添加宿主(概念名称关系根节点);
    for (const auto& 边 : 项.快照.入向外部关系组)
        if (边.源节点 == 概念名称关系根节点 && 边.类型 == 基础外部关系类型::父子)
            请求.删除外部关系组.push_back(边.编码);
    请求.删除节点组.push_back(N);
    return 全局基础数据集.封存原子追加片段(请求);
}
bool 本轮名称材料已变化(基础节点组追加状态 状态) noexcept {
    return 状态 == 基础节点组追加状态::预期不符
        || 状态 == 基础节点组追加状态::节点不存在
        || 状态 == 基础节点组追加状态::引用不存在;
}

template<class 操作>
auto 按实时名称材料执行(操作&& 执行) {
    for (;;) {
        try { return 执行(); }
        catch (基础节点组追加状态 状态) {
            if (!本轮名称材料已变化(状态)) throw;
        }
        // 整轮作用域已退出：不持名称/W/F锁，不复用旧快照或旧封存片段。
        std::this_thread::yield();
    }
}

指代名称变更状态 写状态(基础节点组追加状态 状态) {
    switch (状态) {
    case 基础节点组追加状态::资源失败: return 指代名称变更状态::资源失败;
    case 基础节点组追加状态::节点不存在:
    case 基础节点组追加状态::引用不存在:
    case 基础节点组追加状态::预期不符: throw 状态;
    case 基础节点组追加状态::引用仍存在: return 指代名称变更状态::引用保护;
    default: throw std::logic_error("invalid name composition outcome");
    }
}
概念名称关系建立状态 普通发布失败(基础节点组追加状态 状态) {
    const auto 写 = 写状态(状态);
    if (写 == 指代名称变更状态::引用保护) throw std::logic_error("creation cannot be reference-protected");
    return 概念名称关系建立状态::资源失败;
}
概念名称关系删除状态 普通删除失败(基础节点组追加状态 状态) {
    const auto 写 = 写状态(状态);
    return 写 == 指代名称变更状态::资源失败 ? 概念名称关系删除状态::资源失败
        : 概念名称关系删除状态::引用保护;
}

名称原始全集 读取名称原始全集(
    std::optional<稳定编码> 目标概念=std::nullopt,
    std::optional<稳定编码> 目标名称=std::nullopt,
    std::optional<稳定编码> 目标词条=std::nullopt,
    bool 保护读取=false,
    const 基础持久视图* 恢复视图=nullptr) {
    名称原始全集 结果;
    const auto& 数据 = 恢复视图 ? 恢复视图->结构() : 全局基础数据集;
    结果.指代键快照 = 指代名称键;
    if (!结构句柄完整()) { 结果.状态 = 指代名称读取状态::依赖缺失; return 结果; }
    if (!目标词条 && !保护读取 && !结构仍存在()) return 结果;
    const auto 根首读 = 数据.查询节点组完整结构(
        {概念名称关系根节点});
    if (根首读.状态 == 基础结构操作状态::资源失败) {
        结果.状态 = 指代名称读取状态::资源失败; return 结果;
    }
    if (根首读.状态 != 基础结构操作状态::已完成
        || 根首读.节点组.size() != 1 || !根首读.节点组.front().快照)
        return 结果;
    const auto& 根 = *根首读.节点组.front().快照;
    if ((目标词条 || 保护读取) && (根.结构.字段组.size() != 1
        || 唯一字段引用(根, 节点类型字段) != 名称关系根类型
        || 根.入向外部关系组.size() != 1
        || 根.入向外部关系组.front().类型 != 基础外部关系类型::父子
        || 根.入向外部关系组.front().源节点 != 自然语言组织根节点
        || 根.入向外部关系组.front().目标节点 != 概念名称关系根节点
        || 根.入向外部关系组.front().角色或顺序 != 0)) return 结果;
    std::set<稳定编码> 身份{
        自然语言组织根节点, 概念名称关系根节点,
        节点类型字段, 名称关系根类型, 名称关系节点类型,
        被命名概念字段, 目标词条字段};
    std::set<稳定编码> 根成员;
    for (const auto& 边 : 根.出向外部关系组) {
        if (边.源节点 != 概念名称关系根节点
            || 边.类型 != 基础外部关系类型::父子 || 边.角色或顺序 != 0
            || 身份.contains(边.目标节点) || !根成员.insert(边.目标节点).second)
            return 结果;
    }
    const bool 定向 = 目标概念.has_value() || 目标名称.has_value() || 目标词条.has_value();
    auto 查询概念 = 目标概念;
    std::optional<基础联合节点快照> 名称首读, 概念首读, 词条首读;
    if (目标名称) {
        查询概念.reset();
        if (根成员.contains(*目标名称)) {
            const auto 读取 = 数据.查询节点组完整结构({*目标名称});
            if (读取.状态 == 基础结构操作状态::资源失败) {
                结果.状态 = 指代名称读取状态::资源失败; return 结果;
            }
            if (读取.状态 != 基础结构操作状态::已完成 || 读取.节点组.size() != 1
                || !读取.节点组.front().快照) return 结果;
            名称首读 = *读取.节点组.front().快照;
            查询概念 = 唯一字段引用(*名称首读, 被命名概念字段);
            if (!查询概念) return 结果;
        }
    }
    std::set<稳定编码> 选择名称;
    std::vector<基础字段关系> 索引字段;
    if (!定向) 选择名称 = 根成员;
    else if (目标词条) {
        const auto 读取 = 数据.查询节点组完整结构({*目标词条});
        if (读取.状态 == 基础结构操作状态::资源失败) {
            结果.状态 = 指代名称读取状态::资源失败; return 结果;
        }
        if (读取.状态 != 基础结构操作状态::已完成 || 读取.节点组.size() != 1)
            return 结果;
        if (!读取.节点组.front().快照) {
            结果.状态 = 指代名称读取状态::依赖已变化; return 结果;
        }
        词条首读 = *读取.节点组.front().快照;
        const auto 反查 = 数据.查询字段引用节点结构(*目标词条, 目标词条字段);
        if (反查.状态 == 基础结构操作状态::资源失败) {
            结果.状态 = 指代名称读取状态::资源失败; return 结果;
        }
        if (反查.状态 == 基础结构操作状态::节点不存在) {
            结果.状态 = 指代名称读取状态::读取漂移; return 结果;
        }
        if (反查.状态 != 基础结构操作状态::已完成) return 结果;
        索引字段 = 反查.引用字段组;
        for (const auto& 字段 : 索引字段) {
            const auto* 引用 = std::get_if<稳定编码>(&字段.内容);
            if (字段.字段节点 != 目标词条字段 || !引用 || *引用 != *目标词条
                || !根成员.contains(字段.所属节点)
                || !选择名称.insert(字段.所属节点).second) return 结果;
        }
        if (恢复视图) {
            auto 实际字段 = 词条首读->入向字段组 | std::views::filter([](const auto& 字段) {
                return 字段.字段节点 == 目标词条字段;
            });
            if (!std::ranges::equal(实际字段, 索引字段)) return 结果;
            身份.erase(概念名称关系根节点);
        } else {
            身份.insert(*目标词条);
        }
    }
    else if (查询概念) {
        const auto 读取 = 数据.查询节点组完整结构({*查询概念});
        if (读取.状态 == 基础结构操作状态::资源失败) {
            结果.状态 = 指代名称读取状态::资源失败; return 结果;
        }
        if (读取.状态 != 基础结构操作状态::已完成 || 读取.节点组.size() != 1) return 结果;
        if (读取.节点组.front().快照) {
            概念首读 = *读取.节点组.front().快照;
            const auto 反查 = 数据.查询字段引用节点结构(*查询概念, 被命名概念字段);
            if (反查.状态 == 基础结构操作状态::资源失败) {
                结果.状态 = 指代名称读取状态::资源失败; return 结果;
            }
            if (反查.状态 == 基础结构操作状态::节点不存在) {
                结果.状态 = 指代名称读取状态::读取漂移; return 结果;
            }
            if (反查.状态 != 基础结构操作状态::已完成) return 结果;
            索引字段 = 反查.引用字段组;
            for (const auto& 字段 : 索引字段) {
                const auto* 引用 = std::get_if<稳定编码>(&字段.内容);
                if (字段.字段节点 != 被命名概念字段 || !引用 || *引用 != *查询概念
                    || !根成员.contains(字段.所属节点)
                    || !选择名称.insert(字段.所属节点).second) return 结果;
            }
            身份.insert(*查询概念);
        }
        if (目标名称 && 名称首读 && !选择名称.contains(*目标名称)) return 结果;
    }
    身份.insert(选择名称.begin(), 选择名称.end());
    const std::vector<稳定编码> 查询身份(身份.begin(), 身份.end());
    const auto 联合 = 数据.查询节点组完整结构(查询身份);
    if (联合.状态 == 基础结构操作状态::资源失败) {
        结果.状态 = 指代名称读取状态::资源失败; return 结果;
    }
    if (联合.状态 != 基础结构操作状态::已完成
        || 联合.节点组.size() != 身份.size()) return 结果;
    for (const auto& 项 : 联合.节点组) {
        if (!项.快照) return 结果;
        if (项.查询节点 == 概念名称关系根节点
            && !同一联合节点(根, *项.快照)) {
            结果.状态 = 指代名称读取状态::读取漂移; return 结果;
        }
        if ((概念首读 && 项.查询节点 == *查询概念 && !同一联合节点(*概念首读, *项.快照))
            || (名称首读 && 项.查询节点 == *目标名称 && !同一联合节点(*名称首读, *项.快照))
            || (词条首读 && 项.查询节点 == *目标词条 && !同一联合节点(*词条首读, *项.快照))) {
            结果.状态 = 指代名称读取状态::读取漂移; return 结果;
        }
        if (概念首读 && 项.查询节点 == *查询概念) {
            // 真实入向字段独立校对索引，不能用索引自身证明未漏项。
            std::vector<基础字段关系> 真实字段;
            for (const auto& 字段 : 项.快照->入向字段组)
                if (字段.字段节点 == 被命名概念字段) 真实字段.push_back(字段);
            if (真实字段 != 索引字段) {
                结果.状态 = 指代名称读取状态::读取漂移; return 结果;
            }
        }
        if (词条首读 && 项.查询节点 == *目标词条) {
            std::vector<基础字段关系> 真实字段;
            for (const auto& 字段 : 项.快照->入向字段组)
                if (字段.字段节点 == 目标词条字段) 真实字段.push_back(字段);
            if (真实字段 != 索引字段) {
                结果.状态 = 指代名称读取状态::读取漂移; return 结果;
            }
        }
        结果.快照组.push_back(*项.快照);
    }
    for (const auto& 边 : 根.出向外部关系组) {
        if (!选择名称.contains(边.目标节点)) continue;
        const auto 位置 = std::find_if(结果.快照组.begin(), 结果.快照组.end(),
            [&](const auto& 项) { return 项.结构.节点.编码 == 边.目标节点; });
        if (位置 == 结果.快照组.end()) return 结果;
        const auto& 快照 = *位置;
        if (快照.入向外部关系组.size() != 1
            || 快照.入向外部关系组.front() != 边
            || !快照.出向外部关系组.empty()
            || 唯一字段引用(快照, 节点类型字段) != std::optional<稳定编码>{名称关系节点类型})
            return 结果;
        名称原始项 原始{快照};
        const auto 概念 = 唯一字段引用(快照, 被命名概念字段);
        const auto 词条 = 唯一字段引用(快照, 目标词条字段);
        if (!概念 || !词条) return 结果;
        if (定向 && 查询概念 && *概念 != *查询概念) {
            结果.状态 = 指代名称读取状态::读取漂移; return 结果;
        }
        原始.概念 = *概念; 原始.词条 = *词条;
        if (目标词条 && *词条 != *目标词条) {
            结果.状态 = 指代名称读取状态::读取漂移; return 结果;
        }
        if (快照.结构.字段组.size() == 6) {
            if (恢复视图) {
                结果.命中未恢复的指代结构 = true;
                return 结果;
            }
            const auto 键状态 = 指代名称键状态();
            if (键状态 != 指代名称读取状态::已读取) {
                结果.状态 = 键状态; return 结果;
            }
            const auto 角色 = 唯一字段I64(快照, 指代名称键[角色键]);
            const auto 语言 = 唯一字段引用(快照, 指代名称键[语言键]);
            const auto 来源 = 唯一字段引用(快照, 指代名称键[来源键]);
            if (!角色 || *角色 < 1 || *角色 > 3 || !语言 || !来源) return 结果;
            原始.角色 = static_cast<指代名称角色>(*角色);
            原始.语言 = *语言; 原始.来源 = *来源;
        } else if (快照.结构.字段组.size() != 3) return 结果;
        for (const auto& 字段 : 快照.结构.字段组) {
            const bool 合法 = 字段.字段节点 == 节点类型字段
                || 字段.字段节点 == 被命名概念字段
                || 字段.字段节点 == 目标词条字段
                || (原始.角色 && (字段.字段节点 == 指代名称键[角色键]
                    || 字段.字段节点 == 指代名称键[语言键]
                    || 字段.字段节点 == 指代名称键[来源键]));
            if (!合法) return 结果;
        }
        结果.项组.push_back(std::move(原始));
    }
    结果.状态 = 指代名称读取状态::已读取;
    return 结果;
}

bool 同一名称全集(const 名称原始全集& 左, const 名称原始全集& 右) {
    if (左.指代键快照 != 右.指代键快照
        || 左.快照组.size() != 右.快照组.size()) return false;
    for (std::size_t i = 0; i < 左.快照组.size(); ++i)
        if (!同一联合节点(左.快照组[i], 右.快照组[i])) return false;
    return true;
}

指代名称读取状态 映射指代状态(指代概念查询状态 状态) {
    switch (状态) {
    case 指代概念查询状态::已找到: return 指代名称读取状态::已读取;
    case 指代概念查询状态::未找到:
    case 指代概念查询状态::依赖缺失: return 指代名称读取状态::依赖缺失;
    case 指代概念查询状态::输入拒绝: return 指代名称读取状态::输入拒绝;
    case 指代概念查询状态::依赖已变化: return 指代名称读取状态::依赖已变化;
    case 指代概念查询状态::读取未完成: return 指代名称读取状态::读取未完成;
    case 指代概念查询状态::读取漂移: return 指代名称读取状态::读取漂移;
    case 指代概念查询状态::资源失败: return 指代名称读取状态::资源失败;
    default: return 指代名称读取状态::结构不一致;
    }
}

指代名称读取状态 映射来源状态(新语言知识状态 状态) {
    switch (状态) {
    case 新语言知识状态::已完成: return 指代名称读取状态::已读取;
    case 新语言知识状态::未找到: return 指代名称读取状态::依赖缺失;
    case 新语言知识状态::尚未初始化:
    case 新语言知识状态::引用不可读: return 指代名称读取状态::读取未完成;
    case 新语言知识状态::读取漂移: return 指代名称读取状态::读取漂移;
    case 新语言知识状态::内部不一致: return 指代名称读取状态::结构不一致;
    case 新语言知识状态::工程未完成: return 指代名称读取状态::工程未完成;
    default: return 指代名称读取状态::输入拒绝;
    }
}

bool 同一来源(const 新语言知识来源信息& 左,
    const 新语言知识来源信息& 右) {
    return 左.节点 == 右.节点 && 左.种类 == 右.种类
        && 左.语言节点 == 右.语言节点 && 左.固定原文 == 右.固定原文;
}
bool 同一指代名称信息(const 指代名称关系信息& 左,
    const 指代名称关系信息& 右) {
    return 左.节点 == 右.节点 && 左.概念 == 右.概念
        && 左.词条 == 右.词条 && 左.语言 == 右.语言
        && 左.角色 == 右.角色 && 同一来源(左.来源, 右.来源);
}

std::optional<std::string> 标量片段(const std::string& 原文,
    std::int64_t 起点, std::int64_t 终点) {
    if (起点 < 0 || 终点 <= 起点
        || !新_语言类::严格UTF8字节串有效(原文)) return std::nullopt;
    std::vector<std::size_t> 边界{0};
    for (std::size_t i = 0; i < 原文.size();) {
        const auto 首 = static_cast<unsigned char>(原文[i]);
        i += 首 < 0x80 ? 1 : 首 < 0xE0 ? 2 : 首 < 0xF0 ? 3 : 4;
        边界.push_back(i);
    }
    if (static_cast<std::uint64_t>(终点) >= 边界.size()) return std::nullopt;
    const auto 开始 = 边界[static_cast<std::size_t>(起点)];
    const auto 结束 = 边界[static_cast<std::size_t>(终点)];
    return 原文.substr(开始, 结束 - 开始);
}

指代名称读取结果 完整读取指代项(const 名称原始项& 原始,
    const 新_词类& 词服务, const 概念_存在类& 概念服务) {
    指代名称读取结果 结果;
    if (!原始.角色) { 结果.状态 = 指代名称读取状态::未找到; return 结果; }
    const auto 概念 = 概念服务.获取指代概念(原始.概念);
    结果.状态 = 映射指代状态(概念.状态);
    if (结果.状态 != 指代名称读取状态::已读取) return 结果;
    if (!概念.信息 || std::count(概念.信息->名称关系.begin(),
        概念.信息->名称关系.end(), 原始.快照.结构.节点.编码) != 1) {
        结果.状态 = 指代名称读取状态::结构不一致; return 结果;
    }
    const auto 词 = 词服务.获取词条(原始.词条);
    if (词.状态 == 新词条查询状态::资源失败) {
        结果.状态 = 指代名称读取状态::资源失败; return 结果;
    }
    if (词.状态 != 新词条查询状态::已找到 || !词.信息) {
        结果.状态 = 词.状态 == 新词条查询状态::未找到
            ? 指代名称读取状态::依赖缺失
            : 指代名称读取状态::结构不一致;
        return 结果;
    }
    const auto 语言 = 词服务.取得语言服务().获取语言(原始.语言);
    if (语言.状态 == 新语言查询状态::资源失败) {
        结果.状态 = 指代名称读取状态::资源失败; return 结果;
    }
    if (语言.状态 != 新语言查询状态::已找到 || !语言.信息) {
        结果.状态 = 语言.状态 == 新语言查询状态::未找到
            ? 指代名称读取状态::依赖缺失
            : 指代名称读取状态::结构不一致;
        return 结果;
    }
    const auto 来源 = 词服务.取得语言服务().获取知识先天来源(原始.来源);
    结果.状态 = 映射来源状态(来源.状态);
    if (结果.状态 != 指代名称读取状态::已读取) return 结果;
    if (!来源.信息 || 词.信息->语言节点 != 原始.语言
        || 来源.信息->语言节点 != 原始.语言
        || 来源.信息->种类 != 新语言知识来源种类::经确认先天定义
        || 来源.信息->固定原文.find(词.信息->规范化词面) == std::string::npos) {
        结果.状态 = 指代名称读取状态::结构不一致; return 结果;
    }
    结果.信息 = 指代名称关系信息{
        原始.快照.结构.节点.编码, *概念.信息, *词.信息,
        *语言.信息, *原始.角色, *来源.信息};
    return 结果;
}

struct 名称核验全集 final {
    指代名称读取状态 状态 = 指代名称读取状态::输入拒绝;
    名称原始全集 原始;
    std::vector<指代名称关系信息> 指代;
    std::vector<概念名称关系信息> 普通;
};
名称核验全集 准备名称核验全集(const 新_词类& 词服务,
    const 概念_特征类& 特征服务, const 概念_存在类& 存在服务, const 概念_动态类& 动态服务,
    名称正式读取上下文* 上下文=nullptr,
    std::optional<稳定编码> 目标概念=std::nullopt,
    std::optional<稳定编码> 目标名称=std::nullopt) {
    名称核验全集 结果;
    {
        std::lock_guard 锁(概念名称关系互斥);
        结果.原始 = 读取名称原始全集(目标概念,目标名称);
    }
    if (结果.原始.状态 != 指代名称读取状态::已读取) {
        结果.状态 = 结果.原始.状态; return 结果;
    }
    // 单项操作不承担其它概念的语义审计；目标概念的全体名称仍须互证。
    const bool 限定范围 = 目标概念.has_value() || 目标名称.has_value();
    auto 核验概念 = 目标概念;
    if (目标名称) {
        const auto 位置 = std::find_if(结果.原始.项组.begin(), 结果.原始.项组.end(),
            [&](const auto& 项) { return 项.快照.结构.节点.编码 == *目标名称; });
        if (位置 != 结果.原始.项组.end()) 核验概念 = 位置->概念;
        else 核验概念.reset();
    }
    const auto 属于核验范围 = [&](const 名称原始项& 项) {
        return !限定范围 || (核验概念 && 项.概念 == *核验概念);
    };
    名称正式读取上下文 本地正式读取;
    名称正式读取上下文* 正式读取 = &本地正式读取;
    if (上下文 != nullptr) 正式读取 = 上下文;
    for (const auto& 原始 : 结果.原始.项组) {
        if (!属于核验范围(原始)) continue;
        if (原始.角色) {
            const auto 读取 = 完整读取指代项(原始, 词服务, 存在服务);
            if (读取.状态 != 指代名称读取状态::已读取 || !读取.信息) {
                结果.状态 = 读取.状态 == 指代名称读取状态::已读取
                    ? 指代名称读取状态::结构不一致 : 读取.状态;
                return 结果;
            }
            结果.指代.push_back(*读取.信息);
        } else {
            const auto 信息 = 读取关系端点(原始.快照.结构.节点.编码,
                词服务, 特征服务, 存在服务, 动态服务,正式读取);
            if (!信息 || 信息->概念节点 != 原始.概念
                || 信息->词条节点 != 原始.词条
                || !概念持有关系(*信息, 特征服务, 存在服务, 动态服务,正式读取)) {
                结果.状态 = 名称端点读取期间变化(原始.快照.结构.节点.编码,
                        原始.概念, 原始.词条, 词服务, 特征服务, 存在服务, 动态服务, 正式读取)
                    ? 指代名称读取状态::读取漂移 : 指代名称读取状态::结构不一致;
                return 结果;
            }
            结果.普通.push_back(*信息);
        }
    }
    std::map<稳定编码, std::vector<稳定编码>> 根内名称;
    std::map<稳定编码, std::vector<稳定编码>> 概念持有名称;
    for (const auto& 项 : 结果.指代) {
        根内名称[项.概念.节点].push_back(项.节点);
        const auto [位置, 新增] = 概念持有名称.emplace(
            项.概念.节点, 项.概念.名称关系);
        if (!新增 && 位置->second != 项.概念.名称关系) {
            结果.状态 = 指代名称读取状态::读取漂移; return 结果;
        }
    }
    for (auto& [概念, 名称] : 根内名称) {
        std::sort(名称.begin(), 名称.end());
        if (名称 != 概念持有名称.at(概念)) {
            结果.状态 = 指代名称读取状态::结构不一致; return 结果;
        }
    }
    for (std::size_t i = 0; i < 结果.指代.size(); ++i) {
        const auto& 左 = 结果.指代[i];
        for (std::size_t j = i + 1; j < 结果.指代.size(); ++j) {
            const auto& 右 = 结果.指代[j];
            if (左.概念.节点 != 右.概念.节点
                || 左.语言.节点 != 右.语言.节点) continue;
            if ((左.词条.节点 == 右.词条.节点 && 左.角色 == 右.角色)
                || (左.角色 == 指代名称角色::首选名称
                    && 右.角色 == 指代名称角色::首选名称)) {
                结果.状态 = 指代名称读取状态::结构不一致; return 结果;
            }
        }
    }
    for (std::size_t i = 0; i < 结果.普通.size(); ++i)
        for (std::size_t j = i + 1; j < 结果.普通.size(); ++j)
            if (结果.普通[i].概念节点 == 结果.普通[j].概念节点
                && 结果.普通[i].词条节点 == 结果.普通[j].词条节点) {
                结果.状态 = 指代名称读取状态::结构不一致; return 结果;
            }
    {
        std::lock_guard 锁(概念名称关系互斥);
        const auto 当前 = 读取名称原始全集(目标概念,目标名称);
        if (当前.状态 != 指代名称读取状态::已读取) {
            结果.状态 = 当前.状态; return 结果;
        }
        if (!同一名称全集(结果.原始, 当前)) {
            结果.状态 = 指代名称读取状态::读取漂移; return 结果;
        }
    }
    for (const auto& 原始 : 结果.原始.项组) if (原始.角色 && 属于核验范围(原始)) {
        const auto 再读 = 完整读取指代项(原始, 词服务, 存在服务);
        if (再读.状态 != 指代名称读取状态::已读取 || !再读.信息) {
            结果.状态 = 再读.状态 == 指代名称读取状态::已读取
                ? 指代名称读取状态::结构不一致 : 再读.状态;
            return 结果;
        }
        const auto 位置 = std::find_if(结果.指代.begin(), 结果.指代.end(),
            [&](const auto& 项) { return 项.节点 == 再读.信息->节点; });
        if (位置 == 结果.指代.end() || !同一指代名称信息(*位置, *再读.信息)) {
            结果.状态 = 指代名称读取状态::依赖已变化; return 结果;
        }
    }
    结果.状态 = 指代名称读取状态::已读取;
    return 结果;
}



指代名称变更状态 写状态(指代名称读取状态 状态) {
    switch (状态) {
    case 指代名称读取状态::依赖缺失: return 指代名称变更状态::依赖缺失;
    case 指代名称读取状态::依赖已变化: return 指代名称变更状态::依赖已变化;
    case 指代名称读取状态::读取未完成: return 指代名称变更状态::读取未完成;
    case 指代名称读取状态::读取漂移: return 指代名称变更状态::读取漂移;
    case 指代名称读取状态::结构不一致: return 指代名称变更状态::结构不一致;
    case 指代名称读取状态::资源失败: return 指代名称变更状态::资源失败;
    case 指代名称读取状态::工程未完成: return 指代名称变更状态::工程未完成;
    default: return 指代名称变更状态::输入拒绝;
    }
}


概念名称关系查询状态 普通查询状态(指代名称读取状态 状态) {
    switch (状态) {
    case 指代名称读取状态::已读取: return 概念名称关系查询状态::已找到;
    case 指代名称读取状态::未找到: return 概念名称关系查询状态::未找到;
    case 指代名称读取状态::依赖缺失: return 概念名称关系查询状态::依赖不存在;
    case 指代名称读取状态::依赖已变化: return 概念名称关系查询状态::依赖已变化;
    case 指代名称读取状态::读取未完成: return 概念名称关系查询状态::读取未完成;
    case 指代名称读取状态::读取漂移: return 概念名称关系查询状态::读取漂移;
    case 指代名称读取状态::资源失败: return 概念名称关系查询状态::资源失败;
    case 指代名称读取状态::工程未完成: return 概念名称关系查询状态::工程未完成;
    case 指代名称读取状态::输入拒绝: return 概念名称关系查询状态::输入不合法;
    default: return 概念名称关系查询状态::结构不一致;
    }
}
概念名称关系建立状态 普通建立状态(指代名称读取状态 状态) {
    switch (状态) {
    case 指代名称读取状态::依赖缺失: return 概念名称关系建立状态::依赖不存在;
    case 指代名称读取状态::依赖已变化: return 概念名称关系建立状态::依赖已变化;
    case 指代名称读取状态::读取未完成: return 概念名称关系建立状态::读取未完成;
    case 指代名称读取状态::读取漂移: return 概念名称关系建立状态::读取漂移;
    case 指代名称读取状态::资源失败: return 概念名称关系建立状态::资源失败;
    case 指代名称读取状态::工程未完成: return 概念名称关系建立状态::工程未完成;
    case 指代名称读取状态::输入拒绝: return 概念名称关系建立状态::输入不合法;
    default: return 概念名称关系建立状态::结构不一致;
    }
}

using 名称保护读集 = std::map<稳定编码, 基础联合节点快照>;

void 并名称保护(名称保护读集& 输出,
    const std::vector<基础联合节点快照>& 读集) {
    if (读集.empty()) throw std::logic_error("name protection closure missing");
    for (const auto& 快照 : 读集) {
        if (!有效(快照.结构.节点.编码))
            throw std::logic_error("name protection closure identity invalid");
        const auto [位置, 新增] = 输出.emplace(快照.结构.节点.编码, 快照);
        if (!新增 && !同一联合节点(位置->second, 快照))
            throw 概念名称关系查询状态::读取漂移;
    }
}

std::vector<基础联合节点快照> 完成名称保护(const 名称保护读集& 读集) {
    std::vector<稳定编码> 身份;
    for (const auto& [节点, 快照] : 读集) 身份.push_back(节点);
    const auto 当前 = 全局基础数据集.查询节点组完整结构(身份);
    if (当前.状态 == 基础结构操作状态::资源失败)
        throw 概念名称关系查询状态::资源失败;
    if (当前.状态 != 基础结构操作状态::已完成 || 当前.节点组.size() != 身份.size())
        throw std::logic_error("name protection final receipt invalid");
    std::vector<基础联合节点快照> 结果;
    for (std::size_t i = 0; i < 身份.size(); ++i) {
        const auto& 项 = 当前.节点组[i];
        if (项.查询节点 != 身份[i])
            throw std::logic_error("name protection final identity mismatch");
        if (!项.快照 || !同一联合节点(读集.at(身份[i]), *项.快照))
            throw 概念名称关系查询状态::读取漂移;
        结果.push_back(*项.快照);
    }
    return 结果;
}

void 核普通名称概念保护(const 概念名称关系信息& 项,
    const 概念_特征类& 特征服务, const 概念_存在类& 存在服务, const 概念_动态类& 动态服务,
    名称保护读集& 保护) {
    const auto 核持有 = [&](const std::vector<稳定编码>& 名称) {
        if (std::count(名称.begin(), 名称.end(), 项.节点) != 1)
            throw std::logic_error("name concept reverse ownership corrupt");
    };
    if (const auto 动态 = 动态服务.获取动态概念(项.概念节点)) {
        核持有(动态->名称关系);
        const auto 读取 = 全局基础数据集.查询节点组完整结构({项.概念节点});
        if (读取.状态 == 基础结构操作状态::资源失败)
            throw 概念名称关系查询状态::资源失败;
        if (读取.状态 != 基础结构操作状态::已完成 || 读取.节点组.size() != 1
            || !读取.节点组.front().快照)
            throw 概念名称关系查询状态::依赖已变化;
        并名称保护(保护, {*读取.节点组.front().快照});
        return;
    }
    const auto E = 存在服务.读取普通存在概念定义保护(项.概念节点);
    if (E.状态 == 正式概念读取状态::前提已变化)
        throw 概念名称关系查询状态::读取漂移;
    if (E.状态 == 正式概念读取状态::依赖未就绪)
        throw 概念名称关系查询状态::读取未完成;
    if (E.状态 == 正式概念读取状态::已读取) {
        if (!E.信息)
            throw std::logic_error("name existence endpoint receipt invalid");
        核持有(E.信息->名称关系);
        并名称保护(保护, E.完整保护组);
        return;
    }
    const auto 特征身份 = 特征服务.读取正式概念身份保护(项.概念节点);
    if (特征身份.状态 == 正式概念读取状态::前提已变化)
        throw 概念名称关系查询状态::读取漂移;
    if (特征身份.状态 == 正式概念读取状态::已读取) {
        if (!特征身份.身份)
            throw std::logic_error("name feature identity receipt invalid");
        并名称保护(保护, 特征身份.身份->完整保护组);
        const auto 根 = 特征服务.读取特征类别根概念保护();
        if (根.状态 == 正式概念读取状态::前提已变化)
            throw 概念名称关系查询状态::读取漂移;
        if (根.状态 == 正式概念读取状态::已读取 && 根.信息
            && 根.信息->节点 == 项.概念节点) {
            核持有(根.信息->名称关系);
            并名称保护(保护, 根.完整保护组);
            return;
        }
        if (特征身份.身份->定义待完善) {
            const auto 待完善 = 特征服务.按节点读取待完善特征概念(项.概念节点);
            if (待完善.状态 == 特征概念规则状态::资源失败)
                throw 概念名称关系查询状态::资源失败;
            if (待完善.状态 == 特征概念规则状态::前提已变化
                || 待完善.状态 == 特征概念规则状态::值不存在
                || (待完善.信息 && 待完善.信息->已完善))
                throw 概念名称关系查询状态::读取漂移;
            if (!待完善.信息 || !待完善.节点快照)
                throw std::logic_error("name pending feature identity receipt invalid");
            核持有(待完善.信息->名称关系);
            并名称保护(保护, {*待完善.节点快照});
            return;
        }
        const auto F = 特征服务.读取特征概念定义保护(项.概念节点);
        if (F.前提已变化) throw 概念名称关系查询状态::读取漂移;
        if (F.状态 == 基础结构操作状态::资源失败)
            throw 概念名称关系查询状态::资源失败;
        if (F.状态 != 基础结构操作状态::已完成 || !F.信息)
            throw std::logic_error("name feature endpoint unreadable");
        核持有(F.信息->定义.名称关系);
        并名称保护(保护, F.预期节点组);
        return;
    }
    const auto 结构 = 存在服务.读取正式结构概念保护(项.概念节点);
    if (结构.状态 == 正式结构操作状态::前提已变化)
        throw 概念名称关系查询状态::读取漂移;
    if (结构.状态 == 正式结构操作状态::依赖未就绪)
        throw 概念名称关系查询状态::读取未完成;
    if (结构.状态 == 正式结构操作状态::已读取) {
        if (!结构.信息)
            throw std::logic_error("name formal endpoint receipt invalid");
        核持有(结构.信息->名称关系);
        并名称保护(保护, 结构.完整保护组);
        return;
    }
    using S = 待完善存在概念状态;
    const auto 待完善 = 存在服务.读取待完善存在概念(项.概念节点);
    if (待完善.状态 == S::资源失败) throw 概念名称关系查询状态::资源失败;
    if (待完善.状态 == S::前提已变化) throw 概念名称关系查询状态::读取漂移;
    if (待完善.状态 == S::依赖未就绪) throw 概念名称关系查询状态::读取未完成;
    if (待完善.状态 == S::结构不一致) throw std::logic_error("pending existence name protection invalid");
    if (待完善.状态 == S::已读取) {
        if (!待完善.信息) throw std::logic_error("pending existence name protection missing");
        核持有(待完善.信息->名称关系);
        并名称保护(保护, 待完善.完整保护组);
        return;
    }
    throw std::logic_error("name ordinary concept endpoint unrecognized");
}

void 核名称原始保护状态(指代名称读取状态 状态) {
    if (状态 == 指代名称读取状态::已读取) return;
    if (状态 == 指代名称读取状态::结构不一致)
        throw std::logic_error("name raw structure corrupt");
    throw 普通查询状态(状态);
}

void 补名称角色键保护(const 名称原始全集& 原始, 名称保护读集& 保护) {
    if (std::none_of(原始.项组.begin(), 原始.项组.end(),
        [](const auto& 项) { return 项.角色.has_value(); })) return;
    std::vector<稳定编码> 身份(原始.指代键快照.begin(), 原始.指代键快照.end());
    std::sort(身份.begin(), 身份.end());
    const auto 读取 = 全局基础数据集.查询节点组完整结构(身份);
    if (读取.状态 == 基础结构操作状态::资源失败)
        throw 概念名称关系查询状态::资源失败;
    if (读取.状态 != 基础结构操作状态::已完成 || 读取.节点组.size() != 身份.size())
        throw std::logic_error("name role schema receipt invalid");
    std::vector<基础联合节点快照> 快照;
    for (std::size_t i = 0; i < 身份.size(); ++i) {
        const auto& 项 = 读取.节点组[i];
        if (项.查询节点 != 身份[i] || !项.快照 || !项.快照->结构.字段组.empty())
            throw std::logic_error("name role schema corrupt");
        快照.push_back(*项.快照);
    }
    并名称保护(保护, 快照);
}

void 核指代名称同概念组织(const 指代概念信息& 概念,
    名称保护读集& 保护) {
    std::lock_guard 锁(概念名称关系互斥);
    const auto 同概念 = 读取名称原始全集(概念.节点, std::nullopt, std::nullopt, true);
    核名称原始保护状态(同概念.状态);
    并名称保护(保护, 同概念.快照组);
    补名称角色键保护(同概念, 保护);
    std::vector<稳定编码> 名称身份;
    std::set<std::tuple<稳定编码, 稳定编码, 指代名称角色>> 名称键;
    std::set<稳定编码> 首选语言;
    for (const auto& 项 : 同概念.项组) {
        if (!项.角色 || 项.概念 != 概念.节点
            || !名称键.emplace(项.语言, 项.词条, *项.角色).second)
            throw std::logic_error("pronoun name membership duplicated or mistyped");
        if (*项.角色 == 指代名称角色::首选名称
            && !首选语言.insert(项.语言).second)
            throw std::logic_error("pronoun preferred name duplicated");
        名称身份.push_back(项.快照.结构.节点.编码);
    }
    std::sort(名称身份.begin(), 名称身份.end());
    if (名称身份 != 概念.名称关系)
        throw std::logic_error("pronoun name reverse membership corrupt");
}

} // namespace

概念_名称关系类::概念_名称关系类(
    新_词类& 词服务,
    概念_特征类& 特征概念服务,
    概念_存在类& 存在概念服务, 概念_动态类& 动态概念服务) noexcept
    : 词服务_(词服务),
      特征概念服务_(特征概念服务),
      存在概念服务_(存在概念服务), 动态概念服务_(动态概念服务) {}

概念_名称关系类::~概念_名称关系类() noexcept {
    std::lock_guard 锁(概念名称关系互斥);
    if (名称恢复所有者 != this) return;
    for (auto* 键 : 名称结构键组) *键 = {};
    概念名称关系根节点 = {};
    指代名称键 = {};
    名称恢复所有者 = nullptr;
}

基础持久状态 概念_名称关系类::恢复当前权威(
    const 基础持久视图& 视图, bool 核同冷建实例) noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    std::shared_ptr<基础持久运行包> 会话;
    const auto 核同 = [&](S 状态) {
        return 会话 && 会话->读取().get() != &视图 ? S::前提已变化 : 状态;
    };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return S::入口拒绝;
        if (核同(S::已读取) != S::已读取) return S::前提已变化;
        const auto 键 = 读取基础结构自键(视图, 名称结构标记组);
        if (键.状态 == B::节点不存在) return 核同(S::材料不完整);
        if (键.状态 == B::资源失败) return 核同(S::资源失败);
        if (键.状态 != B::已完成 || 键.节点组.size() != 名称结构键组.size())
            return 核同(S::结构冲突);

        std::lock_guard 锁(概念名称关系互斥);
        const auto 有已绑定键 = [](const auto& 组) {
            return std::ranges::any_of(组, 有效);
        };
        if (核同冷建实例) {
            if ((名称恢复所有者 && 名称恢复所有者 != this) || !有效(概念名称关系根节点))
                return 核同(S::入口拒绝);
            for (std::size_t i = 0; i < 名称结构键组.size(); ++i)
                if (*名称结构键组[i] != 键.节点组[i]) return 核同(S::结构冲突);
        } else if (名称恢复所有者 || 有效(概念名称关系根节点)
            || std::ranges::any_of(名称结构键组, [](const auto* 项) { return 有效(*项); })
            || 有已绑定键(指代名称键) || 有已绑定键(指代名称待核验键)) {
            return 核同(S::入口拒绝);
        }

        const auto& 数据 = 视图.结构();
        const auto 根类型 = 数据.查询目标字段(键.节点组[1], 键.节点组[0]);
        if (根类型.empty()) return 核同(S::材料不完整);
        if (根类型.size() != 1 || !有效(自然语言组织根节点))
            return 核同(S::结构冲突);
        const auto 根节点 = 根类型.front().所属节点;
        if (核同冷建实例 && 概念名称关系根节点 != 根节点) return 核同(S::结构冲突);
        std::vector<稳定编码> 查询组 = 键.节点组;
        查询组.push_back(根节点);
        查询组.push_back(自然语言组织根节点);
        const std::set<稳定编码> 互异(查询组.begin(), 查询组.end());
        if (互异.size() != 查询组.size()) return 核同(S::结构冲突);
        const auto 联合 = 数据.查询节点组完整结构(查询组);
        if (联合.状态 == B::资源失败) return 核同(S::资源失败);
        if (联合.状态 != B::已完成 || 联合.节点组.size() != 查询组.size())
            return 核同(S::结构冲突);
        const 基础联合节点快照* 根 = nullptr;
        const 基础联合节点快照* 组织 = nullptr;
        for (const auto& 项 : 联合.节点组) {
            if (!项.快照 || 项.快照->结构.节点.编码 != 项.查询节点)
                return 核同(S::结构冲突);
            if (项.查询节点 == 根节点) {
                根 = &*项.快照;
            } else if (项.查询节点 == 自然语言组织根节点) {
                组织 = &*项.快照;
            } else {
                const auto 位置 = std::ranges::find(键.节点组, 项.查询节点);
                if (位置 == 键.节点组.end()
                    || !名称结构自键相符(项.快照->结构,
                        名称结构标记组[位置 - 键.节点组.begin()]))
                    return 核同(S::结构冲突);
            }
        }
        if (!根 || !组织 || 根->结构.字段组.size() != 1
            || 根->结构.字段组.front() != 根类型.front() || 根->入向外部关系组.size() != 1)
            return 核同(S::结构冲突);
        const auto& 父边 = 根->入向外部关系组.front();
        if (父边.类型 != 基础外部关系类型::父子 || 父边.角色或顺序 != 0
            || 父边.源节点 != 自然语言组织根节点 || 父边.目标节点 != 根节点
            || std::ranges::count(组织->出向外部关系组, 父边) != 1)
            return 核同(S::结构冲突);

        if (核同(S::已读取) != S::已读取) return S::前提已变化;
        if (!核同冷建实例) {
            for (std::size_t i = 0; i < 名称结构键组.size(); ++i) *名称结构键组[i] = 键.节点组[i];
            概念名称关系根节点 = 根节点;
        }
        名称恢复所有者 = this;
        return S::已读取;
    } catch (const std::bad_alloc&) { return 核同(S::资源失败); }
    catch (const std::length_error&) { return 核同(S::资源失败); }
    catch (...) { return 核同(S::结构冲突); }
}

std::pair<基础持久状态, std::vector<持久普通名称候选>>
概念_名称关系类::读取当前权威普通名称候选(
    const 基础持久视图& 视图, 稳定编码 词条) const noexcept {
    using S = 基础持久状态;
    std::shared_ptr<基础持久运行包> 会话;
    const auto 失败 = [&](S 状态) -> std::pair<S, std::vector<持久普通名称候选>> {
        return {会话 && 会话->读取().get() != &视图 ? S::前提已变化 : 状态, {}};
    };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话 || !有效(词条)) return 失败(S::入口拒绝);
        if (会话->读取().get() != &视图) return 失败(S::前提已变化);
        名称原始全集 原始;
        {
            std::lock_guard 锁(概念名称关系互斥);
            if (名称恢复所有者 != this) return 失败(S::入口拒绝);
            原始 = 读取名称原始全集(std::nullopt, std::nullopt, 词条, true, &视图);
        }
        if (原始.命中未恢复的指代结构) return 失败(S::格式不支持);
        if (原始.状态 == 指代名称读取状态::资源失败) return 失败(S::资源失败);
        if (原始.状态 != 指代名称读取状态::已读取) return 失败(S::结构冲突);

        std::vector<std::pair<稳定编码, 稳定编码>> 端点组;
        端点组.reserve(原始.项组.size());
        std::set<稳定编码> 概念组;
        for (const auto& 项 : 原始.项组) {
            if (!概念组.insert(项.概念).second) return 失败(S::结构冲突);
            端点组.emplace_back(项.概念, 项.快照.结构.节点.编码);
        }
        std::vector<持久普通名称候选> 候选;
        if (!端点组.empty()) {
            const auto [状态, 种类组] = 存在概念服务_.核验当前权威普通名称端点(视图, 端点组);
            if (状态 != S::已读取) return 失败(状态);
            if (种类组.size() != 端点组.size()) return 失败(S::结构冲突);
            候选.reserve(端点组.size());
            for (std::size_t i = 0; i < 端点组.size(); ++i) {
                const auto& [概念, 名称] = 端点组[i];
                候选.push_back({{名称, 概念, 词条}, 种类组[i]});
            }
            std::ranges::sort(候选, std::less<稳定编码>{},
                [](const 持久普通名称候选& 项) { return 项.关系.节点; });
        }
        std::lock_guard 锁(概念名称关系互斥);
        if (名称恢复所有者 != this) return 失败(S::入口拒绝);
        if (会话->读取().get() != &视图) return 失败(S::前提已变化);
        return {S::已读取, std::move(候选)};
    } catch (const std::bad_alloc&) { return 失败(S::资源失败); }
    catch (const std::length_error&) { return 失败(S::资源失败); }
    catch (...) { return 失败(S::结构冲突); }
}

基础结构操作状态 概念_名称关系类::发表指代名称暖结构自键() const noexcept {
    using S = 基础结构操作状态;
    try {
        std::lock_guard 锁(概念名称关系互斥);
        std::array<基础自键定义, 指代名称暖结构标记.size()> 定义{};
        for (std::size_t i = 0; i < 定义.size(); ++i) 定义[i] = {指代名称暖结构标记[i], 指代名称键[i]};
        return 发表基础结构自键(全局基础数据集, 定义);
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (...) { return S::内部不一致; }
}

基础持久状态 概念_名称关系类::装回指代名称暖结构自键(const 基础持久视图& 视图, bool 核验冷建) noexcept {
    using P = 基础持久状态;
    using S = 基础结构操作状态;
    try {
        const auto 候选 = 读取基础结构自键(视图, 指代名称暖结构标记);
        if (候选.状态 == S::节点不存在) return P::材料不完整;
        if (候选.状态 == S::资源失败) return P::资源失败;
        if (候选.状态 != S::已完成 || 候选.节点组.size() != 指代名称键.size()) return P::结构冲突;
        std::lock_guard 锁(概念名称关系互斥);
        for (std::size_t i = 0; i < 候选.节点组.size(); ++i) {
            const auto 读回 = 视图.结构().查询完整节点结构(候选.节点组[i]);
            if (读回.状态 == S::资源失败) return P::资源失败;
            if (读回.状态 != S::已完成 || !读回.结构
                || !指代名称暖键可识别(*读回.结构, 指代名称暖结构标记[i])) return P::结构冲突;
        }
        if (核验冷建)
            return std::ranges::equal(指代名称键, 候选.节点组) ? P::已读取 : P::结构冲突;
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话 || 名称恢复所有者 != this) return P::入口拒绝;
        if (会话->读取().get() != &视图) return P::前提已变化;
        if (std::ranges::any_of(指代名称键, 有效) || std::ranges::any_of(指代名称待核验键, 有效))
            return P::结构冲突;
        std::ranges::copy(候选.节点组, 指代名称键.begin());
        return P::已读取;
    } catch (const std::bad_alloc&) { return P::资源失败; }
    catch (...) { return P::结构冲突; }
}

指代名称读取状态 概念_名称关系类::初始化指代名称结构() {
    using 状态 = 指代名称读取状态;
    std::lock_guard 锁(概念名称关系互斥);
    if (基础持久运行包::读取已绑定会话(全局基础数据集)) return 状态::依赖缺失;
    if (!结构句柄完整()) return 状态::依赖缺失;
    if (!结构仍存在()) return 状态::结构不一致;
    const auto 根 = 全局基础数据集.查询节点组完整结构(
        {自然语言组织根节点, 概念名称关系根节点,
            节点类型字段, 名称关系根类型, 名称关系节点类型,
            被命名概念字段, 目标词条字段});
    if (根.状态 == 基础结构操作状态::资源失败) return 状态::资源失败;
    if (根.状态 != 基础结构操作状态::已完成) return 状态::读取未完成;
    for (const auto& 项 : 根.节点组) {
        if (!项.快照) return 状态::结构不一致;
        if (项.查询节点 == 概念名称关系根节点) {
            if (项.快照->结构.字段组.size() != 1
                || 项.快照->入向外部关系组.size() != 1
                || 项.快照->入向外部关系组.front().源节点
                    != 自然语言组织根节点
                || 项.快照->入向外部关系组.front().类型
                    != 基础外部关系类型::父子
                || 项.快照->入向外部关系组.front().角色或顺序 != 0)
                return 状态::结构不一致;
        } else if (项.查询节点 != 自然语言组织根节点) {
            const auto 位置 = std::ranges::find_if(名称结构键组, [&](const auto* 键) {
                return *键 == 项.查询节点;
            });
            if (位置 == 名称结构键组.end()
                || !名称结构自键相符(项.快照->结构,
                    名称结构标记组[位置 - 名称结构键组.begin()]))
                return 状态::结构不一致;
        }
    }
    const auto 键状态 = 指代名称键状态();
    if (键状态 == 状态::已读取 || 键状态 == 状态::资源失败)
        return 键状态;
    if (std::any_of(指代名称键.begin(), 指代名称键.end(),
        [](稳定编码 值) { return 有效(值); }))
        return 状态::结构不一致;
    if (std::all_of(指代名称待核验键.begin(), 指代名称待核验键.end(),
        [](稳定编码 值) { return !有效(值); })) {
        const auto 建立 = 全局基础数据集.原子建立节点组(
            std::vector<基础组内新节点>(3));
        if (建立.状态 == 基础结构操作状态::资源失败)
            return 状态::资源失败;
        if (建立.状态 != 基础结构操作状态::已完成)
            return 状态::结构不一致;
        if (建立.节点组.size() != 3)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__,
                L"初始化指代名称结构", L"L1 已发布字段键但返回身份数量错误。");
        std::copy(建立.节点组.begin(), 建立.节点组.end(),
            指代名称待核验键.begin());
    }
    std::set<稳定编码> 身份;
    for (const auto 键 : 指代名称待核验键) {
        if (!有效(键) || !身份.insert(键).second)
            return 状态::结构不一致;
        const auto 读取 = 全局基础数据集.查询完整节点结构(键);
        if (读取.状态 == 基础结构操作状态::资源失败)
            return 状态::资源失败;
        if (读取.状态 != 基础结构操作状态::已完成
            || !读取.结构 || !读取.结构->字段组.empty())
            return 状态::结构不一致;
    }
    指代名称键 = 指代名称待核验键;
    return 状态::已读取;
}

bool 概念_名称关系类::初始化() noexcept {
    try {
        if (基础持久运行包::读取已绑定会话(全局基础数据集)) {
            std::lock_guard 锁(概念名称关系互斥);
            return 名称恢复所有者 == this;
        }
        if (!词服务_.初始化()) return false;
        {
        std::lock_guard 锁(概念名称关系互斥);
        auto 建立独立节点 = [](稳定编码& 节点) {
            if (有效(节点)) return 节点仍存在(节点);
            节点 = 全局基础数据集.新建节点();
            return 有效(节点);
        };
        if (!建立独立节点(节点类型字段)
            || !建立独立节点(名称关系根类型)
            || !建立独立节点(名称关系节点类型)
            || !建立独立节点(被命名概念字段)
            || !建立独立节点(目标词条字段)) {
            return false;
        }
        if (!有效(概念名称关系根节点)) {
            概念名称关系根节点 =
                全局基础数据集.新建节点(自然语言组织根节点);
            if (!有效(概念名称关系根节点)) return false;
        } else if (!节点仍存在(概念名称关系根节点)
            || !有唯一父节点(
                概念名称关系根节点, 自然语言组织根节点)) {
            return false;
        }
        const auto 类型字段组 = 全局基础数据集.查询字段(
            概念名称关系根节点, 节点类型字段);
        if (类型字段组.empty()) {
            if (!有效(全局基础数据集.添加字段节点(
                概念名称关系根节点, 节点类型字段,
                名称关系根类型))) {
                return false;
            }
        } else if (类型字段组.size() != 1
            || !类型为(概念名称关系根节点, 名称关系根类型)) {
            return false;
        }
        if (!结构仍存在()) return false;
        std::array<基础自键定义, 名称结构键组.size()> 定义组;
        for (std::size_t i = 0; i < 定义组.size(); ++i)
            定义组[i] = {名称结构标记组[i], *名称结构键组[i]};
        if (发表基础结构自键(全局基础数据集, 定义组) != 基础结构操作状态::已完成)
            return false;
        }
        return 准备名称核验全集(
            词服务_, 特征概念服务_, 存在概念服务_, 动态概念服务_).状态
                == 指代名称读取状态::已读取;
    } catch (...) {
        return false;
    }
}

新词条归类前态批次结果 概念_名称关系类::解码词条归类前态批次(
    稳定编码 W,稳定编码 F,const 新_特征类& 特征,const 新_特征值类& 值,
    std::span<const 基础联合节点读取项> 批次) const {
    using 状态=新词条归类前态批次状态;
    if(!有效(W) || !有效(F))return {状态::需重新组织,{}};
    const auto find=[&](稳定编码 id)->const 基础联合节点读取项* {
        const auto it=std::find_if(批次.begin(),批次.end(),[&](const auto& item){return item.查询节点==id;});
        return it==批次.end() ? nullptr : &*it;
    };
    const auto wordItem=find(W);
    if(!wordItem)return {状态::需补快照,{}, {W}};
    if(!wordItem->快照)return {状态::需重新组织,{}};
    const auto word=词服务_.解码词条快照(*wordItem->快照);
    if(word.状态==新词条快照解码状态::未初始化)return {状态::依赖未就绪,{}};
    if(word.状态==新词条快照解码状态::非本类节点)return {状态::需重新组织,{}};
    if(word.状态!=新词条快照解码状态::已解码 || !word.信息)
        return {状态::结构不可解码,{}};
    if(!word.信息->挂接 || std::find(word.信息->挂接->特征节点组.begin(),
        word.信息->挂接->特征节点组.end(),F)==word.信息->挂接->特征节点组.end())
        return {状态::需重新组织,{}};
    const auto names=从词条快照发现名称(*wordItem->快照);
    if(names.状态==新名称快照解码状态::未初始化)return {状态::依赖未就绪,{}};
    if(names.状态!=新名称快照解码状态::已解码)return {状态::结构不可解码,{}};
    std::set<稳定编码> 缺少,共享概念,普通概念,材料节点;
    std::vector<新名称快照原始信息> 名称组;
    for(const auto N:names.名称节点组) {
        const auto item=find(N);
        if(!item){缺少.insert(N);continue;}
        if(!item->快照)return {状态::结构不可解码,{}};
        auto decoded=解码名称快照(*item->快照);
        if(decoded.状态==新名称快照解码状态::未初始化)return {状态::依赖未就绪,{}};
        if(decoded.状态!=新名称快照解码状态::已解码 || !decoded.信息 || decoded.信息->词条!=W)
            return {状态::结构不可解码,{}};
        共享概念.insert(decoded.信息->概念);
        if(!decoded.信息->角色)普通概念.insert(decoded.信息->概念);
        名称组.push_back(std::move(*decoded.信息));
    }
    auto feature=特征.解码顶层名称挂接特征快照(F,批次);
    if(feature.状态==新名称挂接特征快照状态::未初始化)return {状态::依赖未就绪,{}};
    if(feature.状态==新名称挂接特征快照状态::能力未支持)return {状态::能力未支持,{}};
    if(feature.状态==新名称挂接特征快照状态::信息不存在
        || feature.状态==新名称挂接特征快照状态::非本类节点)return {状态::需重新组织,{}};
    if(feature.状态==新名称挂接特征快照状态::需补快照)
        缺少.insert(feature.需补节点组.begin(),feature.需补节点组.end());
    else if(feature.状态!=新名称挂接特征快照状态::已解码 || !feature.信息)
        return {状态::结构不可解码,{}};
    新名称挂接概念批次结果 conceptResult;
    if(feature.信息) {
        conceptResult=特征概念服务_.解码名称挂接概念批次(feature.信息->特征概念节点,批次);
        if(conceptResult.状态==新名称挂接概念批次状态::未初始化
            || conceptResult.状态==新名称挂接概念批次状态::槽未建立)return {状态::依赖未就绪,{}};
        if(conceptResult.状态==新名称挂接概念批次状态::不相容)return {状态::需重新组织,{}};
        if(conceptResult.状态==新名称挂接概念批次状态::能力未支持)return {状态::能力未支持,{}};
        if(conceptResult.状态==新名称挂接概念批次状态::需补快照)
            缺少.insert(conceptResult.需补节点组.begin(),conceptResult.需补节点组.end());
        else if(conceptResult.状态!=新名称挂接概念批次状态::已解码
            || !conceptResult.定义 || !conceptResult.类型根)return {状态::结构不可解码,{}};
    }
    if(!缺少.empty())return {状态::需补快照,{}, {缺少.begin(),缺少.end()}};
    if(!feature.信息 || !conceptResult.定义 || !conceptResult.类型根)
        return {状态::结构不可解码,{}};
    共享概念.insert(feature.概念节点组.begin(),feature.概念节点组.end());
    std::vector<新特征值信息> 材料组;
    for(const auto C:共享概念) {
        const auto item=find(C);
        if(!item)缺少.insert(C);
        else if(!item->快照)return {状态::需重新组织,{}};
    }
    if(!缺少.empty())return {状态::需补快照,{}, {缺少.begin(),缺少.end()}};
    新词条归类前态 out{word.信息->词条,word.信息->挂接->场景,std::move(*feature.信息),
        *conceptResult.类型根,std::move(*conceptResult.定义),std::move(材料组),std::move(名称组),
        {普通概念.begin(),普通概念.end()},{共享概念.begin(),共享概念.end()}};
    return {状态::已读取,std::move(out)};
}

新词条归类联合来源结果 概念_名称关系类::读取词条归类联合来源(
    稳定编码 W,稳定编码 F,稳定编码 R,const 新词典归类信息概念组& 概念组,
    const 新_特征类& 特征,const 新_特征值类& 值,const std::function<bool()>& 停止,
    std::optional<稳定编码> 主体,const 新_存在类* 存在) const {
    using 状态=新词条归类前态读取状态;
    using 前态状态=新词条归类前态批次状态;
    using 材料状态=新词典归类参数批次状态;
    try {
        if(主体.has_value() != (存在!=nullptr))throw std::invalid_argument("classification actor source incomplete");
        if(!有效(W) || !有效(F) || !有效(R) || (主体 && !有效(*主体)))return {状态::需重新组织,{}};
        std::set<稳定编码> 请求{W,F,R};
        if(主体)请求.insert(*主体);
        for(;;) {
            if(停止 && 停止())return {状态::已停止,{}};
            const auto batch=全局基础数据集.查询节点组完整结构({请求.begin(),请求.end()});
            if(batch.状态==基础结构操作状态::资源失败)return {状态::资源失败,{}};
            if(batch.状态!=基础结构操作状态::已完成 || batch.节点组.size()!=请求.size())
                return {状态::结构不可解码,{}};
            auto 前态=解码词条归类前态批次(W,F,特征,值,batch.节点组);
            auto 材料=词服务_.取得语言服务().解码词典归类参数批次(R,概念组,batch.节点组);
            switch(前态.状态) {
            case 前态状态::需重新组织:return {状态::需重新组织,{}};
            case 前态状态::依赖未就绪:return {状态::依赖未就绪,{}};
            case 前态状态::能力未支持:return {状态::能力未支持,{}};
            case 前态状态::结构不可解码:return {状态::结构不可解码,{}};
            default:break;
            }
            switch(材料.状态) {
            case 材料状态::信息不存在:return {状态::需重新组织,{}};
            case 材料状态::未初始化:return {状态::依赖未就绪,{}};
            case 材料状态::结构不可解码:return {状态::结构不可解码,{}};
            default:break;
            }
            std::optional<新主体身份批次结果> actor,actorConcept;
            if(主体) {
                using AS=新主体身份批次状态;
                actor=存在->解码主体存在身份批次(*主体,batch.节点组);
                if(actor->状态==AS::未初始化)return {状态::依赖未就绪,{}};
                if(actor->状态==AS::不存在或非本类 || actor->状态==AS::清理中)
                    return {状态::需重新组织,{}};
                if(actor->状态==AS::结构不可解码)return {状态::结构不可解码,{}};
                if(actor->状态==AS::已解码) {
                    if(!actor->专属概念节点)return {状态::结构不可解码,{}};
                    actorConcept=存在概念服务_.解码专属存在概念身份批次(*actor->专属概念节点,*主体,batch.节点组);
                    if(actorConcept->状态==AS::未初始化)return {状态::依赖未就绪,{}};
                    if(actorConcept->状态==AS::不存在或非本类 || actorConcept->状态==AS::清理中
                        || actorConcept->状态==AS::结构不可解码)return {状态::结构不可解码,{}};
                }
            }
            if(前态.状态==前态状态::需补快照 || 材料.状态==材料状态::需补快照
                || (actor && actor->状态==新主体身份批次状态::需补快照)
                || (actorConcept && actorConcept->状态==新主体身份批次状态::需补快照)) {
                const auto before=请求.size();
                请求.insert(前态.需补节点组.begin(),前态.需补节点组.end());
                请求.insert(材料.需补节点组.begin(),材料.需补节点组.end());
                if(actor)请求.insert(actor->需补节点组.begin(),actor->需补节点组.end());
                if(actorConcept)请求.insert(actorConcept->需补节点组.begin(),actorConcept->需补节点组.end());
                if(请求.size()==before)throw std::logic_error("classification joint source dependency did not advance");
                std::this_thread::yield();continue;
            }
            if(前态.状态!=前态状态::已读取 || !前态.信息
                || 材料.状态!=材料状态::已解码 || !材料.信息)
                return {状态::结构不可解码,{}};
            const auto& 内容=材料.信息->直接内容组;
            const auto find=[&](稳定编码 ft) { return std::find_if(内容.begin(),内容.end(),
                [&](const auto& item){return item.特征类型==ft;}); };
            const auto target=find(概念组.目标词条FT), adopted=find(概念组.采用概念FT);
            if(target==内容.end() || adopted==内容.end()
                || target->内容.种类!=正式内容值种类::词条引用
                || target->内容.状态!=正式内容值状态::已知 || !target->内容.值
                || adopted->内容.种类!=正式内容值种类::概念引用)
                return {状态::结构不可解码,{}};
            const auto word=std::get_if<稳定编码>(&*target->内容.值);
            if(!word)return {状态::结构不可解码,{}};
            if(*word!=W)return {状态::需重新组织,{}};
            std::optional<稳定编码> C;
            if(adopted->内容.状态==正式内容值状态::已知) {
                if(!adopted->内容.值)return {状态::结构不可解码,{}};
                const auto conceptValue=std::get_if<稳定编码>(&*adopted->内容.值);
                if(!conceptValue || !有效(*conceptValue))return {状态::结构不可解码,{}};
                C=*conceptValue;
                auto& 共享=前态.信息->共享概念组;
                共享.push_back(*C);std::sort(共享.begin(),共享.end());
                共享.erase(std::unique(共享.begin(),共享.end()),共享.end());
            } else if(adopted->内容.状态!=正式内容值状态::当前未知 || adopted->内容.值) {
                return {状态::结构不可解码,{}};
            }
            std::optional<新词条归类主体来源> actorOutput;
            if(主体) {
                using AS=新主体身份批次状态;
                if(!actor || !actorConcept || actor->状态!=AS::已解码 || actorConcept->状态!=AS::已解码
                    || !actor->专属概念节点)return {状态::结构不可解码,{}};
                auto precondition=std::move(actor->窄预期);
                auto& extra=actorConcept->窄预期;
                precondition.节点组.insert(precondition.节点组.end(),extra.节点组.begin(),extra.节点组.end());
                precondition.字段集合组.insert(precondition.字段集合组.end(),extra.字段集合组.begin(),extra.字段集合组.end());
                actorOutput=新词条归类主体来源{*主体,*actor->专属概念节点,std::move(precondition)};
            }
            return {状态::已读取,新词条归类联合来源{std::move(*前态.信息),R,std::move(*材料.信息),C,std::move(actorOutput)}};
        }
    } catch(const std::bad_alloc&) {return {状态::资源失败,{}};}
    catch(const std::length_error&) {return {状态::资源失败,{}};}
}

新词条归类前态读取结果 概念_名称关系类::读取词条归类前态(
    稳定编码 W,稳定编码 F,const 新_特征类& 特征,const 新_特征值类& 值,
    const std::function<bool()>& 停止) const {
    using 状态=新词条归类前态读取状态;
    using 批状态=新词条归类前态批次状态;
    try {
        if(!有效(W) || !有效(F))return {状态::需重新组织,{}};
        std::set<稳定编码> 请求{W,F};
        for(;;) {
            if(停止 && 停止())return {状态::已停止,{}};
            const auto batch=全局基础数据集.查询节点组完整结构({请求.begin(),请求.end()});
            if(batch.状态==基础结构操作状态::资源失败)return {状态::资源失败,{}};
            if(batch.状态!=基础结构操作状态::已完成 || batch.节点组.size()!=请求.size())
                return {状态::结构不可解码,{}};
            auto decoded=解码词条归类前态批次(W,F,特征,值,batch.节点组);
            switch(decoded.状态) {
            case 批状态::已读取:return {状态::已读取,std::move(decoded.信息)};
            case 批状态::需重新组织:return {状态::需重新组织,{}};
            case 批状态::依赖未就绪:return {状态::依赖未就绪,{}};
            case 批状态::能力未支持:return {状态::能力未支持,{}};
            case 批状态::结构不可解码:return {状态::结构不可解码,{}};
            case 批状态::需补快照: {
                const auto before=请求.size();请求.insert(decoded.需补节点组.begin(),decoded.需补节点组.end());
                if(请求.size()==before)throw std::logic_error("classification source dependency did not advance");
                std::this_thread::yield();break;
            }
            }
        }
    } catch(const std::bad_alloc&) {return {状态::资源失败,{}};}
    catch(const std::length_error&) {return {状态::资源失败,{}};}
}

新名称快照发现结果 概念_名称关系类::从词条快照发现名称(const 基础联合节点快照& 快照) const {
    using 状态=新名称快照解码状态;
    std::lock_guard 锁(概念名称关系互斥);
    if(!有效(目标词条字段))return {状态::未初始化,{}};
    const auto W=快照.结构.节点.编码;
    if(!有效(W))return {状态::结构不可解码,{}};
    std::vector<稳定编码> 名称;
    for(const auto& field:快照.入向字段组)if(field.字段节点==目标词条字段) {
        const auto* ref=std::get_if<稳定编码>(&field.内容);
        if(!ref || *ref!=W || !有效(field.所属节点))return {状态::结构不可解码,{}};
        名称.push_back(field.所属节点);
    }
    std::sort(名称.begin(),名称.end());
    名称.erase(std::unique(名称.begin(),名称.end()),名称.end());
    return {状态::已解码,std::move(名称)};
}

新名称快照解码结果 概念_名称关系类::解码名称快照(const 基础联合节点快照& 快照) const {
    using 状态=新名称快照解码状态;
    std::lock_guard 锁(概念名称关系互斥);
    for(const auto key:{概念名称关系根节点,节点类型字段,名称关系节点类型,被命名概念字段,目标词条字段})
        if(!有效(key))return {状态::未初始化,{}};
    const auto 有指代键=std::count_if(指代名称键.begin(),指代名称键.end(),[](稳定编码 key){return 有效(key);});
    if(有指代键!=0 && 有指代键!=3)return {状态::未初始化,{}};
    const auto N=快照.结构.节点.编码;
    if(!有效(N))return {状态::结构不可解码,{}};
    std::optional<稳定编码> 类型,C,W,语言,来源;
    std::optional<std::int64_t> 角色;
    for(const auto& field:快照.结构.字段组) {
        std::optional<稳定编码>* target=nullptr;
        if(field.字段节点==节点类型字段)target=&类型;
        else if(field.字段节点==被命名概念字段)target=&C;
        else if(field.字段节点==目标词条字段)target=&W;
        else if(field.字段节点==指代名称键[语言键])target=&语言;
        else if(field.字段节点==指代名称键[来源键])target=&来源;
        if(target) {
            const auto* ref=std::get_if<稳定编码>(&field.内容);
            if(*target || !ref || !有效(*ref))return {状态::结构不可解码,{}};
            *target=*ref;
        } else if(field.字段节点==指代名称键[角色键]) {
            const auto* value=std::get_if<基础值>(&field.内容);
            const auto* number=value ? std::get_if<std::int64_t>(&value->材料) : nullptr;
            if(角色 || !number || *number<1 || *number>3)return {状态::结构不可解码,{}};
            角色=*number;
        }
    }
    if(!类型)return {状态::结构不可解码,{}};
    if(*类型!=名称关系节点类型)return {状态::非本类节点,{}};
    if(!C || !W || 角色.has_value()!=语言.has_value() || 角色.has_value()!=来源.has_value())
        return {状态::结构不可解码,{}};
    std::size_t 父边=0;
    for(const auto& edge:快照.入向外部关系组)if(edge.类型==基础外部关系类型::父子) {
        if(edge.源节点!=概念名称关系根节点 || edge.目标节点!=N || edge.角色或顺序!=0)
            return {状态::结构不可解码,{}};
        ++父边;
    }
    if(父边!=1)return {状态::结构不可解码,{}};
    std::optional<指代名称角色> typedRole;
    if(角色)typedRole=static_cast<指代名称角色>(*角色);
    return {状态::已解码,新名称快照原始信息{N,*C,*W,typedRole,语言,来源}};
}

std::vector<稳定编码> 概念_名称关系类::读取词条当前概念组(稳定编码 W) const {
    std::lock_guard 锁(概念名称关系互斥);
    return 当前概念集合(读取当前词条名称(W));
}

std::vector<新词条当前概念候选> 概念_名称关系类::读取词条当前归类候选(稳定编码 W) const {
    std::lock_guard 锁(概念名称关系互斥);
    std::map<稳定编码, bool> 概念组;
    for (const auto& 项 : 读取当前词条名称(W))
        概念组[项.概念] = 概念组[项.概念] || !项.角色;
    std::vector<新词条当前概念候选> 结果;
    结果.reserve(概念组.size());
    for (const auto& [C, 有普通名称] : 概念组) 结果.push_back({C, 有普通名称});
    return 结果;
}

概念名称关系建立结果 概念_名称关系类::建立或取得名称关系(
    稳定编码 概念节点, 稳定编码 词条节点) noexcept {
    try {
        const auto 组 = 建立或取得名称关系组(词条节点, {概念节点});
        if (组.状态 == 概念名称关系建立状态::已建立
            || 组.状态 == 概念名称关系建立状态::已复用)
            return {组.状态, 组.名称关系组.at(0).节点};
        return {组.状态};
    } catch (const std::bad_alloc&) {
        return {概念名称关系建立状态::资源失败};
    } catch (const std::length_error&) {
        return {概念名称关系建立状态::资源失败};
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__,
            L"建立名称关系", L"批量名称返回缺少单项身份，保留已发表事实。");
    }
}

概念名称关系组建立结果 概念_名称关系类::建立或取得名称关系组(
    稳定编码 词条节点, const std::vector<稳定编码>& 概念组) noexcept {
    return 按实时名称材料执行([&]() -> 概念名称关系组建立结果 {
        bool 已发布 = false;
        try {
            if (!有效(词条节点) || 概念组.empty()) return {};
            std::vector<稳定编码> 有序概念;
            有序概念.reserve(概念组.size());
            std::set<稳定编码> 已见概念;
            for (const auto C : 概念组) {
                if (!有效(C)) return {};
                if (已见概念.insert(C).second) 有序概念.push_back(C);
            }
            std::lock_guard 锁(概念名称关系互斥);
            if (!节点仍存在(概念名称关系根节点) || !词服务_.已装配概念挂接()
                || !词服务_.是词条节点(词条节点))
                return {概念名称关系建立状态::依赖不存在};

            std::vector<概念类别> 类别组;
            类别组.reserve(有序概念.size());
            for (const auto C : 有序概念) {
                const auto 类别 = 识别概念类别(C, 特征概念服务_, 存在概念服务_, 动态概念服务_);
                if (!类别) return {概念名称关系建立状态::依赖不存在};
                类别组.push_back(*类别);
            }
            概念名称关系组建立结果 结果;
            结果.名称关系组.reserve(有序概念.size());
            for (std::size_t i = 0; i < 有序概念.size(); ++i) {
                const auto C = 有序概念[i];
                const auto 名称 = 读取当前词条名称(词条节点);
                const auto 已有 = std::find_if(名称.begin(), 名称.end(),
                    [&](const auto& 项) { return !项.角色 && 项.概念 == C; });
                if (已有 != 名称.end()) {
                    结果.名称关系组.push_back({已有->快照.结构.节点.编码, C, 词条节点});
                    continue;
                }
                const auto 请求 = 构造名称建立(C, 词条节点);
                const auto 类别 = 类别组[i];
                auto 封存 = 类别 == 概念类别::动态
                    ? 动态概念服务_.封存建立名称参与(请求, 0, C)
                    : (类别 == 概念类别::特征 || 类别 == 概念类别::特征类别根)
                        ? 特征概念服务_.封存建立名称参与(请求, 0, C)
                        : 存在概念服务_.封存建立名称参与(请求, 0, C);
                if (封存.状态 != 基础节点组追加状态::已完成) throw 封存.状态;
                if (!封存.片段) throw std::logic_error("name publication has no sealed fragment");
                const auto 发布 = 词服务_.发布名称挂接变化(词条节点, C, {*封存.片段});
                if (发布.状态 != 基础节点组追加状态::已完成) throw 发布.状态;
                已发布 = true;
                结果.名称关系组.push_back({发布.附加片段回执组.at(0).新节点组().at(0), C, 词条节点});
                结果.新状态 = 发布.新状态;
                结果.变化动态 = 发布.变化动态;
                结果.动态原因 = 发布.动态原因;
            }
            结果.状态 = 已发布 ? 概念名称关系建立状态::已建立 : 概念名称关系建立状态::已复用;
            return 结果;
        } catch (基础节点组追加状态 状态) {
            if (已发布) 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__,
                L"建立名称关系组", L"联合发布后发生依赖错误，保留已发表事实。");
            if (本轮名称材料已变化(状态)) throw;
            return {普通发布失败(状态)};
        } catch (const std::bad_alloc&) {
            if (已发布) 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__,
                L"建立名称关系组", L"联合发布后发生资源错误，保留已发表事实。");
            return {概念名称关系建立状态::资源失败};
        } catch (const std::length_error&) {
            if (已发布) 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__,
                L"建立名称关系组", L"联合发布后发生长度错误，保留已发表事实。");
            return {概念名称关系建立状态::资源失败};
        } catch (const std::exception& 异常) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"建立名称关系组", L"名称联合发布发生工程异常，保留已发表事实。", 异常.what());
        } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"建立名称关系组", L"名称联合发布发生未知工程异常，保留已发表事实。"); }
    });
}

概念名称关系删除状态 概念_名称关系类::删除名称关系(稳定编码 N) noexcept {
    return 按实时名称材料执行([&]() -> 概念名称关系删除状态 {
        try {
            if (!有效(N)) return 概念名称关系删除状态::输入不合法;
            std::lock_guard 锁(概念名称关系互斥);
            if (!节点仍存在(N)) return 概念名称关系删除状态::不存在;
            if (!类型为(N, 名称关系节点类型)) return 概念名称关系删除状态::输入不合法;
            if (!词服务_.已装配概念挂接()) return 概念名称关系删除状态::依赖已变化;
            const auto 项 = 读取当前名称(N);
            if (项.角色) return 概念名称关系删除状态::输入不合法;
            const auto 类别 = 识别概念类别(项.概念, 特征概念服务_, 存在概念服务_, 动态概念服务_);
            if (!类别) return 概念名称关系删除状态::结构不一致;
            const auto 自身 = 封存名称删除(项);
            if (自身.状态 != 基础节点组追加状态::已完成) return 普通删除失败(自身.状态);
            const auto 反向 = *类别 == 概念类别::动态
                ? 动态概念服务_.封存删除名称参与(项.概念, N)
                : (*类别 == 概念类别::特征 || *类别 == 概念类别::特征类别根)
                    ? 特征概念服务_.封存删除名称参与(项.概念, N)
                    : 存在概念服务_.封存删除名称参与(项.概念, N);
            if (反向.状态 != 基础节点组追加状态::已完成) return 普通删除失败(反向.状态);
            const auto 发布 = 词服务_.发布名称挂接变化(项.词条,
                项.概念, {自身.片段.value(), 反向.片段.value()}, true);
            return 发布.状态 == 基础节点组追加状态::已完成
                ? 概念名称关系删除状态::已删除 : 普通删除失败(发布.状态);
        } catch (基础节点组追加状态 状态) {
            if (本轮名称材料已变化(状态)) throw;
            return 普通删除失败(状态);
        } catch (const std::bad_alloc&) { return 概念名称关系删除状态::资源失败;
        } catch (const std::length_error&) { return 概念名称关系删除状态::资源失败;
        } catch (const std::exception& 异常) {
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"删除名称关系", L"名称联合删除发生工程异常。", 异常.what());
        } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"删除名称关系", L"名称联合删除发生未知工程异常。"); }
    });
}

概念名称关系查询结果 概念_名称关系类::获取名称关系(
    稳定编码 名称关系节点) const noexcept {
    概念名称关系查询结果 结果;
    try {
        if (!有效(名称关系节点)) return 结果;
        const auto 全集 = 准备名称核验全集(
            词服务_, 特征概念服务_, 存在概念服务_, 动态概念服务_,nullptr,std::nullopt,名称关系节点);
        if (全集.状态 != 指代名称读取状态::已读取) {
            结果.状态 = 普通查询状态(全集.状态); return 结果;
        }
        for (const auto& 项 : 全集.普通)
            if (项.节点 == 名称关系节点) {
                结果.状态 = 概念名称关系查询状态::已找到;
                结果.信息 = 项;
                return 结果;
            }
        for (const auto& 项 : 全集.指代)
            if (项.节点 == 名称关系节点) {
                结果.状态 = 概念名称关系查询状态::已找到;
                结果.信息 = 概念名称关系信息{
                    项.节点, 项.概念.节点, 项.词条.节点};
                return 结果;
            }
        结果.状态 = 概念名称关系查询状态::未找到;
        return 结果;
    } catch (const std::bad_alloc&) {
        结果.状态 = 概念名称关系查询状态::资源失败;
        return 结果;
    } catch (const std::length_error&) {
        结果.状态 = 概念名称关系查询状态::资源失败;
        return 结果;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__,
            L"获取名称关系", L"混合名称读取发生工程异常。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__,
            L"获取名称关系", L"混合名称读取发生未知工程异常。");
    }
}

概念名称关系列表查询结果 概念_名称关系类::查询概念名称(
    稳定编码 概念节点) const noexcept {
    概念名称关系列表查询结果 结果;
    try {
        if (!有效(概念节点)) return 结果;
        std::optional<指代概念查询结果> 指代概念;
        if (!识别概念类别(概念节点, 特征概念服务_, 存在概念服务_, 动态概念服务_))
            指代概念 = 存在概念服务_.获取指代概念(概念节点);
        if (指代概念 && 指代概念->状态 != 指代概念查询状态::已找到
            && 指代概念->状态 != 指代概念查询状态::未找到
            && 指代概念->状态 != 指代概念查询状态::输入拒绝
            && 指代概念->状态 != 指代概念查询状态::依赖缺失) {
            结果.状态 = 普通查询状态(映射指代状态(指代概念->状态));
            return 结果;
        }
        const auto 全集 = 准备名称核验全集(
            词服务_, 特征概念服务_, 存在概念服务_, 动态概念服务_,nullptr,概念节点);
        if (全集.状态 != 指代名称读取状态::已读取) {
            结果.状态 = 普通查询状态(全集.状态); return 结果;
        }
        for (const auto& 项 : 全集.普通)
            if (项.概念节点 == 概念节点) 结果.名称关系节点组.push_back(项.节点);
        for (const auto& 项 : 全集.指代)
            if (项.概念.节点 == 概念节点) 结果.名称关系节点组.push_back(项.节点);
        std::sort(结果.名称关系节点组.begin(), 结果.名称关系节点组.end());
        if (指代概念 && 指代概念->状态 == 指代概念查询状态::已找到) {
            if (!指代概念->信息
                || 结果.名称关系节点组 != 指代概念->信息->名称关系) {
                结果.名称关系节点组.clear();
                结果.状态 = 概念名称关系查询状态::读取漂移;
                return 结果;
            }
        }
        结果.状态 = 结果.名称关系节点组.empty()
            ? 概念名称关系查询状态::未找到
            : 概念名称关系查询状态::已找到;
        return 结果;
    } catch (const std::bad_alloc&) {
        结果.名称关系节点组.clear();
        结果.状态 = 概念名称关系查询状态::资源失败;
        return 结果;
    } catch (const std::length_error&) {
        结果.名称关系节点组.clear();
        结果.状态 = 概念名称关系查询状态::资源失败;
        return 结果;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__,
            L"查询概念名称", L"混合名称列表读取发生工程异常。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__,
            L"查询概念名称", L"混合名称列表读取发生未知工程异常。");
    }
}

概念名称关系列表查询结果 概念_名称关系类::查询词条候选概念(
    稳定编码 词条节点) const noexcept {
    概念名称关系列表查询结果 结果;
    try {
        if (!有效(词条节点)) return 结果;
        const auto 词 = 词服务_.获取词条(词条节点);
        if (词.状态 == 新词条查询状态::资源失败) {
            结果.状态 = 概念名称关系查询状态::资源失败;
            return 结果;
        }
        if (词.状态 != 新词条查询状态::已找到) {
            结果.状态 = 词.状态 == 新词条查询状态::未找到
                ? 概念名称关系查询状态::未找到
                : 词.状态 == 新词条查询状态::输入不合法
                    ? 概念名称关系查询状态::输入不合法
                    : 概念名称关系查询状态::结构不一致;
            return 结果;
        }
        if (!词.信息) {
            结果.状态 = 概念名称关系查询状态::结构不一致;
            return 结果;
        }
        // 查询只涉及该词条的完整候选；复用现有保护口的正式端点及快照核同，
        // 不再为返回一个词条的候选而完整审计其它全部词条的名称。
        const auto 候选 = 读取词条名称候选保护(词条节点);
        结果.状态 = 候选.状态;
        if (候选.状态 != 概念名称关系查询状态::已找到) return 结果;
        结果.名称关系节点组.reserve(候选.候选组.size());
        for (const auto& 项 : 候选.候选组)
            结果.名称关系节点组.push_back(std::visit(
                [](const auto& 信息) { return 信息.节点; }, 项));
        return 结果;
    } catch (const std::bad_alloc&) {
        结果.名称关系节点组.clear();
        结果.状态 = 概念名称关系查询状态::资源失败;
        return 结果;
    } catch (const std::length_error&) {
        结果.名称关系节点组.clear();
        结果.状态 = 概念名称关系查询状态::资源失败;
        return 结果;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__,
            L"查询词条候选概念", L"混合名称列表读取发生工程异常。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__,
            L"查询词条候选概念", L"混合名称列表读取发生未知工程异常。");
    }
}

概念名称候选保护结果 概念_名称关系类::读取词条名称候选保护(
    稳定编码 词条) const noexcept {
    using S = 概念名称关系查询状态;
    try {
        if (!有效(词条)) return {};
        const auto 词 = 词服务_.读取词条保护(词条);
        switch (词.状态) {
        case 新词条保护状态::已读取: break;
        case 新词条保护状态::未找到: return {S::未找到, {}, 词.完整保护};
        case 新词条保护状态::输入拒绝: return {};
        case 新词条保护状态::前提已变化: return {S::读取漂移, {}, {}};
        case 新词条保护状态::资源失败: return {S::资源失败, {}, {}};
        default: throw std::logic_error("word protection state invalid");
        }
        if (!词.信息)
            throw std::logic_error("name word protection payload missing");
        名称保护读集 保护;
        并名称保护(保护, 词.完整保护);
        名称原始全集 原始;
        {
            std::lock_guard 锁(概念名称关系互斥);
            原始 = 读取名称原始全集(std::nullopt, std::nullopt, 词条, true);
            核名称原始保护状态(原始.状态);
            并名称保护(保护, 原始.快照组);
            补名称角色键保护(原始, 保护);
        }
        std::vector<概念名称候选正式信息> 候选;
        std::set<稳定编码> 普通概念, 已核指代概念;
        // 不持名称锁调用其它owner；最后以自身登记和完整读集重核。
        for (const auto& 项 : 原始.项组) {
            if (!项.角色) {
                const 概念名称关系信息 信息{项.快照.结构.节点.编码, 项.概念, 项.词条};
                if (!普通概念.insert(项.概念).second)
                    throw std::logic_error("ordinary name endpoints duplicated");
                核普通名称概念保护(信息, 特征概念服务_, 存在概念服务_, 动态概念服务_, 保护);
                候选.emplace_back(信息);
                continue;
            }
            const auto 概念 = 存在概念服务_.读取指代概念保护(项.概念);
            if (概念.状态 != 指代概念查询状态::已找到) {
                if (概念.状态 == 指代概念查询状态::未找到)
                    throw S::依赖已变化;
                const auto 状态 = 映射指代状态(概念.状态);
                if (状态 == 指代名称读取状态::结构不一致
                    || 状态 == 指代名称读取状态::输入拒绝)
                    throw std::logic_error("pronoun endpoint protection invalid");
                throw 普通查询状态(状态);
            }
            if (!概念.信息
                || std::count(概念.信息->名称关系.begin(), 概念.信息->名称关系.end(),
                    项.快照.结构.节点.编码) != 1)
                throw std::logic_error("pronoun endpoint reverse ownership corrupt");
            并名称保护(保护, 概念.完整保护);
            if (已核指代概念.insert(项.概念).second)
                核指代名称同概念组织(*概念.信息, 保护);
            const auto 来源 = 词服务_.取得语言服务().读取知识先天来源保护(项.来源);
            switch (来源.状态) {
            case 新语言知识来源保护状态::已读取: break;
            case 新语言知识来源保护状态::来源不存在: throw S::依赖已变化;
            case 新语言知识来源保护状态::尚未初始化: throw S::读取未完成;
            case 新语言知识来源保护状态::前提已变化: throw S::读取漂移;
            case 新语言知识来源保护状态::资源失败: throw S::资源失败;
            default: throw std::logic_error("pronoun source protection invalid");
            }
            if (!来源.信息 || !来源.语言信息
                || 来源.信息->语言节点 != 项.语言
                || 词.信息->语言节点 != 项.语言
                || 来源.信息->种类 != 新语言知识来源种类::经确认先天定义
                || 来源.信息->固定原文.find(词.信息->规范化词面) == std::string::npos)
                throw std::logic_error("pronoun source language or content corrupt");
            并名称保护(保护, 来源.完整保护);
            候选.emplace_back(指代名称关系信息{项.快照.结构.节点.编码,
                *概念.信息, *词.信息, *来源.语言信息, *项.角色, *来源.信息});
        }
        {
            std::lock_guard 锁(概念名称关系互斥);
            const auto 再读 = 读取名称原始全集(std::nullopt, std::nullopt, 词条, true);
            核名称原始保护状态(再读.状态);
            if (!同一名称全集(原始, 再读)) throw S::读取漂移;
        }
        std::sort(候选.begin(), 候选.end(), [](const auto& 左, const auto& 右) {
            return std::visit([](const auto& 值) { return 值.节点; }, 左)
                < std::visit([](const auto& 值) { return 值.节点; }, 右);
        });
        const auto 状态 = 候选.empty() ? S::未找到 : S::已找到;
        return {状态, std::move(候选), 完成名称保护(保护)};
    } catch (S 状态) { return {状态, {}, {}}; }
    catch (const std::bad_alloc&) { return {S::资源失败, {}, {}}; }
    catch (const std::length_error&) { return {S::资源失败, {}, {}}; }
    catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取词条名称候选保护",
            L"完整混合名称候选保护发生工程故障。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取词条名称候选保护",
            L"完整混合名称候选保护发生未知工程故障。");
    }
}

bool 概念_名称关系类::是概念名称关系节点(
    稳定编码 节点) const noexcept {
    return 获取名称关系(节点).状态 == 概念名称关系查询状态::已找到;
}

指代名称读取结果 概念_名称关系类::获取指代名称关系(
    稳定编码 名称关系节点) const {
    指代名称读取结果 结果;
    if (!有效(名称关系节点)) return 结果;
    const auto 全集 = 准备名称核验全集(
        词服务_, 特征概念服务_, 存在概念服务_, 动态概念服务_, nullptr, std::nullopt, 名称关系节点);
    if (全集.状态 != 指代名称读取状态::已读取) {
        结果.状态 = 全集.状态; return 结果;
    }
    const auto 位置 = std::find_if(全集.指代.begin(), 全集.指代.end(),
        [&](const auto& 项) { return 项.节点 == 名称关系节点; });
    if (位置 == 全集.指代.end()) {
        结果.状态 = 指代名称读取状态::未找到; return 结果;
    }
    结果.状态 = 指代名称读取状态::已读取;
    结果.信息 = *位置;
    return 结果;
}

指代名称列表读取结果 概念_名称关系类::查询指代概念名称(
    稳定编码 概念节点) const {
    指代名称列表读取结果 结果;
    if (!有效(概念节点)) return 结果;
    const auto 概念 = 存在概念服务_.获取指代概念(概念节点);
    结果.状态 = 映射指代状态(概念.状态);
    if (结果.状态 != 指代名称读取状态::已读取) return 结果;
    if (!概念.信息) { 结果.状态 = 指代名称读取状态::结构不一致; return 结果; }
    const auto 全集 = 准备名称核验全集(
        词服务_, 特征概念服务_, 存在概念服务_, 动态概念服务_);
    if (全集.状态 != 指代名称读取状态::已读取) {
        结果.状态 = 全集.状态; return 结果;
    }
    for (const auto& 项 : 全集.指代)
        if (项.概念.节点 == 概念节点) 结果.信息组.push_back(项);
    std::sort(结果.信息组.begin(), 结果.信息组.end(),
        [](const auto& 左, const auto& 右) { return 左.节点 < 右.节点; });
    std::vector<稳定编码> 名称身份;
    for (const auto& 项 : 结果.信息组) 名称身份.push_back(项.节点);
    if (名称身份 != 概念.信息->名称关系) {
        结果.信息组.clear();
        结果.状态 = 指代名称读取状态::读取漂移;
    }
    return 结果;
}

指代名称列表读取结果 概念_名称关系类::查询词条指代名称(
    稳定编码 词条节点) const {
    指代名称列表读取结果 结果;
    if (!有效(词条节点)) return 结果;
    const auto 词 = 词服务_.获取词条(词条节点);
    if (词.状态 == 新词条查询状态::资源失败) {
        结果.状态 = 指代名称读取状态::资源失败; return 结果;
    }
    if (词.状态 != 新词条查询状态::已找到) {
        结果.状态 = 词.状态 == 新词条查询状态::未找到
            ? 指代名称读取状态::依赖缺失
            : 词.状态 == 新词条查询状态::输入不合法
                ? 指代名称读取状态::输入拒绝
                : 指代名称读取状态::结构不一致;
        return 结果;
    }
    if (!词.信息) {
        结果.状态 = 指代名称读取状态::结构不一致;
        return 结果;
    }
    const auto 全集 = 准备名称核验全集(
        词服务_, 特征概念服务_, 存在概念服务_, 动态概念服务_);
    if (全集.状态 != 指代名称读取状态::已读取) {
        结果.状态 = 全集.状态; return 结果;
    }
    for (const auto& 项 : 全集.指代)
        if (项.词条.节点 == 词条节点) 结果.信息组.push_back(项);
    std::sort(结果.信息组.begin(), 结果.信息组.end(),
        [](const auto& 左, const auto& 右) { return 左.节点 < 右.节点; });
    结果.状态 = 指代名称读取状态::已读取;
    return 结果;
}

指代名称变更结果 概念_名称关系类::建立或取得指代名称关系(
    const 指代名称建立请求& 请求) {
    return 按实时名称材料执行([&]() -> 指代名称变更结果 {
        指代名称变更结果 结果;
        try {
            if (!有效(请求.概念节点) || !有效(请求.预期词条.节点)
                || !有效(请求.预期来源.节点)
                || 请求.角色 < 指代名称角色::首选名称
                || 请求.角色 > 指代名称角色::简称) return 结果;
            const auto 词 = 词服务_.获取词条(请求.预期词条.节点);
            if (词.状态 == 新词条查询状态::资源失败) {
                结果.状态 = 指代名称变更状态::资源失败; return 结果;
            }
            if (词.状态 != 新词条查询状态::已找到) {
                结果.状态 = 词.状态 == 新词条查询状态::未找到
                    ? 指代名称变更状态::依赖缺失
                    : 词.状态 == 新词条查询状态::输入不合法
                        ? 指代名称变更状态::输入拒绝
                        : 指代名称变更状态::结构不一致;
                return 结果;
            }
            if (!词.信息) {
                结果.状态 = 指代名称变更状态::结构不一致; return 结果;
            }
            const auto 语言 = 词服务_.取得语言服务().获取语言(词.信息->语言节点);
            if (语言.状态 == 新语言查询状态::资源失败) {
                结果.状态 = 指代名称变更状态::资源失败; return 结果;
            }
            if (语言.状态 != 新语言查询状态::已找到) {
                结果.状态 = 语言.状态 == 新语言查询状态::未找到
                    ? 指代名称变更状态::依赖缺失
                    : 语言.状态 == 新语言查询状态::输入不合法
                        ? 指代名称变更状态::输入拒绝
                        : 指代名称变更状态::结构不一致;
                return 结果;
            }
            if (!语言.信息) {
                结果.状态 = 指代名称变更状态::结构不一致; return 结果;
            }
            const auto 来源 = 词服务_.取得语言服务().获取知识先天来源(
                请求.预期来源.节点);
            if (来源.状态 == 新语言知识状态::读取漂移) throw 基础节点组追加状态::预期不符;
            if (来源.状态 != 新语言知识状态::已完成) {
                结果.状态 = 写状态(映射来源状态(来源.状态)); return 结果;
            }
            if (!来源.信息) {
                结果.状态 = 指代名称变更状态::结构不一致; return 结果;
            }
            const auto 截取 = 标量片段(来源.信息->固定原文,
                请求.来源范围.起始标量, 请求.来源范围.结束标量);
            if (!截取 || *截取 != 词.信息->规范化词面
                || 来源.信息->种类 != 新语言知识来源种类::经确认先天定义
                || 来源.信息->语言节点 != 词.信息->语言节点) return 结果;
            const auto 概念 = 存在概念服务_.获取指代概念(请求.概念节点);
            if (概念.状态 == 指代概念查询状态::依赖已变化
                || 概念.状态 == 指代概念查询状态::读取漂移) throw 基础节点组追加状态::预期不符;
            if (概念.状态 != 指代概念查询状态::已找到) {
                结果.状态 = 写状态(映射指代状态(概念.状态)); return 结果;
            }
            if (!概念.信息) {
                结果.状态 = 指代名称变更状态::结构不一致; return 结果;
            }
            std::lock_guard 锁(概念名称关系互斥);
            if (!节点仍存在(概念名称关系根节点) || !词服务_.已装配概念挂接()) { 结果.状态 = 指代名称变更状态::依赖缺失; return 结果; }
            if (指代名称键状态() != 指代名称读取状态::已读取) {
                结果.状态 = 指代名称变更状态::依赖缺失; return 结果;
            }
            // 首选唯一性只查询本概念，名称添加向词条特征写入单个概念。
            for (const auto& 边 : 全局基础数据集.查询目标字段(请求.概念节点, 被命名概念字段)) {
                const auto 项 = 读取当前名称(边.所属节点);
                if (!项.角色 || 项.语言 != 词.信息->语言节点) continue;
                if (*项.角色 == 指代名称角色::首选名称 && 请求.角色 == 指代名称角色::首选名称
                    && 项.词条 != 词.信息->节点) {
                    结果.状态 = 指代名称变更状态::首选名称冲突;
                    结果.已取得关系身份 = 项.快照.结构.节点.编码; return 结果;
                }
                if (项.词条 == 词.信息->节点 && *项.角色 == 请求.角色) {
                    结果.已取得关系身份 = 项.快照.结构.节点.编码;
                    if (项.来源 != 来源.信息->节点) {
                        结果.状态 = 指代名称变更状态::请求内容冲突; return 结果;
                    }
                    结果.信息 = 指代名称关系信息{*结果.已取得关系身份, *概念.信息,
                        *词.信息, *语言.信息, 请求.角色, *来源.信息};
                    结果.状态 = 指代名称变更状态::已复用;
                    结果.本次处理 = 指代名称本次处理::复用;
                    结果.阶段 = 指代名称核验阶段::已完成核验;
                    return 结果;
                }
            }
            const auto 新名 = 构造名称建立(请求.概念节点, 词.信息->节点,
                请求.角色, 词.信息->语言节点, 来源.信息->节点);
            const auto 封存 = 存在概念服务_.封存建立名称参与(新名, 0, 请求.概念节点);
            if (封存.状态 != 基础节点组追加状态::已完成) {
                结果.状态 = 写状态(封存.状态); return 结果;
            }
            auto 当前概念 = *概念.信息;
            当前概念.名称关系.reserve(当前概念.名称关系.size() + 1);
            const auto 发布 = 词服务_.发布名称挂接变化(词.信息->节点,
                请求.概念节点, {封存.片段.value()});
            if (发布.状态 != 基础节点组追加状态::已完成) {
                结果.状态 = 写状态(发布.状态); return 结果;
            }
            结果.已取得关系身份 = 发布.附加片段回执组.at(0).新节点组().at(0);
            结果.本次处理 = 指代名称本次处理::新建;
            当前概念.名称关系.push_back(*结果.已取得关系身份);
            std::sort(当前概念.名称关系.begin(), 当前概念.名称关系.end());
            结果.信息 = 指代名称关系信息{*结果.已取得关系身份, std::move(当前概念),
                *词.信息, *语言.信息, 请求.角色, *来源.信息};
            结果.阶段 = 指代名称核验阶段::已完成核验;
            结果.状态 = 指代名称变更状态::已建立;
            return 结果;
        } catch (基础节点组追加状态 状态) {
            if (本轮名称材料已变化(状态)) throw;
            结果.状态 = 写状态(状态); return 结果;
        } catch (const std::bad_alloc&) {
            if (!结果.已取得关系身份) { 结果.状态 = 指代名称变更状态::资源失败; return 结果; }
            结果.信息.reset(); 结果.状态 = 指代名称变更状态::工程未完成;
            结果.取得身份后异常 = std::current_exception(); return 结果;
        } catch (const std::length_error&) {
            if (!结果.已取得关系身份) { 结果.状态 = 指代名称变更状态::资源失败; return 结果; }
            结果.信息.reset(); 结果.状态 = 指代名称变更状态::工程未完成;
            结果.取得身份后异常 = std::current_exception(); return 结果;
        } catch (...) {
            if (!结果.已取得关系身份) throw;
            结果.信息.reset();
            结果.状态 = 指代名称变更状态::工程未完成;
            结果.取得身份后异常 = std::current_exception();
            return 结果;
        }
    });
}

指代名称变更结果 概念_名称关系类::删除指代名称关系(稳定编码 N) {
    return 按实时名称材料执行([&]() -> 指代名称变更结果 {
        指代名称变更结果 结果;
        try {
            if (!有效(N)) return 结果;
            std::lock_guard 锁(概念名称关系互斥);
            if (!词服务_.已装配概念挂接()) { 结果.状态 = 指代名称变更状态::依赖缺失; return 结果; }
            if (!节点仍存在(N)) { 结果.状态 = 指代名称变更状态::不存在; return 结果; }
            if (!类型为(N, 名称关系节点类型)) return 结果;
            const auto 项 = 读取当前名称(N);
            if (!项.角色) return 结果;
            const auto 自身 = 封存名称删除(项);
            if (自身.状态 != 基础节点组追加状态::已完成) {
                结果.状态 = 写状态(自身.状态); return 结果;
            }
            const auto 反向 = 存在概念服务_.封存删除名称参与(项.概念, N);
            if (反向.状态 != 基础节点组追加状态::已完成) {
                结果.状态 = 写状态(反向.状态); return 结果;
            }
            const auto 发布 = 词服务_.发布名称挂接变化(项.词条,
                项.概念, {自身.片段.value(), 反向.片段.value()}, true);
            if (发布.状态 != 基础节点组追加状态::已完成) {
                结果.状态 = 写状态(发布.状态); return 结果;
            }
            结果.已取得关系身份 = N;
            结果.本次处理 = 指代名称本次处理::删除;
            结果.阶段 = 指代名称核验阶段::已完成核验;
            结果.状态 = 指代名称变更状态::已删除;
            return 结果;
        } catch (基础节点组追加状态 状态) {
            if (本轮名称材料已变化(状态)) throw;
            结果.状态 = 写状态(状态); return 结果;
        } catch (const std::bad_alloc&) {
            if (!结果.已取得关系身份) { 结果.状态 = 指代名称变更状态::资源失败; return 结果; }
            结果.信息.reset(); 结果.状态 = 指代名称变更状态::工程未完成;
            结果.取得身份后异常 = std::current_exception(); return 结果;
        } catch (const std::length_error&) {
            if (!结果.已取得关系身份) { 结果.状态 = 指代名称变更状态::资源失败; return 结果; }
            结果.信息.reset(); 结果.状态 = 指代名称变更状态::工程未完成;
            结果.取得身份后异常 = std::current_exception(); return 结果;
        } catch (...) {
            if (!结果.已取得关系身份) throw;
            结果.状态 = 指代名称变更状态::工程未完成;
            结果.取得身份后异常 = std::current_exception();
            return 结果;
        }
    });
}

} // namespace 海中鱼巣
