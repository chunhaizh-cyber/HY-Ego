#include "基础数据集.持久格式.h"
#include "../核心/治理分段计时.h"
#include "基础数据集.h"
#include "日志系统.h"
#include "容错检查.h"

#include <algorithm>
#include <iterator>
#include <limits>
#include <mutex>
#include <set>
#include <new>
#include <stdexcept>
#include <string_view>
#include <type_traits>
#include <utility>
#include <unordered_map>

#ifndef HY_EGO_CORE_INDEX_AUDIT
#define HY_EGO_CORE_INDEX_AUDIT 0
#endif

namespace 海中鱼巣 {

基础数据集 全局基础数据集;

static std::size_t 新节点初始字段数量(const 基础组内新节点& 节点) noexcept {
    return 节点.字段组.size() + 节点.待解析U64字段.has_value() + 节点.自键标记.has_value();
}

struct 基础封存追加片段::内容 final {
    std::shared_ptr<const int> 数据集身份;
    基础节点组追加请求 请求;
};

struct 基础片段发布回执::内容 final {
    基础封存追加片段 来源;
    std::vector<稳定编码> 新节点, 追加字段, 追加外部关系;
    std::vector<std::vector<稳定编码>> 新节点初始字段;
    std::vector<基础当前字段变化> 当前字段变化;
    std::size_t 赋值数量;
    内容(const 基础封存追加片段& 片段, const std::vector<基础组内新节点>& 节点组,
        std::size_t 字段数, std::size_t 关系数, std::size_t 赋值数, std::size_t 递增数)
        : 来源(片段), 新节点(节点组.size()), 追加字段(字段数), 追加外部关系(关系数),
          新节点初始字段(节点组.size()), 当前字段变化(赋值数+递增数), 赋值数量(赋值数) {
        for (std::size_t i = 0; i < 节点组.size(); ++i)
            新节点初始字段[i].resize(新节点初始字段数量(节点组[i]));
    }
};

基础封存追加片段::基础封存追加片段(std::shared_ptr<const 内容> 值) noexcept
    : 内容_(std::move(值)) {}

基础片段发布回执::基础片段发布回执(std::shared_ptr<const 内容> 值) noexcept
    : 内容_(std::move(值)) {}

bool 基础片段发布回执::对应片段(const 基础封存追加片段& 片段) const noexcept {
    return 内容_ && 片段.内容_ && 内容_->来源.内容_ == 片段.内容_;
}

const std::vector<稳定编码>& 基础片段发布回执::新节点组() const noexcept {
    static const std::vector<稳定编码> 空;
    return 内容_ ? 内容_->新节点 : 空;
}
const std::vector<稳定编码>& 基础片段发布回执::追加字段关系组() const noexcept {
    static const std::vector<稳定编码> 空;
    return 内容_ ? 内容_->追加字段 : 空;
}
const std::vector<稳定编码>& 基础片段发布回执::追加外部关系组() const noexcept {
    static const std::vector<稳定编码> 空;
    return 内容_ ? 内容_->追加外部关系 : 空;
}
const std::vector<std::vector<稳定编码>>& 基础片段发布回执::新节点初始字段关系组() const noexcept {
    static const std::vector<std::vector<稳定编码>> 空;
    return 内容_ ? 内容_->新节点初始字段 : 空;
}
const std::vector<基础当前字段变化>& 基础片段发布回执::当前字段变化组() const noexcept {
    static const std::vector<基础当前字段变化> 空;
    return 内容_ ? 内容_->当前字段变化 : 空;
}

namespace {

bool 有效(基础外部关系类型 类型) noexcept {
    return 类型 == 基础外部关系类型::父子
        || 类型 == 基础外部关系类型::兄弟;
}

bool 联合快照相等(const 基础联合节点快照& 左,
    const 基础联合节点快照& 右) {
    return 左.结构.节点 == 右.结构.节点
        && 左.结构.字段组 == 右.结构.字段组
        && 左.入向外部关系组 == 右.入向外部关系组
        && 左.出向外部关系组 == 右.出向外部关系组
        && 左.入向字段组 == 右.入向字段组;
}

// 正式快照按关系编码严格递增。外部传入的乱序或重复关系仍按原有成员语义核对。
bool 编码严格递增(const auto& 组) {
    for (std::size_t i = 1; i < 组.size(); ++i)
        if (!(组[i - 1].编码 < 组[i].编码)) return false;
    return true;
}

// 容许变化：本体字段相同；原外部关系全部仍在，新增关系另一端不在读取组；原入向字段中来源属于读取组者全部仍在。
bool 联合快照容许新增入向(const 基础联合节点快照& 当前,
    const 基础联合节点快照& 预期, const std::set<稳定编码>& 读取组节点) {
    const auto 按编码 = [](auto 组) {
        std::sort(组.begin(), 组.end(), [](const auto& 左, const auto& 右) { return 左.编码 < 右.编码; });
        return 组;
    };
    if (当前.结构.节点 != 预期.结构.节点) return false;
    if (当前.结构.字段组 != 预期.结构.字段组
        && 按编码(当前.结构.字段组) != 按编码(预期.结构.字段组)) return false;
    // 外部关系：原关系（含类型、角色或顺序）须全部仍在——删除或改变即变化（③）；新增关系只在另一端不属于
    // 读取组时容许（新成员、新下位，①），读取组内节点之间新增关系视为结构变化。
    const auto 关系仍在 = [&](const std::vector<基础外部关系>& 原组, const std::vector<基础外部关系>& 今组, bool 入向) {
        if (原组 == 今组) return true;
        if (编码严格递增(原组) && 编码严格递增(今组)) {
            std::size_t i = 0;
            for (const auto& 今 : 今组) {
                if (i < 原组.size() && !(今.编码 < 原组[i].编码)) {
                    if (原组[i] != 今) return false;
                    ++i;
                } else if (读取组节点.contains(入向 ? 今.源节点 : 今.目标节点)) return false;
            }
            return i == 原组.size();
        }
        for (const auto& 原 : 原组)
            if (std::find(今组.begin(), 今组.end(), 原) == 今组.end()) return false;
        for (const auto& 今 : 今组) {
            if (std::find(原组.begin(), 原组.end(), 今) != 原组.end()) continue;
            if (读取组节点.contains(入向 ? 今.源节点 : 今.目标节点)) return false;
        }
        return true;
    };
    if (!关系仍在(预期.入向外部关系组, 当前.入向外部关系组, true)
        || !关系仍在(预期.出向外部关系组, 当前.出向外部关系组, false))
        return false;
    if (预期.入向字段组 == 当前.入向字段组) return true;
    if (编码严格递增(预期.入向字段组) && 编码严格递增(当前.入向字段组)) {
        std::size_t i = 0;
        for (const auto& 原 : 预期.入向字段组) {
            if (!读取组节点.contains(原.所属节点)) continue;
            while (i < 当前.入向字段组.size() && 当前.入向字段组[i].编码 < 原.编码) ++i;
            if (i == 当前.入向字段组.size() || 当前.入向字段组[i] != 原) return false;
        }
        return true;
    }
    for (const auto& 原 : 预期.入向字段组)
        if (读取组节点.contains(原.所属节点)
            && std::find(当前.入向字段组.begin(), 当前.入向字段组.end(), 原) == 当前.入向字段组.end())
            return false;
    return true;
}

bool 封存字段内容合法(const 基础字段内容& 内容) noexcept {
    if (内容.valueless_by_exception()) return false;
    if (const auto* 引用 = std::get_if<稳定编码>(&内容)) return 有效(*引用);
    return !std::get<基础值>(内容).材料.valueless_by_exception();
}

template<class 项>
bool 按编码规范排序(std::vector<项>& 组) {
    const auto 按编码 = [](const auto& 左, const auto& 右) { return 左.编码 < 右.编码; };
    if (!std::is_sorted(组.begin(), 组.end(), 按编码))
        std::sort(组.begin(), 组.end(), 按编码);
    稳定编码 前{};
    for (const auto& 值 : 组) {
        if (!有效(值.编码) || 值.编码 == 前) return false;
        前 = 值.编码;
    }
    return true;
}

bool 只读预期为空(const 基础只读预期& 预期) noexcept {
    return 预期.节点组.empty() && 预期.字段集合组.empty() && 预期.外部关系集合组.empty();
}

// selector结果是完整集合；相同selector只能同义合并，重叠selector保留AND。
基础节点组追加状态 规范化只读预期(基础只读预期& 预期) {
    using 状态 = 基础节点组追加状态;
    if (只读预期为空(预期)) return 状态::入口拒绝;
    std::sort(预期.节点组.begin(), 预期.节点组.end(), [](const auto& a, const auto& b) { return a.编码 < b.编码; });
    std::set<稳定编码> 身份;
    for (const auto& n : 预期.节点组) {
        if (!有效(n.编码)) return 状态::入口拒绝;
        身份.insert(n.编码);
    }
    预期.节点组.erase(std::unique(预期.节点组.begin(), 预期.节点组.end()), 预期.节点组.end());
    using 字段键 = std::tuple<稳定编码, std::optional<稳定编码>, std::vector<稳定编码>>;
    std::map<字段键, std::vector<基础字段关系>> 字段集合;
    for (auto& s : 预期.字段集合组) {
        if (!身份.contains(s.节点) || (s.字段节点 && (!身份.contains(*s.字段节点) || !s.排除字段键组.empty())))
            return 状态::入口拒绝;
        std::sort(s.排除字段键组.begin(), s.排除字段键组.end());
        s.排除字段键组.erase(std::unique(s.排除字段键组.begin(), s.排除字段键组.end()), s.排除字段键组.end());
        for (const auto key : s.排除字段键组) if (!身份.contains(key)) return 状态::入口拒绝;
        if (!按编码规范排序(s.字段组)) return 状态::入口拒绝;
        for (const auto& f : s.字段组) {
            if (f.所属节点 != s.节点 || !有效(f.字段节点) || !封存字段内容合法(f.内容)
                || (s.字段节点 && f.字段节点 != *s.字段节点)
                || std::binary_search(s.排除字段键组.begin(), s.排除字段键组.end(), f.字段节点))
                return 状态::入口拒绝;
        }
        const auto [it, added] = 字段集合.emplace(字段键{s.节点, s.字段节点, s.排除字段键组}, s.字段组);
        if (!added && it->second != s.字段组) return 状态::预期不符;
    }
    预期.字段集合组.clear();
    for (auto& [key, fields] : 字段集合)
        预期.字段集合组.push_back({std::get<0>(key), std::get<1>(key), std::get<2>(key), std::move(fields)});
    using 关系键 = std::tuple<稳定编码, bool, 基础外部关系类型,
        std::optional<std::int64_t>, std::optional<稳定编码>>;
    std::map<关系键, std::vector<基础外部关系>> 关系集合;
    for (auto& s : 预期.外部关系集合组) {
        if (!身份.contains(s.节点) || !有效(s.类型) || (s.对端节点 && !身份.contains(*s.对端节点))
            || !按编码规范排序(s.关系组)) return 状态::入口拒绝;
        for (const auto& r : s.关系组) {
            if (!有效(r.源节点) || !有效(r.目标节点) || r.类型 != s.类型
                || (s.出向 ? r.源节点 : r.目标节点) != s.节点
                || (s.角色或顺序 && r.角色或顺序 != *s.角色或顺序)
                || (s.对端节点 && (s.出向 ? r.目标节点 : r.源节点) != *s.对端节点))
                return 状态::入口拒绝;
        }
        const auto [it, added] = 关系集合.emplace(关系键{s.节点, s.出向, s.类型, s.角色或顺序, s.对端节点}, s.关系组);
        if (!added && it->second != s.关系组) return 状态::预期不符;
    }
    预期.外部关系集合组.clear();
    for (auto& [key, relations] : 关系集合)
        预期.外部关系集合组.push_back({std::get<0>(key), std::get<1>(key), std::get<2>(key),
            std::get<3>(key), std::get<4>(key), std::move(relations)});
    return 状态::已完成;
}

struct 窄写材料 final {
    std::set<std::pair<稳定编码,稳定编码>> 字段键;
    std::map<稳定编码,基础字段关系> 旧字段;
    std::set<稳定编码> 关系端点;
};
// 仅解析调用方显式声明和其必要选择器；当前性由L1独占锁内核验。
基础节点组追加状态 构造窄写材料(const 基础节点组追加请求& 请求,窄写材料& out) {
    using S=基础节点组追加状态;
    if(请求.窄写字段键组.empty() && 请求.窄关系端点组.empty())return S::已完成;
    auto readonly=请求.只读预期;
    if(只读预期为空(readonly))return S::入口拒绝;
    const auto normalized=规范化只读预期(readonly);
    if(normalized!=S::已完成)return normalized;
    std::set<稳定编码> nodes;
    for(const auto& node:readonly.节点组)nodes.insert(node.编码);
    for(const auto& key:请求.窄写字段键组) {
        if(!有效(key.所属节点) || !有效(key.字段节点))return S::入口拒绝;
        const auto selector=std::find_if(readonly.字段集合组.begin(),readonly.字段集合组.end(),
            [&](const auto& item){return item.节点==key.所属节点 && item.字段节点==std::optional{key.字段节点}
                && item.排除字段键组.empty();});
        if(selector==readonly.字段集合组.end())return S::入口拒绝;
        out.字段键.emplace(key.所属节点,key.字段节点);
        for(const auto& field:selector->字段组) {
            const auto [it,added]=out.旧字段.emplace(field.编码,field);
            if(!added && it->second!=field)return S::预期不符;
        }
    }
    for(const auto node:请求.窄关系端点组) {
        if(!有效(node) || !nodes.contains(node))return S::入口拒绝;
        out.关系端点.insert(node);
    }
    return S::已完成;
}

using 自键标记索引 = std::map<std::string_view, std::size_t>;

bool 收集新节点自键标记(const std::vector<基础组内新节点>& 节点组,
    std::optional<自键标记索引>& 标记组) {
    for (std::size_t i = 0; i < 节点组.size(); ++i) {
        const auto& 标记 = 节点组[i].自键标记;
        if (!标记) continue;
        if (标记->empty()) return false;
        if (!标记组) 标记组.emplace();
        if (!标记组->emplace(*标记, i).second) return false;
    }
    return true;
}

const std::string* 读取自键字符串(const 基础字段关系& 字段) noexcept {
    if (字段.所属节点 != 字段.字段节点) return nullptr;
    const auto* 值 = std::get_if<基础值>(&字段.内容);
    return 值 ? std::get_if<std::string>(&值->材料) : nullptr;
}

基础节点组追加状态 核验待解析U64字段(const 基础组内新节点& 节点, std::size_t 新节点数,
    const auto& 核验已有节点) {
    using 状态 = 基础节点组追加状态;
    if (!节点.待解析U64字段) return 状态::已完成;
    const auto& 字段 = *节点.待解析U64字段;
    if (!有效(字段.字段节点) || std::ranges::any_of(节点.字段组, [&](const auto& 普通字段) {
            return 普通字段.字段节点 == 字段.字段节点;
        })) return 状态::入口拒绝;
    for (const auto& 元素 : 字段.元素组) {
        if (元素.valueless_by_exception()) return 状态::入口拒绝;
        if (const auto* 已有 = std::get_if<稳定编码>(&元素)) {
            if (!有效(*已有)) return 状态::入口拒绝;
            const auto 结果 = 核验已有节点(*已有);
            if (结果 != 状态::已完成) return 结果;
        } else if (const auto* 局部 = std::get_if<基础组内节点引用>(&元素); 局部 && 局部->索引 >= 新节点数) {
            return 状态::入口拒绝;
        }
    }
    return 状态::已完成;
}

// 仅核验值式结构，不访问或修改数据集；fresh相等仍由唯一原子提交点核验。
基础节点组追加状态 规范化封存请求(基础节点组追加请求& 请求) {
    using 状态 = 基础节点组追加状态;
    // 无写入的片段只在携带联合预期或只读预期时合法：它是与其它片段（如顶层特征更新）
    // 组合发表的定位保护，单独不产生事实；完全空的请求仍拒绝。
    if (!请求.预期既有节点组.empty()
        || (请求.新节点组.empty() && 请求.追加字段组.empty()
            && 请求.替换字段组.empty() && 请求.追加外部关系组.empty()
            && 请求.删除字段关系组.empty()
            && 请求.删除节点组.empty() && 请求.删除外部关系组.empty()
            && 请求.当前字段赋值组.empty() && 请求.当前整数递增组.empty()
            && 请求.预期联合节点组.empty() && 请求.容许新增入向预期组.empty()
            && 只读预期为空(请求.只读预期))) return 状态::入口拒绝;
    // 删除只固定精确编码；引用可由其它片段解除，提交时才检查完整候选。
    for (const auto* 删除组 : {&请求.删除节点组, &请求.删除外部关系组}) {
        std::set<稳定编码> 已见;
        for (const auto 编码 : *删除组)
            if (!有效(编码) || !已见.insert(编码).second) return 状态::入口拒绝;
    }
    // 容许新增入向预期按与联合预期相同的形状规范化（排序、归属、引用目标、关系端点、重复身份）；
    // 同节点多份容许预期保留并逐份核验（AND）。
    for (auto& 快照 : 请求.容许新增入向预期组) {
        const auto 宿主 = 快照.结构.节点.编码;
        if (!有效(宿主) || !按编码规范排序(快照.结构.字段组)
            || !按编码规范排序(快照.入向字段组)
            || !按编码规范排序(快照.入向外部关系组)
            || !按编码规范排序(快照.出向外部关系组)) return 状态::入口拒绝;
        for (const auto& 字段 : 快照.结构.字段组)
            if (字段.所属节点 != 宿主 || !有效(字段.字段节点)
                || !封存字段内容合法(字段.内容)) return 状态::入口拒绝;
        for (const auto& 字段 : 快照.入向字段组) {
            const auto* 目标 = std::get_if<稳定编码>(&字段.内容);
            if (!有效(字段.所属节点) || !有效(字段.字段节点)
                || !目标 || *目标 != 宿主) return 状态::入口拒绝;
        }
        for (const auto& 关系 : 快照.入向外部关系组)
            if (!有效(关系.类型) || !有效(关系.源节点)
                || 关系.目标节点 != 宿主) return 状态::入口拒绝;
        for (const auto& 关系 : 快照.出向外部关系组)
            if (!有效(关系.类型) || !有效(关系.目标节点)
                || 关系.源节点 != 宿主) return 状态::入口拒绝;
    }
    if (!只读预期为空(请求.只读预期)) {
        const auto 状态值 = 规范化只读预期(请求.只读预期);
        if (状态值 != 状态::已完成) return 状态值;
    }
    for (auto& 快照 : 请求.预期联合节点组) {
        const auto 宿主 = 快照.结构.节点.编码;
        if (!有效(宿主) || !按编码规范排序(快照.结构.字段组)
            || !按编码规范排序(快照.入向字段组)
            || !按编码规范排序(快照.入向外部关系组)
            || !按编码规范排序(快照.出向外部关系组)) return 状态::入口拒绝;
        for (const auto& 字段 : 快照.结构.字段组)
            if (字段.所属节点 != 宿主 || !有效(字段.字段节点)
                || !封存字段内容合法(字段.内容)) return 状态::入口拒绝;
        for (const auto& 字段 : 快照.入向字段组) {
            const auto* 目标 = std::get_if<稳定编码>(&字段.内容);
            if (!有效(字段.所属节点) || !有效(字段.字段节点)
                || !目标 || *目标 != 宿主) return 状态::入口拒绝;
        }
        for (const auto& 关系 : 快照.入向外部关系组)
            if (!有效(关系.类型) || !有效(关系.源节点)
                || 关系.目标节点 != 宿主) return 状态::入口拒绝;
        for (const auto& 关系 : 快照.出向外部关系组)
            if (!有效(关系.类型) || !有效(关系.目标节点)
                || 关系.源节点 != 宿主) return 状态::入口拒绝;
    }
    const auto 按宿主编码 = [](const auto& 左, const auto& 右) {
        return 左.结构.节点.编码 < 右.结构.节点.编码;
    };
    if (!std::is_sorted(请求.预期联合节点组.begin(), 请求.预期联合节点组.end(), 按宿主编码))
        std::sort(请求.预期联合节点组.begin(), 请求.预期联合节点组.end(), 按宿主编码);
    for (std::size_t i = 1; i < 请求.预期联合节点组.size(); ++i)
        if (请求.预期联合节点组[i - 1].结构.节点.编码 == 请求.预期联合节点组[i].结构.节点.编码
            && !联合快照相等(请求.预期联合节点组[i - 1], 请求.预期联合节点组[i]))
            return 状态::预期不符;
    请求.预期联合节点组.erase(std::unique(请求.预期联合节点组.begin(), 请求.预期联合节点组.end(),
        [](const auto& 左, const auto& 右) { return 左.结构.节点.编码 == 右.结构.节点.编码; }),
        请求.预期联合节点组.end());
    std::set<稳定编码> 宿主组;
    std::map<稳定编码, const 基础字段关系*> 字段映射;
    for (const auto& 快照 : 请求.预期联合节点组) {
        宿主组.insert(快照.结构.节点.编码);
        for (const auto& 字段 : 快照.结构.字段组)
            if (!字段映射.emplace(字段.编码, &字段).second) return 状态::入口拒绝;
    }
    窄写材料 窄写;
    const auto 窄写状态 = 构造窄写材料(请求, 窄写);
    if (窄写状态 != 状态::已完成) return 窄写状态;
    for (const auto& [编码, 字段] : 窄写.旧字段) {
        const auto [位置, 新增] = 字段映射.emplace(编码, &字段);
        if (!新增 && *位置->second != 字段) return 状态::预期不符;
    }
    std::set<稳定编码> 只读引用目标;
    for (const auto& n : 请求.只读预期.节点组) 只读引用目标.insert(n.编码);
    const auto 检查内容 = [&](const 基础组内字段内容& 内容) {
        if (内容.valueless_by_exception()) return false;
        if (const auto* 引用 = std::get_if<稳定编码>(&内容))
            return 有效(*引用) && (宿主组.contains(*引用) || 只读引用目标.contains(*引用));
        if (const auto* 内部 = std::get_if<基础组内节点引用>(&内容))
            return 内部->索引 < 请求.新节点组.size();
        return !std::get<基础值>(内容).材料.valueless_by_exception();
    };
    std::optional<自键标记索引> 自键标记组;
    if (!收集新节点自键标记(请求.新节点组, 自键标记组)) return 状态::入口拒绝;
    for (const auto& 节点 : 请求.新节点组) {
        for (const auto& 字段 : 节点.字段组)
            if (!有效(字段.字段节点) || !检查内容(字段.内容)) return 状态::入口拒绝;
        const auto 检查 = 核验待解析U64字段(节点, 请求.新节点组.size(), [&](稳定编码 编码) {
            return 宿主组.contains(编码) || 只读引用目标.contains(编码) ? 状态::已完成 : 状态::入口拒绝;
        });
        if (检查 != 状态::已完成) return 检查;
    }
    std::set<std::pair<稳定编码,稳定编码>> 当前追加键;
    for (const auto& key : 请求.当前追加字段键组) {
        if (!有效(key.所属节点) || !有效(key.字段节点)) return 状态::入口拒绝;
        当前追加键.emplace(key.所属节点,key.字段节点);
    }
    for (const auto& 字段 : 请求.追加字段组)
        if ((!宿主组.contains(字段.所属节点) && !窄写.字段键.contains({字段.所属节点, 字段.字段节点})
                && !当前追加键.contains({字段.所属节点, 字段.字段节点})) || !有效(字段.字段节点)
            || !检查内容(字段.内容)) return 状态::入口拒绝;
    std::set<稳定编码> 已写字段;
    const auto 检查旧字段 = [&](稳定编码 编码) {
        const auto 位置 = 字段映射.find(编码);
        if (!有效(编码) || 位置 == 字段映射.end() || !已写字段.insert(编码).second)
            return false;
        const auto* 引用 = std::get_if<稳定编码>(&位置->second->内容);
        return !引用 || 宿主组.contains(*引用)
            || (窄写.旧字段.contains(编码) && 只读引用目标.contains(*引用));
    };
    for (const auto 编码 : 请求.删除字段关系组)
        if (!检查旧字段(编码)) return 状态::入口拒绝;
    for (const auto& 替换 : 请求.替换字段组) {
        if (!检查旧字段(替换.字段关系) || !封存字段内容合法(替换.新内容))
            return 状态::入口拒绝;
        if (const auto* 引用 = std::get_if<稳定编码>(&替换.新内容);
            引用 && !宿主组.contains(*引用)
                && !(窄写.旧字段.contains(替换.字段关系) && 只读引用目标.contains(*引用))) return 状态::入口拒绝;
    }
    std::set<std::pair<稳定编码,稳定编码>> 当前键;
    const auto 当前内容合法=[&](const 基础组内字段内容& 内容) {
        if(内容.valueless_by_exception())return false;
        if(const auto* ref=std::get_if<稳定编码>(&内容))return 有效(*ref);
        if(const auto* local=std::get_if<基础组内节点引用>(&内容))return local->索引<请求.新节点组.size();
        return !std::get<基础值>(内容).材料.valueless_by_exception();
    };
    for(const auto& item:请求.当前字段赋值组)
        if(!有效(item.所属节点) || !有效(item.字段节点) || !当前内容合法(item.内容)
            || !当前键.emplace(item.所属节点,item.字段节点).second)return 状态::入口拒绝;
    for(const auto& item:请求.当前整数递增组)
        if(!有效(item.所属节点) || !有效(item.字段节点)
            || !当前键.emplace(item.所属节点,item.字段节点).second)return 状态::入口拒绝;
    for(const auto& item:请求.追加字段组)
        if(当前键.contains({item.所属节点,item.字段节点}))return 状态::入口拒绝;
    for(const auto id:已写字段) {
        const auto it=字段映射.find(id);
        if(it!=字段映射.end() && 当前键.contains({it->second->所属节点,it->second->字段节点}))
            return 状态::入口拒绝;
    }
    const auto 检查端点 = [&](const std::variant<稳定编码, 基础组内节点引用>& 端点) {
        if (端点.valueless_by_exception()) return false;
        if (const auto* 引用 = std::get_if<稳定编码>(&端点))
            return 有效(*引用) && (宿主组.contains(*引用) || 窄写.关系端点.contains(*引用));
        return std::get<基础组内节点引用>(端点).索引 < 请求.新节点组.size();
    };
    for (const auto& 关系 : 请求.追加外部关系组)
        if (!有效(关系.类型) || !检查端点(关系.源节点) || !检查端点(关系.目标节点))
            return 状态::入口拒绝;
    return 状态::已完成;
}

} // namespace

bool 联合快照容许变化判定(const 基础联合节点快照& 当前, const 基础联合节点快照& 预期,
    const std::set<稳定编码>& 读取组节点) {
    return 联合快照容许新增入向(当前, 预期, 读取组节点);
}
std::set<稳定编码> 联合快照组节点(const std::vector<基础联合节点快照>& 组) {
    std::set<稳定编码> 结果;
    for (const auto& 快照 : 组) 结果.insert(快照.结构.节点.编码);
    return 结果;
}

namespace {
// 索引只存正式编码；所有插入先完成分配，失败只撤销本次成功插入的键。
void 加字段索引(const 基础字段关系& 字段, auto& 所属, auto& 反向, auto& 入向, auto& 字段键) {
    HY_EGO_TIME_FUNCTION(L"加字段索引");
    bool a=false,b=false,c=false,d=false;
    const auto* 目标=std::get_if<稳定编码>(&字段.内容);
    try {
        a=所属.emplace(字段.所属节点.值,字段.字段节点.值,字段.编码.值).second;
        if(!a)throw std::logic_error("forward field index collision");
        d=字段键.emplace(字段.字段节点.值,字段.编码.值).second;
        if(!d)throw std::logic_error("field-key index collision");
        if(目标) {
            b=反向.emplace(字段.字段节点.值,目标->值,字段.编码.值).second;
            if(!b)throw std::logic_error("reverse field index collision");
            c=入向.emplace(目标->值,字段.编码.值).second;
            if(!c)throw std::logic_error("target-first field index collision");
        }
    } catch(...) {
        if(c)入向.erase({目标->值,字段.编码.值});
        if(b)反向.erase({字段.字段节点.值,目标->值,字段.编码.值});
        if(d)字段键.erase({字段.字段节点.值,字段.编码.值});
        if(a)所属.erase({字段.所属节点.值,字段.字段节点.值,字段.编码.值});
        throw;
    }
}
void 删字段索引(const 基础字段关系& 字段, auto& 所属, auto& 反向, auto& 入向, auto& 字段键) noexcept {
    HY_EGO_TIME_FUNCTION(L"删字段索引");
    所属.erase({字段.所属节点.值,字段.字段节点.值,字段.编码.值});
    字段键.erase({字段.字段节点.值,字段.编码.值});
    if(const auto* 目标=std::get_if<稳定编码>(&字段.内容)) {
        反向.erase({字段.字段节点.值,目标->值,字段.编码.值});
        入向.erase({目标->值,字段.编码.值});
    }
}
void 加关系索引(const 基础外部关系& 关系, auto& 源, auto& 目标) {
    HY_EGO_TIME_FUNCTION(L"加关系索引");
    const auto 类型=static_cast<std::uint64_t>(关系.类型);
    bool 已加源=false;
    try {
        已加源=源.emplace(关系.源节点.值,类型,关系.编码.值).second;
        if(!已加源)throw std::logic_error("source edge index collision");
        if(!目标.emplace(关系.目标节点.值,类型,关系.编码.值).second)
            throw std::logic_error("target edge index collision");
    } catch(...) {
        if(已加源)源.erase({关系.源节点.值,类型,关系.编码.值});
        throw;
    }
}
void 删关系索引(const 基础外部关系& 关系, auto& 源, auto& 目标) noexcept {
    HY_EGO_TIME_FUNCTION(L"删关系索引");
    const auto 类型=static_cast<std::uint64_t>(关系.类型);
    源.erase({关系.源节点.值,类型,关系.编码.值});
    目标.erase({关系.目标节点.值,类型,关系.编码.值});
}
void 收集三元节点索引(const auto& 索引,std::uint64_t 节点,std::set<std::uint64_t>& 输出) {
    for(auto it=索引.lower_bound({节点,0,0});it!=索引.end()&&std::get<0>(*it)==节点;++it)
        输出.insert(std::get<2>(*it));
}
void 收集二元节点索引(const auto& 索引,std::uint64_t 节点,std::set<std::uint64_t>& 输出) {
    for(auto it=索引.lower_bound({节点,0});it!=索引.end()&&it->first==节点;++it)
        输出.insert(it->second);
}
} // namespace

稳定编码 基础数据集::分配编码() {
    if (下一个编码_ == 0
        || 下一个编码_ == (std::numeric_limits<std::uint64_t>::max)()) {
        return {};
    }
    预留编码已加锁(下一个编码_ + 1);
    return {下一个编码_++};
}

bool 基础数据集::节点存在(稳定编码 节点) const noexcept {
    return 有效(节点) && 节点_.contains(节点.值);
}

void 基础数据集::插入字段已加锁(基础字段关系 字段) {
    const auto [位置, 已插入] = 字段关系_.emplace(字段.编码.值, std::move(字段));
    if (!已插入) throw std::logic_error("field identity collision");
    try { 加字段索引(位置->second,所属字段索引_,目标字段索引_,入向字段索引_,字段节点索引_); }
    catch(...) { 字段关系_.erase(位置);throw; }
}
void 基础数据集::插入关系已加锁(基础外部关系 关系) {
    const auto [位置, 已插入] = 外部关系_.emplace(关系.编码.值,关系);
    if (!已插入) throw std::logic_error("edge identity collision");
    try { 加关系索引(关系,源关系索引_,目标关系索引_); }
    catch(...) { 外部关系_.erase(位置);throw; }
}
void 基础数据集::删除关系已加锁(const 基础外部关系& 关系) noexcept {
    删关系索引(关系,源关系索引_,目标关系索引_);
    外部关系_.erase(关系.编码.值);
}
void 基础数据集::核验字段索引已加锁(const 基础字段关系& 字段) const {
#if HY_EGO_CORE_INDEX_AUDIT
    if (!所属字段索引_.contains({字段.所属节点.值,字段.字段节点.值,字段.编码.值})
        || !字段节点索引_.contains({字段.字段节点.值,字段.编码.值}))
        throw std::logic_error("field index missing");
    if (const auto* 引用=std::get_if<稳定编码>(&字段.内容);引用
        && (!目标字段索引_.contains({字段.字段节点.值,引用->值,字段.编码.值})
            || !入向字段索引_.contains({引用->值,字段.编码.值})))
        throw std::logic_error("reverse field index missing");
#else
    (void)字段;
#endif
}
void 基础数据集::删除字段已加锁(const 基础字段关系& 字段) noexcept {
    删字段索引(字段,所属字段索引_,目标字段索引_,入向字段索引_,字段节点索引_);
    字段关系_.erase(字段.编码.值);
}
void 基础数据集::读取节点关系已加锁(稳定编码 节点,bool 出向,
    std::optional<基础外部关系类型> 类型,std::vector<基础外部关系>& 结果) const {
    const auto& 索引=出向 ? 源关系索引_ : 目标关系索引_;
    const auto 类型值=类型 ? static_cast<std::uint64_t>(*类型) : 0;
    for(auto it=索引.lower_bound({节点.值,类型值,0});
        it!=索引.end()&&std::get<0>(*it)==节点.值&&(!类型||std::get<1>(*it)==类型值);++it)
        结果.push_back(外部关系_.at(std::get<2>(*it)));
    // 跨关系类型仍维持正式编码顺序，自环在入出两组分别保留。
    // 单一关系类型的索引区间本来就按关系编码递增。
    if(!类型 && 结果.size()>1 && 结果.front().类型!=结果.back().类型)
        std::sort(结果.begin(),结果.end(),[](const auto& a,const auto& b){return a.编码.值<b.编码.值;});
}

void 基础数据集::读取节点字段已加锁(
    稳定编码 节点, std::vector<基础字段关系>& 结果) const {
    HY_EGO_TIME_FUNCTION(L"读取节点字段已加锁");
    // 常见短组直接收集在栈上。超出后保留全部编码，仍按字段关系编码返回。
    std::uint64_t 短组[16];
    std::size_t 数量 = 0;
    std::optional<std::vector<std::uint64_t>> 长组;
    auto 位置 = 所属字段索引_.lower_bound({节点.值, 0, 0});
    const auto 末尾 = 所属字段索引_.end();
    for (; 位置 != 末尾 && std::get<0>(*位置) == 节点.值; ++位置) {
        if (数量 == std::size(短组)) {
            长组.emplace(短组, 短组 + 数量);
            for (; 位置 != 末尾 && std::get<0>(*位置) == 节点.值; ++位置)
                长组->push_back(std::get<2>(*位置));
            break;
        }
        短组[数量++] = std::get<2>(*位置);
    }
    if (!数量) return;
    auto* 首 = 长组 ? 长组->data() : 短组;
    const auto 大小 = 长组 ? 长组->size() : 数量;
    if (!std::is_sorted(首, 首 + 大小)) std::sort(首, 首 + 大小);
    结果.reserve(大小);
    // 同一把锁内按编码顺序取材。连续字段只定位一次，跳号或不相符仍按完整主键查找。
    if (大小 == 1) { 结果.push_back(字段关系_.at(首[0])); return; }
    auto 字段 = 字段关系_.find(首[0]);
    const auto 表尾 = 字段关系_.end();
    for (std::size_t i = 0; i < 大小; ++i) {
        if (i != 0) {
            if (首[i] == 首[i - 1] + 1) ++字段;
            if (字段 == 表尾 || 字段->first != 首[i]) 字段 = 字段关系_.find(首[i]);
        }
        if (字段 == 表尾) throw std::out_of_range("field index references missing field");
        结果.push_back(字段->second);
    }
}

基础联合节点快照 基础数据集::读取联合快照已加锁(稳定编码 节点) const {
    基础联合节点快照 结果;
    结果.结构.节点 = 节点_.at(节点.值);
    读取节点字段已加锁(节点,结果.结构.字段组);
    读取节点关系已加锁(节点,false,std::nullopt,结果.入向外部关系组);
    读取节点关系已加锁(节点,true,std::nullopt,结果.出向外部关系组);
    // 索引按目标、关系编码排序。在当前锁内收齐主表引用，再一次分配快照字段组。
    auto it = 入向字段索引_.lower_bound({节点.值,0});
    const auto end = 入向字段索引_.end();
    if (it == end || it->first != 节点.值) return 结果;
    const 基础字段关系* 短组[32];
    std::size_t 数量 = 0;
    for (; it != end && it->first == 节点.值 && 数量 < std::size(短组); ++it)
        短组[数量++] = &字段关系_.at(it->second);
    if (it == end || it->first != 节点.值) {
        结果.入向字段组.reserve(数量);
        for (std::size_t i = 0; i < 数量; ++i) 结果.入向字段组.push_back(*短组[i]);
    } else {
        std::vector<const 基础字段关系*> 长组(短组,短组 + 数量);
        for (; it != end && it->first == 节点.值; ++it)
            长组.push_back(&字段关系_.at(it->second));
        结果.入向字段组.reserve(长组.size());
        for (const auto* 字段 : 长组) 结果.入向字段组.push_back(*字段);
    }
    return 结果;
}

基础互引节点操作状态 基础数据集::复核联合预期已加锁(
    const std::vector<基础联合节点快照>& 预期,
    const std::set<std::uint64_t>& 必需) const {
    using 状态 = 基础互引节点操作状态;
    std::set<std::uint64_t> 已提供;
    for (const auto& 项 : 预期) {
        const auto 编码 = 项.结构.节点.编码;
        if (!有效(编码) || !已提供.insert(编码.值).second) return 状态::入口拒绝;
    }
    if (!std::includes(已提供.begin(), 已提供.end(), 必需.begin(), 必需.end()))
        return 状态::入口拒绝;
    for (const auto& 项 : 预期) {
        const auto 编码 = 项.结构.节点.编码;
        if (!节点存在(编码)) return 状态::节点不存在;
        const auto 当前 = 读取联合快照已加锁(编码);
        if (!联合快照相等(当前, 项))
            return 状态::预期不符;
    }
    return 状态::已完成;
}

基础节点组追加状态 基础数据集::核验联合节点预期(
    const std::vector<基础联合节点快照>& 预期) const noexcept {
    using A = 基础节点组追加状态;
    using M = 基础互引节点操作状态;
    try {
        if (预期.empty()) return A::入口拒绝;
        治理分段计时::联合读取 观测;
        std::shared_lock 锁(互斥_);
        观测.获锁();
        核验可用已加锁();
        switch (复核联合预期已加锁(预期, {})) {
        case M::已完成: return A::已完成;
        case M::入口拒绝: return A::入口拒绝;
        case M::节点不存在:
        case M::预期不符: return A::预期不符;
        default: return A::内部不一致;
        }
    } catch (const std::bad_alloc&) {
        return A::资源失败;
    } catch (const std::length_error&) {
        return A::资源失败;
    } catch (...) {
        return A::内部不一致;
    }
}

基础结构自键读回 读取基础结构自键(
    const 基础数据集& 数据, std::span<const std::string_view> 标记组) {
    HY_EGO_TIME_FUNCTION(L"读取基础结构自键");
    using S = 基础结构操作状态;
    if (标记组.empty()) return {S::入口拒绝};
    try {
        std::map<std::string_view, std::size_t> 位置;
        for (std::size_t i = 0; i < 标记组.size(); ++i)
            if (标记组[i].empty() || !位置.emplace(标记组[i], i).second)
                return {S::入口拒绝};

        std::shared_lock 锁(数据.互斥_);
        数据.核验可用已加锁();
        std::vector<稳定编码> 节点组(标记组.size());
        for (const auto& [_, 字段] : 数据.字段关系_) {
            if (字段.所属节点 != 字段.字段节点) continue;
            const auto* 直接值 = std::get_if<基础值>(&字段.内容);
            const auto* 文本 = 直接值 ? std::get_if<std::string>(&直接值->材料) : nullptr;
            if (!文本) continue;
            const auto 项 = 位置.find(*文本);
            if (项 == 位置.end()) continue;
            auto& 节点 = 节点组[项->second];
            if (有效(节点) || !数据.节点存在(字段.所属节点)) return {S::内部不一致};
            节点 = 字段.所属节点;

            const auto 起 = 数据.所属字段索引_.lower_bound({节点.值, 节点.值, 0});
            if (起 == 数据.所属字段索引_.end()
                || *起 != std::tuple{节点.值, 节点.值, 字段.编码.值}) return {S::内部不一致};
            const auto 下 = std::next(起);
            if (下 != 数据.所属字段索引_.end()
                && std::get<0>(*下) == 节点.值 && std::get<1>(*下) == 节点.值) return {S::内部不一致};
        }
        if (std::ranges::any_of(节点组, [](稳定编码 n) { return !有效(n); })) return {S::节点不存在};
        return {S::已完成, std::move(节点组)};
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (const std::length_error&) {
        return {S::资源失败};
    }
}

基础结构操作状态 发表基础结构自键(
    基础数据集& 数据, std::span<const 基础自键定义> 定义组) {
    using S = 基础结构操作状态;
    using A = 基础节点组追加状态;
    if (定义组.empty()) return S::入口拒绝;
    try {
        std::vector<稳定编码> 编码组;
        std::map<稳定编码, std::string_view> 待登记;
        std::set<std::string_view> 标记组;
        编码组.reserve(定义组.size());
        for (const auto& 项 : 定义组) {
            if (!有效(项.节点) || 项.标记.empty() || !标记组.insert(项.标记).second
                || !待登记.emplace(项.节点, 项.标记).second)
                return S::入口拒绝;
            编码组.push_back(项.节点);
        }
        auto 读回 = 数据.查询节点组完整结构(编码组);
        if (读回.状态 != S::已完成) return 读回.状态;
        if (读回.节点组.size() != 定义组.size()) return S::内部不一致;

        基础节点组追加请求 请求;
        std::set<稳定编码> 已检查;
        for (auto& 项 : 读回.节点组) {
            const auto 键 = 项.查询节点;
            const auto 声明 = 待登记.find(键);
            if (!项.快照 || 项.快照->结构.节点.编码 != 键 || 声明 == 待登记.end()
                || !已检查.insert(键).second) return S::内部不一致;
            const auto& 字段 = 项.快照->结构.字段组;
            const auto 同键 = [&](const auto& 值) { return 值.字段节点 == 键; };
            const auto 已有 = std::ranges::find_if(字段, 同键);
            if (已有 != 字段.end()) {
                if (已有->内容 != 基础字段内容{基础值{std::string(声明->second)}}
                    || std::find_if(std::next(已有), 字段.end(), 同键) != 字段.end())
                    return S::内部不一致;
                continue;
            }
            请求.预期联合节点组.push_back(std::move(*项.快照));
            请求.只读预期.节点组.push_back({键});
            请求.只读预期.字段集合组.push_back({键, 键, {}, {}});
            请求.追加字段组.push_back({键, 键, 基础值{std::string(声明->second)}});
        }
        if (请求.追加字段组.empty()) {
            std::vector<std::string_view> 标记;
            for (const auto& 项 : 定义组) 标记.push_back(项.标记);
            const auto 核对 = 读取基础结构自键(数据, 标记);
            if (核对.状态 != S::已完成) return 核对.状态;
            return 核对.节点组 == 编码组 ? S::已完成 : S::内部不一致;
        }
        if (请求.追加字段组.size() != 定义组.size()) return S::内部不一致;
        const auto 写入 = 数据.追加并核自键(请求, 定义组);
        if (写入.状态 != A::已完成) {
            if (写入.状态 == A::资源失败) return S::资源失败;
            return S::内部不一致;
        }
        return S::已完成;
    } catch (const std::bad_alloc&) {
        return S::资源失败;
    } catch (const std::length_error&) {
        return S::资源失败;
    }
}

bool 基础数据集::节点被引用(稳定编码 节点) const noexcept {
    const auto 关联=[&](const auto& 索引){const auto it=索引.lower_bound({节点.值,0,0});return it!=索引.end()&&std::get<0>(*it)==节点.值;};
    const auto 二元关联=[&](const auto& 索引){const auto it=索引.lower_bound({节点.值,0});return it!=索引.end()&&it->first==节点.值;};
    return 关联(源关系索引_)||关联(目标关系索引_)||关联(所属字段索引_)
        ||二元关联(入向字段索引_)||二元关联(字段节点索引_);
}

bool 基础数据集::有入向字段引用(稳定编码 节点) const noexcept {
    return 有入向字段引用(节点, {});
}

bool 基础数据集::有入向字段引用(稳定编码 节点, 稳定编码 忽略所属节点) const noexcept {
    try {
        std::shared_lock 锁(互斥_);
        核验可用已加锁();
        if (!节点存在(节点)) throw std::logic_error("reference target missing");
        for(auto it=入向字段索引_.lower_bound({节点.值,0});it!=入向字段索引_.end()&&it->first==节点.值;++it) {
            const auto& 字段=字段关系_.at(it->second);
            if(字段.所属节点!=节点&&字段.所属节点!=忽略所属节点)return true;
        }
        return false;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取入向字段引用",
            L"引用检查失败，禁止解释为无引用。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取入向字段引用", L"未知工程异常。");
    }
}

基础结构操作状态 基础数据集::检查节点结构引用闭包已加锁(
    const std::vector<稳定编码>& 节点组,
    const std::vector<稳定编码>& 自有字段关系组,
    const std::vector<稳定编码>& 结构外部关系组,
    const std::vector<稳定编码>& 允许外部入向字段关系组,
    bool 拒绝全部字段键消费) const {
    using 状态 = 基础结构操作状态;
    if (节点组.empty()) return 状态::入口拒绝;
    const auto 合法集合 = [](const auto& 组, auto& 集合) {
        for (const auto 编码 : 组)
            if (!有效(编码) || !集合.insert(编码.值).second) return false;
        return true;
    };
    std::set<std::uint64_t> 节点集, 字段集, 关系集, 允许字段集;
    if (!合法集合(节点组, 节点集) || !合法集合(自有字段关系组, 字段集)
        || !合法集合(结构外部关系组, 关系集)
        || !合法集合(允许外部入向字段关系组, 允许字段集)) return 状态::入口拒绝;
    for (const auto 编码 : 节点集)
        if (!节点_.contains(编码)) return 状态::节点不存在;
    for (const auto 编码 : 字段集) {
        const auto 位置 = 字段关系_.find(编码);
        if (位置 == 字段关系_.end()) return 状态::引用不存在;
        if (!节点集.contains(位置->second.所属节点.值)) return 状态::入口拒绝;
#if HY_EGO_CORE_INDEX_AUDIT
        核验字段索引已加锁(位置->second);
#endif
    }
    for (const auto 编码 : 关系集) {
        const auto 位置 = 外部关系_.find(编码);
        if (位置 == 外部关系_.end()) return 状态::引用不存在;
        if (!节点集.contains(位置->second.源节点.值)
            && !节点集.contains(位置->second.目标节点.值)) return 状态::入口拒绝;
    }
    for (const auto 编码 : 允许字段集) {
        if (字段集.contains(编码)) return 状态::入口拒绝;
        const auto 位置 = 字段关系_.find(编码);
        if (位置 == 字段关系_.end()) return 状态::引用不存在;
        const auto& 字段 = 位置->second;
        const auto* 目标 = std::get_if<稳定编码>(&字段.内容);
        if (节点集.contains(字段.所属节点.值) || !目标
            || !节点集.contains(目标->值)) return 状态::入口拒绝;
#if HY_EGO_CORE_INDEX_AUDIT
        核验字段索引已加锁(字段);
#endif
    }
    std::set<std::uint64_t> 相关字段,相关关系;
    for(const auto 节点:节点集) {
        收集三元节点索引(所属字段索引_,节点,相关字段);
        收集二元节点索引(字段节点索引_,节点,相关字段);
        收集二元节点索引(入向字段索引_,节点,相关字段);
        收集三元节点索引(源关系索引_,节点,相关关系);
        收集三元节点索引(目标关系索引_,节点,相关关系);
    }
    for (const auto 编码 : 相关字段) {
        const auto& 字段=字段关系_.at(编码);
        // 新只读入口连自有字段的字段键消费也拒绝；旧删除保留完整集内随同删除语义。
        if (拒绝全部字段键消费 && 节点集.contains(字段.字段节点.值))
            return 状态::引用仍存在;
        if (字段集.contains(编码)) continue;
        if (节点集.contains(字段.所属节点.值)) return 状态::内部不一致;
        if (节点集.contains(字段.字段节点.值)) return 状态::引用仍存在;
        const auto* 目标 = std::get_if<稳定编码>(&字段.内容);
        if (目标 && 节点集.contains(目标->值) && !允许字段集.contains(编码))
            return 状态::引用仍存在;
    }
    for (const auto 编码 : 相关关系) {
        const auto& 关系=外部关系_.at(编码);
        if (!关系集.contains(编码) && 节点集.contains(关系.源节点.值)
            && 节点集.contains(关系.目标节点.值)) return 状态::内部不一致;
        if (!关系集.contains(编码) && (节点集.contains(关系.源节点.值)
            || 节点集.contains(关系.目标节点.值))) return 状态::引用仍存在;
    }
    return 状态::已完成;
}

基础结构操作状态 基础数据集::检查节点结构引用闭包(
    const std::vector<稳定编码>& 节点组,
    const std::vector<稳定编码>& 自有字段关系组,
    const std::vector<稳定编码>& 结构外部关系组,
    const std::vector<稳定编码>& 允许外部入向字段关系组) const noexcept {
    try {
        std::shared_lock 锁(互斥_);
        核验可用已加锁();
        return 检查节点结构引用闭包已加锁(节点组, 自有字段关系组,
            结构外部关系组, 允许外部入向字段关系组, true);
    } catch (const std::bad_alloc&) { return 基础结构操作状态::资源失败;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"检查节点结构引用闭包",
            L"只读引用闭包或字段索引核验异常，未形成业务结果。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"检查节点结构引用闭包",
            L"只读引用闭包核验发生未知工程异常。");
    }
}

