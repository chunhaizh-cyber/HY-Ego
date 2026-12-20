#include "模拟.方向询问.h"
#include "新_本能函数管理类.h"
#include "新_方法类.h"
#include <algorithm>
#include <array>

namespace 海中鱼巣::方向询问模拟 {
bool 核未知定位(const 正式信息参数读取结果& 读, 稳定编码 N, 稳定编码 类别,
    稳定编码 FT, 稳定编码 F) {
    if (读.状态!=正式信息参数读取状态::已读取 || !读.信息 || !有效(N) || !有效(F) || N==F)
        return false;
    const auto& p=*读.信息;
    if (p.信息节点!=N || p.类别概念!=类别 || p.直接内容组.size()!=1 || p.特征定位组.size()!=1
        || p.特征定位组.front().特征节点!=F || p.特征定位组.front().特征类型!=FT
        || p.直接内容组.front().特征类型!=FT) return false;
    const auto& v=p.直接内容组.front().内容;
    const auto 已保护=[&](稳定编码 n) {
        return std::any_of(读.完整保护组.begin(),读.完整保护组.end(),
            [&](const auto& s){return s.结构.节点.编码==n;});
    };
    return v.种类==正式内容值种类::I64数值 && v.状态==正式内容值状态::当前未知
        && !v.值 && 已保护(N) && 已保护(F);
}

// 只复制正式投影声明的内容。样例不持有真实名称、词条或窗口的写引用。
新模拟世界状态 准备(const 新方法信息& m,const 方法参数场景& 场,const 新模拟执行主体输入& 主体,
    std::vector<新模拟有序参数输入>& 输入,std::vector<基础联合节点快照>& 保护) {
    using S=新模拟世界状态;
    using P=新方法参数信息类型;
    if (场.用途()!=新方法参数场景用途::执行 || 场.方法节点()!=m.节点
        || m.本能函数登记名!=新本能函数登记名_确认名称方向 || m.执行分支组.size()!=2
        || 场.执行分支节点()!=m.执行分支组.front().节点 || 主体.同源存在输入!=3
        || 场.全部角色绑定().size()!=5 || m.参数规格组.size()!=5) return S::入口拒绝;
    constexpr std::array 种类{P::存在,P::特征,P::存在,P::存在,P::特征};
    std::array<稳定编码,5> 节点{};
    输入.resize(节点.size());
    for (std::uint32_t i=0;i<节点.size();++i) {
        const auto* a=场.查询参数(i+1);
        const auto& spec=m.参数规格组[i].有序规格;
        if (!a || !spec || a->序号!=i+1 || a->信息类型!=种类[i] || !有效(a->信息节点)
            || std::find(节点.begin(),节点.begin()+i,a->信息节点)!=节点.begin()+i) return S::入口拒绝;
        节点[i]=a->信息节点;
        输入[i].规格=*spec;
    }
    if (主体.来源存在!=节点[2]) return S::入口拒绝;
    const auto C=输入[0].规格.范围概念节点, FT=输入[1].规格.范围概念节点;
    新字段询问登记配置 配置;
    配置.自我范围概念=输入[2].规格.范围概念节点;
    配置.通用存在概念=输入[3].规格.范围概念节点;
    配置.外设场景标识类型=输入[4].规格.范围概念节点;
    if (!新_本能函数集::核同确认名称方向声明(m,新_本能函数集::确认名称方向声明(C,FT,配置)))
        return S::入口拒绝;

    auto 读=场.读取正式信息参数保护(1);
    using R=正式信息参数读取状态;
    switch (读.状态) {
    case R::已读取: break;
    case R::资源失败: return S::资源失败;
    case R::信息不存在: case R::前提已变化: return S::定义前提已变化;
    case R::依赖未就绪: return S::能力未支持;
    default: return S::入口拒绝;
    }
    if (!核未知定位(读,节点[0],C,FT,节点[1])) return S::需重新组织输入;
    using A=新方法参数特征读取状态;
    for (const auto 位置:{1u,4u}) {
        auto f=场.读取存在参数特征(位置,输入[位置].规格.范围概念节点);
        if (f.状态==A::能力未支持) return S::能力未支持;
        if (f.状态==A::定义前提已变化 || f.状态==A::特征未取得) return S::定义前提已变化;
        if (f.状态!=A::已读取 && f.状态!=A::当前值未取得) return S::入口拒绝;
        if (!f.特征 || (f.状态==A::已读取)!=f.特征->当前值.has_value()) return S::结构不一致;
        if (f.特征->节点!=节点[位置]) return S::定义前提已变化;
        auto& 项=输入[位置];
        项.所属存在参数=位置;
        if (位置==1) {
            if (f.特征->当前值) return S::需重新组织输入;
            if (f.特征->特征概念节点!=FT) return S::能力未支持;
            项.初值方式=新模拟特征初值方式::复制未知;
            项.完整复制特征.emplace().实例单位=f.特征->实例单位;
        } else {
            if (!f.特征->当前值) return S::需重新组织输入;
            if (!std::holds_alternative<std::int64_t>(*f.特征->当前值)) return S::结构不一致;
            项.值=f.特征->当前值;
        }
    }
    输入[2].来源存在=主体.来源存在;
    输入[2].构造存在概念=主体.专属概念;
    输入[3].来源存在=节点[3];
    保护=std::move(读.完整保护组);
    return S::已完成;
}
}
