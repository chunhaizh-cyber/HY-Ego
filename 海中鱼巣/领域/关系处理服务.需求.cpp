#include "关系处理服务.需求.h"
#include "新_存在类.h"
#include "新_特征类.h"
#include "新_需求类.h"
#include "新_任务类.h"
#include "新_方法类.h"
#include "新_动态类.h"
#include "服务要求.材料合同.h"
#include "新_因果公共类型.h"
#include "新_场景类.h"
#include "世界挂接.全局根.h"
#include "新_词类.h"
#include "新_语言类.h"
#include "新_自然语言世界树类.h"

#include <algorithm>
#include <array>
#include <map>
#include <new>
#include <stdexcept>
#include <tuple>

namespace 海中鱼巣::关系处理内部 {

RS 判断需求正式引用路径(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* 宿主 = std::get_if<统一关系需求>(&左);
    const auto* 来源 = std::get_if<统一关系需求>(&右);
    const auto* 路径 = 第三 ? std::get_if<统一关系正式参数内容路径>(第三) : nullptr;
    if (!第三) throw RS::未绑定;
    if (!宿主 || !来源 || !路径) throw RS::类型不适用;
    if (!有效(宿主->身份) || !有效(来源->身份)
        || std::ranges::any_of(路径->有序项,[](auto p) {return !有效(p);})) throw RS::输入不合法;
    if (路径->有序项.size() > 1) throw RS::未支持;
    if (!上下文.需求_) throw RS::依赖未就绪;
    上下文.核资格(类型::需求,左);
    上下文.核资格(类型::需求,右);
    auto read = 上下文.需求_->读取需求正式引用路径保护(宿主->身份);
    using S = 新引用内容目标状态;
    switch (read.状态) {
    case S::已满足: case S::未满足: case S::分支待定: break;
    case S::定义不合法: throw RS::类型不适用;
    case S::未支持: throw RS::未支持;
    case S::引用前提已变化: throw RS::前提已变化;
    case S::资源失败: throw RS::资源失败;
    case S::依赖未就绪: throw RS::依赖未就绪;
    default: throw RS::结构不一致;
    }
    if (!read.定位 || read.完整保护.empty()) throw RS::范围未完成;
    if (read.定位->信息节点 != 来源->身份)
        上下文.核资格(类型::需求,参数{统一关系需求{read.定位->信息节点}});
    for (const auto 项 : 路径->有序项) {
        auto 概念 = 上下文.特征_.读取关系特征概念定义保护(项);
        if (概念.前提已变化) throw RS::前提已变化;
        if (概念.状态 != BS::已完成) 读失败(概念.状态);
        if (!概念.信息 || 概念.预期节点组.empty()) throw RS::范围未完成;
        if (概念.信息->类型根 != 项) throw RS::类型不适用;
        上下文.并入(std::move(概念.预期节点组));
    }
    上下文.并入(std::move(read.完整保护));
    return read.定位->信息节点 == 来源->身份 && read.定位->正式内容路径 == 路径->有序项
        ? RS::成立 : RS::不成立;
}

RS 判断需求目标归组(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* 列表 = std::get_if<统一关系需求目标列表>(&左);
    const auto* D = std::get_if<统一关系需求>(&右);
    if (!列表 || !D) throw RS::类型不适用;
    if (!有效(列表->身份) || !有效(D->身份)) throw RS::输入不合法;
    if (!上下文.需求_) throw RS::依赖未就绪;
    bool found = false;
    std::vector<基础联合节点快照> proof;
    using S = 特征概念规则状态;
    switch (上下文.需求_->判断需求目标归组保护(列表->身份,D->身份,found,proof)) {
    case S::已完成: break;
    case S::入口拒绝: case S::材料类型不相容: throw RS::类型不适用;
    case S::值不存在: throw RS::身份不存在;
    case S::前提已变化: throw RS::前提已变化;
    case S::读取接口未装配: throw RS::依赖未就绪;
    case S::资源失败: throw RS::资源失败;
    case S::规则不支持: throw RS::未支持;
    default: throw RS::结构不一致;
    }
    if (proof.empty()) throw RS::范围未完成;
    上下文.并入(std::move(proof));
    return found ? RS::成立 : RS::不成立;
}

RS 判断服务需求发生(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!第三) throw RS::未绑定;
    if (!上下文.需求_) throw RS::依赖未就绪;
    const auto* e = std::get_if<稳定编码>(&左);
    const auto* d = std::get_if<统一关系需求>(&右);
    const auto* i = std::get_if<统一关系服务需求发生>(第三);
    if (!e || !d || !i) throw RS::类型不适用;
    if (!有效(*e) || !有效(d->身份) || !有效(i->身份)) throw RS::输入不合法;
    上下文.核资格(类型::存在,左);
    上下文.核资格(类型::需求,右);
    std::optional<新需求发生关联> 实际;
    std::vector<基础联合节点快照> 保护;
    const auto 状态 = 上下文.需求_->读取主体需求发生身份保护(i->身份,实际,保护);
    if (状态 != FS::已完成) 特征读失败(状态);
    if (!实际 || 保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    return 实际->定位.主体存在节点 == *e && 实际->定位.需求节点 == d->身份
        ? RS::成立 : RS::不成立;
}

RS 判断服务取得原父目标(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.任务_ || !上下文.需求_) throw RS::依赖未就绪;
    if (!第三) throw RS::未绑定;
    const auto* 槽 = std::get_if<统一关系服务取得槽>(&左);
    const auto* D = std::get_if<统一关系需求>(&右);
    const auto* 来源 = std::get_if<统一关系取得原父目标>(第三);
    if (!槽 || !D || !来源) throw RS::类型不适用;
    if (!有效(槽->身份) || !有效(来源->身份)) throw RS::输入不合法;
    上下文.核资格(类型::需求,右);
    auto 实例 = 上下文.需求_->按原父目标读取服务取得实例保护(来源->身份);
    using S = 新服务取得目标实例状态;
    const auto 核 = [](S s) {
        switch (s) {
        case S::已复用: case S::已出生待补骨架: return;
        case S::资源失败: throw RS::资源失败;
        case S::依赖未就绪: throw RS::依赖未就绪;
        case S::未找到: throw RS::范围未完成;
        case S::输入不适用: throw RS::类型不适用;
        case S::前提已变化: throw RS::前提已变化;
        default: throw RS::结构不一致;
        }
    };
    核(实例.状态);
    if (!实例.信息 || 实例.完整保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(实例.完整保护));
    const auto& i = *实例.信息;
    auto 槽读回 = 上下文.任务_->读取来源前驱目标实例(i.键);
    核(槽读回.状态);
    if (!槽读回.信息 || 槽读回.信息->出生记录 != i.出生记录 ||
        槽读回.信息->需求节点 != i.需求节点 || 槽读回.完整保护.empty()) throw RS::前提已变化;
    上下文.并入(std::move(槽读回.完整保护));
    if (槽读回.状态 == S::已出生待补骨架) return RS::目标未知;
    if (i.键.目标槽类型 != 槽->身份) return RS::目标未知;
    return i.需求节点 == D->身份 ? RS::成立 : RS::不成立;
}

