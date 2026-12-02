
#include "关系处理服务.h"
#include "关系概念类.h"
#include "新_存在类.h"
#include "../核心/基础数据集.持久运行包.h"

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

class 关系求值 final {
public:
    关系求值(const 基础持久视图& 视图, const 新_存在类& 存在,
        const std::vector<统一关系定义项>& 闭包)
        : 视图_(视图), 存在_(存在), 闭包_(闭包) {}

    const 统一关系定义项& 定义(稳定编码 R) const {
        const auto i = std::find_if(闭包_.begin(), 闭包_.end(), [&](const auto& d) {return d.身份 == R;});
        if (i == 闭包_.end()) throw RS::定义未登记;
        return *i;
    }

    void 资格(稳定编码 端点) {
        if (!有效(端点)) throw RS::输入不合法;
        if (身份_.contains(端点)) return;
        auto r = 存在_.读取存在身份保护(视图_, 端点);
        if (r.前提已变化) throw RS::前提已变化;
        if (r.状态 != BS::已完成) 读失败(r.状态);
        if (!r.信息 || r.预期节点组.empty()) throw RS::范围未完成;
        身份_.emplace(端点, true);
        并入(std::move(r.预期节点组));
    }

    void 并入(std::vector<基础联合节点快照> 快照) {
        for (auto& s : 快照) {
            const auto id = s.结构.节点.编码;
            const auto [it, 新] = 快照_.try_emplace(id, std::move(s));
            if (!新) {
                const auto& p = it->second;
                if (p.结构.节点 != s.结构.节点 || p.结构.字段组 != s.结构.字段组
                    || p.入向字段组 != s.入向字段组 || p.入向外部关系组 != s.入向外部关系组
                    || p.出向外部关系组 != s.出向外部关系组) throw RS::结构不一致;
            }
        }
    }

    std::vector<基础联合节点快照> 读据() {
        std::vector<基础联合节点快照> r;
        r.reserve(快照_.size());
        for (auto& [_, s] : 快照_) r.push_back(std::move(s));
        return r;
    }

