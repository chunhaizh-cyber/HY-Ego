#include "字段询问.本能运行服务.h"
#include "../领域/学习.未决记录.h"
#include "../领域/任务.学习查找.h"
#include "../领域/语言.方向称名.h"
#include "../领域/语言含义图.数据.h"
#include "../线程/新_任务管理线程类.h"
#include "字段询问.语言服务.h"
#include "方向询问.交付.h"
#include "正式表达需求.h"
#include "../领域/新_任务类.h"
#include "表达.组织.h"
#include "表达.基础语言.h"
#include "../领域/新_语言类.h"
#include "../领域/新_自然语言世界树类.h"
#include "新_世界树类.h"
#include "新_外设世界树类.h"
#include "../领域/新_方法类.h"
#include "../领域/新_需求类.h"
#include "../领域/新_本能函数管理类.h"
#include "../领域/新_存在类.h"
#include "../领域/新_特征类.h"
#include "../领域/新_动态类.h"
#include "../领域/概念_存在类.h"
#include "../领域/概念_特征类.h"
#include "../适配/适配器.UTC时钟.h"
#include "../核心/容错检查.h"
#include "../核心/日志系统.h"
#include <algorithm>
#include <condition_variable>
#include <map>
#include <mutex>
#include <stdexcept>
#include <set>
#include <utility>

namespace 海中鱼巣 {
extern thread_local int 字段询问材料诊断行;
thread_local int 字段询问运行核对行=0;
namespace {
void 要求(bool ok,const char* text) { if (!ok) throw std::logic_error(text); }

// 动作、窗口输出特征和来源场景会追加引用。保留原有证据，只接纳本次已正式读回的追加边。
bool 核同留档取材保护(std::vector<基础联合节点快照>& 保护,
    const std::vector<稳定编码>& 新节点, const 基础联合节点快照& 输出特征保护) {
    std::map<稳定编码, const 基础联合节点快照*> 原快照;
    std::vector<稳定编码> 节点组;
    节点组.reserve(保护.size());
    for (const auto& 项 : 保护) {
        const auto 节点 = 项.结构.节点.编码;
        if (!原快照.emplace(节点, &项).second) return false;
        节点组.push_back(节点);
    }
    auto 读取 = 全局基础数据集.查询节点组完整结构(节点组);
    if (读取.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (读取.状态 != 基础结构操作状态::已完成 || 读取.节点组.size() != 保护.size()) return false;

    const auto 本次新节点 = [&](稳定编码 n) {
        return std::ranges::find(新节点, n) != 新节点.end();
    };
    const auto 保留原关系 = [](const auto& 原, const auto& 当前, const auto& 允许追加) {
        auto 旧 = 原.begin();
        for (const auto& 项 : 当前) {
            if (旧 != 原.end() && 旧->编码 == 项.编码) {
                if (*旧 != 项) return false;
                ++旧;
            } else if (!允许追加(项)) {
                return false;
            }
        }
        return 旧 == 原.end();
    };
    for (const auto& 项 : 读取.节点组) {
        if (!项.快照) return false;
        const auto& 旧 = *原快照.at(项.查询节点);
        const auto& 当前 = *项.快照;
        if (旧.结构.节点 != 当前.结构.节点 || 旧.结构.字段组 != 当前.结构.字段组
            || !保留原关系(旧.入向字段组, 当前.入向字段组, [&](const auto& r) {
                return 本次新节点(r.所属节点)
                    || (r.所属节点 == 输出特征保护.结构.节点.编码
                        && std::ranges::find(输出特征保护.结构.字段组, r) != 输出特征保护.结构.字段组.end());
            })
            || !保留原关系(旧.入向外部关系组, 当前.入向外部关系组,
                [&](const auto& r) { return 本次新节点(r.源节点); })
            || !保留原关系(旧.出向外部关系组, 当前.出向外部关系组,
                [&](const auto& r) { return 本次新节点(r.目标节点); })) {
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
            (void)记录运行日志(L"字段询问", L"留档取材复核", L"发生其它变化的节点="+std::to_wstring(项.查询节点.值));
#endif
            return false;
        }
    }
    const auto 输出节点 = 输出特征保护.结构.节点.编码;
    const auto 输出当前 = std::ranges::find_if(读取.节点组, [&](const auto& 项) { return 项.查询节点 == 输出节点; });
    if (输出当前 != 读取.节点组.end()
        && 输出当前->快照->结构.字段组 != 输出特征保护.结构.字段组) return false;

    保护.clear();
    for (auto& 项 : 读取.节点组) 保护.push_back(std::move(*项.快照));
    if (输出当前 == 读取.节点组.end()) 保护.push_back(输出特征保护);
    return true;
}



std::optional<稳定编码> 读取待完善需求概念栏(const 新字段询问材料& 材料, 稳定编码 角色) {
    const auto& 需求 = 材料.待完善需求;
    if (!需求.信息 || 需求.信息->信息节点 != 材料.定位.信息节点 || 需求.完整保护组.empty())
        return {};
    const auto& 条目 = 需求.信息->直接内容组;
    const auto i = std::ranges::find(条目, 角色, &正式直接内容项::特征类型);
    if (i == 条目.end() || std::ranges::count(条目, 角色, &正式直接内容项::特征类型) != 1
        || i->内容.状态 != 正式内容值状态::已知 || i->内容.种类 != 正式内容值种类::概念引用
        || !i->内容.值) return {};
    const auto* 编码 = std::get_if<稳定编码>(&*i->内容.值);
    return 编码 && 有效(*编码) ? std::optional{*编码} : std::nullopt;
}
}
struct 字段询问本能运行服务::实现 final {
    实现(新_世界树类& w,新_外设世界树类& p,新_方法类& m,新_需求类& d,
        新_存在类& e,新_特征类& f,新_动态类& a,概念_存在类& ec,概念_特征类& fc,
        新_语言类& owner,新_自然语言世界树类& world,std::shared_ptr<const 新字段询问语言接口> l,新_任务类* 表达任务) noexcept
        : 世界(w),外设(p),方法(m),需求(d),存在(e),特征(f),动态(a),存在概念(ec),特征概念(fc),语言owner(owner),语言世界(world),语言(std::move(l)),表达任务所有者(表达任务) {}
    新_世界树类& 世界;新_外设世界树类& 外设;新_方法类& 方法;新_需求类& 需求;
    新_存在类& 存在;新_特征类& 特征;新_动态类& 动态;概念_存在类& 存在概念;概念_特征类& 特征概念;
    新_语言类& 语言owner;新_自然语言世界树类& 语言世界;
    std::shared_ptr<const 新字段询问语言接口> 语言;
    新_任务类* const 表达任务所有者;
    新_任务管理线程类* 管理{};
    稳定编码 完成服务{};
    bool 仍获告知授权(const 新服务反馈授权&) const;
    新服务反馈状态 读取反馈依据(const 新服务反馈授权&,正式表达需求&,
        std::vector<基础联合节点快照>&,基础只读预期&) const;
    mutable std::mutex 锁;mutable std::condition_variable 空闲;
    mutable std::size_t 活动=0;bool 已关闭=false;
    std::optional<新字段询问登记配置> 配置;
    std::map<稳定编码,稳定编码> 自建调用;
    std::optional<新本能函数本次条件结果对> 准备并提交窗口表达(
        const 方法参数场景&, const 字段询问本能运行服务&);
    struct 租约 final {
        const 实现& s;
        bool 已取得 = false;
        explicit 租约(const 实现& v, bool 允许未装配 = false):s(v) {
            std::lock_guard lock(s.锁);
            已取得 = !s.已关闭 && s.配置.has_value();
            要求(已取得 || 允许未装配,"field question runtime closed");
            if (已取得) ++s.活动;
        }
        ~租约() {
            if (!已取得) return;
            std::lock_guard lock(s.锁);
            --s.活动;
            s.空闲.notify_all();
        }
    };
};
字段询问本能运行服务::字段询问本能运行服务(新_世界树类& w,新_外设世界树类& p,
    新_方法类& m,新_需求类& d,新_存在类& e,新_特征类& f,新_动态类& a,
    概念_存在类& ec,概念_特征类& fc,新_语言类& owner,新_自然语言世界树类& world,
    std::shared_ptr<const 新字段询问语言接口> l,新_任务类* 表达任务,
    新_任务管理线程类* 管理,稳定编码 完成服务) noexcept
    :实现_(std::make_unique<实现>(w,p,m,d,e,f,a,ec,fc,owner,world,std::move(l),表达任务)) {
    实现_->管理=管理;
    实现_->完成服务=完成服务;
}
字段询问本能运行服务::~字段询问本能运行服务()=default;
bool 字段询问本能运行服务::初始化(const 新字段询问登记配置& c) noexcept {
    try {
        auto& s=*实现_;std::lock_guard lock(s.锁);
        要求(!s.已关闭 && s.语言,"field question initialization dependency unavailable");
        if (s.配置) { 要求(*s.配置==c,"field question immutable configuration mismatch");return true; }
        for (const auto id:{c.需求根概念,c.自我范围概念,c.交互者特征类型,c.通用存在概念,c.输出队列类型,c.外设场景标识类型,
            c.语言节点,c.第三方指代概念,c.需求主体类型,c.需求目标存在类型,
            c.需求目标特征类型,c.补问需求概念,c.需求目标形式类型,c.需求目标值域类型,c.需求目标方向类型})
            要求(有效(id),"field question configuration identity missing");
        要求(c.支持字段类型组.size()==6,"field question supported slot count invalid");
        std::set<稳定编码> unique;
        for (const auto id:c.支持字段类型组)
            要求(有效(id) && unique.insert(id).second,"field question supported slot identity invalid or repeated");
        s.配置=c;return true;
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"字段询问初始化",L"字段询问初始化工程错误。"); }
}
void 字段询问本能运行服务::关闭() noexcept {
    try { auto& s=*实现_;std::unique_lock lock(s.锁);s.已关闭=true;s.空闲.wait(lock,[&]{return s.活动==0;}); }
    catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"字段询问关闭",L"字段询问关闭工程错误。"); }
}
std::optional<新字段询问登记配置> 字段询问本能运行服务::读取登记材料() const noexcept {
    try { auto& s=*实现_;std::lock_guard lock(s.锁);return s.已关闭 ? std::nullopt : s.配置; }
    catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"字段询问登记材料",L"字段询问登记材料读取错误。"); }
}

namespace {

void 取关注节点自身读据(std::vector<基础联合节点快照>& 关注保护,
    稳定编码 节点, 基础只读预期& 读据) {
    const auto 同节点 = [节点](const auto& 快照) { return 快照.结构.节点.编码 == 节点; };
    const auto 原快照 = std::ranges::find_if(关注保护, 同节点);
    要求(有效(节点) && 原快照 != 关注保护.end()
        && std::find_if(原快照 + 1, 关注保护.end(), 同节点) == 关注保护.end(),
        "focused interaction evidence is missing or ambiguous");
    读据.节点组.push_back(原快照->结构.节点);
    读据.字段集合组.push_back({节点, {}, {}, std::move(原快照->结构.字段组)});
    for (const bool 出向 : {false, true}) {
        const auto& 关系组 = 出向 ? 原快照->出向外部关系组 : 原快照->入向外部关系组;
        for (const auto 类型 : {基础外部关系类型::父子, 基础外部关系类型::兄弟}) {
            auto& 预期 = 读据.外部关系集合组.emplace_back(
                基础只读外部关系集合预期{节点, 出向, 类型, {}, {}, {}});
            for (const auto& 关系 : 关系组) {
                if (关系.类型 == 类型) 预期.关系组.push_back(关系);
            }
        }
    }
    关注保护.erase(原快照);
}

bool 核同同窗关注读据(const 基础只读预期& 读据) {
    using S = 基础节点组追加状态;
    const auto 状态 = 全局基础数据集.核验只读预期(读据);
    if (状态 == S::资源失败) throw std::bad_alloc{};
    if (状态 == S::预期不符 || 状态 == S::节点不存在 || 状态 == S::引用不存在) return false;
    要求(状态 == S::已完成, "question window focus evidence verification unavailable");
    return true;
}

}

新方向比较读回 字段询问本能运行服务::读取方向比较(const 新学习来源& s) const {
    using S=新方向取材状态;
    using R=新接收指代调用状态;
    using U=新语言含义采用状态;
    using B=新补问同窗副本状态;
    实现::租约 租用(*实现_,true);
    if (!租用.已取得) return {};
    const auto 有据=[&](稳定编码 id) {
        return 有效(id) && std::ranges::find(s.查验依据,id)!=s.查验依据.end();
    };
    if (!s.方向 || !有据(s.阶段) || !有效(s.原消息)) return {S::来源不符};
    const auto& 语言=实现_->语言owner;
    const auto 角色=语言.读取正式消息角色(s.原消息,新外设消息方向::接收);
    if (角色.状态==R::资源失败) return {S::资源失败};
    if (角色.状态==R::前提已变化 || 角色.状态==R::引用失效) return {S::需重读};
    if (角色.状态==R::未找到 || 角色.状态==R::材料未就绪) return {S::来源不符};
    要求(角色.状态==R::已完成 && 角色.信息.has_value(),"direction learning roles unavailable");
    const auto& r=*角色.信息;
    if (!r.事实 || !有据(*r.事实) || r.说话者!=s.说话者 || r.受话者!=s.受话者
        || r.消息.消息节点!=s.原消息 || r.消息.窗口节点!=s.原窗) return {S::来源不符};
    const auto& 文=r.消息.UTF8正文;
    要求(新_语言类::严格UTF8字节串有效(文),"direction learning input not UTF-8");
    const auto 长=std::ranges::count_if(文,[](unsigned char c){return (c&0xc0)!=0x80;});
    const 新接收认知来源键 键{s.原消息,0,static_cast<std::uint64_t>(长),{}};
    auto u=语言.读取正式接收统一含义(键);
    if (u.状态==U::资源失败) return {S::资源失败};
    if (u.状态==U::前提已变化) return {S::需重读};
    if (u.状态!=U::已采用 || !u.信息) return {S::来源不符};
    const auto& 原=*u.信息;
    const auto 端=解码方向称名(原);
    if (!端 || !有据(端->模式) || 原.节点!=s.阶段 || 原.网.身份!=s.阶段 || 原.来源!=键
        || 原.原文材料!=s.材料 || 原.语言!=s.方向->语言 || 原.说话者!=s.说话者 || 原.受话者!=s.受话者
        || 端->名称.节点!=s.方向->词条 || 端->比较.节点!=s.方向->比较概念
        || std::uint64_t(端->范围[0].起始)!=s.起始标量
        || std::uint64_t(端->范围[0].起始+端->范围[0].长度)!=s.结束标量) return {S::来源不符};
    if (!端->例证 && !端->明示方向) return {S::无例证};
    auto 窗=读取已租用同窗副本(s.原消息,*r.事实);
    if (窗.状态==B::未装配) return {};
    if (窗.状态==B::前提已变化) return {S::需重读};
    if (窗.状态!=B::已读取) return {S::待原窗};
    if (窗.本窗对端!=s.说话者 || 窗.自我!=s.受话者 || 窗.外部窗口!=s.原窗
        || 窗.临时场景!=r.内部交互场景) return {S::来源不符};
    if (!端->例证) {
        新方向比较读回 结果{S::无例证,s.原消息,s.阶段};
        结果.明示方向=端->明示方向;
        结果.同窗=std::move(窗);
        结果.含义保护=std::move(u.完整保护);
        return 结果;
    }
    const auto& 例=*端->例证;
    const auto 比=实现_->特征.按概念比较特征值(例.类型,例.值[0],例.值[1]);
    if (比.状态==新特征比较状态::资源失败) return {S::资源失败};
    if (比.状态==新特征比较状态::前提已变化) return {S::需重读};
    要求(比.状态==新特征比较状态::已完成 && 比.材料==新特征比较材料::双准确值
        && 比.数值类型==新特征比较数值类型::有向差值 && 比.比较值.has_value(),
        "verified direction example no longer comparable");
    const auto 差=*比.比较值;
    return {S::已读取,s.原消息,s.阶段,例.主体[0],例.主体[1],例.类型,例.单位,
        例.值[0],例.值[1],(差>0)-(差<0),std::move(窗),std::move(u.完整保护)};
}

新补问同窗副本读回 字段询问本能运行服务::读取补问同窗副本(稳定编码 原接收消息) const {
    实现::租约 租用(*实现_, true);
    if (!租用.已取得) return {};
    return 读取已租用同窗副本(原接收消息, {});
}

