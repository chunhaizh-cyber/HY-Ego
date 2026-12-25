#include "学习.正式需求.h"
#include "关系概念类.h"
#include "新_方法类.h"
#include "任务.学习查找.h"
#include "../核心/日志系统.h"
#include "学习.需求治理.h"
#include "概念_名称关系类.h"
#include "新_词类.h"
#include "../核心/容错检查.h"

#include <algorithm>
#include <array>
#include <stdexcept>

namespace 海中鱼巣 {

新学习治理状态 新_学习类::采用交谈称名(const 新学习承接核对& 承接,const 新学习激活读据& 据,
    概念_名称关系类& 名称,稳定编码 C,const std::vector<基础联合节点快照>& 来源,
    const 基础只读预期& 消息,std::stop_token 停) const {
    using S=新学习治理状态;
    using B=概念名称关系建立状态;
    if (据.需求.方向 || 据.需求.子项 || !据.需求.活动 || 据.所求.种类!=新学习缺口::首次名称
        || 据.所求.对象!=据.需求.词条 || !据.名称特征 || !据.命中关系与概念.empty()
        || 据.需求.需求!=承接.D || 据.任务!=承接.T || 承接.来源.方向
        || !C.值 || 来源.empty() || 消息.字段集合组.empty()) return S::输入不合法;
    auto 保护=据.保护;
    保护.insert(保护.end(),来源.begin(),来源.end());
    新学习迁移许可 门;
    const auto 核=核准学习迁移(承接,门);
    if (核!=S::已读取) return 核;
    if (停.stop_requested()) return S::已停止;
    const auto r=名称.发布普通名称组(据.需求.词条,{C},概念名称角色::别名,保护,&消息);
    switch (r.状态) {
    case B::已建立: case B::已复用: return S::已更新;
    case B::资源失败: return S::资源失败;
    case B::依赖已变化: case B::读取漂移: case B::读取未完成: return S::前提已变化;
    default: return S::结构不一致;
    }
}

新学习治理状态 新_学习类::采用结果域称名(const 新学习承接核对& 承接,const 新学习激活读据& 据,
    概念_名称关系类& 名称,std::int64_t 值,
    const std::vector<基础联合节点快照>& 来源,const 基础只读预期& 消息,std::stop_token 停) const {
    using S=新学习治理状态;
    using B=概念名称关系建立状态;
    const auto& n=据.需求.方向;
    if (!n || !据.需求.活动 || 据.需求.子项 || n!=承接.来源.方向 || 据.需求.需求!=承接.D
        || 据.任务!=承接.T || 来源.empty() || 值 < -1 || 值 > 1) return S::输入不合法;
    auto 保护=据.保护;
    保护.insert(保护.end(),来源.begin(),来源.end());
    新学习迁移许可 门;
    const auto 核=核准学习迁移(承接,门);
    if (核!=S::已读取) return 核;
    if (停.stop_requested()) return S::已停止;
    const auto r=名称.确认结果域称名(n->比较概念,n->词条,值,保护,据.所求.特征类型,消息);
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
    try { (void)调试日志<调试切片::TASK_SCHEDULING>(L"学习",L"名称所有者确认",[&] {
        return L"status="+std::to_wstring(int(r.状态));
    }); } catch (...) {}
#endif
    switch (r.状态) {
    case B::已建立: case B::已复用: return S::已更新;
    case B::资源失败: return S::资源失败;
    case B::方向冲突: return S::未找到;
    case B::依赖已变化: case B::读取漂移: case B::读取未完成: return S::前提已变化;
    default: return S::结构不一致;
    }
}

namespace {
using S = 新学习治理状态;
using B = 基础结构操作状态;
using A = 基础节点组追加状态;
using 缺口 = 新词典学习缺口种类;
using 快照 = 基础联合节点快照;
constexpr std::int64_t 直属 = 0x4C510002, 子目标 = 0x4C510003;
enum 字段 : std::size_t {
    类型, 记录号, 目标信息, 目标类型, 形式, 参照, 比较, 位置, 活动, 权重,
    原任务, 工作号, 原缺口, 原特征, 比较概念, 语言, 项数
};
struct 学习键组 final {
    稳定编码 需求类型;
    std::array<稳定编码, 项数> 键{};
};

学习键组 取键(稳定编码 类型键, bool 创建, bool 允许未登记 = false) {
    static std::mutex 登记锁;
    static 学习键组 登记;
    std::lock_guard 锁(登记锁);
    if (!有效(登记.需求类型)) {
        if (允许未登记) return {};
        if (!创建) throw S::未就绪;
        auto r = 全局基础数据集.原子建立节点组(std::vector<基础组内新节点>(项数));
        if (r.状态 == B::资源失败) throw S::资源失败;
        if (r.状态 != B::已完成 || r.节点组.size() != 项数) throw S::结构不一致;
        学习键组 新;
        新.键[类型] = 类型键;
        新.需求类型 = r.节点组[0];
        std::copy(r.节点组.begin() + 1, r.节点组.end(), 新.键.begin() + 1);
        登记 = 新;
    }
    if (登记.键[类型] != 类型键) throw S::结构不一致;
    return 登记;
}

void 核事实(bool 成立) {
    if (!成立) throw S::结构不一致;
}

struct 学习读集 final {
    std::map<稳定编码, 快照> 组;

    void 合入(const std::vector<快照>& 输入) {
        核事实(!输入.empty());
        for (const auto& n : 输入) {
            const auto [it, 新] = 组.try_emplace(n.结构.节点.编码, n);
            const auto& 原 = it->second;
            if (!新 && (原.结构.字段组 != n.结构.字段组 || 原.入向字段组 != n.入向字段组
                || 原.入向外部关系组 != n.入向外部关系组 || 原.出向外部关系组 != n.出向外部关系组))
                throw S::前提已变化;
        }
    }

    const 快照& 读(稳定编码 节点) {
        if (auto it = 组.find(节点); it != 组.end()) return it->second;
        auto r = 全局基础数据集.查询节点组完整结构({节点});
        if (r.状态 == B::资源失败) throw S::资源失败;
        核事实(r.状态 == B::已完成 && r.节点组.size() == 1 && r.节点组[0].快照
            && r.节点组[0].快照->结构.节点.编码 == 节点);
        return 组.emplace(节点, std::move(*r.节点组[0].快照)).first->second;
    }