RS 判断需求特征迁移记录(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.需求_) throw RS::依赖未就绪;
    const auto* D = std::get_if<统一关系需求>(&左);
    const auto* I = std::get_if<统一关系需求特征迁移>(&右);
    if (!D || !I) throw RS::类型不适用;
    if (!有效(I->身份)) throw RS::输入不合法;
    上下文.核资格(类型::需求,左);
    std::vector<基础联合节点快照> 保护;
    auto r = 上下文.需求_->读取需求特征迁移身份保护(I->身份,保护);
    using S = 新需求操作状态;
    if (r.状态 == S::资源失败) throw RS::资源失败;
    if (r.状态 == S::前提已变化) throw RS::前提已变化;
    if (r.状态 == S::尚未初始化) throw RS::依赖未就绪;
    if (r.状态 == S::入口拒绝) throw RS::类型不适用;
    if (r.状态 == S::需求不存在 || r.状态 == S::正式材料暂不可用) throw RS::范围未完成;
    if (r.状态 != S::已找到 || !r.信息 || 保护.empty()) throw RS::结构不一致;
    上下文.并入(std::move(保护));
    return std::ranges::any_of(r.信息->有序来源组,[&](const auto& x){return x.需求节点 == D->身份;})
        ? RS::成立 : RS::不成立;
}