基础结构操作状态 基础数据集::原子删除节点结构(
    const std::vector<稳定编码>& 节点组,
    const std::vector<稳定编码>& 字段关系组,
    const std::vector<稳定编码>& 外部关系组) noexcept {
    using 状态 = 基础结构操作状态;
    try {
        std::unique_lock 锁(互斥_);
        核验可用已加锁();
        写入守卫 交付{*this, false};
        const auto 核验 = 检查节点结构引用闭包已加锁(
            节点组, 字段关系组, 外部关系组, {}, false);
        if (核验 != 状态::已完成) return 核验;
        if (持久_) {
            结构写集 写集;
            for (auto 码 : 字段关系组) 写集.删除(字段关系_.at(码.值));
            for (auto 码 : 外部关系组) 写集.删除(外部关系_.at(码.值));
            for (auto 码 : 节点组) 写集.删除(节点_.at(码.值));
            提交写集已加锁(写集,下一个编码_);
        }
        // 此后只在已核验的标准map/set中删除，不再分配；无外部调用。
        for (const auto 编码 : 字段关系组) 删除字段已加锁(字段关系_.at(编码.值));
        for (const auto 编码 : 外部关系组) 删除关系已加锁(外部关系_.at(编码.值));
        for (const auto 编码 : 节点组) 节点_.erase(节点_.find(编码.值));
        return 状态::已完成;
    } catch (const 恢复期间拒绝写入&) { return 状态::入口拒绝;
    } catch (const 持久写入资源失败&) { return 状态::资源失败;
    } catch (const std::bad_alloc&) { return 状态::资源失败;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"原子删除节点结构", L"字段结构与索引删除异常。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"原子删除节点结构", L"字段结构与索引删除未知异常。");
    }
}

