#include "关系处理服务.特征.h"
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

#include <algorithm>
#include <array>
#include <map>
#include <new>
#include <stdexcept>
#include <tuple>

namespace 海中鱼巣::关系处理内部 {

RS 判断准确UTF8枚举准入(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* FC = std::get_if<统一关系特征概念>(&左);
    const auto* 候选 = std::get_if<统一关系特征值材料节点>(&右);
    if (!FC || !候选) throw RS::类型不适用;
    if (!有效(FC->身份) || !有效(候选->身份)) throw RS::输入不合法;
    if (!上下文.特征值_) throw RS::依赖未就绪;
    auto 定义读 = 上下文.特征_.读取关系特征概念定义保护(FC->身份);
    if (定义读.前提已变化) throw RS::前提已变化;
    if (定义读.状态 != BS::已完成) 读失败(定义读.状态);
    if (!定义读.信息 || 定义读.预期节点组.empty()) throw RS::范围未完成;
    const auto& 定义 = 定义读.信息->定义;
    if (定义.材料类型 != 特征概念材料物理类型::UTF8字符串
        || 定义.比较规则 != 特征概念比较规则::完整材料精确) throw RS::未支持;
    const auto* 允许 = std::get_if<std::vector<稳定编码>>(&定义.值域);
    if (!允许) throw RS::未支持;
    const auto 格式 = 上下文.特征值_->读取快照解码结构();
    if (!格式) throw RS::依赖未就绪;
    if (候选->身份 == 格式->特征值类型节点) throw RS::类型不适用;
    auto 查询 = *允许;
    查询.push_back(候选->身份);
    查询.push_back(格式->特征值类型节点);
    std::ranges::sort(查询,{},&稳定编码::值);
    查询.erase(std::unique(查询.begin(),查询.end()),查询.end());
    auto 联合 = 全局基础数据集.查询节点组完整结构(查询);
    if (联合.状态 != BS::已完成) 读失败(联合.状态);
    if (联合.节点组.size() != 查询.size()) throw RS::范围未完成;
    std::vector<基础联合节点快照> 保护;
    for (auto& 项 : 联合.节点组) {
        const bool 是域成员 = std::ranges::find(*允许,项.查询节点) != 允许->end();
        if (!项.快照) {
            if (是域成员 || 项.查询节点 == 格式->特征值类型节点) throw RS::结构不一致;
            throw RS::身份不存在;
        }
        if (项.查询节点 != 格式->特征值类型节点 || 是域成员) {
            const auto v = 新_特征值类::解码特征值快照(项.快照->结构,*格式);
            if (v.状态 == 新特征值快照解码状态::结构不可解码) throw RS::结构不一致;
            if (v.状态 != 新特征值快照解码状态::已解码 || !v.信息
                || v.信息->物理类型 != 材料物理类型::UTF8字符串
                || !std::holds_alternative<std::string>(v.信息->材料)) {
                if (是域成员) throw RS::结构不一致;
                throw RS::类型不适用;
            }
        }
        保护.push_back(std::move(*项.快照));
    }
    上下文.并入(std::move(定义读.预期节点组));
    上下文.并入(std::move(保护));
    // 普通完整材料枚举与开放 I64 已知集不同：只对完整有限域裁定不命中。
    return std::ranges::find(*允许,候选->身份) != 允许->end() ? RS::成立 : RS::不成立;
}

RS 判断UTF8材料内容(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* 材料 = std::get_if<统一关系特征值材料节点>(&左);
    const auto* 内容 = std::get_if<统一关系UTF8值材料>(&右);
    if (!材料 || !内容) throw RS::类型不适用;
    if (!有效(材料->身份)) throw RS::输入不合法;
    if (!上下文.特征值_) throw RS::依赖未就绪;
    const auto 格式 = 上下文.特征值_->读取快照解码结构();
    if (!格式) throw RS::依赖未就绪;
    // 一次取得完整载体和正式类型，并交还材料 owner 解码原始字段。
    if (材料->身份 == 格式->特征值类型节点) throw RS::类型不适用;
    auto 读 = 全局基础数据集.查询节点组完整结构({材料->身份,格式->特征值类型节点});
    if (读.状态 != 基础结构操作状态::已完成) 读失败(读.状态);
    // 联合读取按身份排序，不能把返回顺序当作输入角色顺序。
    const auto 载体 = std::ranges::find(读.节点组,材料->身份,&基础联合节点读取项::查询节点);
    const auto 类标 = std::ranges::find(读.节点组,格式->特征值类型节点,&基础联合节点读取项::查询节点);
    if (载体 == 读.节点组.end() || 类标 == 读.节点组.end() || !类标->快照)
        throw RS::结构不一致;
    if (!载体->快照) throw RS::身份不存在;
    const auto 解码 = 新_特征值类::解码特征值快照(载体->快照->结构,*格式);
    if (解码.状态 == 新特征值快照解码状态::非本类节点) throw RS::类型不适用;
    if (解码.状态 != 新特征值快照解码状态::已解码 || !解码.信息) throw RS::结构不一致;
    if (解码.信息->物理类型 != 材料物理类型::UTF8字符串) throw RS::类型不适用;
    const auto* 文本 = std::get_if<std::string>(&解码.信息->材料);
    if (!文本) throw RS::结构不一致;
    上下文.并入({std::move(*载体->快照),std::move(*类标->快照)});
    return *文本 == 内容->文本 ? RS::成立 : RS::不成立;
}

RS 判断已知I64有序二次比较(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* rule = std::get_if<统一关系比较规则材料>(&左);
    const auto* reference = std::get_if<统一关系状态冻结准确材料>(&右);
    const auto* target = 第三 ? std::get_if<统一关系状态冻结准确材料>(第三) : nullptr;
    const auto* expected = 第四 ? std::get_if<统一关系带单位I64>(第四) : nullptr;
    if (!rule || !reference || !target || !expected) throw RS::类型不适用;
    if (!有效(reference->身份) || !有效(target->身份) || !有效(expected->单位)) throw RS::输入不合法;
    if (rule->编号 != static_cast<std::int64_t>(特征概念比较规则::I64数值)) throw RS::未支持;
    if (!上下文.状态_) throw RS::依赖未就绪;
    const auto 取状态 = [&](稳定编码 id) {
        auto r = 上下文.状态_->读取状态关系字段保护(id);
        if (r.状态 != BS::已完成) 读失败(r.状态);
        if (!r.信息 || r.信息->节点 != id || r.保护.empty()) throw RS::范围未完成;
        上下文.并入(std::move(r.保护));
        return *r.信息;
    };
    const auto a = 取状态(reference->身份), b = 取状态(target->身份);
    const auto 取定义 = [&](稳定编码 id) {
        auto r = 上下文.特征_.读取关系特征概念定义保护(id);
        if (r.前提已变化) throw RS::前提已变化;
        if (r.状态 != BS::已完成) 读失败(r.状态);
        if (!r.信息 || r.预期节点组.empty()) throw RS::范围未完成;
        上下文.并入(std::move(r.预期节点组));
        return *r.信息;
    };
    const auto ac = 取定义(a.特征类型概念节点), bc = 取定义(b.特征类型概念节点);
    if (!有效(ac.类型根) || ac.类型根 != bc.类型根) throw RS::类型不适用;
    const auto root = 取定义(ac.类型根);
    if (static_cast<std::int64_t>(root.定义.比较规则) != rule->编号) throw RS::类型不适用;
    if (!root.定义.单位 || ac.定义.单位 != root.定义.单位 || bc.定义.单位 != root.定义.单位
        || expected->单位 != *root.定义.单位) throw RS::单位不适用;
    if (!a.固定准确值 || !b.固定准确值) return RS::当前值未知;
    if (!std::holds_alternative<std::int64_t>(*a.固定准确值)
        || !std::holds_alternative<std::int64_t>(*b.固定准确值)) throw RS::类型不适用;
    // 参照是比较器左输入，目标是右输入；不翻转既有有向差值合同。
    const auto result = 上下文.特征_.按概念比较特征值(ac.类型根,*a.固定准确值,*b.固定准确值);
    switch (result.状态) {
    case 新特征比较状态::已完成: break;
    case 新特征比较状态::资源失败: throw RS::资源失败;
    case 新特征比较状态::前提已变化: throw RS::前提已变化;
    case 新特征比较状态::单位不相容: throw RS::单位不适用;
    case 新特征比较状态::规则不支持: throw RS::未支持;
    case 新特征比较状态::值不存在: return RS::当前值未知;
    case 新特征比较状态::材料类型不相容: case 新特征比较状态::概念不相容: throw RS::类型不适用;
    default: throw RS::结构不一致;
    }
    if (result.数值类型 != 新特征比较数值类型::有向差值 || !result.比较值)
        throw RS::结构不一致;
    return *result.比较值 == expected->数值 ? RS::成立 : RS::不成立;
}

RS 判断二次特征定义域(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.二次定义_) throw RS::依赖未就绪;
    const auto* C = std::get_if<统一关系二次特征定义>(&左);
    if (!C) throw RS::类型不适用;
    if (!有效(C->身份)) throw RS::输入不合法;
    auto r = 上下文.二次定义_->读取二次特征定义保护(C->身份);
    if (r.前提已变化) throw RS::前提已变化;
    if (r.状态 != BS::已完成) 读失败(r.状态);
    if (!r.信息 || r.预期节点组.empty() || r.信息->节点 != C->身份) throw RS::范围未完成;
    上下文.并入(std::move(r.预期节点组));
    if (口 == 登记判断读口::二次定义输入范围) {
        const auto* 位置 = std::get_if<统一关系二次特征输入位置>(&右);
        const auto* 范围 = 第三 ? std::get_if<统一关系二次特征输入范围>(第三) : nullptr;
        if (!第三) throw RS::未绑定;
        if (!位置 || !范围) throw RS::类型不适用;
        if (位置->顺位 < 0
            || 位置->角色 < static_cast<std::int64_t>(二次特征输入角色::左输入)
            || 位置->角色 > static_cast<std::int64_t>(二次特征输入角色::目标变化)
            || 范围->来源 < static_cast<std::int64_t>(二次特征输入来源种类::特征准确值)
            || 范围->来源 > static_cast<std::int64_t>(二次特征输入来源种类::语言比较端点)
            || (范围->类型 && !有效(*范围->类型))) throw RS::输入不合法;
        if (范围->类型) 上下文.核资格(类型::正式特征类型,统一关系正式特征类型{*范围->类型});
        const auto& 组 = r.信息->输入定义组;
        const auto it = std::ranges::find(组,位置->顺位,&二次特征概念输入定义::顺序);
        return it != 组.end() && static_cast<std::int64_t>(it->角色) == 位置->角色
            && static_cast<std::int64_t>(it->来源种类) == 范围->来源 && it->特征类型概念节点 == 范围->类型
            ? RS::成立 : RS::不成立;
    }
    const auto* 范围 = std::get_if<统一关系二次特征I64结果域>(&右);
    if (!范围) throw RS::类型不适用;
    if ((范围->单位 && !有效(*范围->单位)) || 范围->闭区间.empty() || 范围->域解释.empty()
        || std::ranges::any_of(范围->闭区间,[](const auto& i){return i.first > i.second;})
        || std::ranges::any_of(范围->域解释,[](std::int64_t v){
            return v < static_cast<std::int64_t>(二次特征结果域种类::任意)
                || v > static_cast<std::int64_t>(二次特征结果域种类::不包含于参照值域);
        }))
        throw RS::输入不合法;
    const auto& 实际 = r.信息->输出特征概念;
    const auto* 区间 = std::get_if<std::vector<特征概念I64闭区间>>(&实际.值域);
    if (实际.材料类型 != 特征概念材料物理类型::I64标量 || !区间) throw RS::未支持;
    if (实际.单位 != 范围->单位) throw RS::单位不适用;
    std::vector<std::int64_t> 标签;
    for (const auto x : r.信息->结果域种类组) 标签.push_back(static_cast<std::int64_t>(x));
    std::ranges::sort(标签);
    auto 候选标签 = 范围->域解释;
    std::ranges::sort(候选标签);
    if (std::ranges::adjacent_find(候选标签) != 候选标签.end()) throw RS::输入不合法;
    return 标签 == 候选标签
        && std::ranges::equal(*区间,范围->闭区间,[](const auto& a,const auto& b){
            return a.下界 == b.first && a.上界 == b.second;
        }) ? RS::成立 : RS::不成立;
}

