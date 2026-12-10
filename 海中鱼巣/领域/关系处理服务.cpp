
#include "关系处理服务.h"
#include "关系概念类.h"
#include "新_存在类.h"
#include "新_特征类.h"

#include <algorithm>
#include <map>
#include <new>
#include <stdexcept>

namespace 海中鱼巣 {
namespace {
using RS = 统一关系状态;
using BS = 基础结构操作状态;
using 行 = std::vector<统一关系绑定>;

[[noreturn]] void 读失败(BS s) {
    switch (s) {
    case BS::资源失败: throw RS::资源失败;
    case BS::节点不存在: throw RS::身份不存在;
    case BS::入口拒绝: throw RS::类型不适用;
    default: throw RS::结构不一致;
    }
}

using 参数 = 统一关系参数值;
using 类型 = 统一关系信息类型;
using 选择器 = 统一关系选择器;
using FS = 特征概念规则状态;

[[noreturn]] void 特征读失败(FS 状态, bool 是持有引用 = false) {
    switch (状态) {
    case FS::资源失败: throw RS::资源失败;
    case FS::读取接口未装配: throw RS::依赖未就绪;
    case FS::材料类型不相容: throw 是持有引用 ? RS::结构不一致 : RS::类型不适用;
    case FS::规则不支持: throw RS::未支持;
    case FS::值不存在: throw 是持有引用 ? RS::结构不一致 : RS::身份不存在;
    case FS::前提已变化: throw RS::前提已变化;
    default: throw RS::结构不一致;
    }
}

[[noreturn]] void 持有读失败(新存在顶层特征定位状态 状态) {
    using ES = 新存在顶层特征定位状态;
    switch (状态) {
    case ES::输入不适用: throw RS::类型不适用;
    case ES::存在不存在: throw RS::身份不存在;
    case ES::依赖未就绪: throw RS::依赖未就绪;
    case ES::前提已变化: throw RS::前提已变化;
    case ES::资源失败: throw RS::资源失败;
    case ES::范围未完成: throw RS::范围未完成;
    case ES::形状未支持: throw RS::未支持;
    default: throw RS::结构不一致;
    }
}

class 关系求值 final {
public:
    关系求值(const 新_存在类& 存在,
        const 新_特征类& 特征, const std::vector<统一关系定义项>& 闭包)
        : 存在_(存在), 特征_(特征), 闭包_(闭包) {}

    const 统一关系定义项& 定义(稳定编码 R) const {
        const auto i = std::find_if(闭包_.begin(), 闭包_.end(), [&](const auto& d) {return d.身份 == R;});
        if (i == 闭包_.end()) throw RS::定义未登记;
        return *i;
    }

    void 核存在资格(稳定编码 端点) {
        if (!有效(端点)) throw RS::输入不合法;
        if (身份_.contains(端点)) return;
        auto r = 存在_.读取存在身份保护(端点);
        if (r.前提已变化) throw RS::前提已变化;
        if (r.状态 != BS::已完成) 读失败(r.状态);
        if (!r.信息 || r.预期节点组.empty()) throw RS::范围未完成;
        身份_.emplace(端点, true);
        并入(std::move(r.预期节点组));
    }

    void 核资格(类型 类别, const 参数& 值, bool 是持有引用 = false) {
        switch (类别) {
        case 类型::存在:
            if (const auto* E = std::get_if<稳定编码>(&值)) return 核存在资格(*E);
            break;
        case 类型::特征实例:
            if (const auto* F = std::get_if<统一关系特征实例>(&值)) {
                if (!有效(F->身份)) throw RS::输入不合法;
                if (特征身份_.contains(F->身份)) return;
                auto r = 特征_.读取关系特征保护(F->身份, 关系特征读取范围::身份);
                if (r.状态 != FS::已完成) 特征读失败(r.状态, 是持有引用);
                if (!r.信息 || r.保护.empty()) throw RS::范围未完成;
                并入(std::move(r.保护));
                特征身份_.insert(F->身份);
                return;
            }
            break;
        case 类型::正式特征类型:
            if (const auto* FT = std::get_if<统一关系正式特征类型>(&值)) {
                if (!有效(FT->身份)) throw RS::输入不合法;
                auto r = 特征_.读取正式特征类型保护(FT->身份);
                if (r.状态 != FS::已完成) 特征读失败(r.状态);
                if (!r.信息 || r.保护.empty()) throw RS::范围未完成;
                return 并入(std::move(r.保护));
            }
            break;
        case 类型::语言问题:
        case 类型::消息:
            throw RS::未支持;
        case 类型::带单位I64:
            if (const auto* V = std::get_if<统一关系带单位I64>(&值)) {
                if (!有效(V->单位)) throw RS::输入不合法;
                return;
            }
            break;
        }
        throw RS::类型不适用;
    }