// 细粒度新增也先准备好所有 map/set 节点，耐久后只转移已分配元素。
void 基础数据集::发布新增已加锁(基础数据集& 新增) {
    结构写集 写集;
    写集.收集新号(新增.节点_,1);
    写集.收集新号(新增.外部关系_,1);
    写集.收集新号(新增.字段关系_,1);
    提交写集已加锁(写集,下一个编码_);
    节点_.merge(新增.节点_);
    外部关系_.merge(新增.外部关系_);
    字段关系_.merge(新增.字段关系_);
    源关系索引_.merge(新增.源关系索引_);
    目标关系索引_.merge(新增.目标关系索引_);
    所属字段索引_.merge(新增.所属字段索引_);
    目标字段索引_.merge(新增.目标字段索引_);
    入向字段索引_.merge(新增.入向字段索引_);
    字段节点索引_.merge(新增.字段节点索引_);
}

稳定编码 基础数据集::新建节点() noexcept {
    try {
        std::unique_lock 锁(互斥_);
        核验可用已加锁();
        写入守卫 交付{*this, true};
        const auto 编码 = 分配编码();
        if (!有效(编码)) return {};
        if (持久_) {
            基础数据集 新增;
            新增.节点_.emplace(编码.值,基础节点{编码});
            发布新增已加锁(新增);
            return 编码;
        }
        节点_.emplace(编码.值, 基础节点{编码});
        return 编码;
    } catch (...) {
        return {};
    }
}

稳定编码 基础数据集::新建节点(稳定编码 上级节点) noexcept {
    try {
        std::unique_lock 锁(互斥_);
        核验可用已加锁();
        写入守卫 交付{*this, true};
        if (!节点存在(上级节点)) return {};

        const auto 节点编码 = 分配编码();
        const auto 关系编码 = 分配编码();
        if (!有效(节点编码) || !有效(关系编码)) return {};

        if (持久_) {
            基础数据集 新增;
            新增.节点_.emplace(节点编码.值,基础节点{节点编码});
            新增.插入关系已加锁({关系编码,上级节点,节点编码,基础外部关系类型::父子,0});
            发布新增已加锁(新增);
            return 节点编码;
        }
        const auto [节点位置, 节点已插入] =
            节点_.emplace(节点编码.值, 基础节点{节点编码});
        if (!节点已插入) return {};
        try {
            插入关系已加锁(基础外部关系{关系编码,上级节点,节点编码,基础外部关系类型::父子,0});
        } catch (...) {
            节点_.erase(节点位置);
            throw;
        }
        return 节点编码;
    } catch (...) {
        return {};
    }
}

bool 基础数据集::删除节点(稳定编码 节点) noexcept {
    try {
        std::unique_lock 锁(互斥_);
        核验可用已加锁();
        写入守卫 交付{*this, true};
        if (!节点存在(节点) || 节点被引用(节点)) return false;
        if (持久_) {
            结构写集 写集;
            写集.删除(节点_.at(节点.值));
            提交写集已加锁(写集,下一个编码_);
        }
        return 节点_.erase(节点.值) == 1;
    } catch (...) {
        return false;
    }
}

std::optional<基础节点> 基础数据集::查询节点(稳定编码 节点) const noexcept {
    try {
        std::shared_lock 锁(互斥_);
        核验可用已加锁();
        const auto 位置 = 节点_.find(节点.值);
        return 位置 == 节点_.end()
            ? std::nullopt : std::optional<基础节点>{位置->second};
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"基础数据集::查询节点",
            L"节点读取发生C++异常，未形成业务结果。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"基础数据集::查询节点",
            L"节点读取发生未知C++异常，未形成业务结果。");
    }
}

基础节点建立结果 基础数据集::原子建立节点(
    const 基础节点建立请求& 请求) noexcept {
    using 状态 = 基础结构操作状态;
    try {
        // 单节点入口只适配值式请求，发布仍经同一个组构建实现。
        std::vector<基础组内新节点> 组请求(1);
        组请求.front().字段组.reserve(请求.字段组.size());
        for (const auto& 字段 : 请求.字段组) {
            if (const auto* 值 = std::get_if<基础值>(&字段.内容))
                组请求.front().字段组.push_back({字段.字段节点, *值});
            else if (const auto* 引用 = std::get_if<稳定编码>(&字段.内容))
                组请求.front().字段组.push_back({字段.字段节点, *引用});
            else return {状态::入口拒绝, {}};
        }
        std::unique_lock 锁(互斥_);
        核验可用已加锁();
        写入守卫 交付{*this, false};
        const auto 结果 = 原子建立节点组已加锁(组请求, 请求.上级节点);
        if (结果.状态 != 状态::已完成) return {结果.状态, {}};
        return {状态::已完成, 结果.节点组.front()};
    } catch (const 恢复期间拒绝写入&) { return {状态::入口拒绝, {}};
    } catch (const 持久写入资源失败&) { return {状态::资源失败, {}};
    } catch (const std::bad_alloc&) { return {状态::资源失败, {}};
    } catch (const std::length_error&) { return {状态::资源失败, {}};
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"原子建立节点", L"字段与索引候选建立异常。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"原子建立节点", L"字段与索引候选建立未知异常。");
    }
}

