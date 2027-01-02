#include "词典.递归查阅.h"
#include "词典.本能运行服务.h"
#include "学习.词典概念.h"
#include "解释.词典释义.h"
#include "查询.词典候选.h"
#include "../领域/新_语言类.h"
#include "../领域/新_词类.h"
#include "../领域/新_自然语言世界树类.h"
#include "../领域/概念_名称关系类.h"
#include "../领域/概念_存在类.h"
#include "../领域/概念_特征类.h"
#include "../领域/数据服务.词典材料类.h"
#include "../适配/适配器.UTC时钟.h"
#include "../核心/日志系统.h"
#include <chrono>
#include <algorithm>
#include <set>
#include <stdexcept>
#include <utility>

namespace 海中鱼巣 {
重构_内部词典结果 核递归根材料(const 重构_词典读口& 环,const 重构_词典材料类& 材,
    基础数据::稳定码 A,基础数据::稳定码 Q,基础数据::稳定码 E,
    const 重构_词条键& 键,const 离线词典数据源& 源) noexcept {
    using namespace 定键内部;
    return 受理<重构_内部词典结果>([&](重构_内部词典结果& 回){
        auto 核=重构_世界树词典组合::核查阅出处(环,材,Q,A);
        if(!核.信息){回=std::move(核);return;}
        const auto& 原=*核.信息;
        if(原.来源!=E || 原.词条语言!=键.语言 || 原.合同!=键.合同 ||
           原.原词面!=键.原规范化词面){回.状态=判::引用冲突;return;}
        auto 批=源.读取可信批次标识();
        if(!批 || !源.释义辅助表就绪()){回.状态=判::材料缺失;return;}
        if(原.批次!=*批){回.状态=判::前提变化;return;}
        回=std::move(核);
    });
}
namespace {
using 记录态=新词典记录操作状态;
using 归类态=新词典归类概念状态;
using 词键=std::pair<std::string,std::string>;
struct 需续接 {};
void 核(bool 条件,const char* 原因) {
    if (!条件) throw std::logic_error(原因);
}
void 核资源(记录态 s) {
    if (s==记录态::资源失败) throw std::bad_alloc{};
}
新词典语言词段 转段(const 词典释义词段& v) {
    return {static_cast<std::int64_t>(v.起始标量),static_cast<std::int64_t>(v.结束标量),
        v.规范化词面,v.是词头 ? 新词典词段依据::同批词头表 : 新词典词段依据::单标量回退};
}

struct 释义行 {
    std::size_t 义项序;
    std::int64_t 行号,起点,终点;
    词典释义解读结果 内容;
    新释义称名 称名;
};
struct 查阅层 {
    词键 键;
    稳定编码 来源; // 仅内部层有 E
    新词典递归取材 取材;
    std::vector<释义行> 行组;
    std::vector<std::pair<std::string,std::string>> 义项键组;
    std::optional<稳定编码> 已核词头;
    std::size_t 下一行=0,下一段=0;
};

struct 解释现场 {
    新词典任务执行依赖& 执行;
    新_语言类::词典解释依赖 依赖;
    外设词典记录类& 记录;
    const std::shared_ptr<const 离线词典数据源>& 源;
    const std::shared_ptr<新词典接收场景提供接口>& 接收;
    const std::function<bool()>& 停止;
    const std::function<void()>& 根词有进展;
    const 新词典材料信息& Q;
    稳定编码 A,外设场景,说话者,交互场景,语言场景;
    std::size_t 已学习=0,未决=0;
    std::set<词键> 在途,已展开;
    std::size_t 查阅数=0,回环数=0,根数=0,最深=0,查无数=0;

    std::vector<词典归类模式> 归类模式;
    std::size_t 匹配行数=0;

    void 查停() const { if (停止()) throw 需续接{}; }