RS 判断补问答案来源(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!第三) throw RS::未绑定;
    if (!上下文.需求_ || !上下文.语言_) throw RS::依赖未就绪;
    const auto* d = std::get_if<统一关系需求>(&左);
    const auto* a = std::get_if<统一关系正式补问答案>(&右);
    const auto* s = std::get_if<统一关系补问答案来源>(第三);
    if (!d || !a || !s) throw RS::类型不适用;
    if (!有效(d->身份) || !有效(a->身份) ||
        (s->值 != static_cast<std::int64_t>(新补问答案来源::消息转换) &&
         s->值 != static_cast<std::int64_t>(新补问答案来源::自我写入))) throw RS::输入不合法;
    稳定编码 被问{}, 栏{};
    std::optional<新补问需求答案> 已保存;
    std::vector<基础联合节点快照> 保护;
    const auto 状态 = 上下文.需求_->读取补问关系答案保护(d->身份,被问,栏,已保存,保护);
    if (状态 != FS::已完成) 特征读失败(状态);
    if (!有效(被问) || !有效(栏) || 保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    const auto 核答案 = [&](稳定编码 n,bool 是当次) -> 新补问答案来源 {
        using H = 新正式整数补问答复状态;
        using L = 新语言分界工程状态;
        using B = 基础节点组追加状态;
        const auto 保存保护 = [&](const 基础只读预期& 预期) {
            std::set<稳定编码> keys{n};
            for (const auto& p : 预期.节点组) keys.insert(p.编码);
            for (const auto& p : 预期.字段集合组) keys.insert(p.节点);
            for (const auto& p : 预期.外部关系集合组) keys.insert(p.节点);
            const auto 读 = 全局基础数据集.查询节点组完整结构({keys.begin(),keys.end()});
            if (读.状态 != BS::已完成) 读失败(读.状态);
            if (读.节点组.size() != keys.size()) throw RS::范围未完成;
            std::vector<基础联合节点快照> 快照;
            for (const auto& p : 读.节点组) {
                if (!p.快照) throw RS::前提已变化;
                快照.push_back(*p.快照);
            }
            if (!预期.节点组.empty() || !预期.字段集合组.empty() || !预期.外部关系集合组.empty()) {
                const auto r = 全局基础数据集.核验只读预期(预期);
                if (r == B::资源失败) throw RS::资源失败;
                if (r != B::已完成) throw RS::前提已变化;
            }
            上下文.并入(std::move(快照));
        };
        const auto 历史 = 上下文.语言_->按历史答复读取正式整数补问答复(n);
        switch (历史.状态) {
        case H::已读取:
            if (!历史.信息 || 历史.信息->答复.答复 != n ||
                (是当次 && (历史.信息->被问信息 != 被问 || 历史.信息->规格.待完善字段 != 栏)))
                throw RS::结构不一致;
            保存保护(历史.信息->有效预期);
            return 新补问答案来源::消息转换;
        case H::资源失败: throw RS::资源失败;
        case H::前提已变化: throw RS::前提已变化;
        case H::等待: case H::正式材料暂不可用: throw RS::范围未完成;
        case H::结构不一致: throw RS::结构不一致;
        case H::非本类: break;
        }
        auto 答复 = 上下文.语言_->按答案节点读取提问回答(n);
        switch (答复.状态) {
        case L::已完成:
            if (!答复.信息 || 答复.信息->答复.节点 != n || 答复.信息->答复.完整保护.empty() ||
                (是当次 && 答复.信息->补问需求 != d->身份)) throw RS::结构不一致;
            上下文.并入(std::move(答复.信息->答复.完整保护));
            return 新补问答案来源::消息转换;
        case L::资源失败: throw RS::资源失败;
        case L::前提已变化: throw RS::前提已变化;
        case L::未初始化: throw RS::依赖未就绪;
        case L::材料未就绪: throw RS::范围未完成;
        default: break;
        }
        保存保护({});
        const auto 旧答 = 上下文.语言_->读取问题答案信息(n);
        if (!旧答 || 旧答->信息节点 != n) throw RS::类型不适用;
        if (旧答->来源 == 新问题答案来源::消息转换) return 新补问答案来源::消息转换;
        if (旧答->来源 == 新问题答案来源::自我写入) return 新补问答案来源::自我写入;
        throw RS::类型不适用;
    };
    const bool 同一 = 已保存 && 已保存->答案信息 == a->身份;
    const auto 来源 = 核答案(a->身份,同一);
    if (!已保存) return RS::目标未知;
    if (同一 ? 来源 != 已保存->来源 : 核答案(已保存->答案信息,true) != 已保存->来源)
        throw RS::结构不一致;
    return 同一 && static_cast<std::int64_t>(来源) == s->值 ? RS::成立 : RS::不成立;
}

RS 判断需求词典归类来源(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.需求_) throw RS::依赖未就绪;
    const auto* d = std::get_if<统一关系需求>(&左);
    const auto* i = std::get_if<统一关系需求词典来源记录>(&右);
    if (!d || !i) throw RS::类型不适用;
    if (!有效(d->身份) || !有效(i->身份)) throw RS::输入不合法;
    bool 匹配 = false;
    std::vector<基础联合节点快照> 保护;
    const auto 状态 = 上下文.需求_->判断词典归类来源记录保护(d->身份,i->身份,匹配,保护);
    if (状态 != FS::已完成) 特征读失败(状态);
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    return 匹配 ? RS::成立 : RS::不成立;
}