    void 并入(std::vector<基础联合节点快照> 快照) {
        for (auto& s : 快照) {
            const auto id = s.结构.节点.编码;
            const auto [it, 新] = 快照_.try_emplace(id, std::move(s));
            if (!新) {
                const auto& p = it->second;
                if (p.结构.节点 != s.结构.节点 || p.结构.字段组 != s.结构.字段组
                    || p.入向字段组 != s.入向字段组 || p.入向外部关系组 != s.入向外部关系组
                    || p.出向外部关系组 != s.出向外部关系组) throw RS::前提已变化;
            }
        }
    }

    std::vector<基础联合节点快照> 读据() {
        std::vector<基础联合节点快照> r;
        r.reserve(快照_.size());
        for (auto& [_, s] : 快照_) r.push_back(std::move(s));
        return r;
    }

    std::vector<行> 枚举(const 统一关系定义项& d, const 参数& 整体,
        const std::optional<参数>& 目标 = {}) {
        if (const auto* b = std::get_if<统一关系基础体>(&d.定义.体)) {
            std::vector<行> 结果;
            for (auto& 值 : 基础候选(b->选择器, 整体, 目标))
                结果.push_back({{d.输入位, 整体}, {d.输出位, std::move(值)}});
            return 结果;
        }
        const auto& 子项 = std::get<std::vector<统一关系子项>>(d.定义.体);
        std::vector<行> 当前{{{d.输入位, 整体}}};
        for (const auto idx : d.执行次序) {
            const auto& 子 = 子项.at(idx);
            const auto& 子定义 = 定义(子.子关系);
            const auto 源位 = 本位(子, 子定义.输入位);
            const auto 目标位 = 本位(子, 子定义.输出位);
            std::vector<行> 下一批;
            for (const auto& h : 当前) {
                const auto 值 = 取值(h, 源位);
                for (const auto& 子行 : 枚举(子定义, 值)) {
                    auto 新行 = h;
                    新行.push_back({目标位, 取值(子行, 子定义.输出位)});
                    下一批.push_back(std::move(新行));
                }
            }
            当前 = std::move(下一批);
        }
        return 当前;
    }

    static const 参数& 取值(const 行& r, std::int64_t p) {
        const auto it = std::find_if(r.begin(), r.end(), [&](const auto& x) {return x.逻辑位置 == p;});
        if (it == r.end()) throw RS::结构不一致;
        return it->值;
    }

private:
    static std::int64_t 本位(const 统一关系子项& 项, std::int64_t 位) {
        const auto it = std::find_if(项.映射.begin(), 项.映射.end(), [&](const auto& m) {return m.子位 == 位;});
        if (it == 项.映射.end()) throw RS::结构不一致;
        return it->本位;
    }