新补问同窗副本读回 字段询问本能运行服务::读取已租用同窗副本(
    稳定编码 原接收消息, std::optional<稳定编码> 限定原角色) const {
    using S = 新补问同窗副本状态;
    using E = 新外设事实状态;
    using R = 新接收指代调用状态;
    using P = 基础节点组追加状态;
    auto& 服务 = *实现_;
    auto 关注 = 服务.世界.读取自我关注交互场景保护();
    if (!关注.已配置) return {};
    新补问同窗副本读回 结果;
    结果.状态 = S::同窗材料未取得;
    结果.关注版本 = 关注.版本;
    结果.读到版本 = 关注.读到版本;
    const auto 已变化 = [&]() {
        新补问同窗副本读回 变化;
        变化.状态 = S::前提已变化;
        return 变化;
    };
    if (关注.前提已变化) return 已变化();
    if (!关注.场景) return 结果;
    const auto& 场景 = *关注.场景;
    // 只转换关注来源，其他读取来源的完整快照仍按原合同复核。
    取关注节点自身读据(关注.完整保护, 场景.父场景, 结果.直接父场景读据);
    取关注节点自身读据(关注.完整保护, 场景.自我, 结果.关注自我读据);

    const auto 消息 = 服务.外设.读取消息保护(原接收消息);
    if (消息.状态 == E::资源失败) throw std::bad_alloc{};
    if (消息.状态 == E::未找到 || 消息.状态 == E::未就绪) return 结果;
    要求(消息.状态 == E::已完成 && 消息.消息.has_value(),"original question source unreadable");
    if (消息.消息->来源.方向 != 新外设消息方向::接收
        || 消息.消息->场景节点 != 场景.来源.外设场景 || 消息.消息->窗口节点 != 场景.来源.外设窗口) return 结果;
    auto 角色 = 服务.语言owner.读取正式消息角色(原接收消息, 新外设消息方向::接收);
    if (角色.状态 == R::资源失败) throw std::bad_alloc{};
    if (角色.状态 == R::前提已变化 || 角色.状态 == R::引用失效) return 已变化();
    if (角色.状态 == R::未找到 || 角色.状态 == R::材料未就绪) return 结果;
    要求(角色.状态 == R::已完成 && 角色.信息.has_value(),"original question roles unreadable");
    if (!角色.信息->事实 || (限定原角色 && 角色.信息->事实 != 限定原角色)
        || 角色.信息->内部交互场景 != 场景.场景
        || 角色.信息->消息.消息节点 != 原接收消息 || 角色.信息->消息.场景节点 != 场景.来源.外设场景
        || 角色.信息->消息.窗口节点 != 场景.来源.外设窗口
        || 角色.信息->受话者 != 场景.自我 || 角色.信息->说话者 != 场景.本窗对端) return 结果;

    const auto 外部窗口 = 服务.外设.读取对话框来源(场景.来源.外设窗口);
    if (!外部窗口 || 外部窗口->定位.场景节点 != 场景.来源.外设场景 || !外部窗口->定位.输出队列特征) return 结果;
    const auto 确认 = 服务.外设.读取已确认临时场景来源(外部窗口->公开宿主会话, 外部窗口->对话框标识, true);
    if (确认.确认.状态 == E::资源失败) throw std::bad_alloc{};
    if (确认.确认.状态 == E::未找到 || 确认.确认.状态 == E::未就绪) return 结果;
    要求(确认.确认.状态 == E::已完成 || 确认.确认.状态 == E::无变化,"question window confirmation unreadable");
    if (!确认.本窗角色就绪 || 确认.确认.确认 != 场景.来源.确认 || 确认.确认.场景 != 场景.来源.外设场景
        || 确认.确认.窗口 != 场景.来源.外设窗口 || 确认.本窗外设对端 != 场景.来源.外设对端) return 结果;

    const auto 标识类型 = 服务.配置->外设场景标识类型;
    // 正式临时场景索引已核对窗口角色唯一且窗口直接属于此场景。
    const auto 模型 = 服务.存在.获取存在(场景.窗口副本);
    const auto 窗口 = 服务.存在.获取存在(场景.来源.外设窗口);
    if (!模型 || !窗口) return 已变化();
    const auto 队列 = *外部窗口->定位.输出队列特征;
    if (std::ranges::count(窗口->特征节点组, 队列) != 1 || !服务.特征.获取特征(队列)) return 已变化();

    std::optional<稳定编码> 标识特征;
    for (const auto 特征节点 : 模型->特征节点组) {
        const auto 特征 = 服务.特征.获取特征(特征节点);
        if (!特征) return 已变化();
        const auto 类型 = 服务.特征概念.比较单特征概念(特征->特征概念节点, 特征->特征概念节点);
        if (类型.特征类型根 != 标识类型) continue;
        const auto* 值 = 特征->当前值 ? std::get_if<std::int64_t>(&*特征->当前值) : nullptr;
        要求(!标识特征,"focused window model identifier is not unique");
        if (!值 || *值 <= 0 || static_cast<std::uint64_t>(*值) != 场景.来源.外设场景.值) return 已变化();
        标识特征 = 特征节点;
    }
    if (!标识特征) return 已变化();

    std::vector<稳定编码> 节点{场景.来源.外设场景, 场景.来源.外设窗口, 场景.来源.外设对端,
        场景.来源.确认, 队列, *标识特征, *角色.信息->事实};
    const auto& 关注保护 = 关注.完整保护;
    for (const auto* 保护 : {&关注保护, &消息.完整保护})
        for (const auto& 快照 : *保护) 节点.push_back(快照.结构.节点.编码);
    std::sort(节点.begin(), 节点.end());
    节点.erase(std::unique(节点.begin(), 节点.end()), 节点.end());
    auto 读取 = 全局基础数据集.查询节点组完整结构(节点);
    if (读取.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    要求(读取.状态 == 基础结构操作状态::已完成 && 读取.节点组.size() == 节点.size(),"question window evidence unreadable");
    for (auto& 项 : 读取.节点组) {
        if (!项.快照) return 已变化();
        结果.完整保护.push_back(std::move(*项.快照));
    }
    const auto 核验 = [](P 状态) {
        if (状态 == P::资源失败) throw std::bad_alloc{};
        if (状态 == P::预期不符) return false;
        要求(状态 == P::已完成,"question window evidence verification unavailable");
        return true;
    };
    if (!核验(全局基础数据集.核验联合节点预期(关注.完整保护))
        || !核同同窗关注读据(结果.直接父场景读据)
        || !核同同窗关注读据(结果.关注自我读据)
        || !核验(全局基础数据集.核验联合节点预期(消息.完整保护))
        || !核验(全局基础数据集.核验只读预期(角色.信息->证据预期))
        || 关注.版本->load(std::memory_order_acquire) != 关注.读到版本) return 已变化();
    结果.状态 = S::已读取;
    结果.直接父 = 场景.父场景;
    结果.临时场景 = 场景.场景;
    结果.自我 = 场景.自我;
    结果.窗口副本 = 场景.窗口副本;
    结果.标识特征 = *标识特征;
    结果.外设场景 = 场景.来源.外设场景;
    结果.外部窗口 = 场景.来源.外设窗口;
    结果.输出队列 = 队列;
    结果.本窗对端 = 场景.本窗对端;
    结果.原角色读据 = std::move(角色.信息->证据预期);
    return 结果;
}

新主动登记同窗读回 字段询问本能运行服务::读取主动登记同窗(
    稳定编码 自我, 稳定编码 服务对象, 稳定编码 登记状态) const {
    using S = 新补问同窗副本状态;
    using P = 基础节点组追加状态;
    const auto 未取 = [](S 状态) { return 新主动登记同窗读回{新补问同窗副本读回{状态}}; };
    auto& 服务 = *实现_;
    实现::租约 租用(服务, true);
    if (!租用.已取得) return {};
    const auto 关注 = 服务.世界.读取自我关注交互场景保护();
    if (!关注.已配置) return {};
    if (关注.前提已变化) return 未取(S::前提已变化);
    if (!关注.场景 || 关注.场景->自我 != 自我) return 未取(S::同窗材料未取得);
    const auto& 场景 = *关注.场景;
    const auto 身份 = 服务.世界.读取本窗身份认知(场景.场景);
    if (!身份 || 身份->场景 != 场景.场景 || 身份->原对端 != 场景.本窗对端
        || 身份->已知存在 != 服务对象) return 未取(S::同窗材料未取得);
    const auto 核登记 = [&](const std::optional<新活动服务登记结果>& r) {
        return r && r->状态 == 新活动服务登记状态::已处理 && r->被动动作
            && r->认知来源 == 身份->采用节点 && r->认知存在 == 服务对象 && r->服务状态节点 == 登记状态;
    };
    const auto 动作 = 服务.世界.读取本窗服务动作(身份->采用节点);
    if (!核登记(动作)) return 未取(S::同窗材料未取得);

    auto 窗 = 读取已租用同窗副本(身份->原消息, 身份->原角色);
    if (窗.状态 != S::已读取) return 未取(窗.状态);
    if (!窗.关注版本 || 窗.关注版本 != 关注.版本 || 窗.读到版本 != 关注.读到版本
        || 窗.直接父 != 场景.父场景 || 窗.临时场景 != 场景.场景 || 窗.自我 != 自我
        || 窗.窗口副本 != 场景.窗口副本 || 窗.本窗对端 != 场景.本窗对端
        || 窗.外设场景 != 场景.来源.外设场景 || 窗.外部窗口 != 场景.来源.外设窗口)
        return 未取(S::前提已变化);

    std::set<稳定编码> 补取{身份->采用节点, *动作->被动动作, 登记状态, 场景.场景};
    for (const auto& p : 窗.完整保护) 补取.erase(p.结构.节点.编码);
    if (!补取.empty()) {
        const std::vector<稳定编码> 节点(补取.begin(), 补取.end());
        auto 读取 = 全局基础数据集.查询节点组完整结构(节点);
        if (读取.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
        要求(读取.状态 == 基础结构操作状态::已完成 && 读取.节点组.size() == 节点.size(),
            "active question registration evidence unavailable");
        for (auto& 项 : 读取.节点组) {
            if (!项.快照) return 未取(S::前提已变化);
            要求(补取.erase(项.快照->结构.节点.编码) == 1, "registration evidence key mismatch");
            窗.完整保护.push_back(std::move(*项.快照));
        }
    }
    const auto 复读 = 服务.世界.读取本窗身份认知(场景.场景);
    const auto 复核 = 服务.世界.读取本窗服务动作(身份->采用节点);
    if (!复读 || 复读->采用节点 != 身份->采用节点 || 复读->场景 != 场景.场景
        || 复读->原消息 != 身份->原消息 || 复读->原角色 != 身份->原角色
        || 复读->已知存在 != 服务对象 || 复读->原对端 != 身份->原对端
        || !核登记(复核) || 复核->被动动作 != 动作->被动动作) return 未取(S::前提已变化);
    const auto 状态 = 全局基础数据集.核验联合节点预期(窗.完整保护);
    if (状态 == P::资源失败) throw std::bad_alloc{};
    if (状态 == P::预期不符 || 窗.关注版本->load(std::memory_order_acquire) != 窗.读到版本)
        return 未取(S::前提已变化);
    要求(状态 == P::已完成, "active question registration evidence rejected");
    return {std::move(窗), 身份->原消息, 身份->原角色, 身份->采用节点, *动作->被动动作, 登记状态};
}

bool 字段询问本能运行服务::实现::仍获告知授权(const 新服务反馈授权& a) const {
    if (!管理 || 管理->读取停止令牌().stop_requested()) return false;
    const auto b=管理->读取最近筹办结果(a.任务);
    const auto r=管理->读取最近自我筹办裁决(a.任务);
    return b && r && r->定位.原工作==b->原工作 && b->原工作.工作编号==a.原工作号
        && r->状态==新自我筹办裁决状态::当前无可用方法 && r->服务反馈==a;
}

// 只取本次筹办、已采用的原话和原窗。表达对象、特征及现实动作均不由这里补定。
新服务反馈状态 字段询问本能运行服务::实现::读取反馈依据(const 新服务反馈授权& a,
    正式表达需求& e,std::vector<基础联合节点快照>& 保护,基础只读预期& 预期) const {
    using S=新服务反馈状态;
    using C=特征概念规则状态;
    using D=新需求操作状态;
    if (!管理 || 管理->读取停止令牌().stop_requested()) return S::已停止;
    const auto r0=管理->读取最近自我筹办裁决(a.任务);
    if (!r0 || r0->服务反馈!=a || r0->状态!=新自我筹办裁决状态::当前无可用方法) return S::已失效;
    // 等待复核占用期间，最近筹办读口可暂时不交付。保留原事件，不能据此撤销授权。
    const auto b=管理->读取最近筹办结果(a.任务);
    if (!b) return S::暂缺;
    if (r0->定位.原工作!=b->原工作) return S::已失效;
    const auto t=表达任务所有者->获取任务(a.任务);
    if (!t || t->需求节点!=a.服务需求 || t->当前候选方法材料节点!=a.材料
        || (t->当前状态!=新任务状态::等待条件 && t->当前状态!=新任务状态::待检查条件))
        return S::已失效;
    // 查找已消费。按当前治理状态取得 T、虚拟存在及状态特征保护，不再消费候选。
    bool 匹配=false;
    const auto 状态=表达任务所有者->判断任务当前治理状态保护(a.任务,static_cast<std::int64_t>(t->当前状态),匹配,保护);
    if (状态==C::资源失败) throw std::bad_alloc{};
    if (状态==C::前提已变化 || (状态==C::已完成 && !匹配)) return S::暂缺;
    要求(状态==C::已完成 && !保护.empty(),"notice task evidence unavailable");
    const auto 批=全局基础数据集.查询节点组完整结构({a.材料});
    if (批.状态==基础结构操作状态::资源失败) throw std::bad_alloc{};
    要求(批.状态==基础结构操作状态::已完成 && 批.节点组.size()==1,"notice candidate evidence unavailable");
    if (!批.节点组.front().快照) return S::暂缺;
    保护.push_back(*批.节点组.front().快照);
    const auto c=表达任务所有者->获取当前候选方法材料(a.任务);
    if (!c || c->节点!=a.材料 || c->需求节点!=a.服务需求 || t->最近执行实例节点
        || b->原工作.工作编号!=a.原工作号 || !核服务查找结论(*b,*c) || 表达任务所有者->查询需求任务(a.服务需求)!=a.任务)
        return S::已失效;
    const auto p=需求.获取需求(a.服务需求);
    if (!p || p->活动状态!=新需求活动状态::活动 || p->来源类型!=新需求来源类型::同源对方需求
        || p->同源原需求节点!=a.原需求 || p->目标!=c->需求目标) return S::已失效;
    const auto 自我=p->需求主体存在节点;
    if (!有效(完成服务) || p->父需求节点!=完成服务 || p->执行域!=新需求执行域::自我执行
        || p->目标.引用内容定位) return S::已失效;
    std::optional<新缺失方法信息> 缺口;
    std::vector<基础联合节点快照> 方法保护;
    using H=新_方法类::方法谱系判断状态;
    const auto 头=方法.读取缺失方法来源保护(a.缺失方法头,缺口,方法保护);
    if (头==H::资源失败) throw std::bad_alloc{};
    if (头==H::前提已变化 || 头==H::依赖未就绪) return S::暂缺;
    if (头==H::错型) return S::已失效;
    要求(头==H::成立 && 缺口 && !方法保护.empty(),"service method gap corrupt");
    const auto& 定义=缺口->定义;
    if (缺口->方法头节点!=a.缺失方法头 || 定义.来源需求节点!=a.服务需求 || 定义.来源任务节点!=a.任务
        || 定义.方法头.涉及特征类型概念组!=std::vector<稳定编码>{p->目标.目标特征类型概念节点}
        || 定义.目标值域概念节点!=p->目标.目标值域概念节点 || 定义.目标比较关系概念节点!=p->目标.目标比较关系概念节点
        || 定义.目标变化方向概念节点.has_value()!=p->目标.目标变化方向.has_value()) return S::已失效;
    // 需求所有者沿首次接收认知来源重查唯一 D，含 U、原文范围和根路径保护。
    const auto d=需求.读取同源自我需求来源(a.服务需求,语言owner,特征);
    if (d.状态==D::资源失败) throw std::bad_alloc{};
    if (d.状态==D::前提已变化) return S::暂缺;
    if (d.状态!=D::已找到 || !d.信息 || d.信息->节点!=a.原需求 || !d.信息->首次接收认知来源
        || d.信息->活动状态!=新需求活动状态::活动 || d.信息->信息完善阶段!=新需求信息完善阶段::已完善
        || d.信息->完整目标!=新需求完整目标{p->目标存在节点,p->目标})
        return S::已失效;
    const auto& 源=*d.信息->首次接收认知来源;
    const auto M=源.键.接收消息节点;
    const auto h=需求.读取双栏答复主体(M); // 同窗主体读口只核身份认知和实际服务登记，不读取字段答案。
    if (h.状态==D::资源失败) throw std::bad_alloc{};
    if (h.状态!=D::已找到 || !h.来源 || h.自我!=自我) return S::暂缺;
    const auto r=语言owner.读取正式消息角色(M,新外设消息方向::接收);
    using R=新接收指代调用状态;
    if (r.状态==R::资源失败) throw std::bad_alloc{};
    要求(r.状态!=R::结构不一致,"notice message role corrupt");
    if (r.状态!=R::已完成 || !r.信息 || !r.信息->内部交互场景 || !r.信息->事实) return S::暂缺;
    const auto& m=*r.信息;
    if (m.说话者!=d.信息->需求主体存在节点 || m.受话者!=自我 || m.消息.消息节点!=M) return S::已失效;
    const auto 登记=世界.读取本窗服务动作(h.来源->认知采用);
    if (!登记 || 登记->状态!=新活动服务登记状态::已处理 || !登记->被动动作
        || 登记->认知来源!=h.来源->认知采用 || 登记->认知存在!=h.主体) return S::暂缺;
    const auto u=语言owner.读取接收需求含义(源.键);
    if (u.状态==新语言含义采用状态::资源失败) throw std::bad_alloc{};
    if (u.状态!=新语言含义采用状态::已采用 || !u.信息 || u.信息->节点!=源.采用含义节点
        || u.信息->说话者!=m.说话者 || u.信息->受话者!=自我) return S::暂缺;
    std::map<稳定编码,基础联合节点快照> 唯一;
    const auto 并=[&](const auto& 组) {
        if (组.empty()) return false;
        for (const auto& n:组) {
            const auto [i,新]=唯一.try_emplace(n.结构.节点.编码,n);
            const auto& old=i->second;
            if (!新 && (old.结构.字段组!=n.结构.字段组 || old.入向字段组!=n.入向字段组
                || old.入向外部关系组!=n.入向外部关系组 || old.出向外部关系组!=n.出向外部关系组)) return false;
        }
        return true;
    };
    if (!并(保护) || !并(方法保护) || !并(d.完整保护) || !并(h.完整保护) || !并(u.完整保护)) return S::暂缺;
    保护.clear();
    for (auto& [id,n]:唯一) 保护.push_back(std::move(n));
    预期=m.证据预期;
    e.表达用途=新表达用途::陈述;
    e.表达对象=正式表达外部服务结果{a.原需求,a.任务,a.材料,M,源.采用含义节点,*m.内部交互场景,
        配置->需求根概念,a.原工作号,a.缺失方法头};
    e.说话者={新指称类别::存在,自我,{}};
    e.受话者={新指称类别::存在,*m.说话者,{}};
    e.成文参数={u.信息->语言,m.消息.窗口节点,m.消息.场景节点,配置->第三方指代概念,配置->第三方别名关系};
    e.来源关联.触发需求节点=a.服务需求;
    return S::依据齐备;
}

新服务反馈回执 字段询问本能运行服务::准备服务反馈(const 新服务反馈授权& a,std::stop_token 停止) {
    using S=新服务反馈状态;
    auto& s=*实现_;
    实现::租约 lease(s,true);
    if (!lease.已取得 || !s.表达任务所有者 || 停止.stop_requested()) return {S::已停止};
    正式表达需求 e;
    std::vector<基础联合节点快照> 保护;
    基础只读预期 预期;
    const auto 状态=s.读取反馈依据(a,e,保护,预期);
    if (状态!=S::依据齐备) return {状态};
    if (const auto E=s.语言owner.查询服务反馈(a.任务,a.服务需求,a.原需求)) {
        const auto old=s.语言owner.读取正式表达需求(*E);
        要求(old.has_value(),"notice readback missing");
        const auto& 首次=std::get<正式表达外部服务结果>(old->表达对象);
        auto& 当前=std::get<正式表达外部服务结果>(e.表达对象);
        当前.候选材料=首次.候选材料;
        当前.原工作号=首次.原工作号;
        当前.缺失方法头=首次.缺失方法头;
        要求(*old==e,"notice source conflict");
        if (!s.外设.读取表达输出(*E) && (首次.候选材料!=a.材料 || 首次.原工作号!=a.原工作号
            || 首次.缺失方法头!=a.缺失方法头)) return {S::已失效};
        return {S::已发表,*E};
    }
    if (停止.stop_requested() || 已请求停止()) return {S::已停止};
    if (!s.仍获告知授权(a)) return {S::暂缺};
    const auto 发布=s.语言owner.建立或取得服务反馈(e,保护,预期);
    if (发布.状态==新字段表达需求发布状态::资源失败) throw std::bad_alloc{};
    if (发布.状态==新字段表达需求发布状态::前提已变化) return {S::暂缺};
    要求(发布.表达需求 && s.语言owner.查询服务反馈(a.任务,a.服务需求,a.原需求)==发布.表达需求
        && s.语言owner.读取正式表达需求(*发布.表达需求)==e,"notice publication inconsistent");
    return {S::已发表,*发布.表达需求};
}

新字段表达需求发布结果 字段询问本能运行服务::准备服务需求开放询问(
    const 新任务因果子需求提议& p,稳定编码 自我,std::stop_token 停止) {
    using S=新字段表达需求发布状态;
    using R=新主动目标栏取材状态;
    auto& s=*实现_;
    实现::租约 lease(s,true);
    if (!lease.已取得 || !s.表达任务所有者 || !p.依据 || 停止.stop_requested()) return {};
    新主动登记同窗读回 来源;
    std::vector<基础联合节点快照> 保护;
    基础只读预期 预期;
    const auto r=s.表达任务所有者->读取服务需求询问依据(p,自我,停止,来源,保护,预期);
    if (r==R::前提已变化) return {S::前提已变化};
    if (r!=R::已读取) return {};
    const auto& q=p.依据->请求;
    const auto H=q.来源前驱上下文->交互者.已验证人类组.front();
    const auto& w=来源.同窗;
    正式表达需求 e;
    e.表达对象=正式表达服务需求内容{q.父任务节点,H,w.临时场景,来源.身份采用,s.配置->需求根概念};
    e.说话者={新指称类别::存在,自我,{}};
    e.受话者={新指称类别::存在,w.本窗对端,{}};
    e.成文参数={s.配置->语言节点,w.外部窗口,w.外设场景,s.配置->第三方指代概念,s.配置->第三方别名关系};
    e.来源关联.触发需求节点=q.父需求节点;
    const auto 已有=s.语言owner.查询服务需求表达(q.父任务节点,q.父需求节点,H);
    if (已有) {
        if (s.语言owner.读取正式表达需求(*已有)!=e) return {S::来源冲突};
        return {S::已复用,已有};
    }
    新字段表达需求发布结果 发布{S::前提已变化};
    const bool 同窗=s.世界.以同窗关注执行(w.外设场景,w.外部窗口,w.自我,w.本窗对端,
        [&](const 新临时交互场景信息& 当前) {
            if (当前.场景!=w.临时场景 || 当前.父场景!=w.直接父 || 当前.窗口副本!=w.窗口副本
                || !w.关注版本 || w.关注版本->load(std::memory_order_acquire)!=w.读到版本
                || 停止.stop_requested() || 已请求停止()) return;
            发布=s.语言owner.建立或取得服务需求表达(e,保护,预期);
        });
    if (!同窗) return {S::前提已变化};
    if (发布.表达需求) {
        要求(s.语言owner.查询服务需求表达(q.父任务节点,q.父需求节点,H)==发布.表达需求
            && s.语言owner.读取正式表达需求(*发布.表达需求)==e,"open expression readback mismatch");
    }
    return 发布;
}

新方法建立结果 字段询问本能运行服务::登记询问学习方法() noexcept try {
    using S = 新方法操作状态;
    auto& s = *实现_;
    实现::租约 租(s, true);
    if (!租.已取得) return {S::尚未初始化, {}};
    const auto 范围 = s.存在概念.读取方向名称参数概念保护();
    const auto 槽 = s.特征概念.读取先天特征类型槽(先天特征类型槽::名称对应方向);
    if (槽.状态 == 特征概念规则状态::资源失败) return {S::资源失败, {}};
    if (范围.状态 == 正式结构操作状态::前提已变化 || 槽.状态 == 特征概念规则状态::前提已变化)
        return {S::定义前提已变化, {}};
    if (范围.状态 != 正式结构操作状态::已读取 || !范围.信息
        || 槽.状态 != 特征概念规则状态::已完成 || !槽.类型根) return {S::参数规格不合法, {}};
    const auto 声明 = 新_本能函数集::询问学习声明(范围.信息->节点, *槽.类型根, *s.配置);
    const auto 登记 = s.方法.确保本能方法登记(std::string(新本能函数登记名_询问学习), 声明);
    if (!登记.方法节点) return 登记;
    const auto 原 = s.方法.获取方法(*登记.方法节点);
    要求(原 && 原->节点 == *登记.方法节点 && 新_本能函数集::核同询问学习声明(*原, 声明),
        "name direction method declaration did not round trip");
    return 登记;
} catch (const std::bad_alloc&) { return {新方法操作状态::资源失败, {}}; }
catch (const std::exception& e) {
    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"询问学习登记", L"方向方法声明或读回失败。", e.what());
} catch (...) {
    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"询问学习登记", L"方向方法登记异常。");
}

