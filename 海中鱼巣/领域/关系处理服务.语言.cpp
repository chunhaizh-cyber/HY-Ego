#include "关系处理服务.语言.h"
#include "关系处理服务.概念.h"
#include "数据服务.词典材料类.h"
#include "新_存在类.h"
#include "新_特征类.h"
#include "新_特征值类.h"
#include "新_需求类.h"
#include "新_任务类.h"
#include "新_方法类.h"
#include "新_动态类.h"
#include "服务要求.材料合同.h"
#include "新_场景类.h"
#include "世界挂接.全局根.h"
#include "概念_名称关系类.h"
#include "新_词类.h"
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

RS 判断语言场景结构差异(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.语言世界_) throw RS::依赖未就绪;
    const auto* 参照 = std::get_if<统一关系普通场景>(&左);
    const auto* 目标 = std::get_if<统一关系普通场景>(&右);
    if (!第三) throw RS::未绑定;
    const auto* 差异 = std::get_if<统一关系语言场景差异>(第三);
    if (!参照 || !目标 || !差异) throw RS::类型不适用;
    if (!有效(参照->身份) || !有效(目标->身份) || 差异->值 < 0) throw RS::输入不合法;
    using S = 新自然语言场景结构比较状态;
    const auto 读 = [&](稳定编码 n) {
        auto r = 上下文.语言世界_->读取复制场景(n);
        switch (r.状态) {
        case S::已完成: break;
        case S::未初始化: throw RS::依赖未就绪;
        case S::场景不存在: throw RS::类型不适用;
        case S::结构不一致: throw RS::结构不一致;
        case S::复制内容未支持: throw RS::未支持;
        case S::前提已变化: throw RS::前提已变化;
        case S::资源失败: throw RS::资源失败;
        }
        if (!r.信息 || r.信息->场景.节点 != n || r.完整保护.empty()) throw RS::范围未完成;
        if (!r.信息->普通成员存在组.empty()) throw RS::未支持;
        return r;
    };
    auto A = 读(参照->身份), B = 读(目标->身份);
    // 首片保护一侧合法空场景的计算。不开放需要跨概念上下位比较及其读据的形状。
    if (!A.信息->概念实例组.empty() && !B.信息->概念实例组.empty()) throw RS::未支持;
    const auto r = 上下文.语言世界_->比较场景结构(参照->身份,目标->身份);
    switch (r.状态) {
    case S::已完成: break;
    case S::未初始化: throw RS::依赖未就绪;
    case S::场景不存在: case S::前提已变化: throw RS::前提已变化;
    case S::结构不一致: throw RS::结构不一致;
    case S::复制内容未支持: throw RS::未支持;
    case S::资源失败: throw RS::资源失败;
    }
    if (!r.差异 || *r.差异 < 0) throw RS::范围未完成;
    auto A2 = 读(参照->身份), B2 = 读(目标->身份);
    if (A2.信息->概念实例组 != A.信息->概念实例组
        || B2.信息->概念实例组 != B.信息->概念实例组
        || A2.完整保护.size() != A.完整保护.size()
        || B2.完整保护.size() != B.完整保护.size()) throw RS::前提已变化;
    上下文.并入(std::move(A.完整保护)); 上下文.并入(std::move(B.完整保护));
    上下文.并入(std::move(A2.完整保护)); 上下文.并入(std::move(B2.完整保护));
    return 差异->值 == *r.差异 ? RS::成立 : RS::不成立;
}

RS 判断语言单位名称(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.词_) throw RS::依赖未就绪;
    const auto* L = std::get_if<统一关系语言节点>(&左);
    const auto* W = std::get_if<统一关系名称词条>(&右);
    const auto* U = 第三 ? std::get_if<统一关系正式单位>(第三) : nullptr;
    if (!L || !W || !U) throw RS::类型不适用;
    if (!有效(L->身份) || !有效(W->身份) || !有效(U->身份)) throw RS::输入不合法;
    上下文.核单位(U->身份);
    std::vector<基础联合节点快照> P;
    using S = 新语言知识状态;
    const auto d = 上下文.词_->取得语言服务().读取量词候选保护(L->身份,W->身份,P);
    switch (d.状态) {
    case S::已完成: case S::未找到: break;
    case S::尚未初始化: throw RS::依赖未就绪;
    case S::输入拒绝: throw RS::类型不适用;
    case S::引用不可读: throw RS::身份不存在;
    case S::读取漂移: throw RS::前提已变化;
    case S::工程未完成: throw RS::资源失败;
    default: throw RS::结构不一致;
    }
    if (P.empty() || (d.状态 == S::已完成 && d.候选.empty())) throw RS::范围未完成;
    上下文.并入(std::move(P));
    return std::ranges::find(d.候选,U->身份)!=d.候选.end() ? RS::成立 : RS::不成立;
}