    // 已有 R 只续接实际接收。未发表准备由原线程撤销，提交后不再因停止丢弃收尾责任。
    新词典查询记录信息 查阅(稳定编码 E,const 词键& 键) const {
        const 新词典查询定位 定位{外设场景,E.值};
        auto r=记录.按调用来源读取查询记录(定位);
        核资源(r.状态);
        if (r.状态==记录态::未找到) {
            查停();
            auto 读=词典查询服务{源}.查询词义({键.first,键.second});
            if (读.状态==词典操作状态::资源失败) throw std::bad_alloc{};
            核(读.状态==词典操作状态::已完成 || 读.状态==词典操作状态::未命中,"recursive dictionary query failed");
            const auto t=UTC时钟适配器{}.读取当前UTC时间证据_v1({});
            核(t.成功(),"recursive query clock unavailable");
            新词典查询事实 事实{定位,说话者,键.first,键.second,Q.可信批次标识,Q.原包标识,
                {新状态时间语义::实例绝对UTC,t.证据->UTC纳秒},
                读.状态==词典操作状态::已完成 ? 新词典查阅结局::命中 : 新词典查阅结局::正式未命中,
                std::move(读.义项组)};
            auto p=记录.准备查询记录(事实,接收);
            核资源(p.状态);
            if (p.状态!=记录态::已复用) {
                核(p.状态==记录态::已完成 && p.准备,"recursive query preparation failed");
                struct 清理 {
                    外设词典记录类& 记录;
                    新词典查询准备& 准备;
                    ~清理(){记录.取消未发表查询(准备);}
                } guard{记录,*p.准备};
                const auto 完成=记录.提交查询接收(*p.准备);
                核资源(完成.状态);
                核(完成.状态==记录态::已完成 || 完成.状态==记录态::尚需续接,"recursive receipt rejected");
            }
            r=记录.按调用来源读取查询记录(定位);
            核资源(r.状态);
        }
        核(r.状态==记录态::已完成 && r.信息,"recursive receipt missing");
        auto& v=*r.信息;
        核(v.定位.调用来源标识==E.值 && v.定位.外设场景==外设场景 && v.词典说话者==说话者
            && v.清单摘要==Q.可信批次标识 && v.原始包标识==Q.原包标识
            && v.查询语种==键.first && v.查询词面==键.second,"recursive origin mismatch");
        if (v.结局==新词典查阅结局::正式未命中) {
            核(v.有序义项消息.empty(),"recursive miss with senses");
            return std::move(v);
        }
        using P=新词典接收处理阶段;
        const auto 收尾=[](const 新词典查询记录信息& q){
            return q.接收处理 && (q.接收处理->阶段==P::场景已挂接 || q.接收处理->阶段==P::无需动态);
        };
        if (!收尾(v)) {
            auto 回=记录.续接查询变化(v.查询记录,*接收);
            核资源(回.状态);
            核(回.状态==记录态::已完成 && 回.信息 && 回.信息->查询记录==v.查询记录 && 收尾(*回.信息),
                "recursive receipt incomplete");
            v=std::move(*回.信息);
        }
        return std::move(v);
    }

    void 解析(查阅层& 层,std::uint64_t 消息,const 词典义项材料& m) {
        核(m.词头语种==层.键.first && m.词面==层.键.second && 消息,"sense identity mismatch");
        const auto i=层.取材.义项组.size();
        层.义项键组.emplace_back(m.记录键,m.义项键);
        const auto 词性=源->读取记录词性(m.记录键);
        层.取材.义项组.push_back({消息,m.汉语释义,m.例句原文,m.例句汉译,{},
            m.记录键,m.义项键,词性.value_or("")});
        const std::string_view 文=m.汉语释义;
        std::int64_t 起=0,行=0;
        for (std::size_t b=0;b<文.size();++行) {
            const auto e=文.find('\n',b);
            const auto s=文.substr(b,e==文.npos ? 文.npos : e-b);
            const auto 止=起+std::count_if(s.begin(),s.end(),[](unsigned char c){return (c&0xc0)!=0x80;});
            if (s.find_first_not_of(" \t\r")!=s.npos) {
                查停();
                auto 结果=解读词典释义行(*源,层.键.second,s,词性,归类模式);
                if (结果.状态==词典释义解读状态::已解读) ++匹配行数;
                核(结果.状态==词典释义解读状态::已解读 || 结果.状态==词典释义解读状态::缺规则,
                    "dictionary gloss cannot be decoded");
                std::vector<新词典语言词段> 词段;
                for(const auto& t:结果.词段组) 词段.push_back(转段(t));
                auto 称名=读取释义称名(词段,词性.value_or(""),结果.中心词 ? std::optional{转段(*结果.中心词)} : std::nullopt);
                层.行组.push_back({i,行,起,止,std::move(结果),std::move(称名)});
            }
            if (e==文.npos) break;
            b=e+1;
            起=止+1;
        }
    }

    std::optional<稳定编码> 当前词(const std::string& 面) const {
        auto w=执行.词条.按规范化词面查询(Q.释义语言,严格UTF8字节精确规范化合同节点,面);
        if (w.状态==新词条查询状态::未找到) return {};
        if (w.状态==新词条查询状态::资源失败) throw std::bad_alloc{};
        核(w.状态==新词条查询状态::已找到 && w.信息,"dictionary word read failed");
        return w.信息->节点;
    }