新方法建立结果 字段询问本能运行服务::确保方法登记(const 新方法知识建立请求& q) noexcept {
    try {
        auto& s=*实现_;实现::租约 lease(s);
        // 先天被动结果配对已撤回（2026-11-10用户裁决 5380 v1.4）：只登记方法头、规格与必要条件，结果从实际运行学得。
        要求(q.条件结果组.empty(),"field question registration must not preset condition-result pairs");
        return s.方法.确保本能方法登记(std::string(新本能函数登记名_询问指定需求字段),q);
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"字段询问登记",L"字段询问方法登记错误。"); }
}
新方法建立结果 字段询问本能运行服务::确保需求信息询问方法登记(const 新方法知识建立请求& q) noexcept {
    try {
        auto& s=*实现_;实现::租约 lease(s);
        要求(q.条件结果组.empty(),"demand-info ask registration must not preset condition-result pairs");
        return s.方法.确保本能方法登记(std::string(新本能函数登记名_询问需求信息),q);
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"需求信息询问登记",L"需求信息询问方法登记错误。"); }
}
新方法建立结果 字段询问本能运行服务::确保窗口表达方法登记(
    const 新方法知识建立请求& 声明) noexcept {
    try {
        auto& s=*实现_;
        实现::租约 lease(s);
        要求(声明.条件结果组.empty(),"window expression registration must not preset results");
        return s.方法.确保本能方法登记(std::string(新本能函数登记名_向交互窗口表达),声明);
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"登记窗口表达方法",L"窗口表达方法登记失败。");
    }
}

新本能函数本次条件结果对 字段询问本能运行服务::执行询问学习(const 方法参数场景& 场景) {
    using G=新_本能函数管理类;
    using S=新本能函数执行状态;
    auto& s=*实现_;
    实现::租约 lease(s,true);
    新本能函数本次条件结果对 r;
    if (!lease.已取得 || !s.表达任务所有者) { r.结果.状态=S::依赖未装配; return r; }
    const auto X=G::读取本次执行实例(场景);
    const auto* q=X ? G::读取方向询问请求(场景,*X) : nullptr;
    if (!q || !q->方向工作 || !q->完整() || q->方法节点!=场景.方法节点()
        || q->参数绑定组!=场景.全部角色绑定() || q->本能采用->执行分支节点!=场景.执行分支节点()
        || 已请求停止()) return r;
    const auto& 原=*q->方向工作;
    const auto& e=*q->方向询问定义;
    const auto& w=原.条件->比较->同窗;
    const auto& 任务=*s.表达任务所有者;
    const auto x=任务.获取执行实例(*X);
    if (!x || x->任务节点!=q->任务节点 || x->方法节点!=q->方法节点 || x->本能采用!=q->本能采用
        || x->状态!=新任务执行状态::执行中 || x->普通动作节点 || x->结果获取方案!=q->结果获取方案
        || e.来源关联.触发需求节点!=x->执行服务需求 || !s.语言owner.读取学习询问(e).可发问()) return r;

    新本能函数本次条件 实参;
    实参.执行分支节点=场景.执行分支节点();
    for (const auto& b:q->参数绑定组) {
        auto& p=实参.参数角色组.emplace_back();
        p.有序引用=b.有序引用;
        p.世界场景节点=b.世界场景节点;
        if (b.有序引用->信息类型!=新方法参数信息类型::特征) continue;
        const auto f=s.特征.获取特征(b.有序引用->信息节点);
        if (!f) return r;
        if (b.有序引用->序号==2) {
            if (f->当前值) return r;
        } else {
            const auto* 号=f->当前值 ? std::get_if<std::int64_t>(&*f->当前值) : nullptr;
            if (!号 || *号<=0 || static_cast<std::uint64_t>(*号)!=w.外设场景.值) return r;
        }
        p.实际特征组.push_back({f->节点,f->当前值});
    }
    // 先记录本次询问动作。另一个表达任务才会操作输出队列。
    std::optional<稳定编码> 动作;
    s.世界.以同窗关注执行(w.外设场景,w.外部窗口,w.自我,w.本窗对端,
        [&](const 新临时交互场景信息& 当前) {
            if (当前.场景!=w.临时场景 || 当前.父场景!=w.直接父 || 当前.窗口副本!=w.窗口副本
                || w.关注版本->load()!=w.读到版本 || G::本次停止已请求()
                || !s.语言owner.读取学习询问(e).可发问()) return;
            const auto 时=UTC时钟适配器{}.读取当前UTC时间证据_v1({});
            要求(时.成功(),"direction inquiry UTC unavailable");
            G::标记本次动作入口(场景);
            const auto 建=s.世界.建立动作动态(w.直接父,{w.自我,q->方法节点,*X,w.窗口副本,{},
                {新状态时间语义::实例绝对UTC,时.证据->UTC纳秒}});
            要求(建.成功() && 建.动作建立结果 && 建.动作建立结果->动态节点,"direction inquiry action failed");
            动作=建.动作建立结果->动态节点;
        });
    if (!动作) return r;
    const auto 查=s.动态.按来源查询动作(*X);
    要求(查.状态==新动态操作状态::已完成 && 查.动作 && 查.动作->节点==动作,
        "direction inquiry action source mismatch");
    const auto 绑定=s.表达任务所有者->记录本能动作身份(q->任务节点,*X,*动作,s.动态);
    using O=新任务操作状态;
    要求(绑定==O::已修改 || 绑定==O::精确重复,"direction inquiry action binding failed");
    r.条件=std::move(实参);
    r.结果.动作动态节点=动作;
    const auto 交付=任务.发布方向询问结果(s.语言owner,s.世界,*X,*动作,e,原);
    using P=新字段表达需求发布状态;
    if (交付.状态==P::已建立 || 交付.状态==P::已复用) {
        要求(交付.表达需求.has_value(),"direction inquiry result absent");
        r.结果.状态=S::已按合同返回;
        r.结果.动作阶段=新本能函数动作阶段::已按函数合同返回;
        r.结果.结果取得状态=新本能函数结果取得状态::已取得;
    } else {
        要求(交付.状态==P::前提已变化 || 交付.状态==P::资源失败,"direction inquiry source conflict");
        r.结果.状态=S::动作结果未知;
        r.结果.动作阶段=新本能函数动作阶段::结果未知;
        r.结果.结果取得状态=新本能函数结果取得状态::待取得;
    }
    return r;
}

新本能函数本次条件结果对 字段询问本能运行服务::执行窗口表达(const 方法参数场景& 场景) {
    auto& s = *实现_;
    实现::租约 lease(s);
    auto 结果 = s.准备并提交窗口表达(场景, *this);
    // 空值只来自原问保存和输出提交以前的严格读据失配。
    if (!结果 && !已请求停止())
        结果 = s.准备并提交窗口表达(场景, *this);
    if (结果) return std::move(*结果);
    新本能函数本次条件结果对 未提交;
    未提交.条件.执行分支节点 = 场景.执行分支节点();
    return 未提交;
}