RS 判断本窗语言目标对应(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.场景_ || !上下文.语言_ || !上下文.外设_) throw RS::依赖未就绪;
    const auto* S = std::get_if<统一关系普通场景>(&左);
    const auto* E = std::get_if<稳定编码>(&右);
    const auto* T = 第三 ? std::get_if<稳定编码>(第三) : nullptr;
    if (!S || !E || (第三 && !T)) throw RS::类型不适用;
    if (!有效(S->身份) || !有效(*E) || (T && !有效(*T))) throw RS::输入不合法;
    上下文.核存在资格(*E);
    if (T) 上下文.核存在资格(*T);
    std::optional<新本窗目标描述副本> 副本;
    std::optional<新本窗目标对应> 对应;
    std::vector<基础联合节点快照> 保护;
    using C = 新场景范围成员读取状态;
    const auto 状态 = 上下文.场景_->读取本窗目标对应保护(S->身份,*E,副本,对应,保护);
    if (状态 == C::资源失败) throw RS::资源失败;
    if (状态 == C::读取已变化) throw RS::前提已变化;
    if (状态 == C::不属本树) throw RS::类型不适用;
    if (状态 != C::已完成 || 保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    if (!副本 || !对应 || !T) return RS::目标未知;
    const auto& 源 = 副本->来源;
    const auto 角色 = 上下文.语言_->读取正式消息角色(源.需求消息,新外设消息方向::接收);
    using L = 新接收指代调用状态;
    if (角色.状态 == L::资源失败) throw RS::资源失败;
    if (角色.状态 == L::前提已变化) throw RS::前提已变化;
    if (角色.状态 != L::已完成 || !角色.信息) throw RS::范围未完成;
    const auto& 材料 = *角色.信息;
    if (材料.事实 != 源.需求角色事实 || 材料.内部交互场景 != S->身份 ||
        材料.消息.消息节点 != 源.需求消息) throw RS::结构不一致;
    auto 声明 = 上下文.外设_->读取消息保护(源.声明消息);
    using M = 新外设事实状态;
    if (声明.状态 == M::资源失败) throw RS::资源失败;
    if (声明.状态 != M::已完成 || !声明.消息 || 声明.完整保护.empty()) throw RS::范围未完成;
    if (声明.消息->来源.方向 != 新外设消息方向::接收 ||
        声明.消息->窗口节点 != 材料.消息.窗口节点 ||
        声明.消息->场景节点 != 材料.消息.场景节点) throw RS::结构不一致;
    auto 原需 = 上下文.外设_->读取消息保护(源.需求消息);
    if (原需.状态 == M::资源失败) throw RS::资源失败;
    if (原需.状态 != M::已完成 || !原需.消息 || 原需.完整保护.empty()) throw RS::范围未完成;
    if (原需.消息->来源 != 材料.消息.来源 || 原需.消息->UTF8正文 != 材料.消息.UTF8正文 ||
        原需.消息->窗口节点 != 材料.消息.窗口节点 ||
        原需.消息->场景节点 != 材料.消息.场景节点) throw RS::前提已变化;
    上下文.并入(std::move(声明.完整保护));
    上下文.并入(std::move(原需.完整保护));
    std::vector<稳定编码> 角色节点;
    for (const auto& p : 材料.证据预期.节点组) 角色节点.push_back(p.编码);
    for (const auto& p : 材料.证据预期.字段集合组) 角色节点.push_back(p.节点);
    for (const auto& p : 材料.证据预期.外部关系集合组) 角色节点.push_back(p.节点);
    std::ranges::sort(角色节点,{},&稳定编码::值);
    角色节点.erase(std::unique(角色节点.begin(),角色节点.end()),角色节点.end());
    if (角色节点.empty()) throw RS::范围未完成;
    auto 批 = 全局基础数据集.查询节点组完整结构(角色节点);
    using B = 基础结构操作状态;
    if (批.状态 == B::资源失败) throw RS::资源失败;
    if (批.状态 != B::已完成 || 批.节点组.size() != 角色节点.size()) throw RS::前提已变化;
    std::vector<基础联合节点快照> 角色快照;
    for (auto& n : 批.节点组) {
        if (!n.快照) throw RS::前提已变化;
        角色快照.push_back(std::move(*n.快照));
    }
    const auto 角色保护 = 全局基础数据集.核验只读预期(材料.证据预期);
    using V = 基础节点组追加状态;
    if (角色保护 == V::资源失败) throw RS::资源失败;
    if (角色保护 != V::已完成) throw RS::前提已变化;
    上下文.并入(std::move(角色快照));
    // 此发布合同把实际需求目标绑定在所选子对象，而不是描述用宿主。
    上下文.核存在资格(对应->子水);
    return 对应->子水 == *T ? RS::成立 : RS::不成立;
}

RS 判断词典材料正式归类行(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.语言_) throw RS::依赖未就绪;
    const auto* Q = std::get_if<统一关系词典材料>(&左);
    const auto* R = std::get_if<统一关系词典归类材料行>(&右);
    if (!Q || !R) throw RS::类型不适用;
    if (!有效(Q->身份) || !有效(R->身份)) throw RS::输入不合法;
    std::vector<基础联合节点快照> 保护;
    const auto r = 上下文.语言_->判断词典材料正式归类行保护(Q->身份,R->身份,保护);
    using S = 新接收指代调用状态;
    if (r.状态 == S::资源失败) throw RS::资源失败;
    if (r.状态 == S::前提已变化) throw RS::前提已变化;
    if (r.状态 == S::目标保护未装配) throw RS::依赖未就绪;
    if (r.状态 == S::未找到 || r.状态 == S::材料未就绪) throw RS::范围未完成;
    if (r.状态 != S::已完成 || !r.信息 || 保护.empty()) throw RS::结构不一致;
    上下文.并入(std::move(保护));
    return *r.信息 ? RS::成立 : RS::不成立;
}

RS 判断范围正式分界材料(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.语言_) throw RS::依赖未就绪;
    const auto* R = std::get_if<统一关系消息原文范围>(&左);
    const auto* M = std::get_if<统一关系正式分界材料>(&右);
    if (!R || !M) throw RS::类型不适用;
    if (!有效(R->身份) || !有效(M->身份)) throw RS::输入不合法;
    std::vector<基础联合节点快照> 保护;
    const auto r = 上下文.语言_->判断范围正式分界材料保护(R->身份,M->身份,保护);
    using S = 新接收指代调用状态;
    if (r.状态 == S::资源失败) throw RS::资源失败;
    if (r.状态 == S::前提已变化) throw RS::前提已变化;
    if (r.状态 == S::目标保护未装配) throw RS::依赖未就绪;
    if (r.状态 == S::未找到 || r.状态 == S::材料未就绪) throw RS::范围未完成;
    if (r.状态 != S::已完成 || 保护.empty()) throw RS::结构不一致;
    上下文.并入(std::move(保护));
    if (!r.信息) return RS::目标未知;
    return *r.信息 ? RS::成立 : RS::不成立;
}

