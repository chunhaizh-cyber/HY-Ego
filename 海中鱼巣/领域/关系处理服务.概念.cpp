#include "关系处理服务.概念.h"
#include "新_存在类.h"
#include "新_特征类.h"
#include "新_特征值类.h"
#include "新_动态类.h"
#include "新_二次特征类.h"
#include "概念_二次特征类.h"
#include "新_场景类.h"
#include "世界挂接.全局根.h"
#include "概念_名称关系类.h"
#include "新_词类.h"
#include "新_语言类.h"

#include <algorithm>
#include <array>
#include <map>
#include <new>
#include <stdexcept>
#include <tuple>

namespace 海中鱼巣::关系处理内部 {

RS 判断概念集合必含成员(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* FC = std::get_if<统一关系特征概念>(&左);
    const auto* 成员 = std::get_if<统一关系存在概念>(&右);
    if (!FC || !成员) throw RS::类型不适用;
    if (!有效(FC->身份) || !有效(成员->身份)) throw RS::输入不合法;
    auto 读 = 上下文.特征_.读取关系特征概念定义保护(FC->身份);
    if (读.前提已变化) throw RS::前提已变化;
    if (读.状态 != BS::已完成) 读失败(读.状态);
    if (!读.信息 || 读.预期节点组.empty()) throw RS::范围未完成;
    const auto& 定义 = 读.信息->定义;
    if (定义.材料类型 != 特征概念材料物理类型::U64数组
        || 定义.比较规则 != 特征概念比较规则::概念集合身份判等) throw RS::未支持;
    const auto* 约束 = std::get_if<特征概念概念集合值域>(&定义.值域);
    if (!约束 && !std::holds_alternative<特征概念全材料值域>(定义.值域)) throw RS::未支持;
    if (约束 && !约束->至少一个概念 && !约束->必含概念节点组.empty()) throw RS::结构不一致;
    上下文.核资格(类型::存在概念,参数{*成员});
    if (约束) {
        if (std::ranges::any_of(约束->必含概念节点组,[](稳定编码 n){return !有效(n);}))
            throw RS::结构不一致;
    }
    const bool 实际 = 约束 && std::ranges::find(约束->必含概念节点组,成员->身份) != 约束->必含概念节点组.end();
    上下文.并入(std::move(读.预期节点组));
    return 实际 ? RS::成立 : RS::不成立;
}

RS 判断概念集合非空规则(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* FC = std::get_if<统一关系特征概念>(&左);
    const auto* 要求 = std::get_if<统一关系集合非空要求>(&右);
    if (!FC || !要求) throw RS::类型不适用;
    if (!有效(FC->身份) || (*要求 != 统一关系集合非空要求::要求 && *要求 != 统一关系集合非空要求::不要求))
        throw RS::输入不合法;
    auto 读 = 上下文.特征_.读取关系特征概念定义保护(FC->身份);
    if (读.前提已变化) throw RS::前提已变化;
    if (读.状态 != BS::已完成) 读失败(读.状态);
    if (!读.信息 || 读.预期节点组.empty()) throw RS::范围未完成;
    const auto& 定义 = 读.信息->定义;
    if (定义.材料类型 != 特征概念材料物理类型::U64数组
        || 定义.比较规则 != 特征概念比较规则::概念集合身份判等) throw RS::未支持;
    const auto* 约束 = std::get_if<特征概念概念集合值域>(&定义.值域);
    if (!约束 && !std::holds_alternative<特征概念全材料值域>(定义.值域)) throw RS::未支持;
    if (约束 && !约束->至少一个概念 && !约束->必含概念节点组.empty()) throw RS::结构不一致;
    const bool 实际 = 约束 && 约束->至少一个概念;
    上下文.并入(std::move(读.预期节点组));
    return 实际 == (*要求 == 统一关系集合非空要求::要求) ? RS::成立 : RS::不成立;
}

RS 判断概念存在引用范围(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* FC = std::get_if<统一关系特征概念>(&左);
    const auto* 种类 = std::get_if<统一关系概念引用类别>(&右);
    const auto* 范围 = 第三 ? std::get_if<统一关系存在概念>(第三) : nullptr;
    if (!第三) throw RS::未绑定;
    if (!FC || !种类 || !范围) throw RS::类型不适用;
    if (!有效(FC->身份) || !有效(范围->身份) || *种类 != 统一关系概念引用类别::存在引用)
        throw RS::输入不合法;
    auto 读 = 上下文.特征_.读取关系特征概念定义保护(FC->身份);
    if (读.前提已变化) throw RS::前提已变化;
    if (读.状态 != BS::已完成) 读失败(读.状态);
    if (!读.信息 || 读.预期节点组.empty()) throw RS::范围未完成;
    const auto& 定义 = 读.信息->定义;
    if (定义.材料类型 != 特征概念材料物理类型::存在节点引用) throw RS::未支持;
    const auto* d = std::get_if<特征概念存在引用值域>(&定义.值域);
    if (!d || 定义.比较规则 != 特征概念比较规则::存在身份精确) throw RS::结构不一致;
    上下文.核资格(类型::存在概念,参数{*范围});
    上下文.核资格(类型::存在概念,参数{统一关系存在概念{d->存在概念节点}});
    上下文.并入(std::move(读.预期节点组));
    return d->存在概念节点 == 范围->身份 ? RS::成立 : RS::不成立;
}

RS 判断动态概念登记上位(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* 下 = std::get_if<统一关系动态概念>(&左);
    const auto* 上 = std::get_if<统一关系动态概念>(&右);
    if (!下 || !上) throw RS::类型不适用;
    if (!有效(下->身份) || !有效(上->身份)) throw RS::输入不合法;
    if (!上下文.动态_) throw RS::依赖未就绪;
    bool matched = false;
    std::vector<基础联合节点快照> proof;
    const auto 状态 = 上下文.动态_->判断登记上位动态概念保护(下->身份,上->身份,matched,proof);
    using A = 基础节点组追加状态;
    if (状态 == A::入口拒绝) throw RS::类型不适用;
    if (状态 == A::预期不符) throw RS::前提已变化;
    if (状态 == A::资源失败) throw RS::资源失败;
    if (状态 == A::节点不存在) throw RS::身份不存在;
    if (状态 != A::已完成) throw RS::结构不一致;
    if (proof.empty()) throw RS::范围未完成;
    上下文.并入(std::move(proof));
    return matched ? RS::成立 : RS::不成立;
}

RS 判断概念名称(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.名称_) throw RS::依赖未就绪;
    const auto* W = std::get_if<统一关系名称词条>(&右);
    if (!W) throw RS::类型不适用;
    const bool 指代 = 口 == 登记判断读口::指代概念名称;
    稳定编码 C;
    if (指代) {
        const auto* 代 = std::get_if<统一关系指代概念>(&左);
        if (!代) throw RS::类型不适用;
        C = 代->身份;
    } else {
        上下文.核资格(类型::存在概念,左);
        C = std::get<统一关系存在概念>(左).身份;
    }
    if (!有效(C) || !有效(W->身份)) throw RS::输入不合法;
    std::vector<基础联合节点快照> 保护;
    bool 匹配 = false;
    using S = 概念名称关系查询状态;
    switch (上下文.名称_->判断名称候选关系保护(C,W->身份,指代,匹配,保护)) {
    case S::已找到: break;
    case S::未找到: throw RS::身份不存在;
    case S::依赖不存在: throw RS::依赖未就绪;
    case S::依赖已变化: case S::读取漂移: throw RS::前提已变化;
    case S::读取未完成: throw RS::范围未完成;
    case S::资源失败: throw RS::资源失败;
    case S::输入不合法: throw RS::类型不适用;
    default: throw RS::结构不一致;
    }
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    return 匹配 ? RS::成立 : RS::不成立;
}