    std::vector<快照> 交出() {
        std::vector<快照> out;
        out.reserve(组.size());
        for (auto& [id, s] : 组) out.push_back(std::move(s));
        return out;
    }
};

稳定编码 查词(学习读集& 集, const 新学习读据服务& 服务, 稳定编码 W) {
    const auto 词 = 服务.词.读取词条保护(W);
    if (词.状态 == 新词条保护状态::前提已变化) throw S::前提已变化;
    if (词.状态 == 新词条保护状态::资源失败) throw S::资源失败;
    核事实(词.状态 == 新词条保护状态::已读取 && 词.信息 && 词.信息->节点 == W);
    集.合入(词.完整保护);
    核事实(集.组.contains(W));
    return 词.信息->语言节点;
}

// 已知的是 W 在 C 下有待确认的词义，用正式子概念名称判断是否已经满足。
void 核原方向(学习读集& 集, const 新学习读据服务& 服务, const 新正式学习需求& d,
    稳定编码 语种, bool 新建) {
    const auto& x = *d.方向;
    核事实(!d.子项 && x.词条 == d.词条 && x.语言 == 语种);
    const auto 读 = 服务.名称.读取词义方向保护(x.比较概念,x.词条);
    using R = 概念名称关系查询状态;
    if (读.状态 == R::资源失败) throw S::资源失败;
    if (读.状态 == R::读取未完成 || 读.状态 == R::依赖不存在) throw S::未就绪;
    if (读.状态 == R::读取漂移 || 读.状态 == R::依赖已变化
        || (新建 && 读.状态 == R::未找到)) throw S::前提已变化;
    核事实(读.状态 == R::已找到
        && 读.类型 == d.目标.目标特征类型概念节点);
    if (新建 && 读.当前值.has_value()) throw S::前提已变化;
    集.合入(读.完整保护);
}

void 核目标(学习读集& 集, const 新学习读据服务& 服务, const 新需求目标定义& t,
    bool 子, bool 方向 = false, bool 方法 = false, bool 组合 = false, bool 语境 = false) {
    if (语境 && (子 || 方向 || 方法 || 组合)) throw S::输入不合法;
    if (组合 && (子 || 方向 || 方法)) throw S::输入不合法;
    if (方法 && (子 || 方向)) throw S::输入不合法;
    if (方向 && 子) throw S::输入不合法;
    const auto FT = t.目标特征类型概念节点;
    const auto 槽 = 服务.类型.读取先天特征类型槽(语境 ? 先天特征类型槽::本次词义 : 组合 ? 先天特征类型槽::复合关系定义引用
        : 方法 ? 先天特征类型槽::待学习方法信息引用 : 方向 ? 先天特征类型槽::名称对应方向
        : 子 ? 先天特征类型槽::词典材料 : 先天特征类型槽::概念名称挂接);
    if (槽.状态 == 特征概念规则状态::资源失败) throw S::资源失败;
    if (槽.状态 == 特征概念规则状态::前提已变化) throw S::前提已变化;
    if (槽.状态 != 特征概念规则状态::已完成 || !槽.类型根) throw S::未就绪;
    集.合入(槽.完整保护组);
    if (槽.类型根 != FT || t.目标形式 != 新需求目标形式::值 || t.目标值域概念节点 != FT
        || !t.目标比较关系概念节点 || t.目标变化方向 || t.引用内容定位 || t.新增成员来源见证
        || t.取值位置 != (子 || 方向 || 语境 ? 特征取值位置::当前值 : 特征取值位置::历史不同值)) throw S::输入不合法;
    const auto b = 服务.比较.读取二次特征定义保护(*t.目标比较关系概念节点);
    if (b.前提已变化) throw S::前提已变化;
    if (b.状态 == B::资源失败) throw S::资源失败;
    if (b.状态 != B::已完成 || !b.信息) throw S::输入不合法;
    const std::vector<二次特征概念输入定义> 输入{
        {0, 二次特征输入角色::左输入, 二次特征输入来源种类::特征准确值, FT},
        {1, 二次特征输入角色::右输入, 二次特征输入来源种类::特征准确值, FT}};
    const auto& 域 = b.信息->结果域种类组;
    const auto 算法 = 方向 ? 二次特征算法::有向特征差值 : 二次特征算法::特征材料相似度;
    if (b.信息->算法 != 算法 || b.信息->输入定义组 != 输入
        || b.信息->语言适用范围 || b.信息->参照特征概念节点 != FT
        || std::ranges::find(域, 二次特征结果域种类::包含于参照值域) == 域.end()) throw S::输入不合法;
    集.合入(b.预期节点组);
    const auto 定义 = 核验需求目标定义保护(t, 服务.类型, 服务.比较);
    using V = 新需求目标定义核验状态;
    if (定义.状态 == V::资源失败) throw S::资源失败;
    if (定义.状态 == V::前提已变化) throw S::前提已变化;
    if (定义.状态 == V::依赖未就绪) throw S::未就绪;
    if (定义.状态 != V::已完成) throw S::结构不一致;
    集.合入(定义.完整保护);
}

// 来源独立于语言消息。用方法所有者的同一份保护复核 H、D、T 与作用范围。
void 核方法来源(学习读集& 集, const 新学习读据服务& 服务, const 新学习记录& 记) {
    using M = 新_方法类::方法谱系判断状态;
    if (!服务.方法) throw S::未就绪;
    核事实(!记.来源组.empty());
    if (记.来源组.front().来源.教学) {
        const auto self=记.来源组.front().来源.受话者;
        const auto rows=服务.方法->读取语言方法出处(self);
        集.读(记.所求.对象);
        for (const auto& p:记.来源组) {
            const auto& s=p.来源;
            核事实(s.教学 && s.受话者==self && !s.方向 && s.查验依据.size()==4
                && s.查验依据.front()==记.所求.对象 && s.查验依据[1]==self);
            const auto& a=*s.教学;
            if (有效(a.入口步骤)) {
                std::vector<快照> 护;
                const auto 头组=服务.方法->读取待完善方法(self,&护);
                const auto h=std::ranges::find(头组,记.所求.对象,&待完善方法读回::头);
                核事实(h!=头组.end() && h->头==a.定义说明 && h->范围.窗口==s.原窗
                    && h->范围.说明者==s.说话者 && h->范围.场景==记.所求.适用范围
                    && s.查验依据[2]==h->范围.场景 && s.查验依据[3]==a.入口步骤
                    && a.入口步骤==s.材料 && a.定义消息==s.原消息 && a.定义含义==s.阶段
                    && a.起点==s.起始标量 && a.终点==s.结束标量
                    && std::ranges::count_if(h->各句,[&](const auto& r) {
                        return r.编号=="B071-1" && r.消息==s.原消息 && r.含义==s.阶段
                            && r.绑定==std::vector<稳定编码>{h->头,a.入口步骤};
                    })==1);
                集.合入(护);
                集.读(s.原消息); 集.读(s.阶段);
                continue;
            }
            const auto 核出处=[&](稳定编码 id,稳定编码 m,稳定编码 u,std::uint64_t b,std::uint64_t e) {
                const auto i=std::ranges::find(rows,id,&新待学习方法索引项::节点);
                核事实(i!=rows.end() && i->出处==新语言方法出处{self,m,u,记.所求.对象,self,
                    s.查验依据[2],static_cast<std::int64_t>(b),static_cast<std::int64_t>(e)});
                集.读(id); 集.读(m); 集.读(u);
            };
            核出处(a.定义说明,a.定义消息,a.定义含义,a.起点,a.终点);
            核出处(s.材料,s.原消息,s.阶段,s.起始标量,s.结束标量);
            const auto 目标=服务.存在.读取存在身份保护(s.查验依据[2]);
            if (目标.状态==B::资源失败) throw S::资源失败;
            if (目标.前提已变化) throw S::前提已变化;
            核事实(目标.信息 && 目标.信息->专属存在概念节点==记.所求.适用范围);
            集.合入(目标.预期节点组);
        }
        return;
    }
    std::optional<新缺失方法信息> h;
    std::vector<快照> 保护;
    const auto 状态 = 服务.方法->读取缺失方法来源保护(记.所求.对象, h, 保护);
    if (状态 == M::资源失败) throw S::资源失败;
    if (状态 == M::前提已变化) throw S::前提已变化;
    核事实(状态 == M::成立 && h && h->方法头节点 == 记.所求.对象 && !记.来源组.empty());
    const auto& d = h->定义;
    const auto& g = d.方法头.作用存在概念组;
    核事实(g.size() == 1 && g.front() == 记.所求.适用范围);
    for (const auto& p : 记.来源组) {
        const auto& s = p.来源;
        核事实(s.材料 == h->方法头节点 && 有效(s.阶段) && !s.方向 && !有效(s.原消息)
            && s.查验依据.size() == 3 && s.查验依据[0] == d.来源需求节点
            && s.查验依据[1] == d.来源任务节点 && s.查验依据[2] == s.阶段);
    }
    集.合入(保护);
}

// 新建才核当前缺口。已取得知识后仍可独读原 D。
void 核缺口(学习读集& 集, const 新学习读据服务& 服务, const 新正式学习需求& d) {
    const auto 词 = 服务.词.解码词条快照(集.组.at(d.词条));
    核事实(词.状态 == 新词条快照解码状态::已解码 && 词.信息);
    std::optional<稳定编码> F;
    if (词.信息->挂接) for (const auto id : 词.信息->挂接->特征节点组) {
        const auto h = 服务.特征.读取特征头保护(id);
        if (h.状态 == 新特征头保护状态::资源失败) throw S::资源失败;
        if (h.状态 == 新特征头保护状态::前提已变化) throw S::前提已变化;
        核事实(h.信息 && h.状态 == 新特征头保护状态::已读取 && h.信息->特征节点 == id);
        集.合入(h.完整保护);
        if (h.信息->特征类型根 == d.目标.目标特征类型概念节点) {
            核事实(!F && !h.信息->上级特征节点);
            F = id;
        }
    }
    if (d.子项) {
        const auto& 子 = *d.子项;
        if (子.空特征 != F || 子.种类 != (F ? 缺口::参数当前值未取得 : 缺口::参数特征未形成))
            throw S::前提已变化;
        std::vector<快照> 保护;
        const auto t = 服务.任务.读取任务所属需求保护(子.父任务, 保护);
        if (t.状态 == 特征任务成员读取状态::资源失败) throw S::资源失败;
        if (t.状态 == 特征任务成员读取状态::未装配) throw S::未就绪;
        核事实(t.状态 == 特征任务成员读取状态::已读取 && t.需求节点 == 子.父需求);
        集.合入(保护);
        核事实(集.组.contains(子.父任务));
        if (!F) return;
    }
    if (!F) throw S::未就绪;
    const auto 读 = 服务.特征.读取特征完整保护(*F);
    if (读.状态 == 新特征完整读取状态::资源失败) throw S::资源失败;
    if (读.状态 == 新特征完整读取状态::前提已变化) throw S::前提已变化;
    核事实(读.状态 == 新特征完整读取状态::已读取 && 读.信息 && 读.信息->特征.节点 == F
        && 读.信息->特征类型根 == d.目标.目标特征类型概念节点);
    集.合入(读.信息->完整保护组);
    if (读.信息->特征.当前值) throw S::前提已变化;
    if (d.子项) return;
    if (!读.信息->特征.历史不同值.empty() || !读.信息->特征.历史值命中信息.empty())
        throw S::前提已变化;
    const auto 名 = 服务.名称.读取词条名称候选保护(d.词条);
    using N = 概念名称关系查询状态;
    if (名.状态 == N::资源失败) throw S::资源失败;
    if (名.状态 == N::读取漂移 || 名.状态 == N::依赖已变化 || 名.状态 == N::已找到)
        throw S::前提已变化;
    核事实(名.状态 == N::未找到 && 名.候选组.empty());
    集.合入(名.完整保护);
}

基础组内新节点 编码(const 学习键组& k, const 新正式学习需求& d) {
    const auto& t = d.目标;
    const auto& f = k.键;
    基础组内新节点 n;
    n.字段组 = {{f[类型], k.需求类型}, {f[记录号], 基础值{std::vector<std::uint64_t>{d.记录.号}}},
        {f[目标信息], d.目标信息()}, {f[目标类型], t.目标特征类型概念节点},
        {f[形式], 基础值{static_cast<std::int64_t>(t.目标形式)}}, {f[参照], *t.目标值域概念节点},
        {f[比较], *t.目标比较关系概念节点}, {f[位置], 基础值{static_cast<std::int64_t>(t.取值位置)}},
        {f[活动], 基础值{std::int64_t{d.活动}}}, {f[权重], 基础值{d.权重}}};
    if (d.方向) {
        const auto& x = *d.方向;
        n.字段组.push_back({f[比较概念], x.比较概念});
        n.字段组.push_back({f[语言], x.语言});
    }
    if (d.子项) {
        const auto& 子 = *d.子项;
        n.字段组.push_back({f[原任务], 子.父任务});
        n.字段组.push_back({f[工作号], 基础值{std::vector<std::uint64_t>{子.工作号}}});
        n.字段组.push_back({f[原缺口], 基础值{static_cast<std::int64_t>(子.种类)}});
        if (子.空特征) n.字段组.push_back({f[原特征], *子.空特征});
    }
    return n;
}

基础外部关系 父边(const 快照& n) {
    std::optional<基础外部关系> 命中;
    for (const auto& 边 : n.入向外部关系组) {
        if (边.类型 != 基础外部关系类型::父子 || (边.角色或顺序 != 直属 && 边.角色或顺序 != 子目标))
            continue;
        核事实(!命中 && 有效(边.编码) && 有效(边.源节点) && 边.目标节点 == n.结构.节点.编码
            && 边.目标节点 != 边.源节点);
        命中 = 边;
    }
    核事实(命中.has_value());
    return *命中;
}

struct 需求现场 final {
    const 新_学习类& 所有者;
    新学习队列结果 Q;
    学习键组 k;
    学习读集 集;