RS 判断原消息注册原文范围(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.语言_ || !上下文.语言世界_ || !上下文.分界消息_ || !上下文.外设_ || !上下文.特征值_) throw RS::依赖未就绪;
    const auto* M = std::get_if<统一关系外设消息>(&左);
    const auto* R = std::get_if<统一关系消息原文范围>(&右);
    if (!M || !R) throw RS::类型不适用;
    if (!有效(M->身份) || !有效(R->身份)) throw RS::输入不合法;
    using S = 新语言分界工程状态;
    const auto 核 = [](S s) {
        switch (s) {
        case S::已完成: return;
        case S::未找到: throw RS::身份不存在;
        case S::未初始化: case S::材料未就绪: throw RS::依赖未就绪;
        case S::资源失败: throw RS::资源失败;
        case S::前提已变化: throw RS::前提已变化;
        case S::未支持: throw RS::未支持;
        default: throw RS::类型不适用;
        }
    };
    const auto 定位 = 上下文.语言_->读取材料范围(R->身份);
    核(定位.状态);
    if (!定位.信息) throw RS::范围未完成;
    新语言原文范围关系证据 p;
    const auto 原文 = 上下文.语言_->读取认知原始语言材料({R->身份},定位.信息->定位.所属语言场景,
        *上下文.语言世界_,*上下文.分界消息_,*上下文.特征值_,&p);
    核(原文.状态);
    if (!原文.信息 || !有效(p.原消息) || p.完整保护.empty()) throw RS::范围未完成;
    auto 候选 = 上下文.外设_->读取正式消息关系字段(M->身份,外设消息关系字段::来源);
    if (候选.状态 != RS::已读取) throw 候选.状态;
    const auto* 来源 = 候选.材料 ? std::get_if<统一关系外设消息来源>(&*候选.材料) : nullptr;
    if (!来源 || 候选.保护.empty()) throw RS::范围未完成;
    if (来源->方向 != 1) throw RS::类型不适用;
    上下文.并入(std::move(候选.保护));
    上下文.并入(std::move(p.完整保护));
    return p.原消息 == M->身份 ? RS::成立 : RS::不成立;
}

RS 判断接收语言局部组成(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.语言世界_ || !上下文.语言_ || !上下文.分界消息_) throw RS::依赖未就绪;
    const auto* P = std::get_if<稳定编码>(&左);
    const auto* C = std::get_if<稳定编码>(&右);
    if (!P || !C) throw RS::类型不适用;
    上下文.核存在资格(*P); 上下文.核存在资格(*C);
    std::vector<基础联合节点快照> 保护;
    std::optional<新局部组成信息> 实际;
    using S = 新来源子场景状态;
    const auto 状态 = 上下文.语言世界_->读取接收局部组成保护(*P,*C,实际,保护);
    if (状态 == S::结构不一致) throw RS::结构不一致;
    if (状态 == S::资源失败) throw RS::资源失败;
    if (状态 == S::前提已变化) throw RS::前提已变化;
    if (状态 == S::输入不合法) throw RS::类型不适用;
    if (状态 != S::已存在 || 保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    if (!实际) return RS::目标未知;
    std::vector<基础联合节点快照> 来源保护;
    const auto& src = 实际->来源;
    const auto 来源 = 上下文.语言_->读取接收语言解释定义来源(src.解释定义,*上下文.语言世界_,*上下文.分界消息_,&来源保护);
    using L = 新语言分界工程状态;
    if (来源.状态 == L::资源失败) throw RS::资源失败;
    if (来源.状态 == L::前提已变化) throw RS::前提已变化;
    if (来源.状态 != L::已完成 || !来源.信息 || 来源保护.empty()) throw RS::范围未完成;
    if (来源.信息->接收消息.消息节点 != src.消息 || 来源.信息->内容.来源场景 != 实际->场景 ||
        std::ranges::none_of(来源.信息->内容.句段组,[&](const auto& a){
            return a.起始标量 <= src.起始标量 && src.结束标量 <= a.结束标量;
        })) throw RS::结构不一致;
    上下文.并入(std::move(来源保护));
    return 实际->父 == *P ? RS::成立 : RS::不成立;
}

RS 判断接收语言局部具名特征(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.语言世界_ || !上下文.语言_ || !上下文.分界消息_) throw RS::依赖未就绪;
    const auto* E = std::get_if<稳定编码>(&左);
    const auto* F = std::get_if<统一关系特征实例>(&右);
    if (!E || !F) throw RS::类型不适用;
    if (!有效(*E) || !有效(F->身份)) throw RS::输入不合法;
    上下文.核资格(类型::存在,左);
    上下文.核资格(类型::特征实例,右);
    稳定编码 场景{};
    std::optional<新局部具名特征信息> 命中;
    std::vector<基础联合节点快照> 保护;
    using S = 新来源子场景状态;
    const auto s = 上下文.语言世界_->读取接收局部具名特征保护(*E,场景,命中,保护);
    if (s == S::资源失败) throw RS::资源失败;
    if (s == S::前提已变化) throw RS::前提已变化;
    if (s == S::输入不合法) throw RS::类型不适用;
    if (s != S::已存在 || 保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    if (!命中) return RS::目标未知;
    std::vector<基础联合节点快照> 来源保护;
    const auto& src = 命中->来源;
    const auto 来源 = 上下文.语言_->读取接收语言解释定义来源(src.解释定义,*上下文.语言世界_,*上下文.分界消息_,&来源保护);
    using L = 新语言分界工程状态;
    if (来源.状态 == L::资源失败) throw RS::资源失败;
    if (来源.状态 == L::前提已变化) throw RS::前提已变化;
    if (来源.状态 != L::已完成 || !来源.信息 || 来源保护.empty()) throw RS::范围未完成;
    const auto& 内容 = 来源.信息->内容;
    if (来源.信息->接收消息.消息节点 != src.消息 ||
        std::ranges::none_of(内容.句段组,[&](const auto& a){
            return a.起始标量 <= src.起始标量 && src.结束标量 <= a.结束标量;
        })) throw RS::结构不一致;
    上下文.并入(std::move(来源保护));
    return 命中->特征 == F->身份 ? RS::成立 : RS::不成立;
}

