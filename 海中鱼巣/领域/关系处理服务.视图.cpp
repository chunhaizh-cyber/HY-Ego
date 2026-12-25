#include "关系处理服务.求值.h"
#include "关系概念类.h"
#include "新_场景类.h"
#include "抽象材料.操作.h"
#include <utility>
#include <new>
#include <stdexcept>

namespace 海中鱼巣 {
using namespace 关系处理内部;

namespace {
bool 视图存在角色(const 统一关系角色规格& 角色) noexcept {
    // 底册的具名材料按正式声明类型判别，不能把所有稳定编码都当成存在。
    return 角色.类型 == 类型::存在 ||
        (角色.类型 == 类型::声明材料 && 角色.声明类型 == "E");
}
}

场景成员视图结果 关系处理服务::读取场景成员视图(const 新_场景类& 来源, 关系视图范围 范围,
    std::optional<稳定编码> 指定存在) noexcept try {
    using S = 新场景范围成员读取状态;
    using D = 关系视图深度;
    if (!有效(范围.起点) || (指定存在 && !有效(*指定存在))
        || (范围.深度 != D::直接成员 && 范围.深度 != D::含子场景)) return {RS::输入不合法};
    auto 读 = 来源.读取指定场景范围保护(范围.起点);
    switch (读.范围.状态) {
    case S::已完成: break;
    case S::根不可读: return {RS::依赖未就绪};
    case S::起点不可读: return {RS::身份不存在};
    case S::不属本树: return {RS::类型不适用};
    case S::读取已变化: return {RS::前提已变化};
    case S::资源失败: return {RS::资源失败};
    default: return {RS::结构不一致};
    }
    if (!读.范围.根场景节点 || 读.范围.起始场景节点 != 范围.起点 || 读.完整保护.empty())
        return {RS::范围未完成};
    场景成员视图结果 结果{RS::已完整枚举, *读.范围.根场景节点};
    bool 含起点 = false;
    // 来源已联合核验每个成员唯一直接归属。保留直接场景，不从扁平成员表倒推。
    for (const auto& 项 : 读.范围.场景成员组) {
        if (项.场景节点 == 范围.起点) 含起点 = true;
        else if (范围.深度 == D::直接成员) continue;
        for (const auto E : 项.直接成员存在组) {
            if (!指定存在 || E == *指定存在) 结果.成员.push_back({项.场景节点, E});
        }
    }
    if (!含起点) return {RS::范围未完成};
    结果.正式读据 = std::move(读.完整保护);
    return 结果;
} catch (const std::bad_alloc&) { return {RS::资源失败}; }
  catch (const std::length_error&) { return {RS::资源失败}; }

关系视图结果 关系处理服务::读取关系视图(const 关系视图请求& 请求) const noexcept try {
    const auto& 使用 = 请求.使用;
    auto 读 = 登记_.读取关系定义(使用.定义);
    if (读.状态 != RS::已读取) return {读.状态};
    if (读.读据.empty()) return {RS::范围未完成};
    关系求值 证据(存在_, 特征_, 需求_, 任务_, 读.闭包);
    const auto& 定义 = 证据.定义(使用.定义).定义;
    const auto 对外角色 = [&](std::int64_t 位) -> const 统一关系角色规格& {
        const auto it = std::ranges::find(定义.角色, 位, &统一关系角色规格::逻辑位置);
        if (it == 定义.角色.end() || it->可见性 != 统一关系可见性::对外) throw RS::输入不合法;
        return *it;
    };
    std::set<std::int64_t> 已占, 已选;
    for (const auto& b : 使用.外参) {
        对外角色(b.逻辑位置);
        if (!已占.insert(b.逻辑位置).second) return {RS::输入不合法};
    }
    if (请求.待补位) {
        对外角色(*请求.待补位);
        if (!已占.insert(*请求.待补位).second) return {RS::输入不合法};
    }
    if (请求.场景) {
        const auto 位 = 请求.场景->成员位;
        if (!视图存在角色(对外角色(位))) return {RS::类型不适用};
        if (!已占.insert(位).second) return {RS::输入不合法};
    }
    if (请求.投影位.empty()) return {RS::输入不合法};
    for (const auto 位 : 请求.投影位) {
        对外角色(位);
        if (!已选.insert(位).second) return {RS::输入不合法};
        if (!已占.contains(位)) return {RS::未绑定};
    }

    证据.并入(std::move(读.读据));
    关系视图结果 结果;
    std::map<std::vector<参数>, std::size_t> 位置;
    const auto 筛选 = [&](const 统一关系使用& 本行, const 关系视图成员* 成员) {
        // 不用见证行替代候选，唯一性、内参及共享映射均留在原求值入口。
        auto r = 执行(本行, !请求.待补位, 请求.待补位);
        if (请求.待补位 ? r.状态 != RS::已完整枚举 : (r.状态 != RS::成立 && r.状态 != RS::不成立)) {
            if (r.状态 == RS::已完整枚举 || r.状态 == RS::成立 || r.状态 == RS::不成立
                || r.状态 == RS::已读取 || r.状态 == RS::已建立 || r.状态 == RS::已复用)
                throw RS::结构不一致;
            throw r.状态;
        }
        if (!r.已核使用 || r.正式读据.empty()) throw RS::范围未完成;
        证据.并入(std::move(r.正式读据));
        if (r.状态 == RS::不成立) return;
        const auto 投影 = [&](const 参数* 补值) {
            std::vector<参数> 键;
            for (const auto 位 : 请求.投影位) {
                if (补值 && 请求.待补位 == 位) 键.push_back(*补值);
                else 键.push_back(关系求值::取值(本行.外参, 位));
            }
            const auto [it, 新行] = 位置.try_emplace(std::move(键), 结果.行组.size());
            if (新行) {
                auto& 列 = 结果.行组.emplace_back().投影;
                for (std::size_t i = 0; i < 请求.投影位.size(); ++i)
                    列.push_back({请求.投影位[i], it->first[i]});
            }
            auto& 来源 = 结果.行组[it->second].来源成员;
            // 同一成员可有多个见证。每个成员只连续处理一次。
            if (成员 && (来源.empty() || 来源.back().存在 != 成员->存在)) 来源.push_back(*成员);
        };
        if (!请求.待补位) 投影(nullptr);
        else for (const auto& 值 : r.候选) 投影(&值);
    };
    if (请求.场景) {
        if (!场景_) return {RS::依赖未就绪};
        auto 域 = 读取场景成员视图(*场景_, 请求.场景->范围);
        if (域.状态 != RS::已完整枚举) return {域.状态};
        // 空成员范围无法核验本次关系的方向和其余实参，不作否定判断。
        if (域.成员.empty()) return {RS::范围未完成};
        结果.来源根 = 域.来源根;
        证据.并入(std::move(域.正式读据));
        auto 本行 = 使用;
        本行.外参.push_back({请求.场景->成员位, 域.成员.front().存在});
        for (const auto& 成员 : 域.成员) {
            本行.外参.back().值 = 成员.存在;
            筛选(本行, &成员);
        }
    } else 筛选(使用, nullptr);
    结果.已核请求 = 请求;
    结果.正式读据 = 证据.读据();
    核验正式读据(结果.正式读据);
    结果.状态 = RS::已完整枚举;
    return 结果;
} catch (RS s) { return {s}; }
  catch (const std::bad_alloc&) { return {RS::资源失败}; }
  catch (const std::length_error&) { return {RS::资源失败}; }
  catch (...) { return {RS::结构不一致}; }

namespace {
// 不把投影的行数、来源个数或声明数量作为对象数。
struct 视图对象统计 final {
    std::map<稳定编码, std::size_t> 首次范围;
    bool 重叠 = false;