RS 判断需求成员与请求来源(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.需求_) throw RS::依赖未就绪;
    const auto* d = std::get_if<统一关系需求>(&左);
    if (!d) throw RS::类型不适用;
    if (!有效(d->身份)) throw RS::输入不合法;
    auto own = 上下文.需求_->读取需求关系正式字段保护(d->身份,false,false,true);
    if (own.状态 != FS::已完成) 特征读失败(own.状态);
    if (own.完整保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(own.完整保护));
    if (口 == 登记判断读口::需求行动请求来源) {
        const auto* 来源 = std::get_if<统一关系需求行动请求来源>(&右);
        if (!来源) throw RS::类型不适用;
        if (own.执行域 != 新需求执行域::自我执行) throw RS::类型不适用;
        const auto 读正式来源 = [&](const 新行动请求承接来源& s) {
            auto 读 = 上下文.需求_->查询行动请求自我需求(s);
            using N = 新需求操作状态;
            switch (读.状态) {
            case N::已找到:
                if (!读.信息 || 读.信息->行动请求来源 != std::optional{s} || 读.完整保护.empty())
                    throw RS::范围未完成;
                上下文.并入(std::move(读.完整保护));
                return std::optional{读.信息->节点};
            case N::需求不存在: case N::正式材料暂不可用: throw RS::范围未完成;
            case N::尚未初始化: case N::目标内容依赖未就绪: throw RS::依赖未就绪;
            case N::认知来源不合法: throw RS::类型不适用;
            case N::资源失败: throw RS::资源失败;
            case N::前提已变化: case N::同来源目标冲突: throw RS::前提已变化;
            default: throw RS::结构不一致;
            }
        };
        const auto 给定 = 读正式来源(来源->材料);
        if (!own.行动请求来源) return RS::目标未知;
        if (own.行动请求来源 != 来源->材料 && 读正式来源(*own.行动请求来源) != d->身份)
            throw RS::结构不一致;
        if ((own.行动请求来源 == 来源->材料) != (给定 == d->身份))
            throw RS::结构不一致;
        return 给定 == d->身份 ? RS::成立 : RS::不成立;
    }
    if (!own.新增成员基准) throw RS::未支持;
    if (口 == 登记判断读口::需求成员基准) {
        const auto* 基准 = std::get_if<统一关系需求成员基准>(&右);
        if (!基准) throw RS::类型不适用;
        if (!有效(基准->身份)) throw RS::输入不合法;
        if (!上下文.特征值_) throw RS::依赖未就绪;
        const auto 格式 = 上下文.特征值_->读取快照解码结构();
        if (!格式) throw RS::依赖未就绪;
        auto q = 全局基础数据集.查询节点组完整结构({基准->身份});
        if (q.状态 != BS::已完成) 读失败(q.状态);
        if (q.节点组.size() != 1) throw RS::范围未完成;
        if (!q.节点组.front().快照) throw RS::身份不存在;
        auto 快照 = std::move(*q.节点组.front().快照);
        const auto v = 新_特征值类::解码特征值快照(快照.结构,*格式);
        using V = 新特征值快照解码状态;
        if (v.状态 == V::结构不可解码) throw RS::结构不一致;
        if (v.状态 != V::已解码 || !v.信息 || v.信息->物理类型 != 材料物理类型::U64数组)
            throw RS::类型不适用;
        const auto* 组 = std::get_if<std::vector<std::uint64_t>>(&v.信息->材料);
        if (!组 || !std::ranges::is_sorted(*组) ||
            std::adjacent_find(组->begin(),组->end()) != 组->end()) throw RS::类型不适用;
        上下文.并入({std::move(快照)});
        return *own.新增成员基准 == 基准->身份 ? RS::成立 : RS::不成立;
    }
    if (!第三) throw RS::未绑定;
    const auto* 成员 = std::get_if<统一关系任务>(&右);
    const auto* 来源 = std::get_if<统一关系需求行动请求来源>(第三);
    if (!成员 || !来源) throw RS::类型不适用;
    上下文.核正式服务任务(右);
    auto 源读 = 上下文.需求_->读取行动请求承接来源保护(来源->材料);
    using A = 新行动请求来源读取状态;
    switch (源读.状态) {
    case A::已读取: break;
    case A::资源失败: throw RS::资源失败;
    case A::前提已变化: throw RS::前提已变化;
    case A::依赖未就绪: throw RS::依赖未就绪;
    default: throw RS::类型不适用;
    }
    if (!源读.信息 || 源读.完整保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(源读.完整保护));
    auto 见证 = 上下文.需求_->读取新增成员来源见证(d->身份);
    using W = 新需求新增成员读取状态;
    switch (见证.状态) {
    case W::已读取: break;
    case W::资源失败: throw RS::资源失败;
    case W::前提已变化: throw RS::前提已变化;
    case W::依赖未就绪: throw RS::依赖未就绪;
    default: throw RS::未支持;
    }
    if (!见证.当前集合 || !见证.原始新增数量 || 见证.完整保护.empty())
        throw RS::范围未完成;
    上下文.并入(std::move(见证.完整保护));
    return std::ranges::any_of(见证.见证组,[&](const auto& w) {
        return w.任务节点 == 成员->身份 && w.来源 == 来源->材料;
    }) ? RS::成立 : RS::不成立;
}

