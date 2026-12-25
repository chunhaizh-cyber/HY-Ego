#include "抽象材料.操作.h"
#include "../业务/新_世界树类.h"
#include "新_方法类.h"
#include <algorithm>
#include <limits>
#include <utility>
#include <set>
#include <stdexcept>

namespace 海中鱼巣 {
namespace {
using S = 抽象整体状态;
using A = 基础节点组追加状态;

S 核保护(const std::vector<基础联合节点快照>& proof) {
    if (proof.empty()) return S::拒绝;
    switch (全局基础数据集.核验联合节点预期(proof)) {
    case A::已完成: return S::已读取;
    case A::资源失败: return S::资源失败;
    case A::节点不存在: case A::预期不符: case A::引用不存在: return S::前提变化;
    default: return S::结构不一致;
    }
}
}

void 抽象材料加工::声明计数(新世界事实服务引用& env,
    const std::function<void(const char*,const char*,const 动作概念定义&)>& 接收) {
    const auto root=env.存在概念服务.读取存在根概念保护();
    if (root.状态!=正式概念读取状态::已读取 || !root.信息 || root.完整保护组.empty())
        throw std::logic_error("计数所需存在范围不可读");
    const auto E=root.信息->节点;
    const auto F=env.语言服务.读取共同离散数量类型();
    if (!F) throw std::logic_error("未取得唯一离散数量类型");
    const auto r=env.特征概念服务.读取特征概念定义保护(*F);
    if (!r.信息 || r.前提已变化 || r.预期节点组.empty() || r.信息->类型根!=*F)
        throw std::logic_error("计数结果类型不可读");
    const auto& f=r.信息->定义;
    if (f.节点!=*F || f.材料类型!=特征概念材料物理类型::I64标量 || f.单位 ||
        f.比较规则!=特征概念比较规则::I64数值 || f.聚合规则!=特征概念聚合规则::不自动聚合 ||
        f.值域!=特征概念值域{std::vector<特征概念I64闭区间>{{0,(std::numeric_limits<std::int64_t>::max)()}}})
        throw std::logic_error("离散数量类型与结果要求不符");
    using T=新方法参数信息类型;
    动作概念定义 a;
    a.执行主体.存在概念节点=E;
    a.作用目标.存在概念节点=E;
    a.目标特征类型概念节点=*F;
    for (auto& item:std::vector<新方法有序参数规格>{
             {1,T::存在,E,{*F},0}, {2,T::特征,*F,{},1}, {3,T::存在,E,{},0}, {4,T::存在,E,{},0}})
        a.参数规格组.emplace_back().有序规格=std::move(item);
    接收("计数","按给定范围和计量口径清点成员，将准确数量交付给本次工作目标。",a);
}

bool 抽象材料加工::核对成员(稳定编码 整体,std::span<const 稳定编码> 成员,
    std::span<const 基础联合节点快照> 保护,稳定编码 归属字段) {
    if (!整体.值 || !归属字段.值) return false;
    const auto i=std::ranges::find_if(保护,[&](const auto& p){return p.结构.节点.编码==整体;});
    if (i==保护.end()) return false;
    std::set<稳定编码> remaining;
    for (const auto& e:i->入向字段组)
        if (e.字段节点==归属字段 && (!e.所属节点.值 || e.所属节点==整体 || !remaining.insert(e.所属节点).second))
            return false;
    for (auto n:成员) if (remaining.erase(n)!=1) return false;
    return remaining.empty();
}

抽象整体状态 抽象材料加工::合入(来源段 part,std::vector<基础联合节点快照> proof) {
    if (!part.工作场景.值 || !part.整体.值 || !part.原消息.值 || !part.原前提.值 ||
        !part.首次调用.值 || !part.类别.值 || !part.数量类型.值 || !part.单位.值) return S::拒绝;
    std::set<稳定编码> seen;
    for (const auto& prev:来源_) {
        if (prev.工作场景!=part.工作场景 || prev.整体==part.整体 ||
            prev.数量类型!=part.数量类型 || prev.单位!=part.单位 || prev.类别!=part.类别) return S::拒绝;
        seen.insert(prev.成员.begin(),prev.成员.end());
    }
    for (const auto n:part.成员)
        if (!n.值 || n==part.整体 || !seen.insert(n).second) return S::拒绝;
    auto all=保护_;
    const auto status=合并保护(all,std::move(proof));
    if (status!=S::已读取) return status;
    来源_.push_back(std::move(part));
    保护_.swap(all);
    return S::已读取;
}

抽象整体状态 抽象材料加工::合并保护(std::vector<基础联合节点快照>& all,
    std::vector<基础联合节点快照> more) {
    if (more.empty()) return S::拒绝;
    for (auto& n:more) all.push_back(std::move(n));
    const auto key=[](const auto& n){return n.结构.节点.编码.值;};
    std::ranges::sort(all,{},key);
    for (std::size_t i=1;i<all.size();++i) {
        const auto& a=all[i-1];
        const auto& b=all[i];
        if (key(a)==key(b) && (a.结构.字段组!=b.结构.字段组 ||
            a.入向外部关系组!=b.入向外部关系组 || a.出向外部关系组!=b.出向外部关系组 ||
            a.入向字段组!=b.入向字段组)) return S::前提变化;
    }
    all.erase(std::unique(all.begin(),all.end(),[&](const auto& a,const auto& b){
        return key(a)==key(b);
    }),all.end());
    return 核保护(all);
}

抽象整体状态 抽象材料加工::核验() const {
    return 来源_.empty() ? S::未绑定 : 核保护(保护_);
}

抽象整体状态 抽象材料加工::按对象计数(std::optional<std::int64_t>& out) const {
    out.reset();
    const auto s=核验();
    if (s!=S::已读取) return s;
    std::set<稳定编码> members;
    for (const auto& part:来源_) members.insert(part.成员.begin(),part.成员.end());
    if (!std::in_range<std::int64_t>(members.size())) return S::拒绝;
    const auto after=核验();
    if (after==S::已读取) out=static_cast<std::int64_t>(members.size());
    return after;
}
}