    新正式学习需求 解码(const 基础外部关系& 边) {
        const auto& n = 集.读(边.目标节点);
        核事实(父边(n) == 边);
        const bool 子 = 边.角色或顺序 == 子目标;
        std::array<const 基础字段内容*, 项数> f{};
        for (const auto& a : n.结构.字段组) {
            const auto p = std::ranges::find(k.键, a.字段节点);
            核事实(p != k.键.end() && a.所属节点 == 边.目标节点 && 有效(a.编码));
            auto& v = f[p - k.键.begin()];
            核事实(!v);
            v = &a.内容;
        }
        const auto 引用 = [&](字段 i) {
            auto p = std::get_if<稳定编码>(f[i]);
            核事实(p && 有效(*p));
            return *p;
        };
        const auto 值 = [&](字段 i) -> const 基础原始值& {
            auto p = std::get_if<基础值>(f[i]);
            核事实(p != nullptr);
            return p->材料;
        };
        const auto 整数 = [&](字段 i) {
            auto p = std::get_if<std::int64_t>(&值(i));
            核事实(p != nullptr);
            return *p;
        };
        const auto 号 = [&](字段 i) {
            auto p = std::get_if<std::vector<std::uint64_t>>(&值(i));
            核事实(p && p->size() == 1 && p->front());
            return p->front();
        };
        核事实(引用(类型) == k.需求类型 && 整数(形式) == static_cast<std::int64_t>(新需求目标形式::值)
            && (整数(活动) == 0 || 整数(活动) == 1) && 整数(权重) == Q.基础权重);
        新正式学习需求 d{Q.自我, 边.目标节点, {}, {Q.队列, 号(记录号)},
            {引用(目标类型), 新需求目标形式::值, 引用(参照), 引用(比较)}, {}, 整数(活动) == 1, 整数(权重)};
        auto r = 所有者.读取(d.记录);
        if (r.状态 == S::资源失败) throw S::资源失败;
        核事实(r.记录 && !r.记录->来源组.empty());
        const auto& 求 = r.记录->所求;
        const bool 语境=求.种类==新学习缺口::本次词义;
        d.目标.取值位置 = 子 || 语境 || f[比较概念] ? 特征取值位置::当前值 : 特征取值位置::历史不同值;
        核事实(d.目标.目标值域概念节点 == d.目标.目标特征类型概念节点
            && 整数(位置) == static_cast<std::int64_t>(d.目标.取值位置));
        if (语境) {
            核事实(!子 && !f[比较概念] && !f[语言] && 求.对象==引用(目标信息)
                && 求.特征类型==引用(目标类型) && 求.对象==r.记录->来源组.front().来源.阶段);
            d.词出现=求.对象;
            d.词条=求.适用范围;
        } else if (求.种类 == 新学习缺口::方法) {
            核事实(!子 && !f[比较概念] && !f[语言] && 求.对象 == 引用(目标信息));
            if (r.记录->来源组.front().来源.教学) d.所教操作=求.对象;
            else d.缺失头 = 求.对象;
        } else if (求.种类 == 新学习缺口::复合关系) {
            核事实(!子 && !f[比较概念] && !f[语言] && 求.对象==引用(目标信息)
                && 求.特征类型==引用(目标类型) && !求.给定角色.empty() && !求.待求角色.empty()
                && 求.给定角色!=求.待求角色);
            d.结构概念=求.对象;
        } else d.词条 = 引用(目标信息);
        if (求.种类 == 新学习缺口::名称方向) {
            核事实(!子);
            d.方向 = 新学习方向定位{引用(比较概念), d.词条, 引用(语言)};
            核事实(求.对象 == d.方向->词条 && 求.适用范围 == d.方向->比较概念
                && r.记录->来源组.front().来源.方向 == d.方向);
        } else if (!语境 && !有效(d.缺失头) && !有效(d.所教操作) && !有效(d.结构概念)) {
            核事实(求.种类 == 新学习缺口::首次名称 && 求.对象 == d.词条
                && !f[比较概念] && !f[语言]);
        }
        if (子) {
            const auto 种类 = f[原特征] ? 缺口::参数当前值未取得 : 缺口::参数特征未形成;
            核事实(整数(原缺口) == static_cast<std::int64_t>(种类));
            d.子项 = 新学习子项来源{边.源节点, 引用(原任务), 号(工作号), 种类, {}};
            if (f[原特征]) d.子项->空特征 = 引用(原特征);
            核事实(std::ranges::any_of(r.记录->来源组, [&](const auto& s) {
                return s.需求 == 边.源节点 && s.任务 == d.子项->父任务;
            }));
        } else 核事实(!f[原任务] && !f[工作号] && !f[原缺口] && !f[原特征]
            && r.记录->所求.特征类型 == d.目标.目标特征类型概念节点);
        return d;
    }