RS 判断需求首次接收来源(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* D=std::get_if<统一关系需求>(&左);
    const auto* I=std::get_if<统一关系需求首次接收来源>(&右);
    if (!D || !I) throw RS::类型不适用;
    if (!上下文.需求_ || !上下文.语言_) throw RS::依赖未就绪;
    if (!有效(D->身份) || !有效(I->材料.键.接收消息节点) || !有效(I->材料.采用含义节点)
        || I->材料.键.原文起点!=0 || I->材料.键.原文终点==0 || !I->材料.键.根出现路径.empty())
        throw RS::输入不合法;
    auto own=上下文.需求_->读取需求关系正式字段保护(D->身份,false,true);
    if (own.状态!=FS::已完成) 特征读失败(own.状态);
    if (own.完整保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(own.完整保护));
    if (own.执行域!=新需求执行域::被认知) throw RS::类型不适用;
    const auto 读=[&](const 新接收认知来源& S0) {
        auto source=上下文.需求_->查询接收认知来源需求(S0,*上下文.语言_,上下文.特征_);
        using S=新需求操作状态;
        switch (source.状态) {
        case S::已找到: break;
        case S::资源失败: throw RS::资源失败;
        case S::前提已变化: case S::同来源目标冲突: throw RS::前提已变化;
        case S::尚未初始化: case S::目标内容依赖未就绪: throw RS::依赖未就绪;
        case S::认知来源不合法: throw RS::类型不适用;
        case S::需求不存在: case S::正式材料暂不可用: throw RS::范围未完成;
        case S::目标内容未支持: throw RS::未支持;
        default: throw RS::结构不一致;
        }
        if (!source.信息 || source.信息->首次接收认知来源!=std::optional{S0}
            || source.完整保护.empty()) throw RS::范围未完成;
        const auto id=source.信息->节点;
        上下文.并入(std::move(source.完整保护));
        return id;
    };
    const auto 输入需求=读(I->材料);
    if (!own.首次接收来源) return RS::目标未知;
    if (*own.首次接收来源==I->材料) {
        if (输入需求!=D->身份) throw RS::前提已变化;
        return RS::成立;
    }
    if (输入需求==D->身份 || 读(*own.首次接收来源)!=D->身份) throw RS::前提已变化;
    return RS::不成立;
}

RS 判断需求复合分解来源(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.需求_) throw RS::依赖未就绪;
    const auto* D=std::get_if<统一关系需求>(&左);
    const auto* I=std::get_if<统一关系需求分解来源>(&右);
    if (!D || !I) throw RS::类型不适用;
    if (!有效(D->身份) || !有效(I->身份) || !有效(I->所属需求)) throw RS::输入不合法;
    const auto 读=[&](稳定编码 id) {
        auto r=上下文.需求_->读取需求关系正式字段保护(id,true);
        if (r.状态!=FS::已完成) 特征读失败(r.状态);
        if (r.完整保护.empty()) throw RS::范围未完成;
        上下文.并入(std::move(r.完整保护));
        return r.复合来源身份;
    };
    const auto actual=读(D->身份);
    const auto source=I->所属需求==D->身份 ? actual : 读(I->所属需求);
    if (!source || *source!=I->身份) throw RS::类型不适用;
    if (!actual) return RS::目标未知;
    return *actual==I->身份 ? RS::成立 : RS::不成立;
}

RS 判断需求治理属性(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* D = std::get_if<统一关系需求>(&左);
    const auto* 活动 = std::get_if<统一关系需求活动状态>(&右);
    const auto* 阶段 = std::get_if<统一关系需求完善阶段>(&右);
    const auto* 权重 = std::get_if<统一关系需求权重>(&右);
    const bool 取阶段 = 口 == 登记判断读口::需求完善阶段;
    const bool 取权重 = 口 == 登记判断读口::需求权重;
    if (!D || (取阶段 ? !阶段 : 取权重 ? !权重 : !活动)) throw RS::类型不适用;
    if (!有效(D->身份) || (权重 && 权重->数量 < 0) || (阶段 && (*阶段 < 统一关系需求完善阶段::待完善
        || *阶段 > 统一关系需求完善阶段::已完善))
        || (活动 && (*活动 < 统一关系需求活动状态::活动 || *活动 > 统一关系需求活动状态::失活)))
        throw RS::输入不合法;
    if (!上下文.需求_) throw RS::依赖未就绪;
    auto out = 上下文.需求_->读取需求关系正式字段保护(D->身份);
    using S = 特征概念规则状态;
    switch (out.状态) {
    case S::已完成: break;
    case S::入口拒绝: case S::材料类型不相容: throw RS::类型不适用;
    case S::值不存在: throw RS::身份不存在;
    case S::前提已变化: throw RS::前提已变化;
    case S::读取接口未装配: throw RS::依赖未就绪;
    case S::资源失败: throw RS::资源失败;
    case S::规则不支持: throw RS::未支持;
    default: throw RS::结构不一致;
    }
    if (out.完整保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(out.完整保护));
    if (取阶段) {
        if (!out.信息完善阶段) return RS::目标未知;
        return static_cast<统一关系需求完善阶段>(*out.信息完善阶段) == *阶段 ? RS::成立 : RS::不成立;
    }
    if (取权重) {
        if (!out.权重 || *out.权重 < 0) throw RS::结构不一致;
        return *out.权重 == 权重->数量 ? RS::成立 : RS::不成立;
    }
    if (!out.活动状态) throw RS::结构不一致;
    return static_cast<统一关系需求活动状态>(*out.活动状态) == *活动 ? RS::成立 : RS::不成立;
}