static 新特征头信息 取关系特征头(关系求值& 上下文, 稳定编码 F) {
    auto head = 上下文.特征_.读取特征头保护(F);
    using H = 新特征头保护状态;
    switch (head.状态) {
    case H::已读取: break;
    case H::特征不存在: case H::前提已变化: throw RS::前提已变化;
    case H::依赖未就绪: throw RS::依赖未就绪;
    case H::资源失败: throw RS::资源失败;
    default: throw RS::结构不一致;
    }
    if (!head.信息 || head.信息->特征节点 != F || head.完整保护.empty())
        throw RS::范围未完成;
    上下文.并入(std::move(head.完整保护));
    return *head.信息;
}

RS 判断实例正式概念(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* f = std::get_if<统一关系特征实例>(&左);
    const auto* c = std::get_if<统一关系特征概念>(&右);
    if (!f || !c) throw RS::类型不适用;
    if (!有效(f->身份) || !有效(c->身份)) throw RS::输入不合法;
    // 先确认为实例，避免把任意编码当作特征头资料。不读取现值。
    if (!上下文.特征_.是特征节点(f->身份)) throw RS::类型不适用;
    const auto actual = 取关系特征头(上下文,f->身份).特征概念节点;
    if (c->身份 == actual) return RS::成立;
    auto candidate = 上下文.特征_.读取关系特征概念定义保护(c->身份);
    if (candidate.前提已变化) throw RS::前提已变化;
    if (candidate.状态 != BS::已完成) 读失败(candidate.状态);
    if (!candidate.信息 || candidate.信息->定义.节点 != c->身份 || candidate.预期节点组.empty())
        throw RS::范围未完成;
    上下文.并入(std::move(candidate.预期节点组));
    return RS::不成立;
}