    std::vector<行> 枚举(const 统一关系定义项& d, 稳定编码 整体) {
        if (const auto* b = std::get_if<统一关系基础体>(&d.定义.体)) {
            if (b->选择器 != 统一关系选择器::存在直接组成) throw RS::未支持;
            return 基础枚举(d, 整体);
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

    static 稳定编码 取值(const 行& r, std::int64_t p) {
        const auto it = std::find_if(r.begin(), r.end(), [&](const auto& x) {return x.逻辑位置 == p;});
        if (it == r.end()) throw RS::结构不一致;
        return it->存在;
    }

private:
    static std::int64_t 本位(const 统一关系子项& 项, std::int64_t 位) {
        const auto it = std::find_if(项.映射.begin(), 项.映射.end(), [&](const auto& m) {return m.子位 == 位;});
        if (it == 项.映射.end()) throw RS::结构不一致;
        return it->本位;
    }

    std::vector<行> 基础枚举(const 统一关系定义项& d, 稳定编码 整体) {
        资格(整体);
        auto r = 存在_.读取存在直接组成保护(视图_, 整体);
        if (r.前提已变化) throw RS::前提已变化;
        if (r.状态 != BS::已完成) 读失败(r.状态);
        if (r.预期节点组.empty()) throw RS::范围未完成;
        并入(std::move(r.预期节点组));
        std::vector<行> 结果;
        结果.reserve(r.子存在组.size());
        for (auto p : r.子存在组) {
            try { 资格(p); }
            catch (RS s) {
                if (s == RS::身份不存在 || s == RS::类型不适用) throw RS::结构不一致;
                throw;
            }
            结果.push_back({{d.输入位, 整体}, {d.输出位, p}});
        }
        return 结果;
    }

    const 基础持久视图& 视图_;
    const 新_存在类& 存在_;
    const std::vector<统一关系定义项>& 闭包_;
    std::map<稳定编码, bool> 身份_;
    std::map<稳定编码, 基础联合节点快照> 快照_;
};

struct 绑定端点 final {
    std::optional<稳定编码> 整体, 部分;
};

绑定端点 核绑定(关系求值& 求值, const 统一关系定义项& d, const 统一关系使用& 使用) {
    绑定端点 r;
    for (const auto& v : 使用.外参) {
        if (v.逻辑位置 != d.输入位 && v.逻辑位置 != d.输出位) throw RS::输入不合法;
        auto& p = v.逻辑位置 == d.输入位 ? r.整体 : r.部分;
        if (p || !有效(v.存在)) throw RS::输入不合法;
        求值.资格(v.存在);
        p = v.存在;
    }
    return r;
}
} // namespace

统一关系处理结果 关系处理服务::执行(const 统一关系只读上下文& ctx,
    const 统一关系使用& 使用, bool 判断, std::optional<std::int64_t> 待补位) const noexcept {
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (会话.get() != &ctx.会话) return {RS::依赖未就绪};
        const auto 固定 = ctx.会话.读取();
        if (固定.get() != &ctx.视图) return {RS::前提已变化};
        auto 读 = 登记_.读取关系定义(ctx.视图, 使用.定义);
        if (读.状态 != RS::已读取) return {读.状态};
        关系求值 求值(ctx.视图, 存在_, 读.闭包);
        const auto& d = 求值.定义(使用.定义);
        if (待补位 && *待补位 != d.输出位) return {RS::未支持};
        const auto 绑定 = 核绑定(求值, d, 使用);
        if (!绑定.整体 || (判断 && !绑定.部分)) return {RS::未绑定};
        if (!判断 && 绑定.部分) return {RS::输入不合法};
        求值.并入(std::move(读.读据));
        auto 行组 = 求值.枚举(d, *绑定.整体);
        std::vector<稳定编码> 候选;
        for (const auto& h : 行组) 候选.push_back(关系求值::取值(h, d.输出位));
        std::sort(候选.begin(), 候选.end());
        候选.erase(std::unique(候选.begin(), 候选.end()), 候选.end());
        if (判断) {
            std::erase_if(行组, [&](const auto& h) {return 关系求值::取值(h, d.输出位) != *绑定.部分;});
            候选.clear();
        }
        auto 证据 = 求值.读据();
        if (ctx.会话.读取() != 固定) return {RS::前提已变化};
        const auto s = !判断 ? RS::已完整枚举 : 行组.empty() ? RS::不成立 : RS::成立;
        return {s, std::move(候选), std::move(行组), std::move(证据), 使用, 固定};
    } catch (RS s) {
        return {ctx.会话.读取().get() == &ctx.视图 ? s : RS::前提已变化};
    } catch (const std::bad_alloc&) { return {RS::资源失败}; }
    catch (const std::length_error&) { return {RS::资源失败}; }
    catch (...) { return {RS::结构不一致}; }
}


统一关系使用结果 关系处理服务::形成关系使用(const 统一关系只读上下文& ctx,
    稳定编码 R, std::vector<统一关系绑定> 绑定) const noexcept {
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (会话.get() != &ctx.会话) return {RS::依赖未就绪};
        const auto 固定 = ctx.会话.读取();
        if (固定.get() != &ctx.视图) return {RS::前提已变化};
        const auto 读 = 登记_.读取关系定义(ctx.视图, R);
        if (读.状态 != RS::已读取) return {读.状态};
        关系求值 求值(ctx.视图, 存在_, 读.闭包);
        auto 使用 = 统一关系使用{R, std::move(绑定)};
        核绑定(求值, 求值.定义(R), 使用);
        if (ctx.会话.读取() != 固定) return {RS::前提已变化};
        return {RS::已读取, std::move(使用)};
    } catch (RS s) { return {s}; }
    catch (const std::bad_alloc&) { return {RS::资源失败}; }
    catch (const std::length_error&) { return {RS::资源失败}; }
    catch (...) { return {RS::结构不一致}; }
}

统一关系处理结果 关系处理服务::补全关系参数(const 统一关系只读上下文& ctx,
    const 统一关系使用& 使用, std::int64_t 角色位) const noexcept {
    return 执行(ctx, 使用, false, 角色位);
}

统一关系处理结果 关系处理服务::读取关系候选(const 统一关系只读上下文& ctx,
    const 统一关系使用& 使用) const noexcept {
    return 执行(ctx, 使用, false, {});
}

统一关系处理结果 关系处理服务::判断关系(const 统一关系只读上下文& ctx,
    const 统一关系使用& 使用) const noexcept {
    return 执行(ctx, 使用, true, {});
}
} // namespace 海中鱼巣