RS 判断服务要求确认来源(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.需求_) throw RS::依赖未就绪;
    const auto* 人 = std::get_if<稳定编码>(&左);
    const auto* 确认 = std::get_if<统一关系服务确认>(&右);
    if (!人 || !确认) throw RS::类型不适用;
    if (!有效(*人) || !有效(确认->身份)) throw RS::输入不合法;
    const auto r = 上下文.需求_->准备服务要求确认语义保护(确认->身份,*人);
    using S = 新服务要求确认保护状态;
    switch (r.状态) {
    case S::已准备: break;
    case S::确认不存在: throw RS::身份不存在;
    case S::需重新确认: throw RS::目标未知;
    case S::前提已变化: throw RS::前提已变化;
    case S::未装配: throw RS::依赖未就绪;
    case S::资源失败: throw RS::资源失败;
    case S::候选来源不合格: throw RS::类型不适用;
    default: throw RS::结构不一致;
    }
    if (!r.保护 || r.保护->确认().确认节点 != 确认->身份) throw RS::结构不一致;
    if (r.保护->预期节点组().empty()) throw RS::范围未完成;
    上下文.并入(r.保护->预期节点组());
    return r.保护->确认().来源人类节点 == *人 ? RS::成立 : RS::不成立;
}

RS 判断服务要求预览(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.需求_) throw RS::依赖未就绪;
    const auto* 要求 = std::get_if<统一关系正式部分服务要求>(&左);
    const auto* 理解 = std::get_if<统一关系正式要求理解>(&右);
    const auto* 分项 = std::get_if<统一关系正式要求分项>(&右);
    if (!要求 || (口 == 登记判断读口::服务要求预览理解 ? !理解 : !分项)) throw RS::类型不适用;
    const auto 预期理解 = 理解 ? 理解->身份 : 分项->理解;
    const auto 原要求 = 理解 ? 理解->原要求 : 分项->原要求;
    if (!有效(要求->身份) || !有效(预期理解) || !有效(原要求)) throw RS::输入不合法;
    using K = 新服务要求分项种类;
    if (分项 && (分项->分项 < static_cast<std::uint8_t>(K::来源人类)
        || 分项->分项 > static_cast<std::uint8_t>(K::目标定义))) throw RS::输入不合法;
    const auto 读取 = [&](稳定编码 R) {
        auto r = 上下文.需求_->读取部分服务要求关系保护(R);
        if (!r) throw RS::依赖未就绪;
        using S = 新部分服务要求读取状态;
        if (r->状态 == S::材料不存在) throw RS::身份不存在;
        if (r->状态 != S::已读取) throw RS::结构不一致;
        if (!r->材料 || r->材料->要求节点 != R || r->发布预期节点组.empty()) throw RS::范围未完成;
        if (r->材料->理解节点 && !std::ranges::any_of(r->发布预期节点组,[&](const auto& s){
            return s.结构.节点.编码 == *r->材料->理解节点;
        })) throw RS::范围未完成;
        auto 材料 = std::move(*r->材料);
        上下文.并入(std::move(r->发布预期节点组));
        return 材料;
    };
    const auto 实际 = 读取(要求->身份);
    const auto 候选来源 = 要求->身份 == 原要求 ? 实际 : 读取(原要求);
    if (候选来源.理解节点 != 预期理解) throw RS::输入不合法;
    // owner 的完整受保护解码已经核对理解字段与该要求冻结材料一致，分项是字段选择，不是新节点。
    if (分项) {
        const auto& t = 候选来源.已知目标;
        bool 有分项 = false;
        switch (static_cast<K>(分项->分项)) {
        case K::来源人类: 有分项 = 有效(候选来源.来源人类节点); break;
        case K::目标存在: 有分项 = t.目标存在节点.has_value(); break;
        case K::目标特征类型: 有分项 = t.目标特征类型概念节点.has_value(); break;
        case K::目标定义: 有分项 = t.目标形式.has_value(); break;
        }
        if (!有分项) return RS::目标未知;
    }
    if (!实际.理解节点) return RS::目标未知;
    return *实际.理解节点 == 预期理解 ? RS::成立 : RS::不成立;
}