RS 判断实例单位(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    上下文.核资格(类型::特征实例,左);
    const auto* u = std::get_if<统一关系正式单位>(&右);
    if (!u) throw RS::类型不适用;
    上下文.核单位(u->身份);
    const auto id = std::get<统一关系特征实例>(左).身份;
    auto r = 上下文.特征_.读取特征完整保护(id);
    using S = 新特征完整读取状态;
    switch (r.状态) {
    case S::已读取: break;
    case S::特征不存在: throw RS::身份不存在;
    case S::依赖未就绪: throw RS::依赖未就绪;
    case S::类型未支持: throw RS::未支持;
    case S::前提已变化: throw RS::前提已变化;
    case S::资源失败: throw RS::资源失败;
    default: throw RS::结构不一致;
    }
    if (!r.信息 || r.信息->特征.节点 != id || r.信息->完整保护组.empty()) throw RS::范围未完成;
    上下文.并入(std::move(r.信息->完整保护组));
    const auto 实际 = r.信息->特征.实例单位;
    if (实际) 上下文.核单位(*实际);
    return 实际 == u->身份 ? RS::成立 : RS::不成立;
}

RS 判断特征定义要素(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* FC = std::get_if<统一关系特征概念>(&左);
    if (!FC) throw RS::类型不适用;
    if (!有效(FC->身份)) throw RS::输入不合法;
    auto r = 上下文.特征_.读取关系特征概念定义保护(FC->身份);
    if (r.前提已变化) throw RS::前提已变化;
    if (r.状态 != BS::已完成) 读失败(r.状态);
    if (!r.信息 || r.信息->定义.节点 != FC->身份 || r.预期节点组.empty()) throw RS::范围未完成;
    上下文.并入(std::move(r.预期节点组));
    const auto& d = r.信息->定义;
    if (口 == 登记判断读口::定义类型根) {
        const auto* 根 = std::get_if<统一关系特征类型根>(&右);
        if (!根) throw RS::类型不适用;
        if (!有效(根->身份)) throw RS::输入不合法;
        if (!有效(r.信息->类型根)) throw RS::结构不一致;
        if (r.信息->类型根 == 根->身份) return RS::成立;
        auto 指定 = 上下文.特征_.读取关系特征概念定义保护(根->身份);
        if (指定.前提已变化) throw RS::前提已变化;
        if (指定.状态 != BS::已完成) 读失败(指定.状态);
        if (!指定.信息 || 指定.信息->定义.节点 != 根->身份 || 指定.预期节点组.empty())
            throw RS::范围未完成;
        if (指定.信息->类型根 != 根->身份) throw RS::类型不适用;
        上下文.并入(std::move(指定.预期节点组));
        return RS::不成立;
    }
    if (口 == 登记判断读口::定义单位) {
        const auto* u = std::get_if<统一关系正式单位>(&右);
        if (!u) throw RS::类型不适用;
        上下文.核单位(u->身份);
        if (d.单位) 上下文.核单位(*d.单位);
        return d.单位 == u->身份 ? RS::成立 : RS::不成立;
    }
    if (口 == 登记判断读口::定义比较规则) {
        const auto* 规则 = std::get_if<统一关系比较规则材料>(&右);
        if (!规则) throw RS::类型不适用;
        if (规则->编号 < static_cast<std::int64_t>(特征概念比较规则::I64数值)
            || 规则->编号 > static_cast<std::int64_t>(特征概念比较规则::概念集合身份判等))
            throw RS::输入不合法;
        return static_cast<std::int64_t>(d.比较规则) == 规则->编号 ? RS::成立 : RS::不成立;
    }
    const auto* 参数域 = std::get_if<统一关系I64区间材料>(&右);
    const auto* 域 = std::get_if<std::vector<特征概念I64闭区间>>(&d.值域);
    if (!参数域) throw RS::类型不适用;
    if (!域 || !d.单位) throw RS::未支持;
    if (参数域->单位 != *d.单位) throw RS::单位不适用;
    上下文.核单位(*d.单位);
    if (参数域->闭区间.empty()) throw RS::输入不合法;
    std::optional<std::int64_t> 上;
    for (const auto& [a,b] : 参数域->闭区间) {
        if (a > b || (上 && *上 >= a)) throw RS::输入不合法;
        上 = b;
    }
    统一关系I64区间材料 实际{*d.单位,{}};
    for (const auto& x : *域) 实际.闭区间.emplace_back(x.下界,x.上界);
    return 实际 == *参数域 ? RS::成立 : RS::不成立;
}