    std::vector<参数> 基础候选(选择器 契约, const 参数& 输入, const std::optional<参数>& 目标) {
        if (契约 == 选择器::语言问题实际答复消息) throw RS::未支持;
        if (契约 == 选择器::存在直接组成) return 组成候选(std::get<稳定编码>(输入));
        if (契约 == 选择器::顶层特征持有) {
            auto r = 存在_.读取存在顶层特征定位保护(std::get<稳定编码>(输入));
            if (r.状态 != 新存在顶层特征定位状态::已读取) 持有读失败(r.状态);
            if (!r.信息 || r.完整保护.empty()) throw RS::范围未完成;
            并入(std::move(r.完整保护));
            std::vector<参数> 候选;
            for (auto n : r.信息->顶层特征节点组) {
                参数 值 = 统一关系特征实例{n};
                核资格(类型::特征实例, 值, true);
                候选.push_back(std::move(值));
            }
            return 候选;
        }
        if (契约 != 选择器::实例正式类型 && 契约 != 选择器::直接I64当前准确值) throw RS::未支持;
        const auto 读取范围 = 契约 == 选择器::实例正式类型
            ? 关系特征读取范围::正式I64类型 : 关系特征读取范围::直接I64当前;
        auto r = 特征_.读取关系特征保护(std::get<统一关系特征实例>(输入).身份, 读取范围);
        if (r.状态 != FS::已完成) 特征读失败(r.状态);
        if (!r.信息 || r.保护.empty()) throw RS::范围未完成;
        并入(std::move(r.保护));
        const auto& 信息 = *r.信息;
        if (契约 == 选择器::实例正式类型) return {统一关系正式特征类型{信息.正式类型}};
        if (目标 && std::get<统一关系带单位I64>(*目标).单位 != 信息.单位) throw RS::单位不适用;
        if (!信息.当前值) throw RS::当前值未知;
        return {统一关系带单位I64{*信息.当前值, 信息.单位}};
    }

    std::vector<参数> 组成候选(稳定编码 整体) {
        核存在资格(整体);
        auto r = 存在_.读取存在直接组成保护(整体);
        if (r.前提已变化) throw RS::前提已变化;
        if (r.状态 != BS::已完成) 读失败(r.状态);
        if (r.预期节点组.empty()) throw RS::范围未完成;
        并入(std::move(r.预期节点组));
        std::vector<参数> 结果;
        结果.reserve(r.组成边组.size());
        for (const auto& 边 : r.组成边组) {
            try { 核存在资格(边.目标节点); }
            catch (RS s) {
                if (s == RS::身份不存在 || s == RS::类型不适用) throw RS::结构不一致;
                throw;
            }
            结果.push_back(边.目标节点);
        }
        return 结果;
    }