    std::optional<新正式学习需求> 查同层(稳定编码 父, bool 子, std::uint64_t 号,
        std::vector<基础外部关系>& 边组) {
        std::set<std::uint64_t> 已见;
        const auto 原 = 所有者.读取({Q.队列, 号});
        if (原.状态 == S::资源失败) throw S::资源失败;
        核事实(原.记录.has_value());
        std::optional<新正式学习需求> 命中;
        for (const auto& 边 : 集.读(父).出向外部关系组) {
            if (边.类型 != 基础外部关系类型::父子 || (边.角色或顺序 != 直属 && 边.角色或顺序 != 子目标))
                continue;
            核事实(边.源节点 == 父 && 边.角色或顺序 == (子 ? 子目标 : 直属));
            auto d = 解码(边);
            核事实(已见.insert(d.记录.号).second && (!子 || d.记录.号 == 号));
            if (d.记录.号 == 号) 命中 = d;
            else if (d.目标信息() == 原.记录->所求.对象) {
                const auto 他 = 所有者.读取(d.记录);
                if (他.状态 == S::资源失败) throw S::资源失败;
                核事实(他.记录 && 他.记录->所求 != 原.记录->所求);
            }
            边组.push_back(边);
        }
        return 命中;
    }

    新正式学习需求 核直属身份(稳定编码 D) {
        const auto 边 = 父边(集.读(D));
        核事实(边.源节点 == Q.队列 && 边.角色或顺序 == 直属);
        auto d = 解码(边);
        std::vector<基础外部关系> 边组;
        const auto 同 = 查同层(Q.队列, false, d.记录.号, 边组);
        核事实(同 && 同->需求 == D);
        return d;
    }
};
} // namespace

// 可从概念比较的反向读取栈进入。只读身份，不取装配锁、不核目标或回调任务。
std::optional<特征需求引用读取结果> 新_学习类::读取学习来源身份(
    const 新_存在类& 存在, 稳定编码 D) const noexcept try {
    using R = 特征需求引用读取结果;
    using V = 特征概念规则状态;
    新学习队列结果 Q;
    稳定编码 类型键, 队列类型;
    {
        std::lock_guard 锁(记录_.记录锁_);
        Q = 记录_.绑定_;
        类型键 = 类型键_;
        队列类型 = 队列类型_;
    }
    if (!Q.实例号) return std::nullopt;
    const auto k = 取键(类型键, false, true);
    if (!有效(k.需求类型)) return std::nullopt;
    const auto 识别 = 全局基础数据集.查询完整节点结构(D);
    if (识别.状态 == B::资源失败) return R{V::资源失败};
    if (识别.状态 == B::节点不存在) return std::nullopt;
    核事实(识别.状态 == B::已完成 && 识别.结构 && 识别.结构->节点.编码 == D);
    const auto& 字段组 = 识别.结构->字段组;
    if (std::ranges::find(字段组, 类型键, &基础字段关系::字段节点) == 字段组.end())
        return std::nullopt;
    auto 批 = 全局基础数据集.查询节点组完整结构({Q.自我, Q.队列, D});
    if (批.状态 == B::资源失败) return R{V::资源失败};
    核事实(批.状态 == B::已完成 && 批.节点组.size() == 3);
    const auto 主体 = 存在.解码主体存在身份批次(Q.自我, 批.节点组);
    核事实(主体.状态 == 新主体身份批次状态::已解码 && 主体.存在节点 == Q.自我);
    需求现场 现场{*this, Q, k};
    for (auto& n : 批.节点组) {
        核事实(n.快照 && n.快照->结构.节点.编码 == n.查询节点);
        核事实(现场.集.组.emplace(n.查询节点, std::move(*n.快照)).second);
    }
    const auto& q = 现场.集.组.at(Q.队列);
    const auto& f = q.结构.字段组;
    核事实(f.size() == 1 && f.front().所属节点 == Q.队列 && f.front().字段节点 == 类型键
        && f.front().内容 == 基础字段内容{队列类型});
    std::optional<基础外部关系> 所属;
    const auto 同角色 = [](const 基础外部关系& 边) {
        return 边.类型 == 基础外部关系类型::父子 && 边.角色或顺序 == 学习治理内部::所属角色;
    };
    for (const auto& 边 : q.入向外部关系组) if (同角色(边)) {
        核事实(!所属 && 有效(边.编码) && 边.源节点 == Q.自我 && 边.目标节点 == Q.队列);
        所属 = 边;
    }
    const auto& 出 = 现场.集.组.at(Q.自我).出向外部关系组;
    核事实(所属 && std::ranges::count_if(出, 同角色) == 1 && std::ranges::find(出, *所属) != 出.end());
    const auto 边 = 父边(现场.集.组.at(D));
    const bool 子 = 边.角色或顺序 == 子目标;
    const auto 直属项 = 现场.核直属身份(子 ? 边.源节点 : D);
    if (子) {
        std::vector<基础外部关系> 同层;
        const auto 项 = 现场.查同层(边.源节点, true, 直属项.记录.号, 同层);
        核事实(项 && 项->需求 == D && 项->词条 == 直属项.词条);
    }
    auto 保护 = 现场.集.交出();
    const auto 核 = 全局基础数据集.核验联合节点预期(保护);
    if (核 == A::资源失败) return R{V::资源失败};
    if (核 == A::预期不符) return R{V::前提已变化};
    核事实(核 == A::已完成);
    {
        std::lock_guard 锁(记录_.记录锁_);
        if (记录_.绑定_.实例号 != Q.实例号) return R{V::前提已变化};
    }
    return R{V::已完成, 特征需求成员身份{D, Q.自我, false}, std::move(保护)};
} catch (S s) {
    using V = 特征概念规则状态;
    return 特征需求引用读取结果{s == S::资源失败 ? V::资源失败
        : s == S::前提已变化 ? V::前提已变化 : V::内部不一致};
} catch (const std::bad_alloc&) { return 特征需求引用读取结果{特征概念规则状态::资源失败}; }
catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取学习来源身份", L"任务所属学习需求反查异常。"); }

新正式学习结果 新_学习类::读取正式学习需求(const 新学习读据服务& 服务, 稳定编码 D) const noexcept try {
    if (!有效(D)) return {S::输入不合法};
    稳定编码 类型键;
    std::vector<快照> 保护;
    const auto Q = 读取所属保护(服务.存在, 类型键, 保护);
    if (Q.状态 != S::已读取) return {Q.状态};
    需求现场 现场{*this, Q, 取键(类型键, false)};
    现场.集.合入(保护);
    const auto 边 = 父边(现场.集.读(D));
    const bool 子 = 边.角色或顺序 == 子目标;
    auto d = 现场.核直属身份(子 ? 边.源节点 : D);
    核目标(现场.集, 服务, d.目标, false, d.方向.has_value(), 有效(d.缺失头) || 有效(d.所教操作), 有效(d.结构概念), 有效(d.词出现));
    if (子) {
        std::vector<基础外部关系> 全部;
        const auto 命中 = 现场.查同层(d.需求, true, d.记录.号, 全部);
        核事实(命中 && 命中->需求 == D && 命中->词条 == d.词条 && 命中->权重 == d.权重);
        d = *命中;
        核目标(现场.集, 服务, d.目标, true);
    }
    if (有效(d.缺失头) || 有效(d.所教操作)) {
        const auto r = 读取(d.记录);
        if (!r.记录) return {r.状态};
        核方法来源(现场.集, 服务, *r.记录);
    } else if (有效(d.结构概念)) {
        现场.集.读(d.结构概念);
    } else {
        const auto 语种 = 查词(现场.集, 服务, d.词条);
        if (有效(d.词出现)) 现场.集.读(d.词出现);
        if (d.方向) 核原方向(现场.集, 服务, d, 语种, false);
    }
    auto 批 = 现场.集.交出();
    const auto 核 = 全局基础数据集.核验联合节点预期(批);
    if (核 == A::资源失败) return {S::资源失败};
    if (核 == A::预期不符) return {S::前提已变化};
    核事实(核 == A::已完成);
    return {S::已读取, d, std::move(批)};
} catch (S s) { return {s == S::输入不合法 ? S::结构不一致 : s}; }
catch (const std::bad_alloc&) { return {S::资源失败}; }
catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取正式学习需求", L"学习需求独读异常。"); }

// 只能由本次正式取材生成。外部只持有不透明句柄，不能替换预期或改写目标。
struct 新学习提交凭据 final {
    const 新_学习类* 所有者 = nullptr;
    新学习出生请求 请求;
    基础节点组追加请求 写;
    bool 已消费 = false; // 写门保护
};

新学习治理状态 新_学习类::备齐学习需求类型(const 新_存在类& 存在) noexcept try {
    稳定编码 类型键;
    std::vector<快照> 保护;
    const auto Q = 读取所属保护(存在, 类型键, 保护);
    if (Q.状态 != S::已读取) return Q.状态;
    return 有效(取键(类型键, true).需求类型) ? S::已读取 : S::未就绪;
} catch (S s) { return s; }
catch (const std::bad_alloc&) { return S::资源失败; }

新正式学习结果 新_学习类::按记录读取直属学习需求(
    const 新学习读据服务& 服务, 新学习记录标识 记录) const noexcept try {
    稳定编码 类型键;
    std::vector<快照> 保护;
    const auto Q = 读取所属保护(服务.存在, 类型键, 保护);
    if (Q.状态 != S::已读取) return {Q.状态};
    if (!记录.号 || 记录.队列 != Q.队列) return {S::输入不合法};
    const auto 原 = 读取(记录);
    if (!原.记录) return {原.状态};
    需求现场 现场{*this, Q, 取键(类型键, false)};
    现场.集.合入(保护);
    std::vector<基础外部关系> 全部;
    const auto 同 = 现场.查同层(Q.队列, false, 记录.号, 全部);
    const auto 核 = 全局基础数据集.核验联合节点预期(现场.集.交出());
    if (核 == A::资源失败) return {S::资源失败};
    if (核 == A::预期不符) return {S::前提已变化};
    核事实(核 == A::已完成);
    if (!同) return {S::未找到};
    auto 读 = 读取正式学习需求(服务, 同->需求);
    if (读.信息 && (读.信息->记录 != 记录 || 读.信息->子项
        || 读.信息->目标信息() != 原.记录->所求.对象))
        return {S::结构不一致};
    return 读;
} catch (S s) { return {s}; }
catch (const std::bad_alloc&) { return {S::资源失败}; }

新正式学习结果 新_学习类::按记录读取学习子项(const 新学习读据服务& 服务,
    新学习记录标识 记录, 稳定编码 父D, 稳定编码 父T) const noexcept try {
    if (!有效(父D) || !有效(父T) || !记录.号) return {S::输入不合法};
    稳定编码 类型键;
    std::vector<快照> 保护;
    const auto Q=读取所属保护(服务.存在,类型键,保护);
    if (Q.状态!=S::已读取) return {Q.状态};
    if (Q.队列!=记录.队列) return {S::输入不合法};
    需求现场 现场{*this,Q,取键(类型键,false)};
    现场.集.合入(保护);
    const auto 父=现场.核直属身份(父D);
    if (父.记录!=记录) return {S::输入不合法};
    std::vector<基础外部关系> 全部;
    const auto 同=现场.查同层(父D,true,记录.号,全部);
    if (!同) {
        const auto 核=全局基础数据集.核验联合节点预期(现场.集.交出());
        if (核==A::资源失败) return {S::资源失败};
        if (核==A::预期不符) return {S::前提已变化};
        核事实(核==A::已完成);
        return {S::未找到};
    }
    auto 读=读取正式学习需求(服务,同->需求);
    if (读.信息 && (!读.信息->子项 || 读.信息->子项->父需求!=父D
        || 读.信息->子项->父任务!=父T || 读.信息->记录!=记录 || 读.信息->词条!=父.词条))
        return {S::结构不一致};
    return 读;
} catch (S s) { return {s}; }
catch (const std::bad_alloc&) { return {S::资源失败}; }
catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"按记录读取学习子项",L"学习子项来源独读异常。"); }