基础节点组建立结果 基础数据集::原子建立节点组(
    const std::vector<基础组内新节点>& 请求) noexcept {
    using 状态 = 基础结构操作状态;
    try {
        std::unique_lock 锁(互斥_);
        核验可用已加锁();
        写入守卫 交付{*this, false};
        return 原子建立节点组已加锁(请求, std::nullopt);
    } catch (const 恢复期间拒绝写入&) { return {状态::入口拒绝, {}};
    } catch (const 持久写入资源失败&) { return {状态::资源失败, {}};
    } catch (const std::bad_alloc&) { return {状态::资源失败, {}};
    } catch (const std::length_error&) { return {状态::资源失败, {}};
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"原子建立节点组", L"字段与索引候选建立异常。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"原子建立节点组", L"字段与索引候选建立未知异常。");
    }
}

基础节点组建立结果 基础数据集::原子建立节点组已加锁(
    const std::vector<基础组内新节点>& 请求,
    std::optional<稳定编码> 上级节点) {
    using 状态 = 基础结构操作状态;
    if (请求.empty() || (上级节点 && 请求.size() != 1))
        return {状态::入口拒绝, {}};
    if (上级节点 && !有效(*上级节点)) return {状态::入口拒绝, {}};
    if (上级节点 && !节点存在(*上级节点)) return {状态::引用不存在, {}};
    for (const auto& 节点 : 请求) {
        if (节点.自键标记 || 节点.待解析U64字段) return {状态::入口拒绝, {}};
        for (const auto& 字段 : 节点.字段组) {
            if (!有效(字段.字段节点) || 字段.内容.valueless_by_exception())
                return {状态::入口拒绝, {}};
            if (!节点存在(字段.字段节点)) return {状态::引用不存在, {}};
            if (const auto* 引用 = std::get_if<稳定编码>(&字段.内容)) {
                if (!有效(*引用)) return {状态::入口拒绝, {}};
                if (!节点存在(*引用)) return {状态::引用不存在, {}};
            } else if (const auto* 组内 = std::get_if<基础组内节点引用>(&字段.内容)) {
                if (组内->索引 >= 请求.size()) return {状态::入口拒绝, {}};
            } else if (std::get<基础值>(字段.内容).材料.valueless_by_exception()) {
                return {状态::入口拒绝, {}};
            }
        }
    }

    // 独占锁内构造隔离候选；分配水位属于同一分配器，失败也不回退。
    // 这里不调用任何上层服务、回调、I/O或本对象公开入口。
    const auto 起始编码 = 下一个编码_;
    auto 候选节点 = 节点_;
    auto 候选字段 = 字段关系_;
    auto 候选关系 = 外部关系_;
    auto 候选源关系索引 = 源关系索引_;
    auto 候选目标关系索引 = 目标关系索引_;
    auto 候选所属索引 = 所属字段索引_;
    auto 候选目标索引 = 目标字段索引_;
    auto 候选入向索引 = 入向字段索引_;
    auto 候选字段键索引 = 字段节点索引_;
    基础节点组建立结果 结果{状态::已完成, {}};
    结果.节点组.reserve(请求.size());
    const auto 编码已占用 = [&](稳定编码 编码) {
        return 候选节点.contains(编码.值) || 候选字段.contains(编码.值)
            || 候选关系.contains(编码.值);
    };
    for (std::size_t 索引 = 0; 索引 < 请求.size(); ++索引) {
        const auto 编码 = 分配编码();
        if (!有效(编码)) return {状态::资源失败, {}};
        if (编码已占用(编码)) return {状态::内部不一致, {}};
        候选节点.emplace(编码.值, 基础节点{编码});
        结果.节点组.push_back(编码);
    }
    for (std::size_t 索引 = 0; 索引 < 请求.size(); ++索引) {
        for (const auto& 字段 : 请求[索引].字段组) {
            基础字段内容 内容;
            if (const auto* 值 = std::get_if<基础值>(&字段.内容)) 内容 = *值;
            else if (const auto* 引用 = std::get_if<稳定编码>(&字段.内容)) 内容 = *引用;
            else 内容 = 结果.节点组[std::get<基础组内节点引用>(字段.内容).索引];
            const auto 编码 = 分配编码();
            if (!有效(编码)) return {状态::资源失败, {}};
            if (编码已占用(编码)) return {状态::内部不一致, {}};
            候选字段.emplace(编码.值, 基础字段关系{
                编码, 结果.节点组[索引], 字段.字段节点, std::move(内容)});
            const auto& 新字段 = 候选字段.at(编码.值);
            加字段索引(新字段,候选所属索引,候选目标索引,候选入向索引,候选字段键索引);
        }
    }
    if (上级节点) {
        const auto 编码 = 分配编码();
        if (!有效(编码)) return {状态::资源失败, {}};
        if (编码已占用(编码)) return {状态::内部不一致, {}};
        const 基础外部关系 边{编码,*上级节点,结果.节点组.front(),基础外部关系类型::父子,0};
        候选关系.emplace(编码.值,边);
        加关系索引(边,候选源关系索引,候选目标关系索引);
    }
    // map使用标准分配器和无状态比较器，交换不分配、不抛异常。
    // 读者只能在本次独占锁释放后观察到全部候选。
    static_assert(std::is_nothrow_swappable_v<decltype(源关系索引_)>);
    static_assert(std::is_nothrow_swappable_v<decltype(目标关系索引_)>);
    static_assert(std::is_nothrow_swappable_v<decltype(入向字段索引_)>);
    static_assert(std::is_nothrow_swappable_v<decltype(字段节点索引_)>);
    if (持久_) {
        结构写集 写集;
        写集.收集新号(候选节点,起始编码);
        写集.收集新号(候选关系,起始编码);
        写集.收集新号(候选字段,起始编码);
        提交写集已加锁(写集,下一个编码_);
    }
    节点_.swap(候选节点);
    字段关系_.swap(候选字段);
    外部关系_.swap(候选关系);
    源关系索引_.swap(候选源关系索引);
    目标关系索引_.swap(候选目标关系索引);
    所属字段索引_.swap(候选所属索引);
    目标字段索引_.swap(候选目标索引);
    入向字段索引_.swap(候选入向索引);
    字段节点索引_.swap(候选字段键索引);
    return 结果;
}

基础节点组追加状态 基础数据集::核验只读预期已加锁(const 基础只读预期& 预期) const {
    using 状态 = 基础节点组追加状态;
    auto 正规 = 预期;
    const auto 形状 = 规范化只读预期(正规);
    if (形状 != 状态::已完成) return 形状;
    std::set<稳定编码> 宿主, 显式引用;
    for (const auto& s : 正规.字段集合组) {
        宿主.insert(s.节点);
        if (s.字段节点) 显式引用.insert(*s.字段节点);
        显式引用.insert(s.排除字段键组.begin(), s.排除字段键组.end());
    }
    for (const auto& s : 正规.外部关系集合组) {
        宿主.insert(s.节点);
        if (s.对端节点) 显式引用.insert(*s.对端节点);
    }
    for (const auto& n : 正规.节点组) if (!节点存在(n.编码)) {
        if (显式引用.contains(n.编码) && !宿主.contains(n.编码)) return 状态::引用不存在;
        return 状态::节点不存在;
    }
    const auto 检查预期材料 = [&](const 基础字段关系& f) {
        if (!节点存在(f.字段节点)) return false;
        const auto* ref = std::get_if<稳定编码>(&f.内容);
        return !ref || 节点存在(*ref);
    };
    for (const auto& s : 正规.字段集合组) {
        for (const auto& f : s.字段组) if (!检查预期材料(f)) return 状态::引用不存在;
        std::vector<基础字段关系> 当前;
        if (s.字段节点) {
            // 规范化已排除同时指定排除键。只读取此宿主、此字段的全部正式关系。
            for (auto it = 所属字段索引_.lower_bound({s.节点.值, s.字段节点->值, 0});
                it != 所属字段索引_.end() && std::get<0>(*it) == s.节点.值
                    && std::get<1>(*it) == s.字段节点->值; ++it)
                当前.push_back(字段关系_.at(std::get<2>(*it)));
        } else {
            读取节点字段已加锁(s.节点, 当前);
            if (!s.排除字段键组.empty())
                std::erase_if(当前, [&](const auto& f) {
                    return std::binary_search(s.排除字段键组.begin(), s.排除字段键组.end(), f.字段节点);
                });
        }
        // 保留会阻止过期材料发布的真实前提检查；索引一致性由写端维护。
        for (const auto& f : 当前) {
            if (!有效(f.编码) || !有效(f.字段节点)
                || !封存字段内容合法(f.内容) || !检查预期材料(f))
                throw std::logic_error("readonly field selector current material damaged");
        }
        if (当前 != s.字段组) return 状态::预期不符;
    }
    for (const auto& s : 正规.外部关系集合组) {
        for (const auto& r : s.关系组)
            if (!节点存在(r.源节点) || !节点存在(r.目标节点)) return 状态::引用不存在;
        std::vector<基础外部关系> 当前;
        std::vector<基础外部关系> 关联;
        读取节点关系已加锁(s.节点,s.出向,s.类型,关联);
        for (const auto& r : 关联) {
            if ((s.角色或顺序 && r.角色或顺序 != *s.角色或顺序)
                || (s.对端节点 && (s.出向 ? r.目标节点 : r.源节点) != *s.对端节点)) continue;
            if (!有效(r.编码) || !节点存在(r.源节点) || !节点存在(r.目标节点))
                throw std::logic_error("readonly relation selector current material damaged");
            当前.push_back(r);
        }
        if (当前 != s.关系组) return 状态::预期不符;
    }
    return 状态::已完成;
}

基础节点组追加状态 基础数据集::核验只读预期(const 基础只读预期& 预期) const noexcept {
    using 状态 = 基础节点组追加状态;
    try {
        std::shared_lock 锁(互斥_);
        核验可用已加锁();
        return 核验只读预期已加锁(预期);
    } catch (const std::bad_alloc&) { return 状态::资源失败;
    } catch (const std::length_error&) { return 状态::资源失败;
    } catch (const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"核验只读预期", L"只读集合或当前索引损坏。", e.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"核验只读预期", L"未知只读集合核验异常。");
    }
}

基础节点组追加结果 基础数据集::原子追加节点组(
    const 基础节点组追加请求& 请求) noexcept {
    return 追加并核自键(请求, {});
}