    新词典归类概念解读 解读(const std::optional<词典释义词段>& 中心) const {
        新词典归类概念解读 v;
        if (!中心) { v.状态=归类态::缺规则; return v; }
        v.依据词条N=当前词(中心->规范化词面);
        if (!v.依据词条N) { v.状态=归类态::中心词未取得; return v; }
        auto 候选=依赖.名称.读取词条当前归类候选(*v.依据词条N);
        for (const auto& c:候选) v.候选概念组.push_back(c.概念节点);
        if (候选.empty()) v.状态=归类态::中心词待归类;
        else if (候选.size()>1) v.状态=归类态::多义待解;
        else if (!候选.front().有普通名称) v.状态=归类态::不适用归类;
        else {
            v.状态=归类态::已明确;
            v.采用概念=候选.front().概念节点;
        }
        return v;
    }

    查阅层 取子层(const 查阅层& 父,const 释义行& 行,const 词典释义词段& 段) {
        const auto i=行.义项序;
        const auto 上文=父.来源.值 ? 父.来源 : Q.义项组.at(i).节点;
        const 新词典递归来源 定位{A,Q.节点,上文,Q.释义语言,父.取材.义项组.at(i).消息,
            行.行号,行.起点,转段(段),"zh"};
        查阅层 子;
        子.键={定位.语种,段.规范化词面};
        子.来源=执行.语言.登记词典递归来源(定位);
        核(执行.语言.读取词典递归来源(子.来源)==定位,"recursive source readback mismatch");
        auto r=查阅(子.来源,子.键);
        ++查阅数;
#ifdef HY_EGO_DEBUG_LOG_WORKER_EXECUTION
        (void)调试日志<调试切片::WORKER_EXECUTION>(L"查词典",L"词段来源独读",[&] {
            return L"A="+std::to_wstring(A.值)+L" E="+std::to_wstring(子.来源.值)
                +L" parent="+std::to_wstring(上文.值)+L" M="+std::to_wstring(定位.父消息)
                +L" line="+std::to_wstring(行.行号)+L" begin="+std::to_wstring(段.起始标量)
                +L" end="+std::to_wstring(段.结束标量)+L" R="+std::to_wstring(r.查询记录.值);
        });
#endif
        子.取材.查询记录=r.查询记录.值;
        if (r.结局==新词典查阅结局::正式未命中) { ++查无数; return 子; }
        核(r.结局==新词典查阅结局::命中 && !r.有序义项消息.empty(),"empty recursive hit");
        子.取材.命中=true;
        新可信词头来源定义 头{Q.释义语言,严格UTF8字节精确规范化合同节点,
            Q.可信批次标识,Q.原包标识,子.键.first,子.键.second,{}};
        for (const auto m:r.有序义项消息) {
            查停();
            const auto 回=记录.读取义项消息(m);
            核资源(回.状态);
            核(回.状态==记录态::已完成 && 回.信息 && 回.信息->消息==m
                && 回.信息->查询记录==r.查询记录 && 回.信息->外设场景==外设场景
                && 回.信息->词典说话者==说话者 && 回.信息->义项顺序==子.取材.义项组.size()+1,
                "recursive message correspondence failed");
            头.记录键组.push_back(回.信息->材料.记录键);
            解析(子,m.值,回.信息->材料);
        }
        auto& keys=头.记录键组;
        std::sort(keys.begin(),keys.end());
        keys.erase(std::unique(keys.begin(),keys.end()),keys.end());
        const auto 登记=执行.语言.建立或取得可信词头来源(头);
        using L=新语言分界工程状态;
        if (登记.状态==L::前提已变化) throw 需续接{};
        if (登记.状态==L::资源失败) throw std::bad_alloc{};
        核(登记.状态==L::已完成 && 登记.信息,"recursive headword registration failed");
        const auto 回=执行.语言.读取可信词头来源(登记.信息->节点);
        核(回.状态==L::已完成 && 回.信息 && 回.信息->定义==头,"recursive headword readback mismatch");
        const auto w=执行.词条.建立或取得词条({头.语言节点,头.规范化合同,头.词面,回.信息->节点});
        if (w.状态==新词条建立状态::依赖已变化) throw 需续接{};
        if (w.状态==新词条建立状态::资源失败) throw std::bad_alloc{};
        核(w.词条节点 && 当前词(头.词面)==w.词条节点,"recursive word readback mismatch");
        子.取材.词条=w.词条节点;
        子.已核词头=回.信息->节点;
        return 子;
    }