RS 判断特征直接父(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    上下文.核资格(类型::特征实例,左);
    上下文.核资格(类型::特征实例,右);
    const auto 子 = std::get<统一关系特征实例>(左).身份;
    const auto 父 = std::get<统一关系特征实例>(右).身份;
    auto r = 上下文.特征_.读取特征头保护(子);
    using S = 新特征头保护状态;
    switch (r.状态) {
    case S::已读取: break;
    case S::前提已变化: throw RS::前提已变化;
    case S::依赖未就绪: throw RS::依赖未就绪;
    case S::资源失败: throw RS::资源失败;
    case S::特征不存在: throw RS::身份不存在;
    default: throw RS::结构不一致;
    }
    if (!r.信息 || r.信息->特征节点 != 子 || r.完整保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(r.完整保护));
    return r.信息->上级特征节点 == 父 ? RS::成立 : RS::不成立;
}

RS 判断特征I64标准历史与区间(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    上下文.核资格(类型::特征实例,左);
    const bool 取区间 = 口 == 登记判断读口::I64实例区间 || 口 == 登记判断读口::I64历史聚合;
    const auto* 区间参数 = 取区间 ? std::get_if<统一关系I64区间材料>(&右) : nullptr;
    if (取区间) {
        if (!区间参数) throw RS::类型不适用;
        if (!有效(区间参数->单位) || 区间参数->闭区间.empty()) throw RS::输入不合法;
        std::optional<std::int64_t> 上;
        for (const auto& [a,b] : 区间参数->闭区间) {
            if (a > b || (上 && *上 >= a)) throw RS::输入不合法;
            上 = b;
        }
    } else 上下文.核资格(类型::带单位I64,右);
    const auto id = std::get<统一关系特征实例>(左).身份;
    auto 类型材料 = 上下文.特征_.读取关系特征保护(id,关系特征读取范围::直接I64当前);
    if (类型材料.状态 != FS::已完成) 特征读失败(类型材料.状态);
    if (!类型材料.信息 || !有效(类型材料.信息->单位) || 类型材料.保护.empty()) throw RS::范围未完成;
    const auto 单位 = 类型材料.信息->单位;
    const auto 目标单位 = 取区间 ? 区间参数->单位 : std::get<统一关系带单位I64>(右).单位;
    if (目标单位 != 单位) throw RS::单位不适用;
    上下文.并入(std::move(类型材料.保护));
    auto r = 上下文.特征_.读取特征完整保护(id);
    using S = 新特征完整读取状态;
    switch (r.状态) {
    case S::已读取: break;
    case S::特征不存在: throw RS::身份不存在;
    case S::依赖未就绪: throw RS::依赖未就绪;
    case S::类型未支持: throw RS::未支持;
    case S::前提已变化: throw RS::前提已变化;
    case S::资源失败: throw RS::资源失败;
    default: throw RS::结构不一致;
    }
    if (!r.信息 || r.信息->特征.节点 != id || r.信息->完整保护组.empty()) throw RS::范围未完成;
    上下文.并入(std::move(r.信息->完整保护组));
    const auto& 信息 = r.信息->特征;
    if (信息.实例单位 != 单位) throw RS::前提已变化;
    if (取区间) {
        const auto& 实际 = 口 == 登记判断读口::I64实例区间 ? 信息.实例区间值 : 信息.实例历史聚合值域;
        if (!实际) return RS::当前值未知;
        const auto* 原 = std::get_if<std::vector<特征概念I64闭区间>>(&*实际);
        if (!原) throw RS::未支持;
        统一关系I64区间材料 读回{单位,{}};
        for (const auto& x : *原) 读回.闭区间.emplace_back(x.下界,x.上界);
        return 读回 == *区间参数 ? RS::成立 : RS::不成立;
    }
    const auto 相同 = [&](const 新特征准确值& v) {
        const auto* i = std::get_if<std::int64_t>(&v);
        if (!i) throw RS::结构不一致;
        // 比较与返回均由实读的字段材料确定，不用当前值代填标准值。
        return 参数{统一关系带单位I64{*i,单位}} == 右;
    };
    if (口 == 登记判断读口::I64标准) {
        if (!信息.标准值) return RS::当前值未知;
        return 相同(*信息.标准值) ? RS::成立 : RS::不成立;
    }
    return std::ranges::any_of(信息.历史不同值,相同) ? RS::成立 : RS::不成立;
}