RS 判断先天需求归属(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.需求_) throw RS::依赖未就绪;
    上下文.核资格(类型::需求,左);
    const auto* C = std::get_if<统一关系需求结构概念>(&右);
    if (!C) throw RS::类型不适用;
    if (!有效(C->身份)) throw RS::输入不合法;
    std::vector<基础联合节点快照> 保护;
    const auto r = 上下文.需求_->判定先天需求归属保护(std::get<统一关系需求>(左).身份,C->身份,保护);
    if (r.状态 == FS::入口拒绝) throw RS::类型不适用;
    if (r.状态 != FS::已完成) 特征读失败(r.状态);
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    using G = 特征成员概念归属;
    if (r.归属 == G::属于) return RS::成立;
    if (r.归属 == G::不属于) return RS::不成立;
    return RS::范围未完成;
}

RS 判断需求直接父子(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.需求_) throw RS::依赖未就绪;
    上下文.核资格(类型::需求,左);
    上下文.核资格(类型::需求,右);
    std::vector<基础联合节点快照> 保护;
    auto [状态,存在] = 上下文.需求_->判断需求直接父子保护(
        std::get<统一关系需求>(左).身份,std::get<统一关系需求>(右).身份,保护);
    if (状态 != FS::已完成) 特征读失败(状态);
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    return 存在 ? RS::成立 : RS::不成立;
}

RS 判断自我根所属需求(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.需求_) throw RS::依赖未就绪;
    上下文.核资格(类型::存在,左);
    const auto* 角色 = std::get_if<统一关系自我根角色>(&右);
    if (!角色 || !第三) throw RS::类型不适用;
    if (*角色 != 统一关系自我根角色::安全 && *角色 != 统一关系自我根角色::服务)
        throw RS::输入不合法;
    上下文.核资格(类型::需求,*第三);
    const auto 型 = *角色 == 统一关系自我根角色::安全 ? 新需求根角色::安全 : 新需求根角色::服务;
    auto 根 = 上下文.需求_->读取正式自我根目标保护(型);
    if (根.状态 != FS::已完成) 特征读失败(根.状态);
    if (根.完整保护.empty() || !根.根需求) throw RS::范围未完成;
    上下文.并入(std::move(根.完整保护));
    上下文.核存在资格(根.主体);
    return std::get<稳定编码>(左) == 根.主体 && std::get<统一关系需求>(*第三).身份 == 根.根需求
        ? RS::成立 : RS::不成立;
}

RS 判断安全根静态目标(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.需求_) throw RS::依赖未就绪;
    上下文.核资格(类型::存在,左);
    const auto* FT = std::get_if<统一关系正式特征类型>(&右);
    if (!FT) throw RS::类型不适用;
    if (!有效(FT->身份)) throw RS::输入不合法;
    // 此处核静态配置中的正式类型根，不开放运行期温度 FT 的求值通道。
    auto 类型 = 上下文.特征_.读取关系特征概念定义保护(FT->身份);
    if (类型.前提已变化) throw RS::前提已变化;
    if (类型.状态 != BS::已完成) 读失败(类型.状态);
    if (!类型.信息 || 类型.信息->定义.节点 != FT->身份 || 类型.预期节点组.empty())
        throw RS::范围未完成;
    if (类型.信息->类型根 != FT->身份 || 类型.信息->实例所属特征类型 != FT->身份)
        throw RS::类型不适用;
    上下文.并入(std::move(类型.预期节点组));
    const auto* C = 第三 ? std::get_if<统一关系目标值域概念>(第三) : nullptr;
    if (!C) throw RS::类型不适用;
    if (!有效(C->身份)) throw RS::输入不合法;
    auto 域 = 上下文.特征_.读取关系特征概念定义保护(C->身份);
    if (域.前提已变化) throw RS::前提已变化;
    if (域.状态 != BS::已完成) 读失败(域.状态);
    if (!域.信息 || 域.信息->定义.节点 != C->身份 || 域.预期节点组.empty()) throw RS::范围未完成;
    上下文.并入(std::move(域.预期节点组));
    auto 根 = 上下文.需求_->读取正式自我根目标保护(新需求根角色::安全);
    if (根.状态 != FS::已完成) 特征读失败(根.状态);
    if (根.完整保护.empty() || !根.目标FT || !根.目标值域) throw RS::范围未完成;
    上下文.并入(std::move(根.完整保护));
    上下文.核存在资格(根.主体);
    return std::get<稳定编码>(左) == 根.主体
        && std::get<统一关系正式特征类型>(右).身份 == 根.目标FT
        && C->身份 == 根.目标值域 ? RS::成立 : RS::不成立;
}