    // 无已识别的归类结构时，只有单行、无用法标注的完整释词参与定类。
    // 切出的其它词头仍随原行保存，不让无取材用途的片段阻塞根词交付。
    static const 词典释义词段* 定类释词(const 查阅层& 层,const 释义行& 行) {
        const auto& p=行.内容;
        if (p.结构 || 层.取材.义项组.at(行.义项序).原词性!="unknown") return nullptr;
        if (std::ranges::count(层.行组,行.义项序,&释义行::义项序)!=1) return nullptr;
        const auto 用法=读取释义用法(p.释义原文);
        if (用法.冲突 || !用法.词性.empty()) return nullptr;
        for (const auto& 段:p.词段组)
            if (段.可作正文取材 && 段.起始标量==用法.正文起点 && 段.结束标量==用法.正文终点)
                return &段;
        return nullptr;
    }

    // 游标属于父层。先处理中心，再继续同一行其余有依据的正文词头。
    const 词典释义词段* 待查词段(查阅层& 层,const 释义行& 行) {
        const auto& p=行.内容;
        const auto* 整词=p.中心词 ? nullptr : 定类释词(层,行);
        if (!p.中心词 && !整词) {
            // 沿原递归查阅取得完整称名的每个正式词头。出站不建词、不查词典。
            while (层.下一段<p.词段组.size()) {
                const auto& t=p.词段组[层.下一段++];
                if (!t.可作正文取材 || std::ranges::find(行.称名.成分,转段(t))==行.称名.成分.end()
                    || 在途.contains({"zh",t.规范化词面})) continue;
                if (解读(t).候选概念组.empty()) return &t;
            }
            return nullptr;
        }
        while (层.下一段<=p.词段组.size()) {
            查停();
            const auto 序=层.下一段++;
            if (!序 && !p.中心词) continue;
            const auto& 段=序 ? p.词段组[序-1] : *p.中心词;
            if (整词 && &段!=整词) continue;
            if (!段.可作正文取材 || (序 && p.中心词 && 段.起始标量==p.中心词->起始标量)) continue;
            if (序 && p.中心词 && (!p.修饰起始标量 || !p.修饰结束标量
                || 段.起始标量<*p.修饰起始标量 || 段.结束标量>*p.修饰结束标量)) continue;
            if (std::ranges::any_of(归类模式,[&](const auto& m) {
                return std::ranges::any_of(m.模式.定义.组成项组,[&](const auto& x){
                    return x.种类==新语言表达组成种类::固定词面 && x.词面==段.规范化词面;
                });
            })) continue;
            if (在途.contains({"zh",段.规范化词面})) { ++回环数; continue; }
            const auto 义=解读(段);
            if (义.候选概念组.empty()) return &段;
            if (义.采用概念) {
                const auto 存在根=依赖.存在概念.读取存在根概念保护();
                const auto 特征根=依赖.特征概念.读取特征类别根概念保护();
                if ((存在根.信息 && 存在根.信息->节点==*义.采用概念)
                    || (特征根.信息 && 特征根.信息->节点==*义.采用概念)) ++根数;
            }
        }
        return nullptr;
    }