基础节点组追加结果 基础数据集::追加并核自键(
    const 基础节点组追加请求& 请求, std::span<const 基础自键定义> 新自键) noexcept {
    HY_EGO_TIME_FUNCTION(L"原子追加节点组");
    using 状态 = 基础节点组追加状态;
    try {
        std::unique_lock 锁(互斥_);
        核验可用已加锁();
        写入守卫 交付{*this, false};
#ifdef HY_EGO_DEBUG_LOG_FUNCTION_TIMING
        本次函数计时.已取锁();
#endif
        if (请求.新节点组.empty() && 请求.追加字段组.empty()
            && 请求.替换字段组.empty() && 请求.追加外部关系组.empty()
            && 请求.删除字段关系组.empty()
            && 请求.删除节点组.empty() && 请求.删除外部关系组.empty()
            && 请求.当前字段赋值组.empty() && 请求.当前整数递增组.empty()
            && 请求.预期既有节点组.empty() && 请求.预期联合节点组.empty()
            && 请求.容许新增入向预期组.empty() && 只读预期为空(请求.只读预期))
            return {状态::入口拒绝, {}, {}};
        std::optional<自键标记索引> 自键标记组;
        if (!收集新节点自键标记(请求.新节点组, 自键标记组)) return {状态::入口拒绝, {}, {}};
        // 既有节点补自键与新节点自键在同一把写锁下排除异主同名。
        std::set<std::string_view> 追加标记;
        for (const auto& 定义 : 新自键) 追加标记.insert(定义.标记);
        if (自键标记组 || !追加标记.empty()) {
            for (const auto& [编码, 字段] : 字段关系_) {
                const auto* 标记 = 读取自键字符串(字段);
                if (标记 && ((自键标记组 && 自键标记组->contains(*标记)) || 追加标记.contains(*标记)))
                    return {状态::预期不符, {}, {}};
            }
        }
        std::set<稳定编码> 删除节点码, 删除外部关系码;
        for (const auto 编码 : 请求.删除节点组) {
            if (!有效(编码) || !删除节点码.insert(编码).second)
                return {状态::入口拒绝, {}, {}};
            if (!节点存在(编码)) return {状态::节点不存在, {}, {}};
        }
        for (const auto 编码 : 请求.删除外部关系组) {
            if (!有效(编码) || !删除外部关系码.insert(编码).second)
                return {状态::入口拒绝, {}, {}};
            if (!外部关系_.contains(编码.值)) return {状态::引用不存在, {}, {}};
        }
        if (!只读预期为空(请求.只读预期)) {
            const auto 校验 = 核验只读预期已加锁(请求.只读预期);
            if (校验 != 状态::已完成) return {校验, {}, {}};
        }
        窄写材料 窄写;
        const auto 窄写状态=构造窄写材料(请求,窄写);
        if(窄写状态!=状态::已完成)return {窄写状态,{},{}};
        const auto 检查字段 = [&](稳定编码 键, const 基础组内字段内容& 内容) {
            if (!有效(键) || 内容.valueless_by_exception()) return 状态::入口拒绝;
            if (!节点存在(键)) return 状态::引用不存在;
            if (const auto* 引用 = std::get_if<稳定编码>(&内容)) {
                if (!有效(*引用)) return 状态::入口拒绝;
                if (!节点存在(*引用)) return 状态::引用不存在;
            } else if (const auto* 内部 = std::get_if<基础组内节点引用>(&内容)) {
                if (内部->索引 >= 请求.新节点组.size()) return 状态::入口拒绝;
            } else if (std::get<基础值>(内容).材料.valueless_by_exception()) return 状态::入口拒绝;
            return 状态::已完成;
        };
        std::set<稳定编码> 宿主组;
        for (const auto& 结构 : 请求.预期既有节点组) {
            const auto 宿主 = 结构.节点.编码;
            if (!有效(宿主) || !宿主组.insert(宿主).second) return {状态::入口拒绝, {}, {}};
            if (!节点存在(宿主)) return {状态::节点不存在, {}, {}};
            auto 预期字段 = 结构.字段组;
            std::sort(预期字段.begin(), 预期字段.end(), [](const auto& 左, const auto& 右) {
                return 左.编码 < 右.编码;
            });
            稳定编码 上项;
            for (const auto& 项 : 预期字段) {
                if (!有效(项.编码) || 项.编码 == 上项 || 项.所属节点 != 宿主
                    || 项.内容.valueless_by_exception()) return {状态::入口拒绝, {}, {}};
                上项 = 项.编码;
                const auto 内容 = std::visit([](const auto& 值) -> 基础组内字段内容 { return 值; }, 项.内容);
                const auto 检查 = 检查字段(项.字段节点, 内容);
                if (检查 != 状态::已完成) return {检查, {}, {}};
            }
            std::vector<基础字段关系> 当前字段;
            读取节点字段已加锁(宿主, 当前字段);
            if (当前字段 != 预期字段) return {状态::预期不符, {}, {}};
        }
        std::set<稳定编码> 联合宿主组;
        for (const auto& 快照 : 请求.预期联合节点组) {
            const auto 宿主 = 快照.结构.节点.编码;
            if (!有效(宿主) || !联合宿主组.insert(宿主).second)
                return {状态::入口拒绝, {}, {}};
            if (!节点存在(宿主)) return {状态::节点不存在, {}, {}};
            if (!联合快照相等(读取联合快照已加锁(宿主), 快照))
                return {状态::预期不符, {}, {}};
            宿主组.insert(宿主);
        }
        // 读取组为本请求读取并预期的全部节点：容许预期组与严格联合预期组。
        std::set<稳定编码> 容许组节点;
        for (const auto& 快照 : 请求.容许新增入向预期组) 容许组节点.insert(快照.结构.节点.编码);
        if (!请求.容许新增入向预期组.empty())
            for (const auto& 快照 : 请求.预期联合节点组) 容许组节点.insert(快照.结构.节点.编码);
        for (const auto& 快照 : 请求.容许新增入向预期组) {
            const auto 宿主 = 快照.结构.节点.编码;
            if (!有效(宿主)) return {状态::入口拒绝, {}, {}};
            // 入向字段身份不得重复（重复会让同一当前字段被两次命中）。
            if (!编码严格递增(快照.入向字段组)) {
                std::set<稳定编码> 已见;
                for (const auto& 字段 : 快照.入向字段组)
                    if (!已见.insert(字段.编码).second) return {状态::入口拒绝, {}, {}};
            }
            if (!节点存在(宿主)) return {状态::节点不存在, {}, {}};
            if (!联合快照容许新增入向(读取联合快照已加锁(宿主), 快照, 容许组节点))
                return {状态::预期不符, {}, {}};
        }
        std::set<稳定编码> 删除字段码;
        for (const auto 编码 : 请求.删除字段关系组) {
            if (!有效(编码) || !删除字段码.insert(编码).second)
                return {状态::入口拒绝, {}, {}};
            const auto 位置 = 字段关系_.find(编码.值);
            if (位置 == 字段关系_.end())return {状态::入口拒绝, {}, {}};
            const bool 窄许可=窄写.旧字段.contains(编码);
            if (!联合宿主组.contains(位置->second.所属节点) && !窄许可)
                return {状态::入口拒绝, {}, {}};
            // 所属完整快照已相等；节点引用删除还须保护旧目标的完整结构。
            const auto& 字段 = 位置->second;
            if (字段.内容.valueless_by_exception() || !节点存在(字段.字段节点))
                throw std::logic_error("追加删除字段的当前内容或字段节点损坏");
            if (const auto* 目标 = std::get_if<稳定编码>(&字段.内容)) {
                if (!节点存在(*目标))
                    throw std::logic_error("追加删除字段的当前引用目标缺失");
                if (!联合宿主组.contains(*目标) && !窄许可) return {状态::入口拒绝, {}, {}};
            } else if (std::get<基础值>(字段.内容).材料.valueless_by_exception()) {
                throw std::logic_error("追加删除字段的当前直接值损坏");
            }
#if HY_EGO_CORE_INDEX_AUDIT
            核验字段索引已加锁(字段);
#endif
        }
        // 单个直接整数替换不会改变字段身份、键、引用或自键字符串。
        // 在原校验中保留锁内位置和待发布值；到最后发布区之前不修改正式记录。
        const bool 可增量 = 请求.删除节点组.empty() && 请求.删除字段关系组.empty()
            && 请求.删除外部关系组.empty() && 请求.当前字段赋值组.empty() && 请求.当前整数递增组.empty();
        std::int64_t* 整数位置 = nullptr;
        std::int64_t 待写整数{};
        std::set<稳定编码> 替换字段码;
        for (const auto& 项 : 请求.替换字段组) {
            if (!有效(项.字段关系) || !替换字段码.insert(项.字段关系).second
                || 删除字段码.contains(项.字段关系)
                || 项.新内容.valueless_by_exception()) return {状态::入口拒绝, {}, {}};
            const auto 位置 = 字段关系_.find(项.字段关系.值);
            if (位置 == 字段关系_.end())return {状态::入口拒绝, {}, {}};
            const bool 窄许可=窄写.旧字段.contains(项.字段关系);
            if (!联合宿主组.contains(位置->second.所属节点) && !窄许可)
                return {状态::入口拒绝, {}, {}};
            const auto 内容 = std::visit([](const auto& 值) -> 基础组内字段内容 { return 值; }, 项.新内容);
            const auto 检查 = 检查字段(位置->second.字段节点, 内容);
            if (检查 != 状态::已完成) return {检查, {}, {}};
            if (可增量 && !请求.新节点组.empty() && 请求.替换字段组.size() == 1) {
                auto& 旧 = 位置->second;
                auto* 前 = std::get_if<基础值>(&旧.内容);
                const auto* 后 = std::get_if<基础值>(&项.新内容);
                auto* 原整数 = 前 ? std::get_if<std::int64_t>(&前->材料) : nullptr;
                const auto* 新整数 = 后 ? std::get_if<std::int64_t>(&后->材料) : nullptr;
                if (原整数 && 新整数 && 旧.编码 == 项.字段关系
                    && 所属字段索引_.contains({旧.所属节点.值, 旧.字段节点.值, 旧.编码.值})
                    && 字段节点索引_.contains({旧.字段节点.值, 旧.编码.值})) {
                    整数位置 = 原整数;
                    待写整数 = *新整数;
                }
            }
            const auto& 旧内容 = std::as_const(位置->second.内容);
            if (const auto* 旧目标 = std::get_if<稳定编码>(&旧内容); 旧目标 && !节点存在(*旧目标))
                throw std::logic_error("追加替换字段的当前引用目标缺失");
            for (const auto* 引用 : {std::get_if<稳定编码>(&旧内容),
                    std::get_if<稳定编码>(&项.新内容)})
                if (引用 && !联合宿主组.contains(*引用) && !窄许可) return {状态::入口拒绝, {}, {}};
#if HY_EGO_CORE_INDEX_AUDIT
            核验字段索引已加锁(位置->second);
#endif
        }
        const auto 检查端点 = [&](const std::variant<稳定编码, 基础组内节点引用>& 端点) {
            if (端点.valueless_by_exception()) return 状态::入口拒绝;
            if (const auto* 编码 = std::get_if<稳定编码>(&端点)) {
                if (!有效(*编码) || (!联合宿主组.contains(*编码) && !窄写.关系端点.contains(*编码)))return 状态::入口拒绝;
                return 节点存在(*编码) ? 状态::已完成 : 状态::引用不存在;
            }
            return std::get<基础组内节点引用>(端点).索引 < 请求.新节点组.size()
                ? 状态::已完成 : 状态::入口拒绝;
        };
        for (const auto& 项 : 请求.追加外部关系组) {
            if (!有效(项.类型)) return {状态::入口拒绝, {}, {}};
            const auto 源检查 = 检查端点(项.源节点), 目标检查 = 检查端点(项.目标节点);
            if (源检查 != 状态::已完成) return {源检查, {}, {}};
            if (目标检查 != 状态::已完成) return {目标检查, {}, {}};
        }
        std::optional<std::set<稳定编码>> 只读引用目标;
        const auto 核验U64已有节点 = [&](稳定编码 编码) {
            if (!联合宿主组.contains(编码)) {
                if (!只读引用目标) {
                    只读引用目标.emplace();
                    for (const auto& 预期 : 请求.只读预期.节点组) 只读引用目标->insert(预期.编码);
                }
                if (!只读引用目标->contains(编码)) return 状态::入口拒绝;
            }
            return 节点存在(编码) ? 状态::已完成 : 状态::引用不存在;
        };
        for (const auto& 节点 : 请求.新节点组) {
            for (const auto& 项 : 节点.字段组) {
                const auto 检查 = 检查字段(项.字段节点, 项.内容);
                if (检查 != 状态::已完成) return {检查, {}, {}};
            }
            const auto 检查 = 核验待解析U64字段(节点, 请求.新节点组.size(), 核验U64已有节点);
            if (检查 != 状态::已完成) return {检查, {}, {}};
            if (节点.待解析U64字段 && !节点存在(节点.待解析U64字段->字段节点))
                return {状态::引用不存在, {}, {}};
        }
        std::set<std::pair<稳定编码,稳定编码>> 当前追加键;
        for (const auto& key : 请求.当前追加字段键组) {
            if (!有效(key.所属节点) || !有效(key.字段节点)) return {状态::入口拒绝, {}, {}};
            if (!节点存在(key.所属节点) || !节点存在(key.字段节点)) return {状态::引用不存在, {}, {}};
            当前追加键.emplace(key.所属节点,key.字段节点);
        }
        for (const auto& 项 : 请求.追加字段组) {
            const bool 窄许可=窄写.字段键.contains({项.所属节点,项.字段节点})
                || 当前追加键.contains({项.所属节点,项.字段节点});
            if (!有效(项.所属节点) || (!宿主组.contains(项.所属节点) && !窄许可)) return {状态::入口拒绝, {}, {}};
            if ((!请求.替换字段组.empty() || !请求.追加外部关系组.empty()
                    || !请求.删除字段关系组.empty())
                && !联合宿主组.contains(项.所属节点) && !窄许可) return {状态::入口拒绝, {}, {}};
            const auto 检查 = 检查字段(项.字段节点, 项.内容);
            if (检查 != 状态::已完成) return {检查, {}, {}};
        }
        // 当前字段按L1锁内索引定位，不读取或比较调用方旧值。
        struct 当前操作准备 final {
            稳定编码 宿主,键;
            std::optional<基础字段关系> 前;
            基础组内字段内容 新内容;
        };
        std::vector<当前操作准备> 当前操作;
        当前操作.reserve(请求.当前字段赋值组.size()+请求.当前整数递增组.size());
        std::set<std::pair<稳定编码,稳定编码>> 当前键;
        const auto 查当前=[&](稳定编码 host,稳定编码 key,std::optional<基础字段关系>& out) {
            if(!有效(host) || !有效(key))return 状态::入口拒绝;
            if(!节点存在(host) || !节点存在(key))return 状态::引用不存在;
            auto it=所属字段索引_.lower_bound({host.值,key.值,0});
            if(it!=所属字段索引_.end() && std::get<0>(*it)==host.值 && std::get<1>(*it)==key.值) {
                const auto found=字段关系_.find(std::get<2>(*it));
                if(found==字段关系_.end())throw std::logic_error("current field index broken");
                out=found->second;
                ++it;
                if(it!=所属字段索引_.end() && std::get<0>(*it)==host.值 && std::get<1>(*it)==key.值)
                    return 状态::入口拒绝;
            }
            return 状态::已完成;
        };
        const auto prepare=[&](稳定编码 host,稳定编码 key,const 基础组内字段内容& value,bool increment) {
            if(!当前键.emplace(host,key).second)return 状态::入口拒绝;
            std::optional<基础字段关系> before;
            const auto found=查当前(host,key,before);
            if(found!=状态::已完成)return found;
            if(increment) {
                const auto raw=before ? std::get_if<基础值>(&before->内容) : nullptr;
                const auto n=raw ? std::get_if<std::int64_t>(&raw->材料) : nullptr;
                if(!n)return 状态::入口拒绝;
                const auto next=*n==(std::numeric_limits<std::int64_t>::max)() ? *n : *n+1;
                当前操作.push_back({host,key,std::move(before),基础值{next}});
            } else {
                const auto checked=检查字段(key,value);
                if(checked!=状态::已完成)return checked;
                当前操作.push_back({host,key,std::move(before),value});
            }
            return 状态::已完成;
        };
        for(const auto& item:请求.当前字段赋值组) {
            const auto checked=prepare(item.所属节点,item.字段节点,item.内容,false);
            if(checked!=状态::已完成)return {checked,{},{}};
        }
        for(const auto& item:请求.当前整数递增组) {
            const auto checked=prepare(item.所属节点,item.字段节点,基础值{std::int64_t{0}},true);
            if(checked!=状态::已完成)return {checked,{},{}};
        }
        for(const auto& item:请求.追加字段组)
            if(当前键.contains({item.所属节点,item.字段节点}))return {状态::入口拒绝,{},{}};
        const auto 旧键冲突=[&](稳定编码 id) {
            const auto it=字段关系_.find(id.值);
            return it!=字段关系_.end() && 当前键.contains({it->second.所属节点,it->second.字段节点});
        };
        for(const auto id:请求.删除字段关系组)if(旧键冲突(id))return {状态::入口拒绝,{},{}};
        for(const auto& item:请求.替换字段组)if(旧键冲突(item.字段关系))return {状态::入口拒绝,{},{}};
        // 纯追加和带单个整数替换的新增共用同一批私有候选。其余混合写仍核完整副本。
        const bool 纯追加 = 可增量 && 请求.替换字段组.empty();
        const bool 增量候选 = 纯追加 || 整数位置 != nullptr;
#ifdef HY_EGO_DEBUG_LOG_FUNCTION_TIMING
        using namespace 日志系统内部::函数计时;
        static thread_local 统计 追加计时{L"纯追加候选至返回"}, 混合计时{L"混合候选至返回"};
        static thread_local 统计 索引计时{L"准备候选索引"}, 记录计时{L"准备候选记录"};
        static thread_local 统计 整数计时{L"新增并替换整数至返回"};
        作用域 候选计时{纯追加 ? 追加计时 : (整数位置 ? 整数计时 : 混合计时)};
#endif
        const auto 准备候选 = [增量候选]<class 表>(const 表& 当前) {
#ifdef HY_EGO_DEBUG_LOG_FUNCTION_TIMING
            作用域 表计时{(requires { typename 表::mapped_type; }) ? 记录计时 : 索引计时};
#endif
            return 增量候选 ? 表{} : 当前;
        };
        auto 候选节点 = 准备候选(节点_);
        auto 候选字段 = 准备候选(字段关系_);
        auto 候选所属索引 = 准备候选(所属字段索引_);
        auto 候选目标索引 = 准备候选(目标字段索引_);
        auto 候选入向索引 = 准备候选(入向字段索引_);
        auto 候选字段键索引 = 准备候选(字段节点索引_);
        std::optional<decltype(外部关系_)> 候选关系;
        std::optional<decltype(源关系索引_)> 候选源关系索引,候选目标关系索引;
        if (!请求.追加外部关系组.empty() || !请求.删除外部关系组.empty()) {
            候选关系.emplace(准备候选(外部关系_));
            候选源关系索引.emplace(准备候选(源关系索引_));
            候选目标关系索引.emplace(准备候选(目标关系索引_));
        }
        基础节点组追加结果 结果{状态::已完成, {}, {}};
        结果.新节点组.reserve(请求.新节点组.size());
        结果.追加字段关系组.reserve(请求.追加字段组.size());
        结果.追加外部关系组.reserve(请求.追加外部关系组.size());
        结果.新节点初始字段关系组.resize(请求.新节点组.size());
        for (std::size_t i = 0; i < 请求.新节点组.size(); ++i)
            结果.新节点初始字段关系组[i].resize(新节点初始字段数量(请求.新节点组[i]));
        auto 候选高水位 = 下一个编码_;
        const auto 预分配编码 = [&]() noexcept -> 稳定编码 {
            if (候选高水位 == 0 || 候选高水位 == (std::numeric_limits<std::uint64_t>::max)()) return {};
            return {候选高水位++};
        };
        const auto 已占用 = [&](稳定编码 编码) {
            if (增量候选) return 节点_.contains(编码.值) || 字段关系_.contains(编码.值) || 外部关系_.contains(编码.值);
            return 候选节点.contains(编码.值) || 候选字段.contains(编码.值)
                || (候选关系 ? 候选关系->contains(编码.值) : 外部关系_.contains(编码.值));
        };
        for (std::size_t i = 0; i < 请求.新节点组.size(); ++i) {
            const auto 编码 = 预分配编码();
            if (!有效(编码)) return {状态::资源失败, {}, {}};
            if (已占用(编码)) throw std::logic_error("append node identity collision");
            候选节点.emplace(编码.值, 基础节点{编码});
            结果.新节点组.push_back(编码);
        }
        for (const auto 编码 : 请求.删除字段关系组) {
            const auto 位置 = 候选字段.find(编码.值);
            if (位置 == 候选字段.end())
                throw std::logic_error("追加删除字段的候选记录缺失");
            const auto& 字段 = 位置->second;
            删字段索引(字段,候选所属索引,候选目标索引,候选入向索引,候选字段键索引);
            候选字段.erase(位置);
        }
        if (!增量候选) {
            for (const auto& 项 : 请求.替换字段组) {
                auto& 字段 = 候选字段.at(项.字段关系.值);
                删字段索引(字段,候选所属索引,候选目标索引,候选入向索引,候选字段键索引);
                字段.内容 = 项.新内容;
                加字段索引(字段,候选所属索引,候选目标索引,候选入向索引,候选字段键索引);
            }
        }
        for (const auto 编码 : 请求.删除外部关系组) {
            const auto 位置 = 候选关系->find(编码.值);
            if (位置 == 候选关系->end())
                throw std::logic_error("combined deletion candidate relation missing");
            删关系索引(位置->second, *候选源关系索引, *候选目标关系索引);
            候选关系->erase(位置);
        }
        const auto 加字段 = [&](稳定编码 宿主, 稳定编码 键, 基础组内字段内容 源) {
            基础字段内容 内容;
            if (auto* 值 = std::get_if<基础值>(&源)) 内容 = std::move(*值);
            else if (const auto* 引用 = std::get_if<稳定编码>(&源)) 内容 = *引用;
            else 内容 = 结果.新节点组.at(std::get<基础组内节点引用>(源).索引);
            const auto 编码 = 预分配编码();
            if (!有效(编码)) return 编码;
            if (已占用(编码)) throw std::logic_error("append field identity collision");
            const auto 位置 = 候选字段.emplace_hint(候选字段.end(), 编码.值,
                基础字段关系{编码, 宿主, 键, std::move(内容)});
            加字段索引(位置->second,候选所属索引,候选目标索引,候选入向索引,候选字段键索引);
            return 编码;
        };
        for (std::size_t i = 0; i < 请求.新节点组.size(); ++i) {
            const auto& 节点请求 = 请求.新节点组[i];
            for (std::size_t j = 0; j < 节点请求.字段组.size(); ++j) {
                const auto& 项 = 节点请求.字段组[j];
                const auto 字段码 = 加字段(结果.新节点组[i], 项.字段节点, 项.内容);
                if (!有效(字段码)) return {状态::资源失败, {}, {}};
                结果.新节点初始字段关系组[i][j] = 字段码;
            }
            if (const auto& 字段 = 节点请求.待解析U64字段) {
                std::vector<std::uint64_t> 元素组;
                元素组.reserve(字段->元素组.size());
                for (const auto& 元素 : 字段->元素组) {
                    if (const auto* 字面量 = std::get_if<std::uint64_t>(&元素)) 元素组.push_back(*字面量);
                    else if (const auto* 已有 = std::get_if<稳定编码>(&元素)) 元素组.push_back(已有->值);
                    else 元素组.push_back(结果.新节点组.at(std::get<基础组内节点引用>(元素).索引).值);
                }
                const auto 字段码 = 加字段(结果.新节点组[i], 字段->字段节点, 基础值{std::move(元素组)});
                if (!有效(字段码)) return {状态::资源失败, {}, {}};
                结果.新节点初始字段关系组[i][节点请求.字段组.size()] = 字段码;
            }
            if (const auto& 标记 = 节点请求.自键标记) {
                const auto 节点 = 结果.新节点组[i];
                const auto 字段码 = 加字段(节点, 节点, 基础值{*标记});
                if (!有效(字段码)) return {状态::资源失败, {}, {}};
                结果.新节点初始字段关系组[i].back() = 字段码;
            }
        }
        for (const auto& 项 : 请求.追加字段组) {
            const auto 字段码 = 加字段(项.所属节点, 项.字段节点, 项.内容);
            if (!有效(字段码)) return {状态::资源失败, {}, {}};
            结果.追加字段关系组.push_back(字段码);
        }
        结果.当前字段变化组.reserve(当前操作.size());
        for(const auto& item:当前操作) {
            稳定编码 id;
            if(item.前) {
                id=item.前->编码;
                auto& field=候选字段.at(id.值);
                删字段索引(field,候选所属索引,候选目标索引,候选入向索引,候选字段键索引);
                if(const auto* value=std::get_if<基础值>(&item.新内容))field.内容=*value;
                else if(const auto* ref=std::get_if<稳定编码>(&item.新内容))field.内容=*ref;
                else field.内容=结果.新节点组.at(std::get<基础组内节点引用>(item.新内容).索引);
                加字段索引(field,候选所属索引,候选目标索引,候选入向索引,候选字段键索引);
            } else {
                id=加字段(item.宿主,item.键,item.新内容);
                if(!有效(id))return {状态::资源失败,{},{}};
            }
            结果.当前字段变化组.push_back({item.前,候选字段.at(id.值)});
        }
        const auto 解析端点 = [&](const std::variant<稳定编码, 基础组内节点引用>& 端点) {
            if (const auto* 编码 = std::get_if<稳定编码>(&端点)) return *编码;
            return 结果.新节点组.at(std::get<基础组内节点引用>(端点).索引);
        };
        for (const auto& 项 : 请求.追加外部关系组) {
            const auto 编码 = 预分配编码();
            if (!有效(编码)) return {状态::资源失败, {}, {}};
            if (已占用(编码)) throw std::logic_error("append relation identity collision");
            const 基础外部关系 边{编码,解析端点(项.源节点),解析端点(项.目标节点),项.类型,项.角色或顺序};
            候选关系->emplace(编码.值,边);
            加关系索引(边,*候选源关系索引,*候选目标关系索引);
            结果.追加外部关系组.push_back(编码);
        }
        // 只检查整次变化后的候选；同批解除引用合法，新写入残留引用也必须拒绝。
        const auto& 最终源关系索引 = 候选源关系索引 ? *候选源关系索引 : 源关系索引_;
        const auto& 最终目标关系索引 = 候选目标关系索引 ? *候选目标关系索引 : 目标关系索引_;
        for (const auto 编码 : 请求.删除节点组) {
            const auto 有三元引用 = [&](const auto& 索引) {
                const auto it = 索引.lower_bound({编码.值, 0, 0});
                return it != 索引.end() && std::get<0>(*it) == 编码.值;
            };
            const auto 有二元引用 = [&](const auto& 索引) {
                const auto it = 索引.lower_bound({编码.值, 0});
                return it != 索引.end() && it->first == 编码.值;
            };
            if (有三元引用(候选所属索引) || 有二元引用(候选字段键索引)
                || 有二元引用(候选入向索引) || 有三元引用(最终源关系索引)
                || 有三元引用(最终目标关系索引))
                return {状态::引用仍存在, {}, {}};
        }
        for (const auto 编码 : 请求.删除节点组) 候选节点.erase(编码.值);
        if (自键标记组) {
            std::size_t 已核自键 = 0;
            for (const auto& [编码, 字段] : 候选字段) {
                const auto* 标记 = 读取自键字符串(字段);
                if (!标记) continue;
                const auto 预期 = 自键标记组->find(*标记);
                if (预期 == 自键标记组->end()) continue;
                const auto 槽 = 预期->second;
                if (字段.所属节点 != 结果.新节点组[槽]
                    || 字段.编码 != 结果.新节点初始字段关系组[槽].back()) return {状态::入口拒绝, {}, {}};
                ++已核自键;
            }
            if (已核自键 != 自键标记组->size()) return {状态::内部不一致, {}, {}};
        }
        // 新号区间只含新增。旧号按本次实际替换、删除、赋值和递增收集。
        const auto 持久化候选 = [&] {
            if (!持久_) return;
            结构写集 写集;
            写集.收集新号(候选节点,下一个编码_);
            写集.收集新号(候选字段,下一个编码_);
            if (候选关系) 写集.收集新号(*候选关系,下一个编码_);
            for (auto 码 : 删除节点码) 写集.删除(节点_.at(码.值));
            for (auto 码 : 删除外部关系码) 写集.删除(外部关系_.at(码.值));
            for (auto 码 : 删除字段码) 写集.删除(字段关系_.at(码.值));
            for (auto 码 : 替换字段码) {
                const auto& 原 = 字段关系_.at(码.值);
                if (整数位置) {
                    auto 后 = 原;
                    后.内容 = 基础值{待写整数};
                    写集.替换(原,后);
                } else 写集.替换(原,候选字段.at(码.值));
            }
            for (const auto& 项 : 结果.当前字段变化组)
                if (项.前) 写集.替换(*项.前,项.后);
            提交写集已加锁(写集,候选高水位);
        };
        if (增量候选) {
            // 预分配编码严格递增，已逐码核对三张原表。原有自键冲突也在准备前排除。
            结果.有变化 = 候选高水位 != 下一个编码_;
            if (!结果.有变化) return 结果;
            const auto 核容量 = [](const auto& 当前, const auto& 新增) {
                return 新增.size() <= 当前.max_size() - 当前.size();
            };
            const auto 核索引 = [&](const auto& 当前, const auto& 新增) {
                if (!核容量(当前, 新增)) return false;
                for (const auto& 键 : 新增)
                    if (当前.contains(键)) throw std::logic_error("append index collision");
                return true;
            };
            if (!核容量(节点_, 候选节点) || !核容量(字段关系_, 候选字段)
                || !核索引(所属字段索引_, 候选所属索引) || !核索引(目标字段索引_, 候选目标索引)
                || !核索引(入向字段索引_, 候选入向索引) || !核索引(字段节点索引_, 候选字段键索引)
                || (候选关系 && (!核容量(外部关系_, *候选关系)
                    || !核索引(源关系索引_, *候选源关系索引) || !核索引(目标关系索引_, *候选目标关系索引))))
                return {状态::资源失败, {}, {}};
            // 唯一发布区。相同默认分配器的有序容器转移已分配节点，比较仅含无符号整数。
            // 容量和全键冲突均已排除，不在此处分配、回调或返回部分成功。
            HY_EGO_TIME_FUNCTION(L"合入新增记录与索引");
            持久化候选();
            节点_.merge(候选节点);
            字段关系_.merge(候选字段);
            所属字段索引_.merge(候选所属索引);
            目标字段索引_.merge(候选目标索引);
            入向字段索引_.merge(候选入向索引);
            字段节点索引_.merge(候选字段键索引);
            if (候选关系) {
                外部关系_.merge(*候选关系);
                源关系索引_.merge(*候选源关系索引);
                目标关系索引_.merge(*候选目标关系索引);
            }
            // 同一独占锁内 map::merge 保持原元素地址，整数赋值不分配且不改变索引。
            if (整数位置) *整数位置 = 待写整数;
            下一个编码_ = 候选高水位;
            return 结果;
        }
        结果.有变化 = 候选高水位 != 下一个编码_ || 候选节点 != 节点_ || 候选字段 != 字段关系_
            || (候选关系 && *候选关系 != 外部关系_);
        if (!结果.有变化) return 结果;
        // 全部候选与索引已闭合；以下交换不再分配。
        持久化候选();
        下一个编码_ = 候选高水位;
        节点_.swap(候选节点); 字段关系_.swap(候选字段);
        所属字段索引_.swap(候选所属索引); 目标字段索引_.swap(候选目标索引);
        入向字段索引_.swap(候选入向索引);
        字段节点索引_.swap(候选字段键索引);
        if (候选关系) {
            外部关系_.swap(*候选关系);
            源关系索引_.swap(*候选源关系索引);
            目标关系索引_.swap(*候选目标关系索引);
        }
        return 结果;
    } catch (const 恢复期间拒绝写入&) { return {状态::入口拒绝, {}, {}};
    } catch (const 持久写入资源失败&) { return {状态::资源失败, {}, {}};
    } catch (const std::bad_alloc&) { return {状态::资源失败, {}, {}};
    } catch (const std::length_error&) { return {状态::资源失败, {}, {}};
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"原子追加节点组", L"追加结构或索引异常", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"原子追加节点组", L"未知追加异常");
    }
}