RS 判断接收语言局部对象(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.语言世界_ || !上下文.外设_) throw RS::依赖未就绪;
    const auto* 场景 = std::get_if<统一关系普通场景>(&左);
    const auto* E = std::get_if<稳定编码>(&右);
    if (!场景 || !E) throw RS::类型不适用;
    if (!有效(场景->身份) || !有效(*E)) throw RS::输入不合法;
    上下文.核存在资格(*E);
    稳定编码 M{};
    auto r = 上下文.语言世界_->读取接收局部对象组按场景保护(场景->身份,M);
    using S = 新来源子场景状态;
    switch (r.状态) {
    case S::已存在: break;
    case S::资源失败: throw RS::资源失败;
    case S::前提已变化: throw RS::前提已变化;
    default: throw RS::类型不适用;
    }
    if (!有效(M) || r.完整保护.empty()) throw RS::范围未完成;
    auto 消息 = 上下文.外设_->读取正式消息关系字段(M,外设消息关系字段::来源);
    if (消息.状态 != RS::已读取) throw 消息.状态;
    const auto* 来源 = 消息.材料 ? std::get_if<统一关系外设消息来源>(&*消息.材料) : nullptr;
    if (!来源 || 消息.保护.empty()) throw RS::范围未完成;
    if (来源->方向 != 1) throw RS::类型不适用;
    上下文.并入(std::move(消息.保护));
    上下文.并入(std::move(r.完整保护));
    return std::ranges::find(r.对象组,*E,&新接收局部对象信息::存在) != r.对象组.end()
        ? RS::成立 : RS::不成立;
}

RS 判断语言实例采用概念(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.语言世界_) throw RS::依赖未就绪;
    const auto* E = std::get_if<稳定编码>(&左);
    const auto* C = std::get_if<统一关系存在概念>(&右);
    if (!E || !C) throw RS::类型不适用;
    if (!有效(*E) || !有效(C->身份)) throw RS::输入不合法;
    上下文.核存在资格(*E);
    上下文.核资格(类型::存在概念,参数{*C});
    // 这里只用非保护结果定位场景；实际概念身份从同一保护视图重读。
    const auto 定位 = 上下文.语言世界_->获取概念实例(*E);
    if (!定位 || 定位->种类 != 新自然语言概念实例种类::存在概念) throw RS::未支持;
    auto r = 上下文.语言世界_->读取复制场景(定位->所属场景节点);
    using LS = 新自然语言场景结构比较状态;
    switch (r.状态) {
    case LS::已完成: break;
    case LS::未初始化: throw RS::依赖未就绪;
    case LS::前提已变化: case LS::场景不存在: throw RS::前提已变化;
    case LS::复制内容未支持: throw RS::未支持;
    case LS::资源失败: throw RS::资源失败;
    case LS::结构不一致: throw RS::结构不一致;
    }
    if (!r.信息 || r.完整保护.empty()) throw RS::范围未完成;
    const auto i = std::ranges::find(r.信息->概念实例组,*E,&新自然语言概念实例信息::节点);
    if (i == r.信息->概念实例组.end() || *i != *定位) throw RS::前提已变化;
    const bool 同源 = i->概念节点 == C->身份;
    上下文.并入(std::move(r.完整保护));
    return 同源 ? RS::成立 : RS::不成立;
}

RS 判断词条正式来源场景(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.词_) throw RS::依赖未就绪;
    const auto* W = std::get_if<统一关系名称词条>(&左);
    const auto* 源 = std::get_if<统一关系词条知识来源>(&右);
    const auto* 场景 = 第三 ? std::get_if<统一关系词条场景材料>(第三) : nullptr;
    if (!第三) throw RS::未绑定;
    if (!W || !源 || !场景) throw RS::类型不适用;
    if (!有效(W->身份) || !有效(源->身份) || !有效(场景->身份) || !有效(场景->参照词条))
        throw RS::输入不合法;
    const auto 读词 = [&](稳定编码 id) {
        auto r = 上下文.词_->读取词条保护(id);
        using WS = 新词条保护状态;
        switch (r.状态) {
        case WS::已读取: break;
        case WS::未找到: throw RS::身份不存在;
        case WS::输入拒绝: throw RS::类型不适用;
        case WS::前提已变化: throw RS::前提已变化;
        case WS::资源失败: throw RS::资源失败;
        }
        if (!r.信息 || r.信息->节点 != id || r.完整保护.empty()) throw RS::范围未完成;
        const auto marker = std::ranges::find_if(r.完整保护,[&](const auto& x){ return x.结构.节点.编码 == id; });
        if (marker == r.完整保护.end()) throw RS::范围未完成;
        auto decode = 上下文.词_->解码词条快照(*marker);
        if (decode.状态 == 新词条快照解码状态::未初始化) throw RS::依赖未就绪;
        if (decode.状态 != 新词条快照解码状态::已解码 || !decode.信息
            || decode.信息->词条.节点 != id) throw RS::结构不一致;
        上下文.并入(std::move(r.完整保护));
        return std::move(*decode.信息);
    };
    const auto 实际 = 读词(W->身份);
    const auto 场景参照 = 场景->参照词条 == W->身份 ? 实际 : 读词(场景->参照词条);
    if (!场景参照.挂接 || 场景参照.挂接->场景 != 场景->身份) throw RS::输入不合法;
    const auto read = 上下文.词_->取得语言服务().读取知识先天来源保护(源->身份);
    using LS = 新语言知识来源保护状态;
    switch (read.状态) {
    case LS::已读取: break;
    case LS::来源不存在: throw RS::身份不存在;
    case LS::尚未初始化: throw RS::依赖未就绪;
    case LS::输入拒绝: throw RS::类型不适用;
    case LS::前提已变化: throw RS::前提已变化;
    case LS::资源失败: throw RS::资源失败;
    }
    if (!read.信息 || read.信息->节点 != 源->身份 || read.完整保护.empty()) throw RS::范围未完成;
    if (read.信息->语言节点 != 实际.词条.语言节点) throw RS::类型不适用;
    上下文.并入(read.完整保护);
    const auto scene = 全局基础数据集.查询节点组完整结构({场景->身份});
    if (scene.状态 == BS::资源失败) throw RS::资源失败;
    if (scene.状态 != BS::已完成 || scene.节点组.size() != 1 || !scene.节点组.front().快照)
        throw RS::前提已变化;
    上下文.并入({*scene.节点组.front().快照});
    if (!实际.词条.创建来源节点 || !实际.挂接) return RS::目标未知;
    return *实际.词条.创建来源节点 == 源->身份 && 实际.挂接->场景 == 场景->身份
        ? RS::成立 : RS::不成立;
}

