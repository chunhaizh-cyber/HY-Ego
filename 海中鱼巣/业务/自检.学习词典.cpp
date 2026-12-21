#include "自检.学习词典.h"
#include "新_世界树类.h"
#include "新_外设世界树类.h"
#include "词典.本能运行服务.h"
#include "信息参数.读取服务.h"
#include "动作概念.方法投影服务.h"
#include "模拟学习.服务.h"
#include "模拟任务需求来源.服务.h"
#include "服务要求.结构化.h"
#include "../领域/新_自然语言世界树类.h"
#include "../领域/任务.学习词典.h"
#include "../领域/任务.学习查找.h"
#include "../领域/新_本能函数管理类.h"
#include "../领域/新_本能函数集.h"
#include "../领域/概念_名称关系类.h"
#include "../领域/新_方法类.h"
#include "../适配/词典.离线数据源.h"
#include "../线程/新_自我线程类.h"
#include "../线程/新_任务管理线程类.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <limits>
#include <set>
#include <thread>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

namespace 海中鱼巣 {
namespace {
namespace fs=std::filesystem;
using 场=学习词典隔离场;
using S=新学习治理状态;
using B=新任务管理操作状态;
using 本能=新_本能函数管理类;
constexpr auto 批次="32a232f557d644be5336699a83c9c80de5af972676feb8b56e315cb3142da27d";


bool 独立目录(const fs::path& 路径) {
    const auto a=GetFileAttributesW(路径.c_str());
    return a!=INVALID_FILE_ATTRIBUTES && (a&FILE_ATTRIBUTE_DIRECTORY) && !(a&FILE_ATTRIBUTE_REPARSE_POINT);
}

// 仅作为本次夹具的失败回执。保留所有者的状态，不输出词面、正文或路径。
bool 未通过(const char* 项,std::optional<unsigned> 状态={}) noexcept {
    if (状态) std::printf("S7F fail stage=%s status=%u\n",项,*状态);
    else std::printf("S7F fail stage=%s\n",项);
    return false;
}

// 验收方先按 trial61 逐文件核 SHA。此处只接受新场次工作目录同级的十文件副本。
// 正式指定批次入口复核清单摘要与包内八文件；不跟随当前批次指针。
bool 核目录(const fs::path& 工作) try {
    const fs::path 基地=LR"(D:\TEMP\海中鱼巣\METHOD-TEXT-01)";
    if (工作.filename()!=L"run" || 工作.parent_path().parent_path()!=基地
        || !工作.parent_path().filename().wstring().starts_with(L"S7F-")) return 未通过("directory.cwd");
    auto p=工作.root_path();
    for (const auto& n:工作.relative_path()) {
        p/=n;
        if (!独立目录(p)) return 未通过("directory.ancestor");
    }
    const auto 根=工作.parent_path()/L"offline";
    const auto 包=根/L"批次"/批次;
    if (!独立目录(根) || !独立目录(根/L"批次") || !独立目录(包)) return 未通过("directory.batch");
    std::set<fs::path> 清单{根/L"当前批次.txt"};
    for (auto n:{L"词典.简体.tsv",L"繁简表.tsv",L"词头表.tsv",L"词性表.tsv",L"来源清单.json",
            L"LICENSE.md",L"ATTRIBUTION.md",L"OpenCC-LICENSE.txt",L"批次清单.tsv"}) 清单.insert(包/n);
    std::uintmax_t 总量=0;
    for (const auto& e:fs::recursive_directory_iterator(根)) {
        const auto& f=e.path();
        if (f==根/L"批次" || f==包) {if (!独立目录(f)) return 未通过("directory.link");continue;}
        if (!清单.erase(f)) return 未通过("directory.unexpected");
        if ((GetFileAttributesW(f.c_str())&FILE_ATTRIBUTE_REPARSE_POINT)
            || !e.is_regular_file() || fs::hard_link_count(f)!=1) return 未通过("directory.file");
        总量+=e.file_size();
    }
    if (!清单.empty()) return 未通过("directory.missing");
    if (总量!=322819920) return 未通过("directory.total");
    if (fs::file_size(根/L"当前批次.txt")!=65) return 未通过("directory.pointer-size");
    std::ifstream in(根/L"当前批次.txt",std::ios::binary);
    std::string 行;
    if (!std::getline(in,行)) return 未通过("directory.pointer-read");
    if (行!=批次 || in.peek()!=std::char_traits<char>::eof()) return 未通过("directory.pointer-value");
    return true;
} catch (const fs::filesystem_error& e) {
    未通过("directory.filesystem",unsigned(e.code().value()));
    throw;
}

struct 材料归属 final : 新词典材料场景读取接口 {
    const 新_自然语言世界树类& 树;
    explicit 材料归属(const 新_自然语言世界树类& v):树(v){}
    新词典材料场景读取结果 读取材料所属场景(稳定编码 n) const noexcept override {
        using R=新词典材料操作状态;
        const auto 根=树.获取根节点();
        if (!根) return {R::未装配,{}};
        if (根!=n) return {R::未找到,{}};
        return {R::已完成,新词典材料场景身份{n,新词典正式语言归属{n}}};
    }
};

struct 词头样本 {
    新词典查询键 键;
    稳定编码 头,W;
    新学习提交 提交;
};
std::optional<词头样本> 取得样本(const 场& f,const 词典打开结果& 源,稳定编码 FT,const char* 样词) {
    const auto& w=f.w;
    const auto 规范=源.数据源->繁简规范化(样词);
    const auto 拒绝=[](const char* 项,std::optional<unsigned> 状态={}) {
        未通过(项,状态);
        return std::nullopt;
    };
    if (!规范) return 拒绝("sample.normalize");
    if (!源.数据源->是规范化词头(*规范)) return 拒绝("sample.headword");
    const auto 读=源.数据源->精确查询({"zh",*规范});
    if (读.状态!=词典操作状态::已完成) return 拒绝("sample.query",unsigned(读.状态));
    if (读.包标识!=源.包标识) return 拒绝("sample.package",unsigned(读.状态));
    if (读.义项组.empty()) return 拒绝("sample.senses",unsigned(读.状态));
    std::set<std::string> 键;
    for (const auto& i:读.义项组) {
        if (i.词头语种!="zh" || i.词面!=*规范 || i.记录键.empty())
            return 拒绝("sample.sense-key",unsigned(读.状态));
        键.insert(i.记录键);
    }
    const auto 合同=严格UTF8字节精确规范化合同节点;
    const 新可信词头来源定义 内容{f.中文,合同,批次,源.包标识,"zh",*规范,{键.begin(),键.end()}};
    const auto h=w.语言服务.建立或取得可信词头来源(内容);
    if (h.状态!=新语言分界工程状态::已完成 || !h.信息) return 拒绝("source.publish",unsigned(h.状态));
    const auto 头=h.信息->节点;
    const auto 独=w.语言服务.读取可信词头来源(头);
    if (独.状态!=新语言分界工程状态::已完成 || !独.信息) return 拒绝("source.read",unsigned(独.状态));
    if (独.信息->定义!=内容 || 独.信息->节点!=头) return 拒绝("source.identity",unsigned(独.状态));
    const auto 词=w.词服务.建立或取得词条({f.中文,合同,样词,头});
    if (!词.词条节点) return 拒绝("word.create",unsigned(词.状态));
    const auto W=*词.词条节点;
    const auto 核=w.词服务.按规范化词面查询(f.中文,合同,样词);
    if (!核.信息) return 拒绝("word.read",unsigned(核.状态));
    if (核.信息->节点!=W || 核.信息->创建来源节点!=头) return 拒绝("word.origin",unsigned(核.状态));
    const auto 名=w.名称关系服务.读取词条名称候选保护(W);
    const auto 名F=w.词服务.按类型读取词条特征(W,f.名称);
    if (名.状态!=概念名称关系查询状态::未找到 || !名.候选组.empty())
        return 拒绝("word.names",unsigned(名.状态));
    if (!名F.特征) return 拒绝("word.name-feature",unsigned(名F.状态));
    const auto 材料=w.词服务.按类型读取词条特征(W,FT).状态;
    if (材料!=新词条查询状态::特征未建立) return 拒绝("word.material-feature",unsigned(材料));
    const auto F=名F.特征->特征节点;
    const auto 史=w.特征服务.读取特征完整保护(F);
    if (史.状态!=新特征完整读取状态::已读取 || !史.信息) return 拒绝("word.snapshot",unsigned(史.状态));
    if (史.信息->特征.当前值 || !史.信息->特征.历史不同值.empty() || !史.信息->特征.历史值命中信息.empty())
        return 拒绝("word.nonempty",unsigned(史.状态));
    const auto 窗=f.外设.建立或取得对话框场景("learning-offline","local");
    if (!窗.定位 || !窗.定位->接收消息特征) return 拒绝("window.open",unsigned(窗.状态));
    const auto 场景=f.外设.按场景读取交互场景(窗.定位->场景节点);
    using namespace std::chrono;
    if (!场景 || !场景->交互者节点) return 拒绝("window.peer");
    const auto 接收=f.外设.更新接收(*窗.定位,1,样词,
        {新状态时间语义::实例绝对UTC,duration_cast<nanoseconds>(system_clock::now().time_since_epoch()).count()});
    if (接收!=新外设事实状态::已完成) return 拒绝("window.receive",unsigned(接收));
    const auto m=f.外设.查找消息({"learning-offline","local",新外设消息方向::接收,1});
    if (!m) return 拒绝("window.message");
    if (m->UTF8正文!=样词 || m->窗口节点!=窗.定位->窗口节点 || m->场景节点!=窗.定位->场景节点)
        return 拒绝("window.identity");
    const auto n=std::ranges::count_if(m->UTF8正文,[](unsigned char c){return (c&0xc0)!=0x80;});
    const 新学习来源 来源{m->正文材料节点,m->消息节点,m->窗口节点,*场景->交互者节点,f.自身,
        *窗.定位->接收消息特征,0,static_cast<std::uint64_t>(n),{W,f.名称,F}};
    const auto 建=f.学习.建立或取得自我学习队列(w.存在服务,f.自身,1);
    const auto 队=f.学习.读取自我学习队列(w.存在服务,f.自身);
    if (建.状态!=S::已建立) return 拒绝("queue.create",unsigned(建.状态));
    if (队.状态!=S::已读取) return 拒绝("queue.read",unsigned(队.状态));
    if (建.队列!=队.队列 || 建.实例号!=队.实例号) return 拒绝("queue.identity",unsigned(队.状态));
    std::printf("S7F source M=%llu W=%llu head=%llu keys=%zu\n",m->消息节点.值,W.值,头.值,键.size());
    return 词头样本{{f.中文,合同,样词,*规范,"zh"},头,W,
        {f.自身,队.队列,{新学习缺口::首次名称,W,f.名称,f.中文},来源,{},true,队.实例号}};
}

// 普通装配对未提供的场景事实也显式返回不支持，不能填入肯定条件。
struct 场景读口 final : 新方法场景事实构成读取接口,新方法场景事实读取接口 {
    新场景事实构成读取结果 读取场景事实构成(稳定编码) const override {
        新场景事实构成读取结果 r;r.状态=新交互求值状态::不支持;return r;
    }
    新交互求值状态 读取场景事实(const 新方法初始场景事实限定&,
        const std::vector<新方法参数角色绑定>&) const override {return 新交互求值状态::不支持;}
};
struct 借用期 {
    const 场& f;
    std::shared_ptr<词典本能运行服务> 运行;
    std::optional<新学习词典依赖> 依赖;
    bool 已登记=false,已绑=false,借出=false,开管=false,开自=false;
    bool 收回() {
        bool 正常=true;
        if (开管) {
            f.学习.停止接单();
            (void)f.学习.绑定学习提醒({});
            if (开自) (void)f.自我.请求停止();
            (void)f.管理.请求停止();
            // 启动超时也可能已有线程。只有等待接口确证从未启动，才允许按拒开归还。
            if (开自) {
                const auto 自停=f.自我.等待停止(10000);
                if (自停.状态==新自我线程操作状态::尚未启动 && 自停.生命周期==新自我线程生命周期::已初始化)
                    正常=false;
                else if (自停.生命周期!=新自我线程生命周期::已停止
                    || (自停.状态!=新自我线程操作状态::已完成 && 自停.状态!=新自我线程操作状态::无变化))
                    std::terminate();
            }
            const auto 管停=f.管理.等待停止(10000);
            if (!开自 && 管停.状态==B::尚未启动 && 管停.生命周期==新任务管理生命周期::未启动)
                正常=false;
            else if (管停.生命周期!=新任务管理生命周期::已停止
                || (管停.状态!=B::已完成 && 管停.状态!=B::无变化)) std::terminate();
            const auto 末=f.管理.读取快照();
            正常=正常 && 开自 && f.自我.核收停止前学习交接(f.管理) && !末.活动工作数 && !末.调度扫描在途;
            开管=false;
        }
        if (借出 && !f.任务.卸载学习词典依赖(*依赖)) std::terminate();
        借出=false;
        if (已绑 && !f.任务.卸载本能词典任务参数工厂(*运行)) std::terminate();
        已绑=false;
        if (已登记 && 本能::关闭词典登记端口(*运行)!=新本能函数端口装配状态::已关闭) std::terminate();
        已登记=false;
        if (运行) {运行->关闭();运行.reset();}
        return 正常;
    }
    ~借用期(){收回();}
};

// §56：独读已经结束的本能执行，绝不调用解释、概念写入或挂接入口。
struct 释词样本 { const char* 词; const char* 释; const char* 次; 词典概念类别 类别; };
constexpr 释词样本 对照[]{
    {"鱆","章鱼",nullptr,词典概念类别::存在},
    {"挝捶","鞭打",nullptr,词典概念类别::动态},
    {"弜","强壮","健壮",词典概念类别::特征}
};

bool 核递归学习(const 场& f,const 词头样本& 样,const 释词样本& 例,
    稳定编码 子D,稳定编码 子T,稳定编码 M,const 新学习词典依赖& dep) {
    const auto& w=f.w;
    const auto t=f.任务.获取任务(子T);
    if (!t || t->需求节点!=子D || !t->最近执行实例节点) return 未通过("lookup.task");
    const auto 回=f.任务.读回任务执行(子T,*t->最近执行实例节点);
    if (!回.执行 || !回.执行->词典读取 || !回.执行->本能采用 || 回.执行->本能采用->参数绑定组.size()!=6
        || 回.执行->节点!=t->最近执行实例节点 || 回.执行->方法节点!=M || 回.执行->执行服务需求!=子D)
        return 未通过("lookup.execution",unsigned(回.状态));
    if (!回.任务 || 回.任务->当前状态!=新任务状态::已完成 || 回.执行->任务节点!=子T
        || 回.状态!=新任务治理执行读回状态::已读回影响评估 || !回.影响评估 || !回.影响评估->允许形成完成决议())
        return 未通过("lookup.result",unsigned(回.状态));
    const auto& r=*回.执行->词典读取;
    const auto 任务回执=f.任务.读取执行词典回执(子T,回.执行->节点);
    if (任务回执.状态!=新词典材料操作状态::已完成 || !任务回执.回执 || *任务回执.回执!=r)
        return 未通过("lookup.receipt",unsigned(任务回执.状态));
    std::printf("S56 result=%u state=%u adopted=%u\n",unsigned(回.状态),unsigned(回.任务->当前状态),unsigned(r.采用阶段));
    if (!r.材料Q || r.词条!=样.W || !r.动作.值)
        return 未通过("lookup.adoption",unsigned(r.采用阶段));
    const auto 目标=f.任务.读取学习词典执行目标(子T,子D,回.执行->节点);
    const auto 材料F=w.特征服务.获取特征(r.材料特征);
    const bool 采用=材料F && 材料F->当前值==std::optional<新特征准确值>{*r.材料Q}
        && r.采用阶段==新词典材料采用阶段::已采用;
    std::printf("S56 childGoal=%d hasD=%d F=%llu hasValue=%d matchesQ=%d\n",
        目标 ? int(目标->状态):-1,int(目标 && 目标->需求),r.材料特征.值,
        int(材料F && 材料F->当前值),int(采用));
    const auto q=dep.材料.读取材料(*r.材料Q);
    const auto 原=dep.材料.按外设来源读取材料(dep.组织,r.查询来源);
    if (!q.信息 || !原.信息 || 原.信息->节点!=q.信息->节点 || q.信息->节点!=r.材料Q
        || q.信息->查询键!=样.键 || q.信息->义项组.size()!=1) return 未通过("lookup.material");
    const auto& I=q.信息->义项组.front();
    const auto G=w.语言服务.读取词典语言材料组(*r.材料Q);
    std::printf("S56 T=%llu X=%llu M=%llu A=%llu W=%llu Q=%llu I=%llu G=%llu\n",子T.值,
        回.执行->节点.值,M.值,r.动作.值,r.词条.值,r.材料Q->值,I.节点.值,G ? G->节点.值:0ULL);
    if (!G || G->行组.size()!=1 || G->材料Q!=r.材料Q) return 未通过("lookup.language");
    const auto& 行=G->行组.front();
    if (行.定义.义项I!=I.节点 || 行.定义.原词性!="unknown" || 行.定义.释义原文!=例.释
        || 行.定义.词条X!=样.W || 行.定义.记录键!=I.内容.记录键 || 行.定义.义项键!=I.内容.义项键)
        return 未通过("lookup.raw");
    稳定编码 父=I.节点,前词{},前概念{};
    std::uint64_t 上文=I.外设消息标识;
    std::set<稳定编码> 概念;
    unsigned 层=0;
    for (auto 词面 : {例.词,例.释,例.次}) {
        if (!词面) break;
        const auto 词=w.词服务.按规范化词面查询(f.中文,严格UTF8字节精确规范化合同节点,词面);
        if (!词.信息) return 未通过("lookup.word",层);
        const auto W=词.信息->节点;
        const auto 据=w.语言服务.按词条读取词典概念依据组(W);
        if (据.size()!=1) return 未通过("lookup.basis",unsigned(据.size()));
        const auto H=据.front();
        const auto d=w.语言服务.读词典概念依据(H).信息;
        if (d.词条!=W || d.主动作!=r.动作 || d.材料Q!=r.材料Q || d.语言场景!=G->来源场景
            || d.类别!=例.类别) return 未通过("lookup.origin",层);
        if (!层) {
            if (W!=样.W || d.行或递归来源!=行.节点 || d.原词性!="unknown" || d.消息!=上文
                || !d.释词 || d.释词->规范化词面!=例.释 || !d.参照词条 || !d.参照概念 || d.上位)
                return 未通过("lookup.unknown");
            前词=*d.参照词条; 前概念=*d.参照概念;
        } else {
            const auto 源=w.语言服务.读取词典递归来源(d.行或递归来源);
            const auto 取=w.语言服务.读取词典递归取材(d.行或递归来源);
            if (源.父!=父 || 源.父消息!=上文 || 源.主动作!=r.动作 || 源.材料Q!=r.材料Q
                || 源.词段.规范化词面!=词面 || !取 || !取->命中 || 取->词条!=W || !取->查询记录
                || 取->义项组.size()!=1 || 取->义项组.front().消息!=d.消息
                || 取->义项组.front().原词性!=d.原词性 || 原词性定类(d.原词性)!=例.类别)
                return 未通过("lookup.recursive",层);
            std::printf("S56 level=%u parent=%llu query=%llu source=%llu\n",层,父.值,取->查询记录,d.行或递归来源.值);
            父=d.行或递归来源; 上文=d.消息;
        }
        稳定编码 C{};
        if (d.类别==词典概念类别::存在) {
            const auto 组=w.存在概念服务.读取词典待完善概念组(W);
            if (组.size()!=1 || 组.front().来源.词典依据!=H) return 未通过("lookup.object",层);
            C=组.front().节点;
        } else if (d.类别==词典概念类别::动态) {
            const auto 动=w.动态概念服务.按来源读取待完善动态概念(H);
            if (!动 || 动->词条!=W) return 未通过("lookup.dynamic",层);
            C=动->节点;
        } else {
            const auto 特=w.特征概念服务.按来源读取待完善特征概念(H);
            if (!特.信息 || 特.信息->来源词条!=W) return 未通过("lookup.feature",层);
            C=特.信息->节点;
        }
        if ((层==1 && (W!=前词 || C!=前概念)) || !概念.insert(C).second) return 未通过("lookup.reference",层);
        const auto 从词=w.名称关系服务.查询词条候选概念(W);
        const auto 从概念=w.名称关系服务.查询概念名称(C);
        if (从词.名称关系节点组.size()!=1 || 从概念.名称关系节点组!=从词.名称关系节点组)
            return 未通过("lookup.names",层);
        const auto 名=w.名称关系服务.获取名称关系(从词.名称关系节点组.front());
        if (!名.信息 || 名.信息->概念节点!=C || 名.信息->词条节点!=W) return 未通过("lookup.link",层);
        std::printf("S56 level=%u W=%llu basis=%llu pos=%s category=%u C=%llu name=%llu both=1\n",
            层,W.值,H.值,d.原词性.c_str(),unsigned(d.类别),C.值,名.信息->节点.值);
        ++层;
    }
    std::printf("S56 independent=1 depth=%u\n",层-1);
    if (!采用 || !r.变化阶段 || *r.变化阶段==新词典变化处理阶段::待处理
        || !目标 || !目标->需求 || 目标->状态!=新需求筹办资格状态::目标已满足)
        return 未通过("lookup.adoption",unsigned(r.采用阶段));
    std::printf("S56 complete=1 assessment=%llu change=%u\n",回.执行->影响评估节点->值,unsigned(*r.变化阶段));
    return true;
}

bool 核父项(const 场& f,const 词头样本& 样,稳定编码 D,稳定编码 T,
    const 新正式学习需求& 子,稳定编码 子T,稳定编码 M,const 新学习词典依赖& dep,
    const 新学习查找回执& 后) {
    const auto& c=*后.条件;
    const auto& p=后.定位;
    if (!子.子项 || !c.词典材料 || !c.材料特征 || !c.当前引用 || c.词条!=样.W
        || p.来源.T!=T || p.来源.D!=D || p.来源.子项 || p.用途!=新学习查找用途::检查条件
        || !后.工作号 || 后.工作号==子.子项->工作号 || 后.工作号==p.原查找号
        || c.保护.empty() || c.词典材料->节点!=c.当前引用 || c.词典材料->查询键!=样.键
        || (c.判断!=新学习条件判断::未见归类依据 && c.判断!=新学习条件判断::归类未明确
            && c.判断!=新学习条件判断::明确行待核)) return false;
    const auto 父=f.任务.获取任务(T),t=f.任务.获取任务(子T);
    if (!父 || 父->需求节点!=D || 父->当前状态!=新任务状态::待检查条件
        || 父->任务虚拟存在节点!=p.来源.Vt || 父->当前候选方法材料节点!=p.当前材料
        || 父->最近执行实例节点 || 父->完成结算节点 || !t || t->需求节点!=子.需求
        || t->当前状态!=新任务状态::已完成 || !t->最近执行实例节点 || t->完成结算节点) return false;
    const auto 读=f.任务.读回任务执行(子T,*t->最近执行实例节点);
    if (读.状态!=新任务治理执行读回状态::已读回影响评估 || !读.影响评估
        || !读.影响评估->允许形成完成决议() || !读.执行) return false;
    const auto& x=*读.执行;
    if (x.节点!=t->最近执行实例节点 || x.任务节点!=子T || x.方法节点!=M || x.执行服务需求!=子.需求
        || !x.本能采用 || x.本能采用->参数绑定组.size()!=6 || !x.词典读取) return false;
    const auto& r=*x.词典读取;
    if (r.词条!=样.W || r.材料特征!=c.材料特征 || r.材料Q!=c.当前引用 || !r.动作.值
        || r.采用阶段!=新词典材料采用阶段::已采用 || r.查询来源!=c.词典材料->外设来源) return false;
    const auto q=dep.材料.读取材料(*r.材料Q);
    const auto 源=dep.材料.按外设来源读取材料(dep.组织,r.查询来源);
    const auto 目标=f.任务.读取学习词典执行目标(子T,子.需求,x.节点);
    const auto m=f.方法.获取方法(M);
    const auto 学=f.自我.读取快照().最近学习结束;
    std::printf("S7F child T=%llu X=%llu A=%llu W=%llu F=%llu Q=%llu pairs=%zu directed=%d parent old=%llu new=%llu check=%u\n",
        子T.值,x.节点.值,r.动作.值,r.词条.值,r.材料特征.值,r.材料Q->值,m ? m->条件结果组.size() : std::size_t{},
        int(学 && 学->方法节点==M && 学->定向结束),子.子项->工作号,后.工作号,unsigned(c.判断));
    return q.信息 && 源.信息 && q.信息->节点==r.材料Q && 源.信息->节点==r.材料Q
        && q.信息->查询键==样.键 && !q.信息->义项组.empty() && m && !m->条件结果组.empty()
        && 目标 && 目标->状态==新需求筹办资格状态::目标已满足 && 学 && 学->方法节点==M
        && 学->定向结束 && 学->定向结束->结局==新定向学习结局::已完成学习;
}

// 只观察子项交付后的父项复查。独立读取原需求、学习结果、父任务及正式收束原因。
bool 核学习父项收束(const 场& f,const 新学习读据服务& 服务,const 词头样本& 样,
    稳定编码 D,稳定编码 T,const 新正式学习需求& 子,稳定编码 子T) {
    using namespace std::chrono;
    using 状=新任务状态;
    const auto t=f.任务.获取任务(子T);
    if (!子.子项 || !t || t->需求节点!=子.需求 || t->当前状态!=状::已完成 || !t->最近执行实例节点)
        return 未通过("parent.child");
    const auto 读=f.任务.读取执行词典回执(子T,*t->最近执行实例节点);
    if (!读.回执 || 读.回执->采用阶段!=新词典材料采用阶段::已采用 || 读.回执->词条!=样.W)
        return 未通过("parent.delivery");
    std::printf("parent child=%llu X=%llu W=%llu old=%llu\n",子T.值,t->最近执行实例节点->值,样.W.值,子.子项->工作号);
    std::uint64_t 前号=0;
    for (const auto 末=steady_clock::now()+seconds(15);steady_clock::now()<末;) {
        std::this_thread::sleep_for(milliseconds(50));
        const auto b=f.管理.读取最近筹办结果(T);
        const auto p=f.任务.获取任务(T);
        if (!p || p->需求节点!=D || p->最近执行实例节点 || p->完成结算节点)
            return 未通过("parent.identity");
        if (!b || !b->工作结果 || !b->工作结果->学习查找) continue;
        const auto& r=*b->工作结果->学习查找;
        if (r.工作号!=前号) {
            前号=r.工作号;
            std::printf("parent state=%u work=%llu manager=%u worker=%u read=%u decision=%u\n",
                unsigned(p->当前状态),前号,unsigned(b->状态),unsigned(b->工作结果->状态),unsigned(r.状态),unsigned(r.判断));
            std::fflush(stdout);
        }
        if (p->当前状态==状::待检查条件 || r.工作号==子.子项->工作号) continue;
        if (p->当前状态!=状::未执行但目标已满足 || b->状态!=新任务筹办处理状态::未执行目标已满足
            || !r.工作号 || r.工作号!=b->原工作.工作编号
            || r.定位.来源.T!=T || r.定位.来源.D!=D || r.定位.来源.子项 || r.定位.来源.记录!=子.记录
            || r.定位.用途!=新学习查找用途::检查条件 || r.状态!=新学习激活读取状态::已读取
            || r.判断!=新学习查找判断::已满足 || !r.依据 || !r.依据->资格.信息) return 未通过("parent.result");
        const auto& x=*r.依据->资格.信息;
        const auto 原=f.学习.读取正式学习需求(服务,D);
        const auto v=f.任务.获取任务虚拟存在(T);
        if (!原.信息 || 原.信息->词条!=样.W || 原.信息->记录!=子.记录 || 原.信息->子项
            || 原.信息->目标!=x.需求.目标 || x.需求.需求!=D || x.任务!=T || x.需求.词条!=样.W
            || x.判断!=新学习激活判断::目标已满足 || x.命中关系与概念.size()!=1
            || !v || v->节点!=p->任务虚拟存在节点 || v->节点!=x.虚拟存在 || v->当前状态!=p->当前状态)
            return 未通过("parent.goal");
        const auto 组织=f.任务.读取任务方法执行组织(T);
        if (!组织.组织 || 组织.组织->节点!=p->方法执行组织节点 || p->方法执行组织节点!=v->方法执行组织节点
            || 组织.组织->任务节点!=T || 组织.组织->任务虚拟存在节点!=v->节点 || p->方法实例节点 || p->最近方法节点)
            return 未通过("parent.organization");
        std::printf("parent organization=%llu\n",组织.组织->节点.值);
        const auto [N,C]=x.命中关系与概念.front();
        const auto 名=f.w.名称关系服务.获取名称关系(N);
        if (!名.信息 || 名.信息->词条节点!=样.W || 名.信息->概念节点!=C) return 未通过("parent.name");
        const auto ids=f.任务.读取任务状态迁移身份组(T);
        if (!ids) return 未通过("parent.history");
        稳定编码 结{};
        for (auto n:*ids) {
            const auto a=f.任务.读取任务状态迁移记录(n);
            if (!a) return 未通过("parent.transition");
            if (a->后状态值!=std::int64_t(状::未执行但目标已满足)) continue;
            if (结.值 || a->前状态值!=std::int64_t(状::待检查条件)
                || a->原因种类!=新任务状态迁移原因种类::执行前目标收束
                || a->原因材料引用组!=std::vector<稳定编码>{D}) return 未通过("parent.reason");
            结=n;
        }
        if (!结.值) return 未通过("parent.close");
        std::printf("parent D=%llu T=%llu Vt=%llu N=%llu C=%llu transition=%llu satisfied=1 noX=1\n",
            D.值,T.值,v->节点.值,N.值,C.值,结.值);
        return true;
    }
    return 未通过("parent.timeout");
}

bool 等待核收(const 场& f,const 词头样本& 样,新学习记录标识 id,稳定编码 M,
        稳定编码 归类,const 新学习词典依赖& dep,const 释词样本* 例,bool 核父,bool 核先达) {
    using namespace std::chrono;
    const auto& w=f.w;
    const 新学习读据服务 服务{w.存在服务,w.词服务,w.名称关系服务,w.特征服务,w.特征概念服务,w.二次特征概念服务,f.任务};
    稳定编码 D{},T{},子D{},子T{};
    std::uint64_t 前号=0;
    unsigned 上态=0;
    bool 已开=false;
    std::optional<稳定编码> 先达X;
    std::uint64_t 复核号=0;
    for (const auto 末=steady_clock::now()+seconds(例 ? 90 : 420);steady_clock::now()<末;) {
        if (核先达 && 子T.值 && !先达X) {
            // 先读原任务已消费的新检查，再读子任务仍在途。只观察，不干预管理派发。
            std::this_thread::sleep_for(milliseconds(2));
            const auto b=f.管理.读取最近筹办结果(T);
            if (b && b->状态==新任务筹办处理状态::未执行目标已满足) {
                const auto p=f.任务.获取任务(T);
                const auto c=f.任务.获取任务(子T);
                if (!p || p->需求节点!=D || p->当前状态!=新任务状态::未执行但目标已满足
                    || !b->工作结果 || !b->工作结果->学习查找 || !b->原工作.学习查找
                    || b->原工作.任务节点!=T || b->原工作.种类!=新任务工作种类::检查条件
                    || b->工作结果->学习查找->判断!=新学习查找判断::已满足
                    || !c || c->需求节点!=子D || !c->最近执行实例节点
                    || (c->当前状态!=新任务状态::执行中 && c->当前状态!=新任务状态::待影响评估
                        && c->当前状态!=新任务状态::等待自我决议)) return 未通过("early.order");
                先达X=c->最近执行实例节点;
                复核号=b->原工作.工作编号;
                std::printf("early parent=%llu D=%llu check=%llu child=%llu X=%llu state=%u beforeDone=1\n",
                    T.值,D.值,复核号,子T.值,先达X->值,unsigned(c->当前状态));
                std::fflush(stdout);
            }
        } else std::this_thread::sleep_for(milliseconds(50));
        const auto 状态=f.自我.读取快照();
        if (状态.最近学习运行异常) return 未通过("lookup.learning",unsigned(状态.最近学习运行异常->原因));
        if (状态.停止已请求) return 未通过("lookup.stop");
        if (!已开) {
            const auto 记=f.学习.读取(id);
            if (!记.记录 || 记.记录->来源组.size()!=1) return false;
            const auto& 归=记.记录->来源组.front();
            if (归.进度!=新学习进度::已承接 || !f.管理.读取快照().待复核学习任务数) continue;
            D=归.需求;T=归.任务;
            const auto 初=f.任务.读取学习激活资格(D,T,{});
            if (!初.信息 || 初.信息->判断!=新学习激活判断::首次目标未满足
                || f.管理.开放直属学习激活().状态!=B::已完成) return false;
            std::printf("S7F parent D=%llu T=%llu\n",D.值,T.值);
            已开=true;
        }
        const auto 子=f.学习.按记录读取学习子项(服务,id,D,T);
        if (!子.信息) {
            if (子.状态==S::未找到 || 子.状态==S::前提已变化 || 子.状态==S::资源失败) continue;
            return false;
        }
        const auto& d=*子.信息;
        if (!d.子项 || d.子项->父需求!=D || d.子项->父任务!=T || d.词条!=样.W
            || d.子项->种类!=新词典学习缺口种类::参数特征未形成 || d.子项->空特征
            || !d.子项->工作号 || (子D.值 && d.需求!=子D)) return false;
        子D=d.需求;
        const auto 承=f.任务.读取学习任务(子D);
        if (!承.任务节点 || !承.任务虚拟存在节点) continue;
        if (子T.值 && 子T!=承.任务节点) return false;
        if (!子T.值) std::printf("S7F child D=%llu T=%llu Vt=%llu\n",子D.值,承.任务节点->值,承.任务虚拟存在节点->值);
        子T=*承.任务节点;
        const auto 工=f.管理.读取最近筹办结果(子T);
        if (工 && 工->原工作.工作编号!=前号 && 工->工作结果 && 工->工作结果->学习查找) {
            const auto& r=*工->工作结果->学习查找;
            if (r.工作号!=工->原工作.工作编号 || r.定位.来源.T!=子T || r.定位.来源.D!=子D
                || r.定位.来源.Vt!=承.任务虚拟存在节点 || r.定位.来源.子项!=d.子项) return false;
            前号=r.工作号;
            std::printf("S7F check prior=%llu work=%llu read=%u status=%u lookup=%d pairs=%zu\n",
                r.定位.原查找号,r.工作号,unsigned(r.状态),unsigned(工->状态),
                r.条件 && r.条件->查阅发现 ? int(r.条件->查阅发现->处置):-1,r.条件 ? r.条件->配对.size() : std::size_t{});
        }
        if (例) {
            const auto t=f.任务.获取任务(子T);
            if (t && unsigned(t->当前状态)!=上态) {
                上态=unsigned(t->当前状态);
                std::printf("S56 state=%u X=%llu\n",上态,t->最近执行实例节点 ? t->最近执行实例节点->值:0ULL);
                std::fflush(stdout);
            }
            if (t && (t->当前状态==新任务状态::已失败 || t->当前状态==新任务状态::已取消))
                return 未通过("lookup.task",上态);
            if (核先达 && 先达X && t && t->当前状态==新任务状态::等待条件) {
                const auto 读=f.任务.读取执行词典回执(子T,*先达X);
                return 未通过("early.delivery",读.回执 ? unsigned(读.回执->采用阶段) : 0u);
            }
            // 复测要求真实完成；待评估和待决议均不能提前通过。
            if (t && t->当前状态==新任务状态::已完成) {
                if (核先达) {
                    const auto b=f.管理.读取最近筹办结果(T);
                    if (!先达X || 先达X!=t->最近执行实例节点 || !b || !复核号 || 复核号==d.子项->工作号
                        || b->原工作.工作编号!=复核号) return 未通过("early.continuation");
                }
                return 核父 ? 核学习父项收束(f,服务,样,D,T,d,子T) : 核递归学习(f,样,*例,子D,子T,M,dep);
            }
            continue;
        }
        const auto 父=f.管理.读取最近筹办结果(T);
        if (!父 || !父->工作结果 || !父->工作结果->学习查找 || 父->原工作.工作编号==d.子项->工作号) continue;
        const auto& r=*父->工作结果->学习查找;
        if (!r.条件 || !r.条件->当前引用) continue;
        const auto 独=f.学习.读取正式学习需求(服务,子D);
        return 独.信息 && 独.信息->子项==d.子项 && 独.信息->目标==d.目标
            && 父->状态==新任务筹办处理状态::条件筹办已完成 && 父->原工作==父->工作结果->原请求
            && 父->原工作.工作编号==r.工作号 && r.条件->方法==归类 && !父->学习材料核收
            && 核父项(f,样,D,T,d,子T,M,dep,r);
    }
    std::printf("S7F incomplete D=%llu T=%llu child=%llu last=%llu\n",D.值,T.值,子T.值,前号);
    return false;
}
}

bool 核学习词典交付(const 学习词典隔离场& f,稳定编码 通用,稳定编码 范围,稳定编码 FT,稳定编码 归类) {
    const auto cwd=fs::current_path();
    if (!核目录(cwd)) return false;
    const auto 源=离线词典数据源::打开指定批次(cwd.parent_path()/L"offline",批次);
    if (源.状态!=词典操作状态::已完成 || !源.数据源) return 未通过("dictionary.open",unsigned(源.状态));
    if (!源.数据源->释义辅助表就绪()) return 未通过("dictionary.tables",unsigned(源.状态));
    if (源.数据源->读取可信批次标识()!=批次) return 未通过("dictionary.batch",unsigned(源.状态));
    const auto& w=f.w;
    // 可信词头来源使用语言组织键。仅初始化结构，不导入表达定义。
    try {
        w.语言服务.初始化表达组织知识结构();
    } catch (...) {
        未通过("source.keys");
        throw;
    }
    const 释词样本* 例=nullptr;
    wchar_t 号[4]{};
    std::size_t 长=0;
    if (_wgetenv_s(&长,号,4,L"HY_EGO_S56_CASE")) return 未通过("lookup.case");
    if (长) {
        if (长!=2 || 号[0]<L'1' || 号[0]>L'5') return 未通过("lookup.case");
        例=&对照[号[0]>=L'4' ? 0 : 号[0]-L'1'];
        const auto 知识=w.语言服务.初始化语言知识结构();
        if (知识!=新语言知识状态::已完成) return 未通过("lookup.structure",unsigned(知识));
        const auto 结构=w.语言服务.枚举全部结构概念();
        if (结构.状态!=新语言知识状态::已完成) return 未通过("lookup.catalog",unsigned(结构.状态));
        if (!w.语言服务.配置接收正式语言读取(f.语言世界,w.存在服务,w.存在概念服务,w.动态概念服务,
            w.词服务,w.名称关系服务,w.特征服务,w.特征概念服务,f.人类)) return 未通过("lookup.dependencies");
        std::printf("S56 case=%u\n",unsigned(号[0]-L'0'));
    }
    const auto 样=取得样本(f,源,FT,例 ? 例->词:"首页");
    if (!样) return false;
    const auto 根=f.语言世界.获取根节点();
    const auto 域=w.存在概念服务.读取词典材料身份范围概念();
    const auto 批=w.特征概念服务.读取先天特征类型槽(先天特征类型槽::词典来源批次);
    if (!根 || !域.信息 || !批.类型根) return false;
    词典材料类 库(w.特征值服务,w.存在概念服务);
    using R=新词典材料操作状态;
    const auto 初=库.初始化();
    if (初!=R::已完成 && 初!=R::已复用) return false;
    const auto 组织=库.建立或取得材料组织(*根,材料归属(f.语言世界));
    if (!组织.信息 || (组织.状态!=R::已完成 && 组织.状态!=R::已复用)) return false;
    const auto O=组织.信息->节点;
    稳定信息对象身份组合读取服务 身份(w.特征服务,词典材料类::取得稳定身份读取接口(),
        新_语言类::取得分界稳定身份读取接口());
    w.存在概念服务.装配词条读取(w.词服务);
    f.方法.装配词条读取(w.词服务);
    f.需求.装配词条读取(w.词服务);
    f.任务.装配词条材料写入(w.词服务);
    f.任务.装配词条变化场景写入(f.语言世界);
    w.动态服务.装配词条读取(w.词服务,范围);
    if (!f.任务.装配本能动作读取(w.动态服务)) return false;
    特征概念定义 定义;
    定义.材料类型=特征概念材料物理类型::I64标量;
    定义.值域=std::vector<特征概念I64闭区间>{{1,(std::numeric_limits<std::int64_t>::max)()}};
    定义.比较规则=特征概念比较规则::I64数值;
    定义.聚合规则=特征概念聚合规则::不自动聚合;
    const auto 位置=w.特征概念服务.建立或取得特征概念(定义,w.特征值服务);
    if (!位置.值) return false;
    场景读口 场景;
    结构化服务要求服务 要求(f.语言世界,w.存在服务,w.特征值服务,w.存在概念服务,w.特征概念服务,w.二次特征概念服务);
    模拟任务需求来源服务 来源(f.任务,f.需求,要求,f.语言世界);
    模拟学习服务 模拟(f.方法,w.特征服务,w.特征概念服务,w.二次特征概念服务,来源);
    借用期 期{f};
    期.运行=std::make_shared<词典本能运行服务>(f.世界,f.外设,f.方法,w.特征服务,w.特征值服务,f.管理,
        新词典任务执行依赖{f.任务,f.需求,w.词服务,w.语言服务,w.动态服务,w.场景服务,库,O,f.中文});
    期.运行->初始化来源({范围,域.信息->节点,通用,FT,*批.类型根,位置},源.数据源,源.包标识);
    模拟.配置需求执行来源(f.自身,w.存在服务,w.存在概念服务);
    模拟.配置场景事实构成读取(场景);
    模拟.配置隔离动作定义(f.投影,w.动态服务,w.动态概念服务);
    模拟.配置词典学习(期.运行,w.词服务,库,w.特征值服务,w.存在概念服务,w.名称关系服务);
    f.任务.配置场景事实读取(场景,场景);
    if (本能::装配词典登记端口(期.运行)!=新本能函数端口装配状态::已装配) return false;
    期.已登记=true;
    const auto 注册=f.方法.建立本能登记参数场景({});
    if (!注册.参数场景 || 本能::执行(新本能函数登记名_查词典,*注册.参数场景).结果.状态!=新本能函数执行状态::已按合同返回)
        return false;
    const auto M=f.方法.查询本能登记(std::string(新本能函数登记名_查词典)).方法节点;
    if (!M || *M==归类) return false;
    const auto m=f.方法.获取方法(*M);
    if (!m || m->启用状态!=新方法启用状态::启用 || !m->条件结果组.empty() || m->参数规格组.size()!=6
        || !f.任务.配置本能词典任务参数工厂(*期.运行)) return false;
    期.已绑=true;
    if (期.运行->保障当前场景词典入口()!=新词典运行状态::已就绪) return false;
    const auto 实=期.运行->读取定向学习来源(*M);
    if (实.状态!=新词典运行状态::已就绪 || !实.来源 || 实.来源->可信批次标识!=批次) return false;
    期.依赖.emplace(新学习词典依赖{库,O,域.信息->节点,实.来源->来源存在,f.中文,样->头,样->键,批次,源.包标识});
    if (!f.任务.配置学习词典依赖(*期.依赖)) return false;
    期.借出=true;
    auto 通知=std::make_shared<std::function<void(稳定编码)>>(
        [p=&f.管理](稳定编码 v){(void)p->提交方法状态就绪通知(v);});
    if (!f.方法.装配方法状态就绪通知([weak=std::weak_ptr{通知}](稳定编码 v){
            if (auto 交=weak.lock()) (*交)(v);
        })
        || !f.自我.绑定模拟学习(模拟) || !f.自我.绑定任务管理(f.管理).成功()
        || !f.自我.配置消息处理({16,10}).成功() || !f.自我.绑定独立学习交接(f.学习,true,true)) return false;
    const auto 首=f.学习.登记或补充(样->提交);
    if (首.状态!=S::已建立) return false;
    std::printf("S7F M=%llu params=6 pairs=0 O=%llu source=%llu\n",M->值,O.值,实.来源->来源存在.值);
    期.开管=true;
    if (f.管理.启动({16,10,500,true,true},5000).状态!=B::已完成) return false;
    期.开自=true;
    const bool 到达=f.自我.启动(5000).成功() && 等待核收(f,*样,首.记录,*M,归类,*期.依赖,例,号[0]>=L'4',号[0]==L'5');
    const bool 收齐=期.收回();
    std::printf(例 ? "S56 read=%d drained=%d\n" : "S7F parentRead=%d drained=%d\n",到达,收齐);
    return 到达 && 收齐;
}
} // namespace 海中鱼巣