基础片段封存结果 基础数据集::封存原子追加片段(
    const 基础节点组追加请求& 请求) noexcept {
    using 状态 = 基础节点组追加状态;
    try {
        auto 材料 = std::make_shared<基础封存追加片段::内容>();
        材料->请求 = 请求;
        const auto 检查 = 规范化封存请求(材料->请求);
        if (检查 != 状态::已完成) return {检查, {}};
        {
            std::unique_lock 锁(互斥_);
        核验可用已加锁();
            if (!封存实例身份_) 封存实例身份_ = std::make_shared<const int>(0);
            材料->数据集身份 = 封存实例身份_;
        }
        return {状态::已完成, 基础封存追加片段{std::move(材料)}};
    } catch (const std::bad_alloc&) { return {状态::资源失败, {}};
    } catch (const std::length_error&) { return {状态::资源失败, {}};
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"封存原子追加片段", L"封存结构异常", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"封存原子追加片段", L"未知封存异常");
    }
}

namespace {
基础组合发表状态 映射组合结构状态(基础节点组追加状态 状态) noexcept {
    using A = 基础节点组追加状态;
    using P = 基础组合发表状态;
    switch (状态) {
    case A::预期不符: return P::前提已变化;
    case A::资源失败: return P::资源失败;
    case A::内部不一致: return P::内部不一致;
    default: return P::入口拒绝;
    }
}
}

基础组合发表结果 基础数据集::提交结构变化(const 基础节点组追加请求& 请求) noexcept {
    using P = 基础组合发表状态;
    try {
        const auto 封存 = 封存原子追加片段(请求);
        if (!封存.片段) return {映射组合结构状态(封存.状态), 封存.状态};
        return 提交结构变化(std::vector<基础封存追加片段>{*封存.片段});
    } catch (const std::bad_alloc&) { return {P::资源失败}; }
      catch (const std::length_error&) { return {P::资源失败}; }
}

基础组合发表结果 基础数据集::提交结构变化(const std::vector<基础封存追加片段>& 片段组) noexcept {
    using P = 基础组合发表状态;
    using A = 基础节点组追加状态;
    auto 结果 = 原子追加封存片段组(片段组);
    const auto 状态 = 结果.状态 == A::已完成
        ? (结果.有变化 ? P::已发表 : P::无变化) : 映射组合结构状态(结果.状态);
    return {状态, 结果.状态, std::move(结果.片段回执组)};
}

基础片段组合结果 基础数据集::原子追加封存片段组(
    const std::vector<基础封存追加片段>& 片段组) noexcept {
    using 状态 = 基础节点组追加状态;
    bool 已发布 = false;
    try {
        if (片段组.empty()) return {状态::入口拒绝, {}};
        std::shared_ptr<const int> 本数据集;
        {
            std::shared_lock 锁(互斥_);
        核验可用已加锁();
            本数据集 = 封存实例身份_;
        }
        基础节点组追加请求 联合;
        std::set<const 基础封存追加片段::内容*> 已用片段;
        std::map<稳定编码, const 基础联合节点快照*> 联合预期;
        std::map<稳定编码, const 基础字段关系*> 旧字段;
        std::map<稳定编码, 基础字段关系> 窄旧字段;
        std::map<稳定编码, std::size_t> 字段写者;
        std::map<std::pair<稳定编码, 稳定编码>, std::size_t> 字段键写者;
        std::set<稳定编码> 已删节点, 已删外部关系;
        // 布尔标记区别既有正式编码和本次组内索引，避免两个命名空间碰撞。
        using 端点键 = std::pair<bool, std::uint64_t>;
        using 边键 = std::tuple<端点键, 端点键, 基础外部关系类型, std::int64_t>;
        std::map<边键, std::size_t> 边写者;
        std::vector<std::shared_ptr<基础片段发布回执::内容>> 回执内容;
        基础片段组合结果 结果{状态::已完成, {}};
        回执内容.reserve(片段组.size());
        结果.片段回执组.reserve(片段组.size());
        const auto 检查容量 = [](std::size_t 当前, std::size_t 增量) {
            if (增量 > (std::numeric_limits<std::size_t>::max)() - 当前)
                throw std::length_error("sealed composition size overflow");
        };
        for (std::size_t i = 0; i < 片段组.size(); ++i) {
            const auto& 片段 = 片段组[i];
            if (!片段.内容_ || !本数据集 || 片段.内容_->数据集身份 != 本数据集
                || !已用片段.insert(片段.内容_.get()).second)
                return {状态::入口拒绝, {}};
            const auto& 请求 = 片段.内容_->请求;
            for (const auto 编码 : 请求.删除节点组)
                if (!已删节点.insert(编码).second) return {状态::入口拒绝, {}};
            for (const auto 编码 : 请求.删除外部关系组)
                if (!已删外部关系.insert(编码).second) return {状态::入口拒绝, {}};
            联合.只读预期.节点组.insert(联合.只读预期.节点组.end(), 请求.只读预期.节点组.begin(), 请求.只读预期.节点组.end());
            联合.只读预期.字段集合组.insert(联合.只读预期.字段集合组.end(), 请求.只读预期.字段集合组.begin(), 请求.只读预期.字段集合组.end());
            联合.只读预期.外部关系集合组.insert(联合.只读预期.外部关系集合组.end(), 请求.只读预期.外部关系集合组.begin(), 请求.只读预期.外部关系集合组.end());
            联合.容许新增入向预期组.insert(联合.容许新增入向预期组.end(),
                请求.容许新增入向预期组.begin(), 请求.容许新增入向预期组.end());
            for (const auto& 快照 : 请求.预期联合节点组) {
                const auto [位置, 新增] = 联合预期.emplace(快照.结构.节点.编码, &快照);
                if (!新增 && !联合快照相等(*位置->second, 快照))
                    return {状态::预期不符, {}};
                if (新增) {
                    联合.预期联合节点组.push_back(快照);
                    for (const auto& 字段 : 快照.结构.字段组) {
                        const auto [字段位置, 新字段] = 旧字段.emplace(字段.编码, &字段);
                        if (!新字段 && *字段位置->second != 字段)
                            return {状态::预期不符, {}};
                    }
                }
            }
            窄写材料 窄写;
            const auto 窄写状态 = 构造窄写材料(请求, 窄写);
            if (窄写状态 != 状态::已完成) return {窄写状态, {}};
            联合.窄写字段键组.insert(联合.窄写字段键组.end(), 请求.窄写字段键组.begin(), 请求.窄写字段键组.end());
            联合.当前追加字段键组.insert(联合.当前追加字段键组.end(), 请求.当前追加字段键组.begin(), 请求.当前追加字段键组.end());
            联合.窄关系端点组.insert(联合.窄关系端点组.end(), 请求.窄关系端点组.begin(), 请求.窄关系端点组.end());
            for (const auto& [编码, 字段] : 窄写.旧字段) {
                const auto [副本, 新增] = 窄旧字段.emplace(编码, 字段);
                if (!新增 && 副本->second != 字段) return {状态::预期不符, {}};
                const auto [位置, 已加入] = 旧字段.emplace(编码, &副本->second);
                if (!已加入 && *位置->second != 字段) return {状态::预期不符, {}};
            }
            const auto 登记键 = [&](稳定编码 宿主, 稳定编码 键) {
                const auto [位置, 新增] = 字段键写者.emplace(std::make_pair(宿主, 键), i);
                return 新增 || 位置->second == i;
            };
            const auto 登记旧字段 = [&](稳定编码 编码) {
                const auto 位置 = 旧字段.find(编码);
                if (位置 == 旧字段.end()) throw std::logic_error("sealed field snapshot absent");
                return 字段写者.emplace(编码, i).second
                    && 登记键(位置->second->所属节点, 位置->second->字段节点);
            };
            for (const auto 编码 : 请求.删除字段关系组)
                if (!登记旧字段(编码)) return {状态::入口拒绝, {}};
            for (const auto& 替换 : 请求.替换字段组)
                if (!登记旧字段(替换.字段关系)) return {状态::入口拒绝, {}};
            for (const auto& 字段 : 请求.追加字段组)
                if (!登记键(字段.所属节点, 字段.字段节点)) return {状态::入口拒绝, {}};

            for(const auto& item:请求.当前字段赋值组)
                if(!登记键(item.所属节点,item.字段节点))return {状态::入口拒绝,{}};
            for(const auto& item:请求.当前整数递增组)
                if(!登记键(item.所属节点,item.字段节点))return {状态::入口拒绝,{}};
            const auto 节点偏移 = 联合.新节点组.size();
            检查容量(节点偏移, 请求.新节点组.size());
            检查容量(联合.追加字段组.size(), 请求.追加字段组.size());
            检查容量(联合.追加外部关系组.size(), 请求.追加外部关系组.size());
            检查容量(联合.替换字段组.size(), 请求.替换字段组.size());
            检查容量(联合.删除字段关系组.size(), 请求.删除字段关系组.size());
            检查容量(联合.删除节点组.size(), 请求.删除节点组.size());
            检查容量(联合.删除外部关系组.size(), 请求.删除外部关系组.size());
            const auto 重定位 = [&](auto& 引用) {
                if (auto* 局部 = std::get_if<基础组内节点引用>(&引用))
                    局部->索引 += 节点偏移; // 封存已限定本片段范围，前缀加法已检查。
            };
            for (const auto& 节点 : 请求.新节点组) {
                auto 副本 = 节点;
                for (auto& 字段 : 副本.字段组) 重定位(字段.内容);
                if (副本.待解析U64字段)
                    for (auto& 元素 : 副本.待解析U64字段->元素组) 重定位(元素);
                联合.新节点组.push_back(std::move(副本));
            }
            for (const auto& 字段 : 请求.追加字段组) {
                auto 副本 = 字段;
                重定位(副本.内容);
                联合.追加字段组.push_back(std::move(副本));
            }
            const auto 取端点键 = [](const auto& 端点) -> 端点键 {
                if (const auto* 编码 = std::get_if<稳定编码>(&端点)) return {false, 编码->值};
                return {true, std::get<基础组内节点引用>(端点).索引};
            };
            for(const auto& item:请求.当前字段赋值组) {
                auto copy=item;重定位(copy.内容);联合.当前字段赋值组.push_back(std::move(copy));
            }
            联合.当前整数递增组.insert(联合.当前整数递增组.end(),
                请求.当前整数递增组.begin(),请求.当前整数递增组.end());
            for (const auto& 关系 : 请求.追加外部关系组) {
                auto 副本 = 关系;
                重定位(副本.源节点); 重定位(副本.目标节点);
                const 边键 键{取端点键(副本.源节点), 取端点键(副本.目标节点), 副本.类型, 副本.角色或顺序};
                const auto [位置, 新增] = 边写者.emplace(键, i);
                if (!新增 && 位置->second != i) return {状态::入口拒绝, {}};
                联合.追加外部关系组.push_back(std::move(副本));
            }
            联合.替换字段组.insert(联合.替换字段组.end(), 请求.替换字段组.begin(), 请求.替换字段组.end());
            联合.删除字段关系组.insert(联合.删除字段关系组.end(), 请求.删除字段关系组.begin(), 请求.删除字段关系组.end());
            联合.删除节点组.insert(联合.删除节点组.end(), 请求.删除节点组.begin(), 请求.删除节点组.end());
            联合.删除外部关系组.insert(联合.删除外部关系组.end(), 请求.删除外部关系组.begin(), 请求.删除外部关系组.end());
            auto 回执 = std::make_shared<基础片段发布回执::内容>(片段,
                请求.新节点组, 请求.追加字段组.size(), 请求.追加外部关系组.size(),
                请求.当前字段赋值组.size(), 请求.当前整数递增组.size());
            结果.片段回执组.push_back(基础片段发布回执{回执});
            回执内容.push_back(std::move(回执));
        }
        // 不持有外层数据集锁；所有回执和映射已分配，仅此处调用一次原事务。
        if (!只读预期为空(联合.只读预期)) {
            const auto 规范化 = 规范化只读预期(联合.只读预期);
            if (规范化 != 状态::已完成) return {规范化, {}};
        }
        auto 发布 = 原子追加节点组(联合);
        if (发布.状态 != 状态::已完成) return {发布.状态, {}};
        已发布 = 发布.有变化;
        结果.有变化 = 发布.有变化;
        if (发布.新节点组.size() != 联合.新节点组.size()
            || 发布.新节点初始字段关系组.size() != 联合.新节点组.size()
            || 发布.追加字段关系组.size() != 联合.追加字段组.size()
            || 发布.追加外部关系组.size() != 联合.追加外部关系组.size()
            || 发布.当前字段变化组.size()!=联合.当前字段赋值组.size()+联合.当前整数递增组.size())
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"原子追加封存片段组", L"发布结果尺寸与封存请求不一致");
        static_assert(std::is_nothrow_move_assignable_v<基础当前字段变化>);
        std::size_t 节点位置 = 0, 字段位置 = 0, 关系位置 = 0;
        std::size_t 赋值位置=0,递增位置=联合.当前字段赋值组.size();
        for (auto& 回执 : 回执内容) {
            for (std::size_t i = 0; i < 回执->新节点.size(); ++i) {
                auto& 初始字段 = 回执->新节点初始字段[i];
                const auto& 已发布字段 = 发布.新节点初始字段关系组[节点位置];
                if (初始字段.size() != 已发布字段.size())
                    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"原子追加封存片段组", L"新节点初始字段回执尺寸不一致");
                std::copy(已发布字段.begin(), 已发布字段.end(), 初始字段.begin());
                回执->新节点[i] = 发布.新节点组[节点位置++];
            }
            for (auto& 编码 : 回执->追加字段) 编码 = 发布.追加字段关系组[字段位置++];
            for (auto& 编码 : 回执->追加外部关系) 编码 = 发布.追加外部关系组[关系位置++];
            for(std::size_t i=0;i<回执->当前字段变化.size();++i)
                回执->当前字段变化[i]=std::move(发布.当前字段变化组[
                    i<回执->赋值数量 ? 赋值位置++ : 递增位置++]);
        }
        return 结果;
    } catch (const std::bad_alloc&) {
        if (已发布) 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"原子追加封存片段组", L"发布后发生资源异常");
        return {状态::资源失败, {}};
    } catch (const std::length_error&) {
        if (已发布) 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"原子追加封存片段组", L"发布后发生容量异常");
        return {状态::资源失败, {}};
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"原子追加封存片段组", L"组合结构或回执异常", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"原子追加封存片段组", L"未知组合异常");
    }
}