稳定编码 新_学习类::核出生认领(const 新学习出生请求& r,
    std::optional<新学习方向定位>* 方向) const {
    const auto& 子 = r.子项;
    if (bool(子)!=bool(r.材料核收)) throw S::输入不合法;
    if (子) {
        const auto& w=*r.材料核收->原工作;
        const auto& p=w.定位.来源;
        if (!新学习材料核收::可提议(w) || w.工作号!=子->工作号 || p.D!=子->父需求 || p.T!=子->父任务
            || p.记录!=r.记录 || p.来源序号!=r.来源序号 || p.步骤!=r.步骤 || p.交接号!=r.交接号
            || p.修订!=r.修订 || p.Vt!=w.依据->资格.信息->虚拟存在
            || w.条件->材料类型!=r.目标.目标特征类型概念节点 || w.条件->材料特征!=子->空特征
            || 子->种类!=(子->空特征 ? 缺口::参数当前值未取得 : 缺口::参数特征未形成))
            throw S::输入不合法;
    }
    std::lock_guard 锁(记录_.记录锁_);
    if (记录_.停止_) throw S::已停止;
    if (记录_.绑定_.队列 != r.记录.队列) throw S::输入不合法;
    const auto it = 记录_.记录组_.find(r.记录.号);
    if (it == 记录_.记录组_.end()) throw S::未找到;
    const auto& 源 = it->second;
    if ((源.所求.种类 != 新学习缺口::首次名称 && (子 || (源.所求.种类 != 新学习缺口::名称方向 && 源.所求.种类 != 新学习缺口::方法
            && 源.所求.种类 != 新学习缺口::复合关系 && 源.所求.种类 != 新学习缺口::本次词义)))
        || r.来源序号 > 源.来源组.size())
        throw S::输入不合法;
    const auto& 项 = 源.来源组[static_cast<std::size_t>(r.来源序号 - 1)];
    if (源.修订 != r.修订 || 项.步骤 != r.步骤 || 项.交接号 != r.交接号 || 项.交接步骤 != r.步骤)
        throw S::前提已变化;
    if (子) {
        const auto& w=*r.材料核收->原工作;
        if (记录_.绑定_.实例号!=w.定位.来源.实例号 || 源.所求.对象!=w.条件->词条
            || 项.进度 != 新学习进度::已承接 || 项.需求 != 子->父需求 || 项.任务 != 子->父任务)
            throw S::前提已变化;
    } else if (项.进度 != 新学习进度::已认领 || 源.所求.特征类型 != r.目标.目标特征类型概念节点)
        throw S::前提已变化;
    if (方向) *方向 = 项.来源.方向;
    return 项.来源.方向 ? 项.来源.方向->词条 : 源.所求.对象;
}

