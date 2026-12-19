#include "自检.学习查找.h"
#include "自检.学习词典.h"
#include "../线程/任务管理.学习查找.h"
#include <cstdlib>
#include <string_view>
#include "新_世界树类.h"
#include "词条归类.本能运行服务.h"
#include "../线程/新_自我线程类.h"
#include "../线程/新_任务管理线程类.h"
#include "../领域/新_本能函数管理类.h"
#include "../领域/新_本能函数集.h"
#include "../领域/概念_名称关系类.h"
#include "../领域/新_方法类.h"
#include <algorithm>
#include <cstdio>
#include <thread>
#include <mutex>

namespace 海中鱼巣 {
namespace {
using S=新学习治理状态;
using B=新任务管理操作状态;
using T态=新任务状态;
using M态=新方法操作状态;
using 本能=新_本能函数管理类;
struct 方法通知桥 {
    std::mutex 锁;
    新_任务管理线程类* 接收=nullptr;
    稳定编码 Vm{};
    unsigned 已交=0;
    void 送(稳定编码 v) {
        std::lock_guard l(锁);
        if (接收 && 接收->提交方法状态就绪通知(v)==新任务结果状态接收状态::已接收待异步检测 && v==Vm) ++已交;
    }
};

struct 登记租用 {
    std::shared_ptr<词条归类本能运行服务> 运行;
    bool 已绑=false;
    bool 释放() {
        if (已绑 && 本能::关闭词条归类登记端口(*运行)!=新本能函数端口装配状态::已关闭) return false;
        已绑=false;
        if (运行 && !运行->关闭()) return false;
        运行.reset();
        return true;
    }
    ~登记租用(){if (!释放()) std::terminate();}
};
}

static bool 准备归类登记(const 新世界事实服务引用& w,新_任务类& 任务,新_需求类& 需求,
    新_方法类& 方法,稳定编码 C,稳定编码 FT,稳定编码 空值词,登记租用& 端,
    bool& 空值,bool& 未装配,稳定编码& 材料FT,稳定编码& 空特征,
    std::optional<稳定编码>& 登记,稳定编码& 词条范围,const 学习词典隔离场* 现场) {
    方法.装配词条读取(w.词服务);
    方法.初始化治理场景组织();
    if (!方法.装配治理执行主体读取([d=&需求]()->std::optional<稳定编码>{
        const auto root=d->查询根需求(新需求根角色::服务);
        if (!root) return {};
        const auto r=d->获取需求(*root);
        if (!r || r->父需求节点 || r->根角色!=新需求根角色::服务) return {};
        return r->目标存在节点;
    })) return false;
    const auto 根=w.存在概念服务.建立或取得存在根概念({{},{C}});
    const auto 类=w.特征概念服务.建立或取得特征类别根概念();
    if (!根.概念节点 || !类.概念节点) return false;
    const auto 全域=w.存在概念服务.建立或取得正式概念身份范围();
    const auto 范围=w.存在概念服务.建立或取得词条身份范围概念();
    const std::array<const 正式概念身份读取接口*,4> 提供者{
        &w.特征概念服务,&w.二次特征概念服务,&w.存在概念服务,&w.动态概念服务};
    const auto 归类=w.存在概念服务.建立或取得词典归类信息概念(w.特征值服务,提供者);
    const auto 槽=w.特征概念服务.读取当前先天特征类型槽(先天特征类型槽::概念名称挂接);
    std::printf("S7C ranges=%u/%u/%u\n",unsigned(全域.状态),unsigned(范围.状态),unsigned(归类.状态));
    if (!全域.信息 || !范围.信息 || !归类.信息 || 槽.类型根!=FT) return false;
    wchar_t 选项[32]{};
    std::size_t 长度=0;
    if (_wgetenv_s(&长度,选项,32,L"HY_EGO_S7D_FIXTURE")) return false;
    const std::wstring_view 模式(选项);
    空值=模式==L"empty";未装配=模式==L"unbound";
    if (现场 ? 模式!=L"offline" : (!模式.empty() && !空值 && !未装配)) return false;

    if (!未装配) {
        const auto 身份=w.存在概念服务.建立或取得词典材料身份范围概念();
        if (!身份.信息) return false;
        特征概念定义 定义;
        定义.材料类型=特征概念材料物理类型::信息节点引用;
        定义.值域=特征概念信息引用值域{信息引用语义::信息对象,身份.信息->节点};
        定义.比较规则=特征概念比较规则::信息引用身份精确;
        定义.聚合规则=特征概念聚合规则::不自动聚合;
        const auto 材料=w.特征概念服务.建立或取得先天特征类型槽(
            {先天特征类型槽::词典材料,定义},w.特征值服务,提供者);
        if (!材料.类型根) return false;
        材料FT=*材料.类型根;
        w.词服务.装配词典材料特征类型(材料FT);
        if (空值) {
            const auto f=w.词服务.建立或取得词条特征(空值词,材料FT);
            if (f.状态!=新词条特征取得状态::已建立 || !f.特征) return false;
            空特征=f.特征->特征节点;
        }
    } else if (w.特征概念服务.读取先天特征类型槽(先天特征类型槽::词典材料).状态
        !=特征概念规则状态::值不存在) return false;
    std::printf("S7D fixture=%s FT=%llu F=%llu\n",未装配 ? "unbound" : 空值 ? "empty" : "absent",材料FT.值,空特征.值);
    // 仅 offline 夹具报告首个拒绝。没有状态码的读口只报告未通过的条件。
    const auto 拒绝=[现场](const char* 项,std::optional<unsigned> 状态={}) {
        if (现场) {
            if (状态) std::printf("S7F fail stage=registration.%s status=%u\n",项,*状态);
            else std::printf("S7F fail stage=registration.%s\n",项);
        }
        return false;
    };
    const auto init=本能::初始化();
    if (init!=新本能函数登记状态::已登记 && init!=新本能函数登记状态::精确重复)
        return 拒绝("init",unsigned(init));

    端.运行=std::make_shared<词条归类本能运行服务>(
        新词条归类执行依赖{方法,任务,w.名称关系服务,w.场景服务,w.动态服务},
        新词条归类登记配置{范围.信息->节点,*根.概念节点,全域.信息->节点,FT,*归类.信息});
    const auto 装配=本能::装配词条归类登记端口(端.运行);
    if (装配!=新本能函数端口装配状态::已装配) return 拒绝("port",unsigned(装配));
    端.已绑=true;
    const std::string 名(新本能函数登记名_按归类材料挂接词条);
    const auto 前=方法.查询本能登记(名);
    if (前.方法节点) return 拒绝("already-present",unsigned(前.状态));
    const auto 场=方法.建立本能登记参数场景({});
    if (!场.参数场景) return 拒绝("scene",unsigned(场.状态));
    const auto 执行=本能::执行(新本能函数登记名_按归类材料挂接词条,*场.参数场景).结果.状态;
    if (执行!=新本能函数执行状态::已按合同返回) return 拒绝("execute",unsigned(执行));
    const auto 后=方法.查询本能登记(名);
    const auto M=后.方法节点;
    if (!M) return 拒绝("lookup",unsigned(后.状态));
    const auto m=方法.获取方法(*M);
    if (!m) return 拒绝("read");
    if (m->启用状态!=新方法启用状态::启用) return 拒绝("enabled",unsigned(m->启用状态));
    if (!有效(m->方法虚拟存在节点)) return 拒绝("virtual-id");
    登记=M;
    词条范围=范围.信息->节点;
    if (现场) return 核学习词典交付(*现场,*根.概念节点,词条范围,材料FT,*M);
    return true;
}

bool 核学习词典登记(const 学习词典隔离场& 场) {
    登记租用 端;
    bool 空值=false,未装配=false;
    稳定编码 材料FT{},空特征{},范围{};
    std::optional<稳定编码> M;
    return 准备归类登记(场.w,场.任务,场.需求,场.方法,场.人类,场.名称,{},端,
        空值,未装配,材料FT,空特征,M,范围,&场) && 端.释放();
}

bool 核独立学习查找(新_学习类& 学习, const 新世界事实服务引用& w, 新_任务类& 任务,
    新_自我线程类& 自我, 新_任务管理线程类& 管理, 新_需求类& 需求, 新_方法类& 方法,
    稳定编码 C, 新学习提交 原, const 新学习来源& 另, const 新学习提交& 乙) {
    using namespace std::chrono;
    const auto 截止=steady_clock::now()+seconds(40);
    constexpr 新任务管理运行配置 运行配置{16,10,500,true,true};
    const auto 等=[&](auto 判) {
        while (steady_clock::now()<截止) {
            if (判()) return true;
            std::this_thread::sleep_for(milliseconds(10));
        }
        return false;
    };
    const auto FT=乙.所求.特征类型;
    登记租用 端;
    bool 空值=false,未装配=false;
    稳定编码 材料FT{},空特征{},范围{};
    std::optional<稳定编码> M;
    if (!准备归类登记(w,任务,需求,方法,C,FT,乙.所求.对象,端,空值,未装配,材料FT,空特征,M,范围,nullptr)) return false;
    const auto m=方法.获取方法(*M);
    if (!m) return false;
    const auto 改=方法.修改启用状态(*M,新方法启用状态::停用);
    const auto 停=方法.获取方法(*M);
    新方法候选查询 q;
    q.涉及特征类型概念组={FT};
    const auto 空=方法.查询候选方法(q);
    std::printf("S7C FT=%llu M=%llu Vm=%llu disable=%u query=%u count=%zu\n",
        FT.值,M->值,m->方法虚拟存在节点.值,unsigned(改),unsigned(空.状态),空.方法节点组.size());
    if (改!=M态::已修改 || !停 || 停->启用状态!=新方法启用状态::停用
        || 空.状态!=M态::已找到 || !空.方法节点组.empty()) return false;
    auto 桥=std::make_shared<方法通知桥>();
    桥->接收=&管理;
    桥->Vm=m->方法虚拟存在节点;
    if (!方法.装配方法状态就绪通知([weak=std::weak_ptr{桥}](稳定编码 v){
        if (const auto p=weak.lock()) p->送(v);
    })) return false;
    const auto 首=学习.登记或补充(原);
    if (首.状态!=S::已建立 || !自我.绑定任务管理(管理).成功()
        || !自我.配置消息处理({16,10}).成功() || !自我.绑定独立学习交接(学习,true)
        || 管理.启动(运行配置,5000).状态!=B::已完成) return false;
    const auto 启=自我.启动(5000);
    const auto 承接=[&](新学习记录标识 id,std::size_t n){
        return 等([&]{
            const auto r=学习.读取(id);
            return r.记录 && r.记录->来源组.size()==n && std::ranges::all_of(r.记录->来源组,
                [](const auto& p){return p.进度==新学习进度::已承接;});
        });
    };
    const bool 完成=启.成功() && [&]{
        if (!承接(首.记录,1)) return false;
        原.来源=另;
        const auto 二=学习.登记或补充(原);
        if (二.记录!=首.记录 || 二.状态!=S::已补充 || !承接(首.记录,2)) return false;
        const auto 末=学习.登记或补充(乙);
        if (末.状态!=S::已建立 || !承接(末.记录,1)
            || !等([&]{return 管理.读取快照().待复核学习任务数==2;})) return false;
        const auto 甲记=学习.读取(首.记录),乙记=学习.读取(末.记录);
        if (!甲记.记录 || !乙记.记录) return false;
        const auto& a=甲记.记录->来源组.front();
        const auto& b=乙记.记录->来源组.front();
        const auto T=b.任务,D=b.需求;
        const auto vt=任务.获取任务虚拟存在(T);
        if (a.任务==T || a.需求==D || a.任务!=甲记.记录->来源组.back().任务 || !vt
            || !w.名称关系服务.建立或取得名称关系(C,原.所求.对象).名称关系节点) return false;
        const auto 甲=任务.读取学习激活资格(a.需求,a.任务,{});
        const auto 缺=任务.读取学习激活资格(D,T,{});
        std::printf("S7C A=%llu B D=%llu T=%llu Vt=%llu\n",a.任务.值,D.值,T.值,vt->节点.值);
        if (!甲.信息 || 甲.信息->判断!=新学习激活判断::目标已满足
            || !缺.信息 || 缺.信息->判断!=新学习激活判断::首次目标未满足
            || 管理.开放直属学习激活().状态!=B::已完成) return false;
        const auto 核状态=[&](T态 s){
            const auto t=任务.获取任务(T);
            const auto v=任务.获取任务虚拟存在(T);
            const auto d=任务.读取学习任务(D);
            return t && v && v->节点==vt->节点 && t->任务虚拟存在节点==v->节点
                && t->需求节点==D && d.任务节点==T && d.任务虚拟存在节点==v->节点
                && t->当前状态==s && v->当前状态==s && !t->最近执行实例节点 && !t->完成结算节点;
        };
        if (!等([&]{
            const auto r=管理.读取最近自我筹办裁决(T);
            const auto s=自我.读取快照();
            return s.停止已请求 || s.线程已完成 || (r && r->状态==新自我筹办裁决状态::当前无可用方法 && !r->服务反馈);
        })) return false;
        const auto 回=管理.读取最近筹办结果(T);
        const auto 核=管理.读取最近自我筹办裁决(T);
        const auto 旧=任务.获取当前候选方法材料(T);
        std::printf("S7C feedback result=%d decision=%d pending=%llu selfStop=%d\n",bool(回),bool(核),
            管理.读取快照().待反馈任务数,自我.读取快照().停止已请求);
        if (!回 || !核 || 核->状态!=新自我筹办裁决状态::当前无可用方法 || 核->服务反馈 || 回->原工作!=核->定位.原工作 || !回->原工作.学习查找
            || 回->原工作.任务节点!=T || !回->独立消费 || !旧 || 旧!=回->独立消费->读回.材料
            || !旧->查询完整 || !旧->候选方法节点组.empty() || !核状态(T态::等待条件)) return false;
        const auto 头组=[&]{
            auto v=方法.查询缺失方法列表();
            std::erase_if(v,[&](const auto& x){return x.定义.来源任务节点!=T || x.定义.来源需求节点!=D;});
            return v;
        };
        const auto 头=头组();
        if (头.size()!=1 || 方法.读取缺失方法(头.front().方法头节点)!=头.front()
            || 头.front().定义.方法头.作用存在概念组!=std::vector{范围}) return false;
        const auto& 定义=头.front().定义;
        const auto& 目标=缺.信息->需求.目标;
        if (定义.方法头.涉及特征类型概念组!=std::vector{FT} || 定义.目标变化方向概念节点
            || 定义.目标值域概念节点!=目标.目标值域概念节点 || 定义.目标比较关系概念节点!=目标.目标比较关系概念节点)
            return false;
        const auto 再登=方法.登记缺失方法(定义);
        if (再登.状态!=M态::已找到 || 再登.信息!=头.front() || 头组()!=头) return false;
        const auto 服务根=需求.查询根需求(新需求根角色::服务);
        if (!服务根) return false;
        const auto 服务=需求.获取需求(*服务根);
        if (!服务 || 服务->目标.目标特征类型概念节点==FT) return false;
        const auto 拒绝=[&](const char* 名称,auto 改动) {
            auto 错=定义;
            改动(错);
            const auto r=方法.登记缺失方法(错);
            std::printf("S7C reject %s status=%u head=%d\n",名称,unsigned(r.状态),bool(r.信息));
            return r.状态==M态::方法头不合法 && !r.信息 && 头组()==头;
        };
        std::printf("S7C reuse D=%llu T=%llu gap=%llu status=%u\n",D.值,T.值,再登.信息->方法头节点.值,unsigned(再登.状态));
        if (!拒绝("mixed",[&](auto& x){x.方法头.作用存在概念组.push_back(C);})
            || !拒绝("wrongFT",[&](auto& x){x.方法头.涉及特征类型概念组={服务->目标.目标特征类型概念节点};})
            || !拒绝("wrongDomain",[&](auto& x){x.目标值域概念节点=服务->目标.目标值域概念节点;})
            || !拒绝("wrongResult",[&](auto& x){x.方法头.可能结果概念组={C};})) return false;
        const auto before=回->原工作.工作编号;
        std::printf("S7C waiting W1=%llu empty=%llu gap=%llu\n",before,旧->节点.值,头.front().方法头节点.值);
        // 在途仅是瞬态，轮询可能漏过整次扫描。留出两个完整周期再错开半周期供料。
        // 时间只安排启用时点，周期复核及通知命中须另核本轮同 T、原 W1 的实际 W0 回执。
        const auto 周期=milliseconds(运行配置.调度复核间隔毫秒);
        std::this_thread::sleep_for(周期*2+周期/2);
        if (!等([&]{return !管理.读取快照().调度扫描在途;})) return false;
        const auto 复=管理.读取最近筹办结果(T);
        if (!复 || 复->原工作!=回->原工作 || !核状态(T态::等待条件)) return false;
        const auto 恢复=方法.修改启用状态(*M,新方法启用状态::启用);
        const auto 读=方法.获取方法(*M);
        if (恢复!=M态::已修改 || !读 || 读->启用状态!=新方法启用状态::启用) return false;
        if (!等([&]{
            const auto r=管理.读取最近筹办结果(T);
            return r && r->原工作.工作编号!=before && r->原工作.种类==新任务工作种类::检查条件;
        })) return false;
        const auto 后=管理.读取最近筹办结果(T);
        const auto 新=任务.获取当前候选方法材料(T);
        const auto 已=任务.获取任务(a.任务);
        const auto 全=任务.读取任务调度材料();
        if (!后 || !后->独立消费 || !新 || !已 || 全.状态!=新任务调度读取状态::已读取) return false;
        if (!后->工作结果 || !后->工作结果->学习查找 || !后->原工作.学习查找
            || 后->工作结果->原请求!=后->原工作 || 后->工作结果->本能执行
            || 后->工作结果->条件子需求提议 || 后->独立子需求提议) return false;
        const auto& r=*后->工作结果;
        const auto& 读据=*r.学习查找;
        const auto& p=*后->原工作.学习查找;
        const auto w2=后->原工作.工作编号;
        std::printf("S7D W1=%llu W2=%llu material=%llu count=%zu read=%u judge=%u check=%d result=%u Astate=%d ordinary=%zu\n",
            p.原查找号,w2,新->节点.值,新->候选方法节点组.size(),unsigned(读据.状态),unsigned(读据.判断),
            读据.条件 ? int(读据.条件->判断) : -1,unsigned(后->状态),int(已->当前状态),全.项组.size());
        if (p.用途!=新学习查找用途::检查条件 || !p.原查找号 || p.原查找号==before || p.原查找号==w2
            || p.当前材料!=新->节点 || 读据.工作号!=w2 || 读据.定位!=p || 读据.当前!=新
            || 读据.召回.发布已尝试 || !读据.依据 || !读据.依据->资格.信息
            || 读据.依据->资格.信息->虚拟存在!=vt->节点 || 读据.依据->资格.信息->需求.需求!=D) return false;
        if (未装配) {
            if (读据.状态!=新学习激活读取状态::依赖未就绪 || 读据.条件
                || 后->状态!=新任务筹办处理状态::工作未完成 || r.状态!=新任务工作处理状态::需核查) return false;
        } else {
            if (读据.状态!=新学习激活读取状态::已读取 || 读据.判断!=新学习查找判断::条件已核
                || 后->状态!=新任务筹办处理状态::条件筹办已完成 || !读据.条件
                || r.状态!=新任务工作处理状态::已完成条件筹办) return false;
            const auto& c=*读据.条件;
            std::printf("S7D W=%llu nameF=%llu M=%llu branch=%llu FT=%llu F=%llu pairs=%zu guard=%zu\n",
                c.词条.值,c.名称特征.值,c.方法.值,c.分支.值,c.材料类型.值,c.材料特征.value_or(稳定编码{}).值,c.配对.size(),c.保护.size());
            if (c.判断!=(空值 ? 新学习条件判断::参数当前值未取得 : 新学习条件判断::参数特征未形成)
                || c.词条!=乙.所求.对象 || c.名称特征!=缺.信息->名称特征 || c.方法!=*M
                || 读->执行分支组.size()!=1 || c.分支!=读->执行分支组.front().节点 || c.保护.empty()
                || c.材料类型!=材料FT || c.当前引用 || c.材料特征.has_value()!=空值
                || (空值 && c.材料特征!=空特征) || c.配对.size()!=读->条件结果组.size()) return false;
            const auto f=w.词服务.按类型读取词条特征(乙.所求.对象,材料FT);
            if (空值 ? (!f.特征 || f.特征->特征节点!=空特征)
                : (f.特征 || f.状态!=新词条查询状态::特征未建立)) return false;
        }
        const 新学习读据服务 服务口{w.存在服务,w.词服务,w.名称关系服务,w.特征服务,w.特征概念服务,w.二次特征概念服务,任务};
        const auto 查子=[&]{return 学习.按记录读取学习子项(服务口,末.记录,D,T);};
        if (未装配) {
            const auto 子=查子();
            std::printf("S7E unbound read=%u ticket=%d pending=%llu\n",unsigned(子.状态),
                bool(后->学习材料核收),管理.读取快照().待反馈任务数);
            if (子.状态!=S::未找到 || 子.信息 || 后->学习材料核收 || 管理.读取最近自我筹办裁决(T)
                || 管理.读取快照().待反馈任务数) return false;
        } else {
            if (!后->学习材料核收 || 后->学习材料核收->原工作!=r.学习查找) return false;
            const bool 送达=等([&]{
                return 管理.读取最近自我筹办裁决(T).has_value() || 自我.读取快照().停止已请求;
            });
            const auto 决=管理.读取最近自我筹办裁决(T);
            const auto 子=查子();
            std::printf("S7E received=%d decision=%d childRead=%u pending=%llu stop=%d\n",
                送达,决 ? int(决->状态):-1,unsigned(子.状态),管理.读取快照().待反馈任务数,自我.读取快照().停止已请求);
            if (!决 || 决->定位.原工作!=后->原工作 || 决->状态!=新自我筹办裁决状态::等待材料
                || 子.状态!=S::已读取 || !子.信息 || !子.信息->子项 || 子.保护.empty()
                || 管理.读取快照().待反馈任务数) return false;
            const auto& d=*子.信息;
            const auto& 来=*d.子项;
            const auto& c=*读据.条件;
            const auto 独=学习.读取正式学习需求(服务口,d.需求);
            const auto 子任务=任务.读取学习任务(d.需求);
            std::printf("S7E parent=%llu/%llu/%llu child=%llu work=%llu F=%llu protections=%zu Tread=%u\n",
                D.值,T.值,vt->节点.值,d.需求.值,来.工作号,来.空特征.value_or(稳定编码{}).值,子.保护.size(),unsigned(子任务.状态));
            if (d.需求==D || !d.活动 || d.记录!=末.记录 || d.词条!=乙.所求.对象
                || 来.父需求!=D || 来.父任务!=T || 来.工作号!=w2 || 来.空特征!=c.材料特征
                || 来.种类!=(空值 ? 新词典学习缺口种类::参数当前值未取得:新词典学习缺口种类::参数特征未形成)
                || d.目标.目标特征类型概念节点!=材料FT || d.目标.取值位置!=特征取值位置::当前值
                || !独.信息 || 独.信息->子项!=d.子项 || 独.信息->目标!=d.目标
                || 子任务.状态!=新任务操作状态::任务不存在) return false;
            const auto& 源=p.来源;
            新学习出生请求 同源{源.记录,源.来源序号,源.修订,源.步骤,源.交接号,d.目标,d.子项,后->学习材料核收};
            std::shared_ptr<新学习提交凭据> 凭;
            const auto 同=学习.准备正式学习需求(服务口,同源,凭);
            if (凭 || 同.状态!=S::已复用 || !同.信息 || 同.信息->需求!=d.需求 || 同.信息->子项!=d.子项) return false;
            同源.子项->工作号=p.原查找号;
            if (学习.准备正式学习需求(服务口,同源,凭).状态!=S::输入不合法 || 凭) return false;
            同源.子项=d.子项;
            同源.材料核收.reset();
            if (学习.准备正式学习需求(服务口,同源,凭).状态!=S::输入不合法 || 凭) return false;
            if (管理.读取最近自我筹办裁决(T)!=决) return false;
            const auto 再=查子();
            const auto 特征=w.词服务.按类型读取词条特征(乙.所求.对象,材料FT);
            if (!再.信息 || 再.信息->需求!=d.需求 || 再.信息->子项!=d.子项
                || (空值 ? (!特征.特征 || 特征.特征->特征节点!=空特征)
                    : 特征.状态!=新词条查询状态::特征未建立)) return false;
            std::printf("S7E same child, stable decision, wrong W and missing receipt rejected, no child task\n");
            // 不伪造工作或在写入途中插桩。用本次真实候选的启用特征检验旧保护失效。
            if (空值) {
                const auto it=std::ranges::find_if(c.保护,[&](const auto& n){
                    return n.结构.节点.编码==读->启用特征节点;
                });
                if (it==c.保护.end()) return false;
                const std::vector<基础联合节点快照> 旧启用{*it};
                const auto 前=全局基础数据集.核验联合节点预期(旧启用);
                const auto 停用=方法.修改启用状态(*M,新方法启用状态::停用);
                const auto 后核=全局基础数据集.核验联合节点预期(旧启用);
                const auto 仍有=查子();
                std::printf("S7E candidate guard before=%u disable=%u after=%u\n",
                    unsigned(前),unsigned(停用),unsigned(后核));
                if (前!=基础节点组追加状态::已完成 || 停用!=M态::已修改
                    || 后核!=基础节点组追加状态::预期不符 || !仍有.信息 || 仍有.信息->需求!=d.需求) return false;
            }
        }
        // 用原回执在独立的匹配器核对退回，绝不向真实管理线程重复投递。
        新学习查找管理 核号;
        if (核号.匹配(r)) return false;
        auto& 项=核号.项[T.值];
        项.定位=p;项.当前=新学习查找管理::阶段::查找中;项.工作号=p.原查找号;
        if (核号.匹配(r)) return false;
        项.工作号=w2;项.当前=新学习查找管理::阶段::待核;
        if (核号.匹配(r)) return false;
        std::printf("S7D matcher rejected released/wrong-number/late\n");
        return 后->原工作.任务节点==T && 后->原工作.学习查找 && 后->原工作.学习查找->来源==回->原工作.学习查找->来源
            && 后->原工作.工作编号!=before && 后->独立消费->读回.材料==新 && 新->节点!=旧->节点
            && 新->查询完整 && 新->需求目标==旧->需求目标 && 新->需求目标.取值位置==特征取值位置::历史不同值
            && std::ranges::find(新->候选方法节点组,*M)!=新->候选方法节点组.end()
            && 核状态(T态::待检查条件) && 头组()==头 && !管理.读取最近筹办结果(a.任务)
            && 已->当前状态==T态::未执行但目标已满足 && !已->最近执行实例节点
            && std::ranges::none_of(全.项组,[&](const auto& x){return x.定位.任务节点==T || x.定位.任务节点==a.任务;});
    }();
    { std::lock_guard l(桥->锁); 桥->接收=nullptr; }
    学习.停止接单();
    (void)学习.绑定学习提醒({});
    (void)自我.请求停止();
    (void)管理.请求停止();
    const auto 自停=自我.等待停止(5000);
    const auto 管停=管理.等待停止(5000);
    const auto 终=管理.读取快照();
    const bool 收齐=自停.成功() && 自停.生命周期==新自我线程生命周期::已停止
        && 管停.状态==B::已完成 && 管停.生命周期==新任务管理生命周期::已停止
        && 自我.核收停止前学习交接(管理) && !终.活动工作数 && !终.调度扫描在途;
    const bool 关闭=端.释放();
    std::printf("S7C completed=%d VmSubmitted=%u drained=%d portClosed=%d\n",完成,桥->已交,收齐,关闭);
    return 完成 && 关闭 && 收齐 && 桥->已交;
}
} // namespace 海中鱼巣