基础节点结构结果 基础数据集::查询完整节点结构(稳定编码 节点) const noexcept {
    using 状态 = 基础结构操作状态;
    try {
        std::shared_lock 锁(互斥_);
        核验可用已加锁();
        const auto 位置 = 节点_.find(节点.值);
        if (位置 == 节点_.end()) return {状态::节点不存在, {}};
        基础节点结构 结构{位置->second, {}};
        读取节点字段已加锁(节点, 结构.字段组);
        return {状态::已完成, std::move(结构)};
    } catch (const std::bad_alloc&) { return {状态::资源失败, {}};
    } catch (const std::length_error&) { return {状态::资源失败, {}};
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"查询完整节点结构", L"字段索引读取异常。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"查询完整节点结构", L"字段索引读取未知异常。");
    }
}

基础引用节点结构结果 基础数据集::查询字段引用节点结构(
    稳定编码 目标节点, 稳定编码 字段节点) const noexcept {
    HY_EGO_TIME_FUNCTION(L"查询字段引用节点结构");
    using 状态 = 基础结构操作状态;
    try {
        std::shared_lock 锁(互斥_);
        核验可用已加锁();
        if (!节点存在(目标节点) || !节点存在(字段节点))
            return {状态::节点不存在, {}, {}};
        基础引用节点结构结果 结果{状态::已完成, {}, {}};
        std::map<std::uint64_t, 基础节点结构> 来源组;
        for (auto 位置 = 目标字段索引_.lower_bound({字段节点.值, 目标节点.值, 0});
            位置 != 目标字段索引_.end() && std::get<0>(*位置) == 字段节点.值
                && std::get<1>(*位置) == 目标节点.值; ++位置) {
            const auto& 字段 = 字段关系_.at(std::get<2>(*位置));
            const auto 来源 = 节点_.find(字段.所属节点.值);
            if (来源 == 节点_.end()) return {状态::内部不一致, {}, {}};
            结果.引用字段组.push_back(字段);
            来源组.try_emplace(来源->first, 基础节点结构{来源->second, {}});
        }
        结果.来源节点组.reserve(来源组.size());
        for (auto& [编码, 来源] : 来源组) {
            读取节点字段已加锁(来源.节点.编码, 来源.字段组);
            结果.来源节点组.push_back(std::move(来源));
        }
        return 结果;
    } catch (const std::bad_alloc&) { return {状态::资源失败, {}, {}};
    } catch (const std::length_error&) { return {状态::资源失败, {}, {}};
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"查询字段引用节点结构", L"反向字段索引读取异常。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"查询字段引用节点结构", L"反向字段索引读取未知异常。");
    }
}

template<class 项>
基础结构操作状态 基础数据集::读取节点组已加锁(
    const std::vector<稳定编码>& 节点组, std::vector<项>& 结果) const {
    using 状态 = 基础结构操作状态;
    if (节点组.empty()) return 状态::入口拒绝;
    std::vector<稳定编码> 排序副本;
    if (!std::is_sorted(节点组.begin(), 节点组.end())) {
        排序副本 = 节点组;
        std::sort(排序副本.begin(), 排序副本.end());
    }
    const auto& 身份 = 排序副本.empty() ? 节点组 : 排序副本;
    if (!有效(身份.front()) || std::adjacent_find(身份.begin(), 身份.end()) != 身份.end())
        return 状态::入口拒绝;
    结果.reserve(身份.size());
    for (const auto 节点 : 身份) {
        const auto 位置 = 节点_.find(节点.值);
        if (位置 == 节点_.end()) {
            if (节点被引用(节点)) return 状态::内部不一致;
            结果.push_back({节点, std::nullopt});
        } else if constexpr (std::is_same_v<项, 基础联合节点读取项>) {
            结果.push_back({节点, 读取联合快照已加锁(节点)});
        } else {
            基础节点结构 结构{位置->second, {}};
            读取节点字段已加锁(节点, 结构.字段组);
            结果.emplace_back(节点, std::move(结构));
        }
    }
    return 状态::已完成;
}

基础结构操作状态 基础数据集::查询节点组自有结构(const std::vector<稳定编码>& 节点组,
    std::vector<std::pair<稳定编码, std::optional<基础节点结构>>>& 结果) const noexcept {
    using 状态 = 基础结构操作状态;
    结果.clear();
    try {
        std::vector<std::pair<稳定编码, std::optional<基础节点结构>>> 本批;
        {
            std::shared_lock 锁(互斥_);
        核验可用已加锁();
            const auto 读取 = 读取节点组已加锁(节点组, 本批);
            if (读取 != 状态::已完成) return 读取;
        }
        结果.swap(本批);
        return 状态::已完成;
    } catch (const std::bad_alloc&) { return 状态::资源失败;
    } catch (const std::length_error&) { return 状态::资源失败;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"查询节点组自有结构",
            L"节点及自有字段读取异常。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"查询节点组自有结构",
            L"节点及自有字段读取未知异常。");
    }
}

基础联合节点查询结果 基础数据集::查询节点组完整结构(
    const std::vector<稳定编码>& 节点组) const noexcept {
    HY_EGO_TIME_FUNCTION(L"查询节点组完整结构");
    using 状态 = 基础结构操作状态;
    try {
        治理分段计时::联合读取 观测;
        std::shared_lock 锁(互斥_);
        观测.获锁();
        核验可用已加锁();
#ifdef HY_EGO_DEBUG_LOG_FUNCTION_TIMING
        本次函数计时.已取锁();
#endif
        基础联合节点查询结果 结果;
        结果.状态 = 读取节点组已加锁(节点组, 结果.节点组);
        if (结果.状态 != 状态::已完成) 结果.节点组.clear();
        return 结果;
    } catch (const std::bad_alloc&) { return {状态::资源失败, {}};
    } catch (const std::length_error&) { return {状态::资源失败, {}};
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"查询节点组完整结构",
            L"联合结构读取异常。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"查询节点组完整结构",
            L"联合结构读取未知异常。");
    }
}

基础字段组合变化结果 基础数据集::原子比较变更字段组(
    const 基础字段组合变化请求& 请求) noexcept {
    using 状态 = 基础字段组合变化状态;
    try {
        std::unique_lock 锁(互斥_);
        核验可用已加锁();
        写入守卫 交付{*this, false};
        if (请求.预期节点组.empty()
            || (请求.删除字段关系组.empty() && 请求.替换字段组.empty()
                && 请求.追加字段组.empty())) return {状态::入口拒绝, {}};

        const auto 内容合法 = [](const 基础字段内容& 内容) noexcept {
            if (内容.valueless_by_exception()) return false;
            if (const auto* 引用 = std::get_if<稳定编码>(&内容)) return 有效(*引用);
            return !std::get<基础值>(内容).材料.valueless_by_exception();
        };
        const auto 引用目标 = [](const 基础字段内容& 内容) noexcept {
            return std::get_if<稳定编码>(&内容);
        };
        std::set<std::uint64_t> 预期节点;
        std::map<std::uint64_t, const 基础字段关系*> 预期字段;
        for (const auto& 快照 : 请求.预期节点组) {
            const auto 节点 = 快照.结构.节点.编码;
            if (!有效(节点) || !预期节点.insert(节点.值).second)
                return {状态::入口拒绝, {}};
            for (const auto& 字段 : 快照.结构.字段组) {
                if (!有效(字段.编码) || !有效(字段.字段节点)
                    || 字段.所属节点 != 节点 || !内容合法(字段.内容)
                    || !预期字段.emplace(字段.编码.值, &字段).second)
                    return {状态::入口拒绝, {}};
            }
        }
        std::set<std::uint64_t> 已触碰字段;
        for (const auto 编码 : 请求.删除字段关系组) {
            if (!有效(编码) || !已触碰字段.insert(编码.值).second)
                return {状态::入口拒绝, {}};
            const auto 位置 = 预期字段.find(编码.值);
            if (位置 == 预期字段.end()) return {状态::入口拒绝, {}};
            if (const auto* 目标 = 引用目标(位置->second->内容);
                目标 && !预期节点.contains(目标->值))
                return {状态::入口拒绝, {}};
        }
        for (const auto& 替换 : 请求.替换字段组) {
            if (!有效(替换.字段关系) || !内容合法(替换.新内容)
                || !已触碰字段.insert(替换.字段关系.值).second)
                return {状态::入口拒绝, {}};
            const auto 位置 = 预期字段.find(替换.字段关系.值);
            if (位置 == 预期字段.end()) return {状态::入口拒绝, {}};
            if (const auto* 目标 = 引用目标(位置->second->内容);
                目标 && !预期节点.contains(目标->值))
                return {状态::入口拒绝, {}};
            if (const auto* 目标 = 引用目标(替换.新内容);
                目标 && !预期节点.contains(目标->值))
                return {状态::入口拒绝, {}};
        }
        for (const auto& 追加 : 请求.追加字段组) {
            if (!有效(追加.所属节点) || !预期节点.contains(追加.所属节点.值)
                || !有效(追加.字段节点) || !内容合法(追加.内容))
                return {状态::入口拒绝, {}};
            if (const auto* 目标 = 引用目标(追加.内容);
                目标 && !预期节点.contains(目标->值))
                return {状态::入口拒绝, {}};
        }
        for (const auto& 快照 : 请求.预期节点组)
            if (!节点存在(快照.结构.节点.编码)) return {状态::节点不存在, {}};
        for (const auto& 快照 : 请求.预期节点组) {
            if (!联合快照相等(
                    读取联合快照已加锁(快照.结构.节点.编码), 快照))
                return {状态::预期不符, {}};
            // 已证明是当前字段，端点失效才属于底座不变量破损。
            for (const auto& 字段 : 快照.结构.字段组) {
                if (!节点存在(字段.字段节点))
                    throw std::logic_error("current field key node missing");
                if (const auto* 目标 = 引用目标(字段.内容);
                    目标 && !节点存在(*目标))
                    throw std::logic_error("current field target node missing");
            }
        }
        for (const auto& 追加 : 请求.追加字段组)
            if (!节点存在(追加.字段节点)) return {状态::引用不存在, {}};
        for (const auto 编码 : 已触碰字段) {
            const auto 位置 = 字段关系_.find(编码);
            if (位置 == 字段关系_.end()
                || 位置->second != *预期字段.at(编码))
                throw std::logic_error("current touched field disagrees with complete snapshot");
#if HY_EGO_CORE_INDEX_AUDIT
            核验字段索引已加锁(位置->second);
#endif
        }

        const auto 起始编码 = 下一个编码_;
        auto 候选字段 = 字段关系_;
        auto 候选所属索引 = 所属字段索引_;
        auto 候选目标索引 = 目标字段索引_;
        auto 候选入向索引 = 入向字段索引_;
        auto 候选字段键索引 = 字段节点索引_;
        基础字段组合变化结果 结果{状态::已完成, {}};
        结果.追加字段关系组.reserve(请求.追加字段组.size());
        const auto 移除候选字段 = [&](稳定编码 编码) {
            const auto 位置 = 候选字段.find(编码.值);
            if (位置 == 候选字段.end())
                throw std::logic_error("candidate field to remove missing");
            const auto& 字段 = 位置->second;
            删字段索引(字段,候选所属索引,候选目标索引,候选入向索引,候选字段键索引);
            候选字段.erase(位置);
        };
        for (const auto 编码 : 请求.删除字段关系组) 移除候选字段(编码);
        for (const auto& 替换 : 请求.替换字段组) {
            const auto 位置 = 候选字段.find(替换.字段关系.值);
            if (位置 == 候选字段.end())
                throw std::logic_error("candidate field to replace missing");
            const auto& 字段 = 位置->second;
            删字段索引(字段,候选所属索引,候选目标索引,候选入向索引,候选字段键索引);
            位置->second.内容 = 替换.新内容;
            加字段索引(位置->second,候选所属索引,候选目标索引,候选入向索引,候选字段键索引);
        }
        for (const auto& 追加 : 请求.追加字段组) {
            const auto 编码 = 分配编码();
            if (!有效(编码)) return {状态::编码耗尽, {}};
            if (节点_.contains(编码.值) || 外部关系_.contains(编码.值)
                || 候选字段.contains(编码.值))
                throw std::logic_error("allocated field identity collision");
            const auto [位置, 已插入] = 候选字段.emplace(编码.值,
                基础字段关系{编码, 追加.所属节点, 追加.字段节点, 追加.内容});
            if (!已插入) throw std::logic_error("candidate field identity collision");
            加字段索引(位置->second,候选所属索引,候选目标索引,候选入向索引,候选字段键索引);
            结果.追加字段关系组.push_back(编码);
        }

        static_assert(std::is_nothrow_swappable_v<decltype(字段关系_)>);
        static_assert(std::is_nothrow_swappable_v<decltype(所属字段索引_)>);
        static_assert(std::is_nothrow_swappable_v<decltype(目标字段索引_)>);
        static_assert(std::is_nothrow_move_constructible_v<基础字段组合变化结果>);
        if (持久_) {
            结构写集 写集;
            写集.收集新号(候选字段,起始编码);
            for (auto 码 : 请求.删除字段关系组) 写集.删除(字段关系_.at(码.值));
            for (const auto& 项 : 请求.替换字段组)
                写集.替换(字段关系_.at(项.字段关系.值),候选字段.at(项.字段关系.值));
            提交写集已加锁(写集,下一个编码_);
        }
        字段关系_.swap(候选字段);
        所属字段索引_.swap(候选所属索引);
        目标字段索引_.swap(候选目标索引);
        入向字段索引_.swap(候选入向索引);
        字段节点索引_.swap(候选字段键索引);
        return 结果;
    } catch (const 恢复期间拒绝写入&) { return {状态::入口拒绝, {}};
    } catch (const 持久写入资源失败&) { return {状态::资源失败, {}};
    } catch (const std::bad_alloc&) { return {状态::资源失败, {}};
    } catch (const std::length_error&) { return {状态::资源失败, {}};
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"原子比较变更字段组",
            L"完整预期字段组合变化发生工程异常，未形成业务否定。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"原子比较变更字段组",
            L"完整预期字段组合变化发生未知工程异常，未形成业务否定。");
    }
}

基础互引节点建立结果 基础数据集::原子建立互引节点(
    const 基础互引节点建立请求& 请求) noexcept {
    using 状态 = 基础互引节点操作状态;
    try {
        std::unique_lock 锁(互斥_);
        核验可用已加锁();
        写入守卫 交付{*this, false};
        if (!请求.新节点.上级节点 || !有效(*请求.新节点.上级节点)
            || !有效(请求.反向引用所属节点)
            || !有效(请求.反向引用字段节点)) return {状态::入口拒绝, {}, {}, {}};
        std::set<std::uint64_t> 必需{
            请求.新节点.上级节点->值, 请求.反向引用所属节点.值,
            请求.反向引用字段节点.值};
        for (const auto& 字段 : 请求.新节点.字段组) {
            if (!有效(字段.字段节点) || 字段.内容.valueless_by_exception())
                return {状态::入口拒绝, {}, {}, {}};
            必需.insert(字段.字段节点.值);
            if (const auto* 引用 = std::get_if<稳定编码>(&字段.内容)) {
                if (!有效(*引用)) return {状态::入口拒绝, {}, {}, {}};
                必需.insert(引用->值);
            } else if (std::get<基础值>(字段.内容).材料.valueless_by_exception())
                return {状态::入口拒绝, {}, {}, {}};
        }
        const auto 预期状态 = 复核联合预期已加锁(请求.预期节点组, 必需);
        if (预期状态 != 状态::已完成) return {预期状态, {}, {}, {}};
        const auto 起始编码 = 下一个编码_;
        auto 候选节点 = 节点_;
        auto 候选字段 = 字段关系_;
        auto 候选关系 = 外部关系_;
        auto 候选源关系索引 = 源关系索引_;
        auto 候选目标关系索引 = 目标关系索引_;
        auto 候选所属索引 = 所属字段索引_;
        auto 候选目标索引 = 目标字段索引_;
        auto 候选入向索引 = 入向字段索引_;
        auto 候选字段键索引 = 字段节点索引_;
        const auto 编码已占用 = [&](稳定编码 编码) {
            return 候选节点.contains(编码.值) || 候选字段.contains(编码.值)
                || 候选关系.contains(编码.值);
        };
        const auto 节点 = 分配编码();
        if (!有效(节点)) return {状态::资源失败, {}, {}, {}};
        if (编码已占用(节点)) return {状态::内部不一致, {}, {}, {}};
        候选节点.emplace(节点.值, 基础节点{节点});
        const auto 加字段 = [&](稳定编码 所属, 稳定编码 键, 基础字段内容 内容)
            -> std::optional<稳定编码> {
            const auto 编码 = 分配编码();
            if (!有效(编码)) return std::nullopt;
            if (编码已占用(编码)) throw std::logic_error("mutual field identity collision");
            候选字段.emplace(编码.值, 基础字段关系{编码, 所属, 键, std::move(内容)});
            const auto& 字段 = 候选字段.at(编码.值);
            加字段索引(字段,候选所属索引,候选目标索引,候选入向索引,候选字段键索引);
            return 编码;
        };
        for (const auto& 字段 : 请求.新节点.字段组)
            if (!加字段(节点, 字段.字段节点, 字段.内容))
                return {状态::资源失败, {}, {}, {}};
        const auto 反向 = 加字段(请求.反向引用所属节点,
            请求.反向引用字段节点, 节点);
        if (!反向) return {状态::资源失败, {}, {}, {}};
        const auto 关系 = 分配编码();
        if (!有效(关系)) return {状态::资源失败, {}, {}, {}};
        if (编码已占用(关系)) return {状态::内部不一致, {}, {}, {}};
        const 基础外部关系 边{关系,*请求.新节点.上级节点,节点,基础外部关系类型::父子,0};
        候选关系.emplace(关系.值,边);
        加关系索引(边,候选源关系索引,候选目标关系索引);
        基础互引节点建立结果 结果{状态::已完成, 节点, *反向, 关系};
        if (持久_) {
            结构写集 写集;
            写集.收集新号(候选节点,起始编码);
            写集.收集新号(候选关系,起始编码);
            写集.收集新号(候选字段,起始编码);
            提交写集已加锁(写集,下一个编码_);
        }
        节点_.swap(候选节点);
        字段关系_.swap(候选字段);
        外部关系_.swap(候选关系);
        源关系索引_.swap(候选源关系索引);
        目标关系索引_.swap(候选目标关系索引);
        所属字段索引_.swap(候选所属索引);
        目标字段索引_.swap(候选目标索引);
        入向字段索引_.swap(候选入向索引);
        字段节点索引_.swap(候选字段键索引);
        return 结果;
    } catch (const 恢复期间拒绝写入&) { return {状态::入口拒绝, {}, {}, {}};
    } catch (const 持久写入资源失败&) { return {状态::资源失败, {}, {}, {}};
    } catch (const std::bad_alloc&) { return {状态::资源失败, {}, {}, {}};
    } catch (const std::length_error&) { return {状态::资源失败, {}, {}, {}};
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"原子建立互引节点",
            L"联合建立候选与索引异常。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"原子建立互引节点",
            L"联合建立未知异常。");
    }
}