RS 判断存在概念上位(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    上下文.核资格(类型::存在概念,左);
    上下文.核资格(类型::存在概念,右);
    const auto 下 = std::get<统一关系存在概念>(左).身份;
    const auto 上 = std::get<统一关系存在概念>(右).身份;
    const auto 读直接上位 = [&](稳定编码 节点) {
        auto r = 上下文.存在_.读取关系存在概念直接上位保护(节点);
        if (r.前提已变化) throw RS::前提已变化;
        if (r.状态 != BS::已完成) 读失败(r.状态);
        if (!r.信息 || r.信息->概念节点 != 节点 || r.预期节点组.empty()) throw RS::范围未完成;
        上下文.并入(std::move(r.预期节点组));
        return std::move(r.信息->上位概念组);
    };
    if (口 == 登记判断读口::存在概念直接上位) {
        const auto 根 = 读直接上位(下);
        return std::ranges::find(根,上) == 根.end() ? RS::不成立 : RS::成立;
    }
    // 至少一条边；逐节点收集真实祖先证据。共享祖先只复用，不当作环。
    // 无路径也必须遍历完所有可达节点，由调用者统一复验联合快照。
    struct 遍历项 { 稳定编码 节点; std::vector<稳定编码> 父; std::size_t 下一项 = 0; };
    std::set<稳定编码> 展开中{下}, 已完成;
    std::vector<遍历项> 栈{{下,读直接上位(下)}};
    bool 命中 = false;
    while (!栈.empty()) {
        auto& 当前 = 栈.back();
        if (当前.下一项 == 当前.父.size()) {
            展开中.erase(当前.节点);
            已完成.insert(当前.节点);
            栈.pop_back();
            continue;
        }
        const auto 父 = 当前.父[当前.下一项++];
        if (!有效(父) || 展开中.contains(父)) throw RS::结构不一致;
        命中 |= 父 == 上;
        if (已完成.contains(父)) continue;
        上下文.核资格(类型::存在概念,统一关系存在概念{父});
        展开中.insert(父);
        栈.push_back({父,读直接上位(父)});
    }
    return 命中 ? RS::成立 : RS::不成立;
}