std::optional<新本能函数本次条件结果对> 字段询问本能运行服务::实现::准备并提交窗口表达(
    const 方法参数场景& 场景, const 字段询问本能运行服务& 服务) {
    新本能函数本次条件结果对 结果;
    结果.条件.执行分支节点=场景.执行分支节点();
    auto& s=*this;
    const auto X=新_本能函数管理类::读取本次执行实例(场景);
    const auto* 窗口实参=场景.查询参数(1);
    if (!s.表达任务所有者 || !X || !窗口实参 || 窗口实参->信息类型!=新方法参数信息类型::存在)
        return 结果;
    const auto 执行=s.表达任务所有者->获取执行实例(*X);
    if (!执行 || !执行->表达需求节点 || 执行->方法节点!=场景.方法节点()
        || 执行->状态!=新任务执行状态::执行中) return 结果;
    const auto 任务=s.表达任务所有者->获取任务(执行->任务节点);
    if (!任务 || 任务->表达需求节点!=执行->表达需求节点 || 任务->最近执行实例节点!=X
        || 任务->当前状态!=新任务状态::执行中) return 结果;

    const auto 表达=s.语言owner.读取正式表达需求(*执行->表达需求节点);
    if (!表达 || 表达->成文参数.交互窗口!=窗口实参->信息节点) return 结果;
    const auto 窗口=s.外设.读取对话框来源(表达->成文参数.交互窗口);
    if (!窗口 || 窗口->定位.场景节点!=表达->成文参数.交互作用域 || !窗口->定位.输出队列特征)
        return 结果;
    const auto 同窗提交=[&](const 新外设消息信息& 输出) {
        return 输出.表达需求==执行->表达需求节点 && 输出.场景节点==窗口->定位.场景节点
            && 输出.窗口节点==窗口->定位.窗口节点 && 输出.来源.方向==新外设消息方向::输出
            && 输出.来源.公开宿主会话==窗口->公开宿主会话 && 输出.来源.对话框标识==窗口->对话框标识
            && 输出.来源.来源序号!=0;
    };
    const auto 接纳输出=[&](const 新外设消息信息& 输出) {
        要求(同窗提交(输出),"expression output does not belong to expected window");
        结果.结果.状态=新本能函数执行状态::异步已受理;
        结果.结果.结果取得状态=新本能函数结果取得状态::待取得;
        结果.结果.表达提交=新正式表达提交回执{*执行->表达需求节点,输出.窗口节点,
            输出.消息节点,输出.来源.来源序号};
    };
    if (const auto* n=std::get_if<正式表达外部服务结果>(&表达->表达对象)) {
        结果.结果.状态=新本能函数执行状态::条件未具备;
        const auto E=*执行->表达需求节点;
        if (!表达->来源关联.触发需求节点 || 执行->表达窗口节点!=窗口实参->信息节点
            || !执行->表达执行场景节点 || 服务.已请求停止()) return 结果;
        const 新服务反馈授权 a{n->服务任务,*表达->来源关联.触发需求节点,n->原需求,n->候选材料,n->原工作号,n->缺失方法头};
        if (const auto o=s.外设.读取表达输出(E)) {
            接纳输出(*o);
            return 结果;
        }
        const auto 复核=[&](std::vector<基础联合节点快照>& 保护) {
            正式表达需求 e;
            基础只读预期 预期;
            if (读取反馈依据(a,e,保护,预期)!=新服务反馈状态::依据齐备 || e!=*表达
                || s.语言owner.查询服务反馈(a.任务,a.服务需求,a.原需求)!=E) return false;
            const auto t=s.表达任务所有者->获取任务(执行->任务节点);
            const auto x=s.表达任务所有者->获取执行实例(*X);
            if (!t || !x || t->当前状态!=新任务状态::执行中 || t->最近执行实例节点!=X
                || t->表达需求节点!=E || x->任务节点!=执行->任务节点 || x->表达需求节点!=E
                || x->方法节点!=执行->方法节点 || x->状态!=新任务执行状态::执行中
                || x->表达窗口节点!=执行->表达窗口节点 || x->表达显示回执) return false;
            const auto w=s.外设.读取对话框来源(e.成文参数.交互窗口);
            if (!w || w->定位!=窗口->定位 || w->公开宿主会话!=窗口->公开宿主会话
                || w->对话框标识!=窗口->对话框标识) return false;
            const auto 核=[](基础节点组追加状态 r) {
                using P=基础节点组追加状态;
                if (r==P::资源失败) throw std::bad_alloc{};
                要求(r==P::已完成 || r==P::预期不符,"notice evidence unavailable");
                return r==P::已完成;
            };
            return 核(全局基础数据集.核验只读预期(预期)) && 核(全局基础数据集.核验联合节点预期(保护))
                && 仍获告知授权(a) && !服务.已请求停止();
        };
        std::vector<基础联合节点快照> 保护;
        if (!复核(保护)) return 结果;
        if (!执行->普通动作节点) {
            const auto 动作=s.世界.建立动作动态(*执行->表达执行场景节点,
                {表达->说话者.节点,执行->方法节点,*X,窗口->定位.窗口节点,窗口->定位.输出队列特征,执行->开始时间});
            using A=新世界动作发布状态;
            if (动作.状态==A::资源失败) throw std::bad_alloc{};
            要求((动作.状态==A::已完成 || 动作.状态==A::精确重复) && 动作.动作建立结果
                && 动作.动作建立结果->动态节点,"notice action unavailable");
            const auto 绑定=s.表达任务所有者->记录本能动作身份(执行->任务节点,*X,*动作.动作建立结果->动态节点,s.动态);
            using O=新任务操作状态;
            if (绑定==O::资源失败) throw std::bad_alloc{};
            if (绑定==O::预期已变化) return std::nullopt;
            要求(绑定==O::已修改 || 绑定==O::精确重复,"notice action binding failed");
        }
        const auto 场=s.语言世界.建立或取得出站来源场景(E);
        if (场.状态==新来源子场景状态::资源失败) throw std::bad_alloc{};
        if (!场.信息) return 结果;
        保护.clear();
        if (!复核(保护)) return 结果;
        auto 文=s.语言->生成服务结果陈述(E,*表达,保护);
        if (文.状态!=新字段询问文字状态::已生成且唯一回读 || 文.完整保护.empty()) return 结果;
        文.含义网.所属语言场景=场.信息->场景节点;
        const auto 写=s.语言owner.建立或取得出站具体表达(场.信息->场景节点,文.含义网,文.所用组织知识节点,
            文.UTF8正文,E,{},{},文.完整保护);
        if (!写) return std::nullopt;
        std::vector<基础联合节点快照> 留档;
        const auto 读=s.语言owner.读取出站具体表达(E,&留档);
        要求(读 && 读->节点==写->节点 && 读->来源==E && 读->场景==场.信息->场景节点
            && 读->所用组织知识==文.所用组织知识节点 && 读->含义网==文.含义网
            && 读->候选话语原文==文.UTF8正文 && !读->正式被询定位 && !读->整数所求 && !留档.empty(),
            "notice text readback mismatch");
        保护.clear();
        if (!复核(保护)) return 结果;
        const auto 核档=全局基础数据集.核验联合节点预期(留档);
        if (核档==基础节点组追加状态::资源失败) throw std::bad_alloc{};
        if (核档!=基础节点组追加状态::已完成 || 服务.已请求停止()) return 结果;
        auto o=s.外设.读取表达输出(E);
        if (!o) {
            const auto 回=s.外设.提交输出({窗口->定位,文.UTF8正文,{},{},{},E});
            using O=新外设输出队列状态;
            if (回.状态==O::资源失败) throw std::bad_alloc{};
            if (回.状态!=O::已入列 && 回.状态!=O::已复用) return 结果;
            o=s.外设.读取表达输出(E);
            要求(回.消息 && o && 同窗提交(*回.消息) && o->消息节点==回.消息->消息节点
                && o->来源.来源序号==回.消息->来源.来源序号,"notice output submission mismatch");
        }
        要求(o->UTF8正文==文.UTF8正文,"notice output text mismatch");
        接纳输出(*o);
        return 结果;
    }
    const auto* 原字段=std::get_if<正式表达信息字段>(&表达->表达对象);
    const auto* 开放=std::get_if<正式表达服务需求内容>(&表达->表达对象);
    const auto* 方向=std::get_if<正式表达名称方向>(&表达->表达对象);
    if (方向 || 开放 || (原字段 && 原字段->角色==正式表达字段角色::目标栏)) {
        // 只有保护变化通过 nullopt 请求原 XE 重读，确定不适用不重派。
        结果.结果.状态=新本能函数执行状态::条件未具备;
        using S=新主动双栏交付状态;
        using P=基础节点组追加状态;
        const auto E=*执行->表达需求节点;
        const auto Q=*表达->来源关联.触发需求节点;
        // 方向问的 D 属于学习队列，不经普通需求任务反查。
        const auto T=方向 ? std::optional{方向->原任务} : s.表达任务所有者->查询需求任务(Q);
        // 方向问也可从管理线程直接调用，此时没有工作线程的本能停止守卫。
        要求(!方向 || s.管理,"direction delivery lacks task management");
        const auto 管理停止=方向 ? s.管理->读取停止令牌() : std::stop_token{};
        const auto 应停止=[&] { return 管理停止.stop_requested() || 服务.已请求停止(); };
        if (!T || 执行->表达窗口节点!=窗口->定位.窗口节点 || 应停止()) return 结果;
        const auto 核学习来源=[&] {
            const auto p=核方向交付来源(E,*表达,*窗口,*s.表达任务所有者,s.世界,s.外设,s.语言owner);
            if (p==P::资源失败) throw std::bad_alloc{};
            要求(p==P::已完成 || p==P::预期不符 || p==P::入口拒绝,"invalid direction delivery source");
            return p;
        };
        const auto 冻结=[&] { return s.表达任务所有者->读取主动双栏交付(*T,{}); };
        const auto 有效冻结=[&](const 新主动双栏交付读回& r) {
            return r.状态==S::本问已冻结 && r.冻结触发==Q && r.表达需求==E
                && r.原窗==窗口->定位.窗口节点 && r.定位.被问需求==原字段->定位.信息节点;
        };
        const auto 开放冻结有效=[&] {
            return *T==开放->原任务 && s.语言owner.查询服务需求表达(*T,Q,开放->服务对象)==E;
        };
        std::optional<新主动双栏交付读回> 原;
        if (开放) {
            if (!开放冻结有效()) return 结果;
        } else if (!方向) {
            原=冻结();
            if (原->状态==S::前提已变化) return std::nullopt;
            if (!有效冻结(*原)) return 结果;
        }
        const auto 场=s.语言世界.建立或取得出站来源场景(E);
        if (场.状态==新来源子场景状态::资源失败) throw std::bad_alloc{};
        if (!场.信息) return 结果;
        const auto 核所求=[&](const 新语言含义网& 网) {
            if (方向) {
                要求(取方向原问选项(网,*表达).size()==3 && 网.所属语言场景==场.信息->场景节点,
                    "direction question lost its source or choices");
                return;
            }
            if (开放) {
                要求(服务需求原问核同(网,*表达) && 网.所属语言场景==场.信息->场景节点,
                    "open question did not preserve service matter");
                return;
            }
            const auto 所求=读取双栏原问所求(网);
            要求(所求 && 所求->询问者==表达->说话者.节点 && 所求->受询者==表达->受话者.节点
                && 所求->需求主体==原->定位.需求主体 && 所求->目标存在.待求类型概念!=所求->目标特征类型.待求类型概念
                && 网.所属语言场景==场.信息->场景节点,"dual question roles or domains changed");
        };
        const auto 读原网=[&] {
            std::vector<基础联合节点快照> 保护;
            std::vector<新正式提问单选项> 选项;
            auto 网=s.语言owner.读取提问原含义(E,保护,&选项);
            if (网) {
                要求(网->身份 && 有效(*网->身份) && !保护.empty(),"missing stored question evidence");
                if (方向) {
                    const auto 映射=取方向原问选项(*网,*表达);
                    std::set<稳定编码> 节点;
                    要求(映射.size()==3 && 选项.size()==3,"missing direction choices");
                    for (const auto& 项:映射) {
                        const auto i=std::ranges::find(选项,项,&新正式提问单选项::绑定);
                        要求(i!=选项.end() && 有效(i->节点) && 节点.insert(i->节点).second,
                            "stored direction choice mismatch");
                    }
                } else 要求(选项.empty(),"unexpected choice in fill-in question");
                核所求(*网);
                网->身份.reset();
            }
            return 网;
        };
        const auto 旧网=读原网();
        if (const auto 旧=s.外设.读取表达输出(E)) {
            要求(旧网 && !旧->UTF8正文.empty(),"dual question output without meaning");
            接纳输出(*旧);
            return 结果;
        }
        if (方向) {
            const auto p=核学习来源();
            if (p==P::预期不符) return std::nullopt;
            if (p!=P::已完成 || 应停止()) return 结果;
        }
        const auto 文=方向 ? s.语言->生成名称方向询问(*表达)
            : 开放 ? s.语言->生成服务需求开放询问(*表达) : s.语言->生成双栏原问(*表达);
        if (文.状态==新字段询问文字状态::前提已变化) return std::nullopt;
        if (文.状态!=新字段询问文字状态::已生成且唯一回读) {
            结果.结果.状态=新本能函数执行状态::条件未具备;
            return 结果;
        }
        要求(!文.UTF8正文.empty() && !文.完整保护.empty() && !文.含义网.身份
            && (方向 ? 文.单选绑定组.size()==3 && 取方向原问选项(文.含义网,*表达)==文.单选绑定组
                     : 文.单选绑定组.empty()),"incomplete question or mismatched choices");
        auto 网=文.含义网;
        网.所属语言场景=场.信息->场景节点;
        核所求(网);
        if (旧网) 要求(*旧网==网,"conflicting stored dual question");
        const auto 仍执行=[&] {
            return !应停止() && s.表达任务所有者->获取任务(执行->任务节点)==任务
                && s.表达任务所有者->获取执行实例(*X)==执行 && s.语言owner.读取正式表达需求(E)==表达;
        };
        if (!仍执行()) return 结果;
        const auto 核验=全局基础数据集.核验联合节点预期(文.完整保护);
        if (核验==P::资源失败) throw std::bad_alloc{};
        if (核验==P::预期不符) return std::nullopt;
        要求(核验==P::已完成,"dual question evidence invalid");
        if (!旧网) {
            auto 合并=文.完整保护;
            合并.insert(合并.end(),场.完整保护.begin(),场.完整保护.end());
            if (应停止()) return 结果;
            const auto 保存=s.语言owner.保存提问原含义(E,网,合并,文.单选绑定组);
            if (保存==P::资源失败) throw std::bad_alloc{};
            if (保存==P::预期不符) return std::nullopt;
            要求(保存==P::已完成,"dual question publication failed");
        }
        要求(读原网()==网,"stored question differs from interpreted text");
        if (方向) {
            const auto p=核学习来源();
            if (p==P::预期不符) return std::nullopt;
            if (p!=P::已完成) return 结果;
        } else if (开放) {
            if (!开放冻结有效()) return 结果;
        } else {
            const auto 重读=冻结();
            if (重读.状态==S::前提已变化) return std::nullopt;
            if (!有效冻结(重读) || 重读.定位!=原->定位) return 结果;
        }
        if (!仍执行()) return 结果;
        const auto 原窗=s.外设.读取对话框来源(表达->成文参数.交互窗口);
        if (!原窗 || 原窗->定位!=窗口->定位 || 原窗->公开宿主会话!=窗口->公开宿主会话
            || 原窗->对话框标识!=窗口->对话框标识) return 结果;
        auto 输出=s.外设.读取表达输出(E);
        if (!输出) {
            if (方向) {
                // 保存原问会改变 E 的入向或自有字段。只重核成文时证明未知的原 F，
                // 防止在保存与交付之间已确认方向，或已取得回答但尚未写 F。
                const auto f=std::ranges::find_if(文.完整保护,[&](const auto& n){
                    return n.结构.节点.编码==方向->方向特征;
                });
                要求(f!=文.完整保护.end(),"direction question lacks unknown field evidence");
                if (s.语言owner.读取名称方向回答(E)) return 结果;
                const auto 状态=全局基础数据集.核验联合节点预期({*f});
                if (状态==P::资源失败) throw std::bad_alloc{};
                if (状态==P::预期不符 || 状态==P::节点不存在) return std::nullopt;
                要求(状态==P::已完成,"direction field recheck failed");
            }
            if (应停止()) return 结果;
            const auto 回=s.外设.提交输出({窗口->定位,文.UTF8正文,{},{},{},E});
            using O=新外设输出队列状态;
            if (回.状态==O::资源失败) throw std::bad_alloc{};
            if (回.状态!=O::已入列 && 回.状态!=O::已复用) {
                if (const auto 冲突=s.外设.读取表达输出(E)) {
                    要求(同窗提交(*冲突) && 冲突->UTF8正文==文.UTF8正文,"conflicting dual question output");
                    接纳输出(*冲突);
                }
                return 结果;
            }
            输出=s.外设.读取表达输出(E);
            要求(回.消息 && 输出 && 输出->消息节点==回.消息->消息节点 && 同窗提交(*回.消息)
                && 输出->来源.来源序号==回.消息->来源.来源序号 && 回.消息->UTF8正文==文.UTF8正文,
                "dual question enqueue receipt mismatch");
        }
        要求(输出->UTF8正文==文.UTF8正文,"dual question bytes differ");
        接纳输出(*输出);
        return 结果;
    }
    if (const auto 既有=s.外设.读取表达输出(*执行->表达需求节点)) {
        接纳输出(*既有);
        return 结果;
    }
    const auto* 字段=std::get_if<正式表达信息字段>(&表达->表达对象);
    if (!字段 || 字段->定位.正式内容路径.size()!=1) return 结果;
    const auto 栏=字段->定位.正式内容路径.front();
    const bool 数值问=栏==s.配置->需求目标值域类型;
    if (!数值问 && 栏!=s.配置->需求目标形式类型 && 栏!=s.配置->需求目标方向类型) return 结果;
    新正式字段询问目标 目标;
    目标.被询内容=字段->定位;
    目标.需求范围概念=字段->范围概念;
    目标.语言节点=表达->成文参数.语言节点;
    目标.说话者=表达->说话者.节点;
    目标.受询者=表达->受话者.节点;
    目标.交互窗口=窗口->定位.窗口节点;
    目标.交互作用域=窗口->定位.场景节点;
    目标.第三方指代概念=表达->成文参数.第三方指代概念;
    目标.选用指代名称关系=表达->成文参数.选用指代名称关系;
    目标.触发需求=表达->来源关联.触发需求节点;
    目标.触发方法=表达->来源关联.触发方法节点;
    目标.调用来源=X;
    const auto 语言场景=s.语言世界.建立或取得出站来源场景(*执行->表达需求节点);
    if (语言场景.状态==新来源子场景状态::资源失败) throw std::bad_alloc{};
    if (!语言场景.信息) {
        (void)记录运行日志(L"表达任务",L"提问自然语言场景未就绪",
            L"E="+std::to_wstring(执行->表达需求节点->值)+L" 状态="+std::to_wstring(static_cast<int>(语言场景.状态)));
        return 结果;
    }
    新表达结构组织结果 含义;
    if (数值问) {
        if (!目标.触发需求) return 结果;
        const auto Q=s.需求.读取需求治理信息(*目标.触发需求);
        if (!Q || !Q->完整目标 || !Q->完整目标->目标.引用内容定位) return 结果;
        const auto& 栏定位=*Q->完整目标->目标.引用内容定位;
        if (栏定位.引用需求节点!=字段->定位.信息节点 || 栏定位.正式内容路径!=字段->定位.正式内容路径)
            return 结果;
        const auto D材料=s.需求.读取正式信息参数保护(字段->定位.信息节点,字段->范围概念);
        const auto Q材料=s.需求.读取正式信息参数保护(*目标.触发需求,s.配置->补问需求概念);
        using F=正式信息参数读取状态;
        if (D材料.状态==F::资源失败 || Q材料.状态==F::资源失败) throw std::bad_alloc{};
        if (D材料.状态!=F::已读取 || Q材料.状态!=F::已读取
            || s.需求.读取需求治理信息(*目标.触发需求)!=Q) return 结果;
        含义=s.语言->组织字段询问(目标,D材料,Q材料);
    } else {
        含义=s.语言->组织枚举字段询问(目标,s.需求);
    }
    if (含义.状态!=新表达结构组织状态::已组织) {
        结果.结果.状态=新本能函数执行状态::条件未具备;
        return 结果;
    }
    const auto 成文=s.语言->生成已组织字段询问(目标,含义,s.需求);
    if (成文.状态!=新字段询问文字状态::已生成且唯一回读 || 成文.完整保护.empty()) {
        结果.结果.状态=新本能函数执行状态::条件未具备;
        return 结果;
    }
    if (服务.已请求停止()) return 结果;
    using P=基础节点组追加状态;
    const auto 保护=全局基础数据集.核验联合节点预期(成文.完整保护);
    if (保护==P::资源失败) throw std::bad_alloc{};
    if (保护==P::预期不符) return std::nullopt;
    要求(保护==P::已完成,"expression readback protection unavailable");
    const auto 当前执行=s.表达任务所有者->获取执行实例(*X);
    if (当前执行!=执行) return 结果;
    auto 原含义=成文.含义网;
    原含义.所属语言场景=语言场景.信息->场景节点;
    auto 含义保护=成文.完整保护;
    含义保护.insert(含义保护.end(),语言场景.完整保护.begin(),语言场景.完整保护.end());
    const auto 保存=s.语言owner.保存提问原含义(*执行->表达需求节点,原含义,含义保护,成文.单选绑定组);
    if (保存==P::资源失败) throw std::bad_alloc{};
    if (保存==P::预期不符) {
        (void)记录运行日志(L"表达任务",L"提问原含义保护变化",
            L"E="+std::to_wstring(执行->表达需求节点->值));
        return 结果;
    }
    要求(保存==P::已完成,"question meaning publication unavailable");
    // 句子入原场景的正式输出队列。外设自动发送，表达执行只等待同一输出的窗口显示事实。
    const auto 提交=s.外设.提交输出({窗口->定位,成文.UTF8正文,{},{},{},*执行->表达需求节点});
    using O=新外设输出队列状态;
    if (提交.状态==O::资源失败) throw std::bad_alloc{};
    if (提交.状态!=O::已入列 && 提交.状态!=O::已复用) return 结果;
    要求(提交.消息.has_value(),"accepted expression output has no message");
    接纳输出(*提交.消息);
    return 结果;
}

