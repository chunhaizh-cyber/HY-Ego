#include "关系处理服务.状态.h"
#include "新_存在类.h"
#include "新_特征类.h"
#include "新_特征值类.h"
#include "新_动态类.h"
#include "新_场景类.h"
#include "世界挂接.全局根.h"

#include <algorithm>
#include <array>
#include <map>
#include <new>
#include <stdexcept>
#include <tuple>

namespace 海中鱼巣::关系处理内部 {

RS 判断状态出现时间差(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* 前 = std::get_if<统一关系状态节点>(&左);
    const auto* 后 = std::get_if<统一关系状态节点>(&右);
    const auto* 差 = 第三 ? std::get_if<统一关系时间差纳秒>(第三) : nullptr;
    if (!前 || !后 || !差) throw RS::类型不适用;
    if (!有效(前->身份) || !有效(后->身份)) throw RS::输入不合法;
    if (!上下文.状态_) throw RS::依赖未就绪;
    const auto 取 = [&](稳定编码 id) {
        auto r = 上下文.状态_->读取状态关系字段保护(id);
        if (r.状态 != BS::已完成) 读失败(r.状态);
        if (!r.信息 || r.信息->节点 != id || r.保护.empty()) throw RS::范围未完成;
        if (r.信息->强时间.语义 != 新状态时间语义::实例绝对UTC) throw RS::类型不适用;
        上下文.并入(std::move(r.保护));
        const auto 类型 = 上下文.特征_.读取关系特征概念定义保护(r.信息->特征类型概念节点);
        if (类型.前提已变化) throw RS::前提已变化;
        if (类型.状态 != BS::已完成) 读失败(类型.状态);
        if (!类型.信息 || 类型.预期节点组.empty()) throw RS::范围未完成;
        上下文.并入(std::move(类型.预期节点组));
        return 二次特征状态出现时间输入{id,r.信息->特征类型概念节点,r.信息->强时间.纳秒};
    };
    const auto a = 取(前->身份), b = 取(后->身份);
    const auto value = 新_二次特征类::只读状态出现时间差(a,b);
    if (!value) throw RS::类型不适用;
    return 统一关系时间差纳秒{*value} == *差 ? RS::成立 : RS::不成立;
}

void 核状态持有链(关系求值& 上下文, const 新状态信息& s) {
    上下文.核存在资格(s.被描述存在节点);
    auto 持有 = 上下文.存在_.读取存在顶层特征定位保护(s.被描述存在节点);
    if (持有.状态 != 新存在顶层特征定位状态::已读取) 持有读失败(持有.状态);
    if (!持有.信息 || 持有.完整保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(持有.完整保护));
    std::set<稳定编码> 已见;
    auto F = s.来源实例特征节点;
    for (;;) {
        if (!有效(F) || !已见.insert(F).second) throw RS::结构不一致;
        auto h = 上下文.特征_.读取特征头保护(F);
        using S = 新特征头保护状态;
        switch (h.状态) {
        case S::已读取: break;
        case S::前提已变化: throw RS::前提已变化;
        case S::依赖未就绪: throw RS::依赖未就绪;
        case S::资源失败: throw RS::资源失败;
        default: throw RS::范围未完成;
        }
        if (!h.信息 || h.信息->特征节点 != F || h.完整保护.empty()) throw RS::范围未完成;
        上下文.并入(std::move(h.完整保护));
        if (!h.信息->上级特征节点) break;
        F = *h.信息->上级特征节点;
    }
    const auto& 顶层 = 持有.信息->顶层特征节点组;
    if (std::ranges::find(顶层,F) == 顶层.end()) throw RS::范围未完成;
}

RS 判断对象权威状态范围(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* 视图 = std::get_if<统一关系状态读取视图>(&右);
    if (!第三) throw RS::未绑定;
    const auto* St = std::get_if<统一关系状态节点>(第三);
    if (!视图 || !St) throw RS::类型不适用;
    if (*视图 != 统一关系状态读取视图::当前权威) throw RS::未支持;
    if (!有效(St->身份)) throw RS::输入不合法;
    if (!上下文.状态_) throw RS::依赖未就绪;
    上下文.核资格(类型::存在, 左);
    std::vector<新状态信息> 状态组;
    std::vector<基础联合节点快照> 保护;
    const auto 读 = 上下文.状态_->读取对象状态范围保护(std::get<稳定编码>(左), 状态组, 保护);
    if (读 != FS::已完成) 特征读失败(读);
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    bool 在列 = false;
    for (const auto& 项 : 状态组) {
        核状态持有链(上下文, 项);
        if (项.节点 == St->身份) 在列 = true;
    }
    if (在列) return RS::成立;
    // 反例也须是正式状态，不能用不存在或损坏的节点证否。
    auto 另 = 上下文.状态_->读取状态关系字段保护(St->身份);
    if (另.状态 != BS::已完成) 读失败(另.状态);
    if (!另.信息 || 另.信息->节点 != St->身份 || 另.保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(另.保护));
    核状态持有链(上下文, *另.信息);
    if (另.信息->被描述存在节点 == std::get<稳定编码>(左)) throw RS::前提已变化;
    return RS::不成立;
}

RS 判断状态要素(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.状态_) throw RS::依赖未就绪;
    const auto* St = std::get_if<统一关系状态节点>(&左);
    if (!St) throw RS::类型不适用;
    if (!有效(St->身份)) throw RS::输入不合法;
    auto r = 上下文.状态_->读取状态关系字段保护(St->身份);
    if (r.状态 != BS::已完成) 读失败(r.状态);
    if (!r.信息 || r.信息->节点 != St->身份 || r.保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(r.保护));
    const auto& s = *r.信息;
    if (口 == 登记判断读口::状态对象) {
        上下文.核资格(类型::存在,右);
        核状态持有链(上下文, s);
        return 右 == 参数{s.被描述存在节点} ? RS::成立 : RS::不成立;
    }
    if (口 == 登记判断读口::状态固定值) {
        上下文.核资格(类型::带单位I64,右);
        const auto 预期 = std::get<统一关系带单位I64>(右);
        auto d = 上下文.特征_.读取关系特征概念定义保护(s.特征类型概念节点);
        if (d.前提已变化) throw RS::前提已变化;
        if (d.状态 != BS::已完成) 读失败(d.状态);
        if (!d.信息 || d.信息->定义.节点 != s.特征类型概念节点 || d.预期节点组.empty())
            throw RS::范围未完成;
        上下文.并入(std::move(d.预期节点组));
        const auto& fc = d.信息->定义;
        if (fc.材料类型 != 特征概念材料物理类型::I64标量 || !fc.单位) throw RS::未支持;
        if (*fc.单位 != 预期.单位) throw RS::单位不适用;
        if (!s.固定准确值) return RS::当前值未知;
        const auto* i = std::get_if<std::int64_t>(&*s.固定准确值);
        if (!i) throw RS::结构不一致;
        return *i == 预期.数值 ? RS::成立 : RS::不成立;
    }
    if (口 == 登记判断读口::状态来源特征) {
        上下文.核资格(类型::特征实例,右);
        const 参数 正式 = 统一关系特征实例{s.来源实例特征节点};
        上下文.核资格(类型::特征实例,正式);
        return 正式 == 右 ? RS::成立 : RS::不成立;
    }
    if (口 == 登记判断读口::状态强时间) {
        const auto* t = std::get_if<统一关系强时间材料>(&右);
        if (!t) throw RS::类型不适用;
        if ((t->语义 != 1 && t->语义 != 2) || t->纳秒 < 0)
            throw RS::输入不合法;
        return *t == 统一关系强时间材料{static_cast<std::int64_t>(s.强时间.语义),s.强时间.纳秒}
            ? RS::成立 : RS::不成立;
    }
    const auto* FC = std::get_if<统一关系特征概念>(&右);
    if (!FC) throw RS::类型不适用;
    const auto 核定义 = [&](稳定编码 id) {
        if (!有效(id)) throw RS::输入不合法;
        auto d = 上下文.特征_.读取关系特征概念定义保护(id);
        if (d.前提已变化) throw RS::前提已变化;
        if (d.状态 != BS::已完成) 读失败(d.状态);
        if (!d.信息 || d.信息->定义.节点 != id || d.预期节点组.empty()) throw RS::范围未完成;
        上下文.并入(std::move(d.预期节点组));
    };
    核定义(FC->身份);
    核定义(s.特征类型概念节点);
    return FC->身份 == s.特征类型概念节点 ? RS::成立 : RS::不成立;
}

} // namespace 海中鱼巣::关系处理内部