std::vector<参数> 取得顶层特征(关系求值& 上下文, const 参数& 输入) {
    auto r = 上下文.存在_.读取存在顶层特征定位保护(std::get<稳定编码>(输入));
    if (r.状态 != 新存在顶层特征定位状态::已读取) 持有读失败(r.状态);
    if (!r.信息 || r.完整保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(r.完整保护));
    std::vector<参数> 候选;
    for (auto n : r.信息->顶层特征节点组) {
        参数 值 = 统一关系特征实例{n};
        上下文.核资格(类型::特征实例, 值, true);
        候选.push_back(std::move(值));
    }
    return 候选;
}

std::vector<参数> 取得特征类型或当前值(关系求值& 上下文, 选择器 契约, const 参数& 输入, const std::optional<参数>& 目标) {
    if (契约 != 选择器::实例正式类型 && 契约 != 选择器::直接I64当前准确值) throw RS::未支持;
    const auto F = std::get<统一关系特征实例>(输入).身份;
    if (契约 == 选择器::实例正式类型) {
        const auto ft = 取关系特征头(上下文,F).特征类型根;
        if (!有效(ft)) throw RS::结构不一致;
        return {统一关系正式特征类型{ft}};
    }
    auto r = 上下文.特征_.读取关系特征保护(F, 关系特征读取范围::直接I64当前);
    if (r.状态 != FS::已完成) 特征读失败(r.状态);
    if (!r.信息 || r.保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(r.保护));
    const auto& 信息 = *r.信息;
    if (目标 && std::get<统一关系带单位I64>(*目标).单位 != 信息.单位) throw RS::单位不适用;
    if (!信息.当前值) throw RS::当前值未知;
    return {统一关系带单位I64{*信息.当前值, 信息.单位}};
}

} // namespace 海中鱼巣::关系处理内部