    void 被动学习(const 查阅层& 层,稳定编码 W,const 新词典语言材料组信息* 根组) {
        auto H=层.已核词头;
        for (std::size_t 首=0;首<层.行组.size();) {
            查停();
            const auto 序=层.行组[首].义项序;
            const auto& 义项=层.取材.义项组.at(序);
            const auto& [记录键,义项键]=层.义项键组.at(序);
            std::size_t 末=首+1;
            while (末<层.行组.size() && 层.行组[末].义项序==序) ++末;
            const auto 开始=首;
            首=末;
            if (记录键.empty() || 义项键.empty() || 读取词性用途(义项.原词性)==词典语义用途::关系连接
                || std::ranges::count(层.义项键组,层.义项键组.at(序))!=1) { ++未决; continue; }
            std::optional<稳定编码> N,P;
            std::optional<std::size_t> 标注行;
            std::string 标注;
            std::optional<新词典语言词段> 释词;
            std::optional<稳定编码> 参照词条,参照概念;
            std::size_t i=开始;
            bool 冲突=false;
            for (auto j=开始;j<末;++j) {
                const auto& p=层.行组[j].内容;
                if (义项.原词性=="unknown") {
                    const auto 用法=读取释义用法(p.释义原文);
                    if (用法.冲突 || (!用法.词性.empty() && 标注行 && 标注!=用法.词性)) { 冲突=true; break; }
                    if (!用法.词性.empty()) { 标注行=j; 标注=用法.词性; }
                    // 完整释词才提供类别参照。不能拿例句、末词、某个修饰语或任选的义项定类。
                    if (const auto* 段=定类释词(层,层.行组[j]); 段 && !在途.contains({"zh",段->规范化词面})) {
                        const auto a=解读(*段);
                        if (a.状态==归类态::已明确 && a.依据词条N && a.采用概念 && *a.依据词条N!=W) {
                            释词=转段(*段); 参照词条=a.依据词条N; 参照概念=a.采用概念;
                        }
                    }
                }
                if (!p.结构 || !p.中心词 || !p.中心词->是词头 || 在途.contains({"zh",p.中心词->规范化词面})) continue;
                const auto& 义=根组 ? 根组->行组.at(j).概念解读 : 义项.行组.at(j-开始).解读;
                if (义.状态!=归类态::已明确 || !义.依据词条N || !义.采用概念 || *义.依据词条N==W) continue;
                if (P && (P!=义.采用概念 || N!=义.依据词条N)) { 冲突=true; break; }
                i=j; N=义.依据词条N; P=义.采用概念;
            }
            if (冲突 && 义项.原词性=="unknown") { ++未决; continue; }
            if (冲突) { i=开始; N.reset(); P.reset(); }
            if (标注行) {
                if ((P && *标注行!=i) || !原词性定类(标注)) { ++未决; continue; }
                i=*标注行;
            }
            if (!P && !释词 && !标注行 && !原词性定类(义项.原词性)) { ++未决; continue; }
            const auto& 行=层.行组[i];
            if (!H) {
                const auto 词=执行.词条.获取词条(W);
                if (词.状态==新词条查询状态::资源失败) throw std::bad_alloc{};
                核(词.信息 && 词.信息->规范化词面==层.键.second,"dictionary learning word mismatch");
                新可信词头来源定义 头{词.信息->语言节点,词.信息->规范化合同节点,
                    Q.可信批次标识,Q.原包标识,层.键.first,层.键.second,{}};
                for (const auto& k:层.义项键组) 头.记录键组.push_back(k.first);
                auto& keys=头.记录键组;
                std::sort(keys.begin(),keys.end());
                keys.erase(std::unique(keys.begin(),keys.end()),keys.end());
                const auto 建=执行.语言.建立或取得可信词头来源(头);
                using L=新语言分界工程状态;
                if (建.状态==L::前提已变化) throw 需续接{};
                if (建.状态==L::资源失败) throw std::bad_alloc{};
                核(建.信息 && 建.信息->定义==头,"dictionary concept headword mismatch");
                H=建.信息->节点;
            }
            const 新词典概念依据 d{A,交互场景,Q.节点,语言场景,根组 ? 根组->行组.at(i).节点 : 层.来源,*H,
                W,N,P,义项.消息,记录键,义项键,行.行号,行.起点,行.终点,
                P ? static_cast<std::int64_t>(*行.内容.结构) : 0,义项.原词性,{},标注,释词,参照词条,参照概念};
            const auto 结果=学习词典概念(执行.语言,依赖.名称,d,停止);
            if (结果==词典概念学习状态::需重读) throw 需续接{};
            if (结果==词典概念学习状态::未决) ++未决;
            else {
                ++已学习;
                if (根组) 根词有进展(); // 递归释词自身的名称不能代替原词目标。
            }
        }
    }

    void 交回子层(查阅层& 层) {
        for (const auto& 行:层.行组) {
            const auto& p=行.内容;
            新词典内层解读 v{行.行号};
            if (p.结构) v.结构=static_cast<std::int64_t>(*p.结构);
            if (p.中心词) v.中心词=转段(*p.中心词);
            v.解读=解读(p.中心词);
            v.修饰起点=p.修饰起始标量;
            v.修饰终点=p.修饰结束标量;
            层.取材.义项组.at(行.义项序).行组.push_back(std::move(v));
        }
        // 已发表的解读保留当时的候选，续接时不能用后来新增的名称覆盖原始读据。
        if (auto old=执行.语言.读取词典递归取材(层.来源)) {
            核(old->义项组.size()==层.取材.义项组.size(),"recursive sense count changed");
            for (std::size_t i=0;i<old->义项组.size();++i) {
                auto& 新行=层.取材.义项组[i].行组;
                const auto& 原行=old->义项组[i].行组;
                核(新行.size()==原行.size(),"recursive line count changed");
                for (std::size_t j=0;j<新行.size();++j) 新行[j].解读=原行[j].解读;
            }
        }
        执行.语言.记录词典递归取材(层.来源,层.取材);
        核(执行.语言.读取词典递归取材(层.来源)==层.取材,"recursive material readback mismatch");
        if (层.取材.词条) 被动学习(层,*层.取材.词条,nullptr);
    }