RS 判断正式词条特征成员(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.词_) throw RS::依赖未就绪;
    const auto* W = std::get_if<统一关系名称词条>(&左);
    const auto* F = std::get_if<统一关系特征实例>(&右);
    if (!W || !F) throw RS::类型不适用;
    if (!有效(W->身份) || !有效(F->身份)) throw RS::输入不合法;
    auto r = 上下文.词_->读取词条保护(W->身份);
    using WS = 新词条保护状态;
    switch (r.状态) {
    case WS::已读取: break;
    case WS::未找到: throw RS::身份不存在;
    case WS::输入拒绝: throw RS::类型不适用;
    case WS::前提已变化: throw RS::前提已变化;
    case WS::资源失败: throw RS::资源失败;
    }
    if (!r.信息 || r.信息->节点 != W->身份 || r.完整保护.empty()) throw RS::范围未完成;
    const auto snap = std::ranges::find_if(r.完整保护,[&](const auto& n){ return n.结构.节点.编码 == W->身份; });
    if (snap == r.完整保护.end()) throw RS::范围未完成;
    const auto decoded = 上下文.词_->解码词条快照(*snap);
    using DS = 新词条快照解码状态;
    if (decoded.状态 == DS::未初始化) throw RS::依赖未就绪;
    if (decoded.状态 != DS::已解码 || !decoded.信息
        || decoded.信息->词条.节点 != W->身份) throw RS::结构不一致;
    上下文.核资格(类型::特征实例,参数{*F});
    bool found = false;
    if (decoded.信息->挂接) {
        for (const auto member : decoded.信息->挂接->特征节点组) {
            上下文.核资格(类型::特征实例,参数{统一关系特征实例{member}},true);
            if (member == F->身份) found = true;
        }
    }
    上下文.并入(std::move(r.完整保护));
    return found ? RS::成立 : RS::不成立;
}

RS 判断语言登记与词面(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.词_) throw RS::依赖未就绪;
    const auto* L = std::get_if<统一关系语言节点>(&左);
    if (!L) throw RS::类型不适用;
    if (!有效(L->身份)) throw RS::输入不合法;
    if (口 == 登记判断读口::语言正式登记键) {
        const auto* 键 = std::get_if<统一关系语言登记键>(&右);
        if (!键) throw RS::类型不适用;
        if (!新_语言类::严格UTF8字节串有效(键->文本)) throw RS::输入不合法;
        using S = 新语言查询状态;
        std::vector<基础联合节点快照> 保护;
        bool 匹配 = false;
        switch (上下文.词_->取得语言服务().判断语言登记键保护(L->身份,键->文本,匹配,保护)) {
        case S::已找到: break;
        case S::未找到: throw RS::身份不存在;
        case S::输入不合法: throw RS::类型不适用;
        case S::资源失败: throw RS::资源失败;
        default: throw RS::结构不一致;
        }
        if (保护.empty()) throw RS::范围未完成;
        上下文.并入(std::move(保护));
        return 匹配 ? RS::成立 : RS::不成立;
    }
    const auto* W = std::get_if<统一关系名称词条>(&右);
    const auto* 文 = 第三 ? std::get_if<统一关系规范词面>(第三) : nullptr;
    if (!W || !文) throw RS::类型不适用;
    if (!有效(W->身份) || !新_语言类::严格UTF8字节串有效(文->文本)) throw RS::输入不合法;
    using S = 新词条保护状态;
    const auto 核状态 = [](S s) {
        switch (s) {
        case S::已读取: case S::未找到: return;
        case S::前提已变化: throw RS::前提已变化;
        case S::资源失败: throw RS::资源失败;
        case S::输入拒绝: throw RS::类型不适用;
        default: throw RS::结构不一致;
        }
    };
    auto 词 = 上下文.词_->读取词条保护(W->身份);
    核状态(词.状态);
    if (词.状态 == S::未找到) throw RS::身份不存在;
    if (!词.信息 || 词.信息->节点 != W->身份 || 词.完整保护.empty()) throw RS::范围未完成;
    auto 同语言索引 = 上下文.词_->按规范化词面查询保护(L->身份,词.信息->规范化合同节点,文->文本);
    核状态(同语言索引.状态);
    if (同语言索引.完整保护.empty() || (同语言索引.状态 == S::已读取 && !同语言索引.信息))
        throw RS::范围未完成;
    上下文.并入(std::move(词.完整保护));
    上下文.并入(std::move(同语言索引.完整保护));
    return 同语言索引.信息 && 同语言索引.信息->节点 == W->身份 ? RS::成立 : RS::不成立;
}

RS 判断解释定义正式采用(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.语言_ || !上下文.语言世界_ || !上下文.分界消息_) throw RS::依赖未就绪;
    const auto* I = std::get_if<统一关系接收解释定义>(&左);
    const auto* H = std::get_if<统一关系所采用篇章>(&右);
    if (!I || !H) throw RS::类型不适用;
    if (!有效(I->身份) || !有效(H->身份)) throw RS::输入不合法;
    std::optional<稳定编码> 采用;
    std::vector<基础联合节点快照> 保护;
    const auto r = 上下文.语言_->读取接收语言解释定义来源(I->身份,*上下文.语言世界_,*上下文.分界消息_,&保护,&采用);
    using S = 新语言分界工程状态;
    if (r.状态 == S::未初始化) throw RS::依赖未就绪;
    if (r.状态 == S::资源失败) throw RS::资源失败;
    if (r.状态 == S::前提已变化) throw RS::前提已变化;
    if (r.状态 == S::输入拒绝) throw RS::类型不适用;
    if (r.状态 == S::未找到 || r.状态 == S::材料未就绪) throw RS::范围未完成;
    if (r.状态 != S::已完成 || !r.信息 || 保护.empty()) throw RS::结构不一致;
    上下文.并入(std::move(保护));
    // 只使用显式篇章采用身份；现代含义仅同来源并不证明采用这条解释。
    if (!采用 || *采用 != H->身份) return RS::目标未知;
    return RS::成立;
}