新学习治理状态 新_学习类::提交正式学习需求(
    const std::shared_ptr<新学习提交凭据>& 凭据, 稳定编码& D) noexcept try {
    D = {};
    if (!凭据 || 凭据->所有者 != this) return S::输入不合法;
    std::lock_guard 门(写门_);
    if (凭据->已消费) return S::输入不合法;
    凭据->已消费 = true;
    核出生认领(凭据->请求);
    const auto 建 = 全局基础数据集.原子追加节点组(凭据->写);
    if (建.状态 == A::预期不符) return S::前提已变化;
    if (建.状态 == A::资源失败) return S::资源失败;
    核事实(建.状态 == A::已完成);
    if (建.新节点组.size() != 1 || !有效(建.新节点组.front())) return S::结果待核;
    D = 建.新节点组.front();
    return S::已建立;
} catch (S s) { return s; }
catch (const std::bad_alloc&) { return S::资源失败; }

新正式学习结果 新_学习类::准备正式学习需求(const 新学习读据服务& 服务,
    const 新学习出生请求& r, std::shared_ptr<新学习提交凭据>& 凭据) noexcept {
    凭据.reset();
    return 办理正式学习需求(服务, r, &凭据);
}

新正式学习结果 新_学习类::建立或取得正式学习需求(
    const 新学习读据服务& 服务, const 新学习出生请求& r) noexcept {
    return 办理正式学习需求(服务, r, nullptr);
}