namespace {
新字段询问答案来源 映射答案来源(新问题答案来源 v) {
    switch (v) {
    case 新问题答案来源::消息转换: return 新字段询问答案来源::消息转换;
    case 新问题答案来源::自我写入: return 新字段询问答案来源::自我写入;
    default: throw std::logic_error("question answer source undefined");
    }
}
}
新字段询问答案读回 字段询问本能运行服务::读取执行问题答案(稳定编码 出站来源) const noexcept {
    try {
        auto& s=*实现_;
        { std::lock_guard lock(s.锁); if (s.已关闭 || !s.配置) return {}; }
        实现::租约 lease(s);
        const auto q=s.语言owner.按出站来源读取问题(出站来源);
        if (!q) return {};
        if (q->答案) return {新字段询问答案状态::已答,q->问题节点,映射答案来源(q->答案->来源),false};
        const auto found=s.语言owner.查找问题答案(q->问题节点);
        return {新字段询问答案状态::未答,q->问题节点,std::nullopt,!found.答案组.empty()};
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取执行问题答案",L"问题答案读取工程错误。"); }
}
新字段询问答案读回 字段询问本能运行服务::取得执行问题答案(稳定编码 出站来源) noexcept {
    try {
        auto& s=*实现_;
        { std::lock_guard lock(s.锁); if (s.已关闭 || !s.配置) return {}; }
        实现::租约 lease(s);
        const auto q=s.语言owner.按出站来源读取问题(出站来源);
        if (!q) return {};
        if (q->答案) return {新字段询问答案状态::已答,q->问题节点,映射答案来源(q->答案->来源),false};
        const auto found=s.语言owner.查找问题答案(q->问题节点);
        if (found.答案组.empty()) return {新字段询问答案状态::未答,q->问题节点,std::nullopt,false};
        // 7240 §5.5 第4项：按查得来源登记（多条均符合时由父任务判断是否采用，此处登记第一条）。
        const auto& first=found.答案组.front();
        const auto reg=s.语言owner.登记问题答案(q->问题节点,first.答案信息,first.来源);
        switch (reg.状态) {
        case 新问题答案登记状态::已登记:
        case 新问题答案登记状态::精确重复:
        case 新问题答案登记状态::已有其它答案:
            要求(reg.当前答案.has_value(),"registered question answer missing");
            return {新字段询问答案状态::已答,q->问题节点,映射答案来源(reg.当前答案->来源),false};
        case 新问题答案登记状态::前提已变化:
            // 并发写入使本次登记的读取前提失效：保持未答，由下一次就绪通知或复核重读。
            return {新字段询问答案状态::未答,q->问题节点,std::nullopt,true};
        default:
            throw std::logic_error("question answer found by structure match was rejected");
        }
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"取得执行问题答案",L"问题答案登记工程错误。"); }
}
新字段询问材料读回 字段询问本能运行服务::读取询问材料(const 方法参数场景& scene) const {
    auto& s=*实现_;实现::租约 lease(s);
    using F = 正式信息参数读取状态;
    using P = 基础节点组追加状态;
    using M = 新字段询问材料状态;
    std::optional<新补问同窗副本读回> 同窗材料;
    std::optional<新主动目标栏同窗读回> 主动来源;
    std::optional<新需求治理信息> 原需求;
    std::optional<正式内容引用定位> 原定位;
    std::vector<基础联合节点快照> 原补问保护;
    const auto 核验 = [](P 状态) {
        if (状态 == P::资源失败) throw std::bad_alloc{};
        要求(状态 == P::已完成 || 状态 == P::预期不符, "field question execution evidence unreadable");
        return 状态 == P::已完成;
    };
    const auto 对应=[&](稳定编码 外设场景,稳定编码 副本)->std::optional<std::pair<稳定编码,稳定编码>> {
        auto Q = scene.读取正式信息参数保护(1);
        if (Q.状态 == F::资源失败) throw std::bad_alloc{};
        if (Q.状态 == F::前提已变化 || Q.状态 == F::信息不存在) return {};
        要求(Q.状态 == F::已读取 && Q.信息 && !Q.完整保护组.empty()
            && Q.信息->类别概念 == s.配置->补问需求概念
            && Q.信息->信息节点 == scene.查询参数(1)->信息节点
            && Q.信息->引用概念语义 && Q.信息->引用概念语义->引用内容定位,
            "field question execution locator unreadable");
        const auto& 定位 = *Q.信息->引用概念语义->引用内容定位;
        const bool 目标栏 = 定位.正式内容路径.size() == 1
            && (定位.正式内容路径.front() == s.配置->需求目标存在类型
                || 定位.正式内容路径.front() == s.配置->需求目标特征类型);
        const bool 单选栏=定位.正式内容路径.size()==1 && (定位.正式内容路径.front()==s.配置->需求目标形式类型
            || 定位.正式内容路径.front()==s.配置->需求目标方向类型);
        if (目标栏 || 单选栏) {
            原需求 = s.需求.读取需求治理信息(定位.信息节点);
            if (!原需求) return {};
            if (原需求->执行域 == 新需求执行域::被认知 && !原需求->首次接收认知来源
                && !原需求->场景后答首次来源 && !原需求->现代场景后答首次来源 && !原需求->行动请求来源
                && 原需求->活动状态 == 新需求活动状态::活动
                && 原需求->信息完善阶段 == 新需求信息完善阶段::待完善) {
                // 只能沿本次执行和同一 Q 的父链定位登记。不能用当前焦点代替原事项。
                const auto X = 新_本能函数管理类::读取本次执行实例(scene);
                if (!X || 已请求停止()) return {};
                要求(s.表达任务所有者 != nullptr, "active question task reader unavailable");
                const auto 执行 = s.表达任务所有者->获取执行实例(*X);
                if (!执行 || 执行->状态 != 新任务执行状态::执行中 || 执行->方法节点 != scene.方法节点()) return {};
                const auto 任务 = s.表达任务所有者->获取任务(执行->任务节点);
                if (!任务 || 任务->需求节点 != Q.信息->信息节点 || 任务->最近执行实例节点 != X
                    || 任务->当前状态 != 新任务状态::执行中) return {};
                主动来源 = s.表达任务所有者->读取主动目标栏同窗(执行->任务节点);
                using A = 新主动目标栏取材状态;
                if (主动来源->状态 == A::结构依赖未就绪 && 已请求停止()) return {};
                要求(主动来源->状态 != A::结构依赖未就绪, "active question dependencies unavailable");
                if (主动来源->状态 != A::已读取) return {};
                要求(主动来源->来源 && !主动来源->完整保护.empty(), "active question source missing");
                if (主动来源->补问任务 != 执行->任务节点 || 主动来源->补问需求 != Q.信息->信息节点
                    || 主动来源->被问需求 != 定位.信息节点 || 主动来源->字段 != 定位.正式内容路径.front()
                    || 主动来源->服务对象 != 原需求->需求主体存在节点
                    || s.表达任务所有者->获取任务(执行->任务节点) != 任务
                    || s.表达任务所有者->获取执行实例(*X) != 执行) return {};
            }
        }
        const bool 载荷栏 = 定位.正式内容路径.size() == 1
            && (定位.正式内容路径.front() == s.配置->需求目标形式类型
                || 定位.正式内容路径.front() == s.配置->需求目标值域类型
                || 定位.正式内容路径.front() == s.配置->需求目标方向类型);
        if (主动来源 || 载荷栏) {
            if (!主动来源) {
                if (!原需求) 原需求 = s.需求.读取需求治理信息(定位.信息节点);
                if (!原需求 || 原需求->执行域 != 新需求执行域::被认知
                    || !原需求->首次接收认知来源) return {};
            }
            auto 同窗 = 主动来源 ? std::move(主动来源->来源->同窗)
                : 读取补问同窗副本(原需求->首次接收认知来源->键.接收消息节点);
            if (同窗.状态 == 新补问同窗副本状态::未装配 && 已请求停止()) return {};
            要求(同窗.状态 != 新补问同窗副本状态::未装配, "field question window reader unavailable");
            if (同窗.状态 != 新补问同窗副本状态::已读取) return {};
            const auto& 实参 = scene.全部角色绑定();
            if (同窗.外设场景 != 外设场景 || 同窗.窗口副本 != 副本
                || 同窗.自我 != scene.查询参数(2)->信息节点
                || 同窗.标识特征 != scene.查询参数(4)->信息节点
                || 实参[1].世界场景节点 != 同窗.直接父
                || 实参[2].世界场景节点 != 同窗.临时场景
                || 实参[3].世界场景节点 != 同窗.临时场景) return {};
            原定位 = 定位;
            原补问保护 = std::move(Q.完整保护组);
            同窗材料 = std::move(同窗);
            return std::pair{同窗材料->外部窗口, 同窗材料->输出队列};
        }
        const auto 现实=s.世界.查找现实交互场景(外设场景,s.配置->外设场景标识类型);
        if (现实.状态!=新场景操作状态::无变化 || 现实.存在节点!=std::optional{副本}) { 字段询问运行核对行=__LINE__; return std::nullopt; }
        const auto 外设=s.外设.按场景读取交互场景(外设场景);
        if (!外设 || !外设->来源.定位.输出队列特征) { 字段询问运行核对行=__LINE__; return std::nullopt; }
        return std::pair{外设->来源.定位.窗口节点,*外设->来源.定位.输出队列特征};
    };
    字段询问运行核对行=0;
    // §6.6：受话者＝自我当前交互者，直接读取自我的交互者特征当前值（不经参数窄读）。
    const auto 当前交互者=[&](稳定编码 自我)->std::optional<稳定编码> {
        const auto E=s.存在.获取存在(自我);
        if (!E) return std::nullopt;
        for (const auto f:E->特征节点组) {
            const auto F=s.特征.获取特征(f);
            if (!F) return std::nullopt;
            if (s.特征概念.比较单特征概念(F->特征概念节点,F->特征概念节点).特征类型根!=std::optional{s.配置->交互者特征类型}) continue;
            if (!F->当前值) return std::nullopt;
            const auto* v=std::get_if<稳定编码>(&*F->当前值);
            return v ? std::optional{*v} : std::nullopt;
        }
        return std::nullopt;
    };
    新字段询问材料读回 out;
    // 主动双栏首问和方向问首次 Q 保护失效时丢弃整批，只允许同次执行完整重取一次。
    struct 主动重读定位 final {
        稳定编码 执行,任务,补问,原需求,字段,窗口,对端;
        std::shared_ptr<const std::atomic<std::uint64_t>> 关注;
        std::uint64_t 版本;
    };
    std::optional<主动重读定位> 重读;
    for (unsigned 次=0;次<2;++次) {
        out=读取通用询问材料(scene,*s.配置,s.需求,对应,当前交互者);
        if (!out.材料) return out;
        const auto& m=*out.材料;
        if (重读 && (已请求停止() || !主动来源 || !同窗材料
            || 新_本能函数管理类::读取本次执行实例(scene)!=重读->执行
            || 主动来源->补问任务!=重读->任务 || 主动来源->补问需求!=重读->补问
            || 主动来源->被问需求!=重读->原需求 || 主动来源->字段!=重读->字段
            || 同窗材料->外部窗口!=重读->窗口 || 同窗材料->本窗对端!=重读->对端
            || 同窗材料->关注版本!=重读->关注 || 同窗材料->读到版本!=重读->版本))
            return {M::前提已变化,{}};
        if (!同窗材料) break;
        const auto& 同窗 = *同窗材料;
        const auto 记录失效位置 = [](bool 已失效, int 行) {
            if (已失效) 字段询问运行核对行 = 行;
            return 已失效;
        };
        if (记录失效位置(原定位 != m.定位, __LINE__)
            || 记录失效位置(m.交互者 != 同窗.本窗对端, __LINE__)
            || 记录失效位置(!同窗.关注版本, __LINE__)
            || 记录失效位置(同窗.关注版本->load(std::memory_order_acquire) != 同窗.读到版本, __LINE__)
            || 记录失效位置(s.需求.读取需求治理信息(m.定位.信息节点) != 原需求, __LINE__)
            || 记录失效位置(主动来源 && !核验(全局基础数据集.核验联合节点预期(主动来源->完整保护)), __LINE__))
            return {M::前提已变化,{}};
        if (记录失效位置(!核验(全局基础数据集.核验联合节点预期(原补问保护)), __LINE__)) {
            if (次!=0 || !主动来源
                || (主动来源->字段!=s.配置->需求目标存在类型
                    && 主动来源->字段!=s.配置->需求目标特征类型
                    && 主动来源->字段!=s.配置->需求目标方向类型)
                || out.状态!=M::已取得 || scene.用途()!=新方法参数场景用途::执行 || 已请求停止())
                return {M::前提已变化,{}};
            const auto X=新_本能函数管理类::读取本次执行实例(scene);
            if (!X) return {M::前提已变化,{}};
            重读=主动重读定位{*X,主动来源->补问任务,主动来源->补问需求,主动来源->被问需求,
                主动来源->字段,同窗.外部窗口,同窗.本窗对端,同窗.关注版本,同窗.读到版本};
            out={};
            同窗材料.reset();
            主动来源.reset();
            原需求.reset();
            原定位.reset();
            原补问保护.clear();
            字段询问运行核对行=0;
            continue;
        }
        if (记录失效位置(!核验(全局基础数据集.核验联合节点预期(m.待完善需求.完整保护组)), __LINE__)
            || 记录失效位置(!核验(全局基础数据集.核验联合节点预期(同窗.完整保护)), __LINE__)
            || 记录失效位置(!核同同窗关注读据(同窗.直接父场景读据), __LINE__)
            || 记录失效位置(!核同同窗关注读据(同窗.关注自我读据), __LINE__)
            || 记录失效位置(!核验(全局基础数据集.核验只读预期(同窗.原角色读据)), __LINE__)
            || 记录失效位置(同窗.关注版本->load(std::memory_order_acquire) != 同窗.读到版本, __LINE__))
            return {M::前提已变化,{}};
        break;
    }
    auto& m=*out.材料;
    const auto w=s.外设.读取对话框来源(m.窗口);
    const auto f=s.特征.获取特征(m.输出特征);
    const auto e=s.存在.获取存在(m.窗口);
    if (!w || w->定位.场景节点!=m.外设场景 || w->定位.输出队列特征!=m.输出特征
        || !f || !e || std::count(e->特征节点组.begin(),e->特征节点组.end(),m.输出特征)!=1)
        { 字段询问运行核对行=__LINE__; return {新字段询问材料状态::前提已变化,{}}; }
    // 条件“自然语言世界中该问题尚无答案”（5380 §3.6，初始必要条件；现有条件项无法表达语言世界事实，
    // 按运行时复核）：同一被认知需求、主体与被问栏的问题已有答案（已登记或按结构比对可找到）→ 目标已满足，不问。
    if (out.状态==新字段询问材料状态::已取得) {
        要求(有效(m.问题主体) && 有效(m.被问栏),"field question asked structure missing");
        if (m.定位.正式内容路径.front()!=s.配置->需求目标方向类型) {
            for (const auto& q:s.语言owner.查询同结构问题(m.定位.信息节点,m.问题主体,m.被问栏)) {
                // 同一 D 的首问答案不能满足形式补问。只接受相应种类的同窗登记。
                if (主动来源) {
                    const bool 形式=主动来源->字段==s.配置->需求目标形式类型;
                    const auto 种类=形式 ? 新问题被问种类::载荷栏 : 新问题被问种类::目标栏;
                    if (q.定义.被问种类!=种类 || q.定义.交互场景!=m.外设场景
                        || q.定义.交互者!=m.交互者 || !q.答案) continue;
                    if (形式) {
                        const auto 答=s.语言owner.读取提问回答(主动来源->补问需求);
                        if (!答 || 答->表达需求!=q.定义.出站来源) continue;
                    }
                }
                if (q.答案 || !s.语言owner.查找问题答案(q.问题节点).答案组.empty()) {
                    m.已答问题=q.问题节点;out.状态=新字段询问材料状态::问题已有答案;
                    return out;
                }
            }
        }
        const auto 原 = s.需求.读取需求治理信息(m.定位.信息节点);
        要求(原.has_value(),"field question original demand is unreadable");
        if (!同窗材料 && 原->首次接收认知来源) {
            const auto 原消息 = s.外设.读取消息(原->首次接收认知来源->键.接收消息节点);
            const auto 关注 = s.世界.读取自我关注交互场景();
            if (!原消息 || 原消息->来源.方向 != 新外设消息方向::接收
                || 原消息->场景节点 != m.外设场景 || 原消息->窗口节点 != m.窗口
                || !关注 || 关注->自我 != m.自我 || 关注->父场景 != m.执行场景
                || 关注->来源.外设场景 != m.外设场景 || 关注->来源.外设窗口 != m.窗口
                || 关注->本窗对端 != m.交互者) {
                字段询问运行核对行=__LINE__;
                return {新字段询问材料状态::前提已变化,{}};
            }
        }
    }
    return out;
}
std::optional<新字段表达任务交接> 字段询问本能运行服务::交付字段表达任务(
    const 新正式字段询问目标& 目标) {
    auto& s=*实现_;
    实现::租约 lease(s);
    if (目标.被询内容.正式内容路径.size()!=1) return {};
    const auto 栏=目标.被询内容.正式内容路径.front();
    const bool 双栏=目标.目标栏问题 && (栏==s.配置->需求目标存在类型 || 栏==s.配置->需求目标特征类型);
    if (!双栏 && (目标.目标栏问题 || (栏!=s.配置->需求目标形式类型
        && 栏!=s.配置->需求目标值域类型 && 栏!=s.配置->需求目标方向类型)))
        return {};
    if (!s.表达任务所有者 || !目标.调用来源) return 新字段表达任务交接{};
    auto 请求=从字段询问目标形成表达需求(目标);
    // 补问本能未开始输出动作；其临时执行只在同次交接回执中核对。
    请求.来源关联.动作来源.reset();
    新字段表达需求发布结果 需求;
    bool 主动单选=false;
    std::optional<新需求治理信息> 原;
    if (双栏 || 栏==s.配置->需求目标形式类型 || 栏==s.配置->需求目标方向类型) {
        原=s.需求.读取需求治理信息(目标.被询内容.信息节点);
        if (!原) return 新字段表达任务交接{};
        const bool 主动=原->执行域==新需求执行域::被认知 && !原->首次接收认知来源
            && !原->行动请求来源 && !原->场景后答首次来源 && !原->现代场景后答首次来源;
        if (双栏 && !主动) return {};
        主动单选=!双栏 && 主动;
    }
    if (双栏) {
        const auto& D=原;
        if (已请求停止()) return 新字段表达任务交接{};
        const auto x=s.表达任务所有者->获取执行实例(*目标.调用来源);
        if (!x || x->方法节点!=目标.触发方法 || x->执行服务需求!=目标.触发需求) return 新字段表达任务交接{};
        const auto r=s.表达任务所有者->读取主动双栏交付(x->任务节点,目标.调用来源);
        if (r.状态!=新主动双栏交付状态::可首次发表 || !r.同窗 || !r.同窗->来源)
            return 新字段表达任务交接{};
        const auto& w=r.同窗->来源->同窗;
        if (r.同窗->补问需求!=目标.触发需求 || r.同窗->字段!=栏 || r.定位.被问需求!=D->节点
            || r.定位.需求主体!=目标.问题主体 || 目标.语言节点!=s.配置->语言节点
            || 目标.需求范围概念!=s.配置->需求根概念 || w.自我!=目标.说话者 || w.本窗对端!=目标.受询者
            || w.外部窗口!=目标.交互窗口 || w.外设场景!=目标.交互作用域) return 新字段表达任务交接{};
        const bool 同窗=s.世界.以同窗关注执行(w.外设场景,w.外部窗口,w.自我,w.本窗对端,
            [&](const 新临时交互场景信息& 当前) {
                if (当前.场景!=w.临时场景 || 当前.父场景!=w.直接父 || 当前.窗口副本!=w.窗口副本
                    || !w.关注版本 || w.关注版本->load(std::memory_order_acquire)!=w.读到版本 || 已请求停止()) return;
                需求=s.语言owner.建立或取得双栏表达需求(请求,r.定位,r.完整保护,r.只读保护);
            });
        if (!同窗) return 新字段表达任务交接{};
    } else if (主动单选) {
        if (!目标.触发需求 || !目标.触发方法 || 已请求停止()) return 新字段表达任务交接{};
        const auto x=s.表达任务所有者->获取执行实例(*目标.调用来源);
        if (!x || x->方法节点!=目标.触发方法 || x->执行服务需求!=目标.触发需求)
            return 新字段表达任务交接{};
        基础只读预期 预期;
        const auto r=s.表达任务所有者->读取主动目标栏同窗(x->任务节点,*目标.调用来源,预期);
        if (r.状态!=新主动目标栏取材状态::已读取 || !r.来源 || r.完整保护.empty()
            || r.补问任务!=x->任务节点 || r.补问需求!=目标.触发需求 || r.字段!=栏
            || r.被问需求!=原->节点 || r.服务对象!=原->需求主体存在节点
            || !原->已知目标 || 原->已知目标->目标存在节点!=目标.问题主体
            || 原!=s.需求.读取需求治理信息(r.被问需求)
            || 目标.语言节点!=s.配置->语言节点 || 目标.需求范围概念!=s.配置->需求根概念)
            return 新字段表达任务交接{};
        const auto& w=r.来源->同窗;
        if (w.自我!=目标.说话者 || w.本窗对端!=目标.受询者
            || w.外部窗口!=目标.交互窗口 || w.外设场景!=目标.交互作用域) return 新字段表达任务交接{};
        const bool 同窗=s.世界.以同窗关注执行(w.外设场景,w.外部窗口,w.自我,w.本窗对端,
            [&](const 新临时交互场景信息& 当前) {
                if (当前.场景!=w.临时场景 || 当前.父场景!=w.直接父 || 当前.窗口副本!=w.窗口副本
                    || !w.关注版本 || w.关注版本->load(std::memory_order_acquire)!=w.读到版本 || 已请求停止()) return;
                需求=s.语言owner.建立或取得字段表达需求(请求,r.完整保护,预期);
            });
        if (!同窗) return 新字段表达任务交接{};
    } else if (!s.世界.以同窗关注执行(目标.交互作用域,目标.交互窗口,目标.说话者,目标.受询者,
        [&](const 新临时交互场景信息&) { 需求=s.语言owner.建立或取得字段表达需求(请求); }))
        return 新字段表达任务交接{};
    using D=新字段表达需求发布状态;
    if (需求.状态==D::资源失败) throw std::bad_alloc{};
    if ((需求.状态!=D::已建立 && 需求.状态!=D::已复用) || !需求.表达需求)
        return 新字段表达任务交接{};
    if ((双栏 || 主动单选) && 已请求停止()) return 新字段表达任务交接{};
    const auto 任务=s.表达任务所有者->建立或取得表达任务(*需求.表达需求);
    using T=新任务操作状态;
    if (任务.状态==T::资源失败) throw std::bad_alloc{};
    if ((任务.状态!=T::已建立 && 任务.状态!=T::已复用) || !任务.任务节点)
        return 新字段表达任务交接{};
    if (双栏 || 主动单选) {
        const auto 复读=s.表达任务所有者->获取任务(*任务.任务节点);
        要求(复读 && 复读->表达需求节点==需求.表达需求 && s.表达任务所有者->查询表达需求任务(*需求.表达需求)==任务.任务节点
            && s.语言owner.读取正式表达需求(*需求.表达需求)==请求,"active question task handoff mismatch");
    }
    return 新字段表达任务交接{*需求.表达需求,*任务.任务节点};
}