    void 交回根层(const 查阅层& 层,稳定编码 W) {
        std::vector<新词典归类材料信息> 行组;
        for (const auto& 行:层.行组) {
            const auto& 义项=Q.义项组.at(行.义项序);
            const auto& p=行.内容;
            新词典归类材料信息 v{};
            auto& d=v.定义;
            d.材料Q=Q.节点;
            d.义项I=义项.节点;
            const auto& 源义=层.取材.义项组.at(行.义项序);
            d.记录键=源义.记录键; d.义项键=源义.义项键;
            d.原词性=源义.原词性; d.义项消息=源义.消息;
            d.来源场景=语言场景;
            d.说话者=Q.内部词典来源;
            d.释义语言=Q.释义语言;
            d.词条X=W;
            d.原行号=行.行号;
            d.原文起始标量=行.起点;
            d.原文结束标量=行.终点;
            d.释义原文=p.释义原文;
            d.规范化释义=p.规范化释义;
            d.诊断=p.诊断;
            if (p.结构) {
                d.状态=新词典语言理解状态::已识别结构;
                d.结构编号=static_cast<std::int64_t>(*p.结构);
            }
            for (const auto& 段:p.词段组) d.词段组.push_back(转段(段));
            if (p.中心词) d.中心词=转段(*p.中心词);
            if (p.修饰起始标量) d.修饰起始标量=static_cast<std::int64_t>(*p.修饰起始标量);
            if (p.修饰结束标量) d.修饰结束标量=static_cast<std::int64_t>(*p.修饰结束标量);
            v.概念解读=解读(p.中心词);
            d.词条N=v.概念解读.依据词条N;
            行组.push_back(std::move(v));
        }
        查停();
        if (const auto old=执行.语言.读取词典语言材料组(Q.节点)) {
            核(old->行组.size()==行组.size(),"dictionary root line count changed");
            for (std::size_t i=0;i<行组.size();++i) {
                行组[i].定义.词条N=old->行组[i].定义.词条N;
                行组[i].概念解读=old->行组[i].概念解读;
            }
        }
        const auto G=执行.语言.发表词典语言行组(Q.节点,语言场景,行组);
        const auto 回=执行.语言.读取词典语言材料组(Q.节点);
        核(回 && 回->节点==G && 回->材料Q==Q.节点 && 回->来源场景==语言场景
            && 回->行组.size()==行组.size(),"dictionary group mismatch");
        for (std::size_t i=0;i<行组.size();++i)
            核(回->行组[i].定义==行组[i].定义 && 回->行组[i].概念解读==行组[i].概念解读,
                "dictionary line mismatch");
        被动学习(层,W,&*回);
#ifdef HY_EGO_DEBUG_LOG_WORKER_EXECUTION
        (void)调试日志<调试切片::WORKER_EXECUTION>(L"查词典",L"语言场景独读",[&] {
            return L"A="+std::to_wstring(A.值)+L" W="+std::to_wstring(W.值)+L" Q="+std::to_wstring(Q.节点.值)
                +L" interaction="+std::to_wstring(交互场景.值)+L" learned="+std::to_wstring(已学习)
                +L" unresolved="+std::to_wstring(未决)+L" scene="+std::to_wstring(语言场景.值)+L" group="+std::to_wstring(G.值)
                +L" lines="+std::to_wstring(行组.size())+L" sub="+std::to_wstring(查阅数)
                +L" glossModes="+std::to_wstring(归类模式.size())+L" classifiedLines="+std::to_wstring(匹配行数)
                +L" depth="+std::to_wstring(最深)+L" loop="+std::to_wstring(回环数)
                +L" root="+std::to_wstring(根数)+L" miss="+std::to_wstring(查无数);
        });
#endif
    }

