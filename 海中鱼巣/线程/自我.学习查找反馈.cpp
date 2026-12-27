#include "自我.学习查找反馈.h"
#include "自我.学习材料承接.h"
#include "../领域/新_方法类.h"
#include <algorithm>
#include "../核心/日志系统.h"

namespace 海中鱼巣 {
namespace {
using S=新自我消息处理状态;
using K=新自我筹办裁决状态;
using R=新学习激活读取状态;
using J=新学习查找判断;

bool 同一空集(const 新任务筹办处理结果& b) {
    if (b.状态!=新任务筹办处理状态::完整无候选并进入等待 || !b.独立消费
        || !b.工作结果 || b.工作结果->原请求!=b.原工作) return false;
    const auto& r=b.工作结果->学习查找;
    const auto& d=b.独立消费->读回;
    return r && r->状态==R::已读取 && r->判断==J::已发表 && r->闭包.empty()
        && r->定位==b.原工作.学习查找 && r->工作号==b.原工作.工作编号
        && b.独立消费->状态==新任务治理候选消费状态::已进入等待条件
        && d.状态==新任务治理候选读回状态::已读回完整无候选 && d.材料 && d.材料==r->当前
        && d.材料->节点==r->召回.候选材料节点 && d.材料->任务节点==b.原工作.任务节点
        && d.材料->需求节点==r->定位.来源.D && d.材料->查询完整 && d.材料->候选方法节点组.empty();
}

新缺失方法登记请求 组织缺口(const 新学习激活读据& x,稳定编码 作用) {
    const auto& g=x.需求.目标;
    if (!g.目标值域概念节点 || !g.目标比较关系概念节点) throw std::logic_error("learning target missing");
    新缺失方法登记请求 q;
    q.来源需求节点=x.需求.需求;
    q.来源任务节点=x.任务;
    q.方法头.作用存在概念组={作用};
    q.方法头.涉及特征类型概念组={g.目标特征类型概念节点};
    q.目标值域概念节点=g.目标值域概念节点;
    q.目标比较关系概念节点=g.目标比较关系概念节点;
    auto& v=q.方法头.可能结果概念组;
    v={*q.目标值域概念节点,*q.目标比较关系概念节点};
    std::sort(v.begin(),v.end());
    v.erase(std::unique(v.begin(),v.end()),v.end());
    return q;
}
}

bool 新学习查找反馈::核对条件候选(const 新任务筹办处理结果& b, const 新学习查找回执& r) {
    const auto& w=b.原工作;
    if (!w.学习查找 || !r.当前 || !w.工作编号 || r.工作号!=w.工作编号 || r.定位!=*w.学习查找
        || r.定位.用途!=新学习查找用途::检查条件 || r.当前->节点!=r.定位.当前材料
        || r.当前->任务节点!=w.任务节点 || r.当前->任务节点!=r.定位.来源.T
        || r.当前->需求节点!=r.定位.来源.D || !r.当前->查询完整 || r.当前->候选方法节点组.empty())
        return false;
    if (b.独立消费)
        return b.独立消费->状态==新任务治理候选消费状态::已进入条件检查
            && b.独立消费->读回.材料节点==r.当前->节点 && b.独立消费->读回.材料==r.当前;
    // 跨进程没有原查找工作的内存回执。只核管理为本次工作签发的票和任务所有者
    // 已独读的原消费迁移。票不表示已获执行许可，也不形成第二次候选消费。
    const auto& 票=w.方向组织票;
    if (r.定位.来源.子项 || r.定位.检查票 || !票 || 票->工作号!=w.工作编号 || !票->查找) return false;
    const auto& 前=*票->查找;
    if (!前.原候选已核() || 前.工作号==w.工作编号 || 前.工作号!=r.定位.原查找号
        || 前.定位.来源!=r.定位.来源 || 前.定位.当前材料!=r.定位.当前材料 || 前.当前!=r.当前)
        return false;
    (void)记录运行日志(L"自我线程", L"学习条件原候选核对",
        L"T="+std::to_wstring(w.任务节点.值)+L" D="+std::to_wstring(r.当前->需求节点.值)
        +L" C="+std::to_wstring(r.当前->节点.值)+L" 准派="+std::to_wstring(前.工作号)
        +L" 检查="+std::to_wstring(w.工作编号));
    return true;
}

bool 新学习查找反馈::退出核收(新_自我工作线程类& 工) {
    if (子项交接 && !收回材料承接(*子项交接,工)) return false;
    if (!在途.valid()) return true;
    if (在途.wait_for(std::chrono::milliseconds(0))!=std::future_status::ready) return false;
    const auto& r=在途.get();
    if ((r && r->原请求!=请求) || 工.确认学习取材(请求)!=新自我工作操作状态::已完成) return false;
    在途={};
    return true;
}

std::optional<新自我消息处理状态> 新学习查找反馈::推进(新自我消息处理结果& out,
    const 新学习交接上下文& 域,新_自我工作线程类& 工,新_任务管理线程类& 管,
    新_方法类& 方法,std::stop_token 停,
    const std::function<bool(const 新词典学习发现&)>& 提交定向,
    const std::function<bool(const 新方法学习请求&)>& 提交方向,
    const std::function<std::optional<bool>(const 新缺失方法信息&,新学习记录标识,稳定编码)>& 交接方法,
    const std::function<新自我筹办裁决接收状态(const 新自我筹办裁决&)>& 交回) {
    const auto& a=*out.原消息.筹办反馈;
    const auto& w=a.原工作;
    const auto& p=w.学习查找->来源;
    const auto 记录失败=[&](int 行) {
        (void)记录运行日志(L"自我线程",L"学习查找反馈核验未通过",
            L"行="+std::to_wstring(行)+L" T="+std::to_wstring(p.T.值)+L" D="+std::to_wstring(p.D.值)
            +L" 工作="+std::to_wstring(w.工作编号)+L" 用途="+std::to_wstring(static_cast<unsigned>(w.学习查找->用途))
            +L" 状态="+std::to_wstring(out.筹办独立读回 ? static_cast<int>(out.筹办独立读回->状态) : -1));
        return S::工程停止;
    };
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
    const auto 记=[&](const wchar_t* stage,int value,int detail=0) noexcept {
        try {
            (void)调试日志<调试切片::TASK_SCHEDULING>(L"自我线程",L"学习查找反馈",[&]{
                return L"W="+std::to_wstring(w.工作编号)+L" T="+std::to_wstring(p.T.值)+L" "+stage
                    +L"="+std::to_wstring(value)+L" detail="+std::to_wstring(detail);
            });
        } catch (...) {}
    };
#endif
    if (停.stop_requested()) return {};
    out.筹办独立读回=管.读取最近筹办结果(a.任务节点);
    if (!out.筹办独立读回 || out.筹办独立读回->原工作!=w) {
        if (!退出核收(工)) return {};
        return S::任务筹办定位已变化;
    }
    const auto& b=*out.筹办独立读回;
    if (w.学习查找->用途==新学习查找用途::检查条件) {
        if (!待交 && b.工作结果 && b.工作结果->方向许可依据) {
            const auto& y=*b.工作结果;
            const auto& r=y.学习查找;
            const auto& v=*y.方向许可依据;
            if (!r || !r->条件 || !r->依据 || !r->依据->资格.信息
                || y.原请求!=w || r->工作号!=w.工作编号 || r->定位!=*w.学习查找
                || b.状态!=新任务筹办处理状态::条件筹办已完成 || !核对条件候选(b,*r)
                || !y.执行组织交付 || !y.执行组织交付->组织 || !b.条件筹办 || b.条件筹办!=y.条件筹办
                || !b.条件筹办->候选已完整核验 || b.条件筹办->候选材料节点!=w.学习查找->当前材料
                || !y.方向选择 || y.方向选择->状态!=新任务方法选择状态::已选定
                || v.状态!=新任务治理执行方向核验状态::已核验可执行 || v.任务节点!=p.T
                || !v.本能采用 || v.本能采用!=y.方向选择->本能采用 || !v.结果获取方案
                || v.方法节点!=r->条件->方法 || v.配对节点!=y.方向选择->配对节点
                || v.结果节点!=v.本能采用->来源结果节点) return 记录失败(__LINE__);
            新任务治理本能执行请求 q;
            q.任务节点=p.T;q.方法节点=v.方法节点;q.配对节点=v.配对节点;q.结果节点=v.结果节点;
            q.自我存在节点=r->依据->资格.信息->需求.自我;
            q.安全需求节点=安全根需求节点;q.服务需求节点=服务根需求节点;
            q.本能采用=v.本能采用;q.参数绑定组=v.本能采用->参数绑定组;
            q.预计变化阶段组=v.预计变化阶段组;q.结果获取方案=*v.结果获取方案;
            if (q.结果获取方案.方向询问需求节点) {
                if (p.子项 || !w.方向组织票 || w.方向组织票->工作号!=w.工作编号
                    || !y.方向询问定义 || v.结果获取方案!=y.方向询问方案
                    || !r->核同方向筹办(*y.执行组织交付->组织,*b.条件筹办,*y.方向选择)
                    || !v.安全当前结果 || !v.服务当前结果 || !v.任务目标当前结果
                    || v.任务目标当前结果->状态!=新需求当前满足状态::当前值不存在
                    || !v.冲突需求查找 || v.冲突需求查找->状态!=新冲突需求查找状态::无冲突
                    || !v.预计变化阶段组.empty()) return 记录失败(__LINE__);
                q.方向工作=r;q.方向询问定义=y.方向询问定义;
            } else {
                const auto& c=*r->条件;
                if (!p.子项 || !w.学习查找->检查票 || b.条件筹办!=b.独立条件筹办
                    || !c.唯一查阅配对() || !c.材料特征 || c.查阅发现->任务节点!=p.T
                    || c.查阅发现->需求节点!=p.D || c.查阅发现->方法节点!=c.方法
                    || v.配对节点!=c.配对.front() || v.本能采用->执行分支节点!=c.分支) return 记录失败(__LINE__);
            }
            if (!q.完整()) return 记录失败(__LINE__);
            新自我执行前判断 j;
            j.任务节点=p.T;j.方法节点=q.方法节点;j.配对节点=q.配对节点;j.结果节点=q.结果节点;
            j.状态=新自我执行前判断状态::允许执行;
            j.本能执行请求=std::move(q);
            新自我筹办裁决 c{a,K::可进入执行前判断};
            c.唯一具备方法节点=v.方法节点;c.唯一具备配对节点=v.配对节点;c.唯一对应结果节点=v.结果节点;
            c.本能采用=v.本能采用;c.执行前判断=std::move(j);
            out.执行方向核验=v;
            待交=std::move(c);
        }
        if (!待交 && !p.子项 && b.工作结果 && b.工作结果->学习查找
            && b.工作结果->学习查找->可学方向询问()) {
            const auto& r=b.工作结果->学习查找;
            if (b.工作结果->原请求!=w || b.状态!=新任务筹办处理状态::条件筹办已完成
                || r->工作号!=w.工作编号 || r->定位!=*w.学习查找 || !核对条件候选(b,*r)) return 记录失败(__LINE__);
            新方法学习请求 q;
            q.方法节点=r->条件->方法;
            q.方向定向输入=r;
            if (!提交方向(q)) return {};
            待交=新自我筹办裁决{a,K::等待材料};
        }
        if (!待交 && p.子项 && !b.学习材料核收) {
            if (!b.工作结果 || b.工作结果->原请求!=w || !b.工作结果->学习查找
                || !w.学习查找->检查票 || b.状态!=新任务筹办处理状态::条件筹办已完成)
                return 记录失败(__LINE__);
            const auto& r=*b.工作结果->学习查找;
            if (r.工作号!=w.工作编号 || r.定位!=*w.学习查找 || !r.条件 || !r.条件->查阅发现
                || !r.条件->材料特征 || r.判断!=新学习查找判断::条件已核
                || r.状态!=新学习激活读取状态::已读取) return 记录失败(__LINE__);
            const auto& d=*r.条件->查阅发现;
            if (d.任务节点!=p.T || d.需求节点!=p.D || d.方法节点!=r.条件->方法) return 记录失败(__LINE__);
            if (d.处置!=新词典学习处置::可提交学习 || d.学习请求组.empty()) return 记录失败(__LINE__);
            if (!提交定向(d)) return {};
            待交=新自我筹办裁决{a,K::等待材料};
        }
        if (!待交 && 子项交接) {
            const auto& r=子项交接->请求;
            if (!b.学习材料核收 || r.材料核收!=b.学习材料核收 || r.查找!=w.学习查找)
                return 记录失败(__LINE__);
            auto s=推进材料承接(*子项交接,工,管,停);
            if (!s || *s!=S::任务已承接) return s;
            待交=新自我筹办裁决{a,K::等待材料};
        }
        if (!待交) {
            auto s=推进材料子项(*this,b,域,工,停);
            if (s || !待交) return s;
        }
    } else if (!同一空集(b)) {
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
        记(L"原空集核对",0,int(b.状态));
#endif
        return 记录失败(__LINE__);
    }
    if (!待交 && !在途.valid()) {
        if (!请求.工作编号) {
            请求={域.取号(),&域,p.记录,p.来源序号,p.步骤,p.修订,p.交接号,新学习取材阶段::核查找缺口,p.D,p.T,p.Vt,
                新学习查找定位{p,新学习查找用途::等待复核,b.独立消费->读回.材料节点,w.工作编号}};
            if (!请求.工作编号) return 记录失败(__LINE__);
        }
        const auto 交=工.提交学习取材(std::make_shared<const 新学习取材请求>(请求));
        using A=新自我工作接收状态;
        if (交.状态==A::已接收 || 交.状态==A::精确重复) 在途=交.处理结果;
        else if (交.状态!=A::已有扫描 && 交.状态!=A::资源失败 && !停.stop_requested()) return 记录失败(__LINE__);
        return {};
    }
    if (!待交) {
        if (在途.wait_for(std::chrono::milliseconds(0))!=std::future_status::ready) return {};
        auto y=在途.get();
        if (!退出核收(工)) return 记录失败(__LINE__);
        const auto n=请求.工作编号;
        请求.工作编号=0;
        if (!y || 停.stop_requested()) return {};
        const auto& r=y->查找;
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
        记(L"取材",r ? int(r->状态) : -1,r ? int(r->判断) : int(y->状态));
        记(L"范围",int(y->词条范围.状态),int(y->词条范围.完整保护组.size()));
#endif
        if (!r) return y->状态==新学习治理状态::输入不合法 ? std::optional{记录失败(__LINE__)}:std::nullopt;
        if (r->工作号!=n || r->定位!=请求.查找) return 记录失败(__LINE__);
        if (r->状态==R::资源失败 || r->状态==R::材料未齐) return {};
        if (r->状态!=R::已读取 && r->状态!=R::需重读 && r->状态!=R::尚未承接) return 记录失败(__LINE__);
        auto k=K::任务状态变化;
        if (r->状态==R::已读取 && r->判断==J::仍等知识) {
            if (!r->闭包.empty() || !r->当前 || r->当前!=b.独立消费->读回.材料 || !r->依据
                || !r->依据->资格.信息 || !y->原记录.记录) return 记录失败(__LINE__);
            const auto& x=*r->依据->资格.信息;
            if (x.实例号!=p.实例号 || x.需求.自我!=域.队列.自我 || x.需求.记录!=p.记录
                || x.需求.需求!=p.D || x.任务!=p.T || x.虚拟存在!=p.Vt || x.保护.empty()
                || p.子项 || x.父需求 || x.需求.子项 || !p.来源序号) return 记录失败(__LINE__);
            const auto& rec=*y->原记录.记录;
            if (x.记录修订!=p.修订 || rec.修订!=p.修订 || rec.所求!=x.所求
                || p.来源序号>rec.来源组.size()) return 记录失败(__LINE__);
            const auto& 源=rec.来源组[p.来源序号-1];
            if (源.需求!=p.D || 源.任务!=p.T || 源.进度!=新学习进度::已承接
                || 源.步骤!=p.步骤 || 源.交接号!=p.交接号) return 记录失败(__LINE__);

            // 名称学习缺另一项能力，才有独立的求方法目标。已有 H 的学习本身查无方法，
            // 只能订阅知识变化，不能再按原效果派生 H 或把本次的词条范围套给别的目标。
            const bool 可求方法=x.所求.种类==新学习缺口::首次名称;
            const auto& e=y->词条范围;
            if (可求方法) {
                if (y->状态==新学习治理状态::未就绪 || e.状态==正式结构操作状态::前提已变化
                    || e.状态==正式结构操作状态::依赖未就绪) return {};
                if (!域.方法目标 || !x.名称特征 || x.需求.缺失头.值 || x.需求.目标!=域.目标
                    || x.所求.对象!=x.需求.词条 || x.所求.特征类型!=域.目标.目标特征类型概念节点
                    || e.状态!=正式结构操作状态::已读取 || !e.信息 || e.完整保护组.empty()) return 记录失败(__LINE__);
            }
            auto 保护=x.保护;
            for (const auto& v:e.完整保护组) {
                const auto i=std::ranges::find_if(保护,[&](const auto& a){return a.结构.节点.编码==v.结构.节点.编码;});
                if (i==保护.end()) 保护.push_back(v);
                else if (i->结构.字段组!=v.结构.字段组 || i->入向字段组!=v.入向字段组
                    || i->入向外部关系组!=v.入向外部关系组 || i->出向外部关系组!=v.出向外部关系组) return {};
            }
            const auto 核=全局基础数据集.核验联合节点预期(保护);
            if (核==基础节点组追加状态::资源失败) return {};
            if (核!=基础节点组追加状态::已完成 && 核!=基础节点组追加状态::预期不符) return 记录失败(__LINE__);
            if (核==基础节点组追加状态::已完成 && 域.学习.允许交接(p.实例号)) {
                if (!可求方法) k=K::当前无可用方法;
                else {
                    const auto q=组织缺口(x,e.信息->节点);
                    std::optional<新缺失方法信息> head;
                    if (未明) {
                        if (*未明!=q) return 记录失败(__LINE__);
                        for (const auto& h:方法.查询缺失方法列表()) if (h.定义==q) head=h;
                    }
                    if (!head) {
                        未明=q;
                        const auto h=方法.登记缺失方法(q);
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
                        记(L"登记缺失方法",int(h.状态),int(h.信息.has_value()));
#endif
                        if (h.状态==新方法操作状态::资源失败 || h.状态==新方法操作状态::定义前提已变化) return {};
                        if (h.状态!=新方法操作状态::已建立 && h.状态!=新方法操作状态::已找到) return 记录失败(__LINE__);
                        head=h.信息;
                    }
                    if (!head || head->定义!=q) return 记录失败(__LINE__);
                    if (方法.读取缺失方法(head->方法头节点)!=head) return {};
                    const auto C=r->当前->节点;
                    if (!已交方法) {
                        const 新学习承接核对 发起{x.实例号,x.需求.自我,p.记录,p.修订,x.所求,
                            p.来源序号,p.步骤,p.交接号,源.来源,p.D,p.T};
                        新学习来源 来源{};
                        来源.材料=head->方法头节点;
                        来源.阶段=C;
                        来源.查验依据={p.D,p.T,C};
                        const 新学习所求 求{新学习缺口::方法,来源.材料,域.方法目标->目标特征类型概念节点,e.信息->节点};
                        const auto 建=域.学习.提交并提醒({x.需求.自我,p.记录.队列,求,来源,{},true,x.实例号},&发起,&保护);
                        using G=新学习治理状态;
                        if (建.状态==G::资源失败 || 建.状态==G::前提已变化 || 建.状态==G::已停止) return {};
                        if (建.状态!=G::已建立 && 建.状态!=G::已补充 && 建.状态!=G::已复用) return 记录失败(__LINE__);
                        已交方法=建.记录;
                    }
                    const auto 已交=交接方法(*head,*已交方法,C);
                    if (!已交) return {};
                    if (*已交) k=K::当前无可用方法;
                }
            }
        }
        待交=新自我筹办裁决{a,k};
    }
    if (停.stop_requested()) return {};
    out.筹办裁决=待交;
    out.筹办裁决接收状态=交回(*待交);
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
    记(L"管理接收",int(*out.筹办裁决接收状态),int(待交->状态));
#endif
    using C=新自我筹办裁决接收状态;
    switch (*out.筹办裁决接收状态) {
    case C::精确重复: case C::已接收: return S::任务筹办已裁决;
    case C::资源失败: return {};
    case C::已停止接收: return S::任务管理未就绪;
    case C::定位已变化: return S::任务筹办定位已变化;
    default: return 记录失败(__LINE__);
    }
}
} // namespace 海中鱼巣