std::optional<新表达结构组织结果> 字段询问本能运行服务::组织询问含义(
    const 新正式字段询问目标& target,const 新字段询问材料& 材料) const {
    auto& s=*实现_;
    实现::租约 lease(s);
    const auto& 路径 = target.被询内容.正式内容路径;
    if (路径 == std::vector{s.配置->需求目标形式类型})
        return s.语言->组织枚举字段询问(target,s.需求);
    if (路径 == std::vector{s.配置->需求目标值域类型})
        return s.语言->组织字段询问(target,材料.待完善需求,材料.定位需求);
    return {};
}
新字段询问文字结果 字段询问本能运行服务::生成询问文字(const 新正式字段询问目标& target) const {
    auto& s=*实现_;实现::租约 lease(s);return s.语言->生成字段询问(target,s.需求);
}
新字段询问文字结果 字段询问本能运行服务::生成已组织询问文字(
    const 新正式字段询问目标& target,const 新表达结构组织结果& 已组织) const {
    auto& s=*实现_;实现::租约 lease(s);
    return s.语言->生成已组织字段询问(target,已组织,s.需求);
}
新字段询问文字结果 字段询问本能运行服务::生成需求信息询问文字(const 新字段询问材料&) const {
    return {新字段询问文字状态::转换已停用};
}
bool 字段询问本能运行服务::已请求停止() const noexcept {
    std::lock_guard lock(实现_->锁);return 实现_->已关闭 || 新_本能函数管理类::本次停止已请求();
}
稳定编码 字段询问本能运行服务::建立输出动作(const 方法参数场景& scene,const 新字段询问材料& m) {
    auto& s=*实现_;实现::租约 lease(s);
    auto source=新_本能函数管理类::读取本次执行实例(scene);
    if (!source) source=新_本能函数管理类::读取本次直接调用(scene);
    bool own=false;
    if (!source) { const auto call=s.方法.建立直接调用身份(scene.方法节点(),scene.全部角色绑定(),m.执行场景,m.外设场景);source=call.节点;own=true; }
    const auto time=UTC时钟适配器{}.读取当前UTC时间证据_v1({});要求(time.成功(),"field question UTC unavailable");
    // 内部场景的说话动作作用于交互窗口（窗口副本，现实交互场景中的存在）及其输出队列特征（登记结果组：参数3的输出队列，
    // 5380 v1.14 §4第1项）；外设窗口只在入列时按外设场景标识对应（三场景分工，7240 §1）。
    const auto 副本输出=s.世界.确保交互窗口输出队列特征(m.窗口副本,s.配置->输出队列类型);
    要求(副本输出.has_value(),"field question window copy output queue feature missing");
    const auto action=s.世界.建立动作动态(m.执行场景,{m.自我,scene.方法节点(),*source,m.窗口副本,*副本输出,
        {新状态时间语义::实例绝对UTC,time.证据->UTC纳秒}});
    要求(action.成功(),("field question action publication failed: world="+std::to_string(static_cast<int>(action.状态))+" dyn="+(action.动作建立结果 ? std::to_string(static_cast<int>(action.动作建立结果->状态)) : std::string("-"))+" scene="+(action.场景挂接结果 ? std::to_string(static_cast<int>(*action.场景挂接结果)) : std::string("-"))+" 执行场景="+std::to_string(m.执行场景.值)+" 外设场景="+std::to_string(m.外设场景.值)+" 自我="+std::to_string(m.自我.值)+" 窗口="+std::to_string(m.窗口.值)+" 窗口副本="+std::to_string(m.窗口副本.值)).c_str());
    const auto read=s.动态.按来源查询动作(*source);
    要求(read.状态==新动态操作状态::已完成 && read.动作.has_value(),"field question action readback failed");
    const auto a=read.动作->节点;
    if (own || 新_本能函数管理类::读取本次直接调用(scene)) s.方法.绑定直接调用动作(*source,a);
    if (own) { std::lock_guard lock(s.锁);要求(s.自建调用.emplace(a,*source).second,"field question action source repeated"); }
    return a;
}
新出站表达留档状态 字段询问本能运行服务::留档出站具体表达(const 方法参数场景& scene,
    const 新字段询问材料& m,稳定编码 action,const 新字段询问文字结果& text) {
    auto& s=*实现_;实现::租约 lease(s);
    auto expected=新_本能函数管理类::读取本次执行实例(scene);
    if(!expected)expected=新_本能函数管理类::读取本次直接调用(scene);
    if(!expected){std::lock_guard lock(s.锁);const auto i=s.自建调用.find(action);if(i!=s.自建调用.end())expected=i->second;}
    const auto a=s.动态.获取动态(action);
    要求(expected&&a&&a->动作来源节点==expected&&a->主题存在节点==m.自我
        &&a->动作定义节点==scene.方法节点()&&a->动作目标存在节点==m.窗口副本&&a->动作目标特征节点.has_value(),
        "field question archive explicit action mismatch");
    要求(text.状态==新字段询问文字状态::已生成且唯一回读&&有效(text.所用组织知识节点),"field question archive meaning missing");
    // 使用动作中正式保存的来源，不能用动作节点充当来源。
    const auto 来源=*a->动作来源节点;
    // 留档前提变化时本次不入列：自建直接调用身份须在此收束，与提交成功路径一致，不留未收束身份。
    const auto 前提已变化=[&]{
        std::optional<稳定编码> own;
        { std::lock_guard lock(s.锁);const auto i=s.自建调用.find(action);if(i!=s.自建调用.end()){own=i->second;s.自建调用.erase(i);} }
        if(own)s.方法.收束直接调用身份(*own);
        return 新出站表达留档状态::前提已变化;
    };
    std::optional<新出站整数所求规格> 整数所求;
    auto 取材保护 = text.完整保护;
    const bool 目标形式补问 = s.配置 && !m.表达上下文.目标栏问题 && m.定位.正式内容路径.size() == 1
        && m.定位.正式内容路径.front() == s.配置->需求目标形式类型;
    if (目标形式补问 && 取材保护.empty()) return 前提已变化();
    if (s.配置 && !m.表达上下文.目标栏问题 && m.定位.正式内容路径.size() == 1) {
        const auto 字段 = m.定位.正式内容路径.front();
        if (字段 == s.配置->需求目标值域类型) {
            using C = 特征概念规则状态;
            using R = 基础结构操作状态;
            const auto& 需求 = m.待完善需求;
            const auto 类型概念 = 读取待完善需求概念栏(m, s.配置->需求目标特征类型);
            const auto 所求域 = 读取待完善需求概念栏(m, s.配置->需求目标值域类型);
            if (!类型概念 || !所求域 || *类型概念 != m.被问栏) return 前提已变化();
            const auto 类型 = s.特征.读取正式特征类型(*类型概念);
            const auto& 类型信息 = 类型.信息;
            const auto 域 = s.特征概念.读取特征概念定义保护(*所求域);
            if (!类型信息 || 域.状态 != R::已完成 || 域.前提已变化 || !域.信息
                || 域.信息->类型根 != *类型概念 || !域.信息->定义.单位
                || 域.信息->定义.单位 != 类型信息->完整域.单位
                || 域.信息->定义.材料类型 != 特征概念材料物理类型::I64标量)
                return 前提已变化();
            const auto 单位 = *域.信息->定义.单位;
            if (const auto* 闭域 = std::get_if<std::vector<特征概念I64闭区间>>(&域.信息->定义.值域)) {
                if (闭域->size() != 1) return 前提已变化();
                整数所求 = 新出站整数所求规格{m.问题主体, *类型概念, 单位, 字段,
                    类型信息->规范来源, 闭域->front().下界, 闭域->front().上界};
            } else if (std::holds_alternative<特征概念I64已知值集>(域.信息->定义.值域)) {
                auto 开放 = s.特征概念.读取I64已知值成员状态(*所求域);
                if (开放.状态 != C::已完成 || 开放.单位 != 单位 || !开放.定义来源
                    || 开放.已知成员节点组.empty()) return 前提已变化();
                整数所求 = 新出站整数所求规格{m.问题主体, *类型概念, 单位, 字段,
                    *开放.定义来源, 0, 0, std::move(开放.已知成员节点组)};
                取材保护 = std::move(开放.保护组);
            } else return 前提已变化();
            const auto 主体 = s.存在.读取存在身份保护(m.问题主体);
            if (!主体.信息 || 主体.前提已变化 || 主体.信息->存在节点 != m.问题主体)
                return 前提已变化();
            const auto& 规格 = *整数所求;
            const std::set<稳定编码> 端点组{规格.特征类型, 规格.规范来源, 规格.单位, 字段};
            const auto 端点 = 全局基础数据集.查询节点组完整结构({端点组.begin(), 端点组.end()});
            if (端点.状态 != R::已完成 || 端点.节点组.size() != 端点组.size()) return 前提已变化();
            取材保护.insert(取材保护.end(), 需求.完整保护组.begin(), 需求.完整保护组.end());
            取材保护.insert(取材保护.end(), 域.预期节点组.begin(), 域.预期节点组.end());
            取材保护.insert(取材保护.end(), 主体.预期节点组.begin(), 主体.预期节点组.end());
            for (const auto& 项 : 端点.节点组) {
                if (!项.快照) return 前提已变化();
                取材保护.push_back(*项.快照);
            }
        }
    }
    const auto 场景=s.语言世界.建立或取得出站来源场景(来源);
    if(场景.状态==新来源子场景状态::前提已变化)return 前提已变化();
    要求((场景.状态==新来源子场景状态::已建立||场景.状态==新来源子场景状态::已存在)&&场景.信息.has_value(),"outbound language scene publication failed");
    if (目标形式补问) {
        const auto F = *a->动作目标特征节点;
        const auto 窗口副本 = s.存在.获取存在(m.窗口副本);
        const auto 输出头 = s.特征.读取特征头保护(F);
        if (输出头.状态 == 新特征头保护状态::资源失败) throw std::bad_alloc{};
        if (!窗口副本 || std::ranges::find(窗口副本->特征节点组, F) == 窗口副本->特征节点组.end()
            || 输出头.状态 != 新特征头保护状态::已读取 || !输出头.信息
            || 输出头.信息->特征节点 != F || 输出头.信息->上级特征节点
            || 输出头.信息->特征类型根 != s.配置->输出队列类型) return 前提已变化();
        const auto 输出特征保护 = std::ranges::find_if(输出头.完整保护, [&](const auto& 项) {
            return 项.结构.节点.编码 == F;
        });
        if (输出特征保护 == 输出头.完整保护.end()) return 前提已变化();

        std::vector<稳定编码> 本次新增{action};
        if (场景.状态 == 新来源子场景状态::已建立) {
            const auto 出站场景存在 = s.存在.获取存在(场景.信息->场景节点);
            if (!出站场景存在 || 场景.信息->来源节点 != 来源) return 前提已变化();
            本次新增.push_back(出站场景存在->节点);
            本次新增.push_back(出站场景存在->专属存在概念节点);
        }
        if (!核同留档取材保护(取材保护, 本次新增, *输出特征保护)) return 前提已变化();
    }
    const auto 留档=s.语言owner.建立或取得出站具体表达(场景.信息->场景节点,text.含义网,
        text.所用组织知识节点,text.UTF8正文,来源,{},整数所求,取材保护);
    if(!留档)return 前提已变化();
    const auto back=s.语言owner.读取出站具体表达(场景.信息->场景节点);
    要求(back&&back->节点==留档->节点&&back->场景==场景.信息->场景节点&&back->来源==来源
        &&back->含义网==text.含义网&&back->所用组织知识==text.所用组织知识节点&&back->候选话语原文==text.UTF8正文,
        "field question archive readback mismatch");
    return 新出站表达留档状态::已留档;
}
新字段询问问题建立读回 字段询问本能运行服务::建立出站问题(const 方法参数场景& scene,
    const 新字段询问材料& m,稳定编码 action) {
    auto& s=*实现_;实现::租约 lease(s);
    auto expected=新_本能函数管理类::读取本次执行实例(scene);
    if(!expected)expected=新_本能函数管理类::读取本次直接调用(scene);
    if(!expected){std::lock_guard lock(s.锁);const auto i=s.自建调用.find(action);if(i!=s.自建调用.end())expected=i->second;}
    const auto a=s.动态.获取动态(action);
    要求(expected&&a&&a->动作来源节点==expected&&a->主题存在节点==m.自我&&a->动作定义节点==scene.方法节点(),
        "field question establishment explicit action mismatch");
    要求(有效(m.问题主体)&&有效(m.被问栏)&&有效(m.交互者)&&有效(m.外设场景),"field question asked structure missing");
    const auto 来源=*a->动作来源节点;
    const auto 前提已变化=[&]{
        std::optional<稳定编码> own;
        { std::lock_guard lock(s.锁);const auto i=s.自建调用.find(action);if(i!=s.自建调用.end()){own=i->second;s.自建调用.erase(i);} }
        if(own)s.方法.收束直接调用身份(*own);
        return 新字段询问问题建立读回{};
    };
    // 问题建在已留档出站具体表达所在的出站来源语言场景（7240 §5.5 第1项）。
    const auto 场景=s.语言世界.建立或取得出站来源场景(来源);
    if(场景.状态==新来源子场景状态::前提已变化)return 前提已变化();
    要求((场景.状态==新来源子场景状态::已建立||场景.状态==新来源子场景状态::已存在)&&场景.信息.has_value(),"outbound language scene publication failed");
    const auto time=UTC时钟适配器{}.读取当前UTC时间证据_v1({});要求(time.成功(),"field question UTC unavailable");
    // R120/R121：被问栏为需求根概念即目标栏问题（答案按需求信息比对），否则载荷栏问题（按值陈述比对）。
    新语言问题定义 def{场景.信息->场景节点,来源,m.外设场景,m.交互者,m.定位.信息节点,m.问题主体,m.被问栏,time.证据->UTC纳秒,
        m.被问栏==s.配置->需求根概念 ? 新问题被问种类::目标栏 : 新问题被问种类::载荷栏};
    const auto 原提问=s.语言owner.读取出站具体表达(场景.信息->场景节点);
    if(!原提问||原提问->来源!=来源)return 前提已变化();
    if(原提问->整数所求) {
        const auto& 规格=*原提问->整数所求;
        if(规格.目标存在!=m.问题主体||规格.特征类型!=m.被问栏||m.定位.正式内容路径.size()!=1
            ||规格.待完善字段!=m.定位.正式内容路径.front())return 前提已变化();
    } else if(def.被问种类==新问题被问种类::载荷栏 && m.定位.正式内容路径.size()==1) {
        const auto 字段=m.定位.正式内容路径.front();
        if (字段==s.配置->需求目标值域类型) return 前提已变化();
        if (字段==s.配置->需求目标形式类型) {
            const auto 正式字段 = 读取正式字段询问范围(m.待完善需求,字段,s.存在概念,s.特征概念);
            if (正式字段.状态 != 结构项概念保护状态::已读取 || !正式字段.内容概念)
                return 前提已变化();
            const auto& 网 = 原提问->含义网;
            const auto 项 = std::ranges::find_if(网.内容项组,[&](const auto& i) {
                const auto* 静态 = std::get_if<新静态含义单元>(&i.内容);
                const auto* D = 静态 ? std::get_if<新绑定指称>(&静态->主体) : nullptr;
                const auto* 值 = 静态 ? std::get_if<新特征值谓项>(&静态->谓项) : nullptr;
                const auto* F = 值 ? std::get_if<新绑定指称>(&值->特征类型) : nullptr;
                const auto* 指称 = 值 ? std::get_if<新表达指称>(&值->值) : nullptr;
                const auto* 所求 = 指称 ? std::get_if<新疑问代词实例>(指称) : nullptr;
                return D && D->节点==m.定位.信息节点 && F && F->节点==字段
                    && 所求 && 所求->待求类型概念==正式字段.内容概念 && !所求->类型取材步骤;
            });
            if (项==网.内容项组.end()) return 前提已变化();
        }
    }
    const auto q=s.语言owner.建立或取得出站问题(def);
    switch(q.状态){
    case 新语言问题建立状态::前提已变化:return 前提已变化();
    case 新语言问题建立状态::已建立:case 新语言问题建立状态::已存在:break;
    default:throw std::logic_error("outbound question conflicts with archived expression or existing question");
    }
    要求(q.问题节点.has_value()&&有效(*q.问题节点),"outbound question node missing");
    const auto back=s.语言owner.读取问题(*q.问题节点);
    要求(back&&back->定义.出站来源==来源&&back->定义.被认知需求==def.被认知需求&&back->定义.主体==def.主体
        &&back->定义.被问栏==def.被问栏 && back->定义.整数短答规格==def.整数短答规格,
        "outbound question readback mismatch");
    return {新字段询问问题建立状态::已建立,*q.问题节点};
}
std::optional<新字段询问入列读回> 字段询问本能运行服务::提交询问输出(
    const 方法参数场景& scene,const 新字段询问材料& m,稳定编码 action,稳定编码 问题,std::string_view text) {
    auto& s=*实现_;实现::租约 lease(s);
    auto expected=新_本能函数管理类::读取本次执行实例(scene);
    if (!expected) expected=新_本能函数管理类::读取本次直接调用(scene);
    if (!expected) {
        std::lock_guard lock(s.锁);
        const auto i=s.自建调用.find(action);
        if (i!=s.自建调用.end()) expected=i->second;
    }
    const auto a=s.动态.获取动态(action);
    要求(expected && a && a->动作来源节点==expected
        && a->主题存在节点==m.自我 && a->动作定义节点==scene.方法节点()
        && a->动作目标存在节点==m.窗口副本 && a->动作目标特征节点.has_value(),"field question explicit action mismatch");
    要求(有效(问题),"field question output question identity missing");
    const auto 收束本次调用=[&] {
        std::optional<稳定编码> own;
        {
            std::lock_guard lock(s.锁);
            const auto i=s.自建调用.find(action);
            if(i!=s.自建调用.end()){own=i->second;s.自建调用.erase(i);}
        }
        if(own) s.方法.收束直接调用身份(*own);
    };
    const auto w=s.外设.读取对话框来源(m.窗口);
    if(!w){
        收束本次调用();
        return {};
    }
    std::string 正文;
    try {
        正文.assign(text);
    } catch (const std::bad_alloc&) {
        收束本次调用();
        return {};
    } catch (const std::length_error&) {
        收束本次调用();
        return {};
    }
    const auto r=s.外设.提交输出({w->定位,std::move(正文),action,m.窗口副本,问题});
    收束本次调用();
    if(r.状态!=新外设输出队列状态::已入列) return {};
    要求(r.消息 && r.消息->关联问题==问题 && r.入列状态 && r.入列动态,
        "field question queue publication incomplete");
    return 新字段询问入列读回{r.消息->消息节点,*r.入列状态,*r.入列动态,r.消息->来源.来源序号};
}
新本能函数本次条件结果对 执行指定需求字段询问核心(
    const 方法参数场景& 场景,新本能字段询问运行接口& 操作) {
    新本能函数本次条件结果对 r;
    // 实际使用的执行分支即参数场景所带分支（任务核对冻结采用分支）。
    r.条件.执行分支节点=场景.执行分支节点();
    auto* p=&操作;
    const auto capture=[&] {
        r.条件.参数角色组.clear();
        for (const auto& b:场景.全部角色绑定()) {
            新本能函数条件角色材料 c;c.有序引用=b.有序引用;c.世界场景节点=b.世界场景节点;
            if (b.有序引用 && b.有序引用->序号==4) {
                const auto feature=场景.读取绑定特征(b.有序引用->信息节点);
                if (!feature) throw std::logic_error("output feature disappeared before action");
                c.实际特征组.push_back({feature->节点,feature->当前值});
            }
            r.条件.参数角色组.push_back(std::move(c));
        }
    };
        const auto material=p->读取询问材料(场景);
        if (场景.用途()!=新方法参数场景用途::模拟)
            (void)记录运行日志(L"字段询问",L"读取询问材料",L"材料状态="+std::to_wstring(static_cast<int>(material.状态))
                +L" 通用读取行="+std::to_wstring(字段询问材料诊断行)+L" 运行核对行="+std::to_wstring(字段询问运行核对行)
                );
        if (material.材料) capture();
        auto publishRead=[&](const 新字段询问材料读回& read) {
            新本能字段询问返回材料 v;
            if (read.材料) { v.正式定位=read.材料->定位; v.已读取字段=read.材料->字段内容; }
            switch (read.状态) {
            case 新字段询问材料状态::字段已有值:v.原因=新本能字段询问原因::字段已有值;break;
            case 新字段询问材料状态::字段不适用:v.原因=新本能字段询问原因::字段不适用;break;
            case 新字段询问材料状态::前提已变化:v.原因=新本能字段询问原因::前提已变化;break;
            case 新字段询问材料状态::问题已有答案:v.原因=新本能字段询问原因::问题已有答案;
                if (read.材料) v.问题节点=read.材料->已答问题;
                break;
            default:v.原因=新本能字段询问原因::定位未支持;break;
            }
            r.结果.字段询问=std::move(v);
            // 目标判定（5380 §2.4、§3.6）：D该字段已有值或不适用、或自然语言世界中该问题已有答案 → 零动作返回
            // 目标已满足，不报“已取得”。只在动作前到达（动作后的中断只以前提已变化发布）。
            if (read.状态==新字段询问材料状态::字段已有值 || read.状态==新字段询问材料状态::字段不适用
                || read.状态==新字段询问材料状态::问题已有答案) {
                要求(r.结果.动作阶段==新本能函数动作阶段::未进入动作,"field question goal judgment after action");
                r.结果.状态=新本能函数执行状态::目标已满足;
                r.结果.结果取得状态=新本能函数结果取得状态::未取得;
            }
        };
        if (material.状态!=新字段询问材料状态::已取得) { publishRead(material); return r; }
        if (!material.材料) throw std::logic_error("field question material missing");
        const auto& m=*material.材料;
        // 最简表达需求只在本次调用内部派生，不新增正式D或任务。
        auto target=m.表达上下文;
        target.被询内容=m.定位;
        target.说话者=m.自我; target.受询者=m.交互者; // §6.6：受话者取自我当前交互者
        target.交互窗口=m.窗口; target.交互作用域=m.外设场景;
        target.触发需求=场景.查询参数(1)->信息节点;
        target.触发方法=场景.方法节点();
        target.调用来源=新_本能函数管理类::读取本次执行实例(场景);
        if(!target.调用来源)target.调用来源=新_本能函数管理类::读取本次直接调用(场景);
        if (场景.用途()==新方法参数场景用途::执行 && !p->已请求停止()) {
            if (auto 交接=p->交付字段表达任务(target)) {
                新本能字段询问返回材料 v;
                v.正式定位=m.定位;
                v.已读取字段=m.字段内容;
                v.触发需求=target.触发需求;
                v.触发方法=target.触发方法;
                v.调用来源=target.调用来源;
                if (有效(交接->表达需求) && 有效(交接->表达任务)) {
                    v.表达任务交接=std::move(交接);
                    v.原因=新本能字段询问原因::已交表达任务;
                    r.结果.状态=新本能函数执行状态::条件未具备;
                } else {
                    v.原因=新本能字段询问原因::表达任务未就绪;
                }
                r.结果.字段询问=std::move(v);
                return r;
            }
        }
        auto 含义=p->组织询问含义(target,m);
        if (含义 && 含义->状态!=新表达结构组织状态::已组织) {
            新本能字段询问返回材料 v;
            v.正式定位=m.定位;
            v.已读取字段=m.字段内容;
            switch(含义->状态) {
            case 新表达结构组织状态::前提已变化:v.原因=新本能字段询问原因::前提已变化;break;
            case 新表达结构组织状态::缺组织知识:v.原因=新本能字段询问原因::缺语言知识;break;
            case 新表达结构组织状态::多规则待选:v.原因=新本能字段询问原因::多义;break;
            default:v.原因=新本能字段询问原因::定位未支持;break;
            }
            v.含义组织=std::move(含义);
            v.触发需求=target.触发需求;
            v.触发方法=target.触发方法;
            v.调用来源=target.调用来源;
            r.结果.状态=新本能函数执行状态::条件未具备;
            r.结果.字段询问=std::move(v);
            return r;
        }
        const auto text = 含义 ? p->生成已组织询问文字(target,*含义) : p->生成询问文字(target);
        if (场景.用途()!=新方法参数场景用途::模拟)
            (void)记录运行日志(L"字段询问",L"生成询问文字",L"文字状态="+std::to_wstring(static_cast<int>(text.状态)));
        // 候选问句允许独立回读，所求范围未决时不能进入旧留档或输出动作。
        if (text.状态!=新字段询问文字状态::已生成且唯一回读 || (含义 && 含义->采用范围未决)) {
            新本能字段询问返回材料 v; v.正式定位=m.定位;v.已读取字段=m.字段内容;
            switch (text.状态) {
            case 新字段询问文字状态::缺知识:v.原因=新本能字段询问原因::缺语言知识;break;
            case 新字段询问文字状态::缺名称:v.原因=新本能字段询问原因::缺名称;break;
            case 新字段询问文字状态::缺指称:v.原因=新本能字段询问原因::缺指称;break;
            case 新字段询问文字状态::多义:v.原因=新本能字段询问原因::多义;break;
            case 新字段询问文字状态::转换已停用:v.原因=新本能字段询问原因::转换已停用;break;
            case 新字段询问文字状态::前提已变化:v.原因=新本能字段询问原因::前提已变化;break;
            default:v.原因=新本能字段询问原因::定位未支持;break;
            }
            if (含义) {
                v.含义组织=std::move(含义);
                v.触发需求=target.触发需求;
                v.触发方法=target.触发方法;
                v.调用来源=target.调用来源;
                r.结果.状态=新本能函数执行状态::条件未具备;
            }
            r.结果.字段询问=std::move(v);return r;
        }
        if (text.UTF8正文.empty()) throw std::logic_error("generated field question is empty");
        const auto fresh=p->读取询问材料(场景);
        if (fresh.状态!=新字段询问材料状态::已取得) { publishRead(fresh);return r; }
        if (!fresh.材料) throw std::logic_error("field question recheck missing");
        const auto& f=*fresh.材料;
        if (f.定位.信息节点!=m.定位.信息节点 || f.定位.正式内容路径!=m.定位.正式内容路径
            || f.自我!=m.自我 || f.交互者!=m.交互者 || f.窗口!=m.窗口 || f.输出特征!=m.输出特征
            || f.问题主体!=m.问题主体 || f.被问栏!=m.被问栏) {
            publishRead({新字段询问材料状态::前提已变化,{}});return r;
        }
        if (!text.完整保护.empty()) {
            using P = 基础节点组追加状态;
            const auto 保护 = 全局基础数据集.核验联合节点预期(text.完整保护);
            if (保护 == P::资源失败) throw std::bad_alloc{};
            if (保护 == P::预期不符) {
                publishRead({新字段询问材料状态::前提已变化,{}});
                return r;
            }
            要求(保护 == P::已完成,"field question pre-action evidence unavailable");
        }
        if (p->已请求停止()) return r;
        capture();
        if (新_本能函数管理类::读取本次执行实例(场景))
            新_本能函数管理类::标记本次动作入口(场景);
        const auto action=p->建立输出动作(场景,f);
        if (!有效(action)) throw std::logic_error("field question action was not published");
        r.结果.动作动态节点=action;r.结果.动作阶段=新本能函数动作阶段::已进入动作;
        // 已进入动作后的中断（留档前提变化）报动作结果未知，不保留默认“入口拒绝”（5380 §2.5）。
        r.结果.状态=新本能函数执行状态::动作结果未知;
        r.结果.结果取得状态=新本能函数结果取得状态::部分取得;
        const auto archive=p->留档出站具体表达(场景,f,action,text);
        switch(archive){
        case 新出站表达留档状态::前提已变化:
            publishRead({新字段询问材料状态::前提已变化,{}});return r;
        case 新出站表达留档状态::已留档:
        case 新出站表达留档状态::模拟不留档:break;
        default:throw std::logic_error("field question archive status undefined");
        }
        // 7240 §5.5 运行1：语言owner在出站来源语言场景中建立“问题”（被问结构＋答案初无值），问题节点随结果返回。
        const auto question=p->建立出站问题(场景,f,action);
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
        (void)记录运行日志(L"字段询问",L"正式问题",L"动作="+std::to_wstring(action.值)+L" 状态="+std::to_wstring(static_cast<int>(question.状态))
            +L" 问题="+std::to_wstring(question.问题节点.值));
#endif
        if (question.状态==新字段询问问题建立状态::前提已变化) { publishRead({新字段询问材料状态::前提已变化,{}});return r; }
        if (question.状态!=新字段询问问题建立状态::已建立 || !有效(question.问题节点))
            throw std::logic_error("field question establishment status undefined");
        const auto receipt=p->提交询问输出(场景,f,action,question.问题节点,text.UTF8正文);
        if (!receipt) { publishRead({新字段询问材料状态::前提已变化,{}});return r; }
        if (!有效(receipt->消息节点)||!有效(receipt->入列状态)||!有效(receipt->入列动态)||receipt->提交序号==0)
            throw std::logic_error("field question output receipt incomplete");
        新本能字段询问返回材料 out;out.原因=新本能字段询问原因::已入列;
        out.正式定位=f.定位;out.已读取字段=f.字段内容;
        out.已提交输出=新本能已提交输出结果{f.窗口,f.输出特征,receipt->消息节点,action,receipt->入列状态,receipt->入列动态,receipt->提交序号};
        out.问题节点=question.问题节点;
        r.结果.字段询问=std::move(out);
        // ASK-READ-SCENE v0.5 §3.2（5380 §3.6）：问话入列后进入“动作已发出、等待结果”（等待中）。
        // 结果（问题的“答案”由无值变有值）由任务按出站来源到自然语言世界按结构比对检测并登记。
        r.结果.状态=新本能函数执行状态::异步已受理;
        r.结果.动作阶段=新本能函数动作阶段::已按函数合同返回;
        r.结果.结果取得状态=新本能函数结果取得状态::待取得;
        // 外设输出队列新增问话属顺带、不入结果组（5380 §3.6），且入列状态描述外设窗口（外设场景），
        // 不是本次动作作用对象（内部交互窗口副本）的结果目标，故不作为本次已形成状态记入X；
        // 入列事实仍随已提交输出回执返回，入列动态只用于依赖唤醒。
        r.结果.已形成动态节点组={receipt->入列动态};
        r.结果.建议观察特征节点组={f.输出特征};
        return r;
}