RS 判断接收解释来源(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.外设_ || !上下文.语言_ || !上下文.语言世界_ || !上下文.分界消息_) throw RS::依赖未就绪;
    const auto* M = std::get_if<统一关系外设消息>(&左);
    const auto* I = std::get_if<统一关系接收解释定义>(&右);
    if (!M || !I) throw RS::类型不适用;
    if (!有效(M->身份) || !有效(I->身份)) throw RS::输入不合法;
    const auto 取消息 = [&](稳定编码 id) {
        using E = 新外设事实状态;
        auto m = 上下文.外设_->读取消息保护(id);
        if (m.状态 == E::资源失败) throw RS::资源失败;
        if (m.状态 == E::未初始化) throw RS::依赖未就绪;
        if (m.状态 != E::已完成 || !m.消息 || m.完整保护.empty()) throw RS::范围未完成;
        if (m.消息->来源.方向 != 新外设消息方向::接收) throw RS::类型不适用;
        上下文.并入(std::move(m.完整保护));
        return *m.消息;
    };
    (void)取消息(M->身份);
    std::vector<基础联合节点快照> 保护;
    const auto r = 上下文.语言_->读取接收语言解释定义来源(I->身份,*上下文.语言世界_,*上下文.分界消息_,&保护);
    using S = 新语言分界工程状态;
    if (r.状态 == S::未初始化) throw RS::依赖未就绪;
    if (r.状态 == S::资源失败) throw RS::资源失败;
    if (r.状态 == S::前提已变化) throw RS::前提已变化;
    if (r.状态 == S::输入拒绝) throw RS::类型不适用;
    if (r.状态 == S::未找到 || r.状态 == S::材料未就绪) throw RS::范围未完成;
    if (r.状态 != S::已完成 || !r.信息 || 保护.empty()) throw RS::结构不一致;
    const auto& 来源 = r.信息->接收消息;
    const auto 实际 = 取消息(来源.消息节点);
    if (实际.来源 != 来源.来源 || 实际.UTF8正文 != 来源.UTF8正文 ||
        实际.窗口节点 != 来源.窗口节点 || 实际.场景节点 != 来源.场景节点) throw RS::前提已变化;
    上下文.并入(std::move(保护));
    return 实际.消息节点 == M->身份 ? RS::成立 : RS::不成立;
}

RS 判断正式原提问所求(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.外设_ || !上下文.语言_) throw RS::依赖未就绪;
    const auto* q = std::get_if<统一关系正式问题>(&左);
    const auto* h = std::get_if<统一关系正式问题所求>(&右);
    if (!q || !h) throw RS::类型不适用;
    if (!有效(q->身份) || !有效(h->身份)) throw RS::输入不合法;
    const auto 读原所求 = [&](稳定编码 Q) {
        新正式发送原提问信息 Send{};
        稳定编码 H{};
        std::vector<基础联合节点快照> 保护;
        using S = 新正式发送原提问状态;
        const auto r = 上下文.语言_->读取原提问所求项保护(Q,h->身份,Send,H,保护);
        if (r == S::资源失败) throw RS::资源失败;
        if (r == S::前提已变化) throw RS::前提已变化;
        if (r == S::未找到) throw RS::范围未完成;
        if (r == S::范围未支持) throw RS::未支持;
        if (r == S::输入拒绝) throw RS::类型不适用;
        if (r != S::已完成 || !有效(Send.发送M) || !有效(H) || 保护.empty()) throw RS::结构不一致;
        auto m = 上下文.外设_->读取消息保护(Send.发送M);
        using E = 新外设事实状态;
        if (m.状态 == E::资源失败) throw RS::资源失败;
        if (m.状态 == E::未初始化) throw RS::依赖未就绪;
        if (m.状态 != E::已完成 || !m.消息 || m.完整保护.empty()) throw RS::范围未完成;
        if (m.消息->来源.方向 != 新外设消息方向::发送 || m.消息->场景节点 != Send.外设场景 ||
            m.消息->窗口节点 != Send.外设窗口 || m.消息->对应输出消息节点 != Send.对应O ||
            m.消息->正式记录时间.纳秒 != Send.发送UTC || m.消息->UTF8正文 != Send.原提问.候选话语原文)
            throw RS::前提已变化;
        上下文.并入(std::move(m.完整保护));
        上下文.并入(std::move(保护));
        return H;
    };
    return 读原所求(q->身份) == h->身份 ? RS::成立 : RS::不成立;
}

RS 判断原答复前版(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.外设_ || !上下文.语言_) throw RS::依赖未就绪;
    const auto* N = std::get_if<统一关系外设消息>(&左);
    const auto* O = std::get_if<统一关系外设消息>(&右);
    if (!N || !O) throw RS::类型不适用;
    if (!有效(N->身份) || !有效(O->身份)) throw RS::输入不合法;
    const auto 核接收 = [&](稳定编码 id) {
        auto r = 上下文.外设_->读取消息保护(id);
        using E = 新外设事实状态;
        if (r.状态 == E::资源失败) throw RS::资源失败;
        if (r.状态 == E::未初始化) throw RS::依赖未就绪;
        if (r.状态 != E::已完成 || !r.消息 || r.完整保护.empty()) throw RS::范围未完成;
        if (r.消息->来源.方向 != 新外设消息方向::接收) throw RS::类型不适用;
        上下文.并入(std::move(r.完整保护));
        return *r.消息;
    };
    const auto 新消息 = 核接收(N->身份);
    const auto 旧消息 = 核接收(O->身份);
    std::vector<基础联合节点快照> 保护;
    const auto r = 上下文.语言_->判断原答复前版保护(N->身份,O->身份,保护);
    using S = 新接收指代调用状态;
    if (r.状态 == S::资源失败) throw RS::资源失败;
    if (r.状态 == S::前提已变化) throw RS::前提已变化;
    if (r.状态 == S::未找到 || r.状态 == S::材料未就绪) throw RS::范围未完成;
    if (r.状态 == S::目标保护未装配) throw RS::依赖未就绪;
    if (r.状态 != S::已完成) throw RS::结构不一致;
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    if (!r.信息) return RS::目标未知;
    if (*r.信息 && (新消息.场景节点 != 旧消息.场景节点 ||
        新消息.窗口节点 != 旧消息.窗口节点)) throw RS::结构不一致;
    return *r.信息 ? RS::成立 : RS::不成立;
}