RS 判断动态定义二次特征(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.动态_) throw RS::依赖未就绪;
    const auto* C = std::get_if<统一关系动态概念>(&左);
    const auto* 项 = std::get_if<统一关系动态二次特征项>(&右);
    const auto* pos = 第三 ? std::get_if<统一关系结构分量序位>(第三) : nullptr;
    if (!第三) throw RS::未绑定;
    if (!C || !项 || !pos) throw RS::类型不适用;
    if (!有效(C->身份) || !有效(项->身份)) throw RS::输入不合法;
    稳定编码 所属{};
    动态概念特征项 actual{};
    std::vector<基础联合节点快照> p;
    const auto s = 上下文.动态_->读取动态二次特征项保护(项->身份,所属,actual,p);
    if (s != BS::已完成) 读失败(s);
    if (p.empty() || !有效(所属) || actual.状态间位置 < 0) throw RS::范围未完成;
    上下文.并入(std::move(p));
    if (所属 != C->身份) {
        auto status = 上下文.动态_->核动态概念关系身份保护(C->身份,p);
        if (status != BS::已完成) 读失败(status);
        if (p.empty()) throw RS::范围未完成;
        上下文.并入(std::move(p));
    }
    return 所属 == C->身份 && static_cast<std::size_t>(actual.状态间位置) == pos->顺序
        ? RS::成立 : RS::不成立;
}

RS 判断动态定义项顺位(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.动态_) throw RS::依赖未就绪;
    const auto* 定义 = std::get_if<统一关系动态概念>(&左);
    const auto* 项 = std::get_if<统一关系动态定义项>(&右);
    const auto* 位置 = 第三 ? std::get_if<统一关系结构分量序位>(第三) : nullptr;
    if (!第三) throw RS::未绑定;
    if (!定义 || !项 || !位置) throw RS::类型不适用;
    if (!有效(定义->身份) || !有效(项->身份)) throw RS::输入不合法;
    动态概念状态项 实际{};
    稳定编码 所属{};
    std::size_t 顺位{};
    std::vector<基础联合节点快照> 保护;
    const auto s = 上下文.动态_->读取动态定义项保护(项->身份,实际,保护,&所属,&顺位);
    if (s != BS::已完成) 读失败(s);
    if (!有效(所属) || 保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    if (所属 != 定义->身份) {
        std::vector<基础联合节点快照> 候选保护;
        const auto 候选 = 上下文.动态_->核动态概念关系身份保护(定义->身份,候选保护);
        if (候选 != BS::已完成) 读失败(候选);
        if (候选保护.empty()) throw RS::范围未完成;
        上下文.并入(std::move(候选保护));
    }
    return 所属 == 定义->身份 && 顺位 == 位置->顺序 ? RS::成立 : RS::不成立;
}

RS 判断动态定义端点域(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.动态_) throw RS::依赖未就绪;
    const auto* 项 = std::get_if<统一关系动态定义项>(&左);
    const auto* 域 = std::get_if<统一关系目标值域概念>(&右);
    if (!项 || !域) throw RS::类型不适用;
    if (!有效(项->身份) || !有效(域->身份)) throw RS::输入不合法;
    动态概念状态项 实际{};
    std::vector<基础联合节点快照> P;
    const auto s = 上下文.动态_->读取动态定义项保护(项->身份,实际,P);
    if (s != BS::已完成) 读失败(s);
    if (P.empty()) throw RS::范围未完成;
    上下文.并入(std::move(P));
    auto 定义 = 上下文.特征_.读取关系特征概念定义保护(域->身份);
    if (定义.前提已变化) throw RS::前提已变化;
    if (定义.状态 != BS::已完成) 读失败(定义.状态);
    if (!定义.信息 || 定义.信息->定义.节点 != 域->身份 || 定义.预期节点组.empty())
        throw RS::范围未完成;
    上下文.并入(std::move(定义.预期节点组));
    const auto id = 口 == 登记判断读口::动态定义前值域 ? 实际.前值域概念节点 : 实际.后值域概念节点;
    return id == 域->身份 ? RS::成立 : RS::不成立;
}

} // namespace 海中鱼巣::关系处理内部
