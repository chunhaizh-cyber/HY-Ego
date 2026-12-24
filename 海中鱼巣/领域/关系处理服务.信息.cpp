#include "关系处理服务.信息.h"
#include "新_存在类.h"
#include "新_特征类.h"
#include "新_需求类.h"
#include "新_任务类.h"
#include "新_方法类.h"
#include "新_语言类.h"
#include "新_自然语言世界树类.h"
#include "信息内容.数据.h"

#include <algorithm>
#include <array>
#include <map>
#include <new>
#include <stdexcept>
#include <tuple>

namespace 海中鱼巣::关系处理内部 {

RS 判断正式参数引用定位(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* 宿主 = std::get_if<统一关系正式参数宿主>(&左);
    const auto* 范围 = std::get_if<统一关系正式参数范围>(&右);
    if (!第三 || !第四) throw RS::未绑定;
    const auto* 目标 = std::get_if<统一关系正式参数宿主>(第三);
    const auto* 路径 = std::get_if<统一关系正式参数内容路径>(第四);
    if (!宿主 || !范围 || !目标 || !路径) throw RS::类型不适用;
    if (!有效(宿主->身份) || !有效(范围->身份) || !有效(目标->身份)
        || std::ranges::any_of(路径->有序项,[](auto n){ return !有效(n); })) throw RS::输入不合法;
    auto 读 = 上下文.读正式参数投影(宿主->身份,范围->身份);
    if (!读.信息->引用概念语义) throw RS::未支持;
    const auto& 语义 = *读.信息->引用概念语义;
    if (!语义.引用内容定位) {
        上下文.并入(std::move(读.完整保护组));
        return RS::目标未知;
    }
    const auto& 定位 = *语义.引用内容定位;
    if (语义.状态 != 正式引用概念语义状态::引用内容未展开 || 定位.正式内容路径.size() > 1)
        throw RS::未支持;
    if (路径->有序项.size() > 1) throw RS::未支持;
    if (!上下文.需求_) throw RS::依赖未就绪;
    const auto 核需求 = [&](稳定编码 节点) {
        auto 身份 = 上下文.需求_->读取需求节点引用身份(节点);
        using S = 特征概念规则状态;
        switch (身份.状态) {
        case S::已完成: break;
        case S::读取接口未装配: throw RS::依赖未就绪;
        case S::值不存在: throw RS::身份不存在;
        case S::前提已变化: throw RS::前提已变化;
        case S::资源失败: throw RS::资源失败;
        default: throw RS::未支持;
        }
        if (!身份.身份 || 身份.身份->需求节点 != 节点 || 身份.身份保护.empty())
            throw RS::范围未完成;
        上下文.并入(std::move(身份.身份保护));
    };
    if (!有效(定位.信息节点)) throw RS::结构不一致;
    核需求(定位.信息节点);
    if (定位.信息节点 != 目标->身份) 核需求(目标->身份);
    // 正式路径引用已登记的特征类型根，而不是宿主的字段顺序。
    for (const auto 项 : 路径->有序项) {
        auto 定义读 = 上下文.特征_.读取关系特征概念定义保护(项);
        if (定义读.前提已变化) throw RS::前提已变化;
        if (定义读.状态 != BS::已完成) 读失败(定义读.状态);
        if (!定义读.信息 || 定义读.预期节点组.empty()) throw RS::范围未完成;
        if (定义读.信息->类型根 != 项) throw RS::类型不适用;
        上下文.并入(std::move(定义读.预期节点组));
    }
    上下文.并入(std::move(读.完整保护组));
    return 定位.信息节点 == 目标->身份 && 定位.正式内容路径 == 路径->有序项
        ? RS::成立 : RS::不成立;
}

RS 判断正式参数直接内容(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* 宿主 = std::get_if<统一关系正式参数宿主>(&左);
    const auto* 范围 = std::get_if<统一关系正式参数范围>(&右);
    if (!第三 || !第四) throw RS::未绑定;
    const auto* 项型 = std::get_if<统一关系正式特征类型>(第三);
    const auto* 候选 = std::get_if<统一关系正式内容存在引用>(第四);
    if (!宿主 || !范围 || !项型 || !候选) throw RS::类型不适用;
    if (!有效(宿主->身份) || !有效(范围->身份) || !有效(项型->身份) || !有效(候选->身份))
        throw RS::输入不合法;
    auto 读 = 上下文.读正式参数投影(宿主->身份,范围->身份);
    const auto& 内容组 = 读.信息->直接内容组;
    const auto 选中 = std::ranges::find(内容组,项型->身份,&正式直接内容项::特征类型);
    if (选中 == 内容组.end()) throw RS::范围未完成;
    if (std::find_if(选中 + 1,内容组.end(),[&](const auto& 项){
        return 项.特征类型 == 项型->身份;
    }) != 内容组.end()) throw RS::未支持;
    if (选中->内容.种类 != 正式内容值种类::存在引用) throw RS::未支持;
    上下文.核资格(类型::存在,参数{候选->身份});
    上下文.并入(std::move(读.完整保护组));
    if (选中->内容.状态 == 正式内容值状态::当前未知) return RS::当前值未知;
    if (选中->内容.状态 != 正式内容值状态::已知) throw RS::类型不适用;
    const auto* 实际 = 选中->内容.值 ? std::get_if<稳定编码>(&*选中->内容.值) : nullptr;
    if (!实际 || !有效(*实际)) throw RS::结构不一致;
    上下文.核资格(类型::存在,参数{*实际});
    return *实际 == 候选->身份 ? RS::成立 : RS::不成立;
}

RS 判断正式I64结构分量(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* 结构 = std::get_if<统一关系I64多分量域>(&左);
    const auto* 序位 = std::get_if<统一关系结构分量序位>(&右);
    if (!第三 || !第四) throw RS::未绑定;
    const auto* 角色 = std::get_if<统一关系结构分量角色>(第三);
    const auto* 范围 = std::get_if<统一关系I64分量范围>(第四);
    if (!结构 || !序位 || !角色 || !范围) throw RS::类型不适用;
    if (!有效(结构->定义) || !有效(角色->身份) || 范围->闭区间.empty()
        || (范围->单位 && !有效(*范围->单位))
        || std::ranges::any_of(范围->闭区间, [](const auto& i){ return i.first > i.second; }))
        throw RS::输入不合法;
    auto 读 = 上下文.特征_.读取关系特征概念定义保护(结构->定义);
    if (读.前提已变化) throw RS::前提已变化;
    if (读.状态 != BS::已完成) 读失败(读.状态);
    if (!读.信息 || 读.预期节点组.empty()) throw RS::范围未完成;
    const auto& 定义 = 读.信息->定义;
    if (定义.材料类型 != 特征概念材料物理类型::I64数组) throw RS::未支持;
    const auto* 域 = std::get_if<特征概念结构化I64值域>(&定义.值域);
    if (!域) throw RS::未支持;
    if (域->分量.empty()) throw RS::结构不一致;
    上下文.并入(std::move(读.预期节点组));
    if (序位->顺序 >= 域->分量.size()) return RS::不成立;
    const auto& 真实 = 域->分量[序位->顺序];
    if (真实.角色 != 角色->身份 || 真实.单位 != 范围->单位
        || 真实.值域.size() != 范围->闭区间.size()) return RS::不成立;
    return std::ranges::equal(真实.值域,范围->闭区间,[](const auto& 实际,const auto& 要求){
        return 实际.下界 == 要求.first && 实际.上界 == 要求.second;
    }) ? RS::成立 : RS::不成立;
}

RS 判断正式结构项范围(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* C = std::get_if<统一关系结构定义>(&左);
    const auto* FT = std::get_if<统一关系正式特征类型>(&右);
    const auto* 范围 = 第三 ? std::get_if<统一关系结构内容范围>(第三) : nullptr;
    if (!C || !FT || !范围) throw RS::类型不适用;
    if (!有效(C->身份) || !有效(FT->身份) || !有效(范围->身份)) throw RS::输入不合法;
    auto 读 = 上下文.存在_.读取关系正式结构有效内容保护(C->身份);
    using S = 正式结构有效内容读取状态;
    switch (读.状态) {
    case S::已读取: break;
    case S::未找到: throw RS::身份不存在;
    case S::输入不合法: case S::非信息结构: throw RS::类型不适用;
    case S::依赖未就绪: throw RS::依赖未就绪;
    case S::前提已变化: throw RS::前提已变化;
    case S::资源失败: throw RS::资源失败;
    default: throw RS::结构不一致;
    }
    if (!读.信息 || 读.信息->概念节点 != C->身份 || 读.完整保护组.empty()) throw RS::范围未完成;
    const auto 核是组端点 = [&](稳定编码 id, auto member) {
        return std::ranges::find(读.信息->内容项组,id,member) != 读.信息->内容项组.end()
            && std::ranges::any_of(读.完整保护组,[&](const auto& n){return n.结构.节点.编码 == id;});
    };
    // 当前只开放同一正式结构所载的已核验端点，任意外部范围不据此作否定。
    if (!核是组端点(FT->身份,&正式结构有效内容项::特征类型)
        || !核是组端点(范围->身份,&正式结构有效内容项::内容概念)) throw RS::范围未完成;
    const auto i = std::ranges::find(读.信息->内容项组,FT->身份,&正式结构有效内容项::特征类型);
    if (i == 读.信息->内容项组.end()) throw RS::范围未完成;
    const auto 命中 = i->内容概念 == 范围->身份;
    上下文.并入(std::move(读.完整保护组));
    return 命中 ? RS::成立 : RS::不成立;
}

} // namespace 海中鱼巣::关系处理内部