RS 判断正式指代原概念(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.语言_ || !上下文.语言世界_ || !上下文.分界消息_ || !上下文.名称_) throw RS::依赖未就绪;
    const auto* P = std::get_if<统一关系指代出现>(&左);
    const auto* C = std::get_if<统一关系指代概念>(&右);
    if (!P || !C) throw RS::类型不适用;
    if (!有效(P->身份) || !有效(C->身份)) throw RS::输入不合法;
    std::vector<基础联合节点快照> 保护;
    const auto 原 = 上下文.语言_->读取正式指代实例原概念保护(P->身份,*上下文.语言世界_,*上下文.分界消息_,保护);
    using S = 新接收指代调用状态;
    if (原.状态 == S::资源失败) throw RS::资源失败;
    if (原.状态 == S::前提已变化) throw RS::前提已变化;
    if (原.状态 == S::目标保护未装配) throw RS::依赖未就绪;
    if (原.状态 == S::未找到 || 原.状态 == S::材料未就绪) throw RS::范围未完成;
    if (原.状态 != S::已完成 || !原.信息 || 保护.empty()) throw RS::结构不一致;
    上下文.并入(std::move(保护));
    // 名称读口只核候选的正式概念身份；原采用概念仍由保存定义确定。
    const auto 候选 = 判断概念名称(上下文, {登记判断读口::指代概念名称,右,
        参数{统一关系名称词条{原.信息->second}},nullptr,nullptr});
    if (候选 != RS::成立 && 候选 != RS::不成立) return RS::目标未知;
    return 原.信息->first == C->身份 ? RS::成立 : RS::不成立;
}

RS 判断正式指代所指(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.语言_ || !上下文.语言世界_ || !上下文.分界消息_) throw RS::依赖未就绪;
    const auto* p = std::get_if<统一关系指代出现>(&左);
    const auto* v = std::get_if<统一关系指代所指>(&右);
    if (!p || !v) throw RS::类型不适用;
    if (!有效(p->身份)) throw RS::输入不合法;
    std::vector<基础联合节点快照> 保护;
    const auto r = 上下文.语言_->判断正式指代实例所指保护(p->身份,v->值,*上下文.语言世界_,*上下文.分界消息_,保护);
    using S = 新接收指代调用状态;
    switch (r.状态) {
    case S::已完成: break;
    case S::资源失败: throw RS::资源失败;
    case S::前提已变化: case S::引用失效: throw RS::前提已变化;
    case S::目标保护未装配: throw RS::依赖未就绪;
    case S::未找到: case S::材料未就绪: throw RS::范围未完成;
    case S::输入拒绝: throw RS::类型不适用;
    default: throw RS::结构不一致;
    }
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    if (!r.信息) return RS::目标未知;
    return *r.信息 ? RS::成立 : RS::不成立;
}

RS 判断发送与原问题(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.外设_ || !上下文.语言_) throw RS::依赖未就绪;
    const auto* m = std::get_if<统一关系外设消息>(&左);
    const auto* q = std::get_if<统一关系正式问题>(&右);
    if (!m || !q) throw RS::类型不适用;
    if (!有效(m->身份) || !有效(q->身份)) throw RS::输入不合法;
    using E = 新外设事实状态;
    const auto 核消息 = [&](新外设消息保护结果 r) {
        switch (r.状态) {
        case E::已完成: break;
        case E::资源失败: throw RS::资源失败;
        case E::未初始化: throw RS::依赖未就绪;
        case E::未就绪: throw RS::范围未完成;
        case E::未找到: throw RS::身份不存在;
        case E::入口拒绝: throw RS::类型不适用;
        default: throw RS::结构不一致;
        }
        if (!r.消息 || r.完整保护.empty()) throw RS::范围未完成;
        上下文.并入(std::move(r.完整保护));
        return std::move(*r.消息);
    };
    const auto 核问题 = [&](稳定编码 id) {
        auto q读 = 全局基础数据集.查询节点组完整结构({id});
        if (q读.状态 != BS::已完成) 读失败(q读.状态);
        if (q读.节点组.size() != 1) throw RS::范围未完成;
        if (!q读.节点组.front().快照) throw RS::身份不存在;
        const auto Q = 上下文.语言_->读取问题(id);
        if (!Q || Q->问题节点 != id) throw RS::类型不适用;
        上下文.并入({std::move(*q读.节点组.front().快照)});
    };
    const auto 消息 = 核消息(上下文.外设_->读取消息保护(m->身份));
    核问题(q->身份);
    if (口 == 登记判断读口::消息对应原问题) {
        // 这里读消息记录自己的直接问题字段，不从回复链转借另一个问题。
        if (!消息.关联问题) return RS::目标未知;
        if (消息.来源.方向 != 新外设消息方向::输出) throw RS::结构不一致;
        if (*消息.关联问题 != q->身份) 核问题(*消息.关联问题);
        const auto 原输出 = 核消息(上下文.外设_->读取关联问题输出保护(*消息.关联问题));
        if (原输出.消息节点 != 消息.消息节点 || 原输出.窗口节点 != 消息.窗口节点 ||
            原输出.场景节点 != 消息.场景节点) throw RS::前提已变化;
        return *消息.关联问题 == q->身份 ? RS::成立 : RS::不成立;
    }
    if (消息.来源.方向 != 新外设消息方向::发送) throw RS::类型不适用;
    std::optional<新正式发送原提问答复读据> 依据;
    const auto 原提问 = 上下文.语言_->读取正式发送原提问(m->身份,&依据);
    using S = 新正式发送原提问状态;
    switch (原提问.状态) {
    case S::已完成: break;
    case S::资源失败: throw RS::资源失败;
    case S::前提已变化: throw RS::前提已变化;
    case S::未找到: throw RS::范围未完成;
    case S::范围未支持: throw RS::未支持;
    case S::输入拒绝: throw RS::类型不适用;
    default: throw RS::结构不一致;
    }
    if (!原提问.信息 || !依据 || !有效(依据->原问题) || 依据->完整保护.empty())
        throw RS::范围未完成;
    const auto& a = *原提问.信息;
    if (a.发送M != 消息.消息节点 || a.外设场景 != 消息.场景节点 ||
        a.外设窗口 != 消息.窗口节点 || a.对应O != 消息.对应输出消息节点)
        throw RS::前提已变化;
    const auto 输出 = 核消息(上下文.外设_->读取消息保护(a.对应O));
    if (输出.来源.方向 != 新外设消息方向::输出 ||
        输出.窗口节点 != 消息.窗口节点 || 输出.场景节点 != 消息.场景节点 ||
        (输出.关联问题 && *输出.关联问题 != 依据->原问题))
        throw RS::结构不一致;
    上下文.并入(std::move(依据->完整保护));
    return 依据->原问题 == q->身份 ? RS::成立 : RS::不成立;
}

