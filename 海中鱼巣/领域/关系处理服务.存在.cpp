#include "关系处理服务.存在.h"
#include "新_存在类.h"
#include "新_特征类.h"
#include "新_特征值类.h"
#include "新_场景类.h"

#include <algorithm>
#include <array>
#include <map>
#include <new>
#include <stdexcept>
#include <tuple>

namespace 海中鱼巣::关系处理内部 {

RS 判断存在集合归类(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* FC = std::get_if<统一关系特征概念>(&左);
    const auto* C = std::get_if<统一关系存在概念>(&右);
    if (!FC || !C) throw RS::类型不适用;
    if (!有效(FC->身份) || !有效(C->身份)) throw RS::输入不合法;
    上下文.核资格(类型::存在概念,参数{*C});
    auto 读 = 上下文.特征_.读取关系特征概念定义保护(FC->身份);
    if (读.前提已变化) throw RS::前提已变化;
    if (读.状态 != BS::已完成) 读失败(读.状态);
    if (!读.信息 || 读.预期节点组.empty()) throw RS::范围未完成;
    const auto& 定义 = 读.信息->定义;
    if (定义.材料类型 != 特征概念材料物理类型::U64数组
        || 定义.比较规则 != 特征概念比较规则::存在集合身份判等) throw RS::未支持;
    const auto* 域 = std::get_if<特征概念存在集合值域>(&定义.值域);
    if (!域 && !std::holds_alternative<特征概念全材料值域>(定义.值域)) throw RS::结构不一致;
    bool 声明 = false;
    if (域) {
        const auto& 组 = 口 == 登记判断读口::存在集合类别成员 ? 域->含概念成员组 : 域->全部属于概念组;
        if (std::ranges::any_of(组,[](稳定编码 n){ return !有效(n); })) throw RS::结构不一致;
        声明 = std::ranges::find(组,C->身份) != 组.end();
    }
    上下文.并入(std::move(读.预期节点组));
    return 声明 ? RS::成立 : RS::不成立;
}

RS 判断存在归类(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    上下文.核资格(类型::存在,左);
    上下文.核资格(类型::存在概念,右);
    auto r = 上下文.存在_.比较存在与概念信息(std::get<稳定编码>(左),std::get<统一关系存在概念>(右).身份,true);
    if (r.状态 != FS::已完成) 特征读失败(r.状态);
    if (r.依据保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(r.依据保护));
    using G = 特征成员概念归属;
    if (r.归属 == G::属于) return RS::成立;
    if (r.归属 == G::不属于) return RS::不成立;
    return RS::范围未完成;
}

std::vector<参数> 取得直接组成(关系求值& 上下文, 稳定编码 整体) {
    上下文.核存在资格(整体);
    auto r = 上下文.存在_.读取存在直接组成保护(整体);
    if (r.前提已变化) throw RS::前提已变化;
    if (r.状态 != BS::已完成) 读失败(r.状态);
    if (r.预期节点组.empty()) throw RS::范围未完成;
    上下文.并入(std::move(r.预期节点组));
    std::vector<参数> 结果;
    结果.reserve(r.组成边组.size());
    for (const auto& 边 : r.组成边组) {
        try { 上下文.核存在资格(边.目标节点); }
        catch (RS s) {
            if (s == RS::身份不存在 || s == RS::类型不适用) throw RS::结构不一致;
            throw;
        }
        结果.push_back(边.目标节点);
    }
    return 结果;
}

std::vector<参数> 取得专属存在概念(关系求值& 上下文, const 参数& 输入) {
    const auto E = std::get<稳定编码>(输入);
    auto r = 上下文.存在_.读取关系专属概念保护(E);
    if (r.状态 != FS::已完成) 特征读失败(r.状态);
    if (r.存在节点 != E || r.身份保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(r.身份保护));
    if (!r.当前概念引用) return {};
    return {统一关系存在概念{*r.当前概念引用}};
}

} // namespace 海中鱼巣::关系处理内部