新正式学习结果 新_学习类::办理正式学习需求(
    const 新学习读据服务& 服务, const 新学习出生请求& r,
    std::shared_ptr<新学习提交凭据>* 待提交) noexcept try {
    if (!r.来源序号 || !r.修订 || !r.步骤 || !r.交接号 || !r.记录.号) return {S::输入不合法};
    const auto& 子 = r.子项;
    if (子 && (!有效(子->父任务) || !有效(子->父需求) || !子->工作号)) return {S::输入不合法};
    std::optional<新学习方向定位> 方向;
    const auto W = 核出生认领(r, &方向);
    const auto 源记录 = 读取(r.记录);
    if (!源记录.记录) return {源记录.状态};
    const bool 方法 = 源记录.记录->所求.种类 == 新学习缺口::方法;
    const bool 教学=方法 && !源记录.记录->来源组.empty() && 源记录.记录->来源组.front().来源.教学.has_value();
    const bool 语境=源记录.记录->所求.种类==新学习缺口::本次词义;
    const bool 组合 = 源记录.记录->所求.种类 == 新学习缺口::复合关系;
    // 同源写入可能在取材中就已改变 Q 的子边、W 或目标的入向引用。
    // 竞争后只按当前归属查原记录一次，不能拿旧材料重发或另建。
    for (int 次 = 0; 次 != 2; ++次) {
        稳定编码 类型键;
        std::vector<快照> 保护;
        const auto Q = 读取所属保护(服务.存在, 类型键, 保护);
        if (!次 && Q.状态 == S::前提已变化) continue;
        if (Q.状态 != S::已读取) return {Q.状态};
        const auto 键 = 取键(类型键, !待提交 && 次 == 0, 次 != 0);
        if (!有效(键.需求类型)) return {S::前提已变化};
        需求现场 现场{*this, Q, 键};
        现场.集.合入(保护);
        const auto 父 = 子 ? 子->父需求 : Q.队列;
        std::optional<新需求目标定义> 父目标;
        auto 份额=Q.基础权重;
        if (子) {
            const auto 上 = 现场.核直属身份(父);
            if (上.记录 != r.记录 || 上.词条 != W || !上.活动) return {S::前提已变化};
            父目标 = 上.目标;
            // 查同层保证只有一个合法参与子项，全部份额取自本次父 D。
            份额=上.权重;
        }
        std::vector<基础外部关系> 全部;
        if (const auto 同 = 现场.查同层(父, 子.has_value(), r.记录.号, 全部)) {
            auto 读 = 读取正式学习需求(服务, 同->需求);
            if (!次 && 读.状态 == S::前提已变化) continue;
            if (!读.信息) return 读;
            if (!读.信息->活动 || 读.信息->记录 != r.记录 || 读.信息->目标信息() != W
                || 读.信息->方向 != 方向 || 读.信息->目标 != r.目标 || (子 && (!读.信息->子项
                    || 读.信息->子项->父任务 != 子->父任务 || 读.信息->子项->父需求 != 父)))
                return {S::前提已变化};
            核出生认领(r);
            读.状态 = S::已复用;
            return 读;
        }
        if (次) return {S::前提已变化};
        新正式学习需求 d{Q.自我, {}, 语境 ? 源记录.记录->所求.适用范围 : 方法 || 组合 ? 稳定编码{} : W, r.记录, r.目标, 子, true, 份额,
            方向, 方法 && !教学 ? W : 稳定编码{}, 组合 ? W : 稳定编码{}, 教学 ? W : 稳定编码{}, 语境 ? W : 稳定编码{}};
        try {
            // 复用路径的独读已核父目标。仅新建时须把父目标并入写前保护。
            if (父目标) 核目标(现场.集, 服务, *父目标, false);
            核目标(现场.集, 服务, r.目标, 子.has_value(), 方向.has_value(), 方法, 组合, 语境);
            if (方法) 核方法来源(现场.集, 服务, *源记录.记录);
            else if (语境) {
                现场.集.读(W);
                (void)查词(现场.集,服务,d.词条);
                核事实(源记录.记录->所求.特征类型==d.目标.目标特征类型概念节点);
            } else if (组合) 现场.集.读(W);
            else {
                const auto 语种 = 查词(现场.集, 服务, W);
                if (方向) 核原方向(现场.集, 服务, d, 语种, true);
                else 核缺口(现场.集, 服务, d);
            }
            if (子) 现场.集.合入(r.材料核收->原工作->条件->保护);
        } catch (S s) {
            if (s == S::前提已变化) continue;
            throw;
        }
        基础节点组追加请求 写;
        const auto 角色 = 子 ? 子目标 : 直属;
        写.预期联合节点组 = 现场.集.交出();
        for (const auto& n : 写.预期联合节点组) 写.只读预期.节点组.push_back(n.结构.节点);
        写.只读预期.节点组.push_back({现场.k.需求类型});
        for (const auto key : 现场.k.键) 写.只读预期.节点组.push_back({key});
        写.只读预期.外部关系集合组.push_back({父, true, 基础外部关系类型::父子, 角色, {}, std::move(全部)});
        写.新节点组.push_back(编码(现场.k, d));
        写.追加外部关系组.push_back({父, 基础组内节点引用{0}, 基础外部关系类型::父子, 角色});
        auto 凭据 = std::make_shared<新学习提交凭据>();
        凭据->所有者 = this;
        凭据->请求 = r;
        凭据->写 = std::move(写);
        if (待提交) {
            *待提交 = std::move(凭据);
            return {S::已读取}; // 仅已取得保护，没有 D
        }
        稳定编码 D;
        const auto 建 = 提交正式学习需求(凭据, D);
        if (建 == S::前提已变化) continue;
        if (建 != S::已建立) return {建};
        auto 读 = 读取正式学习需求(服务, D);
        if (!读.信息 || 读.信息->记录 != r.记录 || 读.信息->目标信息() != W || 读.信息->目标 != r.目标
            || 读.信息->方向 != 方向 || 读.信息->子项 != 子 || !读.信息->活动) return {S::结果待核};
        读.状态 = S::已建立;
        return 读;
    }
    return {S::前提已变化};
} catch (S s) { return {s}; }
catch (const std::bad_alloc&) { return {S::资源失败}; }
catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"建立或取得正式学习需求", L"学习需求发表异常。"); }