基础互引节点操作状态 基础数据集::原子删除互引节点(
    const 基础互引节点删除请求& 请求) noexcept {
    using 状态 = 基础互引节点操作状态;
    try {
        std::unique_lock 锁(互斥_);
        核验可用已加锁();
        写入守卫 交付{*this, false};
        if (!有效(请求.节点) || !有效(请求.上级节点)
            || !有效(请求.反向字段关系)) return 状态::入口拒绝;
        if (请求.节点 == 请求.上级节点) return 状态::入口拒绝;
        if (!节点存在(请求.节点)) return 状态::节点不存在;
        const auto 反向位置 = 字段关系_.find(请求.反向字段关系.值);
        if (反向位置 == 字段关系_.end()) return 状态::引用不存在;
        const auto& 反向 = 反向位置->second;
        const auto* 目标 = std::get_if<稳定编码>(&反向.内容);
        if (!目标 || *目标 != 请求.节点 || 反向.所属节点 == 请求.节点)
            return 状态::入口拒绝;
#if HY_EGO_CORE_INDEX_AUDIT
        核验字段索引已加锁(反向);
#endif
        std::set<std::uint64_t> 必需{
            请求.节点.值, 请求.上级节点.值,
            反向.所属节点.值, 反向.字段节点.值};
        std::vector<std::uint64_t> 待删字段;
        std::set<std::uint64_t> 相关字段,相关关系;
        收集三元节点索引(所属字段索引_,请求.节点.值,相关字段);
        收集二元节点索引(字段节点索引_,请求.节点.值,相关字段);
        收集二元节点索引(入向字段索引_,请求.节点.值,相关字段);
        收集三元节点索引(源关系索引_,请求.节点.值,相关关系);
        收集三元节点索引(目标关系索引_,请求.节点.值,相关关系);
        for (const auto 编码 : 相关字段) {
            const auto& 字段=字段关系_.at(编码);
            if (字段.字段节点 == 请求.节点) return 状态::引用仍存在;
            if (字段.所属节点 == 请求.节点) {
#if HY_EGO_CORE_INDEX_AUDIT
                核验字段索引已加锁(字段);
#endif
                if (const auto* 引用 = std::get_if<稳定编码>(&字段.内容);
                    引用 && *引用 == 请求.节点)
                    return 状态::引用仍存在;
                待删字段.push_back(编码);
                必需.insert(字段.字段节点.值);
                if (const auto* 引用 = std::get_if<稳定编码>(&字段.内容))
                    必需.insert(引用->值);
                continue;
            }
            if (编码 == 请求.反向字段关系.值) continue;
            if (const auto* 引用 = std::get_if<稳定编码>(&字段.内容);
                引用 && *引用 == 请求.节点) return 状态::引用仍存在;
        }
        std::optional<std::uint64_t> 父边;
        for (const auto 编码 : 相关关系) {
            const auto& 关系=外部关系_.at(编码);
            if (关系.目标节点 == 请求.节点
                && 关系.源节点 == 请求.上级节点
                && 关系.类型 == 基础外部关系类型::父子
                && 关系.角色或顺序 == 0) {
                if (父边) return 状态::内部不一致;
                父边 = 编码;
            } else if (关系.源节点 == 请求.节点 || 关系.目标节点 == 请求.节点) {
                return 状态::引用仍存在;
            }
        }
        if (!父边) return 状态::引用不存在;
        const auto 预期状态 = 复核联合预期已加锁(请求.预期节点组, 必需);
        if (预期状态 != 状态::已完成) return 预期状态;
        auto 候选节点 = 节点_;
        auto 候选字段 = 字段关系_;
        auto 候选关系 = 外部关系_;
        auto 候选源关系索引 = 源关系索引_;
        auto 候选目标关系索引 = 目标关系索引_;
        auto 候选所属索引 = 所属字段索引_;
        auto 候选目标索引 = 目标字段索引_;
        auto 候选入向索引 = 入向字段索引_;
        auto 候选字段键索引 = 字段节点索引_;
        const auto 删字段 = [&](const 基础字段关系& 字段) {
            删字段索引(字段,候选所属索引,候选目标索引,候选入向索引,候选字段键索引);
            if (候选字段.erase(字段.编码.值) != 1)
                throw std::logic_error("union delete field missing");
        };
        for (const auto 编码 : 待删字段) 删字段(字段关系_.at(编码));
        删字段(反向);
        删关系索引(外部关系_.at(*父边),候选源关系索引,候选目标关系索引);
        if (候选关系.erase(*父边) != 1
            || 候选节点.erase(请求.节点.值) != 1)
            throw std::logic_error("union delete node or edge missing");
        if (持久_) {
            结构写集 写集;
            for (auto 码 : 待删字段) 写集.删除(字段关系_.at(码));
            写集.删除(反向);
            写集.删除(外部关系_.at(*父边));
            写集.删除(节点_.at(请求.节点.值));
            提交写集已加锁(写集,下一个编码_);
        }
        节点_.swap(候选节点);
        字段关系_.swap(候选字段);
        外部关系_.swap(候选关系);
        源关系索引_.swap(候选源关系索引);
        目标关系索引_.swap(候选目标关系索引);
        所属字段索引_.swap(候选所属索引);
        目标字段索引_.swap(候选目标索引);
        入向字段索引_.swap(候选入向索引);
        字段节点索引_.swap(候选字段键索引);
        return 状态::已完成;
    } catch (const 恢复期间拒绝写入&) { return 状态::入口拒绝;
    } catch (const 持久写入资源失败&) { return 状态::资源失败;
    } catch (const std::bad_alloc&) { return 状态::资源失败;
    } catch (const std::length_error&) { return 状态::资源失败;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"原子删除互引节点",
            L"联合删除候选与索引异常。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"原子删除互引节点",
            L"联合删除未知异常。");
    }
}

稳定编码 基础数据集::添加关系(稳定编码 源节点, 稳定编码 目标节点,
    基础外部关系类型 类型, std::int64_t 角色或顺序) noexcept {
    try {
        std::unique_lock 锁(互斥_);
        核验可用已加锁();
        写入守卫 交付{*this, true};
        if (!节点存在(源节点) || !节点存在(目标节点) || !有效(类型)) return {};
        const auto 编码 = 分配编码();
        if (!有效(编码)) return {};
        if (持久_) {
            基础数据集 新增;
            新增.插入关系已加锁(基础外部关系{编码,源节点,目标节点,类型,角色或顺序});
            发布新增已加锁(新增);
            return 编码;
        }
        插入关系已加锁(基础外部关系{编码,源节点,目标节点,类型,角色或顺序});
        return 编码;
    } catch (...) {
        return {};
    }
}

bool 基础数据集::修改关系(稳定编码 关系, 稳定编码 源节点,
    稳定编码 目标节点, 基础外部关系类型 类型,
    std::int64_t 角色或顺序) noexcept {
    const auto 回执 = 修改关系受检(关系, 源节点, 目标节点, 类型, 角色或顺序);
    if (回执 == 基础结构操作状态::资源失败 || 回执 == 基础结构操作状态::内部不一致) {
        std::shared_lock 锁(互斥_);
        if (持久_ || 禁止访问_)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"修改关系", L"持久关系写入失败，不能作为普通拒绝返回。");
    }
    return 回执 == 基础结构操作状态::已完成;
}

基础结构操作状态 基础数据集::修改关系受检(稳定编码 关系, 稳定编码 源节点,
    稳定编码 目标节点, 基础外部关系类型 类型, std::int64_t 角色或顺序) noexcept {
    using 状态 = 基础结构操作状态;
    try {
        std::unique_lock 锁(互斥_);
        核验可用已加锁();
        写入守卫 交付{*this, false};
        if (!有效(关系) || !有效(源节点) || !有效(目标节点) || !有效(类型))
            return 状态::入口拒绝;
        if (!节点存在(源节点) || !节点存在(目标节点)) return 状态::节点不存在;
        const auto 位置 = 外部关系_.find(关系.值);
        if (位置 == 外部关系_.end()) return 状态::引用不存在;
        const auto 旧 = 位置->second;
        if (旧.编码 != 关系 || !有效(旧.类型) || !节点存在(旧.源节点) || !节点存在(旧.目标节点))
            return 状态::内部不一致;
        const 字段索引键 旧源{旧.源节点.值, static_cast<std::uint64_t>(旧.类型), 关系.值};
        const 字段索引键 旧目标{旧.目标节点.值, static_cast<std::uint64_t>(旧.类型), 关系.值};
        if (!源关系索引_.contains(旧源) || !目标关系索引_.contains(旧目标)) return 状态::内部不一致;

        const 字段索引键 新源{源节点.值, static_cast<std::uint64_t>(类型), 关系.值};
        const 字段索引键 新目标{目标节点.值, static_cast<std::uint64_t>(类型), 关系.值};
        const bool 修改源索引 = 新源 != 旧源;
        const bool 修改目标索引 = 新目标 != 旧目标;
        decltype(源关系索引_) 新源组, 新目标组;
        if (修改源索引) {
            if (源关系索引_.contains(新源)) return 状态::内部不一致;
            新源组.insert(新源);
        }
        if (修改目标索引) {
            if (目标关系索引_.contains(新目标)) return 状态::内部不一致;
            新目标组.insert(新目标);
        }
        if (持久_) {
            结构写集 写集;
            写集.替换(旧,基础外部关系{关系,源节点,目标节点,类型,角色或顺序});
            提交写集已加锁(写集,下一个编码_);
        }
        源关系索引_.merge(新源组);
        目标关系索引_.merge(新目标组);
        static_assert(std::is_nothrow_copy_assignable_v<基础外部关系>);
        位置->second = {关系, 源节点, 目标节点, 类型, 角色或顺序};
        if (修改源索引) 源关系索引_.erase(旧源);
        if (修改目标索引) 目标关系索引_.erase(旧目标);
        return 状态::已完成;
    } catch (const 恢复期间拒绝写入&) { return 状态::入口拒绝;
    } catch (const 持久写入资源失败&) { return 状态::资源失败;
    } catch (const std::bad_alloc&) {
        return 状态::资源失败;
    } catch (const std::length_error&) {
        return 状态::资源失败;
    } catch (...) {
        return 状态::内部不一致;
    }
}

bool 基础数据集::删除关系(稳定编码 关系) noexcept {
    try {
        std::unique_lock 锁(互斥_);
        核验可用已加锁();
        写入守卫 交付{*this, true};
        if(!有效(关系))return false;
        const auto it=外部关系_.find(关系.值);
        if(it==外部关系_.end())return false;
        if (持久_) {
            结构写集 写集;
            写集.删除(it->second);
            提交写集已加锁(写集,下一个编码_);
        }
        删除关系已加锁(it->second);
        return true;
    } catch (...) {
        return false;
    }
}

std::optional<基础外部关系> 基础数据集::查询关系(稳定编码 关系) const noexcept {
    try {
        std::shared_lock 锁(互斥_);
        核验可用已加锁();
        const auto 位置 = 外部关系_.find(关系.值);
        return 位置 == 外部关系_.end()
            ? std::nullopt : std::optional<基础外部关系>{位置->second};
    } catch (...) {
        return std::nullopt;
    }
}

std::vector<基础外部关系> 基础数据集::查询源关系(
    稳定编码 源节点, 基础外部关系类型 类型) const {
    std::shared_lock 锁(互斥_);
        核验可用已加锁();
    std::vector<基础外部关系> 结果;
    if (!节点存在(源节点) || !有效(类型)) return 结果;
    读取节点关系已加锁(源节点,true,类型,结果);
    return 结果;
}

std::vector<基础外部关系> 基础数据集::查询目标关系(
    稳定编码 目标节点, 基础外部关系类型 类型) const {
    std::shared_lock 锁(互斥_);
        核验可用已加锁();
    std::vector<基础外部关系> 结果;
    if (!节点存在(目标节点) || !有效(类型)) return 结果;
    读取节点关系已加锁(目标节点,false,类型,结果);
    return 结果;
}

稳定编码 基础数据集::添加字段值(
    稳定编码 节点, 稳定编码 字段节点, 基础值 值) noexcept {
    try {
        std::unique_lock 锁(互斥_);
        核验可用已加锁();
        写入守卫 交付{*this, true};
        if (!节点存在(节点) || !节点存在(字段节点)) return {};
        const auto 编码 = 分配编码();
        if (!有效(编码)) return {};
        if (持久_) {
            基础数据集 新增;
            新增.插入字段已加锁(基础字段关系{编码, 节点, 字段节点, std::move(值)});
            发布新增已加锁(新增);
            return 编码;
        }
        插入字段已加锁(基础字段关系{编码, 节点, 字段节点, std::move(值)});
        return 编码;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"添加字段值", L"字段及索引插入异常，已撤销本次插项。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"添加字段值", L"字段及索引插入未知异常。");
    }
}

稳定编码 基础数据集::添加字段节点(
    稳定编码 节点, 稳定编码 字段节点, 稳定编码 目标节点) noexcept {
    try {
        std::unique_lock 锁(互斥_);
        核验可用已加锁();
        写入守卫 交付{*this, true};
        if (!节点存在(节点) || !节点存在(字段节点) || !节点存在(目标节点)) return {};
        const auto 编码 = 分配编码();
        if (!有效(编码)) return {};
        if (持久_) {
            基础数据集 新增;
            新增.插入字段已加锁(基础字段关系{编码, 节点, 字段节点, 目标节点});
            发布新增已加锁(新增);
            return 编码;
        }
        插入字段已加锁(基础字段关系{编码, 节点, 字段节点, 目标节点});
        return 编码;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"添加字段节点", L"引用字段及索引插入异常，已撤销本次插项。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"添加字段节点", L"引用字段及索引插入未知异常。");
    }
}

bool 基础数据集::修改字段值(稳定编码 字段关系, 基础值 值) noexcept {
    try {
        std::unique_lock 锁(互斥_);
        核验可用已加锁();
        写入守卫 交付{*this, true};
        const auto 位置 = 字段关系_.find(字段关系.值);
        if (位置 == 字段关系_.end()) return false;
#if HY_EGO_CORE_INDEX_AUDIT
        核验字段索引已加锁(位置->second);
#endif
        static_assert(std::is_nothrow_swappable_v<基础字段内容>);
        基础字段内容 候选{std::move(值)};
        if (持久_) {
            结构写集 写集;
            const auto& 原 = 位置->second;
            写集.替换(原,基础字段关系{字段关系,原.所属节点,原.字段节点,候选});
            提交写集已加锁(写集,下一个编码_);
        }
        位置->second.内容.swap(候选);
        if (const auto* 旧引用 = std::get_if<稳定编码>(&候选)) {
            目标字段索引_.erase({位置->second.字段节点.值,旧引用->值,字段关系.值});
            入向字段索引_.erase({旧引用->值,字段关系.值});
        }
        return true;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"修改字段值", L"字段内容及索引更新异常。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"修改字段值", L"字段内容及索引更新未知异常。");
    }
}

bool 基础数据集::修改字段节点(
    稳定编码 字段关系, 稳定编码 目标节点) noexcept {
    try {
        std::unique_lock 锁(互斥_);
        核验可用已加锁();
        写入守卫 交付{*this, true};
        if (!节点存在(目标节点)) return false;
        const auto 位置 = 字段关系_.find(字段关系.值);
        if (位置 == 字段关系_.end()) return false;
#if HY_EGO_CORE_INDEX_AUDIT
        核验字段索引已加锁(位置->second);
#endif
        const auto& 字段 = 位置->second;
        const auto* 旧引用 = std::get_if<稳定编码>(&字段.内容);
        if (旧引用 && *旧引用 == 目标节点) return true;
        const std::optional<字段索引键> 旧键 = 旧引用
            ? std::optional<字段索引键>{{字段.字段节点.值, 旧引用->值, 字段关系.值}} : std::nullopt;
        基础字段内容 候选{目标节点};
        if (目标字段索引_.contains({字段.字段节点.值,目标节点.值,字段关系.值})
            || 入向字段索引_.contains({目标节点.值,字段关系.值}))
            throw std::logic_error("modified field index collision");
        decltype(目标字段索引_) 新目标;
        decltype(入向字段索引_) 新入向;
        新目标.emplace(字段.字段节点.值,目标节点.值,字段关系.值);
        新入向.emplace(目标节点.值,字段关系.值);
        if (持久_) {
            结构写集 写集;
            写集.替换(字段,基础字段关系{字段关系,字段.所属节点,字段.字段节点,目标节点});
            提交写集已加锁(写集,下一个编码_);
        }
        目标字段索引_.merge(新目标);
        入向字段索引_.merge(新入向);
        static_assert(std::is_nothrow_swappable_v<基础字段内容>);
        位置->second.内容.swap(候选);
        if (旧键) {
            目标字段索引_.erase(*旧键);
            入向字段索引_.erase({std::get<1>(*旧键),字段关系.值});
        }
        return true;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"修改字段节点", L"引用目标及索引更新异常。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"修改字段节点", L"引用目标及索引更新未知异常。");
    }
}

bool 基础数据集::删除字段(稳定编码 字段关系) noexcept {
    try {
        std::unique_lock 锁(互斥_);
        核验可用已加锁();
        写入守卫 交付{*this, true};
        if (!有效(字段关系)) return false;
        const auto 位置 = 字段关系_.find(字段关系.值);
        if (位置 == 字段关系_.end()) return false;
#if HY_EGO_CORE_INDEX_AUDIT
        核验字段索引已加锁(位置->second);
#endif
        if (持久_) {
            结构写集 写集;
            写集.删除(位置->second);
            提交写集已加锁(写集,下一个编码_);
        }
        删除字段已加锁(位置->second);
        return true;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"删除字段", L"字段及索引删除异常。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"删除字段", L"字段及索引删除未知异常。");
    }
}

std::optional<基础字段关系> 基础数据集::查询字段关系(
    稳定编码 字段关系) const noexcept {
    try {
        std::shared_lock 锁(互斥_);
        核验可用已加锁();
        const auto 位置 = 字段关系_.find(字段关系.值);
        return 位置 == 字段关系_.end()
            ? std::nullopt : std::optional<基础字段关系>{位置->second};
    } catch (...) {
        return std::nullopt;
    }
}

std::vector<基础字段关系> 基础数据集::查询字段(
    稳定编码 节点, 稳定编码 字段节点) const {
    std::shared_lock 锁(互斥_);
        核验可用已加锁();
    std::vector<基础字段关系> 结果;
    for (auto 位置 = 所属字段索引_.lower_bound({节点.值, 字段节点.值, 0});
        位置 != 所属字段索引_.end() && std::get<0>(*位置) == 节点.值
            && std::get<1>(*位置) == 字段节点.值; ++位置) {
        // 无匹配关系时结果必为空；命中后仍在同一共享锁内核验端点并读取正式字段。
        if (结果.empty() && (!节点存在(节点) || !节点存在(字段节点))) return 结果;
        结果.push_back(字段关系_.at(std::get<2>(*位置)));
    }
    return 结果;
}

std::vector<基础字段关系> 基础数据集::查询目标字段(
    稳定编码 目标节点, 稳定编码 字段节点) const {
    std::shared_lock 锁(互斥_);
        核验可用已加锁();
    std::vector<基础字段关系> 结果;
    for (auto 位置 = 目标字段索引_.lower_bound({字段节点.值, 目标节点.值, 0});
        位置 != 目标字段索引_.end() && std::get<0>(*位置) == 字段节点.值
            && std::get<1>(*位置) == 目标节点.值; ++位置) {
        if (结果.empty() && (!节点存在(目标节点) || !节点存在(字段节点))) return 结果;
        结果.push_back(字段关系_.at(std::get<2>(*位置)));
    }
    return 结果;
}

} // namespace 海中鱼巣