统一关系处理结果 判断词典材料词头来源(关系求值& 求值, const 统一关系使用& 使用,
    std::vector<基础联合节点快照>& 定义读据, bool 判断, std::optional<std::int64_t> 待补位,
    const 新_模拟世界类*, const 词典材料类* 正式词典材料) {
    if (!正式词典材料 || !求值.语言_) return {RS::依赖未就绪};
    if (!判断 || 待补位) return {RS::未支持};
    const 统一关系词典材料* Q = nullptr;
    const 统一关系可信词头来源* W = nullptr;
    for (const auto& b : 使用.外参) {
        if (b.逻辑位置 == 0 && !Q) { Q = std::get_if<统一关系词典材料>(&b.值); if (!Q) return {RS::类型不适用}; }
        else if (b.逻辑位置 == 1 && !W) { W = std::get_if<统一关系可信词头来源>(&b.值); if (!W) return {RS::类型不适用}; }
        else return {RS::输入不合法};
    }
    if (!Q || !W) return {RS::未绑定};
    if (!有效(Q->身份) || !有效(W->身份)) return {RS::输入不合法};
    using B = 基础结构操作状态;
    const auto 取证 = [&](const std::vector<稳定编码>& ids) {
        auto 批 = 全局基础数据集.查询节点组完整结构(ids);
        if (批.状态 == B::资源失败) throw RS::资源失败;
        if (批.状态 != B::已完成 || 批.节点组.size() != ids.size()) throw RS::范围未完成;
        std::vector<基础联合节点快照> 证据;
        for (auto& n : 批.节点组) {
            if (!n.快照) throw RS::范围未完成;
            证据.push_back(std::move(*n.快照));
        }
        return 证据;
    };
    求值.并入(std::move(定义读据));
    求值.并入(取证({Q->身份,W->身份}));
    const auto 读材料 = [&]() {
        auto r = 正式词典材料->读取材料(Q->身份);
        using T = 新词典材料操作状态;
        if (r.状态 == T::资源失败) throw RS::资源失败;
        if (r.状态 == T::未装配) throw RS::依赖未就绪;
        if (r.状态 != T::已完成 || !r.信息 || r.信息->节点 != Q->身份) throw RS::范围未完成;
        return std::move(*r.信息);
    };
    const auto 首 = 读材料();
    std::set<稳定编码> ids{首.内部组织,首.内部词典来源,首.释义语言,首.查询键.词条语言,首.查询键.规范化合同};
    for (const auto& x : 首.义项组) { ids.insert(x.节点); ids.insert(x.正文材料); }
    if (std::ranges::any_of(ids,[](稳定编码 n){return !有效(n);})) return {RS::结构不一致};
    求值.并入(取证({ids.begin(),ids.end()}));
    const auto 复 = 读材料();
    if (复.查询键 != 首.查询键 || 复.外设来源 != 首.外设来源 ||
        复.内部组织 != 首.内部组织 || 复.内部词典来源 != 首.内部词典来源 || 复.释义语言 != 首.释义语言 ||
        复.可信批次标识 != 首.可信批次标识 || 复.原包标识 != 首.原包标识 || 复.义项组.size() != 首.义项组.size())
        return {RS::前提已变化};
    for (std::size_t i=0; i<首.义项组.size(); ++i) {
        const auto& a = 首.义项组[i]; const auto& b = 复.义项组[i];
        if (a.节点 != b.节点 || a.所属材料 != Q->身份 || b.所属材料 != Q->身份 ||
            a.正文材料 != b.正文材料 || a.序号 != b.序号 || a.外设消息标识 != b.外设消息标识 ||
            a.内容 != b.内容) return {RS::前提已变化};
    }
    const auto 头 = 求值.语言_->读取可信词头来源(W->身份);
    using L = 新语言分界工程状态;
    if (头.状态 == L::资源失败) return {RS::资源失败};
    if (头.状态 == L::未初始化) return {RS::依赖未就绪};
    if (头.状态 != L::已完成 || !头.信息 || 头.信息->节点 != W->身份) return {RS::范围未完成};
    求值.并入(取证({Q->身份,W->身份}));
    const auto& h = 头.信息->定义;
    // 只用同一发布批次、原包、语种、规范化合同和实际原记录键，不凭词面相同认同源。
    const bool 范围同源 = h.语言节点 == 首.查询键.词条语言 && h.规范化合同 == 首.查询键.规范化合同 &&
        h.批次 == 首.可信批次标识 && h.原包 == 首.原包标识 && h.语种 == 首.查询键.源语种;
    const bool 同源 = 范围同源 && !首.义项组.empty() && std::ranges::all_of(首.义项组,[&](const auto& x){
        return x.内容.词头语种 == h.语种 &&
            std::ranges::find(h.记录键组,x.内容.记录键) != h.记录键组.end();
    });
    auto 终 = 求值.读据();
    核验正式读据(终);
    std::vector<行> 见证;
    if (同源) 见证.push_back(使用.外参);
    return {同源 ? RS::成立 : 首.义项组.empty() && 范围同源 ? RS::目标未知 : RS::不成立,
        {},std::move(见证),std::move(终),使用};
}

} // namespace 海中鱼巣::关系处理内部