统一关系登记结果 新_学习类::采用复合关系(const 新学习激活读据& 据,const 统一关系定义& 定义,
    const 关系概念类& 关系,const std::vector<基础联合节点快照>& 保护,std::stop_token 停止) {
    using R=统一关系状态;
    if (!据.需求.活动 || 据.需求.结构概念!=据.所求.对象 || 据.所求.种类!=新学习缺口::复合关系
        || 据.判断!=新学习激活判断::首次目标未满足 || 据.已承接来源.empty() || 据.保护.empty()
        || 保护.empty()) return {R::写入拒绝};
    std::lock_guard 门(写门_);
    std::lock_guard 锁(记录_.记录锁_);
    const auto it=记录_.记录组_.find(据.需求.记录.号);
    if (记录_.停止_ || 停止.stop_requested() || 记录_.绑定_.实例号!=据.实例号
        || it==记录_.记录组_.end() || it->second.标识!=据.需求.记录
        || it->second.修订!=据.记录修订 || it->second.所求!=据.所求) return {R::前提已变化};
    auto& 记=it->second;
    std::size_t 已核=0;
    for (const auto& 项:记.来源组) {
        if (项.任务!=据.任务 || 项.需求!=据.需求.需求) return {R::写入拒绝};
        if (项.进度==新学习进度::已解决) continue;
        if (项.进度!=新学习进度::已承接 || 已核>=据.已承接来源.size()
            || 项.来源!=据.已承接来源[已核++].来源) return {R::前提已变化};
    }
    if (已核!=据.已承接来源.size() || 记录_.修订_==(std::numeric_limits<std::uint64_t>::max)())
        return {R::写入拒绝};
    const auto r=关系.登记学习组合(定义,保护);
    if (!r.身份 || (r.状态!=R::已建立 && r.状态!=R::已复用)) return r;
    const auto 读=关系.读取关系定义(*r.身份);
    if (读.状态!=R::已读取) return {读.状态};
    if (std::ranges::none_of(读.闭包,[&](const auto& x){return x.身份==*r.身份;})) return {R::结构不一致};
    // 来源在承接时已移出待推进集合。锁内一次回填本组解决依据，独读失败时仍可沿原记录复核。
    for (const auto& 项:记.来源组)
        if ((项.进度==新学习进度::已解决 && 项.解决依据!=*r.身份)
            || std::ranges::find(项.反证组,*r.身份)!=项.反证组.end()
            || std::ranges::find(项.历次解决依据,*r.身份)!=项.历次解决依据.end()) return {R::定义冲突};
    for (auto& 项:记.来源组) {
        项.解决依据=*r.身份;
        项.进度=新学习进度::已解决;
    }
    记.修订=++记录_.修订_;
    return r;
}

} // namespace 海中鱼巣