    void 执行解读(稳定编码 W) {
        const auto 场=依赖.世界.建立或取得词典来源场景(Q.节点);
        using S=新来源子场景状态;
        if (场.状态==S::前提已变化 || 场.状态==S::未建立) throw 需续接{};
        if (场.状态==S::资源失败) throw std::bad_alloc{};
        核(场.信息 && 场.信息->父场景节点==自然语言世界树根节点,"dictionary language scene missing");
        语言场景=场.信息->场景节点;
        const auto 场回=依赖.世界.读取接收来源场景(Q.节点);
        if (场回.状态==S::前提已变化) throw 需续接{};
        核(场回.信息 && 场回.信息->场景节点==语言场景 && 场回.信息->来源节点==Q.节点,
            "dictionary scene readback mismatch");
        const auto r=记录.按调用来源读取查询记录({外设场景,A.值});
        核资源(r.状态);
        核(r.状态==记录态::已完成 && r.信息 && r.信息->查询记录.值==Q.外设来源.查询记录
            && r.信息->词典说话者==说话者 && r.信息->有序义项消息.size()==Q.义项组.size()
            && r.信息->清单摘要==Q.可信批次标识 && r.信息->原始包标识==Q.原包标识
            && r.信息->查询语种==Q.查询键.源语种 && r.信息->查询词面==Q.查询键.查询词面,
            "root dictionary source mismatch");
        查停();
        auto 模式=读取词典归类模式(执行.语言,执行.词条,Q.释义语言);
        if (!模式) throw 需续接{};
        归类模式=std::move(*模式);
        std::vector<查阅层> 栈(1);
        栈.front().键={Q.查询键.源语种,Q.查询键.查询词面};
        在途.insert(栈.front().键);
        for (std::size_t i=0;i<Q.义项组.size();++i) {
            const auto& I=Q.义项组[i];
            const auto M=r.信息->有序义项消息[i];
            const auto m=记录.读取义项消息(M);
            核资源(m.状态);
            核(I.所属材料==Q.节点 && M.值==I.外设消息标识 && m.信息 && m.信息->材料==I.内容
                && m.信息->查询记录==r.信息->查询记录 && m.信息->义项顺序==i+1,"root sense mismatch");
            解析(栈.front(),M.值,I.内容);
        }
        while (!栈.empty()) {
            查停();
            auto& 层=栈.back();
            if (层.下一行<层.行组.size()) {
                const auto& 行=层.行组[层.下一行];
                if (const auto* 段=待查词段(层,行)) {
                    auto 子=取子层(层,行,*段);
                    if (已展开.contains(子.键)) 子.下一行=子.行组.size();
                    核(在途.insert(子.键).second,"duplicate active lookup");
                    栈.push_back(std::move(子));
                    最深=std::max(最深,栈.size()-1);
                } else { ++层.下一行; 层.下一段=0; }
                continue;
            }
            if (层.来源.值) 交回子层(层);
            else 交回根层(层,W);
            已展开.insert(层.键);
            在途.erase(层.键);
            栈.pop_back();
        }
    }
};
} // namespace

bool 解释本次词典材料(新词典任务执行依赖& 执行,外设词典记录类& 记录,
    const std::shared_ptr<const 离线词典数据源>& 源,const std::shared_ptr<新词典接收场景提供接口>& 接收,
    稳定编码 A,稳定编码 W,稳定编码 材料,稳定编码 外设场景,稳定编码 说话者,稳定编码 交互场景,
    const std::function<bool()>& 停止,const std::function<void()>& 根词有进展) try {
    const auto 依赖=执行.语言.取得词典解释依赖(执行.词条);
    if (!依赖) return true; // 未装配自然语言世界的材料调用不创建语言场景。
    const auto 读=执行.材料.读取材料(材料);
    if (读.状态==新词典材料操作状态::资源失败) throw std::bad_alloc{};
    核(读.状态==新词典材料操作状态::已完成 && 读.信息 && 读.信息->节点==材料,"root dictionary material missing");
    const auto& q=*读.信息;
    const auto w=执行.词条.获取词条(W);
    核(w.信息 && w.信息->语言节点==q.查询键.词条语言 && w.信息->规范化词面==q.查询键.原规范化词面
        && w.信息->规范化合同节点==q.查询键.规范化合同 && q.释义语言==执行.释义语言
        && q.外设来源.场景==外设场景.值 && q.可信批次标识==源->读取可信批次标识()
        && !q.义项组.empty(),"root dictionary word mismatch");
    解释现场 现场{执行,*依赖,记录,源,接收,停止,根词有进展,q,A,外设场景,说话者,交互场景,{}};
    const auto 起点=std::chrono::steady_clock::now();
    现场.执行解读(W);
    try {
        const auto ms=std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now()-起点).count();
        (void)记录运行日志(L"词典",L"递归解读返回",L"W="+std::to_wstring(W.值)
            +L" A="+std::to_wstring(A.值)+L" Q="+std::to_wstring(材料.值)
            +L" 子查阅="+std::to_wstring(现场.查阅数)+L" 深度="+std::to_wstring(现场.最深)
            +L" 回环="+std::to_wstring(现场.回环数)+L" 本次解读毫秒="+std::to_wstring(ms));
    } catch (...) {} // 观察不参与材料采用。
    return true;
} catch (const 需续接&) { return false; }

} // namespace 海中鱼巣