    const 新_存在类& 存在_;
    const 新_特征类& 特征_;
    std::set<稳定编码> 特征身份_;
    const std::vector<统一关系定义项>& 闭包_;
    std::map<稳定编码, bool> 身份_;
    std::map<稳定编码, 基础联合节点快照> 快照_;
};

bool 是语言问题实际答复(const 统一关系定义项& 项) {
    const auto* 体 = std::get_if<统一关系基础体>(&项.定义.体);
    return 体 && 体->选择器 == 选择器::语言问题实际答复消息;
}

void 核验正式读据(const std::vector<基础联合节点快照>& 保护) {
    using A = 基础节点组追加状态;
    switch (全局基础数据集.核验联合节点预期(保护)) {
    case A::已完成: return;
    case A::资源失败: throw RS::资源失败;
    case A::预期不符: throw RS::前提已变化;
    default: throw RS::结构不一致;
    }
}

struct 绑定端点 final {
    std::optional<参数> 源, 目标;
};

绑定端点 核绑定(关系求值& 求值, const 统一关系定义项& d, const 统一关系使用& 使用) {
    绑定端点 r;
    for (const auto& v : 使用.外参) {
        if (v.逻辑位置 != d.输入位 && v.逻辑位置 != d.输出位) throw RS::输入不合法;
        auto& p = v.逻辑位置 == d.输入位 ? r.源 : r.目标;
        if (p) throw RS::输入不合法;
        求值.核资格(d.定义.角色.at(static_cast<std::size_t>(v.逻辑位置)).类型, v.值);
        p = v.值;
    }
    return r;
}
} // namespace

统一关系处理结果 关系处理服务::执行(const 统一关系使用& 使用, bool 判断, std::optional<std::int64_t> 待补位) const noexcept {
    try {
        auto 读 = 登记_.读取关系定义(使用.定义);
        if (读.状态 != RS::已读取) return {读.状态};
        关系求值 求值(存在_, 特征_, 读.闭包);
        const auto& d = 求值.定义(使用.定义);
        if (d.定义.唯一见证位 || 是语言问题实际答复(d)) return {RS::未支持};
        if (待补位 && *待补位 != d.输出位) return {RS::未支持};
        const auto 绑定 = 核绑定(求值, d, 使用);
        if (!绑定.源 || (判断 && !绑定.目标)) return {RS::未绑定};
        if (!判断 && 绑定.目标) return {RS::输入不合法};
        求值.并入(std::move(读.读据));
        std::vector<行> 行组;
        try {
            行组 = 求值.枚举(d, *绑定.源, 绑定.目标);
        } catch (RS s) {
            if (s != RS::当前值未知) throw;
            auto 证据 = 求值.读据();
            核验正式读据(证据);
            return {s, {}, {}, std::move(证据), 使用};
        }
        std::vector<参数> 候选;
        for (const auto& h : 行组) 候选.push_back(关系求值::取值(h, d.输出位));
        std::sort(候选.begin(), 候选.end());
        候选.erase(std::unique(候选.begin(), 候选.end()), 候选.end());
        if (判断) {
            std::erase_if(行组, [&](const auto& h) {return 关系求值::取值(h, d.输出位) != *绑定.目标;});
            候选.clear();
        }
        auto 证据 = 求值.读据();
        核验正式读据(证据);
        const auto s = !判断 ? RS::已完整枚举 : 行组.empty() ? RS::不成立 : RS::成立;
        return {s, std::move(候选), std::move(行组), std::move(证据), 使用};
    } catch (RS s) {
        return {s};
    } catch (const std::bad_alloc&) { return {RS::资源失败}; }
    catch (const std::length_error&) { return {RS::资源失败}; }
    catch (...) { return {RS::结构不一致}; }
}


统一关系使用结果 关系处理服务::形成关系使用(稳定编码 R, std::vector<统一关系绑定> 绑定) const noexcept {
    return 核验外参(R, std::move(绑定), true);
}

统一关系使用结果 关系处理服务::核验含义已知外参(稳定编码 R,
    std::vector<统一关系绑定> 绑定) const noexcept {
    return 核验外参(R, std::move(绑定), false);
}

统一关系使用结果 关系处理服务::核验外参(稳定编码 R,
    std::vector<统一关系绑定> 绑定, bool 要求使用前提) const noexcept {
    try {
        auto 读 = 登记_.读取关系定义(R);
        if (读.状态 != RS::已读取) return {读.状态};
        关系求值 求值(存在_, 特征_, 读.闭包);
        auto 使用 = 统一关系使用{R, std::move(绑定)};
        const auto& d = 求值.定义(R);
        if (是语言问题实际答复(d)) return {RS::未支持};
        std::set<std::int64_t> 位置;
        for (const auto& b : 使用.外参) {
            const auto 角色 = std::ranges::find(d.定义.角色,b.逻辑位置,&统一关系角色规格::逻辑位置);
            if (角色 == d.定义.角色.end() || 角色->可见性 != 统一关系可见性::对外
                || !位置.insert(b.逻辑位置).second) return {RS::输入不合法};
            求值.核资格(角色->类型,b.值);
        }
        if (要求使用前提 && d.定义.唯一见证位) {
            if (!位置.contains(d.输入位)) return {RS::未绑定};
            for (const auto& 规格 : d.定义.角色)
                if (规格.可见性 == 统一关系可见性::对外 && 规格.类型 == 类型::正式特征类型
                    && !位置.contains(规格.逻辑位置)) return {RS::未绑定};
        }
        求值.并入(std::move(读.读据));
        auto 证据 = 求值.读据();
        核验正式读据(证据);
        return {RS::已读取, std::move(使用), std::move(证据)};
    } catch (RS s) { return {s}; }
    catch (const std::bad_alloc&) { return {RS::资源失败}; }
    catch (const std::length_error&) { return {RS::资源失败}; }
    catch (...) { return {RS::结构不一致}; }
}

统一关系处理结果 关系处理服务::补全关系参数(const 统一关系使用& 使用, std::int64_t 角色位) const noexcept {
    return 执行(使用, false, 角色位);
}

统一关系处理结果 关系处理服务::读取关系候选(const 统一关系使用& 使用) const noexcept {
    return 执行(使用, false, {});
}

统一关系处理结果 关系处理服务::判断关系(const 统一关系使用& 使用) const noexcept {
    return 执行(使用, true, {});
}
} // namespace 海中鱼巣