新本能函数本次条件结果对 执行询问需求信息核心(
    const 方法参数场景& 场景,字段询问本能运行服务& 操作) {
    // 与字段询问共用材料读回/留档/入列链；成句改走关系陈述提问，不调用生成字段询问。
    新本能函数本次条件结果对 r;
    r.条件.执行分支节点=场景.执行分支节点();
    auto* p=&操作;
    const auto capture=[&] {
        r.条件.参数角色组.clear();
        for (const auto& b:场景.全部角色绑定()) {
            新本能函数条件角色材料 c;c.有序引用=b.有序引用;c.世界场景节点=b.世界场景节点;
            if (b.有序引用 && b.有序引用->序号==4) {
                const auto feature=场景.读取绑定特征(b.有序引用->信息节点);
                if (!feature) throw std::logic_error("output feature disappeared before action");
                c.实际特征组.push_back({feature->节点,feature->当前值});
            }
            r.条件.参数角色组.push_back(std::move(c));
        }
    };
    const auto material=p->读取询问材料(场景);
    if (场景.用途()!=新方法参数场景用途::模拟)
        (void)记录运行日志(L"需求信息询问",L"读取询问材料",
            L"材料状态="+std::to_wstring(static_cast<int>(material.状态)));
    if (material.材料) capture();
    auto publishRead=[&](const 新字段询问材料读回& read) {
        新本能字段询问返回材料 v;
        if (read.材料) { v.正式定位=read.材料->定位; v.已读取字段=read.材料->字段内容; }
        switch (read.状态) {
        case 新字段询问材料状态::字段已有值:v.原因=新本能字段询问原因::字段已有值;break;
        case 新字段询问材料状态::字段不适用:v.原因=新本能字段询问原因::字段不适用;break;
        case 新字段询问材料状态::前提已变化:v.原因=新本能字段询问原因::前提已变化;break;
        case 新字段询问材料状态::问题已有答案:v.原因=新本能字段询问原因::问题已有答案;
            if (read.材料) v.问题节点=read.材料->已答问题;
            break;
        default:v.原因=新本能字段询问原因::定位未支持;break;
        }
        r.结果.字段询问=std::move(v);
        if (read.状态==新字段询问材料状态::字段已有值 || read.状态==新字段询问材料状态::字段不适用
            || read.状态==新字段询问材料状态::问题已有答案) {
            要求(r.结果.动作阶段==新本能函数动作阶段::未进入动作,"demand-info ask goal judgment after action");
            r.结果.状态=新本能函数执行状态::目标已满足;
            r.结果.结果取得状态=新本能函数结果取得状态::未取得;
        }
    };
    if (material.状态!=新字段询问材料状态::已取得) { publishRead(material); return r; }
    if (!material.材料) throw std::logic_error("demand-info ask material missing");
    const auto& m=*material.材料;
    // 内存问句路径：关系陈述提问 DTO 级材料，不新增正式D或任务。
    const auto text=p->生成需求信息询问文字(m);
    if (场景.用途()!=新方法参数场景用途::模拟)
        (void)记录运行日志(L"需求信息询问",L"生成需求信息询问文字",
            L"文字状态="+std::to_wstring(static_cast<int>(text.状态)));
    if (text.状态!=新字段询问文字状态::已生成且唯一回读) {
        新本能字段询问返回材料 v; v.正式定位=m.定位;v.已读取字段=m.字段内容;
        switch (text.状态) {
        case 新字段询问文字状态::缺知识:v.原因=新本能字段询问原因::缺语言知识;break;
        case 新字段询问文字状态::缺名称:v.原因=新本能字段询问原因::缺名称;break;
        case 新字段询问文字状态::缺指称:v.原因=新本能字段询问原因::缺指称;break;
        case 新字段询问文字状态::多义:v.原因=新本能字段询问原因::多义;break;
        case 新字段询问文字状态::转换已停用:v.原因=新本能字段询问原因::转换已停用;break;
        case 新字段询问文字状态::前提已变化:v.原因=新本能字段询问原因::前提已变化;break;
        default:v.原因=新本能字段询问原因::定位未支持;break;
        }
        r.结果.字段询问=std::move(v);return r;
    }
    if (text.UTF8正文.empty()) throw std::logic_error("generated demand-info question is empty");
    const auto fresh=p->读取询问材料(场景);
    if (fresh.状态!=新字段询问材料状态::已取得) { publishRead(fresh);return r; }
    if (!fresh.材料) throw std::logic_error("demand-info ask recheck missing");
    const auto& f=*fresh.材料;
    if (f.定位.信息节点!=m.定位.信息节点 || f.定位.正式内容路径!=m.定位.正式内容路径
        || f.自我!=m.自我 || f.交互者!=m.交互者 || f.窗口!=m.窗口 || f.输出特征!=m.输出特征
        || f.问题主体!=m.问题主体 || f.被问栏!=m.被问栏) {
        publishRead({新字段询问材料状态::前提已变化,{}});return r;
    }
    if (p->已请求停止()) return r;
    capture();
    if (新_本能函数管理类::读取本次执行实例(场景))
        新_本能函数管理类::标记本次动作入口(场景);
    const auto action=p->建立输出动作(场景,f);
    if (!有效(action)) throw std::logic_error("demand-info ask action was not published");
    r.结果.动作动态节点=action;r.结果.动作阶段=新本能函数动作阶段::已进入动作;
    r.结果.状态=新本能函数执行状态::动作结果未知;
    r.结果.结果取得状态=新本能函数结果取得状态::部分取得;
    const auto archive=p->留档出站具体表达(场景,f,action,text);
    switch(archive){
    case 新出站表达留档状态::前提已变化:
        publishRead({新字段询问材料状态::前提已变化,{}});return r;
    case 新出站表达留档状态::已留档:
    case 新出站表达留档状态::模拟不留档:break;
    default:throw std::logic_error("demand-info ask archive status undefined");
    }
    const auto question=p->建立出站问题(场景,f,action);
    if (question.状态==新字段询问问题建立状态::前提已变化) { publishRead({新字段询问材料状态::前提已变化,{}});return r; }
    if (question.状态!=新字段询问问题建立状态::已建立 || !有效(question.问题节点))
        throw std::logic_error("demand-info ask establishment status undefined");
    const auto receipt=p->提交询问输出(场景,f,action,question.问题节点,text.UTF8正文);
    if (!receipt) { publishRead({新字段询问材料状态::前提已变化,{}});return r; }
    if (!有效(receipt->消息节点)||!有效(receipt->入列状态)||!有效(receipt->入列动态)||receipt->提交序号==0)
        throw std::logic_error("demand-info ask output receipt incomplete");
    新本能字段询问返回材料 out;out.原因=新本能字段询问原因::已入列;
    out.正式定位=f.定位;out.已读取字段=f.字段内容;
    out.已提交输出=新本能已提交输出结果{f.窗口,f.输出特征,receipt->消息节点,action,receipt->入列状态,receipt->入列动态,receipt->提交序号};
    out.问题节点=question.问题节点;
    r.结果.字段询问=std::move(out);
    r.结果.状态=新本能函数执行状态::异步已受理;
    r.结果.动作阶段=新本能函数动作阶段::已按函数合同返回;
    r.结果.结果取得状态=新本能函数结果取得状态::待取得;
    r.结果.已形成动态节点组={receipt->入列动态};
    r.结果.建议观察特征节点组={f.输出特征};
    return r;
}

} // namespace 海中鱼巣