#include "../领域/结构.语言.h"
#include "../领域/结构.任务.h"
namespace 海中鱼巣 {
// 输入是语言所有者选择的实际行段路径。逐级从根 Q/i 或上一层 E 复核，
// 父 M 为来源定位值，禁止把它变成内部对外部消息的持有边。
重构_查询结果 词典本能运行服务::查递归词段(本次查阅& 次,const 重构_查词工作环境& 工,
    const 重构_语言类& 语,const 重构_查阅回执& 持,const 重构_词条键& 键,
    基础数据::稳定码 资源,std::span<const 递归定位> 路) noexcept {
    using namespace 定键内部;
    using 合=重构_世界树词典组合;
    using 码=基础数据::稳定码;
    using 阶=重构_词典接收阶段;
    return 受理<重构_查询结果>([&](重构_查询结果& 回){
        std::unique_lock 占(次.锁,std::try_to_lock);
        if(!占.owns_lock()){回.状态=判::并发冲突;return;}
        if(路.empty() || !工.包 || 次.主动作==码{} || 次.执行==码{} || 持.身份==码{} ||
           持.材料==码{} || !工.环.记录.同库(语.库_)){回.状态=判::材料缺失;return;}
        auto 根=核递归根材料(工.环,工.材,次.主动作,持.材料,资源,键,*工.包);
        if(!根.信息){static_cast<答&>(回)=std::move(根);return;}
        const auto& Q=*根.信息;
        auto 拒=[&](判 由=判::引用冲突){回.信息.reset();回.状态=由;};
        if(Q.查询记录!=持.记录 || Q.外设场景!=持.场景 || Q.释义语言!=工.释义语言 ||
           Q.原包!=工.原包)return 拒();
        auto 录=合::按调用读取(工.环,{Q.外设场景,次.主动作});
        if(!录.信息){回=std::move(录);return;}
        码 父{};
        std::set<std::pair<std::string,std::string>> 在途{{Q.语种,Q.查询词面}};
        for(const auto& 点:路){
            const auto& R=*录.信息;
            auto i=std::find_if(R.义项.begin(),R.义项.end(),[&](const auto& 行){return 行.消息==点.消息;});
            if(i==R.义项.end() || 点.行<0 || 点.起<0 || 点.止<=点.起)return 拒();
            const auto& m=i->内容;
            const std::string_view 文=m.汉语释义;
            std::size_t 首=0;
            for(std::int64_t n=0;n<点.行;++n){
                auto end=文.find('\n',首);
                if(end==文.npos)return 拒();
                首=end+1;
            }
            auto 行=文.substr(首,文.find('\n',首)-首);
            auto 词性=工.包->读取记录词性(m.记录键);
            // 只核同批词头的真实边界。语义和归类由原学习消费者另核。
            auto 解=解读词典释义行(*工.包,R.词面,行,词性,{});
            if(解.状态!=词典释义解读状态::已解读 && 解.状态!=词典释义解读状态::缺规则)return 拒(判::材料缺失);
            auto 段=std::find_if(解.词段组.begin(),解.词段组.end(),[&](const auto& t){
                return t.是词头 && t.可作正文取材 && t.起始标量==static_cast<size_t>(点.起) &&
                    t.结束标量==static_cast<size_t>(点.止);
            });
            if(段==解.词段组.end() || !在途.emplace("zh",段->规范化词面).second)return 拒();
            const auto 起=std::count_if(文.begin(),文.begin()+首,[](unsigned char x){return (x&0xc0)!=0x80;});
            if(父==码{})父=Q.义项.at(i-R.义项.begin()).身份;
            重构_递归词段 定{次.主动作,Q.身份,父,Q.释义语言,点.消息,点.行,起,点.起,点.止,段->规范化词面};
            基础数据::变化组 联;
            码 E{};
            if(!语.办递归来源(定,E,联,回,true))return;
            父=E;
            录=合::接收(次.子批[E],工.环,工.值,{Q.外设场景,E},"zh",定.词面,Q.批次,Q.原包,工.包);
            if(!录.信息){回=std::move(录);return;}
            for(int j=0;j<2 && 录.信息->续接 && (录.信息->续接->阶段==阶::接收已发表 ||
                录.信息->续接->阶段==阶::动态已建立);++j){
                录=合::续接(工.环,工.加工,录.信息->身份);
                if(!录.信息){回=std::move(录);return;}
            }
            if(录.信息->续接 && 录.信息->续接->阶段!=阶::场景已挂接 &&
               录.信息->续接->阶段!=阶::无需动态)return 拒(判::前提变化);
        }
        回=std::move(录);
    });
}
}