    void 收集(稳定编码 id, std::size_t 范围) {
        if (!有效(id)) throw RS::结构不一致;
        const auto [it, 新增] = 首次范围.try_emplace(id, 范围);
        if (!新增 && it->second != 范围) 重叠 = true;
    }

    std::int64_t 完成(const std::vector<基础联合节点快照>& 保护) const {
        if (保护.empty()) throw RS::范围未完成;
        if (!std::in_range<std::int64_t>(首次范围.size())) throw RS::未支持;
        核验正式读据(保护);
        return static_cast<std::int64_t>(首次范围.size());
    }
};
}

关系视图计数结果 关系处理服务::统计关系视图对象(
    const std::vector<关系视图请求>& 请求组, std::int64_t 位) const noexcept try {
    if (请求组.empty()) return {RS::未绑定};
    const auto id = 请求组.front().使用.定义;
    auto 读 = 登记_.读取关系定义(id);
    if (读.状态 != RS::已读取) return {读.状态};
    if (读.读据.empty()) return {RS::范围未完成};
    关系求值 证据(存在_, 特征_, 需求_, 任务_, 读.闭包);
    const auto& 角色 = 证据.定义(id).定义.角色;
    const auto it = std::ranges::find(角色, 位, &统一关系角色规格::逻辑位置);
    if (it == 角色.end() || it->可见性 != 统一关系可见性::对外) return {RS::输入不合法};
    if (!视图存在角色(*it)) return {RS::类型不适用};
    证据.并入(std::move(读.读据));
    视图对象统计 统计;
    关系视图计数结果 结果;
    for (const auto& 请求 : 请求组) {
        if (请求.使用.定义 != id || std::ranges::count(请求.投影位, 位) != 1)
            return {RS::输入不合法};
        auto 范围 = 读取关系视图(请求);
        if (范围.状态 != RS::已完整枚举) return {范围.状态};
        if (!范围.已核请求 || 范围.正式读据.empty()) return {RS::范围未完成};
        if (!结果.分项.empty() && 范围.来源根 != 结果.分项.front().来源根)
            return {RS::类型不适用};
        证据.并入(范围.正式读据);
        for (const auto& 行 : 范围.行组) {
            const auto& 值 = 关系求值::取值(行.投影, 位);
            const auto* 对象 = std::get_if<稳定编码>(&值);
            if (!对象) return {RS::类型不适用};
            统计.收集(*对象, 结果.分项.size());
        }
        结果.分项.push_back(std::move(范围));
    }
    结果.正式读据 = 证据.读据();
    结果.数量 = 统计.完成(结果.正式读据);
    结果.跨范围重叠 = 统计.重叠;
    结果.计数位 = 位;
    结果.状态 = RS::已完整枚举;
    return 结果;
} catch (RS s) { return {s}; }
  catch (const std::bad_alloc&) { return {RS::资源失败}; }
  catch (const std::length_error&) { return {RS::资源失败}; }
  catch (...) { return {RS::结构不一致}; }

// 整体视图只接收场景所有者已核全的来源段，不能传入任意拼装的对象列表。
统一关系状态 关系处理服务::统计整体成员(const 抽象材料加工& 材料,
    std::optional<std::int64_t>& 数量, bool& 跨范围重叠) noexcept try {
    数量.reset();
    跨范围重叠 = false;
    if (材料.来源_.empty()) return RS::未绑定;
    视图对象统计 统计;
    for (std::size_t i = 0; i < 材料.来源_.size(); ++i)
        for (const auto id : 材料.来源_[i].成员) 统计.收集(id, i);
    数量 = 统计.完成(材料.保护_);
    跨范围重叠 = 统计.重叠;
    return RS::已完整枚举;
} catch (RS s) { return s; }
  catch (const std::bad_alloc&) { return RS::资源失败; }
  catch (const std::length_error&) { return RS::资源失败; }
  catch (...) { return RS::结构不一致; }

} // namespace 海中鱼巣