RS 判断需求目标值域(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.需求_) throw RS::依赖未就绪;
    上下文.核资格(类型::需求,左);
    const auto* 域 = std::get_if<统一关系目标值域概念>(&右);
    const auto* 比较 = 第三 ? std::get_if<统一关系目标比较概念>(第三) : nullptr;
    if (!域 || (第三 && !比较)) throw RS::类型不适用;
    if (!有效(域->身份) || (比较 && !有效(比较->身份))) throw RS::输入不合法;
    auto 目标 = 上下文.需求_->读取需求关系正式字段保护(std::get<统一关系需求>(左).身份);
    if (目标.状态 != FS::已完成) 特征读失败(目标.状态);
    if (目标.完整保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(目标.完整保护));
    auto 定义 = 上下文.特征_.读取关系特征概念定义保护(域->身份);
    if (定义.前提已变化) throw RS::前提已变化;
    if (定义.状态 != BS::已完成) 读失败(定义.状态);
    if (!定义.信息 || 定义.信息->定义.节点 != 域->身份 || 定义.预期节点组.empty())
        throw RS::范围未完成;
    上下文.并入(std::move(定义.预期节点组));
    if (比较) {
        std::vector<基础联合节点快照> P;
        bool 漂移 = false;
        const auto s = 上下文.需求_->核需求比较概念保护(比较->身份,P,漂移);
        if (漂移) throw RS::前提已变化;
        if (s != BS::已完成) 读失败(s);
        if (P.empty()) throw RS::范围未完成;
        上下文.并入(std::move(P));
    }
    if (!目标.有完整目标) return RS::目标未知;
    if (目标.目标方向) return RS::类型不适用;
    if (!目标.目标值域 || !目标.目标比较) throw RS::结构不一致;
    return 目标.目标值域 == 域->身份 && (!比较 || 目标.目标比较 == 比较->身份)
        ? RS::成立 : RS::不成立;
}

RS 判断需求执行域与方向(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.需求_) throw RS::依赖未就绪;
    上下文.核资格(类型::需求,左);
    const auto 需求字段 = 上下文.需求_->读取需求关系正式字段保护(std::get<统一关系需求>(左).身份);
    if (需求字段.状态 != FS::已完成) 特征读失败(需求字段.状态);
    if (需求字段.完整保护.empty()) throw RS::范围未完成;
    上下文.并入(需求字段.完整保护);
    if (口 == 登记判断读口::需求执行域) {
        const auto* 域 = std::get_if<统一关系需求执行域>(&右);
        if (!域) throw RS::类型不适用;
        if (*域 != 统一关系需求执行域::自我执行 && *域 != 统一关系需求执行域::被认知)
            throw RS::输入不合法;
        if (!需求字段.执行域) throw RS::结构不一致;
        return static_cast<std::int64_t>(*域) == static_cast<std::int64_t>(*需求字段.执行域)
            ? RS::成立 : RS::不成立;
    }
    const auto* 方向 = std::get_if<统一关系需求目标方向>(&右);
    if (!方向) throw RS::类型不适用;
    if (*方向 != 统一关系需求目标方向::增加 && *方向 != 统一关系需求目标方向::减少)
        throw RS::输入不合法;
    if (!需求字段.有完整目标) return RS::目标未知;
    if (!需求字段.目标方向) return RS::类型不适用;
    return static_cast<std::int64_t>(*方向) == static_cast<std::int64_t>(*需求字段.目标方向)
        ? RS::成立 : RS::不成立;
}

RS 判断需求主体与类型(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.需求_) throw RS::依赖未就绪;
    上下文.核资格(类型::需求,左);
    上下文.核资格(口 == 登记判断读口::需求主体 ? 类型::存在 : 类型::正式特征类型,右);
    auto r = 上下文.需求_->读取需求关系正式字段保护(std::get<统一关系需求>(左).身份);
    if (r.状态 != FS::已完成) 特征读失败(r.状态);
    if (r.完整保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(r.完整保护));
    if (口 == 登记判断读口::需求主体) {
        上下文.核存在资格(r.主体);
        return 右 == 参数{r.主体} ? RS::成立 : RS::不成立;
    }
    if (!r.有完整目标) return RS::目标未知;
    if (!r.目标FT) return RS::类型不适用;
    上下文.核资格(类型::正式特征类型,统一关系正式特征类型{*r.目标FT});
    return 右 == 参数{统一关系正式特征类型{*r.目标FT}} ? RS::成立 : RS::不成立;
}

std::vector<参数> 取得确认采用需求(关系求值& 上下文, const 参数& 输入) {
    const auto d = 上下文.读采用需求(输入);
    if (!d) throw RS::确认未采用;
    上下文.核资格(类型::需求,统一关系需求{*d});
    return {统一关系需求{*d}};
}

std::vector<参数> 取得需求目标存在(关系求值& 上下文, const 参数& 输入) {
    if (!上下文.需求_) throw RS::依赖未就绪;
    auto r = 上下文.需求_->读取关系目标存在保护(std::get<统一关系需求>(输入).身份);
    if (r.状态 != FS::已完成) 特征读失败(r.状态);
    if (r.完整保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(r.完整保护));
    if (!r.目标存在) throw RS::目标未知;
    return {*r.目标存在};
}

} // namespace 海中鱼巣::关系处理内部
