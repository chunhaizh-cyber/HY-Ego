#include "验证.先天句型.内部.h"
#include "领域/语言.方向称名.h"
#include "领域/语言.方向答语.h"
#include "业务/自检.限定I64需求目标.h"
#include "业务/初始化.表达组织知识.h"
#include "领域/世界挂接.全局根.h"
#include "装配.网页外设.h"
#include "业务/内部治理.先天因果初始化服务.h"
#include "领域/数据服务.词典材料类.h"
#include "领域/新_本能函数管理类.h"
#include "领域/本能交互.运行接口.h"
#include "领域/新_方法参数场景.h"
#include "领域/新_动态类.h"
#include "领域/概念_存在类.h"
#include "业务/服务值结算.本能运行服务.h"
#include "业务/服务对象.本能运行服务.h"
#include "业务/词典.本能运行服务.h"
#include "业务/词条归类.本能运行服务.h"
#include "适配/词典.离线数据源.h"
#include "业务/服务需求.本能运行服务.h"
#include "业务/字段询问.语言服务.h"
#include "业务/字段询问.本能运行服务.h"
#include "适配/适配器.UTC时钟.h"
#include "业务/进入场景.本能运行服务.h"
#include "业务/语言分界.本能运行服务.h"
#include "业务/模拟任务需求来源.服务.h"
#include "业务/方法问题学习.服务.h"
#include "业务/服务对象需求.发布服务.h"
#include "业务/动作概念.方法投影服务.h"
#include "业务/因果.任务筹办服务.h"
#include "领域/新_模拟世界类.h"
#include "核心/日志系统.h"
#include "核心/容错检查.h"
#include "界面/宿主.网页对话.h"
#include "业务/新_世界树类.h"
#include "业务/新_外设世界树类.h"
#include "业务/解释.基础语言.h"
#include "业务/表达.组织.h"
#include "业务/转换.语言场景基础.h"
#include "业务/转换.语言场景共同.h"
#include "业务/内部治理.世界.h"
#include "业务/接收需求认知.服务.h"
#include "业务/服务要求.结构化.h"
#include "业务/信息参数.读取服务.h"
#include "业务/模拟学习.服务.h"
#include "领域/关系概念类.h"
#include "领域/关系处理服务.h"
#include "领域/新_方法类.h"
#include "领域/新_本能函数集.h"
#include "领域/新_需求类.h"
#include "领域/新_自然语言世界树类.h"
#include "领域/语言含义图.数据.h"
#include "领域/语言分界.数据.h"
#include <algorithm>
#include <array>
#include <charconv>
#include <chrono>
#include <cstdio>
#include <initializer_list>
#include "领域/学习.需求治理.h"
#include "领域/任务.学习来源.h"
#include <limits>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace 海中鱼巣::句型隔离验收内部 {

std::optional<std::array<隔离有源需求,2>> 准备隔离有源需求对(
    const 已装配句型夹具借用* 当前, const 普通应用装配结果& 装配,
    const 新场景成员建立结果& 值体, const 新场景成员建立结果& 非部分, 稳定编码 ft,
    bool (*核)(bool, const char*)) {
    auto& 服务=当前->世界事实;
    auto& 需求=当前->需求服务;
    auto& 外设=当前->外设世界树;
    if (!当前->中文语言节点 || !装配.世界树 || !装配.世界树->世界树根场景
        || !装配.自我 || !装配.自我->自我存在 || !值体.存在节点 || !非部分.存在节点) return {};
    const auto 宿主=*值体.存在节点, 非=*非部分.存在节点;
    const auto 建陈述专名 = [&](const auto& 对象,const char* 文面) {
        const auto 词条 = 服务.词服务.建立或取得词条({*当前->中文语言节点,
            严格UTF8字节精确规范化合同节点,文面,std::nullopt});
        return 对象.专属存在概念节点 && 词条.词条节点
            && 服务.名称关系服务.建立或取得名称关系(
                *对象.专属存在概念节点,*词条.词条节点).名称关系节点.has_value();
    };
    const auto 读入站类型名 = [&] {
        return 语言场景转换内部::读取概念当前名称完整(ft,*当前->中文语言节点,
            服务.词服务,服务.名称关系服务,服务.存在概念服务,服务.特征概念服务);
    };
    const auto 入站类型名=读入站类型名();
    if (!核(建陈述专名(值体,"隔离取值实物") && 建陈述专名(非部分,"隔离陈述异物")
        && 入站类型名.状态==语言场景转换内部::读取状态::已完成
        && 入站类型名.完整普通名称材料组.size()==1
        && !入站类型名.完整普通名称材料组.front().词条.规范化词面.empty(),
        "independent formal object and feature names for received demands")) return {};
    const auto 含类型正文 = [&](std::string_view 主体,std::string_view 余文) {
        return std::string(主体)+"的"+入站类型名.完整普通名称材料组.front().词条.规范化词面+std::string(余文);
    };
    constexpr std::string_view 生产会话="isolated-relation-production-inbound", 生产窗口="inbound-only";
    const auto 生产窗口定位=外设.建立或取得对话框场景(生产会话,生产窗口);
    const auto 生产确认=外设.明确确认本次网页交互(生产会话,生产窗口);
    const auto 生产来源=外设.读取已确认临时场景来源(生产会话,生产窗口);
    if (!核(生产窗口定位.定位 && 生产确认.状态==新外设事实状态::已完成
        && 生产来源.确认.场景 && 生产来源.确认.窗口 && 生产来源.确认.确认
        && 生产来源.本窗外设对端,"production inbound actual window and confirmation")) return {};
    const auto 生产临时=当前->世界树.采用已确认临时交互场景({*生产来源.确认.场景,
        *生产来源.确认.窗口,*生产来源.确认.确认,*生产来源.本窗外设对端});
    if (!核(生产临时.状态==新场景范围成员读取状态::已完成 && 生产临时.信息
        && 生产临时.信息->自我==*装配.自我->自我存在,"production inbound adopted window")) return {};
    当前->接收认知.装配本窗认知(当前->世界树);
    const auto 生产语境=当前->接收认知.登记会话语境({std::string(生产会话),std::nullopt,
        *装配.世界树->世界树根场景,*当前->中文语言节点,*装配.自我->自我存在});
    if (!核(生产语境==接收认知语境接纳状态::已登记,"production inbound registered scope")) return {};
    struct 封存 final {
        接收需求认知服务& 服务;
        std::string_view 会话;
        ~封存() { 服务.封存会话(会话); }
    } 收尾{当前->接收认知,生产会话};
    const auto 真实仅特征D=[&](std::string_view 对象,std::uint64_t 序,稳定编码 E)
        -> std::optional<隔离有源需求> {
        const auto 文本=std::string("我需要调整")+含类型正文(对象,"。");
        const auto 时间=std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        if (外设.更新接收(*生产窗口定位.定位,序,文本,
            {新状态时间语义::实例绝对UTC,时间+1'000'000})!=新外设事实状态::已完成) return {};
        const auto 消息=外设.查找消息({std::string(生产会话),std::string(生产窗口),新外设消息方向::接收,序});
        if (!消息 || 消息->UTF8正文!=文本) return {};
        const auto 角色=服务.语言服务.读取正式消息角色(消息->消息节点,新外设消息方向::接收);
        if (角色.状态!=新接收指代调用状态::已完成 || !角色.信息 || !角色.信息->事实
            || !角色.信息->说话者 || !角色.信息->受话者
            || *角色.信息->说话者==*角色.信息->受话者) return {};
        const auto 观察=当前->接收认知.推进一次({});
        if (!观察 || 观察->M!=消息->消息节点 || 观察->阶段!=接收需求认知阶段::已读回
            || !观察->U || !观察->D || !观察->需求来源
            || 观察->需求来源->接收消息节点!=消息->消息节点) {
            if (观察) std::printf("REL-B060-1 PRECONDITION phase=%u same-message=%u U=%u D=%u source=%u reason=%s\n",
                static_cast<unsigned>(观察->阶段), static_cast<unsigned>(观察->M==消息->消息节点),
                static_cast<unsigned>(观察->U.has_value()), static_cast<unsigned>(观察->D.has_value()),
                static_cast<unsigned>(观察->需求来源.has_value()), 观察->原因.c_str());
            return {};
        }
        const 新接收认知来源 来{*观察->需求来源,*观察->U};
        const auto D=需求.查询接收认知来源需求(来,服务.语言服务,服务.特征服务);
        if (D.状态!=新需求操作状态::已找到 || !D.信息 || D.信息->节点!=*观察->D
            || D.信息->首次接收认知来源!=std::optional{来} || D.完整保护.empty()
            || D.信息->需求主体存在节点!=*角色.信息->说话者
            || D.信息->信息完善阶段!=新需求信息完善阶段::待完善
            || !D.信息->已知目标 || D.信息->已知目标->目标形式 || D.信息->已知目标->目标存在节点!=E
            || D.信息->已知目标->目标特征类型概念节点!=ft) return {};
        return 隔离有源需求{D.信息->节点,来};
    };
    const auto 首D=真实仅特征D("隔离取值实物",3,宿主);
    const auto 次D=真实仅特征D("隔离陈述异物",4,非);
    if (!核(首D && 次D && 首D->D!=次D->D && 首D->来源!=次D->来源,
        "B060-1 genuine and independently read original demand sources")) {
        return {};
    }
    std::printf("REL-B060-1-PRECONDITION PASS D=%llu U=%llu M=%llu secondD=%llu\n",
        static_cast<unsigned long long>(首D->D.值),
        static_cast<unsigned long long>(首D->来源.采用含义节点.值),
        static_cast<unsigned long long>(首D->来源.键.接收消息节点.值),
        static_cast<unsigned long long>(次D->D.值));
    return std::array{*首D,*次D};
}

std::optional<bool> 验证句型语言路径(
    const 已装配句型夹具借用* 当前, const 普通应用装配结果& 装配,
    关系概念类& 所有者, 关系处理服务& 关系,
    const 新场景成员建立结果& 整体, const 新场景成员建立结果& 部分,
    const 新场景成员建立结果& 非部分, const 新场景成员建立结果& 值体,
    std::optional<稳定编码> 直接上位概念,
    稳定编码 E, 稳定编码 部, 稳定编码 非, 稳定编码 宿主,
    稳定编码 ft, 稳定编码 单位, 稳定编码 人, const 统一关系带单位I64& V,
    bool (*核)(bool, const char*),
    const std::function<std::optional<新外设消息信息>(std::string_view, std::string_view, std::uint64_t)>& 建消息,
    std::uint64_t 语言定向, bool 定向B003主张, bool 定向B003接收, bool 定向B003出站, bool 定向有源需求准备, bool 定向多句型, std::string_view 单关系验收) {
    if (定向有源需求准备) return 准备隔离有源需求对(当前,装配,值体,非部分,ft,核).has_value();
    using RS = 统一关系状态;
    using U = 新表达用途;
    auto& 服务 = 当前->世界事实;
    auto& 需求 = 当前->需求服务;
    auto& 外设 = 当前->外设世界树;
    const bool 角色组=单关系验收=="knowledge-roles";
    const bool 宿主组=单关系验收=="knowledge-hosts";
    const bool 后半组=单关系验收=="knowledge-measure-predicate-tail";
    const bool 数量谓语=后半组 || 单关系验收=="knowledge-measure-predicate";
    if (宿主组 || 角色组 || 数量谓语 || 单关系验收=="knowledge-measure" || 单关系验收=="knowledge-grammar") {
        const bool 语序形态=单关系验收=="knowledge-grammar";
        using K=新语言知识状态;
        using C=新语言知识角色类别;
        using I=新指称类别;
        using S=表达模式匹配状态;
        if (!当前->中文语言节点) return false;
        auto& 语言=服务.语言服务;
        const auto 中文=*当前->中文语言节点;
        const auto 语法=语言.枚举全部语法规则(中文);
        if (!核(语法.状态==K::已完成 && !语法.完整保护.empty(),"quantity grammar")) return false;
        std::map<std::string,稳定编码> 规则;
        std::set<稳定编码> 新项;
        auto 声明=读取隔离计量种子();
        std::erase_if(声明,[&](const auto& x){return x[0].starts_with("NL-V04-")!=数量谓语;});
        for (const auto& a:语法.信息组) {
            if (!规则.emplace(a.定义.编号,a.节点).second) return false;
            const auto 前缀=宿主组 ? "NL-HOST-" : 角色组 ? "NL-ROLE-" : (语序形态 ? "NL-SCOPE-" : "NL-QTY-");
            if (数量谓语 ? std::ranges::none_of(声明,[&](const auto& x){return x[0]==a.定义.编号;})
                         : !a.定义.编号.starts_with(前缀)) continue;
            const auto r=语言.获取语法规则(a.节点);
            if (!核(r.状态==K::已完成 && r.信息 && r.信息->语言节点==中文 && r.信息->节点==a.节点
                && r.信息->种子版本=="zh-base-grammar-v1" && r.信息->来源==新语言结构来源种类::种子
                && r.信息->定义==a.定义 && !a.定义.条件.empty() && !a.定义.结果文本.empty()
                && (宿主组 || 角色组 || (语序形态 ? (a.定义.种类==新语言语法种类::语序 || a.定义.种类==新语言语法种类::形态)
                              : a.定义.种类==新语言语法种类::一致))
                && 新项.insert(a.节点).second,"quantity owner")) return false;
            const auto& d=r.信息->定义;
            if (宿主组 || 语序形态 || 角色组) {
                const char* 类别="form";
                if (d.种类==新语言语法种类::一致) 类别="agreement";
                if (d.种类==新语言语法种类::语序) 类别="order";
                std::printf("SCOPE %s %llu %llu %s %s %s\n",d.编号.c_str(),中文.值,a.节点.值,
                    类别,d.条件.c_str(),d.结果文本.c_str());
            }
            else std::printf("QTY %s %llu %llu %s %s\n",d.编号.c_str(),中文.值,a.节点.值,d.条件.c_str(),d.结果文本.c_str());
        }
        if (宿主组) return 核(新项.size()==380,"host grammar inventory");
        if (角色组) return 核(新项.size()==100,"role grammar inventory");
        if (语序形态) return 核(新项.size()==131,"order and form definition scope");
        const auto 组=语言.枚举全部表达模式(中文,服务.词服务,true);
        std::vector<正式含义模式视图> 范围;
        新语言结构概念结果 结构;
        新语言表达模式结果 模式;
        if (组.状态!=K::已完成) return false;
        for (const auto& a:组.信息组) if (a.定义.模式标识==(数量谓语 ? "实例取值.数量谓语" : "实例取值.量值陈述")) {
            if (!范围.empty()) return false;
            模式=语言.获取表达模式(a.节点,服务.词服务);
            结构=语言.获取结构概念(a.结构概念节点);
            if (!核(模式.状态==K::已完成 && 模式.信息 && 模式.信息->定义==a.定义
                && !模式.完整保护.empty() && 模式.信息->结构概念节点==a.结构概念节点
                && 结构.状态==K::已完成 && 结构.信息 && !结构.完整保护.empty()
                && 结构.信息->定义.含义网模板.has_value(),"measure owners")) return false;
            const auto 句型=读取单关系句型对应(*模式.信息,结构);
            if (!核(句型.状态==RS::已读取 && 句型.项组.size()==1 && !句型.句型读据.empty(),"measure schema")) return false;
            const auto& d=结构.信息->定义;
            范围.push_back({*模式.信息,*d.含义网模板,d.含义角色组,false,true,识别正式句号闭合句组(*模式.信息,d)});
            std::printf("MEASURE schema=%llu mode=%llu\n",a.结构概念节点.值,a.节点.值);
        }
        if (!核(范围.size()==1,"measure scope")) return false;
        std::uint64_t 序=300;
        std::map<std::pair<std::string,std::string>,稳定编码> 口径组;
        std::set<稳定编码> 计量组;
        std::set<std::string> 来源;
        size_t 未消歧{},双向{};
        if (数量谓语 && !核(新项.size()==5 && 声明.size()==32,"predicate inventory")) return false;
        for (const auto& [k,w,o,u]:声明) {
            const auto n=static_cast<std::int64_t>(++序-300);
            if (后半组 && n<=16) continue;
            const auto 文=std::to_string(n)+w;
            const auto 量=语言.读取显式带单位I64(中文,文,服务.词服务);
            const auto 名词=服务.词服务.按规范化词面查询保护(中文,严格UTF8字节精确规范化合同节点,w);
            if (!核(规则.contains(k) && 名词.信息 && !名词.完整保护.empty(),"measure word")) return false;
            auto 保护=名词.完整保护;
            const auto 候选=语言.读取量词候选保护(中文,名词.信息->节点,保护,o);
            if (!核(候选.匹配节点.has_value(),"measure context")) return false;
            const auto id=*候选.匹配节点;
            if (!核(候选.状态==K::已完成 && 候选.匹配节点==id
                && 服务.特征概念服务.读取计量依据保护(id,保护,o,u)==基础结构操作状态::已完成
                && 全局基础数据集.核验联合节点预期(保护)==基础节点组追加状态::已完成,"measure evidence")) return false;
            if (口径组.emplace(std::pair{o,u},id).second!=计量组.insert(id).second || 口径组.at({o,u})!=id)
                return 核(false,"measure identity");
            来源.insert(k);
            if (数量谓语) {
                const auto 逆=语言.选取计量名称(中文,id,o);
                const auto 裸=语言.读取量词候选保护(中文,名词.信息->节点,保护);
                const auto 错=语言.读取量词候选保护(中文,名词.信息->节点,保护,"温度");
                if (!核(逆.匹配节点==名词.信息->节点 && 裸.状态==K::已完成
                    && 错.状态==K::未找到 && !错.匹配节点,"measure context bounds")) return false;
                if (裸.候选.size()>1) {
                    if (!核(!裸.匹配节点 && 量.状态==新语言分界工程状态::未找到 && !量.信息,"ambiguous measure")) return false;
                    std::printf("CONTEXT %s %s grammar=%llu word=%llu unit=%llu host=%s unresolved=%zu\n",
                        k.c_str(),w.c_str(),规则.at(k).值,名词.信息->节点.值,id.值,o.c_str(),裸.候选.size());
                    ++未消歧;
                    continue;
                }
            }
            if (!核(量.状态==新语言分界工程状态::已完成 && 量.信息 && 量.信息->值==n && !量.信息->保护.empty()
                && 量.信息->单位==id && 量.信息->词条==名词.信息->节点,"actual measure")) return false;
            const std::string 主项=数量谓语 ? o+"的数量" : "该项数量";
            const std::string 前文=主项+(数量谓语 ? "，" : "为");
            特征概念定义 d;
            d.材料类型=特征概念材料物理类型::I64标量;
            d.值域=std::vector<特征概念I64闭区间>{{0,100}};
            d.单位=id;
            const auto fc=服务.特征概念服务.建立或取得特征概念强类型(d,服务.特征值服务);
            if (!核(fc.状态==特征概念规则状态::已完成 && fc.概念节点,"measure host definition")) return false;
            const auto c=*fc.概念节点;
            const auto f=服务.存在服务.添加无当前值特征(E,c).特征节点;
            const auto 读域=服务.特征概念服务.获取特征概念(c);
            if (!核(f && 读域 && 读域->单位==id && 读域->值域==d.值域,"measure host")) return false;
            // 隔离上下文只给出合法宿主及其指称。量值从实际片段取得，成文按概念反取名称。
            const auto 读=[&](const 新语言结构含义角色& r,std::optional<std::string_view> s,
                std::span<const 新含义原文范围> span)->std::optional<正式强类型角色取材>{
                if (!s || span.size()!=1) return {};
                if (r.参数角色!=新语言知识参数角色::特征值) {
                    if (*s!=主项) return {};
                    return 正式强类型角色取材{C::特征实例,新绑定指称{I::特征,*f,{}},{span.front()}};
                }
                const auto x=语言.读取显式带单位I64(中文,*s,服务.词服务);
                if (x.状态!=新语言分界工程状态::已完成 || !x.信息 || x.信息->保护.empty()
                    || x.信息->单位!=读域->单位) return {};
                return 正式强类型角色取材{C::I64标量,新类型化表达值{c,x.信息->单位,x.信息->值},{span.front()}};
            };
            const auto 写=[&](const 新语言结构含义角色&,const 正式成文角色材料& arg)->std::optional<std::string>{
                const auto* v=std::get_if<新表达指称>(&arg);
                if (!v) return {};
                if (const auto* b=std::get_if<新绑定指称>(v); b && b->类别==I::特征 && b->节点==*f) return 主项;
                const auto* x=std::get_if<新类型化表达值>(v);
                if (!x || x->类型!=c || x->单位!=读域->单位) return {};
                const auto 名=语言.选取计量名称(中文,x->单位);
                if (名.状态!=K::已完成 || !名.匹配节点) return {};
                const auto 词=服务.词服务.获取词条(*名.匹配节点);
                if (!词.信息) return {};
                return std::to_string(std::get<std::int64_t>(x->准确值))+词.信息->规范化词面;
            };
            const auto 消息=建消息("first",前文+文+"。",序);
            if (!消息) return false;
            const auto 场景=当前->自然语言世界树.建立或取得接收来源场景(消息->消息节点);
            if (!场景.信息) return false;
            const auto parse=[&](std::string_view t){return 解释正式含义网文本(t,范围,读,场景.信息->场景节点,&关系);};
            const auto r=parse(消息->UTF8正文);
            if (!核(r.状态==S::已完成 && r.候选组.size()==1 && !r.候选组.front().关系读据.empty(),"measure parse")) return false;
            const auto& 网=r.候选组.front().含义网;
            if (!核(网.内容项组.size()==1 && 网.顶层项组.size()==1 && 网.顶层项组.front().表达用途==U::陈述,"measure assertion")) return false;
            const auto* g=std::get_if<新关系含义单元>(&网.内容项组.front().内容);
            if (!核(g && g->参数组.size()==2 && g->参数组[0].取值==新表达指称{新绑定指称{I::特征,*f,{}}}
                && g->参数组[1].取值==新表达指称{新类型化表达值{c,id,n}},"measure roles")) return false;
            const auto out=按正式含义模板成文并回读(网,范围,写,parse);
            if (!核(out.状态==S::已完成 && out.独立回读 && 正式含义语义等价(网,out.独立回读->含义网),"measure equivalence")) return false;
            const auto 误=parse(前文+"5摄氏度。");
            if (!核(误.候选组.empty(),"wrong unit accepted")) return false;
            if (数量谓语 && !核(out.正文==消息->UTF8正文 && parse(前文+std::to_string(n)+"。").候选组.empty()
                && parse(文+"，"+主项+"。").候选组.empty() && parse(前文+"。").候选组.empty(),"predicate boundaries")) return false;
            ++双向;
            std::printf("MEASURE %s %s grammar=%llu word=%llu unit=%llu F=%llu C=%llu R=%llu M=%llu n=%lld out=%s\n",
                k.c_str(),w.c_str(),规则.at(k).值,量.信息->词条.值,id.值,f->值,c.值,g->定义.值,消息->消息节点.值,n,out.正文.c_str());
        }
        if (数量谓语) {
            std::printf("PREDICATE scope=%zu names=%zu concepts=%zu sources=%zu context=%zu roundtrip=%zu\n",
                范围.size(),声明.size(),计量组.size(),来源.size(),未消歧,双向);
            if (后半组) return 核(来源.size()==3 && 计量组.size()==16 && 未消歧==1 && 双向==15,"predicate tail coverage");
            return 核(来源.size()==5 && 计量组.size()==32 && 未消歧==2 && 双向==30,"predicate coverage");
        }
        return 核(新项.size()==41 && 声明.size()==36 && 计量组.size()==35 && 来源.size()==29,"quantity coverage");
    }
    if (单关系验收=="knowledge-agreement") {
        using K=新语言知识状态;
        if (!当前->中文语言节点) return false;
        const auto 中文=*当前->中文语言节点;
        auto& 语言=服务.语言服务;
        const auto 组=语言.枚举全部语法规则(中文);
        if (!核(组.状态==K::已完成 && !组.完整保护.empty(),"agreement catalogue")) return false;
        std::set<稳定编码> 节点;
        std::set<std::string> 编号;
        for (const auto& r:组.信息组) {
            if (!r.定义.编号.starts_with("NL-AGR-")) continue;
            const auto x=语言.获取语法规则(r.节点);
            if (!核(有效(r.节点) && 节点.insert(r.节点).second && 编号.insert(r.定义.编号).second
                && x.状态==K::已完成 && x.信息 && x.信息->节点==r.节点 && x.信息->语言节点==中文
                && x.信息->来源==新语言结构来源种类::种子 && x.信息->种子版本=="zh-base-grammar-v1"
                && x.信息->定义==r.定义 && r.定义.种类==新语言语法种类::一致
                && !r.定义.条件.empty() && !r.定义.结果文本.empty(),"agreement owner read")) return false;
            const auto& d=x.信息->定义;
            std::printf("AGR %s %llu %llu %s %s\n",d.编号.c_str(),中文.值,x.信息->节点.值,
                d.条件.c_str(),d.结果文本.c_str());
        }
        return 核(编号.size()==31,"agreement scope");
    }
    const bool 改述组=单关系验收=="knowledge-reformulate";
    const bool 篇章组=单关系验收=="knowledge-discourse" || 单关系验收=="knowledge-cross"
        || 单关系验收=="knowledge-ground";
    const bool 分配域=单关系验收=="knowledge-distributed-domain";
    const bool 限域组=分配域 || 单关系验收=="knowledge-quantified";
    const bool 语序组=单关系验收=="knowledge-confirmation-order";
    const bool 认知问组=单关系验收=="knowledge-cognitive-truth";
    const bool 确认组=认知问组 || 语序组 || 单关系验收=="knowledge-confirmation";
    const bool 后置问=单关系验收=="knowledge-focus-order";
    const bool 人项组=后置问 || 单关系验收=="knowledge-question-slots";
    const bool 同源填问=单关系验收=="knowledge-typed-source";
    const bool 量问组=同源填问 || 单关系验收=="knowledge-written-reference" || 单关系验收=="knowledge-order-measure";
    const bool 缺序组=单关系验收=="knowledge-order-gaps";
    const bool 列项组=单关系验收=="knowledge-parallel-lists";
    const bool 极性组=单关系验收=="knowledge-parallel-signs";
    const bool 分布组=单关系验收=="knowledge-word-roles";
    const bool 并项追加=单关系验收=="knowledge-additive-predicates";
    const bool 同主补述=单关系验收=="knowledge-supplement-classes";
    const bool 同主并举=单关系验收=="knowledge-coordinate-classes";
    const bool 同级组=单关系验收=="knowledge-coordinate-peer" || 并项追加 || 同主补述 || 同主并举;
    const bool 名项组=同级组 || 分布组 || 单关系验收=="knowledge-parallel-nouns";
    const bool 单项复核=单关系验收=="knowledge-sibling-unique";
    const bool 续否组=单项复核 || 单关系验收=="knowledge-sibling-scopes";
    const bool 共类组=续否组 || 列项组 || 极性组 || 名项组 || 单关系验收=="knowledge-paired-classes"
        || 单关系验收=="knowledge-also-classes"
        || 单关系验收=="knowledge-base-classes"
        || 单关系验收=="knowledge-extra-classes";
    const bool 选问组=单关系验收=="knowledge-choice-source";
    const bool 问句组=选问组 || 量问组 || 人项组 || 确认组;
    const bool 动宾组=单关系验收=="knowledge-event-object";
    const bool 事件否定组=单关系验收=="knowledge-event-negated-object";
    const bool 单谓组=动宾组 || 事件否定组 || 单关系验收=="knowledge-host-aspect" || 单关系验收=="knowledge-host-valency";
    const bool 并举组=单关系验收=="knowledge-parallel-clauses";
    const bool 双动先后=单关系验收=="knowledge-shared-order";
    const bool 双动组合=单关系验收=="knowledge-shared-pairs";
    const bool 双目标组=双动组合 || 单关系验收=="knowledge-parallel-actions" || 单关系验收=="knowledge-parallel-continuation";
    const bool 参照序=单关系验收=="knowledge-reference-order";
    const bool 前置动=单关系验收=="knowledge-event-reference";
    const bool 触发动=单关系验收=="knowledge-event-triggers";
    const bool 转折动=单关系验收=="knowledge-event-orientation";
    const bool 追加组=单关系验收=="knowledge-supplement";
    const bool 前据组=单关系验收=="knowledge-premises";
    const bool 嵌套组=单关系验收=="knowledge-nested-summary";
    const bool 行为条件=单关系验收=="knowledge-event-condition";
    const bool 双否条件=单关系验收=="knowledge-dual-negation";
    const bool 目的参照=单关系验收=="knowledge-purpose-reference";
    const bool 省才=单关系验收=="knowledge-necessary-elided";
    const bool 限制动作=单关系验收=="knowledge-necessary-event" || 省才;
    const bool 动作组=限制动作 || 目的参照 || 行为条件 || 单关系验收=="knowledge-event-reason" || 前置动 || 触发动 || 转折动 || 双目标组 || 单谓组 || 单关系验收=="knowledge-event-scope" || 单关系验收=="knowledge-event-sequence"
        || 单关系验收=="knowledge-event-purpose" || 单关系验收=="knowledge-event-polarity"
        || 单关系验收=="knowledge-event-contrast";
    const bool 续分句=单关系验收=="knowledge-clause-tail";
    const bool 分句序=续分句 || 单关系验收=="knowledge-clause-order";
    const bool 前复=单关系验收=="knowledge-inner-first";
    const bool 层序=前复 || 单关系验收=="knowledge-outer-first";
    const bool 先后组=分句序 || 参照序 || 双动先后 || 单关系验收=="knowledge-role-order";
    const bool 书面追加复核=单关系验收=="knowledge-conditional-addition";
    const bool 次序主张=单关系验收=="knowledge-order-claims";
    const bool 总括组=单关系验收=="knowledge-synthesis";
    const bool 复句组=双否条件 || 共类组 || 层序 || 追加组 || 前据组 || 嵌套组 || 缺序组 || 先后组 || 次序主张 || 总括组 || 并举组 || 单关系验收=="knowledge-conditional-addition" || 单关系验收=="knowledge-necessary-order" || 单关系验收=="knowledge-condition-binding" || 动作组 || 限域组 || 单关系验收=="knowledge-concession"
        || 单关系验收=="knowledge-explanation"
        || 单关系验收=="knowledge-exception"
        || 单关系验收=="knowledge-premise"
        || 单关系验收=="knowledge-counter" || 单关系验收=="knowledge-sufficiency" || 单关系验收=="knowledge-protasis";
    const bool 知态组别=单关系验收=="knowledge-cognition-scope";
    const bool 来源组=单关系验收=="knowledge-source-base" || 单关系验收=="knowledge-source-know" || 单关系验收=="knowledge-source-understand";
    const bool 定中量述=单关系验收=="knowledge-measure-attribution";
    const bool 量述组=定中量述 || 单关系验收=="knowledge-quantity-statement";
    if (量述组 || 来源组 || 知态组别 || 问句组 || 复句组 || 篇章组 || 改述组 || 单关系验收=="knowledge-intake" || 单关系验收=="knowledge-proof" || 单关系验收=="knowledge-follow" || 单关系验收=="knowledge-cause") {
        using AS=新语言含义采用状态;
        using K=新语言知识状态;
        auto& 语言=服务.语言服务;
        const auto lang=*当前->中文语言节点;
        if (!核(当前->人类存在概念节点 && 装配.世界树->世界树根场景 && 装配.自我->自我存在,"intake identities")) return false;
        const auto 正式现实根=*装配.世界树->世界树根场景;
        std::vector<稳定编码> 取类;
        稳定编码 别类{},末类{};
        const auto 建名=[&](const char* 名,int 量=23) -> std::optional<稳定编码> {
            const auto 对象=服务.场景服务.建立成员存在(正式现实根,{{},{{ft,量}}},新状态强时间{新状态时间语义::实例绝对UTC,1});
            const auto t=服务.词服务.建立或取得词条({lang,严格UTF8字节精确规范化合同节点,名,std::nullopt});
            if (!对象.专属存在概念节点 || !t.词条节点
                || !服务.名称关系服务.建立或取得名称关系(*对象.专属存在概念节点,*t.词条节点).名称关系节点) return {};
            if (选问组 || 共类组) 取类.push_back(*对象.专属存在概念节点);
            return 对象.存在节点;
        };
        const auto 甲=建名(分布组 ? "和":"隔离甲员"),乙=建名("隔离乙员");
        if (!核(甲 && 乙 && 甲!=乙,"ordinary formal names")) return false;
        const auto 丙=来源组 ? 建名("隔离丙员"):std::optional<稳定编码>{};
        if (来源组 && (!丙 || 丙==甲 || 丙==乙)) return false;
        if (选问组 || 共类组) {
            const auto 类=服务.存在概念服务.抽象共同存在概念({取类.at(0),取类.at(1)});
            if (!类.抽象概念节点 || *类.抽象概念节点==*当前->人类存在概念节点) return false;
            别类=*类.抽象概念节点;
            const auto 定义=服务.存在概念服务.读取普通存在概念定义保护(别类);
            const auto 词=服务.词服务.建立或取得词条({lang,严格UTF8字节精确规范化合同节点,"隔离试验类",std::nullopt});
            if (!定义.信息 || 定义.完整保护组.empty() || 定义.信息->种类!=存在概念种类::抽象
                || !词.词条节点 || !服务.名称关系服务.建立或取得名称关系(别类,*词.词条节点).名称关系节点) return false;
            if (列项组) {
                if (!建名("隔离丙员",24) || !建名("隔离丁员",24)) return false;
                const auto 类三=服务.存在概念服务.抽象共同存在概念({取类.at(2),取类.at(3)});
                if (!类三.抽象概念节点) return false;
                末类=*类三.抽象概念节点;
                const auto 第三定义=服务.存在概念服务.读取普通存在概念定义保护(末类);
                const auto 第三名=服务.词服务.建立或取得词条({lang,严格UTF8字节精确规范化合同节点,"隔离归类项",std::nullopt});
                if (!核(末类!=别类 && 末类!=*当前->人类存在概念节点 && 第三定义.信息
                    && !第三定义.完整保护组.empty() && 第三定义.信息->种类==存在概念种类::抽象
                    && 第三名.词条节点 && 服务.名称关系服务.建立或取得名称关系(末类,*第三名.词条节点).名称关系节点,
                    "third independent category")) return false;
            }
        }
        constexpr std::string_view 会话="isolated-knowledge-intake",窗口="speaker";
        const auto 窗=外设.建立或取得对话框场景(会话,窗口);
        const auto 确=外设.明确确认本次网页交互(会话,窗口);
        const auto 来源=外设.读取已确认临时场景来源(会话,窗口);
        if (!窗.定位 || 确.状态!=新外设事实状态::已完成 || !来源.确认.场景
            || !来源.确认.窗口 || !来源.确认.确认 || !来源.本窗外设对端) return false;
        const auto 临时=当前->世界树.采用已确认临时交互场景({*来源.确认.场景,*来源.确认.窗口,
            *来源.确认.确认,*来源.本窗外设对端});
        if (临时.状态!=新场景范围成员读取状态::已完成 || !临时.信息
            || 临时.信息->自我!=*装配.自我->自我存在) return false;
        当前->接收认知.装配本窗认知(当前->世界树);
        const auto 语境=当前->接收认知.登记会话语境({std::string(会话),std::nullopt,
            正式现实根,lang,*装配.自我->自我存在});
        if (语境!=接收认知语境接纳状态::已登记) return false;
        const auto 目录=语言.枚举全部表达模式(lang,服务.词服务,true);
        if (!核(目录.状态==K::已完成,"ordinary catalogue")) return false;
        using D=新篇章组合种类;
        struct 例 {const char* 名;std::string 正文;std::optional<D> 关系类别{};bool 换位{};bool 复用主体{};bool 后否定{};
            bool 条件{};bool 前否定{};std::string_view 来源{};std::string_view 子句{};std::optional<新量化方式> 量化{};
            std::string_view 动序{};bool 共享{};
            std::string_view 否定子句{};bool 双项限定{};bool 核主谓依据{};
            std::string_view 限定模式角色{};};
        const 例 初验[]{
            {"否定陈述.并非实例类属","隔离甲员并不是人类。"},
            {"否定陈述.根本非实例类属","隔离乙员根本不是人类。"},
            {"假设条件.万一","万一隔离甲员是人类，隔离乙员是人类。"},
            {"篇章转折.话又说回来","隔离甲员是人类，话又说回来，隔离乙员是人类。"}
        };
        const 例 篇章[]{
            {"篇章因果.因而","隔离甲员是人类，因而隔离乙员是人类。",D::因果},
            {"篇章并列.另外","隔离乙员是人类，另外，隔离甲员是人类。",D::并列,true},
            {"篇章因果.从而","隔离乙员是人类，从而隔离甲员是人类。",D::因果,true},
            {"篇章并列.且","隔离甲员是人类，且隔离乙员是人类。",D::并列}
        };
        const 例 后续[]{
            {"篇章因果.因故","因隔离乙员是人类，故隔离甲员是人类。",D::因果,true},
            {"篇章并列.此外","隔离甲员是人类，此外，隔离乙员是人类。",D::并列},
            {"篇章说明.跨句这就是说全文","隔离乙员是人类。这就是说，隔离乙员属于人类。",D::说明,true,true}
        };
        const 例 补证[]{
            {"篇章因果.之所以是由于","之所以隔离甲员是人类，是由于隔离乙员是人类。",D::因果,true},
            {"篇章因果.以致","隔离乙员是人类，以致隔离甲员是人类。",D::因果,true},
            {"篇章说明.也就是说","隔离乙员是人类，也就是说隔离乙员属于人类。",D::说明,true,true}
        };
        const 例 分句[]{
            {"篇章并列.并且","隔离甲员是人类，并且隔离乙员是人类。",D::并列,false,false,false},
            {"篇章并列.而且全文","隔离乙员是人类，而且隔离甲员是人类。",D::并列,true,false,false},
            {"篇章并列.不但而且全文","不但隔离甲员是人类，而且隔离乙员是人类。",D::并列,false,false,false},
            {"篇章并列.不光而且全文","不光隔离乙员是人类，而且隔离甲员是人类。",D::并列,true,false,false},
            {"篇章并列.不仅而且全文","不仅隔离甲员是人类，而且隔离乙员是人类。",D::并列,false,false,false},
            {"篇章并列.首先是其次是全文","首先是隔离甲员属于人类，其次是隔离乙员属于人类。",D::并列,false,false,false},
            {"篇章并列.后项也全文","隔离甲员是人类，隔离乙员也是人类。",D::并列,false,false,false},
            {"篇章转折.然而","隔离甲员是人类，然而隔离乙员不是人类。",D::转折,false,false,true},
            {"篇章转折.虽然但是全文","虽然隔离乙员是人类，但是隔离甲员不是人类。",D::转折,true,false,true},
            {"篇章转折.虽然全文","虽然隔离甲员是人类，隔离乙员不是人类。",D::转折,false,false,true},
            {"篇章转折.虽说可是全文","虽说隔离乙员是人类，可是隔离甲员不是人类。",D::转折,true,false,true},
            {"篇章转折.尽管但是全文","尽管隔离甲员是人类，但是隔离乙员不是人类。",D::转折,false,false,true},
            {"篇章转折.尽管可是全文","尽管隔离乙员是人类，可是隔离甲员不是人类。",D::转折,true,false,true},
            {"篇章转折.跨句但是全文","隔离甲员是人类。但是隔离乙员不是人类。",D::转折,false,false,true},
            {"篇章因果.跨句因此全文","隔离乙员是人类。因此，隔离甲员是人类。",D::因果,true,false,false},
            {"篇章说明.跨句就是说全文","隔离甲员是人类。就是说，隔离甲员属于人类。",D::说明,false,true,false},
            {"篇章转折.跨句尽管如此全文","隔离乙员是人类。尽管如此，隔离甲员不是人类。",D::转折,true,false,true},
            {"篇章并列.跨句再者全文","隔离甲员是人类。再者，隔离乙员属于人类。",D::并列,false,false,false}
        };
        std::span<const 例> 组{初验};
        const 例 理据[]{
            {"篇章因果.既然就全文","既然隔离甲员是人类，隔离甲员就属于人类。",D::因果,false,true}
        };
        const 例 限域[]{
            {"量化组成.有的","有的人类以隔离甲员为直接组成部分。",{},false,false,false,false,false,{},"量化组成.有的子句",新量化方式::存在},
            {"量化组成.所有都","所有人类都以隔离甲员为直接组成部分。",{},false,false,false,false,false,{},"量化组成.所有都子句",新量化方式::全称},
            {"量化组成.所有全","所有人类全以隔离甲员为直接组成部分。",{},false,false,false,false,false,{},"量化组成.所有全子句",新量化方式::全称},
            {"量化组成.各个都","各个人类都以隔离甲员为直接组成部分。",{},false,false,false,false,false,{},"量化组成.各个都子句",新量化方式::全称},
            {"量化组成.每一个都","每一个人类都以隔离甲员为直接组成部分。",{},false,false,false,false,false,{},"量化组成.每一个都子句",新量化方式::全称},
            {"量化组成.任何一个","任何一个人类的一个直接组成部分都是隔离甲员。",{},false,false,false,false,false,{},"量化组成.任何一个子句",新量化方式::任指},
            {"量化组成.凡是都","凡是人类都以隔离甲员为直接组成部分。",{},false,false,false,false,false,{},"量化组成.凡是都子句",新量化方式::全称},
            {"量化组成.凡属的都","凡属人类的都以隔离甲员为直接组成部分。",{},false,false,false,false,false,{},"量化组成.凡属的都子句",新量化方式::全称},
            {"量化组成.所有皆","所有人类皆以隔离甲员为直接组成部分。",{},false,false,false,false,false,{},"量化组成.所有皆子句",新量化方式::全称},
            {"量化组成.所有统统","所有人类统统以隔离甲员为直接组成部分。",{},false,false,false,false,false,{},"量化组成.所有统统子句",新量化方式::全称},
        };
        if (限域组) 组=限域;
        if (分配域) {
            static const 例 分配[]{
                {"量化组成.哪一个都","哪一个人类都以隔离甲员为直接组成部分。",{},false,false,false,false,false,{},"量化组成.哪一个都子句",新量化方式::任指},
                {"量化组成.哪个都","哪个人类都以隔离甲员为直接组成部分。",{},false,false,false,false,false,{},"量化组成.哪个都子句",新量化方式::任指},
                {"量化组成.个个都","人类个个都以隔离甲员为直接组成部分。",{},false,false,false,false,false,{},"量化组成.个个都子句",新量化方式::全称},
                {"量化组成.凡属的省都","凡属人类的，以隔离甲员为直接组成部分。",{},false,false,false,false,false,{},"量化组成.凡属的省都子句",新量化方式::全称},
                {"量化组成.凡属的皆","凡属人类的，皆以隔离甲员为直接组成部分。",{},false,false,false,false,false,{},"量化组成.凡属的皆子句",新量化方式::全称},
            };
            组=分配;
        }
        const 例 concession[]{
            {"假设让步.即便也是全文","即便隔离甲员是人类，隔离乙员也是人类。",{},false,false,false,true,false,"NL-HOST-NL-EQ-CONC-HYP","假设让步.即便也是子句"},
            {"假设让步.纵然也是全文","纵然隔离乙员是人类，隔离甲员也是人类。",{},true,false,false,true,false,"NL-HOST-NL-EQ-CONC-HYP","假设让步.纵然也是子句"},
            {"假设让步.哪怕也是全文","哪怕隔离甲员是人类，隔离乙员也是人类。",{},false,false,false,true,false,"NL-HOST-NL-GF-4-057.01","假设让步.哪怕也是子句"},
            {"假设让步.哪怕还是全文","哪怕隔离乙员是人类，隔离甲员还是人类。",{},true,false,false,true,false,"NL-HOST-NL-GF-4-057.01","假设让步.哪怕还是子句"},
            {"假设让步.即使也是全文","即使隔离甲员是人类，隔离乙员也是人类。",{},false,false,false,true,false,"NL-HOST-NL-GF-5-051.01","假设让步.即使也是子句"},
            {"假设让步.就算也是全文","就算隔离乙员是人类，隔离甲员也是人类。",{},true,false,false,true,false,"NL-HOST-NL-GF-6-052.01","假设让步.就算也是子句"},
            {"假设让步.就是也是全文","就是隔离甲员是人类，隔离乙员也是人类。",{},false,false,false,true,false,"NL-HOST-NL-GF-6-052.01","假设让步.就是也是子句"},
        };
        if (单关系验收=="knowledge-concession") 组=concession;
        const 例 explanation[]{
            {"新获解释.难怪前据全文","隔离甲员是人类，难怪隔离乙员是人类。",D::因果,false,false,false,false,false,"NL-HOST-NL-EQ-EXPL-NEW","新获解释.难怪前据子句"},
            {"新获解释.难怪后据全文","难怪隔离乙员是人类，原来隔离甲员是人类。",D::因果,false,false,false,false,false,"NL-HOST-NL-EQ-EXPL-NEW","新获解释.难怪后据子句"},
            {"新获解释.怪不得前据全文","隔离乙员是人类，怪不得隔离甲员是人类。",D::因果,true,false,false,false,false,"NL-HOST-NL-EQ-EXPL-NEW","新获解释.怪不得前据子句"},
            {"新获解释.怪不得后据全文","怪不得隔离甲员是人类，原来隔离乙员是人类。",D::因果,true,false,false,false,false,"NL-HOST-NL-EQ-EXPL-NEW","新获解释.怪不得后据子句"},
        };
        if (单关系验收=="knowledge-explanation") 组=explanation;
        const 例 exception[]{
            {"否定前件条件.否则两分句","隔离甲员是人类，否则隔离乙员是人类。",{},false,false,false,true,true,"","否定前件条件.否则两分句子句"},
            {"否定前件条件.要不然两分句","隔离乙员是人类，要不然隔离甲员是人类。",{},true,false,false,true,true,"","否定前件条件.要不然两分句子句"},
            {"否定前件条件.要不是","要不是隔离乙员是人类，隔离甲员是人类。",{},true,false,false,true,true,"","否定前件条件.要不是子句"},
            {"否定前件条件.除非不然","除非隔离甲员是人类，不然隔离乙员是人类。",{},false,false,false,true,true,"","否定前件条件.除非不然子句"},
        };
        if (单关系验收=="knowledge-exception") 组=exception;
        const 例 premise[]{
            {"假设条件.若那么","若隔离甲员是人类，那么隔离乙员是人类。",{},false,false,false,true,false,"","假设条件.若那么子句"},
            {"假设条件.假设那么","假设隔离乙员是人类，那么隔离甲员是人类。",{},true,false,false,true,false,"","假设条件.假设那么子句"},
            {"假设条件.假使那","假使隔离甲员是人类，那隔离乙员是人类。",{},false,false,false,true,false,"","假设条件.假使那子句"},
            {"假设条件.倘若那么","倘若隔离乙员是人类，那么隔离甲员是人类。",{},true,false,false,true,false,"","假设条件.倘若那么子句"},
            {"假设条件.假如","假如隔离甲员是人类，隔离乙员是人类。",{},false,false,false,true,false,"","假设条件.假如子句"},
        };
        if (单关系验收=="knowledge-premise") 组=premise;
        const 例 充分组[]{
            {"假设条件.的话双类属全文","隔离甲员是人类的话，隔离乙员是人类。",{},false,false,false,true,false,"GR-O11","假设条件.的话双类属子句"},
            {"假设条件.只要就双类属全文","只要隔离乙员是人类，隔离甲员就属于人类。",{},true,false,false,true,false,"GR-O11","假设条件.只要就双类属子句"},
            {"假设条件.要是双类属全文","要是隔离甲员是人类，隔离乙员是人类。",{},false,false,false,true,false,"GR-O11","假设条件.要是双类属子句"},
            {"假设条件.要是就双类属全文","要是隔离乙员是人类，隔离甲员就属于人类。",{},true,false,false,true,false,"GR-O11","假设条件.要是就双类属子句"},
            {"假设条件.跨句假设那么全文","假设隔离乙员是人类。那么，隔离甲员是人类。",{},true,false,false,true,false,"","假设条件.跨句假设那么子句"},
        };
        if (单关系验收=="knowledge-sufficiency") 组=充分组;
        const 例 前件组[]{
            {"假设条件.若","若隔离甲员是人类，隔离乙员就属于人类。",{},false,false,false,true,false,"","假设条件.若子句"},
            {"假设条件.倘若","倘若隔离乙员是人类，隔离甲员是人类。",{},true,false,false,true,false,"","假设条件.倘若子句"},
        };
        if (单关系验收=="knowledge-protasis") 组=前件组;
        if (双否条件) {
            static const 例 必要组[]{
                {"必要条件.前提和结果","没有隔离甲员是人类这个前提就没有隔离乙员属于人类这个结果。",{},false,false,true,true,true,"","必要条件.前提和结果子句"},
                {"必要条件.前提和结果","没有隔离乙员是人类这个前提就没有隔离甲员属于人类这个结果。",{},true,false,true,true,true,"","必要条件.前提和结果子句"},
            };
            组=必要组;
        }
        if (单关系验收=="knowledge-condition-binding") {
            static const 例 条件组[]{
                {"假设条件.如果就双类属全文","如果隔离甲员是人类，隔离乙员就属于人类。",{},false,false,false,true,false,"GR-O11","假设条件.如果就双类属子句"},
                {"假设条件.如果的话就双类属全文","如果隔离乙员是人类的话，隔离甲员就属于人类。",{},true,false,false,true,false,"GR-O11","假设条件.如果的话就双类属子句"},
                {"假设条件.的话就双类属全文","隔离甲员是人类的话，隔离乙员就属于人类。",{},false,false,false,true,false,"GR-O11","假设条件.的话就双类属子句"},
                {"假设条件.的话就双类属全文","隔离乙员是人类的话，隔离乙员就属于人类。",{},true,true,false,true,false,"GR-O11","假设条件.的话就双类属子句"},
                {"假设条件.若","若隔离甲员是人类，隔离甲员就属于人类。",{},false,true,false,true,false,"","假设条件.若子句"},
                {"假设条件.假如","假如隔离乙员是人类，隔离乙员就属于人类。",{},true,true,false,true,false,"","假设条件.假如子句"},
                {"假设条件.如果也双类属全文","如果隔离甲员是人类，隔离乙员也属于人类。",{},false,false,false,true,false,"GR-O11","假设条件.如果也双类属子句"},
            };
            组=条件组;
        }
        if (单关系验收=="knowledge-necessary-order") {
            // 先读受限后件，再读必要前提，不能按文本顺序判定蕴含方向。
            static const 例 反向[]{
                {"必要条件.只有才双类属全文","只有隔离甲员是人类，隔离乙员才属于人类。",{},true,false,false,true,false,"GR-O11","必要条件.只有才双类属子句"},
                {"必要条件.除非才双类属全文","除非隔离乙员是人类，隔离甲员才属于人类。",{},false,false,false,true,false,"GR-O11","必要条件.除非才双类属子句"},
                {"必要条件.只有才双类属全文","只有隔离乙员是人类，隔离乙员才属于人类。",{},true,true,false,true,false,"GR-O11","必要条件.只有才双类属子句"},
            };
            组=反向;
        }
        if (单关系验收=="knowledge-conditional-addition") {
            static const 例 条件追加[]{
                {"假设条件.若","若隔离乙员是人类，隔离甲员亦属于人类。",{},true,false,false,true,false,"","假设条件.若子句"},
            };
            组=条件追加;
        }
        const 例 counter[]{
            {"反事实.幸好不然全文","幸好隔离甲员是人类，不然隔离乙员是人类。",{},false,false,false,true,true,"NL-HOST-NL-EQ-LUCKY-AVOID","反事实.幸好不然子句"},
            {"反事实.幸好要不全文","幸好隔离甲员是人类，要不隔离乙员是人类。",{},false,false,false,true,true,"NL-HOST-NL-EQ-LUCKY-AVOID","反事实.幸好要不子句"},
            {"反事实.幸亏不然全文","幸亏隔离甲员是人类，不然隔离乙员是人类。",{},false,false,false,true,true,"NL-HOST-NL-GF-7-9-110.01","反事实.幸亏不然子句"},
            {"反事实.幸亏要不然全文","幸亏隔离乙员是人类，要不然隔离甲员是人类。",{},true,false,false,true,true,"NL-HOST-NL-GF-7-9-110.01","反事实.幸亏要不然子句"},
            {"反事实.幸亏要不全文","幸亏隔离甲员是人类，要不隔离乙员是人类。",{},false,false,false,true,true,"NL-HOST-NL-GF-7-9-110.01","反事实.幸亏要不子句"},
            {"反事实.幸亏否则全文","幸亏隔离甲员是人类，否则隔离乙员是人类。",{},false,false,false,true,true,"NL-HOST-NL-GF-7-9-110.01","反事实.幸亏否则子句"},
        };
        if (单关系验收=="knowledge-counter") 组=counter;
        const 例 主项填问[]{
            {"类属询问.主体身份填项","谁是人类？"},
            {"类属询问.主体身份填项属于","谁属于人类？"},
            {"类属询问.主体身份填项无终止标记","谁是人类"},
            {"类属询问.主体身份填项属于无终止标记","谁属于人类"},
            {"类属询问.到底谁","到底谁是人类？"},
            {"类属询问.究竟谁","究竟谁是人类？"},
            {"类属询问.到底谁属于","到底谁属于人类？"},
            {"类属询问.究竟谁属于","究竟谁属于人类？"},
        };
        const 例 后置填问[]{
            {"类属询问.限定前置谁","属于人类的是谁？"},
            {"类属询问.限定前置到底谁","属于人类的到底是谁？"},
            {"类属询问.限定前置究竟谁","属于人类的究竟是谁？"},
        };
        if (后置问) 组=后置填问;
        else if (人项组) 组=主项填问;
        const 例 类属选择[]{
            {"类属询问.到底是还是","隔离甲员到底是人类还是隔离试验类？"},
            {"类属询问.到底是还是","隔离乙员到底是隔离试验类还是人类？",{},true},
        };
        if (选问组) 组=类属选择;
        const 例 并类[]{
            {"篇章共享主体归类.又是又是全文","隔离甲员又是人类又是隔离试验类。",{},false},
            {"篇章共享主体归类.既是又是全文","隔离乙员既是隔离试验类，又是人类。",{},true},
            {"篇章共享主体归类.既是也是全文","隔离甲员既是人类，也是隔离试验类。",{},false},
            {"篇章共享主体归类.又是逗号又是全文","隔离乙员又是隔离试验类，又是人类。",{},true},
            {"篇章共享主体归类.是逗号亦是全文","隔离甲员是人类，亦是隔离试验类。",{},false},
            {"篇章共享主体归类.除了是还是全文","隔离乙员除了是隔离试验类，还是人类。",{},true},
            {"篇章共享主体归类.除了是也是全文","隔离甲员除了是人类，也是隔离试验类。",{},false},
            {"篇章共享主体归类.除了是以外还是全文","隔离乙员除了是隔离试验类以外，还是人类。",{},true},
            {"篇章共享主体归类.除了是以外也是全文","隔离甲员除了是人类以外，也是隔离试验类。",{},false},
            {"篇章共享主体归类.是而又是全文","隔离乙员是隔离试验类而又是人类。",{},true},
        };
        if (单关系验收=="knowledge-paired-classes") 组=std::span{并类}.first(4);
        if (单关系验收=="knowledge-also-classes") 组=std::span{并类}.subspan(4,1);
        if (单关系验收=="knowledge-base-classes") 组=std::span{并类}.subspan(5,4);
        if (单关系验收=="knowledge-extra-classes") 组=std::span{并类}.last(1);
        const 例 联合项[]{
            {"篇章共享主体归类.三项以及全文","隔离甲员是人类、隔离试验类以及隔离归类项。"},
            {"篇章共享主体归类.三项及全文","隔离乙员是隔离试验类、人类及隔离归类项。",{},true},
            {"篇章共享主体归类.非非全文","隔离甲员非人类非隔离试验类。"},
            {"篇章共享主体归类.不是而是全文","隔离乙员不是隔离试验类，而是人类。",{},true},
            {"篇章共享主体归类.是和全文","隔离甲员是人类和隔离试验类。"},
            {"篇章共享主体归类.是跟全文","隔离乙员是隔离试验类跟人类。",{},true}};
        if (列项组) 组=std::span{联合项}.first(2);
        if (极性组) 组=std::span{联合项}.subspan(2,2);
        if (名项组) 组=std::span{联合项}.last(2);
        const 例 分布[]{{"篇章共享主体归类.是和全文","和是人类和隔离试验类。"}};
        if (分布组) 组=分布;
        if (同级组) {
            static const 例 同级[]{
                {"篇章共享主体归类.是同全文","隔离甲员是人类同隔离试验类。"},
                {"篇章共享主体归类.是同全文","隔离乙员是隔离试验类同人类。",{},true},
            };
            组=同级;
        }
        if (并项追加) {
            static const 例 追加归类[]{
                {"篇章共享主体归类.属于还属于全文","隔离甲员属于人类，还属于隔离试验类。"},
                {"篇章共享主体归类.属于还属于全文","隔离乙员属于隔离试验类，还属于人类。",{},true},
                {"篇章共享主体归类.是及全文","隔离甲员是人类及隔离试验类。"},
            };
            组=追加归类;
        }
        if (同主补述) {
            static const 例 补述归类[]{
                {"篇章共享主体归类.属于此外还属于全文","隔离甲员属于人类，此外还属于隔离试验类。"},
                {"篇章共享主体归类.属于此外还属于全文","隔离乙员属于隔离试验类，此外还属于人类。",{},true},
                {"篇章共享主体归类.属于此外也属于全文","隔离甲员属于人类，此外也属于隔离试验类。"},
                {"篇章共享主体归类.属于此外也属于全文","隔离乙员属于隔离试验类，此外也属于人类。",{},true},
                {"篇章共享主体归类.属于也属于全文","隔离甲员属于人类，也属于隔离试验类。"},
                {"篇章共享主体归类.属于也属于全文","隔离乙员属于隔离试验类，也属于人类。",{},true},
            };
            组=补述归类;
        }
        if (同主并举) {
            static const 例 并举归类[]{
                {"篇章共享主体归类.属于且属于全文","隔离甲员属于人类，且属于隔离试验类。"},
                {"篇章共享主体归类.属于且属于全文","隔离乙员属于隔离试验类，且属于人类。",{},true},
                {"篇章共享主体归类.属于并且属于全文","隔离甲员属于人类，并且属于隔离试验类。"},
                {"篇章共享主体归类.属于并且属于全文","隔离乙员属于隔离试验类，并且属于人类。",{},true},
                {"篇章共享主体归类.属于而且属于全文","隔离甲员属于人类，而且属于隔离试验类。"},
                {"篇章共享主体归类.属于而且属于全文","隔离乙员属于隔离试验类，而且属于人类。",{},true},
                {"篇章共享主体归类.属于并属于全文","隔离甲员属于人类，并属于隔离试验类。"},
                {"篇章共享主体归类.属于并属于全文","隔离乙员属于隔离试验类，并属于人类。",{},true},
            };
            组=并举归类;
        }
        const 例 并举极性[]{
            {"篇章共享主体归类.又是又不是全文","隔离甲员又是人类，又不是隔离试验类。",{},false},
            {"篇章共享主体归类.又不是又是全文","隔离乙员又不是隔离试验类，又是人类。",{},true},
            {"篇章共享主体归类.又不是又不是全文","隔离甲员又不是人类，又不是隔离试验类。",{},false},
            {"篇章共享主体归类.是逗号也是全文","隔离乙员是隔离试验类，也是人类。",{},true},
            {"篇章共享主体归类.不是也不是全文","隔离甲员不是人类，也不是隔离试验类。",{},false},
            {"篇章共享主体归类.不是亦不是全文","隔离乙员不是隔离试验类，亦不是人类。",{},true}};
        if (续否组) 组=并举极性;
        if (单项复核) 组=组.subspan(3,1);
        const 例 定中填问[]{
            {"特征取值询问.到底是多少","隔离甲员的温度到底是多少？"},
            {"特征取值询问.究竟是多少","隔离乙员的温度究竟是多少？",{},true},
            {"特征取值询问.是什么数值","隔离甲员的温度是什么数值？"},
            {"特征取值询问.是何数值","隔离乙员的温度是何数值？",{},true},
        };
        const 例 异主填问[]{
            {"特征取值询问.是什么数值","隔离乙员的温度是什么数值？",{},true},
            {"特征取值询问.是何数值","隔离甲员的温度是何数值？"},
        };
        const 例 书面填问[]{
            {"特征取值询问.之为多少","隔离甲员之温度为多少？"},
            {"特征取值询问.之为何数值","隔离乙员之温度为何数值？",{},true},
        };
        if (单关系验收=="knowledge-written-reference") 组=书面填问;
        else if (同源填问) 组=异主填问;
        else if (量问组) 组=定中填问;
        if (确认组) {
            static const 例 真值组[]{
                {"类属询问.吗","隔离甲员是人类吗？",{},false},
                {"类属询问.附加是不是","隔离乙员是人类，是不是？",{},true},
                {"类属询问.正反","隔离甲员是不是人类？",{},false},
                {"类属询问.究竟是不是","隔离乙员究竟是不是人类？",{},true},
                {"类属询问.命题问号","隔离甲员是人类？",{},false},
                {"类属询问.属于吗","隔离乙员属于人类吗？",{},true},
                {"类属询问.附加是不是属于","隔离甲员属于人类，是不是？",{},false},
                {"类属询问.句首是不是属于","是不是隔离乙员属于人类？",{},true},
                {"类属询问.主体后是不是属于","隔离甲员是不是属于人类？",{},false},
                {"类属询问.到底是不是","隔离乙员到底是不是人类？",{},true},
            };
            组=真值组;
            if (语序组) 组=组.subspan(7,2);
            if (认知问组) {
                static const 例 认知问[] {
                    {"认知确认.知道类属","您知道隔离甲员是人类吗？"},
                    {"认知确认.知道否定类属","您知道隔离乙员不是人类吗？",{},true},
                    {"认知确认.知道内嵌类属真值","您知道隔离甲员是不是人类吗？"},
                    {"认知确认.理解类属","您理解隔离乙员是人类吗？",{},true},
                    {"认知确认.理解否定类属","您理解隔离甲员不是人类吗？"},
                    {"认知确认.理解内嵌类属真值","您理解隔离乙员是不是人类吗？",{},true},
                };
                组=认知问;
            }
        }
        const auto 规则集=(复句组 || 问句组 || 定中量述) ? 语言.枚举全部语法规则(lang) : 新语言语法规则列表结果{};
        if ((复句组 || 问句组 || 定中量述) && 规则集.状态!=K::已完成) return false;
        const auto 是否双动序=[](const auto& m) {
            return std::ranges::any_of(m.定义.适用语法编号组,[](const auto& id){return id.starts_with("网.共享动作.主体先于");});
        };
        if (缺序组) {
            std::size_t 总数=0,模式数=0;
            for (const auto& m:目录.信息组) {
                if (!std::ranges::any_of(m.可执行语法,[](const auto& v){return std::holds_alternative<新语法角色先后约束>(v);})) continue;
                if (分句序!=(std::ranges::count(m.可执行语法,新语言可执行语法约束{新语法角色先后约束{"P","Q"}})==1)) continue;
                if (是否双动序(m)!=双动先后 || 参照序!=(std::ranges::count(m.可执行语法,
                    新语言可执行语法约束{新语法角色先后约束{"T","A"}})==1)) continue;
                const auto 结构=语言.获取结构概念(m.结构概念节点);
                const auto 读=语言.获取表达模式(m.节点,服务.词服务);
                if (!结构.信息 || 结构.完整保护.empty() || !读.信息 || 读.完整保护.empty()
                    || 读.信息->定义!=m.定义 || 读.信息->可执行语法!=m.可执行语法) return false;
                ++模式数;
                using Z=新语言表达组成种类;
                const auto& 项=m.定义.组成项组;
                for (std::size_t i=0;i<项.size();++i) {
                    if (项[i].种类!=Z::模式槽位) continue;
                    std::string 缺文;
                    std::size_t 位=0;
                    for (std::size_t j=0;j<项.size();++j) {
                        if (j==i) {位=缺文.size();continue;}
                        缺文+=项[j].种类==Z::模式槽位 ? "余项":项[j].词面;
                    }
                    const auto 完整=匹配正式表达模式(缺文,m);
                    const auto 缺=匹配正式表达缺项(缺文,m,结构.信息->定义.含义角色组,false,{});
                    if (完整.状态!=表达模式匹配状态::已完成 || !完整.候选组.empty() || 缺.状态!=表达模式匹配状态::已完成
                        || !std::ranges::any_of(缺.候选组,[&](const auto& x){
                            return std::ranges::count_if(x.出现组,[&](const auto& y){return !y.字节长度;})==1
                                && std::ranges::any_of(x.出现组,[&](const auto& y){return y.模式项==i && y.字节起点==位 && !y.字节长度;});
                        })) {
                        std::fprintf(stderr,"missing name=%s slot=%s complete=%zu observations=%zu\n",
                            m.定义.模式标识.c_str(),项[i].槽位字母.c_str(),完整.候选组.size(),缺.候选组.size());
                        return false;
                    }
                    ++总数;
                    std::printf("GAP sc=%llu mode=%llu slot=%s offset=%zu bytes=0 complete=0 text=%s\n",
                        m.结构概念节点.值,m.节点.值,项[i].槽位字母.c_str(),位,缺文.c_str());
                }
            }
            std::printf("GAPS modes=%zu slots=%zu\n",模式数,总数);
            return 模式数==39 && 总数>0;
        }
        if (先后组) {
            std::map<std::string,unsigned> 计;
            unsigned 模式数=0;
            for (const auto& m:目录.信息组) {
                if (!std::ranges::any_of(m.可执行语法,[](const auto& v){return std::holds_alternative<新语法角色先后约束>(v);})) continue;
                if (分句序!=(std::ranges::count(m.可执行语法,新语言可执行语法约束{新语法角色先后约束{"P","Q"}})==1)) continue;
                if (是否双动序(m)!=双动先后 || 参照序!=(std::ranges::count(m.可执行语法,
                    新语言可执行语法约束{新语法角色先后约束{"T","A"}})==1)) continue;
                // 双介宾宿主还受两处局部附着与跨项边界约束，单独核其全部顺序。
                if (std::ranges::any_of(m.定义.适用语法编号组,[](const auto& id){return id.starts_with("网.双介宾.");})) continue;
                if (续分句 && m.定义.模式标识.starts_with("篇章转折.")) continue;
                std::printf("CHECK name=%s\n",m.定义.模式标识.c_str());
                const auto 结构=语言.获取结构概念(m.结构概念节点);
                const auto 读=语言.获取表达模式(m.节点,服务.词服务);
                if (!结构.信息 || 结构.完整保护.empty() || !读.信息 || 读.完整保护.empty()
                    || 读.信息->定义!=m.定义 || 读.信息->结构概念节点!=m.结构概念节点
                    || 读.信息->可执行语法!=m.可执行语法) return false;
                ++模式数;
                using Z=新语言表达组成种类;
                表达槽取材 材料;
                for (const auto& t:m.定义.组成项组) if (t.种类!=Z::固定词面) {
                    const std::string_view s=t.种类==Z::词条约束槽位 ? std::string_view{t.词面} :
                        (分句序 || 双动先后 || 参照序) ? std::string_view{t.槽位字母} :
                        t.槽位字母=="C" ? "材料乙" : t.槽位字母=="V" ? "材料丙":"材料甲";
                    材料.emplace(t.槽位字母,s);
                }
                std::map<std::string,std::string> 句;
                if (分句序 && 有子项语法条件(*读.信息)) {
                    // 先从正式子模式取根和真实槽位映射，并检查子模式互换后不成立。
                    using 判定=新语法子项条件判定;
                    std::vector<新语言含义网> 子网;
                    子网.reserve(2);
                    std::vector<新语法子项绑定> 绑定;
                    for (const auto& 规则:读.信息->可执行语法) {
                        const auto* 约=std::get_if<新语法子项模式约束>(&规则);
                        if (!约) continue;
                        if (子网.size()==2) return false;
                        const auto 子=语言.获取表达模式(约->子句模式,服务.词服务);
                        if (!子.信息 || 子.完整保护.empty() || 有子项语法条件(*子.信息)) return false;
                        const auto 概念=语言.获取结构概念(子.信息->结构概念节点);
                        if (!概念.信息 || 概念.完整保护.empty() || !概念.信息->定义.含义网模板) return false;
                        const auto& 样=子网.emplace_back(*概念.信息->定义.含义网模板);
                        if (样.顶层项组.size()!=1) return false;
                        绑定.push_back({约->子项角色,样,样.顶层项组.front().内容引用,子.信息->节点});
                        const 表达槽取材 槽值{{"P","甲员属于甲类"},{"Q","乙员属于乙类"},{"X","丙员"},{"C","丙类"},{"H","丁员"},{"E","工具"}};
                        表达槽取材 映射;
                        for (const auto& 项:子.信息->定义.组成项组)
                            if (项.种类!=Z::固定词面) 映射.emplace(项.槽位字母,槽值.at(项.槽位字母));
                        const auto 句文=按正式表达模式成文(*子.信息,映射);
                        if (!句文 || !句.emplace(约->子项角色,*句文).second) return false;
                    }
                    if (绑定.size()!=2 || 判定正式语法子项条件(m.可执行语法,绑定)!=判定::成立) return false;
                    std::swap(绑定.front().实际子模式,绑定.back().实际子模式);
                    if (判定正式语法子项条件(m.可执行语法,绑定)!=判定::不成立) return false;
                    std::swap(绑定.front().实际子模式,绑定.back().实际子模式);
                    if (判定正式语法子项条件(m.可执行语法,绑定)!=判定::成立) return false;
                    for (const auto& 槽:m.定义.映射组)
                        材料.at(槽.槽位字母)=句.at(槽.含义角色局部编号);
                    std::printf("PAIR mode=%llu one=%llu two=%llu exchanged=0\n",m.节点.值,绑定.front().实际子模式->值,绑定.back().实际子模式->值);
                }
                const auto 文面=[&](const 新语言表达模式信息& 项){
                    return 分句序 ? 成文正式模式文面(项,材料):按正式表达模式成文(项,材料);
                };
                const auto 文=文面(*读.信息);
                if (!核(文.has_value(),"order surface")) return false;
                const auto 配=匹配正式表达模式(*文,*读.信息);
                if (!核(配.状态==表达模式匹配状态::已完成 && std::ranges::any_of(配.候选组,
                    [&](const auto& x){return x.材料==材料;}),"order material recovery")) return false;
                for (const auto& id:m.定义.适用语法编号组) {
                    const auto it=std::ranges::find_if(规则集.信息组,[&](const auto& r){return r.定义.编号==id;});
                    if (it==规则集.信息组.end()) return false;
                    if (!it->定义.角色先后) continue;
                    const auto 约=语言.获取语法规则(it->节点);
                    if (!约.信息 || 约.信息->定义!=it->定义 || 约.信息->语言节点!=lang || !it->定义.依据语法规则) return false;
                    const auto 原=语言.获取语法规则(*it->定义.依据语法规则);
                    if (!原.信息 || 原.信息->语言节点!=lang || 原.信息->定义.种类!=新语言语法种类::语序) return false;
                    const auto& o=*it->定义.角色先后;
                    const auto& 名=原.信息->定义.编号;
                    if (名!=(分句序 ? "GR-O11" : 参照序 ? "GR-O04" : 双动先后 ? "GR-O09" : id=="网.定中.对象先于特征" ? "GR-O03" : id.starts_with("网.填问.") ? "GR-O12":"GR-O01")
                        || std::ranges::count(m.可执行语法,新语言可执行语法约束{o})!=1) return false;
                    auto 错=m;
                    auto& 项=错.定义.组成项组;
                    const auto 找槽=[&](const std::string& role){
                        return std::ranges::find_if(项,[&](const auto& x){
                            return std::ranges::any_of(m.定义.映射组,[&](const auto& map){
                                return map.槽位字母==x.槽位字母 && map.含义角色局部编号==role;
                            });
                        });
                    };
                    const auto a=找槽(o.前角色),b=找槽(o.后角色);
                    if (a>=b || b==项.end()) return false;
                    // S 必须在两项之前。让被测动作移到 S 前，另一个动作仍在 S 后。
                    if (双动先后) {
                        const auto 另一=找槽(o.后角色=="A1" ? "A2":"A1");
                        if (o.前角色!="S" || 另一==项.end() || 另一<=a) return false;
                        if (另一<b) std::iter_swap(另一,b);
                        std::iter_swap(a,std::min(另一,b));
                    } else std::iter_swap(a,b);
                    std::string 倒;
                    for (const auto& x:项) 倒+=x.种类==Z::固定词面 ? std::string_view{x.词面}:材料.at(x.槽位字母);
                    const auto 逆=匹配正式表达模式(倒,错);
                    if (!核(逆.状态==表达模式匹配状态::已完成 && 逆.候选组.empty() && !文面(错),
                        "reversed role order")) return false;
                    std::erase(错.可执行语法,新语言可执行语法约束{o});
                    std::erase(错.定义.适用语法编号组,id);
                    const auto 对照=匹配正式表达模式(倒,错);
                    if (!核(对照.状态==表达模式匹配状态::已完成 && !对照.候选组.empty() && 文面(错)==倒,
                        "same counts without order")) return false;
                    ++计[名];
                    std::printf("ORDER name=%s sc=%llu mode=%llu rule=%llu base=%s owner=%llu first=%s second=%s positive=1 reversed=0 control=1\n",
                        m.定义.模式标识.c_str(),m.结构概念节点.值,m.节点.值,it->节点.值,名.c_str(),原.信息->节点.值,o.前角色.c_str(),o.后角色.c_str());
                }
            }
            if (分句序) return 核(模式数==(续分句 ? 8u:10u) && 计.size()==1 && 计["GR-O11"]==模式数,"ordered discourse pairs");
            if (参照序) return 核(模式数==20 && 计.size()==1 && 计["GR-O04"]==20,"reference order totals");
            if (双动先后) return 核(模式数==150 && 计.size()==1 && 计["GR-O09"]==300,"shared order totals");
            return 核(模式数==39 && 计.size()==3 && 计["GR-O01"]==20 && 计["GR-O03"]==8 && 计["GR-O12"]==17,"order totals");
        }
        if (前置动 || 单谓组 || 单关系验收=="knowledge-concession") {
            std::map<std::string,稳定编码> 依据;
            std::map<稳定编码,稳定编码> 绑定;
            for (const auto& r:规则集.信息组) {
                if (r.定义.编号.starts_with("GR-") || r.定义.编号=="H-AGR-CLOSED-01") 依据.emplace(r.定义.编号,r.节点);
                if (r.定义.依据语法规则) 绑定.emplace(r.节点,*r.定义.依据语法规则);
            }
            if (!核(依据.size()==26,"unique source rules")) return false;
            std::map<稳定编码,std::set<稳定编码>> 使用;
            for (const auto& p:目录.信息组) for (const auto& 编号:p.定义.适用语法编号组) {
                const auto r=std::ranges::find_if(规则集.信息组,[&](const auto& x){return x.定义.编号==编号;});
                if (r==规则集.信息组.end()) return false;
                const auto it=绑定.find(r->节点);
                使用[it==绑定.end()?r->节点:it->second].insert(p.节点);
            }
            for (const auto& [id,node]:依据)
                std::printf("GRAMMAR source=%s node=%llu modes=%zu\n",id.c_str(),node.值,使用[node].size());
        }
        if (篇章组) 组=分句;
        if (单关系验收=="knowledge-cross") 组=std::span{分句}.last(2);
        if (单关系验收=="knowledge-ground") 组=理据;
        if (单关系验收=="knowledge-cause") 组=补证;
        if (改述组) 组=std::span{补证}.last(1);
        if (单关系验收=="knowledge-follow") 组=后续;
        if (单关系验收=="knowledge-proof") 组=篇章;
        稳定编码 动作C{};
        std::vector<例> 动作材料;
        if (动作组) {
            if (!当前->服务任务特征概念节点) return false;
            const auto 规则=服务.因果服务.查询关系先天结果(*当前->服务任务特征概念节点,
                新关系先天结果种类::正式服务任务投影);
            if (规则.empty()) return false;
            动作C=规则.front().定义.动作概念;
            const auto 定义=服务.动态概念服务.读取动作概念定义保护(动作C);
            if (!核(定义.状态==动作概念定义保护状态::已读取 && 定义.信息 && 定义.信息->动作定义
                && !定义.完整保护组.empty() && std::ranges::all_of(规则,[&](const auto& x){
                    return x.定义.动作概念==动作C;
                }),"unique formal action concept")) return false;
            // 动序按语义子项给出，目的前置也必须还原为行动、目的。角色取本次正式受话者。
            动作材料={
                {"篇章时间顺序.共享主体先再尝试全文","你先完成了对你的同步正式服务任务投影，再尝试对你进行同步正式服务任务投影。",D::时间顺序,false,false,false,false,false,"GR-A03","篇章时间顺序.共享主体先再尝试子句",{},"21",true},
                {"篇章共享主体动作目的.为了而尝试全文","你为了完成对你的同步正式服务任务投影而尝试对你进行同步正式服务任务投影。",D::目的,false,false,false,false,false,"GR-A03","篇章共享主体动作目的.为了而尝试子句",{},"12",true},
                {"篇章目的.为了尝试全文","为了你完成对你的同步正式服务任务投影，你已尝试对你进行同步正式服务任务投影。",D::目的,false,false,false,false,false,"GR-O11","篇章目的.为了尝试子句",{},"12",false},
                {"篇章时间顺序.于是全文","你已尝试对你进行同步正式服务任务投影，于是你已完成对你的同步正式服务任务投影。",D::时间顺序,false,false,false,false,false,"GR-O11","篇章时间顺序.于是子句",{},"12",false},
                {"篇章时间顺序.共享主体先然后尝试全文","你先完成了对你的同步正式服务任务投影，然后尝试对你进行同步正式服务任务投影。",D::时间顺序,false,false,false,false,false,"GR-A03","篇章时间顺序.共享主体先然后尝试子句",{},"21",true},
                {"篇章时间顺序.共享主体首先其次尝试全文","你首先完成了对你的同步正式服务任务投影，其次尝试对你进行同步正式服务任务投影。",D::时间顺序,false,false,false,false,false,"GR-A03","篇章时间顺序.共享主体首先其次尝试子句",{},"21",true},
                {"篇章时间顺序.共享主体此后尝试全文","你完成了对你的同步正式服务任务投影，此后尝试对你进行同步正式服务任务投影。",D::时间顺序,false,false,false,false,false,"GR-A03","篇章时间顺序.共享主体此后尝试子句",{},"21",true},
                {"篇章时间顺序.共享主体于是尝试全文","你完成了对你的同步正式服务任务投影，于是尝试对你进行同步正式服务任务投影。",D::时间顺序,false,false,false,false,false,"GR-A03","篇章时间顺序.共享主体于是尝试子句",{},"21",true},
                {"篇章时间顺序.共享主体一就尝试全文","你一完成对你的同步正式服务任务投影，就尝试对你进行同步正式服务任务投影。",D::时间顺序,false,false,false,false,false,"GR-A03","篇章时间顺序.共享主体一就尝试子句",{},"21",true},
                {"篇章时间顺序.共享主体完成了就尝试全文","你完成了对你的同步正式服务任务投影就尝试对你进行同步正式服务任务投影。",D::时间顺序,false,false,false,false,false,"GR-A03","篇章时间顺序.共享主体完成了就尝试子句",{},"21",true},
                {"篇章时间顺序.共享主体连谓尝试全文","你完成了对你的同步正式服务任务投影接着尝试对你进行同步正式服务任务投影。",D::时间顺序,false,false,false,false,false,"NL-V04-NL-GF-2-057.01","篇章时间顺序.共享主体连谓尝试子句",{},"21",true},
                {"篇章时间顺序.共享主体跨句随后尝试全文","你完成了对你的同步正式服务任务投影。随后，尝试对你进行同步正式服务任务投影。",D::时间顺序,false,false,false,false,false,"GR-A03","篇章时间顺序.共享主体跨句随后尝试子句",{},"21",true},
                {"篇章时间顺序.共享主体以后尝试全文","你完成了对你的同步正式服务任务投影以后，尝试对你进行同步正式服务任务投影。",D::时间顺序,false,false,false,false,false,"GR-A03","篇章时间顺序.共享主体以后尝试子句",{},"21",true},
                {"篇章时间顺序.共享主体首先然后尝试全文","你首先完成了对你的同步正式服务任务投影，然后尝试对你进行同步正式服务任务投影。",D::时间顺序,false,false,false,false,false,"GR-A03","篇章时间顺序.共享主体首先然后尝试子句",{},"21",true},
                {"篇章时间顺序.共享主体完了后继尝试全文","你完成了对你的同步正式服务任务投影，完了尝试对你进行同步正式服务任务投影。",D::时间顺序,false,false,false,false,false,"GR-A03","篇章时间顺序.共享主体完了后继尝试子句",{},"21",true},
                {"篇章时间顺序.共享主体继而尝试全文","你完成了对你的同步正式服务任务投影，继而尝试对你进行同步正式服务任务投影。",D::时间顺序,false,false,false,false,false,"GR-A03","篇章时间顺序.共享主体继而尝试子句",{},"21",true},
                {"篇章时间顺序.共享主体一便尝试全文","你一完成对你的同步正式服务任务投影，便尝试对你进行同步正式服务任务投影。",D::时间顺序,false,false,false,false,false,"GR-A03","篇章时间顺序.共享主体一便尝试子句",{},"21",true},
                {"篇章共享主体动作目的.为了尝试全文","你为了完成对你的同步正式服务任务投影尝试对你进行同步正式服务任务投影。",D::目的,false,false,false,false,false,"GR-A03","篇章共享主体动作目的.为了尝试子句",{},"12",true},
                {"篇章共享主体动作目的.以便尝试全文","你已尝试对你进行同步正式服务任务投影，以便完成对你的同步正式服务任务投影。",D::目的,false,false,false,false,false,"GR-A03","篇章共享主体动作目的.以便尝试子句",{},"12",true},
                {"篇章共享主体动作目的.为的是尝试全文","你已尝试对你进行同步正式服务任务投影，为的是完成对你的同步正式服务任务投影。",D::目的,false,false,false,false,false,"GR-A03","篇章共享主体动作目的.为的是尝试子句",{},"12",true},
                {"篇章共享主体动作目的.以尝试全文","你已尝试对你进行同步正式服务任务投影，以完成对你的同步正式服务任务投影。",D::目的,false,false,false,false,false,"GR-A03","篇章共享主体动作目的.以尝试子句",{},"12",true},
                {"篇章目的.好尝试全文","你已尝试对你进行同步正式服务任务投影，好你完成对你的同步正式服务任务投影。",D::目的,false,false,false,false,false,"GR-O11","篇章目的.好尝试子句",{},"12",false},
                {"篇章目的.跨句为的是尝试全文","你已尝试对你进行同步正式服务任务投影。为的是你完成对你的同步正式服务任务投影。",D::目的,false,false,false,false,false,"GR-O11","篇章目的.跨句为的是尝试子句",{},"12",false},
                {"篇章转折.却否定完成全文","你已尝试对你进行同步正式服务任务投影，你却没有完成对你的同步正式服务任务投影。",D::转折,false,false,true,false,false,"GR-O11","篇章转折.却否定完成子句",{},"12",false,"动作发生.却没有完成子句",false},
                {"篇章转折.却没完成全文","你已尝试对你进行同步正式服务任务投影，你却没完成对你的同步正式服务任务投影。",D::转折,false,false,true,false,false,"GR-O11","篇章转折.却没完成子句",{},"12",false,"动作发生.却没完成子句",false},
                {"篇章转折.而尝试未完成全文","你已尝试对你进行同步正式服务任务投影，而你没有完成对你的同步正式服务任务投影。",D::转折,false,false,true,false,false,"GR-O11","篇章转折.而尝试未完成子句",{},"12",false,"动作发生.否定完成子句",true},
                {"篇章转折.而尝试没完成全文","你已尝试对你进行同步正式服务任务投影，而你没完成对你的同步正式服务任务投影。",D::转折,false,false,true,false,false,"GR-O11","篇章转折.而尝试没完成子句",{},"12",false,"动作发生.没完成子句",true},
                {"篇章转折.而却否定完成全文","你已尝试对你进行同步正式服务任务投影，而你却没有完成对你的同步正式服务任务投影。",D::转折,false,false,true,false,false,"GR-O11","篇章转折.而却否定完成子句",{},"12",false,"动作发生.却没有完成子句",false},
                {"篇章转折.固然尝试但是全文","固然你已尝试对你进行同步正式服务任务投影，但是你没有完成对你的同步正式服务任务投影。",D::转折,false,false,true,false,false,"GR-O11","篇章转折.固然尝试但是子句",{},"12",false,"动作发生.否定完成子句",true},
                {"篇章转折.固然尝试可是全文","固然你已尝试对你进行同步正式服务任务投影，可是你没有完成对你的同步正式服务任务投影。",D::转折,false,false,true,false,false,"GR-O11","篇章转折.固然尝试可是子句",{},"12",false,"动作发生.否定完成子句",true},
                {"篇章转折.固然尝试不过全文","固然你已尝试对你进行同步正式服务任务投影，不过你没有完成对你的同步正式服务任务投影。",D::转折,false,false,true,false,false,"GR-O11","篇章转折.固然尝试不过子句",{},"12",false,"动作发生.否定完成子句",true},
                {"篇章转折.虽说但是全文","虽说你已尝试对你进行同步正式服务任务投影，但是你没有完成对你的同步正式服务任务投影。",D::转折,false,false,true,false,false,"","篇章转折.虽说但是子句",{},"12",false,"动作发生.否定完成子句",false},
                {"篇章转折.虽说不过全文","虽说你已尝试对你进行同步正式服务任务投影，不过你没有完成对你的同步正式服务任务投影。",D::转折,false,false,true,false,false,"","篇章转折.虽说不过子句",{},"12",false,"动作发生.否定完成子句",false},
                {"篇章转折.虽然但全文","虽然你已尝试对你进行同步正式服务任务投影，但你没有完成对你的同步正式服务任务投影。",D::转折,false,false,true,false,false,"","篇章转折.虽然但子句",{},"12",false,"动作发生.否定完成子句",false},
                {"篇章转折.虽然可是全文","虽然你已尝试对你进行同步正式服务任务投影，可是你没有完成对你的同步正式服务任务投影。",D::转折,false,false,true,false,false,"","篇章转折.虽然可是子句",{},"12",false,"动作发生.否定完成子句",false},
                {"篇章转折.但","你已尝试对你进行同步正式服务任务投影，但你没有完成对你的同步正式服务任务投影。",D::转折,false,false,true,false,false,"","篇章转折.但子句",{},"12",false,"动作发生.否定完成子句",false},
                {"篇章转折.但是","你已尝试对你进行同步正式服务任务投影，但是你没有完成对你的同步正式服务任务投影。",D::转折,false,false,true,false,false,"","篇章转折.但是子句",{},"12",false,"动作发生.否定完成子句",false},
                {"篇章转折.可","你已尝试对你进行同步正式服务任务投影，可你没有完成对你的同步正式服务任务投影。",D::转折,false,false,true,false,false,"","篇章转折.可子句",{},"12",false,"动作发生.否定完成子句",false},
                {"篇章转折.跨句然而全文","你已尝试对你进行同步正式服务任务投影。然而，你没有完成对你的同步正式服务任务投影。",D::转折,false,false,true,false,false,"","篇章转折.跨句然而子句",{},"12",false,"动作发生.否定完成子句",false},
            };
            const std::span<const 例> 全组{动作材料};
            if (单关系验收=="knowledge-event-scope") 组=全组.first(4);
            if (单关系验收=="knowledge-event-sequence") 组=全组.subspan(4,13);
            if (单关系验收=="knowledge-event-purpose") 组=全组.subspan(17,6);
            if (单关系验收=="knowledge-event-polarity") 组=全组.subspan(23,8);
            if (单关系验收=="knowledge-event-contrast") 组=全组.subspan(31);
            static const 例 事由[]{
                {"篇章因果.因为事件事由全文","因为你已尝试对你进行同步正式服务任务投影，你已完成对你的同步正式服务任务投影。",D::因果,false,false,false,false,false,"GR-O11","篇章因果.因为事件事由子句",{},"12",false},
                {"篇章因果.由于事件事由全文","由于你已尝试对你进行同步正式服务任务投影，你已完成对你的同步正式服务任务投影。",D::因果,false,false,false,false,false,"GR-O11","篇章因果.由于事件事由子句",{},"12",false},
                {"篇章因果.因事件事由全文","因你已尝试对你进行同步正式服务任务投影，你已完成对你的同步正式服务任务投影。",D::因果,false,false,false,false,false,"GR-O11","篇章因果.因事件事由子句",{},"12",false},
            };
            if (目的参照) {
                static const 例 目的例[]{
                    {"篇章共享主体动作目的.为而尝试全文","你为完成对你的同步正式服务任务投影而尝试对你进行同步正式服务任务投影。",D::目的,false,false,false,false,false,"GR-A03","篇章共享主体动作目的.为而尝试子句",{},"12",true},
                    {"篇章共享主体动作目的.为逗尝试全文","你为完成对你的同步正式服务任务投影，尝试对你进行同步正式服务任务投影。",D::目的,false,false,false,false,false,"GR-A03","篇章共享主体动作目的.为逗尝试子句",{},"12",true},
                    {"篇章共享主体动作目的.为尝试全文","你为完成对你的同步正式服务任务投影尝试对你进行同步正式服务任务投影。",D::目的,false,false,false,false,false,"GR-A03","篇章共享主体动作目的.为尝试子句",{},"12",true},
                };
                组=目的例;
            }
            if (单关系验收=="knowledge-event-reason") 组=事由;
            if (行为条件) {
                static const 例 必要组[]{
                    {"必要条件.不做则不做全文","你不完成对隔离甲员的同步正式服务任务投影，你就不完成对隔离乙员的同步正式服务任务投影。",{},false,false,true,true,true,"GR-O11","必要条件.不做则不做子句",{},"22"},
                };
                组=必要组;
            }
            if (限制动作) {
                static const 例 动作对照[]{
                    {"必要条件.只有才由全文","只有你已尝试对你进行同步正式服务任务投影，才由你完成对你的同步正式服务任务投影。",{},false,false,false,true,false,"GR-O11","必要条件.只有才由子句",{},"21",false,{},false,false,"P"},
                    {"必要条件.除非才由全文","除非你已尝试对你进行同步正式服务任务投影，才由你完成对你的同步正式服务任务投影。",{},false,false,false,true,false,"GR-O11","必要条件.除非才由子句",{},"21",false,{},false,false,"P"},
                };
                组=动作对照;
            }
            if (省才) {
                static const 例 无标记后件[]{
                    {"必要条件.只有省才完成全文","只有你已尝试对你进行同步正式服务任务投影，你完成对你的同步正式服务任务投影。",{},false,false,false,true,false,"GR-O11","必要条件.只有省才完成子句",{},"21",false,{},false,false,"P"},
                };
                组=无标记后件;
            }
            if (单谓组) {
                动作材料={
                {"动作发生.完成了全文","你完成了对你的同步正式服务任务投影。",{},false,false,false,false,false,"","动作发生.完成了子句",{},"2",false,{},false,true},
                {"动作发生.目标前置完成了全文","你对你完成了同步正式服务任务投影。",{},false,false,false,false,false,"","动作发生.目标前置完成了子句",{},"2",false,{},false,true},
                {"动作发生.已然完成了全文","你已经完成了对你的同步正式服务任务投影。",{},false,false,false,false,false,"","动作发生.已然完成了子句",{},"2",false,{},false,true},
                {"动作发生.目标前置没完成全文","你对你没完成同步正式服务任务投影。",{},false,false,false,false,true,"","动作发生.目标前置没完成子句",{},"2",false,{},false,true},
                {"动作发生.目标前置没有完成全文","你对你没有完成同步正式服务任务投影。",{},false,false,false,false,true,"","动作发生.目标前置没有完成子句",{},"2",false,{},false,true},
                {"动作发生.已然对目标完成了全文","你已经对你完成了同步正式服务任务投影。",{},false,false,false,false,false,"","动作发生.已然对目标完成了子句",{},"2",false,{},false,true},
                {"动作发生.目标前置已然完成全文","你对你已经完成同步正式服务任务投影。",{},false,false,false,false,false,"","动作发生.目标前置已然完成子句",{},"2",false,{},false,true},
                {"动作发生.目标前置已完成全文","你对你已完成同步正式服务任务投影。",{},false,false,false,false,false,"","动作发生.目标前置已完成子句",{},"2",false,{},false,true},
                {"动作发生.对目标已完成全文","你已对你完成同步正式服务任务投影。",{},false,false,false,false,false,"","动作发生.对目标已完成子句",{},"2",false,{},false,false},
                {"动作发生.对目标已经完成全文","你已经对你完成同步正式服务任务投影。",{},false,false,false,false,false,"","动作发生.对目标已经完成子句",{},"2",false,{},false,false},
                {"动作发生.对目标否定完成全文","你没有对你完成同步正式服务任务投影。",{},false,false,false,false,true,"","动作发生.对目标否定完成子句",{},"2",false,{},false,false},
                {"动作发生.没对目标完成全文","你没对你完成同步正式服务任务投影。",{},false,false,false,false,true,"","动作发生.没对目标完成子句",{},"2",false,{},false,false},
                };
                const std::span<const 例> 单项{动作材料};
                组=单关系验收=="knowledge-host-aspect" ? 单项.first(5) : 单项.subspan(5);
                static const 例 宾项对照[]{
                    {"动作发生.已完成了全文","你已完成了对你的同步正式服务任务投影。",{},false,false,false,false,false,"","动作发生.已完成了子句",{},"2",false,{},false,true},
                    {"动作发生.已对目标完成了全文","你已对你完成了同步正式服务任务投影。",{},false,false,false,false,false,"","动作发生.已对目标完成了子句",{},"2",false,{},false,true},
                };
                static const 例 否定对照[]{
                    {"动作发生.并没完成全文","你并没完成对你的同步正式服务任务投影。",{},false,false,false,false,true,"","动作发生.并没完成子句",{},"2",false,{},false,true},
                    {"动作发生.并没有完成全文","你并没有完成对你的同步正式服务任务投影。",{},false,false,false,false,true,"","动作发生.并没有完成子句",{},"2",false,{},false,true},
                    {"动作发生.根本没完成全文","你根本没完成对你的同步正式服务任务投影。",{},false,false,false,false,true,"","动作发生.根本没完成子句",{},"2",false,{},false,true},
                    {"动作发生.根本没有完成全文","你根本没有完成对你的同步正式服务任务投影。",{},false,false,false,false,true,"","动作发生.根本没有完成子句",{},"2",false,{},false,true},
                };
                if (动宾组) 组=宾项对照;
                if (事件否定组) 组=否定对照;
            }
        }
        if (并举组 || 双目标组) {
            static const 例 平行材料[]{
                {"篇章并列.前后项也全文","隔离甲员也是人类，隔离乙员也是人类。",D::并列,false,false,false,false,false,"GR-O11","篇章并列.前后项也子句"},
                {"篇章并列.前后项也属于全文","隔离乙员也属于人类，隔离甲员也属于人类。",D::并列,true,false,false,false,false,"GR-O11","篇章并列.前后项也属于子句"},
                {"篇章并列.后项亦全文","隔离甲员是人类，隔离乙员亦是人类。",D::并列,false,false,false,false,false,"GR-O11","篇章并列.后项亦子句"},
                {"篇章并列.后项亦属于全文","隔离乙员属于人类，隔离甲员亦属于人类。",D::并列,true,false,false,false,false,"GR-O11","篇章并列.后项亦属于子句"},
                {"篇章共享主体完成动作.又又全文","你又完成了对隔离甲员的同步正式服务任务投影，又完成了对隔离乙员的同步正式服务任务投影。",D::并列,false,false,false,false,false,"GR-A03","篇章共享主体完成动作.又又子句",{},"22",true},
                {"篇章共享主体完成动作.既又全文","你既完成了对隔离乙员的同步正式服务任务投影，又完成了对隔离甲员的同步正式服务任务投影。",D::并列,true,false,false,false,false,"GR-A03","篇章共享主体完成动作.既又子句",{},"22",true},
                {"篇章共享主体完成动作.既也全文","你既完成了对隔离甲员的同步正式服务任务投影，也完成了对隔离乙员的同步正式服务任务投影。",D::并列,false,false,false,false,false,"GR-A03","篇章共享主体完成动作.既也子句",{},"22",true},
                {"篇章共享主体完成动作.并全文","你完成了对隔离乙员的同步正式服务任务投影，并完成了对隔离甲员的同步正式服务任务投影。",D::并列,true,false,false,false,false,"GR-A03","篇章共享主体完成动作.并子句",{},"22",true},
                {"篇章共享主体完成动作.还全文","你完成了对隔离甲员的同步正式服务任务投影，还对隔离乙员完成了同步正式服务任务投影。",D::并列,false,false,false,false,false,"GR-A03","篇章共享主体完成动作.还子句",{},"22",true},
                {"篇章共享主体完成动作.也全文","你完成了对隔离乙员的同步正式服务任务投影，也完成了对隔离甲员的同步正式服务任务投影。",D::并列,true,false,false,false,false,"GR-A03","篇章共享主体完成动作.也子句",{},"22",true},
                {"篇章共享主体完成动作.一方面另一方面全文","你一方面完成了对隔离甲员的同步正式服务任务投影，另一方面完成了对隔离乙员的同步正式服务任务投影。",D::并列,false,false,false,false,false,"GR-A03","篇章共享主体完成动作.一方面另一方面子句",{},"22",true},
                {"篇章时间顺序.共享主体便尝试全文","你完成了对隔离乙员的同步正式服务任务投影，便尝试对隔离甲员进行同步正式服务任务投影。",D::时间顺序,true,false,false,false,false,"GR-A03","篇章时间顺序.共享主体便尝试子句",{},"21",true},
            };
            const std::span<const 例> 各项{平行材料};
            static const 例 共主新组[]{
                {"篇章共享主体完成动作.此外还全文","你完成了对隔离甲员的同步正式服务任务投影，此外还对隔离乙员完成了同步正式服务任务投影。",D::并列,false,false,false,false,false,"GR-A03","篇章共享主体完成动作.此外还子句",{},"22",true},
                {"篇章共享主体完成动作.不仅还全文","你不仅完成了对隔离乙员的同步正式服务任务投影，还对隔离甲员完成了同步正式服务任务投影。",D::并列,true,false,false,false,false,"GR-A03","篇章共享主体完成动作.不仅还子句",{},"22",true},
                {"篇章共享主体动作目的.为了而完成全文","你为了完成对隔离乙员的同步正式服务任务投影而完成了对隔离甲员的同步正式服务任务投影。",D::目的,false,false,false,false,false,"GR-A03","篇章共享主体动作目的.为了而完成子句",{},"22",true},
                {"篇章时间顺序.共享主体完成了再尝试全文","你完成了对隔离乙员的同步正式服务任务投影再尝试了对隔离甲员进行同步正式服务任务投影。",D::时间顺序,true,false,false,false,false,"GR-A03","篇章时间顺序.共享主体完成了再尝试子句",{},"21",true},
                {"篇章时间顺序.共享主体一便无逗号尝试全文","你一完成对隔离甲员的同步正式服务任务投影便尝试对隔离乙员进行同步正式服务任务投影。",D::时间顺序,false,false,false,false,false,"GR-A03","篇章时间顺序.共享主体一便无逗号尝试子句",{},"21",true},
                {"篇章共享主体动作因果.以致全文","你完成了对隔离乙员的同步正式服务任务投影，以致完成了对隔离甲员的同步正式服务任务投影。",D::因果,true,false,false,false,false,"GR-A03","篇章共享主体动作因果.以致子句",{},"22",true},
            };
            if (双动组合) 组=共主新组;
            else if (并举组) 组=各项.first(4);
            else if (单关系验收=="knowledge-parallel-actions") 组=各项.subspan(4,4);
            else 组=各项.last(4);
        }
        static const 例 列项总括[]{
            {"篇章说明.总之","首先是隔离甲员属于人类，其次是隔离乙员属于人类，总之，隔离乙员是人类。",D::说明,false,false,false,false,false,"GR-O11","篇章说明.总之子句"},
            {"篇章说明.综上所述","首先是隔离乙员属于人类，其次是隔离甲员属于人类，综上所述，隔离甲员是人类。",D::说明,true,false,false,false,false,"GR-O11","篇章说明.综上所述子句"},
            {"篇章说明.总的来说","首先是隔离甲员属于人类，其次是隔离乙员属于人类，总的来说，隔离乙员是人类。",D::说明,false,false,false,false,false,"GR-O11","篇章说明.总的来说子句"},
            {"篇章说明.总而言之","首先是隔离乙员属于人类，其次是隔离甲员属于人类，总而言之，隔离甲员是人类。",D::说明,true,false,false,false,false,"GR-O11","篇章说明.总而言之子句"},
            {"篇章说明.归根到底","首先是隔离甲员属于人类，其次是隔离乙员属于人类，归根到底，隔离乙员是人类。",D::说明,false,false,false,false,false,"GR-O11","篇章说明.归根到底子句"},
        };
        if (总括组) 组=列项总括;
        static const 例 顺序组合[]{
            {"篇章转折.但是","隔离乙员属于人类，但是隔离甲员不是人类。",D::转折,true,false,true,false,false,"","篇章转折.但是子句"},
            {"篇章转折.然而","隔离甲员属于人类，然而隔离乙员不是人类。",D::转折,false,false,true,false,false,"","篇章转折.然而子句"},
            {"篇章转折.不过","隔离乙员属于人类，不过隔离甲员不是人类。",D::转折,true,false,true,false,false,"","篇章转折.不过子句"},
            {"篇章转折.但","隔离甲员属于人类，但隔离乙员不是人类。",D::转折,false,false,true,false,false,"","篇章转折.但子句"},
            {"篇章转折.可","隔离乙员属于人类，可隔离甲员不是人类。",D::转折,true,false,true,false,false,"","篇章转折.可子句"},
        };
        if (次序主张) 组=顺序组合;
        static const 例 事件层次[]{
            {"篇章转折.倒完成全文","你没有对你完成同步正式服务任务投影，你倒完成了对你的同步正式服务任务投影。",D::转折,false,false,false,false,true,"","篇章转折.倒完成子句",{},"22"},
            {"篇章转折.反倒完成全文","你对你没有完成同步正式服务任务投影，你反倒完成了对你的同步正式服务任务投影。",D::转折,false,false,false,false,true,"","篇章转折.反倒完成子句",{},"22"},
            {"篇章转折.而却完成全文","你没对你完成同步正式服务任务投影，而你却完成了对你的同步正式服务任务投影。",D::转折,false,false,false,false,true,"","篇章转折.而却完成子句",{},"22"},
            {"假设条件.一旦就由全文","一旦你完成了对你的同步正式服务任务投影，就由你完成对你的同步正式服务任务投影。",{},false,false,false,true,false,"GR-O11","假设条件.一旦就由子句",{},"22"},
            {"假设条件.一旦紧接就由全文","一旦你完成了对你的同步正式服务任务投影就由你完成对你的同步正式服务任务投影。",{},false,false,false,true,false,"GR-O11","假设条件.一旦紧接就由子句",{},"22"},
            {"篇章时间顺序.后即由完成全文","你完成对你的同步正式服务任务投影后即由你完成了对你的同步正式服务任务投影。",D::时间顺序,false,false,false,false,false,"GR-O11","篇章时间顺序.后即由完成子句",{},"22"},
            {"篇章因果.这样一来全文","你完成了对你的同步正式服务任务投影，这样一来，你完成了对你的同步正式服务任务投影。",D::因果,false,false,false,false,false,"GR-O11","篇章因果.这样一来子句",{},"22"},
            {"篇章转折.不但没有反而完成全文","你不但没有完成对你的同步正式服务任务投影，你反而完成了对你的同步正式服务任务投影。",D::转折,false,false,false,false,true,"GR-O11","篇章转折.不但没有反而完成子句",{},"22"},
        };
        if (前置动) 组=std::span{事件层次}.first(3);
        if (触发动) 组=std::span{事件层次}.subspan(3,4);
        if (转折动) 组=std::span{事件层次}.last(1);
        static const 例 复合前据[]{
            {"篇章并列.固然也全文","隔离甲员固然是人类，隔离乙员也是人类。",D::并列,false,false,false,false,false,"GR-O11","篇章并列.固然也子句"},
            {"篇章因果.补充理由所以","隔离甲员是人类，况且隔离乙员是人类，所以，隔离乙员是人类。",D::因果,false,false,false,false,false,"GR-O11","篇章因果.补充理由所以子句"},
            {"篇章因果.追加理由所以","隔离乙员是人类，加上隔离甲员是人类，所以，隔离甲员是人类。",D::因果,true,false,false,false,false,"GR-O11","篇章因果.追加理由所以子句"},
            {"篇章因果.阶段累积以至于","先隔离甲员是人类，再隔离乙员是人类，以至于隔离乙员是人类。",D::因果,false,false,false,false,false,"GR-O11","篇章因果.阶段累积以至于子句"},
            {"假设条件.跨句设想总括","假定隔离乙员是人类。那么，首先是隔离甲员属于人类，其次是隔离乙员属于人类，总之，隔离乙员是人类。",{},false,false,false,true,false,"GR-O11","假设条件.跨句设想总括子句"},
        };
        if (追加组) 组=std::span{复合前据}.first(1);
        if (前据组) 组=std::span{复合前据}.subspan(1,3);
        if (嵌套组) 组=std::span{复合前据}.last(1);
        const 例 双层[]{
            {"篇章文本顺序.单句后虽然但全文","隔离甲员是人类，虽然隔离乙员乃人类，但隔离甲员属于人类。",D::文本顺序,false,false,false,false,false,"GR-O11","篇章文本顺序.单句后虽然但子句"},
            {"篇章文本顺序.因为所以后单句全文","因为隔离甲员属于人类所以隔离乙员乃人类，隔离乙员是人类。",D::文本顺序,true,false,false,false,false,"GR-O11","篇章文本顺序.因为所以后单句子句"},
        };
        if (层序) 组=std::span{双层}.subspan(前复 ? 1:0,1);
        using 内层=新认知类属内容种类;
        struct 知态例 {
            例 原句;
            bool 外否;
            std::optional<内层> 类属;
        };
        const 知态例 知态组[]{
            {{"认知陈述.知道肯定类属","隔离甲员知道隔离乙员是人类。"},false,内层::类属主张},
            {{"认知陈述.不知道肯定类属","隔离甲员不知道隔离乙员是人类。"},true,内层::类属主张},
            {{"认知陈述.知道否定类属","隔离甲员知道隔离乙员不是人类。"},false,内层::否定类属},
            {{"认知陈述.知道内嵌类属真值","隔离甲员知道隔离乙员是不是人类。"},false,内层::类属真值问},
            {{"认知陈述.不知道内嵌类属真值","隔离甲员不知道隔离乙员是不是人类。"},true,内层::类属真值问},
            {{"认知陈述.知道内嵌取值","隔离甲员知道隔离乙员的温度是多少。"},false,{}},
            {{"认知陈述.不知道内嵌取值","隔离甲员不知道隔离乙员的温度是多少。"},true,{}}
        };
        struct 命题例 {
            例 原句;
            bool 有来源;
            std::optional<新态度种类> 态度;
            bool 外否;
            内层 形状;
        };
        const 命题例 命题组[]{
            {{"期望陈述.类属子句","隔离甲员希望隔离乙员是人类。"},false,新态度种类::期望,false,内层::类属主张},
            {{"引述陈述.类属子句","隔离丙员说隔离乙员是人类。"},true,{},false,内层::类属主张},
            {{"引述陈述.据述类属","据隔离丙员所述，隔离乙员是人类。"},true,{},false,内层::类属主张},
            {{"期望陈述.否定类属子句","隔离甲员希望隔离乙员不是人类。"},false,新态度种类::期望,false,内层::否定类属},
            {{"引述陈述.否定类属子句","隔离丙员说隔离乙员不是人类。"},true,{},false,内层::否定类属},
            {{"引述陈述.否定据述类属","据隔离丙员所述，隔离乙员不是人类。"},true,{},false,内层::否定类属},
            {{"认知引述.说知道肯定类属","隔离丙员说隔离甲员知道隔离乙员是人类。"},true,新态度种类::知道,false,内层::类属主张},
            {{"认知引述.据述知道肯定类属","据隔离丙员所述，隔离甲员知道隔离乙员是人类。"},true,新态度种类::知道,false,内层::类属主张},
            {{"认知引述.说不知道肯定类属","隔离丙员说隔离甲员不知道隔离乙员是人类。"},true,新态度种类::知道,true,内层::类属主张},
            {{"认知引述.据述不知道肯定类属","据隔离丙员所述，隔离甲员不知道隔离乙员是人类。"},true,新态度种类::知道,true,内层::类属主张},
            {{"认知引述.说知道内嵌类属真值","隔离丙员说隔离甲员知道隔离乙员是不是人类。"},true,新态度种类::知道,false,内层::类属真值问},
            {{"认知引述.据述知道内嵌类属真值","据隔离丙员所述，隔离甲员知道隔离乙员是不是人类。"},true,新态度种类::知道,false,内层::类属真值问},
            {{"认知引述.说不知道内嵌类属真值","隔离丙员说隔离甲员不知道隔离乙员是不是人类。"},true,新态度种类::知道,true,内层::类属真值问},
            {{"认知引述.据述不知道内嵌类属真值","据隔离丙员所述，隔离甲员不知道隔离乙员是不是人类。"},true,新态度种类::知道,true,内层::类属真值问},
            {{"认知引述.说理解肯定类属","隔离丙员说隔离甲员理解隔离乙员是人类。"},true,新态度种类::理解,false,内层::类属主张},
            {{"认知引述.据述理解肯定类属","据隔离丙员所述，隔离甲员理解隔离乙员是人类。"},true,新态度种类::理解,false,内层::类属主张},
            {{"认知引述.说不理解肯定类属","隔离丙员说隔离甲员不理解隔离乙员是人类。"},true,新态度种类::理解,true,内层::类属主张},
            {{"认知引述.据述不理解肯定类属","据隔离丙员所述，隔离甲员不理解隔离乙员是人类。"},true,新态度种类::理解,true,内层::类属主张},
            {{"认知引述.说理解内嵌类属真值","隔离丙员说隔离甲员理解隔离乙员是不是人类。"},true,新态度种类::理解,false,内层::类属真值问},
            {{"认知引述.据述理解内嵌类属真值","据隔离丙员所述，隔离甲员理解隔离乙员是不是人类。"},true,新态度种类::理解,false,内层::类属真值问},
            {{"认知引述.说不理解内嵌类属真值","隔离丙员说隔离甲员不理解隔离乙员是不是人类。"},true,新态度种类::理解,true,内层::类属真值问},
            {{"认知引述.据述不理解内嵌类属真值","据隔离丙员所述，隔离甲员不理解隔离乙员是不是人类。"},true,新态度种类::理解,true,内层::类属真值问},
        };
        std::span<const 命题例> 命题;
        std::vector<例> 认知各句;
        if (来源组) {
            const auto 全部=std::span{命题组};
            命题=单关系验收=="knowledge-source-base" ? 全部.first(6)
                : 全部.subspan(单关系验收=="knowledge-source-know" ? 6:14,8);
            for (const auto& v:命题) 认知各句.push_back(v.原句);
            组=认知各句;
        } else if (知态组别) {
            for (const auto& v:知态组) 认知各句.push_back(v.原句);
            组=认知各句;
        }
        const char* 核验阶段="材料准备";
        const 例 量值陈述[]{
            {"特征取值.的数量谓语","隔离甲员的温度，27摄氏度。"},
            {"特征取值.之数量谓语","隔离乙员之温度，18 摄氏度。",{},true}};
        if (量述组) 组=量值陈述;
        const 例 定中量值[]{
            {"特征取值.的为量值","隔离乙员的温度为18 摄氏度。",{},true},
            {"特征取值.之为量值","隔离甲员之温度为27摄氏度。"},
            {"特征取值.之是量值","隔离乙员之温度是18 摄氏度。",{},true}};
        if (定中量述) 组=定中量值;
        const auto check=[&](const 例& row,std::uint64_t 序) -> bool {
            核验阶段="外设接收";
            auto 正文=row.正文;
            if (行为条件) {
                // 不同名称只检验分句槽位。正式投影要求主体与目标都属于自我概念。
                核验阶段="行为条件两端独立取材";
                const auto 检槽=[&](std::string_view 名,const 表达槽取材& 槽)->std::optional<std::string>{
                    const auto it=std::ranges::find_if(目录.信息组,[&](const auto& x){return x.定义.模式标识==名;});
                    if (it==目录.信息组.end()) return {};
                    const bool 有子项=有子项语法条件(*it);
                    if (有子项) {
                        using 判定=新语法子项条件判定;
                        std::vector<新语言含义网> 子网;
                        子网.reserve(2);
                        std::vector<新语法子项绑定> 绑定;
                        for (const auto& 映射:it->定义.映射组) {
                            const auto& 字=映射.槽位字母;
                            if (子网.size()==2 || !槽.contains(字) || (字!="P" && 字!="Q")) return {};
                            const auto 模式名=字=="P" ? "动作发生.条件不完成子句" : "动作发生.条件就不完成子句";
                            const auto 子=std::ranges::find_if(目录.信息组,[&](const auto& x){return x.定义.模式标识==模式名;});
                            if (子==目录.信息组.end() || 有子项语法条件(*子)) return {};
                            const auto 概念=语言.获取结构概念(子->结构概念节点);
                            if (!概念.信息 || 概念.完整保护.empty() || !概念.信息->定义.含义网模板) return {};
                            const auto& 样=子网.emplace_back(*概念.信息->定义.含义网模板);
                            if (样.顶层项组.size()!=1) return {};
                            绑定.push_back({映射.含义角色局部编号,样,样.顶层项组.front().内容引用,子->节点});
                        }
                        if (绑定.size()!=2 || 判定正式语法子项条件(it->可执行语法,绑定)!=判定::成立) return {};
                        std::swap(绑定.front().实际子模式,绑定.back().实际子模式);
                        if (判定正式语法子项条件(it->可执行语法,绑定)!=判定::不成立) return {};
                        std::printf("PAIR mode=%llu exchanged=0\n",it->节点.值);
                    }
                    auto 文=成文正式模式文面(*it,槽);
                    if (!文) return {};
                    const auto 解=匹配正式表达模式(*文,*it);
                    if (解.状态!=表达模式匹配状态::已完成
                        || std::ranges::count_if(解.候选组,[&](const auto& x){return x.材料==槽;})!=1) return {};
                    for(const auto& [键,值]:槽) {
                        auto 缺=槽; 缺.erase(键);
                        if (成文正式模式文面(*it,缺)) return {};
                    }
                    return 文;
                };
                const auto 组合=[&](const char* 前,const char* 后)->std::optional<std::string>{
                    auto p=检槽("动作发生.条件不完成子句",{{"S","你"},{"T",前},{"A","同步正式服务任务投影"}});
                    auto q=检槽("动作发生.条件就不完成子句",{{"S","你"},{"T",后},{"A","同步正式服务任务投影"}});
                    if (!p || !q) return {};
                    return 检槽(row.名,{{"P",*p},{"Q",*q}});
                };
                const auto 异名=组合("隔离甲员","隔离乙员");
                if (!异名 || *异名!=正文) return false;
                std::printf("DISTINCT-SLOTS syntax-only=%s\n",正文.c_str());
                const auto 交换=组合("隔离乙员","隔离甲员");
                if (!交换 || *交换!="你不完成对隔离乙员的同步正式服务任务投影，你就不完成对隔离甲员的同步正式服务任务投影。") return false;
                std::printf("DISTINCT-SLOTS syntax-only=%s\n",交换->c_str());
                const auto 合规=组合("你","你");
                if (!合规) return false;
                正文=*合规;
                std::printf("ADMISSIBLE same-target=%llu text=%s\n",装配.自我->自我存在->值,正文.c_str());
            }
            if (双目标组) {
                核验阶段="同主双目标槽独立性";
                const auto it=std::ranges::find_if(目录.信息组,[&](const auto& x){return x.定义.模式标识==row.名;});
                if (it==目录.信息组.end()) return false;
                // 两个不同名字只作语法槽材料，不能作为这项内部治理动作的正式目标。
                const auto 对照=匹配正式表达模式(row.正文,*it);
                if (对照.状态!=表达模式匹配状态::已完成) return false;
                const auto 词1=row.换位 ? "隔离乙员" : "隔离甲员";
                const auto 词2=row.换位 ? "隔离甲员" : "隔离乙员";
                表达槽取材 槽{{"S","你"},{"T1",词1},{"T2",词2},{"A1","同步正式服务任务投影"},{"A2","同步正式服务任务投影"}};
                if (按正式表达模式成文(*it,槽)!=row.正文
                    || std::ranges::count_if(对照.候选组,[&](const auto& x){return x.材料==槽;})!=1) return false;
                for (const auto key:{"T1","T2"}) {
                    auto 少=槽;
                    少.erase(key);
                    if (按正式表达模式成文(*it,少)) return false;
                }
                槽.at("T1")="你";
                槽.at("T2")="你";
                const auto 合规=按正式表达模式成文(*it,槽);
                if (!合规 || 合规->empty()) return false;
                正文=*合规;
                std::printf("SLOTS mode=%llu T1=%s T2=%s required=2 intake=%s\n",it->节点.值,词1,词2,正文.c_str());
            }
            std::vector<基础联合节点快照> 组成前态;
            if (row.量化) {
                for (auto id : {*甲,*乙}) {
                    const auto r=服务.存在服务.读取存在直接组成保护(id);
                    if (r.状态!=基础结构操作状态::已完成 || r.前提已变化 || r.预期节点组.empty()) return false;
                    组成前态.insert(组成前态.end(),r.预期节点组.begin(),r.预期节点组.end());
                }
            }
            const auto 采样=std::chrono::duration_cast<std::chrono::nanoseconds>(
                std::chrono::system_clock::now().time_since_epoch()).count();
            if (外设.更新接收(*窗.定位,序,正文,{新状态时间语义::实例绝对UTC,采样+1'000'000})
                !=新外设事实状态::已完成) return {};
            const auto M=外设.查找消息({std::string(会话),std::string(窗口),新外设消息方向::接收,序});
            if (!M || M->UTF8正文!=正文) return {};
            核验阶段="接收认知推进";
            const auto 观察=当前->接收认知.推进一次({});
            std::printf("INTAKE name=%s M=%llu stage=%d reason=%s\n",row.名,M->消息节点.值,
                观察 ? static_cast<int>(观察->阶段):-1,观察 ? 观察->原因.c_str():"none");
            if (!观察 || 观察->M!=M->消息节点 || 观察->阶段!=接收需求认知阶段::已保存场景信息
                || !观察->U || !观察->S || 观察->D
                || (量问组 ? !观察->原因.starts_with("已独立读回同源正式语言疑问；已取得受保护的待求项：I64=23；单位="+std::to_string(单位.值)+"；同窗正式回答已入列：")
                   : 观察->原因!=(问句组 ? "已独立读回同源正式语言疑问；正式回答未入列：未确定唯一待求及句型":"已独立读回同源正式语言陈述"))) return {};
            核验阶段="正式角色与统一含义独读";
            const auto 角色=语言.读取正式消息角色(M->消息节点,新外设消息方向::接收);
            const auto 长=static_cast<std::uint64_t>(std::ranges::count_if(正文,
                [](unsigned char 字){return (字&0xc0u)!=0x80u;}));
            const 新接收认知来源键 源{M->消息节点,0,长,{}};
            const auto 独读=语言.读取正式接收统一含义(源);
            if (角色.状态!=新接收指代调用状态::已完成 || !角色.信息 || !角色.信息->事实
                || !角色.信息->说话者 || !角色.信息->受话者 || 独读.状态!=AS::已采用
                || !独读.信息 || 独读.完整保护.empty() || 独读.信息->节点!=*观察->U
                || 独读.信息->来源!=源 || 独读.信息->原文材料!=M->正文材料节点
                || 独读.信息->说话者!=*角色.信息->说话者 || 独读.信息->受话者!=*角色.信息->受话者
                || 语言.读取接收需求含义(源).状态!=AS::未找到) return {};
            const auto& 网=独读.信息->网;
            if (网.所属语言场景!=*观察->S || 网.顶层项组.size()!=1 || 网.顶层项组.front().表达用途!=(问句组 ? 新表达用途::疑问:新表达用途::陈述)) return false;
            const auto 模式=std::ranges::find_if(目录.信息组,[&](const auto& x){return x.定义.模式标识==row.名;});
            if (模式==目录.信息组.end()) return false;
            核验阶段="模式与角色独立核对";
            if (知态组别 || 来源组) {
                const auto 结构=语言.获取结构概念(模式->结构概念节点);
                const auto 复读=语言.获取表达模式(模式->节点,服务.词服务);
                if (!结构.信息 || 结构.完整保护.empty() || !复读.信息 || 复读.完整保护.empty()
                    || 复读.信息->定义!=模式->定义 || 复读.信息->可执行语法!=模式->可执行语法) return false;
                const auto 对照=[&](const 新语言含义网& 实网,int 次) {
                    if (来源组) {
                        const auto& 预期=命题[序-1];
                        const auto 义=读取认知内嵌类属(实网);
                        if (!义 || 义->态度!=预期.态度 || 义->外层否定!=预期.外否 || 义->内层形状!=预期.形状
                            || (义->引述项!=nullptr)!=预期.有来源) return false;
                        const auto 码=[](const 新表达指称* 词) {
                            const auto* v=std::get_if<新绑定指称>(词);
                            return v ? v->节点 : 稳定编码{};
                        };
                        const auto A=码(义->原说话者),H=码(义->持有者),X=码(义->内层主体),C=码(义->类属);
                        if (A!=(预期.有来源 ? *丙:稳定编码{}) || H!=(预期.态度 ? *甲:稳定编码{})
                            || X!=*乙 || C!=*当前->人类存在概念节点
                            || (预期.有来源 && (A==*角色.信息->说话者 || A==*角色.信息->受话者))) return false;
                        const auto& 已用=义->根->所用知识组;
                        if (次==0 ? 已用!=std::vector{模式->节点} : !已用.empty()) return false;
                        std::printf("SCOPE read=%d mode=%llu A=%llu H=%llu X=%llu C=%llu attitude=%u outer=%d negative=%d truth=%d\n",
                            次,模式->节点.值,A.值,H.值,X.值,C.值,义->态度 ? static_cast<unsigned>(*义->态度):0u,
                            义->外层否定,义->内层形状==内层::否定类属,义->内层形状==内层::类属真值问);
                        return true;
                    }
                    const auto& 预期知态=知态组[序-1];
                    const auto 端=读取知态内容(实网);
                    const auto* H=端 ? std::get_if<新绑定指称>(端->持有者):nullptr;
                    if (!H || H->节点!=*甲 || 端->外层否定!=预期知态.外否) return false;
                    // 已采用 U 在根上记录全文模式。正文独解从候选的模式字段取证，不重复挂在根上。
                    const auto& 知识=端->根->所用知识组;
                    std::printf("ROOT read=%d modeCount=%zu mode=%llu\n",次,知识.size(),知识.empty()?0ULL:知识.front().值);
                    if (次==0 ? 知识!=std::vector{模式->节点} : !知识.empty()) return false;
                    if (预期知态.类属) {
                        const auto 义=读取认知内嵌类属(实网);
                        const auto* X=义 ? std::get_if<新绑定指称>(义->内层主体):nullptr;
                        const auto* C=义 ? std::get_if<新绑定指称>(义->类属):nullptr;
                        if (!X || !C || X->节点!=*乙 || C->节点!=*当前->人类存在概念节点
                            || 义->内层形状!=*预期知态.类属) return false;
                        std::printf("MIND read=%d H=%llu outer=%d X=%llu C=%llu negative=%d truth=%d\n",次,
                            H->节点.值,端->外层否定,X->节点.值,C->节点.值,义->内层形状==内层::否定类属,义->内层形状==内层::类属真值问);
                        return true;
                    }
                    const auto 义=读取认知内嵌关系(实网);
                    const auto* r=义 ? std::get_if<新关系含义单元>(&义->内容项->内容):nullptr;
                    if (!r || !有效(r->定义)) return false;
                    const auto a=读取特征取值外参(*r);
                    const auto* v=a ? std::get_if<新疑问代词实例>(&a->值->取值):nullptr;
                    if (!v || v->询问内容!=义->内容项->编号 || v->待求类型概念!=ft || a->类型->节点!=ft
                        || a->对象->节点!=*乙 || a->值->待求单位!=单位) return false;
                    std::printf("MIND read=%d H=%llu outer=%d E=%llu C=%llu R=%llu scope=%lld unit=%llu\n",次,
                        H->节点.值,端->外层否定,a->对象->节点.值,a->类型->节点.值,r->定义.值,
                        static_cast<long long>(v->询问内容),单位.值);
                    return true;
                };
                if (!核(对照(网,0),"original cognition scope")) return false;
                核验阶段="知态原视角成文及正文独读";
                std::optional<新理解预览独立读回证据> 证;
                const auto 文=当前->接收认知.从正式接收信息成文(源,
                    {M->消息节点,*角色.信息->说话者,*角色.信息->受话者,正式现实根},{},&证);
                std::printf("COG name=%s sc=%llu mode=%llu M=%llu U=%llu S=%llu speaker=%llu receiver=%llu status=%u text=%s\n",
                    row.名,模式->结构概念节点.值,模式->节点.值,M->消息节点.值,观察->U->值,观察->S->值,
                    角色.信息->说话者->值,角色.信息->受话者->值,static_cast<unsigned>(文.状态),文.信息 ? 文.信息->c_str():"");
                if (!核(文.状态==新语言分界工程状态::已完成 && 文.信息 && *文.信息==正文 && 证,
                    "original cognition text and evidence")) return false;
                std::printf("REPARSE M=%llu original=%llu parsed=%llu\n",M->消息节点.值,证->原全文模式.值,证->理解模式.值);
                return 核(证->来源==源 && 证->原含义==*观察->U && 证->原正文材料==M->正文材料节点
                    && 证->原说话者==*角色.信息->说话者 && 证->原受话者==*角色.信息->受话者,
                    "same cognition origin and roles")
                    && 核(证->原全文模式==模式->节点 && 证->理解模式==模式->节点,"same cognition full pattern")
                    && 核(对照(证->含义网,1),"independent cognition scope")
                    && 核(正式含义语义等价(网,证->含义网),"same speaker cognition roundtrip");
            }
            if (选问组 || 共类组) {
                const auto sc=语言.获取结构概念(模式->结构概念节点);
                const auto 复读=语言.获取表达模式(模式->节点,服务.词服务);
                if (!sc.信息 || sc.完整保护.empty() || !复读.信息 || 复读.完整保护.empty()
                    || 复读.信息->定义!=模式->定义 || 复读.信息->可执行语法!=模式->可执行语法
                    || 复读.信息->结构概念节点!=模式->结构概念节点) return false;
                const auto 第一=row.换位 ? 别类:*当前->人类存在概念节点;
                const auto 第二=row.换位 ? *当前->人类存在概念节点:别类;
                const auto 对象=row.换位 ? *乙:*甲;
                const auto 子名=共类组 ? std::string(row.名).substr(0,std::string(row.名).size()-std::string("全文").size())+"子句":std::string{};
                稳定编码 子模式{},依据{};
                if (共类组) {
                    const auto 录=std::ranges::find_if(目录.信息组,[&](const auto& x){return x.定义.模式标识==子名;});
                    if (录==目录.信息组.end()) return false;
                    const auto 子=语言.获取表达模式(录->节点,服务.词服务);
                    if (!子.信息 || 子.完整保护.empty() || 子.信息->定义!=录->定义
                        || 子.信息->结构概念节点!=模式->结构概念节点 || 子.信息->可执行语法!=模式->可执行语法
                        || 子.信息->定义.适用语法编号组!=模式->定义.适用语法编号组) return false;
                    子模式=录->节点;
                    for (const auto& id:录->定义.适用语法编号组) {
                        const auto r=std::ranges::find_if(规则集.信息组,[&](const auto& x){return x.定义.编号==id;});
                        if (r==规则集.信息组.end() || !r->定义.角色出现数) return false;
                        if (r->定义.角色出现数->局部角色!="X") continue;
                        if (!r->定义.依据语法规则 || r->定义.角色出现数->最少!=1 || r->定义.角色出现数->最多!=1) return false;
                        const auto 据=语言.获取语法规则(*r->定义.依据语法规则);
                        if (!据.信息 || 据.信息->定义.编号!="GR-A03" || 据.信息->语言节点!=lang) return false;
                        依据=据.信息->节点;
                    }
                    if (!有效(依据)) return false;
                }
                if (分布组) {
                    const auto& 固定=复读.信息->固定词条节点组;
                    if (固定.size()!=3) return false;
                    const auto 词=服务.词服务.获取词条(固定.at(1));
                    if (!词.信息 || 词.信息->语言节点!=lang || 词.信息->规范化词面!="和") return false;
                    const auto 配置=匹配正式表达模式(正文,*复读.信息);
                    const auto 缺词=匹配正式表达模式("和是人类隔离试验类。",*复读.信息);
                    const 表达槽取材 预期槽{{"X","和"},{"A","人类"},{"B","隔离试验类"}};
                    if (!核(配置.状态==表达模式匹配状态::已完成 && 缺词.状态==表达模式匹配状态::已完成
                        && 缺词.候选组.empty() && std::ranges::count_if(配置.候选组,[&](const auto& x) {
                            return x.材料==预期槽 && x.出现组.size()==3 && x.出现组.front().字节起点==0
                                && x.出现组.front().字节长度==std::string_view("和").size();
                        })==1,"name occurrence cannot discharge a separate conjunction")) return false;
                    std::printf("PLACEMENT token=%llu subject=%llu missing=0 mode=%llu\n",
                        词.信息->节点.值,对象.值,模式->节点.值);
                }
                constexpr std::array<unsigned,6> 逐项否定{2,1,3,0,3,3};
                const auto 否定位=续否组 ? 逐项否定.at(单项复核 ? 3 : 序-1):极性组 ? (row.换位 ? 1u:3u):0u;
                const auto 否数=(否定位&1u)+(否定位>>1);
                const auto 核配对=[&](const 新语言含义网& 内容,bool 重读){
                    const auto 嵌入=共类组 && 重读;
                    const std::size_t 数=列项组 ? 3u:2u;
                    if (内容.顶层项组.size()!=1 || 内容.顶层项组.front().表达用途!=(共类组 ? 新表达用途::陈述:新表达用途::疑问)
                        || 内容.内容项组.size()!=数+否数+(嵌入 ? 2u:1u)) return false;
                    auto 根=std::ranges::find(内容.内容项组,内容.顶层项组.front().内容引用,&新含义内容项::编号);
                    if (根==内容.内容项组.end()) return false;
                    if (嵌入) {
                        const auto* 理解=std::get_if<新内容算子>(&根->内容);
                        if (!理解 || 理解->态度种类!=新态度种类::理解 || 理解->内容引用组.size()!=1) return false;
                        根=std::ranges::find(内容.内容项组,理解->内容引用组.front(),&新含义内容项::编号);
                    }
                    if (根==内容.内容项组.end() || 根->所用知识组!=std::vector{嵌入 ? 子模式:模式->节点}) return false;
                    const auto 并列=读取内联并列归类(内容,*根);
                    const auto 选择=读取内联类属单选(内容,*根);
                    if (共类组 ? (!并列 || 并列->size()!=数 || 选择):(!选择 || 并列)) return false;
                    const std::array 预期{第一,第二,末类};
                    新含义原文范围 共用{};
                    std::int64_t 前末{};
                    for (std::size_t j=0;j<数;++j) {
                        if (共类组 && (并列->at(j).否定!=nullptr)!=(((否定位>>j)&1u)!=0)) return false;
                        const auto& 项=*(共类组 ? 并列->at(j).叶:选择->at(j));
                        const auto* x=std::get_if<新静态含义单元>(&项.内容);
                        const auto* 主=x ? std::get_if<新绑定指称>(&x->主体):nullptr;
                        const auto* c=x ? std::get_if<新概念归属谓项>(&x->谓项):nullptr;
                        const auto* 类=c ? std::get_if<新绑定指称>(&c->概念):nullptr;
                        if (!主 || 主->节点!=对象 || !类 || 类->节点!=预期.at(j) || 项.原文范围组.size()!=2) return false;
                        const auto& 段=项.原文范围组;
                        if (!j) {
                            共用=段.front();
                            前末=共用.起始+共用.长度;
                        }
                        if (共用!=段.front() || 共用.长度<=0 || 段.back().起始<前末 || 段.back().长度<=0) return false;
                        前末=段.back().起始+段.back().长度;
                    }
                    return true;
                };
                if (!核(核配对(网,false),"shared subject, ordered categories and local polarity")) return false;
                std::optional<新理解预览独立读回证据> 证;
                const auto 文=当前->接收认知.从正式接收信息成文(源,
                    {M->消息节点,*角色.信息->说话者,*角色.信息->受话者,正式现实根},{},&证);
                if (共类组) {
                    if (列项组 || 极性组 || 名项组 || 续否组) std::printf("COORD mode=%llu name=%s C=%llu neg=%u count=%u mask=%u\n",
                        模式->节点.值,row.名,末类.值,否数,列项组 ? 3u:2u,否定位);
                    std::printf("SHARED M=%llu U=%llu S=%llu sc=%llu mode=%llu child=%llu rule=%llu X=%llu A=%llu B=%llu status=%u text=%s\n",
                        M->消息节点.值,观察->U->值,观察->S->值,模式->结构概念节点.值,模式->节点.值,子模式.值,依据.值,对象.值,
                        第一.值,第二.值,static_cast<unsigned>(文.状态),文.信息 ? 文.信息->c_str():"-");
                    return 核(文.状态==新语言分界工程状态::已完成 && 文.信息 && *文.信息=="我理解"+正文 && 证
                        && 证->来源==源 && 证->原含义==*观察->U && 证->原说话者==*角色.信息->说话者
                        && 证->原受话者==*角色.信息->受话者 && 证->原全文模式==模式->节点
                        && 证->原正文材料==M->正文材料节点 && 核配对(证->含义网,true),"embedded parallel subjects and ranges");
                }
                std::printf("ALTERNATIVES M=%llu U=%llu S=%llu sc=%llu mode=%llu X=%llu A=%llu B=%llu text=%s\n",
                    M->消息节点.值,观察->U->值,观察->S->值,模式->结构概念节点.值,模式->节点.值,对象.值,第一.值,第二.值,
                    文.信息 ? 文.信息->c_str():"-");
                return 核(文.状态==新语言分界工程状态::已完成 && 文.信息 && *文.信息==正文 && 证 && 证->来源==源
                    && 证->原含义==*观察->U && 证->原说话者==*角色.信息->说话者 && 证->原受话者==*角色.信息->受话者
                    && 证->原全文模式==模式->节点 && 证->理解模式==模式->节点 && 证->原正文材料==M->正文材料节点
                    && 核配对(证->含义网,true) && 正式含义语义等价(网,证->含义网),"choice scope and order roundtrip");
            }
            if (量述组) {
                核验阶段="数量谓语来源和角色";
                const auto 结构=语言.获取结构概念(模式->结构概念节点);
                const auto 读=语言.获取表达模式(模式->节点,服务.词服务);
                if (!读.信息 || !结构.信息 || 读.完整保护.empty() || 结构.完整保护.empty()
                    || 读.信息->定义!=模式->定义 || !结构.信息->定义.含义网模板
                    || 网.内容项组.size()!=1 || 网.内容项组.front().所用知识组!=std::vector{模式->节点}) return false;
                const auto& 次序=读.信息->可执行语法;
                if (std::ranges::count(次序,新语言可执行语法约束{新语法角色先后约束{"E","C"}})!=1
                    || std::ranges::count(次序,新语言可执行语法约束{新语法角色先后约束{"C","V"}})!=1) return false;
                const auto& 项=网.内容项组.front();
                const auto* r=std::get_if<新关系含义单元>(&项.内容);
                if (!r || !有效(r->定义) || 项.原文范围组.size()!=3) return false;
                const auto a=读取特征取值外参(*r);
                const auto* v=a ? std::get_if<新类型化表达值>(&a->值->取值):nullptr;
                const auto* n=v ? std::get_if<std::int64_t>(&v->准确值):nullptr;
                if (!n || *n!=(row.换位 ? 18:27) || 有效(a->值->待求单位) || v->单位!=单位 || v->类型!=ft
                    || a->对象->节点!=(row.换位 ? *乙:*甲) || a->类型->节点!=ft) return false;
                const auto& 位=项.原文范围组;
                std::printf("BOUND positions=%lld+%lld,%lld+%lld,%lld+%lld expected=%s\n",
                    位[0].起始,位[0].长度,位[1].起始,位[1].长度,位[2].起始,位[2].长度,row.正文.c_str());
                if (位[0].起始!=0 || 位[0].长度!=4 || 位[1].起始!=5 || 位[1].长度!=2
                    || 位[2].起始!=8 || 位[2].长度!=(row.换位 ? 6:5)) return false;
                核验阶段="实际数量主张成文与独解";
                const auto 文=当前->接收认知.从正式接收信息成文(源,
                    {M->消息节点,*角色.信息->说话者,*角色.信息->受话者,正式现实根},{});
                std::printf("QUANTITY name=%s sc=%llu mode=%llu M=%llu U=%llu S=%llu R=%llu E=%llu C=%llu unit=%llu n=%lld status=%u text=%s\n",
                    row.名,模式->结构概念节点.值,模式->节点.值,M->消息节点.值,观察->U->值,观察->S->值,r->定义.值,
                    a->对象->节点.值,ft.值,单位.值,*n,static_cast<unsigned>(文.状态),文.信息 ? 文.信息->c_str():"-");
                if (文.状态!=新语言分界工程状态::已完成 || !文.信息 || 文.信息->empty()) return false;
                if (!定中量述) return true;
                using 分界=新语言分界工程状态;
                std::map<std::string,稳定编码> 依据;
                for (const auto& id:读.信息->定义.适用语法编号组) {
                    const auto 规=std::ranges::find_if(规则集.信息组,[&](const auto& x){return x.定义.编号==id;});
                    if (规==规则集.信息组.end() || !规->定义.依据语法规则) return false;
                    if (!规->定义.角色先后) continue;
                    const auto 原=语言.获取语法规则(*规->定义.依据语法规则);
                    if (!原.信息 || 原.信息->语言节点!=lang) return false;
                    const auto& 序=*规->定义.角色先后;
                    const auto& 键=原.信息->定义.编号;
                    if ((键=="GR-O03" && 序!=新语法角色先后约束{"E","C"})
                        || (键=="GR-O01" && 序!=新语法角色先后约束{"C","V"})
                        || !依据.emplace(键,原.信息->节点).second) return false;
                }
                if (!依据.contains("GR-O03") || !依据.contains("GR-O01")) return false;
                const auto 分槽=匹配正式表达模式(row.正文,*读.信息);
                if (分槽.状态!=表达模式匹配状态::已完成 || 分槽.候选组.size()!=1) return false;
                const auto& 原槽=分槽.候选组.front().材料;
                if (原槽.size()!=3 || !原槽.contains("V")) return false;
                const auto 原值=语言.读取显式带单位I64(lang,原槽.at("V"),服务.词服务);
                if (原值.状态!=分界::已完成 || !原值.信息 || 原值.信息->保护.empty()
                    || 原值.信息->值!=*n || 原值.信息->单位!=v->单位) return false;
                const auto 词=服务.词服务.获取词条(原值.信息->词条);
                if (!词.信息 || 词.信息->语言节点!=lang) return false;
                const auto 数串=std::to_string(*n);
                const auto& 量名=词.信息->规范化词面;
                const auto 裸=语言.读取显式带单位I64(lang,数串,服务.词服务);
                const auto 重=语言.读取显式带单位I64(lang,数串+量名+量名,服务.词服务);
                if (裸.状态!=分界::输入拒绝 || 裸.信息 || 重.状态!=分界::未找到 || 重.信息) return false;
                const auto 量串=数串+" "+量名;
                if (!文.信息->ends_with(量串+"。")) return false;
                const auto 回值=语言.读取显式带单位I64(lang,文.信息->substr(文.信息->size()-量串.size()-std::string_view("。").size(),量串.size()),服务.词服务);
                if (回值.状态!=分界::已完成 || !回值.信息 || 回值.信息->保护.empty()
                    || 回值.信息->值!=*n || 回值.信息->单位!=v->单位 || 回值.信息->词条!=原值.信息->词条) return false;
                std::printf("MEASURE mode=%llu EC=%llu CV=%llu word=%llu unit=%llu n=%lld bare-rejected=1 repeated-unknown=1\n",
                    模式->节点.值,依据.at("GR-O03").值,依据.at("GR-O01").值,回值.信息->词条.值,回值.信息->单位.值,*n);
                return true;
            }
            if (量问组) {
                if (网.内容项组.size()!=2) return false;
                const auto& 根=网.内容项组.front().编号==网.顶层项组.front().内容引用 ? 网.内容项组.front():网.内容项组.back();
                const auto* 问=std::get_if<新内容算子>(&根.内容);
                if (!问 || 问->种类!=新内容算子种类::态度 || 问->态度种类!=新态度种类::询问
                    || 问->确认范围!=新确认范围::填项内容 || 问->内容引用组.size()!=1 || 问->角色组.size()!=2
                    || 根.所用知识组!=std::vector{模式->节点} || 网.内容项组.size()!=2) return false;
                const auto 叶=std::ranges::find(网.内容项组,问->内容引用组.front(),&新含义内容项::编号);
                if (叶==网.内容项组.end() || 叶->原文范围组.size()!=3 || 叶->所用知识组.size()!=1) return false;
                const auto* r=std::get_if<新关系含义单元>(&叶->内容);
                if (!r || !有效(r->定义)) return false;
                const auto a=读取特征取值外参(*r);
                const auto* v=a ? std::get_if<新疑问代词实例>(&a->值->取值):nullptr;
                if (!v || v->询问内容!=根.编号 || v->待求类型概念!=ft || a->类型->节点!=ft
                    || a->对象->节点!=(row.换位 ? *乙:*甲) || a->值->待求单位!=单位) return false;
                const auto 核序=[&](稳定编码 节点,bool 问项) {
                    const auto 读=语言.获取表达模式(节点,服务.词服务);
                    if (!读.信息 || 读.完整保护.empty()) return false;
                    const auto& g=读.信息->可执行语法;
                    return std::ranges::count(g,新语言可执行语法约束{新语法角色先后约束{"E","C"}})==1
                        && std::ranges::count(g,新语言可执行语法约束{新语法角色先后约束{"C","V"}})==(问项 ? 1:0);
                };
                if (!核序(模式->节点,true)) return false;
                核验阶段="独读原问同源正式回答";
                std::vector<基础联合节点快照> 保护;
                const auto 答=语言.读取出站具体表达(*观察->U,&保护);
                if (!答 || !答->所用回答句式 || 保护.empty() || !核序(*答->所用回答句式,false)
                    || 答->含义网.内容项组.size()!=1 || 答->含义网.顶层项组.size()!=1
                    || 答->含义网.顶层项组.front().表达用途!=新表达用途::陈述) return false;
                const auto* rr=std::get_if<新关系含义单元>(&答->含义网.内容项组.front().内容);
                if (!rr || rr->定义!=r->定义) return false;
                const auto b=读取特征取值外参(*rr);
                const auto* z=b ? std::get_if<新类型化表达值>(&b->值->取值):nullptr;
                const auto* n=z ? std::get_if<std::int64_t>(&z->准确值):nullptr;
                if (!n || *n!=23 || z->类型!=ft || z->单位!=单位 || b->类型->节点!=ft
                    || b->对象->节点!=a->对象->节点 || 有效(b->值->待求单位)) return false;
                std::printf("MEASURE sc=%llu mode=%llu U=%llu S=%llu R=%llu E=%llu C=%llu unit=%llu Q=%lld Vpos=%lld reply=%llu pattern=%llu text=%s\n",
                    模式->结构概念节点.值,模式->节点.值,观察->U->值,观察->S->值,r->定义.值,a->对象->节点.值,ft.值,单位.值,
                    根.编号,叶->原文范围组.back().起始,答->节点.值,答->所用回答句式->值,答->候选话语原文.c_str());
                std::optional<新理解预览独立读回证据> 证;
                const auto 还原=当前->接收认知.从正式接收信息成文(源,
                    {M->消息节点,*角色.信息->说话者,*角色.信息->受话者,正式现实根},{},&证);
                std::printf("QUESTION mode=%llu status=%u text=%s\n",模式->节点.值,static_cast<unsigned>(还原.状态),
                    还原.信息 ? 还原.信息->c_str():"-");
                std::string 预期正文 = row.换位 ? "隔离乙员" : "隔离甲员";
                if (!核(还原.状态==新语言分界工程状态::已完成 && 还原.信息
                    && *还原.信息==正文 && 证 && 证->来源==源 && 证->原含义==*观察->U
                    && 证->原正文材料==M->正文材料节点 && 证->原说话者==*角色.信息->说话者
                    && 证->原受话者==*角色.信息->受话者 && 证->原全文模式==模式->节点
                    && 证->理解模式==模式->节点 && 正式含义语义等价(网,证->含义网),"same typed question and source mode")) return false;
                std::printf("TYPED original=%llu restored=%llu speaker=%llu listener=%llu same=1\n",
                    证->原全文模式.值,证->理解模式.值,证->原说话者.值,证->原受话者.值);
                // 成文带单位整数使用数值、一个 ASCII 空格和正式单位词面。
                预期正文 += "的温度是23 摄氏度。";
                return 核(答->候选话语原文 == 预期正文, "formal answer text");
            }
            if (问句组) {
                const auto 结构=语言.获取结构概念(模式->结构概念节点);
                const auto 独读模式=语言.获取表达模式(模式->节点,服务.词服务);
                if (!结构.信息 || !独读模式.信息 || 独读模式.信息->定义.模式标识!=row.名
                    || 独读模式.信息->结构概念节点!=模式->结构概念节点) return false;
                std::set<std::string> 槽组;
                稳定编码 依据{};
                for (const auto& id:独读模式.信息->定义.适用语法编号组) {
                    const auto it=std::ranges::find_if(规则集.信息组,[&](const auto& r){return r.定义.编号==id;});
                    if (it==规则集.信息组.end() || !it->定义.依据语法规则) return false;
                    if (it->定义.角色先后) {
                        const auto 据=语言.获取语法规则(*it->定义.依据语法规则);
                        if (!人项组 || !据.信息 || 据.信息->定义.编号!="GR-O12" || 据.信息->语言节点!=lang
                            || *it->定义.角色先后!=(后置问 ? 新语法角色先后约束{"C","X"} : 新语法角色先后约束{"X","C"})
                            || std::ranges::find(模式->可执行语法,新语言可执行语法约束{*it->定义.角色先后})==模式->可执行语法.end()) return false;
                        continue;
                    }
                    if (!it->定义.角色出现数) return false;
                    const auto& 次数=*it->定义.角色出现数;
                    const auto 原=语言.获取语法规则(*it->定义.依据语法规则);
                    if (!原.信息 || 原.信息->定义.编号!="GR-A01" || 原.信息->语言节点!=lang
                        || 次数.最少!=1 || 次数.最多!=1 || !槽组.insert(次数.局部角色).second
                        || std::ranges::find(模式->可执行语法,新语言可执行语法约束{次数})==模式->可执行语法.end()) return false;
                    依据=原.信息->节点;
                }
                if (槽组!=std::set<std::string>{"X","C"}) return false;
                if (后置问) {
                    if (结构.完整保护.empty() || 独读模式.完整保护.empty() || 规则集.完整保护.empty()
                        || 独读模式.信息->可执行语法!=模式->可执行语法) return false;
                    const auto& 原=*独读模式.信息;
                    const auto 条件=新语法角色先后约束{"C","X"};
                    const auto 序规=std::ranges::find_if(规则集.信息组,[&](const auto& x){
                        return x.定义.角色先后==条件 && std::ranges::find(原.定义.适用语法编号组,x.定义.编号)!=原.定义.适用语法编号组.end();
                    });
                    if (序规==规则集.信息组.end() || !序规->定义.依据语法规则) return false;
                    const 表达槽取材 取{{"X","谁"},{"C","人类"}};
                    const auto 入=匹配正式表达模式(正文,原);
                    if (入.状态!=表达模式匹配状态::已完成 || 入.候选组.size()!=1 || 入.候选组.front().材料!=取
                        || 按正式表达模式成文(原,取)!=正文) return false;
                    for(const auto* k:{"X","C"}) {
                        auto 缺=取;
                        缺.erase(k);
                        auto 少=正文;
                        少.erase(少.find(取.at(k)),取.at(k).size());
                        const auto 缺配=匹配正式表达模式(少,原);
                        if (缺配.状态!=表达模式匹配状态::已完成 || !缺配.候选组.empty() || 按正式表达模式成文(原,缺)) return false;
                    }
                    auto 错=原;
                    auto& 项=错.定义.组成项组;
                    const auto c=std::ranges::find_if(项,[](const auto& x){return x.槽位字母=="C";});
                    const auto x=std::ranges::find_if(项,[](const auto& s){return s.槽位字母=="X";});
                    if (c>=x || x==项.end()) return false;
                    std::iter_swap(c,x);
                    std::string 倒;
                    for (const auto& e:项) 倒+=e.种类==新语言表达组成种类::固定词面 ? std::string_view{e.词面}:取.at(e.槽位字母);
                    const auto 逆=匹配正式表达模式(倒,错);
                    if (逆.状态!=表达模式匹配状态::已完成 || !逆.候选组.empty() || 按正式表达模式成文(错,取)) return false;
                    if (std::erase(错.可执行语法,新语言可执行语法约束{条件})!=1 || std::erase(错.定义.适用语法编号组,序规->定义.编号)!=1) return false;
                    const auto 控=匹配正式表达模式(倒,错);
                    if (控.状态!=表达模式匹配状态::已完成 || 控.候选组.size()!=1 || 控.候选组.front().材料!=取
                        || 按正式表达模式成文(错,取)!=倒) return false;
                    std::printf("FOCUS mode=%llu rule=%llu owner=%llu order=C-X missing=0 swapped=0 control=1\n",
                        原.节点.值,序规->节点.值,序规->定义.依据语法规则->值);
                }
                const auto 读问=[&](const 新语言含义网& g)->std::optional<稳定编码> {
                    if (g.顶层项组.size()!=1 || g.顶层项组.front().表达用途!=新表达用途::疑问
                        || (!认知问组 && g.内容项组.size()!=2)) return {};
                    const auto 根=std::ranges::find(g.内容项组,g.顶层项组.front().内容引用,&新含义内容项::编号);
                    if (根==g.内容项组.end() || 根->所用知识组!=std::vector{模式->节点}) return {};
                    const auto* 问=std::get_if<新内容算子>(&根->内容);
                    if (!问 || 问->种类!=新内容算子种类::态度 || 问->态度种类!=新态度种类::询问
                        || 问->确认范围!=(确认组 ? 新确认范围::真值 : 新确认范围::填项内容) || 问->内容引用组.size()!=1 || 问->角色组.size()!=2) return {};
                    const auto 一致=[&](std::string_view 名,稳定编码 E) {
                        const auto r=std::ranges::find(问->角色组,名,&新含义具名角色::名称);
                        const auto* x=r==问->角色组.end()?nullptr:std::get_if<新绑定指称>(&r->指称);
                        return x && x->类别==新指称类别::存在 && x->节点==E;
                    };
                    if (!一致("询问者",*角色.信息->说话者) || !一致("受询者",*角色.信息->受话者)) return {};
                    auto 叶=std::ranges::find(g.内容项组,问->内容引用组.front(),&新含义内容项::编号);
                    if (认知问组) {
                        if (叶==g.内容项组.end()) return {};
                        const auto* 态=读取认知一元算子(&*叶);
                        const auto 预期=序<=3 ? 新态度种类::知道 : 新态度种类::理解;
                        const auto 层=(序-1)%3;
                        if (!态 || 态->种类!=新内容算子种类::态度 || 态->态度种类!=预期 || 态->确认范围
                            || 态->角色组.size()!=1 || 态->角色组.front().名称!="持有者"
                            || g.内容项组.size()!=(层 ? 4u:3u)) return {};
                        const auto* 人=std::get_if<新绑定指称>(&态->角色组.front().指称);
                        if (!人 || 人->类别!=新指称类别::存在 || 人->节点!=*角色.信息->受话者) return {};
                        auto 错=g;
                        const auto 错态=std::ranges::find(错.内容项组,叶->编号,&新含义内容项::编号);
                        std::get<新内容算子>(错态->内容).角色组.front().指称=新绑定指称{新指称类别::存在,*角色.信息->说话者};
                        if (读取真值问内知态(错)) return {};
                        std::get<新内容算子>(错态->内容)=*态;
                        std::get<新内容算子>(错态->内容).确认范围=新确认范围::真值;
                        if (读取真值问内知态(错)) return {};
                        std::printf("COGASK holder=%llu attitude=%u inner=%u rejectedSwaps=2\n",人->节点.值,
                            static_cast<unsigned>(预期),static_cast<unsigned>(层));
                        叶=std::ranges::find(g.内容项组,态->内容引用组.front(),&新含义内容项::编号);
                        if (层) {
                            if (叶==g.内容项组.end()) return {};
                            const auto* 内=读取认知一元算子(&*叶);
                            if (!内 || !内->角色组.empty() || (层==1 ? !是认知单内容否定(*内)
                                : 内->种类!=新内容算子种类::态度 || 内->态度种类!=新态度种类::询问
                                    || 内->确认范围!=新确认范围::真值)) return {};
                            叶=std::ranges::find(g.内容项组,内->内容引用组.front(),&新含义内容项::编号);
                        }
                    }
                    if (叶==g.内容项组.end() || (人项组 && 叶->所用知识组.size()!=1) || 叶->原文范围组.size()!=2) return {};
                    const auto* s=std::get_if<新静态含义单元>(&叶->内容);
                    const auto* c=s ? std::get_if<新概念归属谓项>(&s->谓项):nullptr;
                    const auto* x=s ? std::get_if<新疑问代词实例>(&s->主体):nullptr;
                    const auto* y=c ? std::get_if<新绑定指称>(&c->概念):nullptr;
                    if (!y || y->类别!=新指称类别::概念 || y->节点!=*当前->人类存在概念节点) return {};
                    if (人项组 && (!x || x->询问内容!=根->编号 || x->类型取材步骤 || x->待求类型概念!=y->节点)) return {};
                    const auto 有范围=[&](std::int64_t 首,std::int64_t 长度) {
                        return std::ranges::any_of(叶->原文范围组,[&](const auto& p){return p.起始==首 && p.长度==长度;});
                    };
                    const auto 位置=[&](std::string_view 词)->std::size_t {
                        const auto p=正文.find(词);
                        if (p==std::string::npos) return p;
                        return std::ranges::count_if(std::string_view{正文}.substr(0,p),[](unsigned char ch){return (ch&0xc0u)!=0x80u;});
                    };
                    if (确认组) {
                        const auto* e=std::get_if<新绑定指称>(&s->主体);
                        const auto 主位=位置(row.换位 ? "隔离乙员" : "隔离甲员"),类位=位置("人类");
                        if (!e || e->类别!=新指称类别::存在 || e->节点!=(row.换位 ? *乙 : *甲)
                            || 主位==std::string::npos || 类位==std::string::npos
                            || !有范围(static_cast<std::int64_t>(主位),4) || !有范围(static_cast<std::int64_t>(类位),2)) return {};
                        std::printf("CONFIRM mode=%llu scope=%lld leaf=%lld E=%llu C=%llu X=%zu limit=%zu\n",
                            模式->节点.值,根->编号,叶->编号,e->节点.值,y->节点.值,主位,类位);
                        return e->节点;
                    }
                    const auto 谁=位置("谁"),人=位置("人类");
                    if (后置问 && 人>=谁) return {};
                    if (谁==std::string::npos || 人==std::string::npos
                        || !有范围(static_cast<std::int64_t>(谁),1) || !有范围(static_cast<std::int64_t>(人),2)) return {};
                    std::printf("ASK mode=%llu scope=%lld leaf=%lld C=%llu ref=%llu X=%zu limit=%zu\n",
                        模式->节点.值,根->编号,叶->编号,y->节点.值,叶->所用知识组.front().值,谁,人);
                    return 叶->所用知识组.front();
                };
                核验阶段="原问所求项";
                const auto 前=读问(网);
                if (!核(前.has_value(),"typed subject and question scope")) return false;
                if (人项组 && !后置问 && 序==1) {
                    const auto 词=[&](const char* 面) {
                        return 服务.词服务.按规范化词面查询(lang,严格UTF8字节精确规范化合同节点,面);
                    };
                    const auto 查询=词("谁"),受话=词("你");
                    if (!查询.信息 || !受话.信息) return false;
                    const auto 限制=[&](稳定编码 词条,const char* 名){
                        return 语言.读取接收人项填问材料(lang,词条,名);
                    };
                    const auto 合法=限制(查询.信息->节点,"人类"),错词=限制(受话.信息->节点,"人类"),
                        非类属=限制(查询.信息->节点,"隔离甲员");
                    using R=新接收指代调用状态;
                    if (!核(合法.状态==R::已完成 && 合法.信息 && !合法.信息->完整保护.empty()
                        && 合法.信息->限制概念==*当前->人类存在概念节点 && 合法.信息->指代定义==*前
                        && 错词.状态==R::材料未就绪 && !错词.信息 && 非类属.状态==R::材料未就绪 && !非类属.信息,
                        "restricted human variable rejects listener pronoun and instance name")) return false;
                }
                std::optional<新理解预览独立读回证据> 证;
                核验阶段="疑问成文与独立回读";
                const auto 文=当前->接收认知.从正式接收信息成文(源,
                    {M->消息节点,*角色.信息->说话者,*角色.信息->受话者,正式现实根},{},&证);
                std::printf("ASKTEXT sc=%llu rule=%llu U=%llu S=%llu speaker=%llu receiver=%llu status=%u text=%s\n",
                    模式->结构概念节点.值,依据.值,观察->U->值,观察->S->值,角色.信息->说话者->值,角色.信息->受话者->值,
                    static_cast<unsigned>(文.状态),文.信息 ? 文.信息->c_str():"");
                return 核(文.状态==新语言分界工程状态::已完成 && 文.信息 && *文.信息==正文 && 证
                    && 证->来源==源 && 证->原含义==*观察->U && 证->原正文材料==M->正文材料节点
                    && 证->原说话者==*角色.信息->说话者 && 证->原受话者==*角色.信息->受话者
                    && 证->原全文模式==模式->节点 && 证->理解模式==模式->节点 && 读问(证->含义网)==前,
                    "question variable and independent text evidence");
            }
            std::vector<稳定编码> 主体;
            bool 命中=false;
            for (const auto& item:网.内容项组) {
                if (std::ranges::find(item.所用知识组,模式->节点)!=item.所用知识组.end()) 命中=true;
                if (const auto* x=std::get_if<新静态含义单元>(&item.内容)) {
                    const auto* a=std::get_if<新绑定指称>(&x->主体);
                    const auto* c=std::get_if<新概念归属谓项>(&x->谓项);
                    const auto* b=c ? std::get_if<新绑定指称>(&c->概念):nullptr;
                    if (!a || !b || b->节点!=*当前->人类存在概念节点) return false;
                    主体.push_back(a->节点);
                }
            }
            if (单谓组 || row.关系类别 || row.条件 || row.量化) {
                const auto 结构=语言.获取结构概念(模式->结构概念节点);
                const auto 复核=语言.获取表达模式(模式->节点,服务.词服务);
                if (!结构.信息 || 结构.完整保护.empty() || !复核.信息 || 复核.完整保护.empty()
                    || 复核.信息->定义!=模式->定义 || 复核.信息->结构概念节点!=模式->结构概念节点
                    || 复核.信息->可执行语法!=模式->可执行语法) return false;
                auto 还原=结构.信息->定义;
                还原.含义网模板.reset();
                if (!还原.展开组合() || 还原!=结构.信息->定义) return false;
                if (复句组) {
                    const auto 嵌入=std::ranges::find_if(目录.信息组,[&](const auto& x){return x.定义.模式标识==row.子句;});
                    if (嵌入==目录.信息组.end() || 嵌入->结构概念节点!=模式->结构概念节点) return false;
                    const auto 子读=语言.获取表达模式(嵌入->节点,服务.词服务);
                    if (!子读.信息 || 子读.完整保护.empty() || 子读.信息->定义!=嵌入->定义
                        || 子读.信息->可执行语法!=模式->可执行语法
                        || 嵌入->定义.适用语法编号组!=模式->定义.适用语法编号组) return false;
                    if (目的参照) {
                        const auto 核依附=[&](const 新语言表达模式信息& m) {
                            using Z=新语言表达组成种类;
                            const 表达槽取材 槽{{"S","甲"},{"T2","乙"},{"A2","丙"},{"T1","丁"},{"A1","戊"}};
                            const auto 正=按正式表达模式成文(m,槽);
                            if (!正) return false;
                            const auto 收=匹配正式表达模式(*正,m);
                            if (收.状态!=表达模式匹配状态::已完成 || 收.候选组.size()!=1 || 收.候选组.front().材料!=槽) return false;
                            for (const auto* k:{"T2","T1"}) {
                                auto 缺=槽;
                                缺.erase(k);
                                if (按正式表达模式成文(m,缺)) return false;
                                auto 少=*正;
                                const auto 位=少.find(std::string{"对"}.append(槽.at(k)));
                                if (位==std::string::npos) return false;
                                少.erase(位,std::string_view{"对"}.size());
                                const auto 漏=匹配正式表达模式(少,m);
                                if (漏.状态!=表达模式匹配状态::已完成 || !漏.候选组.empty()) return false;
                            }
                            std::set<std::string> 已核;
                            for (const auto& id:m.定义.适用语法编号组) {
                                const auto 规=std::ranges::find_if(规则集.信息组,[&](const auto& x){return x.定义.编号==id;});
                                if (规==规则集.信息组.end()) return false;
                                if (!规->定义.角色先后) continue;
                                if (!规->定义.依据语法规则) return false;
                                const auto 据=语言.获取语法规则(*规->定义.依据语法规则);
                                const auto& 序规=*规->定义.角色先后;
                                const auto 对=序规.前角色+"-"+序规.后角色;
                                if (据.状态!=K::已完成 || !据.信息 || 规则集.完整保护.empty() || 据.信息->节点!=*规->定义.依据语法规则 || 据.信息->语言节点!=lang
                                    || 据.信息->定义.编号!=(序规.前角色=="S" ? "GR-O09":"GR-O08")
                                    || !已核.insert(对).second) return false;
                                auto 错=m;
                                auto& 项=错.定义.组成项组;
                                const auto 找=[&](const auto& k){
                                    return std::ranges::find_if(项,[&](const auto& x){return x.槽位字母==k;});
                                };
                                const auto f=找(序规.前角色),l=找(序规.后角色);
                                if (f>=l || l==项.end()) return false;
                                // 分别验证附着和主体顺序，其他交叉约束不能替代本条的拒绝证据。
                                const 新语言可执行语法约束 被测{序规};
                                if (std::ranges::count(错.可执行语法,被测)!=1) return false;
                                for (const auto& 其他:规则集.信息组) {
                                    if (!其他.定义.角色先后 || 其他.定义.编号==id
                                        || !std::erase(错.定义.适用语法编号组,其他.定义.编号)) continue;
                                    if (std::erase(错.可执行语法,新语言可执行语法约束{*其他.定义.角色先后})!=1) return false;
                                }
                                核验阶段="局部附着逆序拒绝";
                                std::iter_swap(f,l);
                                std::string 倒;
                                for(const auto& x:项) 倒+=x.种类==Z::固定词面 ? std::string_view{x.词面}:槽.at(x.槽位字母);
                                const auto 逆=匹配正式表达模式(倒,错);
                                if (逆.状态!=表达模式匹配状态::已完成 || !逆.候选组.empty() || 按正式表达模式成文(错,槽)) return false;
                                核验阶段="局部附着单约束对照";
                                if (std::erase(错.可执行语法,被测)!=1 || std::erase(错.定义.适用语法编号组,id)!=1) return false;
                                const auto 控=匹配正式表达模式(倒,错);
                                if (控.状态!=表达模式匹配状态::已完成 || 控.候选组.size()!=1 || 控.候选组.front().材料!=槽
                                    || 按正式表达模式成文(错,槽)!=倒) return false;
                                std::printf("ATTACH mode=%llu pair=%s rule=%llu base=%s owner=%llu inverse=0 control=1\n",
                                    m.节点.值,对.c_str(),规->节点.值,据.信息->定义.编号.c_str(),据.信息->节点.值);
                            }
                            return 已核==std::set<std::string>{"S-A1","S-A2","T2-A2","A2-T1","T1-A1"};
                        };
                        if (!核(核依附(*复核.信息) && 核依附(*子读.信息),"purpose and action local references")) return false;
                    }
                    if (双动组合) {
                        for (const auto* 后:{"A1","A2"})
                            if (std::ranges::count(子读.信息->可执行语法,新语言可执行语法约束{新语法角色先后约束{"S",后}})!=1)
                                return false;
                    }
                    std::set<std::string> 角色组;
                    std::uint64_t 依据=0;
                    std::uint64_t 否定依据=0;
                    if (!row.来源.empty()) for (const auto& id:模式->定义.适用语法编号组) {
                        const auto r=std::ranges::find_if(规则集.信息组,[&](const auto& x){return x.定义.编号==id;});
                        if (r==规则集.信息组.end()) return false;
                        if (!row.否定子句.empty() && r->定义.子项根算子) {
                            const auto& 根限定=*r->定义.子项根算子;
                            if (!r->定义.依据语法规则 || 根限定.子项角色!="Q" || 根限定.根算子!=新内容算子种类::否定
                                || std::ranges::find(模式->可执行语法,新语言可执行语法约束{根限定})==模式->可执行语法.end()) return false;
                            const auto 原=语言.获取语法规则(*r->定义.依据语法规则);
                            if (!原.信息 || 原.信息->定义.编号!="GR-A04" || 原.信息->语言节点!=lang) return false;
                            否定依据=原.信息->节点.值;
                        }
                        const auto& 次数=r->定义.角色出现数;
                        if (row.共享 ? (!次数 || 次数->局部角色!="S") : !r->定义.子项模式) continue;
                        if (!r->定义.依据语法规则) return false;
                        const auto g=语言.获取语法规则(*r->定义.依据语法规则);
                        if (!g.信息 || g.信息->定义.编号!=row.来源 || g.信息->语言节点!=lang) return false;
                        if (row.共享 && (次数->最少!=1 || 次数->最多!=1)) return false;
                        const auto 条件=row.共享 ? 新语言可执行语法约束{*次数}:新语言可执行语法约束{*r->定义.子项模式};
                        if (std::ranges::find(模式->可执行语法,条件)==模式->可执行语法.end()) return false;
                        角色组.insert(row.共享 ? 次数->局部角色:r->定义.子项模式->子项角色);
                        依据=g.信息->节点.值;
                    }
                    const std::set<std::string> 应核=!row.限定模式角色.empty() ? std::set<std::string>{std::string{row.限定模式角色}}
                        : row.共享 ? std::set<std::string>{"S"}
                        : row.关系类别==D::目的 ? std::set<std::string>{"P"}
                        : !row.否定子句.empty() && !row.双项限定 ? std::set<std::string>{"Q"}:std::set<std::string>{"P","Q"};
                    if (!row.来源.empty() && 角色组!=应核) return false;
                    if (!row.否定子句.empty() && !row.来源.empty()) {
                        if (!否定依据) return false;
                        std::printf("POLARITY child=Q source=GR-A04 rule=%llu modes=%zu\n",否定依据,角色组.size());
                    }
                    if (单谓组) {
                        std::map<std::string,稳定编码> 主谓依据;
                        for (const auto& 编号:模式->定义.适用语法编号组) {
                            const auto r=std::ranges::find_if(规则集.信息组,[&](const auto& x){return x.定义.编号==编号;});
                            if (r==规则集.信息组.end()) return false;
                            if (r->定义.角色先后==新语法角色先后约束{"T","A"}) {
                                if (!r->定义.依据语法规则) return false;
                                const auto 原=语言.获取语法规则(*r->定义.依据语法规则);
                                if (!原.信息 || 原.信息->定义.编号!="GR-O04" || 原.信息->语言节点!=lang) return false;
                                continue;
                            }
                            if (!r->定义.角色出现数) return false;
                            const auto& 次数=*r->定义.角色出现数;
                            if (次数.最少!=1 || 次数.最多!=1
                                || std::ranges::find(模式->可执行语法,新语言可执行语法约束{次数})==模式->可执行语法.end()) return false;
                            if (!r->定义.依据语法规则) continue;
                            const auto 原=语言.获取语法规则(*r->定义.依据语法规则);
                            const auto 应有=次数.局部角色=="T" ? "GR-A01":次数.局部角色=="S"
                                ? "NL-V04-NL-GF-1-024.01":动宾组 ? "NL-V04-NL-GF-5-032.02":"NL-V04-NL-GF-1-025.01";
                            if (!原.信息 || 原.信息->定义.编号!=应有 || 原.信息->语言节点!=lang
                                || !主谓依据.emplace(次数.局部角色,原.信息->节点).second) return false;
                        }
                        if (!主谓依据.contains("T") || 主谓依据.contains("S")!=row.核主谓依据
                            || 主谓依据.contains("A")!=row.核主谓依据) return false;
                        const 表达槽取材 原槽{{"S","你"},{"T","你"},{"A","同步正式服务任务投影"}};
                        const auto 原候选=匹配正式表达模式(正文,*模式);
                        if (原候选.状态!=表达模式匹配状态::已完成 || 原候选.候选组.size()!=1
                            || 原候选.候选组.front().材料!=原槽 || 按正式表达模式成文(*模式,原槽)!=正文) return false;
                        if (事件否定组) {
                            auto 误加=正文;
                            const auto 点=误加.find("完成对");
                            if (点==std::string::npos) return false;
                            误加.insert(点+std::string_view("完成").size(),"了");
                            const auto 误项=匹配正式表达模式(误加,*模式);
                            if (!核(误项.状态==表达模式匹配状态::已完成 && 误项.候选组.empty(),
                                "negated completed predicate excludes local perfective marker")) return false;
                        }
                        const auto& 出现=原候选.候选组.front().出现组;
                        if (出现.size()!=3) return false;
                        for (const auto& 项:出现) {
                            const auto& 槽=模式->定义.组成项组.at(项.模式项).槽位字母;
                            if (正文.substr(项.字节起点,项.字节长度)!=原槽.at(槽)) return false;
                            auto 少槽=原槽;
                            少槽.erase(槽);
                            if (按正式表达模式成文(*模式,少槽)) return false;
                            auto 缺文=正文;
                            缺文.erase(项.字节起点,项.字节长度);
                            const auto 完整=匹配正式表达模式(缺文,*模式);
                            const auto 缺=匹配正式表达缺项(缺文,*模式,结构.信息->定义.含义角色组,false,{});
                            if (完整.状态!=表达模式匹配状态::已完成 || !完整.候选组.empty()
                                || 缺.状态!=表达模式匹配状态::已完成
                                || !std::ranges::any_of(缺.候选组,[&](const auto& x){
                                    return std::ranges::any_of(x.出现组,[&](const auto& 空){
                                        return 空.模式项==项.模式项 && 空.字节起点==项.字节起点 && 空.字节长度==0;
                                    });
                                })) return false;
                            std::printf("HOST slot=%s start=%zu bytes=%zu omitted=1\n",槽.c_str(),项.字节起点,项.字节长度);
                        }
                        std::printf("VALENCY S=%llu A=%llu T=%llu negated=%d\n",
                            主谓依据["S"].值,主谓依据["A"].值,主谓依据["T"].值,row.前否定);
                    }
                    std::printf("SCOPE source=%s grammar=%llu child=%llu conditional=%d negated=%d\n",
                        row.来源.empty() ? "-" : row.来源.data(),依据,嵌入->节点.值,row.条件,row.前否定);
                }
                const auto 甲项=row.换位 ? *乙:*甲;
                const std::vector 顺序{甲项,row.复用主体 ? 甲项:(row.换位 ? *甲:*乙)};
                const auto 查=[&](const 新语言含义网& 内容,std::int64_t 根号) {
                    const auto 找=[&](auto id){return std::ranges::find(内容.内容项组,id,&新含义内容项::编号);};
                    const auto 根=找(根号);
                    if (根==内容.内容项组.end()) return false;
                    if (row.量化) {
                        const auto* q=std::get_if<新内容算子>(&根->内容);
                        if (!q || q->种类!=新内容算子种类::量化 || q->量化方式!=row.量化
                            || q->角色组.size()!=2 || q->内容引用组.size()!=1) return false;
                        const auto 项=找(q->内容引用组.front());
                        if (项==内容.内容项组.end()) return false;
                        const auto* 叶=std::get_if<新关系含义单元>(&项->内容);
                        const auto 声明=std::ranges::find(q->角色组,"变量",&新含义具名角色::名称);
                        const auto 限制=std::ranges::find(q->角色组,"限制域",&新含义具名角色::名称);
                        if (声明==q->角色组.end() || 限制==q->角色组.end()
                            || 限制->指称!=新表达指称{新绑定指称{新指称类别::概念,*当前->人类存在概念节点,{}}}) return false;
                        const auto* 域=std::get_if<新限域变量>(&声明->指称);
                        if (!域 || 域->限域概念!=*当前->人类存在概念节点 || 域->绑定算子!=根号
                            || !叶 || 叶->参数组.size()!=2 || 叶->参数组.front().取值!=新表达指称{*域}
                            || 叶->参数组.back().取值!=新表达指称{新绑定指称{新指称类别::存在,*甲,{}}}) return false;
                        const auto 映射=读取组合句型对应(*模式,结构);
                        if (映射.项组.size()!=1 || 映射.项组.front().关系!=叶->定义 || 映射.句型读据.empty()) return false;
                        const auto& m=&内容==&网 ? std::string_view{row.名} : row.子句;
                        const auto p=std::ranges::find_if(目录.信息组,[&](const auto& x){return x.定义.模式标识==m;});
                        if (p==目录.信息组.end() || std::ranges::find(根->所用知识组,p->节点)==根->所用知识组.end()) return false;
                        std::printf("BINDER mode=%llu quant=%u root=%lld domain=%llu part=%llu relation=%llu\n",
                            p->节点.值,static_cast<unsigned>(*row.量化),根号,域->限域概念.值,甲->值,叶->定义.值);
                        return true;
                    }
                    const auto* g=std::get_if<新篇章组合>(&根->内容);
                    const auto* cnd=std::get_if<新内容算子>(&根->内容);
                    if (!单谓组 && (row.条件 ? (!cnd || cnd->种类!=新内容算子种类::条件 || cnd->内容引用组.size()!=2)
                        : (!g || g->种类!=*row.关系类别 || g->有序子项组.size()!=2))) return false;
                    if (复句组) {
                        std::string_view 期望模式=&内容==&网 ? row.名 : row.子句;
                        if (双否条件 && &内容!=&网) {
                            if (根->所用知识组.size()!=1) return false;
                            const auto 原=语言.获取表达模式(根->所用知识组.front(),服务.词服务);
                            if (!原.信息 || 原.完整保护.empty()) return false;
                            if (原.信息->定义.模式标识=="假设条件.如果那么子句")
                                期望模式="假设条件.如果那么子句";
                            std::printf("CONDITION mode=%llu id=%s\n",根->所用知识组.front().值,原.信息->定义.模式标识.c_str());
                        }
                        if (!std::ranges::any_of(目录.信息组,[&](const auto& x) {
                            return x.定义.模式标识==期望模式 && std::ranges::find(根->所用知识组,x.节点)!=根->所用知识组.end();
                        })) return false;
                    }
                    if (层序) {
                        const auto 复=找(g->有序子项组[前复 ? 0:1]);
                        if (复==内容.内容项组.end() || g->有序子项组[0]==g->有序子项组[1]) return false;
                        const auto* 内=std::get_if<新篇章组合>(&复->内容);
                        if (!内 || 内->种类!=(前复 ? D::因果:D::转折) || 内->有序子项组.size()!=2) return false;
                        const auto 模式核=[&](const auto& 项,std::string_view 名) {
                            return 项.所用知识组.size()==1 && std::ranges::any_of(目录.信息组,[&](const auto& m){
                                return m.节点==项.所用知识组.front() && m.定义.模式标识==名;
                            });
                        };
                        if (!模式核(*复,前复 ? "篇章因果.因为所以无内逗号子句":"篇章转折.虽然但子句")) return false;
                        const auto 外=g->有序子项组[前复 ? 1:0];
                        if (内->有序子项组[0]==内->有序子项组[1] || std::ranges::find(内->有序子项组,外)!=内->有序子项组.end()) return false;
                        for (int j=0;j<3;++j) {
                            const auto 叶=找(j==0 ? 外:内->有序子项组[j-1]);
                            const auto 名=j==0 ? "存在类属.系词是无终止标记" : (前复 ? j==2:j==1) ?
                                "存在类属.系词乃无终止标记":"存在类属.谓词属于无终止标记";
                            if (叶==内容.内容项组.end() || !模式核(*叶,名)) return false;
                            const auto* x=std::get_if<新静态含义单元>(&叶->内容);
                            const auto* a=x ? std::get_if<新绑定指称>(&x->主体):nullptr;
                            const auto* c=x ? std::get_if<新概念归属谓项>(&x->谓项):nullptr;
                            const auto* b=c ? std::get_if<新绑定指称>(&c->概念):nullptr;
                            if (!a || a->节点!=顺序[j==1 ? 1:0] || !b || b->节点!=*当前->人类存在概念节点) return false;
                            std::printf("LAYER read=%d first=%d inner=%llu slot=%d mode=%llu E=%llu C=%llu name=%s\n",
                                &内容!=&网,前复,复->所用知识组.front().值,j,叶->所用知识组.front().值,a->节点.值,b->节点.值,名);
                        }
                        return true;
                    }
                    if (嵌套组) {
                        const auto 前=找(cnd->内容引用组[0]),后=找(cnd->内容引用组[1]);
                        if (前==内容.内容项组.end() || 后==内容.内容项组.end() || 前->所用知识组.size()!=1 || 后->所用知识组.size()!=1) return false;
                        const auto* x=std::get_if<新静态含义单元>(&前->内容);
                        const auto* a=x ? std::get_if<新绑定指称>(&x->主体):nullptr;
                        const auto* c=x ? std::get_if<新概念归属谓项>(&x->谓项):nullptr;
                        const auto* b=c ? std::get_if<新绑定指称>(&c->概念):nullptr;
                        g=std::get_if<新篇章组合>(&后->内容);
                        if (!a || a->节点!=*乙 || !b || b->节点!=*当前->人类存在概念节点 || !g || g->种类!=D::说明
                            || g->有序子项组.size()!=2 || !std::ranges::any_of(目录.信息组,[&](const auto& m){
                                return m.节点==后->所用知识组.front() && m.定义.模式标识=="篇章说明.总之子句";})) return false;
                        std::printf("NEST read=%d P=%llu G=%llu subject=%llu\n",&内容!=&网,前->所用知识组.front().值,后->所用知识组.front().值,a->节点.值);
                    }
                    if (总括组 || 前据组 || 嵌套组) {
                        const auto 列项=找(g->有序子项组[0]);
                        if (列项==内容.内容项组.end()) return false;
                        const auto* 列=std::get_if<新篇章组合>(&列项->内容);
                        if (!列 || 列->种类!=(前据组 && 序==3 ? D::时间顺序:D::并列) || 列->有序子项组.size()!=2
                            || 列->有序子项组[0]==列->有序子项组[1]
                            || std::ranges::find(列->有序子项组,g->有序子项组[1])!=列->有序子项组.end()) return false;
                        const auto 模式为=[&](const 新含义内容项& 项,std::string_view 名) {
                            return 项.所用知识组.size()==1 && std::ranges::any_of(目录.信息组,[&](const auto& m){
                                return m.节点==项.所用知识组.front() && m.定义.模式标识==名;
                            });
                        };
                        const auto 前据名=前据组 ? (序==1 ? "篇章并列.况且子句":序==2 ? "篇章并列.加上子句":"篇章时间顺序.先再子句"):"篇章并列.首先是其次是子句";
                        if (!模式为(*列项,前据名)) return false;
                        for (std::size_t j=0;j<3;++j) {
                            const auto 项=找(j<2 ? 列->有序子项组[j] : g->有序子项组[1]);
                            if (项==内容.内容项组.end() || !模式为(*项,!前据组 && j<2 ? "存在类属.谓词属于无终止标记" : "存在类属.系词是无终止标记")) return false;
                            const auto* x=std::get_if<新静态含义单元>(&项->内容);
                            const auto* 体=x ? std::get_if<新绑定指称>(&x->主体):nullptr;
                            const auto* c=x ? std::get_if<新概念归属谓项>(&x->谓项):nullptr;
                            const auto* 类=c ? std::get_if<新绑定指称>(&c->概念):nullptr;
                            if (!体 || 体->类别!=新指称类别::存在 || 体->节点!=顺序[j==0 ? 0:1]
                                || !类 || 类->类别!=新指称类别::概念 || 类->节点!=*当前->人类存在概念节点) return false;
                            std::printf("ITEM read=%d list=%llu slot=%zu leaf=%llu E=%llu C=%llu\n",
                                &内容!=&网,列项->所用知识组.front().值,j,项->所用知识组.front().值,体->节点.值,类->节点.值);
                        }
                        return true;
                    }
                    if ((双否条件 || 行为条件) && (!cnd || !是普通双子句条件(内容,*根)
                        || cnd->内容引用组[0]==cnd->内容引用组[1])) return false;
                    if (动作组 && !单谓组 && (读取内联共享主体动作(内容,*根).has_value()!=row.共享 || row.动序.size()!=2)) return false;
                    for (std::size_t i=0;i<(单谓组 ? 1u:2u);++i) {
                        auto 子=单谓组 ? 根:找(row.条件 ? cnd->内容引用组[i] : g->有序子项组[i]);
                        if (子==内容.内容项组.end()) return false;
                        const auto& 子句知识=子->所用知识组;
                        if ((前置动 || 转折动 || 触发动 || 追加组) && !子句知识.empty()) {
                            const auto it=std::ranges::find_if(目录.信息组,[&](const auto& p){return p.节点==子句知识.front();});
                            if (子句知识.size()!=1 || it==目录.信息组.end()) return false;
                            const auto r=语言.获取表达模式(it->节点,服务.词服务);
                            if (!r.信息 || r.完整保护.empty() || r.信息->定义!=it->定义 || r.信息->可执行语法!=it->可执行语法) return false;
                            const auto k=std::ranges::count(it->可执行语法,新语言可执行语法约束{新语法角色先后约束{"T","A"}});
                            if (前置动 && i==0 && k!=1) return false;
                            std::printf("CHILD read=%d slot=%u name=%s mode=%llu reference=%d\n",&内容!=&网,static_cast<unsigned>(i),
                                it->定义.模式标识.c_str(),it->节点.值,static_cast<int>(k));
                        }
                        if (次序主张 || 书面追加复核) {
                            if (子句知识.size()!=1) return false;
                            const auto p=std::ranges::find_if(目录.信息组,[&](const auto& x){return x.节点==子句知识.front();});
                            if (p==目录.信息组.end() || std::ranges::count(p->可执行语法,
                                新语言可执行语法约束{新语法角色先后约束{"X","C"}})!=1) return false;
                            if (书面追加复核 && p->定义.模式标识!=(i==0 ? "存在类属.系词是无终止标记":"存在类属.亦属于无终止标记")) return false;
                            std::printf("ORDERLEAF read=%d slot=%zu name=%s mode=%llu E=%llu C=%llu\n",&内容!=&网,
                                i,p->定义.模式标识.c_str(),p->节点.值,顺序[i].值,当前->人类存在概念节点->值);
                        }
                        if (!row.否定子句.empty()) {
                            const std::string_view 期望=i ? row.否定子句:"动作发生.尝试子句";
                            if (子句知识.size()!=1 || !std::ranges::any_of(目录.信息组,[&](const auto& x){
                                return x.节点==子句知识.front() && x.定义.模式标识==期望;
                            })) return false;
                            std::printf("CLAUSE read=%d slot=%u mode=%llu negated=%d\n",&内容!=&网,
                                static_cast<unsigned>(i),子句知识.front().值,i==1);
                        }
                        if ((i==1 && row.后否定) || (i==0 && row.前否定)) {
                            if (子==内容.内容项组.end()) return false;
                            const auto* neg=std::get_if<新内容算子>(&子->内容);
                            if (!neg || neg->种类!=新内容算子种类::否定 || neg->内容引用组.size()!=1) return false;
                            const auto 子根=子->编号;
                            子=找(neg->内容引用组.front());
                            if (双否条件 || 行为条件) {
                                if (子==内容.内容项组.end() || (双否条件 && &内容==&网 && !子句知识.empty())) return false;
                                const auto& 来源=子句知识.empty() ? 子->所用知识组 : 子句知识;
                                if (来源.size()!=1) return false;
                                const auto 独读=语言.获取表达模式(来源.front(),服务.词服务);
                                if (!独读.信息 || 独读.完整保护.empty()) return false;
                                if (双否条件 && !子句知识.empty() && 独读.信息->定义.模式标识!="否定陈述.实例类属子句") return false;
                                std::printf("NEGATED read=%d slot=%u branch=%lld leaf=%lld mode=%llu id=%s object=%llu\n",
                                    &内容!=&网,static_cast<unsigned>(i),子根,子->编号,来源.front().值,
                                    独读.信息->定义.模式标识.c_str(),行为条件 ? 装配.自我->自我存在->值 : 顺序[i].值);
                            }
                        }
                        if (子==内容.内容项组.end()) return false;
                        if (动作组) {
                            const auto* 事件=std::get_if<新事件含义单元>(&子->内容);
                            if (!事件 || !事件->动作发生 || 事件->状态变化 || 事件->关联主张) return false;
                            const auto& a=*事件->动作发生;
                            const 新表达指称 人{新绑定指称{新指称类别::存在,*装配.自我->自我存在,{}}};
                            if (角色.信息->受话者!=装配.自我->自我存在 || !a.主体 || *a.主体!=人
                                || a.动作概念!=动作C || a.对象角色组.size()!=1 || a.对象角色组.front().名称!="作用目标"
                                || a.对象角色组.front().指称!=人 || static_cast<int>(a.方式)!=row.动序[i]-'0'
                                || 子句知识.size()!=(row.共享 ? 0u : 1u)) return false;
                            std::printf("EVENT read=%d kind=%u inline=%d role=%llu action=%llu slot=%u phase=%u leaf=%llu\n",
                                &内容!=&网,单谓组 || row.条件 ? 0u:static_cast<unsigned>(g->种类),row.共享,角色.信息->受话者->值,动作C.值,
                                static_cast<unsigned>(i),static_cast<unsigned>(a.方式),row.共享 ? 0ull:子句知识.front().值);
                            continue;
                        }
                        const auto* x=std::get_if<新静态含义单元>(&子->内容);
                        const auto* a=x ? std::get_if<新绑定指称>(&x->主体):nullptr;
                        const auto* c=x ? std::get_if<新概念归属谓项>(&x->谓项):nullptr;
                        const auto* b=c ? std::get_if<新绑定指称>(&c->概念):nullptr;
                        if (!a || a->节点!=顺序[i] || !b || b->节点!=*当前->人类存在概念节点) return false;
                    }
                    return true;
                };
                if (!核(命中 && 查(网,网.顶层项组.front().内容引用),"ordered independent claims")) return false;
                std::optional<新理解预览独立读回证据> 证;
                const auto 文=当前->接收认知.从正式接收信息成文(源,
                    {M->消息节点,*角色.信息->说话者,*角色.信息->受话者,正式现实根},{},&证);
                核验阶段="陈述独立回读核对";
                std::printf("PROOF name=%s sc=%llu mode=%llu U=%llu S=%llu a=%llu b=%llu status=%u text=%s\n",row.名,
                    模式->结构概念节点.值,模式->节点.值,观察->U->值,观察->S->值,动作组 ? 角色.信息->受话者->值:顺序[0].值,
                    动作组 ? 角色.信息->受话者->值:row.量化 ? 当前->人类存在概念节点->值 : 顺序[1].值,
                    static_cast<unsigned>(文.状态),文.信息 ? 文.信息->c_str():"");
                if (!核(文.状态==新语言分界工程状态::已完成 && 文.信息 && !文.信息->empty() && 证
                    && 证->来源==源 && 证->原含义==*观察->U && 证->原正文材料==M->正文材料节点
                    && 证->原说话者==*角色.信息->说话者 && 证->原受话者==*角色.信息->受话者
                    && 证->原全文模式==模式->节点,"same original receipt")) return false;
                if (双否条件) {
                    const std::string 另式=std::string{"我理解如果"}+(row.换位 ? "隔离乙员":"隔离甲员")
                        +"不是人类，那么"+(row.换位 ? "隔离甲员":"隔离乙员")+"不是人类。";
                    if (!核(*文.信息=="我理解"+正文 || *文.信息==另式,"ordered negative antecedent and consequence")) return false;
                } else if ((复句组 || 篇章组 || 改述组) && !核(动作组 ? 文.信息->starts_with("我理解") : *文.信息=="我理解"+正文,"reformulated clause realization")) return false;
                const auto& 回=证->含义网;
                if (回.顶层项组.size()!=1) return false;
                const auto 根=std::ranges::find(回.内容项组,回.顶层项组.front().内容引用,&新含义内容项::编号);
                if (根==回.内容项组.end()) return false;
                const auto* 外层=std::get_if<新内容算子>(&根->内容);
                const bool 一致=外层 && 外层->态度种类==新态度种类::理解 && 外层->内容引用组.size()==1 && 查(回,外层->内容引用组.front());
                std::printf("PROOF M=%llu speaker=%llu receiver=%llu rendered=%llu ordered=%d\n",M->消息节点.值,
                    证->原说话者.值,证->原受话者.值,证->理解模式.值,一致);
                if (row.量化) {
                    // 语言采用会新增对绑定实例的引用。逐条核对其确属本次独读，
                    // 其余节点内容、组成边、已有引用和所有外部关系必须原样。
                    std::vector<基础联合节点快照> 后态;
                    for (const auto& 前 : 组成前态) {
                        const auto id=前.结构.节点.编码;
                        const auto r=服务.存在服务.读取存在直接组成保护(id);
                        if (r.状态!=基础结构操作状态::已完成 || r.前提已变化 || r.预期节点组.size()!=1) return false;
                        const auto& 后=r.预期节点组.front();
                        if (前.结构.节点!=后.结构.节点 || 前.结构.字段组!=后.结构.字段组
                            || 前.出向外部关系组!=后.出向外部关系组 || 前.入向外部关系组!=后.入向外部关系组) return false;
                        auto 新增=后.入向字段组;
                        for (const auto& 项:前.入向字段组) if (std::erase(新增,项)!=1) return false;
                        std::printf("PROOF E=%llu edges=%zu incoming=%zu added=%zu\n",id.值,r.组成边组.size(),
                            前.入向字段组.size(),新增.size());
                        for (const auto& 引用:新增) {
                            const auto 记录=std::ranges::find_if(独读.完整保护,[&](const auto& x) {
                                return x.结构.节点.编码==引用.所属节点 && std::ranges::find(x.结构.字段组,引用)!=x.结构.字段组.end();
                            });
                            if (id!=*甲 || 引用.内容!=基础字段内容{id} || 记录==独读.完整保护.end()) return false;
                            std::printf("PROOF reference=%llu from=%llu U=%llu\n",引用.编码.值,引用.所属节点.值,观察->U->值);
                        }
                        后态.push_back(后);
                    }
                    if (!核(全局基础数据集.核验联合节点预期(后态)==基础节点组追加状态::已完成,
                        "quantified assertion left composition unchanged")) return false;
                }
                return 一致;
            }
            const auto 预期=序==1 ? std::vector{*甲} : 序==2 ? std::vector{*乙} : std::vector{*甲,*乙};
            std::printf("INTAKE owner=%s pattern=%llu U=%llu S=%llu bound=%zu same=%d hit=%d\n",
                row.名,模式->节点.值,观察->U->值,观察->S->值,主体.size(),主体==预期,命中);
            return 命中 && 主体==预期;
        };
        std::size_t 通过=0;
        for (std::size_t i=0;i<std::size(组);++i) {
            try {
                if (核(check(组[i],i+1),"ordinary identity and roles")) ++通过;
                else std::fprintf(stderr,"INTAKE failed name=%s stage=%s\n",组[i].名,核验阶段);
            } catch (const std::exception& ex) {
                std::fprintf(stderr,"INTAKE exception name=%s stage=%s reason=%s\n",组[i].名,核验阶段,ex.what());
                throw;
            } catch (...) {
                std::fprintf(stderr,"INTAKE exception name=%s stage=%s nonstandard\n",组[i].名,核验阶段);
                throw;
            }
        }
        std::printf("INTAKE count=%zu\n",通过);
        if (!改述组 || 通过!=std::size(组)) return 通过==std::size(组);
    }
    const bool 必要组=单关系验收=="knowledge-necessity";
    const bool 同主组=单关系验收=="knowledge-coindex";
    if (同主组 || 必要组 || 改述组 || 单关系验收=="knowledge-batch" || 单关系验收=="knowledge-domain" || 单关系验收=="knowledge-mix" || 单关系验收=="knowledge-scope" || 单关系验收=="knowledge-nested" || 单关系验收=="knowledge-reverse") {
        const bool 内层组=单关系验收=="knowledge-nested";
        const bool 范围组=单关系验收=="knowledge-scope";
        const bool 组合组=单关系验收=="knowledge-mix";
        const bool 扩展=单关系验收=="knowledge-domain";
        using K=新语言知识状态;
        using C=新语言知识角色类别;
        using I=新指称类别;
        using S=表达模式匹配状态;
        using A=新态度种类;
        auto& 语言=服务.语言服务;
        const auto 目录=语言.枚举全部表达模式(*当前->中文语言节点,服务.词服务,true);
        if (!核(整体.专属存在概念节点 && 非部分.专属存在概念节点 && 目录.状态==K::已完成,"atom catalogue")) return false;
        const auto 域=*整体.专属存在概念节点,别域=*非部分.专属存在概念节点;
        using D=新篇章组合种类;
        const auto 中文=*当前->中文语言节点;
        const bool 倒序组=单关系验收=="knowledge-reverse";
        if (!同主组 && !必要组 && !改述组 && !扩展 && !组合组 && !范围组 && !内层组 && !倒序组) {
            const auto 语法=语言.枚举全部语法规则(中文);
            if (!核(语法.状态==K::已完成 && !语法.完整保护.empty(),"grammar catalogue")) return false;
            std::set<std::string> 待读{
                "NL-V04-NL-GF-1-031.01", "NL-V04-NL-GF-1-031.02", "NL-V04-NL-GF-2-038.01",
                "NL-V04-NL-GF-2-038.02", "NL-V04-NL-GF-2-039.01", "NL-V04-NL-GF-2-040.01",
                "NL-V04-NL-GF-2-041.01", "NL-V04-NL-GF-2-048.02", "NL-V04-NL-GF-2-054.01",
                "NL-V04-NL-GF-2-057.01", "NL-V04-NL-GF-3-032.03", "NL-V04-NL-GF-3-032.04",
                "NL-V04-NL-GF-3-043.01", "NL-V04-NL-GF-3-045.01", "NL-V04-NL-GF-3-045.02",
                "NL-V04-NL-GF-4-034.01", "NL-V04-NL-GF-4-035.02", "NL-V04-NL-GF-4-036.01",
                "NL-V04-NL-GF-5-032.01", "NL-V04-NL-GF-5-033.01", "NL-V04-NL-GF-5-071.01",
                "NL-V04-NL-GF-5-071.02", "NL-V04-NL-GF-6-022.01", "NL-V04-NL-GF-7-9-003.01",
                "NL-V04-NL-GF-7-9-003.02", "NL-V04-NL-GF-7-9-003.03", "NL-V04-NL-GF-7-9-042.01",
                "NL-V04-NL-GF-7-9-049.01", "NL-V04-NL-GF-7-9-050.01", "NL-V04-NL-GF-7-9-053.01",
                "NL-V04-NL-GF-7-9-053.02", "NL-V04-NL-GF-7-9-058.01", "NL-V04-NL-GF-7-9-059.01",
                "NL-V04-NL-GF-7-9-078.01", "NL-V04-NL-GF-7-9-079.01", "NL-V04-NL-GF-7-9-085.01",
                "NL-V04-NL-GF-7-9-085.02", "NL-V04-NL-GF-7-9-085.03", "NL-V04-NL-GF-7-9-085.04",
                "NL-V04-NL-GF-7-9-086.01", "NL-V04-NL-GF-7-9-087.01", "NL-V04-NL-GF-7-9-089.01",
                "NL-V04-NL-GF-7-9-128.01", "NL-V04-NL-GF-7-9-130.01", "NL-V04-NL-GF-7-9-147.06",
            };
            for (const auto& a:语法.信息组) {
                if (!待读.contains(a.定义.编号)) continue;
                const auto g=语言.获取语法规则(a.节点);
                if (!核(g.状态==K::已完成 && g.信息 && g.信息->节点==a.节点 && g.信息->语言节点==中文
                    && g.信息->定义==a.定义 && g.信息->种子版本=="zh-base-grammar-v1"
                    && !a.定义.条件.empty() && !a.定义.结果文本.empty(),"grammar owner read")) return false;
                std::printf("KNOW grammar=%s node=%llu\n",a.定义.编号.c_str(),a.节点.值);
                待读.erase(a.定义.编号);
            }
            if (!核(待读.empty(),"missing grammar")) return false;
        }
        struct 用例 { std::string 名,正文,域序; };
        const 用例 首组[]{
            {"认知引述.说知道肯定类属","甲方说甲体知道乙体是乙类。","QK"},
            {"认知引述.据述知道肯定类属","据甲方所述，甲体知道乙体是乙类。","QK"},
            {"认知引述.说知道内嵌类属真值","甲方说甲体知道乙体是不是乙类。","QK?"},
            {"认知引述.据述知道内嵌类属真值","据甲方所述，甲体知道乙体是不是乙类。","QK?"},
            {"认知引述.说不知道肯定类属","甲方说甲体不知道乙体是乙类。","Q-K"},
            {"认知引述.据述不知道肯定类属","据甲方所述，甲体不知道乙体是乙类。","Q-K"},
            {"认知引述.说不知道内嵌类属真值","甲方说甲体不知道乙体是不是乙类。","Q-K?"},
            {"认知引述.据述不知道内嵌类属真值","据甲方所述，甲体不知道乙体是不是乙类。","Q-K?"},
            {"认知引述.说理解肯定类属","甲方说甲体理解乙体是乙类。","QU"},
            {"认知引述.据述理解肯定类属","据甲方所述，甲体理解乙体是乙类。","QU"},
            {"认知引述.说理解内嵌类属真值","甲方说甲体理解乙体是不是乙类。","QU?"},
            {"认知引述.据述理解内嵌类属真值","据甲方所述，甲体理解乙体是不是乙类。","QU?"},
            {"认知引述.说不理解肯定类属","甲方说甲体不理解乙体是乙类。","Q-U"},
            {"认知引述.据述不理解肯定类属","据甲方所述，甲体不理解乙体是乙类。","Q-U"},
            {"认知引述.说不理解内嵌类属真值","甲方说甲体不理解乙体是不是乙类。","Q-U?"},
            {"认知引述.据述不理解内嵌类属真值","据甲方所述，甲体不理解乙体是不是乙类。","Q-U?"},
            {"引述陈述.据述类属","据甲方所述，乙体是乙类。","Q"},
            {"否定陈述.并非实例类属","乙体并不是乙类。","-"},
            {"否定陈述.根本非实例类属","乙体根本不是乙类。","-"},
            {"篇章说明.综上所述","首先是甲体属于甲类，其次是乙体属于乙类，综上所述，丙体是甲类。","S"},
            {"篇章说明.总的来说","首先是甲体属于甲类，其次是乙体属于乙类，总的来说，丙体是甲类。","S"},
            {"篇章说明.总而言之","首先是甲体属于甲类，其次是乙体属于乙类，总而言之，丙体是甲类。","S"},
            {"篇章转折.话又说回来","甲体是甲类，话又说回来，乙体是乙类。","T"},
            {"篇章转折.不过话又说回来","甲体是甲类，不过话又说回来，乙体是乙类。","T"},
            {"篇章转折.但话又说回来","甲体是甲类，但话又说回来，乙体是乙类。","T"},
            {"篇章转折.可是话又说回来","甲体是甲类，可是话又说回来，乙体是乙类。","T"},
            {"否定前件条件.否则两分句","甲体是甲类，否则乙体是乙类。","N"},
            {"否定前件条件.要不然两分句","甲体是甲类，要不然乙体是乙类。","N"},
            {"假设条件.万一","万一甲体是甲类，乙体是乙类。","C"},
            {"量化组成.任何一个","任何一个甲类的一个直接组成部分都是乙体。","R"},
            {"量化组成.所有都","所有甲类都以乙体为直接组成部分。","F"},
            {"量化组成.所有统统","所有甲类统统以乙体为直接组成部分。","F"},
            {"量化组成.凡是都","凡是甲类都以乙体为直接组成部分。","F"},
        };
        const 用例 域组[]{
            {"量化组成.有的","有的甲类以乙体为直接组成部分。","E"},
            {"量化组成.所有全","所有甲类全以乙体为直接组成部分。","F"},
            {"量化组成.各个都","各个甲类都以乙体为直接组成部分。","F"},
            {"量化组成.每一个都","每一个甲类都以乙体为直接组成部分。","F"},
            {"量化组成.凡属的都","凡属甲类的都以乙体为直接组成部分。","F"},
            {"量化组成.所有皆","所有甲类皆以乙体为直接组成部分。","F"},
            {"特征持有.有着","甲体有着甲特征。","H"},
            {"假设条件.跨句设想总括","假定乙体是乙类。那么，首先是甲体属于甲类，其次是乙体属于乙类，总之，丙体是甲类。","L"},
        };
        std::span<const 用例> 表{首组};
        if (扩展) 表=域组;
        const 用例 追加[]{
            {"篇章共享主体归类.除了是还是全文","甲体除了是甲类，还是乙类。","B"},
            {"篇章共享主体归类.除了是也是全文","甲体除了是甲类，也是乙类。","B"},
            {"篇章共享主体归类.除了是以外还是全文","甲体除了是甲类以外，还是乙类。","B"},
            {"篇章共享主体归类.除了是以外也是全文","甲体除了是甲类以外，也是乙类。","B"},
            {"篇章共享主体归类.是而又是全文","甲体是甲类而又是乙类。","B"},
            {"篇章共享主体归类.三项以及全文","甲体是甲类、乙类以及丙类。","J"},
            {"篇章说明.归根到底","首先是甲体属于甲类，其次是乙体属于乙类，归根到底，丙体是甲类。","S"},
            {"篇章因果.补充理由所以","甲体是甲类，况且乙体是乙类，所以，丙体是甲类。","P"},
            {"篇章因果.阶段累积以至于","先甲体是甲类，再乙体是乙类，以至于丙体是甲类。","O"},
        };
        const 用例 局部[]{
            {"篇章共享主体归类.非非全文","甲体非甲类非乙类。","B--"},
            {"篇章共享主体归类.不是而是全文","甲体不是甲类，而是乙类。","B-+"},
            {"否定前件条件.要不是","要不是甲体是甲类，乙体是乙类。","N"},
            {"篇章说明.这就是说带逗号","甲体是甲类，这就是说，甲体属于甲类。","I"}
        };
        const 用例 内层[]{
            局部[std::size(局部)-1],
            {"篇章因果.因故","因甲体是甲类，故乙体不是乙类。","D"},
            {"篇章因果.故","甲体是甲类，故乙体不是乙类。","D"},
            {"篇章因果.因而分句","因甲体是甲类而乙体不是乙类。","D"}
        };
        const 用例 倒序[]{
            {"篇章因果.之所以是由于","之所以乙体不是乙类，是由于甲体是甲类。","D"},
            {"篇章因果.之所以是因为","之所以乙体不是乙类，是因为甲体是甲类。","D"},
            {"篇章因果.以致","甲体是甲类，以致乙体不是乙类。","D"},
            {"篇章因果.由于以致","由于甲体是甲类，以致乙体不是乙类。","D"},
            {"篇章说明.也就是说","甲体是甲类，也就是说甲体属于甲类。","I"}
        };
        const 用例 必要[]{
            {"必要条件.前提和结果","没有甲体是甲类这个前提就没有乙体是乙类这个结果。","W"}
        };
        const 用例 同主[]{
            {"必要条件.同主双否全文","甲体不是甲类就不是乙类。","W"}
        };
        if (同主组) 表=同主;
        if (必要组) 表=必要;
        if (倒序组) 表=倒序;
        if (改述组) 表=std::span{倒序}.last(1);
        if (内层组) 表=内层;
        if (范围组) 表=局部;
        if (组合组) 表=追加;
        std::set<std::string> 子项{"存在类属.系词是无终止标记","存在类属.谓词属于无终止标记","篇章并列.首先是其次是子句"};
        if (内层组 || 倒序组) 子项.insert("否定陈述.实例类属子句");
        if (扩展) 子项.insert("篇章说明.总之子句");
        if (组合组) {
            if (!核(当前->人类存在概念节点 && *当前->人类存在概念节点!=域 && *当前->人类存在概念节点!=别域,"third class")) return false;
            子项.insert("篇章并列.况且子句");
            子项.insert("篇章时间顺序.先再子句");
        }
        auto 目标=子项;
        for (const auto& row:表) if (!目标.emplace(row.名).second) return 核(false,"duplicate test key");
        std::map<稳定编码,新语言结构概念结果> 结构;
        std::map<std::string,新语言表达模式结果> 模式;
        std::vector<正式含义模式视图> 范围;
        for (const auto& a:目录.信息组) {
            const auto& id=a.定义.模式标识;
            if (!目标.contains(id)) continue;
            auto [it,首次]=结构.try_emplace(a.结构概念节点);
            if (首次) it->second=语言.获取结构概念(a.结构概念节点);
            const auto& sc=it->second;
            if (sc.状态!=K::已完成 || !sc.信息 || sc.完整保护.empty()) return 核(false,"structure evidence");
            const auto& d=sc.信息->定义;
            auto copy=d;
            copy.含义网模板.reset();
            if (!核(d.含义网模板.has_value(),"executable structure")) return false;
            if (d.组合) {
                if (!核(copy.展开组合() && copy==d,"rebuild structure")) return false;
            } else {
                const auto 对应=读取单关系句型对应(a,sc);
                if (!核(对应.状态==RS::已读取 && 对应.项组.size()==1 && !对应.句型读据.empty(),"schema evidence")) return false;
            }
            auto [pos,唯一]=模式.emplace(id,语言.获取表达模式(a.节点,服务.词服务));
            const auto& m=pos->second;
            if (!核(唯一 && m.信息 && m.状态==K::已完成 && !m.完整保护.empty() && m.信息->定义==a.定义
                && m.信息->节点==a.节点 && m.信息->结构概念节点==a.结构概念节点
                && m.信息->可执行语法==a.可执行语法,"pattern owner read")) return false;
            const bool 子=子项.contains(id);
            范围.push_back({*m.信息,*d.含义网模板,d.含义角色组,子,!子,识别正式句号闭合句组(*m.信息,d)});
            if (!子 || 组合组) std::printf("KNOW mode=%s sc=%llu pattern=%llu\n",id.c_str(),a.结构概念节点.值,a.节点.值);
        }
        if (!核(范围.size()==目标.size(),"missing modes")) return false;
        std::optional<稳定编码> 实例;
        if (扩展) {
            实例=服务.存在服务.添加无当前值特征(E,ft).特征节点;
            if (!核(实例.has_value(),"feature argument")) return false;
        }
        const auto 读=[&](const 新语言结构含义角色&,std::optional<std::string_view> s,
            std::span<const 新含义原文范围>)->std::optional<正式强类型角色取材>{
            if (实例 && s=="甲特征") return 正式强类型角色取材{C::特征实例,新绑定指称{I::特征,*实例,{}}};
            if (组合组 && s=="丙类") return 正式强类型角色取材{C::存在概念,新绑定指称{I::概念,*当前->人类存在概念节点,{}}};
            if (s=="甲方") return 正式强类型角色取材{C::存在,新绑定指称{I::存在,人,{}}};
            if (s=="甲体" || s=="乙体" || s=="丙体")
                return 正式强类型角色取材{C::存在,新绑定指称{I::存在,s=="甲体"?E:s=="乙体"?部:非,{}}};
            if (s=="甲类" || s=="乙类")
                return 正式强类型角色取材{C::存在概念,新绑定指称{I::概念,s=="甲类"?域:别域,{}}};
            return {};
        };
        const auto 写=[&](const 新语言结构含义角色&,const 正式成文角色材料& arg)->std::optional<std::string>{
            const auto* v=std::get_if<新表达指称>(&arg);
            const auto* b=v ? std::get_if<新绑定指称>(v):nullptr;
            if (!b) return {};
            if (实例 && b->节点==*实例) return "甲特征";
            if (组合组 && b->节点==当前->人类存在概念节点) return "丙类";
            if (b->节点==人) return "甲方";
            if (b->节点==E) return "甲体";
            if (b->节点==部) return "乙体";
            if (b->节点==非) return "丙体";
            if (b->节点==域) return "甲类";
            if (b->节点==别域) return "乙类";
            return {};
        };
        std::uint64_t 序=100;
        const auto check=[&](const 用例& row) {
            const auto 消息=建消息("first",row.正文,++序);
            if (!核(消息 && 消息->UTF8正文==row.正文,"formal clause message")) return false;
            const auto 场景=当前->自然语言世界树.建立或取得接收来源场景(消息->消息节点);
            if (!核(场景.信息.has_value(),"clause scene")) return false;
            const auto 场景ID=场景.信息->场景节点;
            const auto parse=[&](std::string_view t){return 解释正式含义网文本(t,范围,读,场景ID,&关系);};
            const auto r=parse(消息->UTF8正文);
            std::printf("KNOW read=%s status=%u count=%zu\n",row.名.c_str(),static_cast<unsigned>(r.状态),r.候选组.size());
            if (!核(r.状态==S::已完成 && r.候选组.size()==1 && r.候选组.front().模式==模式.at(row.名).信息->节点,"knowledge parse")) return false;
            const auto& 网=r.候选组.front().含义网;
            const auto 项=[&](auto id){return std::ranges::find(网.内容项组,id,&新含义内容项::编号);};
            if (!核(网.所属语言场景==场景ID && 网.顶层项组.size()==1 && 网.顶层项组.front().表达用途==U::陈述,"statement scope")) return false;
            auto it=项(网.顶层项组.front().内容引用);
            if (it==网.内容项组.end()) return false;
            const auto k0=row.域序.front();
            if (k0=='B' || k0=='J') {
                const auto* g=std::get_if<新篇章组合>(&it->内容);
                const std::vector 预期=k0=='B' ? std::vector{域,别域}:std::vector{域,别域,*当前->人类存在概念节点};
                if (!核(g && g->种类==D::并列 && g->有序子项组.size()==预期.size(),"coordinated categories")) return false;
                for (std::size_t i=0;i<预期.size();++i) {
                    auto 叶=项(g->有序子项组[i]);
                    if (叶==网.内容项组.end()) return false;
                    if (i+1<row.域序.size() && row.域序[i+1]=='-') {
                        const auto* neg=std::get_if<新内容算子>(&叶->内容);
                        if (!核(neg && neg->种类==新内容算子种类::否定 && neg->内容引用组.size()==1,"local negation")) return false;
                        叶=项(neg->内容引用组.front());
                        if (叶==网.内容项组.end()) return false;
                    }
                    const auto* x=std::get_if<新静态含义单元>(&叶->内容);
                    const auto* a=x ? std::get_if<新绑定指称>(&x->主体):nullptr;
                    const auto* c=x ? std::get_if<新概念归属谓项>(&x->谓项):nullptr;
                    const auto* b=c ? std::get_if<新绑定指称>(&c->概念):nullptr;
                    if (!核(a && a->节点==E && b && b->节点==预期[i],"shared subject, distinct predicates")) return false;
                }
            } else if (k0=='W') {
                const auto* g=std::get_if<新内容算子>(&it->内容);
                if (!核(g && g->种类==新内容算子种类::条件 && g->内容引用组.size()==2,"conditional root")) return false;
                for (std::size_t i=0;i<2;++i) {
                    const auto node=项(g->内容引用组[i]);
                    if (node==网.内容项组.end()) return false;
                    const auto* op=std::get_if<新内容算子>(&node->内容);
                    if (!核(op && op->种类==新内容算子种类::否定 && op->内容引用组.size()==1,"independent negation")) return false;
                    const auto leaf=项(op->内容引用组.front());
                    if (leaf==网.内容项组.end()) return false;
                    const auto* x=std::get_if<新静态含义单元>(&leaf->内容);
                    const auto* c=x ? std::get_if<新概念归属谓项>(&x->谓项) : nullptr;
                    if (!核(c && x->主体==新表达指称{新绑定指称{I::存在,i && !同主组 ? 部 : E}}
                        && c->概念==新表达指称{新绑定指称{I::概念,i ? 别域 : 域}},"condition branch roles")) return false;
                }
                if (同主组) {
                    for (auto bad:{"甲体不是甲类就不是。","甲体不是就不是乙类。","甲体不是甲类乙体就不是乙类。"})
                        if (!核(parse(bad).候选组.empty(),"shared-role cardinality")) return false;
                } else for (auto bad:{"没有这个前提就没有乙体是乙类这个结果。","没有甲体是甲类这个前提就没有这个结果。"}) {
                    if (!核(parse(bad).候选组.empty(),"missing operand rejected")) return false;
                }
            } else if (k0=='D') {
                const auto* g=std::get_if<新篇章组合>(&it->内容);
                if (!核(g && g->种类==D::因果 && g->有序子项组.size()==2,"causal scope")) return false;
                const auto p=项(g->有序子项组[0]),q=项(g->有序子项组[1]);
                if (p==网.内容项组.end() || q==网.内容项组.end()) return false;
                const auto* neg=std::get_if<新内容算子>(&q->内容);
                if (!核(neg && neg->种类==新内容算子种类::否定 && neg->内容引用组.size()==1,"negation inside consequent")) return false;
                const auto 叶=项(neg->内容引用组.front());
                if (叶==网.内容项组.end()) return false;
                const auto* 前=std::get_if<新静态含义单元>(&p->内容);
                const auto* 后=std::get_if<新静态含义单元>(&叶->内容);
                if (!核(前 && 后 && 前->主体==新表达指称{新绑定指称{I::存在,E}}
                    && 后->主体==新表达指称{新绑定指称{I::存在,部}},"distinct ordered subjects")) return false;
            } else if (k0=='P' || k0=='O') {
                const auto* g=std::get_if<新篇章组合>(&it->内容);
                if (!核(g && g->种类==D::因果 && g->有序子项组.size()==2,"causal consequence")) return false;
                const auto p=项(g->有序子项组.front()),q=项(g->有序子项组.back());
                const auto* child=p==网.内容项组.end()?nullptr:std::get_if<新篇章组合>(&p->内容);
                if (!核(child && child->种类==(k0=='P'?D::并列:D::时间顺序) && child->有序子项组.size()==2
                    && q!=网.内容项组.end() && std::holds_alternative<新静态含义单元>(q->内容),"causal antecedent scope")) return false;
            } else if (k0=='H') {
                const auto* g=std::get_if<新关系含义单元>(&it->内容);
                if (!核(g && g->参数组.size()==2 && !r.候选组.front().关系读据.empty(),"feature schema")) return false;
                const auto* x=std::get_if<新绑定指称>(&g->参数组[0].取值);
                const auto* y=std::get_if<新绑定指称>(&g->参数组[1].取值);
                if (!核(x && y && x->节点==E && y->节点==实例,"holder / feature")) return false;
            } else if (k0=='L') {
                const auto* g=std::get_if<新内容算子>(&it->内容);
                if (!核(g && g->种类==新内容算子种类::条件 && g->内容引用组.size()==2,"outer condition")) return false;
                auto next=g->内容引用组.back();
                for (auto kind:{D::说明,D::并列}) {
                    const auto node=项(next);
                    const auto* group=node==网.内容项组.end()?nullptr:std::get_if<新篇章组合>(&node->内容);
                    if (!核(group && group->种类==kind && group->有序子项组.size()==2,"nested discourse")) return false;
                    next=group->有序子项组.front();
                }
            } else if (k0=='S' || k0=='I' || k0=='T') {
                const auto* g=std::get_if<新篇章组合>(&it->内容);
                if (!核(g && g->种类==(k0=='T'?D::转折:D::说明) && g->有序子项组.size()==2,"discourse")) return false;
                if (k0=='S') {
                    const auto p=项(g->有序子项组.front());
                    const auto* child=p==网.内容项组.end()?nullptr:std::get_if<新篇章组合>(&p->内容);
                    if (!核(child && child->种类==D::并列 && child->有序子项组.size()==2,"summary scope")) return false;
                }
            } else if (k0=='N' || k0=='C') {
                const auto* g=std::get_if<新内容算子>(&it->内容);
                if (!核(g && g->种类==新内容算子种类::条件 && g->内容引用组.size()==2,"conditional")) return false;
                const auto p=项(g->内容引用组.front());
                if (p==网.内容项组.end()) return false;
                const auto* op=std::get_if<新内容算子>(&p->内容);
                if (!核(k0=='N' ? op && op->种类==新内容算子种类::否定 : std::holds_alternative<新静态含义单元>(p->内容),"antecedent")) return false;
            } else if (k0=='F' || k0=='R' || k0=='E') {
                const auto* g=std::get_if<新内容算子>(&it->内容);
                if (!核(g && g->量化方式==(k0=='F'?新量化方式::全称:k0=='E'?新量化方式::存在:新量化方式::任指) && g->内容引用组.size()==1,"quantifier")) return false;
                const auto p=项(g->内容引用组.front());
                const auto* rel=p==网.内容项组.end()?nullptr:std::get_if<新关系含义单元>(&p->内容);
                if (!核(rel && rel->参数组.size()==2 && !r.候选组.front().关系读据.empty(),"formal relation")) return false;
                const auto* q=std::get_if<新限域变量>(&rel->参数组[0].取值);
                const auto* b=std::get_if<新绑定指称>(&rel->参数组[1].取值);
                if (!核(q && q->限域概念==域 && q->绑定算子==it->编号 && b && b->节点==部,"quantified arguments")) return false;
            } else {
                for (char k:row.域序) {
                    const auto* a=it==网.内容项组.end()?nullptr:std::get_if<新内容算子>(&it->内容);
                    if (!核(a && a->内容引用组.size()==1,"atom child edge")) return false;
                    if (k=='-') {
                        if (!核(a->种类==新内容算子种类::否定,"negation scope")) return false;
                    } else if (k=='?') {
                        if (!核(a->态度种类==A::询问 && a->角色组.empty() && a->确认范围==新确认范围::真值,"embedded truth")) return false;
                    } else {
                        if (!核(k=='Q' ? a->种类==新内容算子种类::引述 : a->态度种类==(k=='U'?A::理解:A::知道),"attitude scope")) return false;
                        if (!核(a->角色组.size()==1 && a->角色组.front().名称==(k=='Q'?"原说话者":"持有者")
                            && a->角色组.front().指称==新表达指称{新绑定指称{I::存在,k=='Q'?人:E}},"speaker role")) return false;
                    }
                    it=项(a->内容引用组.front());
                }
                if (!核(it!=网.内容项组.end(),"leaf reachable")) return false;
                const auto* leaf=std::get_if<新静态含义单元>(&it->内容);
                if (!核(leaf && leaf->主体==新表达指称{新绑定指称{I::存在,部}},"proposition subject")) return false;
            }
            // 生成允许选文体。两次解释均面对同一个含全部对照项的范围，不传预选模式。
            std::vector<正式含义模式视图> 文体;
            for (const auto& v:范围)
                if (子项.contains(v.模式.定义.模式标识) || v.模式.节点==r.候选组.front().模式) 文体.push_back(v);
            std::vector<正式成文原模式> 子句来源;
            if (改述组 || 倒序组) for (const auto& item:网.内容项组) {
                if (item.所用知识组.size()!=1) continue;
                const auto 用过=item.所用知识组.front();
                if (std::ranges::any_of(文体,[&](const auto& v){return v.仅子句 && v.模式.节点==用过;}))
                    子句来源.push_back({item.编号,用过});
            }
            const auto out=按正式含义模板成文并回读(网,文体,写,parse,{},子句来源);
            const bool ok=out.状态==S::已完成 && out.正文==row.正文 && out.独立回读 && 正式含义语义等价(网,out.独立回读->含义网);
            std::printf("KNOW write=%s status=%u equivalent=%d text=%s\n",row.名.c_str(),static_cast<unsigned>(out.状态),ok,out.正文.c_str());
            return 核(ok,"knowledge roundtrip");
        };
        std::size_t 通过=0;
        for (const auto& row:表) if (check(row)) ++通过;
        if (通过!=std::size(表)) return false;
        std::printf("KNOW PASS semantic=%zu\n",通过);
        return true;
    }
    if (单关系验收=="name-materials") {
        using I=新指称类别;
        using R=新组织绑定角色;
        using S=新表达结构组织状态;
        auto& 语言=服务.语言服务;
        const auto 语种=*当前->中文语言节点;
        const auto F=服务.词服务.读取已装配名称挂接类型();
        const auto 参数=服务.存在概念服务.读取方向名称参数概念保护();
        const auto 字=服务.词服务.建立或取得词条({语种,严格UTF8字节精确规范化合同节点,"取材例词",{}});
        if (!核(F && 参数.信息 && !参数.完整保护组.empty() && 字.词条节点,"binding prerequisites")) return false;
        const auto 类型=std::get<信息结构概念定义>(参数.信息->定义).新增项组.at(0).特征类型;
        const auto W=读取方向称名指称(true,语种,"取材例词",服务.词服务,服务.存在概念服务,
            服务.名称关系服务,服务.特征服务,当前->自然语言世界树);
        if (!核(W.状态==方向称名取材状态::已读取,"binding word evidence")) return false;
        const 新绑定指称 H{I::存在,非},L{I::存在,人};
        for (const bool 多:{false,true}) {
            const auto k=语言.查询适用表达组织知识({U::疑问,static_cast<std::uint8_t>(多 ? 8 : 9)});
            if (!核(k.候选组.size()==1 && !k.完整保护.empty(),"binding rule")) return false;
            const auto& rule=k.候选组.front();
            const 新绑定指称 N{I::正式信息,W.指称.节点,多 ? 参数.信息->节点 : W.指称.范围概念};
            组织角色绑定 绑定{{R::说话者,H},{R::受话者,L},{R::正式信息,N},{R::字段特征类型,{I::特征类型,多 ? 类型 : *F}}};
            if (多) 绑定.insert({{R::方向名称,W.指称},{R::所属比较,{I::概念,ft}},{R::被比较方,{I::存在,E}},
                {R::参照方,{I::存在,部}},{R::比较类型,{I::特征类型,ft}}});
            const auto out=按已取角色组织含义(rule,绑定);
            const auto& 网=out.含义网;
            if (!核(out.状态==S::已组织 && !out.完整保护.empty() && out.所用组织知识节点==rule.节点
                && out.取材材料组.size()==绑定.size() && 网.顶层项组.size()==1 && 网.顶层项组.front().表达用途==U::疑问,
                "organization material")) return false;
            const auto& 根=网.内容项组.at(0);
            const auto& 问=std::get<新内容算子>(根.内容);
            if (!核(问.态度种类==新态度种类::询问 && 问.角色组==std::vector<新含义具名角色>{{"询问者",H},{"受询者",L}}
                && 问.内容引用组.size()==(多 ? 3u : 1u) && 网.顶层项组.front().内容引用==根.编号,"binding scope")) return false;
            if (多 && !核(根.角色映射==std::vector<新含义具名角色>{{"方向名称",W.指称},{"所属比较",新绑定指称{I::概念,ft}},
                {"被比较方",新绑定指称{I::存在,E}},{"参照方",新绑定指称{I::存在,部}},{"比较类型",新绑定指称{I::特征类型,ft}}},
                "ordered roles")) return false;
            for (std::size_t j=0;j<问.内容引用组.size();++j) {
                const auto& 项=网.内容项组.at(j+1);
                const auto& 叶=std::get<新静态含义单元>(项.内容);
                const auto& p=std::get<新特征值谓项>(叶.谓项);
                if (!核(项.编号==问.内容引用组[j] && 叶.主体==新表达指称{N}
                    && p.特征类型==新表达指称{绑定.at(R::字段特征类型)},"typed binding")) return false;
                if (多) {
                    if (!核(std::get<新类型化表达值>(p.值)==新类型化表达值{类型,{},1-static_cast<std::int64_t>(j)},"typed choice")) return false;
                } else if (!核(std::get<新表达指称>(p.值)==新表达指称{新疑问代词实例{0,*F,根.编号,{}}},"resolved question type")) return false;
            }
            for (const auto& [r,_]:绑定) {
                auto 缺=绑定;缺.erase(r);
                const auto bad=按已取角色组织含义(rule,缺);
                if (!核(bad.状态==S::缺材 && bad.取材材料组.empty() && bad.含义网.内容项组.empty(),"missing material")) return false;
            }
            std::printf("NAME material rule=%llu roles=%zu children=%zu withheld=%zu\n",rule.节点.值,绑定.size(),问.内容引用组.size(),绑定.size());
        }
        std::printf("NAME PASS material rules=2\n");
        return true;
    }
    if (单关系验收=="knowledge-relation-alignment" || 单关系验收=="knowledge-relation-learning") {
        using K=新语言知识状态;
        using C=新语言知识角色类别;
        using P=新语言知识参数角色;
        using T=新语言知识角色种类;
        using W=新语言表达组成种类;
        auto& 语言=服务.语言服务;
        auto& 词=服务.词服务;
        const auto 中文=*当前->中文语言节点;
        const auto 组=所有者.按底册编号读取关系定义("B001-1");
        if (!核(组.状态==RS::已读取 && 组.闭包.size()==1,"alignment formal dependency")) return false;
        const auto R=组.闭包.front().身份;
        新语言结构概念定义 d{};
        d.种子标识="SC-隔离-连续组成的共享位置";
        d.种类=新语言结构信息种类::复合含义;
        d.细目=新语言结构目的细目::陈述;
        d.含义角色组={{"A",T::领域对象引用,P::整体,{C::存在},false},
            {"B",T::领域对象引用,P::部分,{C::存在},false},{"C",T::领域对象引用,P::目标内容,{C::存在},false}};
        auto& g=d.组合.emplace();
        g.篇章=新篇章组合种类::文本顺序;
        g.子项组={{"关系",{"A","B"},R},{"关系",{"B","C"},R}};
        if (!核(d.展开组合(),"alignment expand")) return false;
        constexpr auto 版本="隔离-多例对齐-v1";
        const auto sc=语言.建立或取得结构概念(d,版本);
        if (!核(sc.状态==K::已完成 && sc.信息,"alignment structure")) return false;
        新语言表达模式定义 m{};
        m.模式标识="隔离.多例共有位置";
        m.槽位表={{"x",false,{}},{"y",false,{}},{"z",false,{}}};
        m.映射组={{"x","A"},{"y","B"},{"z","C"}};
        m.组成项组={{W::模式槽位,{},"x"},{W::固定词面,"直接包含",{}},{W::模式槽位,{},"y"},
            {W::固定词面,"，",{}},{W::固定词面,"后者",{}},{W::固定词面,"直接包含",{}},
            {W::模式槽位,{},"z"},{W::固定词面,"。",{}}};
        for (const auto& x:m.组成项组) if (x.种类==W::固定词面) {
            const auto 原=词.按规范化词面查询(中文,严格UTF8字节精确规范化合同节点,x.词面);
            std::printf("REL-ALIGN lexeme=%s existing=%d\n",x.词面.c_str(),原.信息.has_value());
            if (!核(词.建立或取得词条({中文,严格UTF8字节精确规范化合同节点,x.词面,{}}).词条节点.has_value(),
                "alignment lexeme")) return false;
        }

        const auto 模式=语言.建立或取得表达模式(中文,sc.信息->节点,m,版本,词);
        if (!核(模式.状态==K::已完成 && 模式.信息,"alignment expression")) return false;
        const auto 挂名=[&](const auto& e,const char* 名) {
            const auto t=词.建立或取得词条({中文,严格UTF8字节精确规范化合同节点,名,{}});
            return t.词条节点 && e.专属存在概念节点 && 服务.名称关系服务.建立或取得名称关系(
                *e.专属存在概念节点,*t.词条节点).名称关系节点.has_value();
        };
        if (!核(挂名(整体,"试件甲") && 挂名(部分,"试件乙") && 挂名(非部分,"试件丙"),"alignment names")) return false;
        const bool 学习验证=单关系验收=="knowledge-relation-learning";
        if (学习验证) {
            constexpr auto 会话="isolated-message-relation",窗="relation-learning";
            const auto 位=外设.建立或取得对话框场景(会话,窗);
            const auto 确=外设.明确确认本次网页交互(会话,窗);
            const auto s=外设.读取已确认临时场景来源(会话,窗);
            if (!位.定位 || 确.状态!=新外设事实状态::已完成 || !s.确认.场景 || !s.确认.窗口
                || !s.确认.确认 || !s.本窗外设对端) return false;
            const auto a=当前->世界树.采用已确认临时交互场景({*s.确认.场景,*s.确认.窗口,*s.确认.确认,*s.本窗外设对端});
            if (!a.信息 || a.信息->自我!=*装配.自我->自我存在) return false;
        }
        std::vector<稳定编码> 消息组;
        for (const auto* 文:{"试件甲直接包含试件乙，后者直接包含试件丙。",
                "试件丙直接包含试件乙，后者直接包含试件甲。",
                "试件甲直接包含试件丙，后者直接包含试件甲。"}) {
            const auto 收=建消息(学习验证 ? "relation-learning" : "first",文,711+消息组.size());
            if (!核(收 && 收->UTF8正文==文 && 当前->自然语言世界树.建立或取得接收来源场景(收->消息节点).信息,
                "alignment message")) return false;
            消息组.push_back(收->消息节点);
        }
        if (学习验证) {
            const auto 求=[&](std::string_view a,std::string_view c) {
                const auto r=复合关系学习入口::取得可复用定义(消息组,中文,sc.信息->节点,
                    a,c,服务,当前->自然语言世界树,外设,关系,所有者,当前->学习治理,当前->任务服务);
                std::printf("REL-LEARN %.*s->%.*s status=%u record=%llu D=%llu T=%llu R=%llu sources=%zu input=%lld output=%lld\n",
                    int(a.size()),a.data(),int(c.size()),c.data(),unsigned(r.状态),r.记录号,r.需求.值,
                    r.任务.值,r.定义.值,r.来源数,r.输入位,r.输出位);
                if (r.任务.值 && !r.定义.值) {
                    const auto h=当前->任务服务.读取学习激活资格(r.需求,r.任务,{});
                    std::printf("REL-QUALIFICATION status=%u\n",static_cast<unsigned>(h.状态));
                    if (h.信息) std::printf("REL-EVIDENCE size=%zu accepted=%zu\n",
                        h.信息->保护.size(),h.信息->已承接来源.size());
                }
                return r;
            };
            for (const auto m:消息组) {
                const auto r=语言.读取正式消息角色(m,新外设消息方向::接收);
                if (!r.信息 || !r.信息->说话者 || !r.信息->受话者)
                    return 核(false,"learning input lacks formal message participants");
                std::printf("REL-ORIGIN message=%llu status=%u speaker=%llu receiver=%llu\n",
                    m.值,static_cast<unsigned>(r.状态),r.信息->说话者->值,r.信息->受话者->值);
            }
            const auto 逆=求("C","A");
            if (!核(逆.状态==RS::输入不合法 && !逆.记录号 && !逆.定义.值,"learning refuses reversed role use")) return false;
            const auto 初=求("A","C");
            if (!核(初.状态==RS::已建立 && 初.需求.值 && 初.任务.值 && 初.定义.值 && 初.记录号
                && 初.来源数==3,"learning registered via accepted task")) return false;
            const auto 追加=建消息("relation-learning","试件乙直接包含试件丙，后者直接包含试件甲。",714);
            if (!追加 || !当前->自然语言世界树.建立或取得接收来源场景(追加->消息节点).信息) return false;
            消息组.push_back(追加->消息节点);
            const auto 再=求("A","C");
            if (!核(再.状态==RS::已复用 && 再.需求==初.需求 && 再.任务==初.任务 && 再.定义==初.定义
                && 再.记录号==初.记录号 && 再.来源数==4,"learning equivalent definition and identities")) return false;
            const 新学习读据服务 读据{服务.存在服务,词,服务.名称关系服务,服务.特征服务,服务.特征概念服务,
                服务.二次特征概念服务,当前->任务服务,&当前->方法服务};
            const auto D=当前->学习治理.读取正式学习需求(读据,初.需求);
            const auto 任务读=当前->任务服务.读取学习任务(初.需求);
            if (!核(D.信息 && D.信息->结构概念==sc.信息->节点 && D.信息->记录.号==初.记录号
                && D.信息->自我==*装配.自我->自我存在 && 任务读.任务节点==初.任务,"learning independent D T")) return false;
            const auto 记录=当前->学习治理.读取(D.信息->记录);
            if (!记录.记录 || 记录.记录->来源组.size()!=消息组.size()) return false;
            for (std::size_t i=0;i<消息组.size();++i) {
                const auto& p=记录.记录->来源组[i];
                if (!核(p.进度==新学习进度::已解决 && p.来源.原消息==消息组[i] && p.解决依据==初.定义
                    && p.需求==初.需求 && p.任务==初.任务,"learning adopted original evidence")) return false;
                std::printf("REL-SOURCE message=%llu scene=%llu body=%llu mode=%llu\n",
                    p.来源.原消息.值,p.来源.阶段.值,p.来源.材料.值,p.来源.查验依据.at(1).值);
            }
            const auto 闭=所有者.读取关系定义(初.定义);
            const auto x=std::ranges::find(闭.闭包,初.定义,&统一关系定义项::身份);
            if (!核(闭.状态==RS::已读取 && 闭.闭包.size()==2 && x!=闭.闭包.end()
                && x->定义.角色.size()==3 && x->定义.角色[1].可见性==统一关系可见性::内部
                && x->定义.体==统一关系定义{{},std::vector<统一关系子项>{
                    {R,{{0,0},{1,1}}},{R,{{0,1},{1,2}}}}}.体,"learning formal closure and shared role")) return false;
            const auto 场=*装配.世界树->世界树根场景;
            const auto 首=服务.场景服务.建立区间成员存在(场,{});
            if (!首.存在节点) return false;
            const auto 中=服务.场景服务.建立区间成员存在(场,{首.存在节点,{}});
            if (!中.存在节点) return false;
            const auto 末=服务.场景服务.建立区间成员存在(场,{中.存在节点,{}});
            if (!末.存在节点) return false;
            const auto 用=关系.形成关系使用(初.定义,{{初.输入位,*首.存在节点}});
            if (!核(用.状态==RS::已读取 && 用.使用,"new instance formal binding")) return false;
            const auto 实=关系.补全关系参数(*用.使用,初.输出位);
            std::printf("REL-USE first=%llu internal=%llu last=%llu state=%u size=%zu\n",
                首.存在节点->值,中.存在节点->值,末.存在节点->值,unsigned(实.状态),实.候选.size());
            return 核(实.状态==RS::已完整枚举 && 实.候选==std::vector<统一关系参数值>{*末.存在节点},
                "new instance learned composition exact projection");
        }
        const auto 取材=组合专名取材(服务,中文);
        const auto 读=[&](std::span<const 稳定编码> ids,std::stop_token 停止={}) {
            return 对齐接收关系组合(ids,中文,sc.信息->节点,语言,词,当前->自然语言世界树,外设,关系,取材,停止);
        };
        const auto 对=读(消息组);
        std::printf("REL-ALIGN status=%u rows=%zu roles=%zu leaves=%zu evidence=%zu\n",
            static_cast<unsigned>(对.状态),对.样本.size(),对.局部角色.size(),对.子项.size(),对.保护.size());
        using 槽表=std::vector<std::pair<std::int64_t,std::string>>;
        if (!核(对.状态==RS::已读取 && 对.样本.size()==3 && !对.保护.empty() && 对.子项.size()==2
            && 对.局部角色==std::vector<std::string>{"A","B","C"}
            && 对.观察到变化==std::vector<bool>{true,true,true}
            && 对.子项[0].关系==R && 对.子项[1].关系==R && 对.子项[0].句型==对.子项[1].句型
            && 对.子项[0].有序路径==std::vector<std::size_t>{0,0} && 对.子项[1].有序路径==std::vector<std::size_t>{0,1}
            && 对.子项[0].局部槽位==槽表{{0,"A"},{1,"B"}} && 对.子项[1].局部槽位==槽表{{0,"B"},{1,"C"}},"alignment paths")) return false;
        const 稳定编码 expected[][3]={{E,部,非},{非,部,E},{E,非,E}};
        for (std::size_t j=0;j<3;++j) {
            const auto& x=对.样本[j];
            const auto 原=外设.读取消息保护(消息组[j]);
            if (!核(x.消息==消息组[j] && 原.消息 && 原.消息->正文材料节点==x.原文材料 && 有效(x.场景)
                && x.模式==模式.信息->节点 && x.绑定.size()==3 && x.角色出现.size()==3,"alignment provenance")) return false;
            for (std::size_t k=0;k<3;++k) if (!核(std::get<新绑定指称>(x.绑定[k]).节点==expected[j][k]
                && x.角色出现[k].size()==1 && x.角色出现[k][0].长度==3
                && (!k || x.角色出现[k][0].起始>x.角色出现[k-1][0].起始),"alignment round trip")) return false;
            std::printf("REL-ALIGN source=%llu scene=%llu A=%llu B=%llu C=%llu\n",x.消息.值,x.场景.值,
                expected[j][0].值,expected[j][1].值,expected[j][2].值);
        }
        std::stop_source 停;停.request_stop();
        const auto 单=读(std::span{消息组}.first(1));
        const auto 止=读(消息组,停.get_token());
        消息组[1]=消息组[0];
        const auto 重=读(消息组);
        if (!核(单.状态==RS::范围未完成 && 止.状态==RS::前提已变化 && 重.状态==RS::输入不合法
            && 单.样本.empty() && 止.样本.empty() && 重.样本.empty(),"alignment refusal")) return false;
        std::printf("REL-ALIGN PASS distinct-roles=3 shared=1 replay=3 duplicate=reject single=reject stopped=reject\n");
        return true;
    }

    if (单关系验收=="name-compositions" || 单关系验收=="knowledge-relation-occurrences") {
        using K=新语言知识状态;
        using C=新语言知识角色类别;
        using I=新指称类别;
        using S=表达模式匹配状态;
        auto& 语言=服务.语言服务;
        const auto 语种=*当前->中文语言节点;
        const auto 挂接=服务.词服务.读取已装配名称挂接类型();
        const auto 参数=服务.存在概念服务.读取方向名称参数概念保护();
        const auto 字=服务.词服务.建立或取得词条({语种,严格UTF8字节精确规范化合同节点,"例词",{}});
        if (!核(挂接 && 参数.信息 && !参数.完整保护组.empty() && 字.词条节点,"name prerequisites")) return false;
        const auto 类型=std::get<信息结构概念定义>(参数.信息->定义).新增项组.at(0).特征类型;
        const auto 词=读取方向称名指称(true,语种,"例词",服务.词服务,服务.存在概念服务,
            服务.名称关系服务,服务.特征服务,当前->自然语言世界树);
        const auto 目录=语言.枚举全部表达模式(语种,服务.词服务,true);
        if (!核(词.状态==方向称名取材状态::已读取 && 目录.状态==K::已完成,"name catalogue")) return false;
        const auto 子=std::ranges::find_if(目录.信息组,[](const auto& x){return x.定义.模式标识=="特征取值.准确值陈述子句";});
        if (!核(子!=目录.信息组.end(),"example child")) return false;
        const auto 子构=语言.获取结构概念(子->结构概念节点);
        if (!核(子构.信息 && 子构.信息->定义.含义网模板 && !子构.完整保护.empty(),"example relation evidence")) return false;
        const auto& 子定=子构.信息->定义;
        const 正式含义模式视图 子视图{*子,*子定.含义网模板,子定.含义角色组};
        const auto 读=[&](const 新语言结构含义角色& r,std::optional<std::string_view> s,
            std::span<const 新含义原文范围>)->std::optional<正式强类型角色取材>{
            if (s=="例词") return 正式强类型角色取材{C::正式信息节点,词.指称};
            if (s=="甲体" || s=="乙体") return 正式强类型角色取材{C::存在,新绑定指称{I::存在,s=="甲体" ? E : 部}};
            if (s=="温度") return 正式强类型角色取材{r.允许类别组.front(),新绑定指称{I::特征类型,ft}};
            if (s=="37摄氏度" || s=="28摄氏度") return 正式强类型角色取材{C::I64标量,
                新类型化表达值{ft,单位,std::int64_t{s=="37摄氏度" ? 37 : 28}}};
            if (s=="比较概念" || (!s && r.局部编号=="C")) return 正式强类型角色取材{C::特征概念,新绑定指称{I::概念,ft}};
            if (s) return {};
            if (r.局部编号=="H" || r.局部编号=="L") return 正式强类型角色取材{C::存在,新绑定指称{I::存在,r.局部编号=="H" ? 非 : 人}};
            if (r.局部编号=="N") return 正式强类型角色取材{C::正式信息节点,新绑定指称{I::正式信息,词.指称.节点,参数.信息->节点}};
            if (r.局部编号=="F") return 正式强类型角色取材{C::正式特征类型,新绑定指称{I::特征类型,类型}};
            if (r.局部编号=="V") return 正式强类型角色取材{C::查询特征值,新疑问代词实例{0,*挂接,0,{}}};
            return {};
        };
        const auto 写=[&](const 新语言结构含义角色&,const 正式成文角色材料& arg)->std::optional<std::string>{
            const auto* v=std::get_if<新表达指称>(&arg);
            if (!v) return {};
            if (const auto* b=std::get_if<新绑定指称>(v)) {
                if (*b==词.指称) return "例词";
                if (b->节点==ft) return b->类别==I::概念 ? "比较概念" : "温度";
                if (b->节点==E || b->节点==部) return b->节点==E ? "甲体" : "乙体";
            }
            if (const auto* x=std::get_if<新类型化表达值>(v);x && x->类型==ft && x->单位==单位)
                return std::to_string(std::get<std::int64_t>(x->准确值))+"摄氏度";
            return {};
        };
        if (单关系验收=="knowledge-relation-occurrences") {
            const auto 叶证=读取组合句型对应(*子,子构);
            if (!核(叶证.状态==RS::已读取 && 叶证.项组.size()==1,"occurrence pattern")) return false;
            const std::map<稳定编码,正式句式句型对应结果> 局部{{子->节点,叶证}};
            std::set<新篇章组合种类> 已核;
            for (const auto& a:目录.信息组) {
                const auto sc=语言.获取结构概念(a.结构概念节点);
                if (!核(sc.状态==K::已完成 && sc.信息 && !sc.完整保护.empty(),"parent evidence")) return false;
                const auto& d=sc.信息->定义;
                if (!d.组合 || !d.组合->篇章 || !d.含义网模板) continue;
                const bool 带例=取方向称名模板角色(d,*挂接).has_value();
                if (!带例 && a.定义.模式标识!="篇章因果.因为所以") continue;
                const std::map<std::string,std::string> 词面{{"W","例词"},{"C","比较概念"},{"A","甲体"},{"B","乙体"},{"K","温度"},
                    {"P","乙体的温度是28摄氏度"},{"Q","甲体的温度是37摄氏度"}};
                std::string 正文;
                for (const auto& z:a.定义.组成项组)
                    正文+=z.种类==新语言表达组成种类::固定词面 ? z.词面 : 词面.at(z.槽位字母);
                const auto 消息=建消息("first",正文,401+已核.size());
                if (!核(消息 && 消息->UTF8正文==正文,"occurrence source")) return false;
                const auto 场景=当前->自然语言世界树.建立或取得接收来源场景(消息->消息节点);
                if (!核(场景.信息.has_value(),"occurrence scene")) return false;
                const auto id=场景.信息->场景节点;
                正式含义模式视图 主{a,*d.含义网模板,d.含义角色组,false,true};
                主.有序比较例证=带例;
                const auto parse=[&](std::string_view text){
                    return 解释正式含义网文本(text,std::span{&主,1},读,id,&关系,{},0,false,
                        [&](std::string_view s,std::int64_t off){
                            return 解释正式含义网文本(s,std::span{&子视图,1},读,id,&关系,{},off);
                        });
                };
                const auto r=parse(正文);
                if (!核(r.状态==S::已完成 && r.候选组.size()==1 && r.候选组.front().模式==a.节点,"occurrence parse")) return false;
                const auto& 网=r.候选组.front().含义网;
                const std::vector<正式含义模式视图> 范围{主,{*子,*子定.含义网模板,子定.含义角色组,true}};
                const auto out=按正式含义模板成文并回读(网,范围,写,parse);
                if (!核(out.状态==S::已完成 && out.独立回读 && 正式含义语义等价(网,out.独立回读->含义网),"occurrence independent read")) return false;
                auto 正式=网;
                auto root=std::ranges::find(正式.内容项组,正式.顶层项组.front().内容引用,&新含义内容项::编号);
                root->所用知识组.push_back(a.节点);
                const auto 投影=[&](const auto& g) { return 投影当次组合关系(g,a.节点,范围,局部,{}); };
                const auto 对应=核对正式入站句型组合(正式,投影(正式),{});
                if (!核(对应.状态==RS::已读取 && 对应.项组.size()==2 && !对应.句型读据.empty(),"occurrence binding")) return false;
                for (std::size_t j=0;j<2;++j) {
                    const auto& 项=对应.项组[j];
                    const auto 叶=读取认知内容项(正式,项.内容编号);
                    const auto 参=叶 ? 读取特征取值外参(std::get<新关系含义单元>(叶->内容)) : std::nullopt;
                    const auto 路径=带例 ? std::vector<std::size_t>{0,1,j} : std::vector<std::size_t>{0,j};
                    if (!核(项.有序路径==路径 && 项.句型==叶证.项组.front().句型 && 项.模式==a.节点
                        && 参 && 参->对象->节点==(j ? E : 部) && 参->类型->节点==ft
                        && !叶->原文范围组.empty() && 叶->所用知识组==std::vector{子->节点},"occurrence identity")) return false;
                    auto 缺=正式;
                    std::ranges::find(缺.内容项组,项.内容编号,&新含义内容项::编号)->所用知识组.clear();
                    if (!核(投影(缺).状态==RS::范围未完成 && 投影(缺).项组.empty(),"missing occurrence evidence")) return false;
                }
                auto 错=正式;
                auto& g=std::get<新篇章组合>(std::ranges::find(错.内容项组,root->编号,&新含义内容项::编号)->内容);
                g.种类=新篇章组合种类::转折;
                if (!核(投影(错).状态!=RS::已读取,"wrong scope")) return false;
                std::stop_source stop;
                stop.request_stop();
                if (!核(投影当次组合关系(正式,a.节点,范围,局部,stop.get_token()).状态==RS::前提已变化,"cancelled projection")) return false;
                if (带例) {
                    新接收统一含义 采用{};
                    采用.来源.原文终点=std::ranges::count_if(正文,[](unsigned char c){return (c&0xc0)!=0x80;});
                    采用.网=正式;
                    const auto 端=解码方向称名(采用);
                    if (!核(端 && 端->例证 && 端->例证->主体==std::array{部,E} && 端->例证->值[0]==28
                        && 端->例证->值[1]==37 && 端->例证->单位==单位,"retained adoption limits")) return false;
                }
                已核.insert(*d.组合->篇章);
                std::printf("OCCURRENCE parent=%llu child=%llu pattern=%llu depth=%zu missing=rejected scope=rejected stop=ok text=%s\n",
                    a.节点.值,子->节点.值,对应.项组.front().句型.值,对应.项组.front().有序路径.size(),out.正文.c_str());
            }
            return 核(已核==std::set{新篇章组合种类::因果,新篇章组合种类::说明},"occurrence coverage");
        }
        std::set<稳定编码> 本批;
        std::set<std::int64_t> 方向,答复;
        int 取材=0,例证=0,拒绝=0;
        for (const auto& a : 目录.信息组) {
            const auto sc=语言.获取结构概念(a.结构概念节点);
            if (sc.状态!=K::已完成 || !sc.信息 || sc.完整保护.empty()) return 核(false,"structure evidence");
            const auto& d=sc.信息->定义;
            if (!d.组合 || (!有效(d.组合->固定特征类型) && !有效(d.组合->常量类型))) continue;
            const auto& g=*d.组合;
            const auto m=语言.获取表达模式(a.节点,服务.词服务);
            auto copy=d;
            copy.含义网模板.reset();
            if (!核(m.信息 && m.状态==K::已完成 && !m.完整保护.empty() && m.信息->定义==a.定义
                && m.信息->结构概念节点==a.结构概念节点 && m.信息->可执行语法==a.可执行语法
                && copy.展开组合() && copy==d && 本批.insert(a.结构概念节点).second,"name rebuild")) return false;
            std::printf("NAME mode=%llu sc=%llu name=%s\n",a.节点.值,a.结构概念节点.值,a.定义.模式标识.c_str());
            auto old=d;old.组合.reset();
            const auto bad=语言.建立或取得结构概念(old,sc.信息->种子版本);
            if (!核(bad.状态==K::输入拒绝 && !bad.信息 && !bad.发布种类,"retired whole network")) return false;
            ++拒绝;
            if (d.细目!=新语言结构目的细目::陈述) {
                const bool 多=g.选项展开();
                if (!核(多 ? d==方向选择结构(类型) : d==首次名称结构(*挂接,true),"name question type")) return false;
                const auto 规则=名称取材(d);
                const auto k=语言.查询适用表达组织知识(规则.适用类型);
                if (!核(k.候选组.size()==1 && !k.完整保护.empty(),"projection count")) return false;
                const auto x=语言.读取表达组织知识(k.候选组.front().节点);
                if (!核(x.定义==规则 && !x.完整保护.empty(),"projection match")) return false;
                ++取材;
                if (多) {
                    copy.含义网模板.reset();
                    copy.组合->常量组.at(1)=copy.组合->常量组.at(0);
                    if (!核(!copy.展开组合(),"duplicate choice")) return false;
                }
            } else if (!有效(g.固定特征类型)) {
                if (!核(d==方向答语结构(类型,g.常量组.at(0)),"reply constant")) return false;
                答复.insert(g.常量组.front());
            }
            const bool 称名=取方向称名模板角色(d,*挂接).has_value();
            const bool 有例=称名 && g.篇章.has_value();
            const std::map<std::string,std::string> 词面{{"W","例词"},{"C","比较概念"},{"A","甲体"},{"B","乙体"},{"K","温度"},
                {"P","甲体的温度是37摄氏度"},{"Q","乙体的温度是28摄氏度"}};
            std::string 正文;
            for (const auto& z : a.定义.组成项组) 正文+=z.种类==新语言表达组成种类::固定词面 ? z.词面 : 词面.at(z.槽位字母);
            const auto 消息=建消息("first",正文,200+本批.size());
            if (!核(消息 && 消息->UTF8正文==正文,"name message")) return false;
            const auto 场景=当前->自然语言世界树.建立或取得接收来源场景(消息->消息节点);
            if (!核(场景.信息.has_value(),"name scene")) return false;
            const auto id=场景.信息->场景节点;
            正式含义模式视图 主{a,*d.含义网模板,d.含义角色组,false,true};
            主.有序比较例证=有例;
            const auto parse=[&](std::string_view text){
                return 解释正式含义网文本(text,std::span{&主,1},读,id,&关系,{},0,false,
                    [&](std::string_view s,std::int64_t off){
                        return 解释正式含义网文本(s,std::span{&子视图,1},读,id,&关系,{},off);
                    });
            };
            const auto r=parse(正文);
            std::printf("NAME text=%s status=%u candidates=%zu\n",正文.c_str(),static_cast<unsigned>(r.状态),r.候选组.size());
            if (!核(r.状态==S::已完成 && r.候选组.size()==1 && r.候选组.front().模式==a.节点,"name parse")) return false;
            const auto& 网=r.候选组.front().含义网;
            if (称名) {
                新接收统一含义 采用{};
                采用.来源.原文终点=std::ranges::count_if(正文,[](unsigned char c){return (c&0xc0)!=0x80;});
                采用.网=网;
                auto root=std::ranges::find(采用.网.内容项组,网.顶层项组.at(0).内容引用,&新含义内容项::编号);
                if (!核(root!=采用.网.内容项组.end() && root->所用知识组.empty(),"root knowledge")) return false;
                root->所用知识组.push_back(a.节点);
                const auto 端=解码方向称名(采用);
                if (!核(端 && 端->名称==词.指称 && 端->比较.节点==ft && 端->例证.has_value()==有例
                    && 端->明示方向.has_value()==有效(g.常量类型),"name consumer")) return false;
                if (端->明示方向) {
                    const auto v=std::get<std::int64_t>(端->明示方向->准确值);
                    if (!核(端->明示方向->类型==类型 && v==g.常量组.front(),"explicit direction")) return false;
                    方向.insert(v);
                }
                if (有例) {
                    const auto& 对=*端->例证;
                    if (!核(!端->明示方向 && 对.主体==std::array{E,部} && 对.类型==ft && 对.单位==单位
                        && 对.值[0]==37 && 对.值[1]==28 && 对.子句[0].起始<对.子句[1].起始,"example order")) return false;
                    ++例证;
                }
            }
            std::vector<正式含义模式视图> 范围{主};
            if (有例) 范围.push_back({*子,*子定.含义网模板,子定.含义角色组,true});
            const auto out=按正式含义模板成文并回读(网,范围,写,parse);
            std::printf("NAME generated=%s status=%u\n",out.正文.c_str(),static_cast<unsigned>(out.状态));
            if (!核(out.状态==S::已完成 && out.正文==正文 && out.独立回读 && 正式含义语义等价(网,out.独立回读->含义网),"name roundtrip")) return false;
        }
        if (!核(本批.size()==11 && 取材==2 && 例证==1 && 拒绝==11 && 方向==std::set<std::int64_t>{-1,0,1} && 答复==方向,"name totals")) return false;
        std::printf("NAME PASS structures=%zu projection=%d ordered=%d directions=%zu replies=%zu rejected=%d\n",
            本批.size(),取材,例证,方向.size(),答复.size(),拒绝);
        return true;
    }
    if (单关系验收=="atom-scopes") {
        using K=新语言知识状态;
        using C=新语言知识角色类别;
        using I=新指称类别;
        using S=表达模式匹配状态;
        using A=新态度种类;
        auto& 语言=服务.语言服务;
        const auto 目录=语言.枚举全部表达模式(*当前->中文语言节点,服务.词服务,true);
        if (!核(整体.专属存在概念节点 && 非部分.专属存在概念节点 && 目录.状态==K::已完成,"atom catalogue")) return false;
        const auto 域=*整体.专属存在概念节点,别域=*非部分.专属存在概念节点;
        std::map<稳定编码,新语言结构概念结果> 结构;
        std::map<std::string,const 新语言表达模式信息*> 模式;
        std::set<稳定编码> 本批;
        std::size_t 总数=0;
        for (const auto& a:目录.信息组) {
            auto [it,首次]=结构.try_emplace(a.结构概念节点);
            if (首次) it->second=语言.获取结构概念(a.结构概念节点);
            const auto& sc=it->second;
            if (sc.状态!=K::已完成 || !sc.信息 || sc.完整保护.empty()) return 核(false,"structure evidence");
            const auto& d=sc.信息->定义;
            const auto& g=d.组合;
            if (!g || !g->一元() || 有效(g->固定特征类型) || 有效(g->常量类型)) continue;
            auto copy=d;
            copy.含义网模板.reset();
            if (!copy.展开组合() || copy!=d || !模式.emplace(a.定义.模式标识,&a).second) return 核(false,"rebuild from atom references");
            const auto m=语言.获取表达模式(a.节点,服务.词服务);
            if (!m.信息 || m.状态!=K::已完成 || m.完整保护.empty() || m.信息->定义!=a.定义
                || m.信息->结构概念节点!=a.结构概念节点 || m.信息->可执行语法!=a.可执行语法)
                return 核(false,"atom grammar evidence");
            ++总数;
            本批.insert(a.结构概念节点);
            std::printf("ATOM mode=%llu sc=%llu name=%s\n",a.节点.值,a.结构概念节点.值,a.定义.模式标识.c_str());
        }
        std::printf("ATOM total=%zu structures=%zu\n",总数,本批.size());
        if (!核(总数==129 && 本批.size()==41,"atom totals")) return false;
        std::optional<新原始语言材料引用> 引文;
        const auto 读=[&](const 新语言结构含义角色&,std::optional<std::string_view> s,
            std::span<const 新含义原文范围> spans)->std::optional<正式强类型角色取材>{
            if (引文 && s=="原文" && spans.size()==1 && spans.front().起始==6 && spans.front().长度==2)
                return 正式强类型角色取材{C::子含义,*引文};
            if (s=="甲体" || s=="乙体" || s=="丙体")
                return 正式强类型角色取材{C::存在,新绑定指称{I::存在,s=="甲体"?E:s=="乙体"?部:非,{}}};
            if (s=="甲类" || s=="乙类")
                return 正式强类型角色取材{C::存在概念,新绑定指称{I::概念,s=="甲类"?域:别域,{}}};
            return {};
        };
        const auto 写=[&](const 新语言结构含义角色&,const 正式成文角色材料& arg)->std::optional<std::string>{
            if (const auto* raw=std::get_if<新原始语言材料引用>(&arg);raw && 引文 && *raw==*引文)
                return "原文";
            const auto* v=std::get_if<新表达指称>(&arg);
            const auto* b=v ? std::get_if<新绑定指称>(v):nullptr;
            if (!b) return {};
            if (b->节点==E) return "甲体";
            if (b->节点==部) return "乙体";
            if (b->节点==非) return "丙体";
            if (b->节点==域) return "甲类";
            if (b->节点==别域) return "乙类";
            return {};
        };
        struct 例 {std::string 名,正文,域序; bool 递归=false;};
        const 例 表[]{
            {"认知陈述.知道否定类属","甲体知道乙体不是乙类。","K-"},
            {"认知陈述.不知道肯定类属","甲体不知道乙体是乙类。","-K"},
            {"认知陈述.不知道内嵌类属真值","甲体不知道乙体是不是乙类。","-K?"},
            {"引述陈述.类属子句","甲体说乙体是乙类。","Q"},
            {"认知陈述.理解子含义","甲体理解乙体是乙类。","U",true},
            {"认知陈述.不理解子含义","甲体不理解乙体是乙类。","-U",true},
            {"认知陈述.知道子含义","甲体知道乙体是乙类。","K",true},
            {"认知陈述.不知道显式引文子句","甲体不知道“原文”","-K"}
        };
        std::uint64_t 序=100;
        const auto check=[&](const 例& row) {
            const auto 消息=建消息("first",row.正文,++序);
            if (!核(消息 && 消息->UTF8正文==row.正文,"formal atom message")) return false;
            const auto 场景=当前->自然语言世界树.建立或取得接收来源场景(消息->消息节点);
            if (!核(场景.信息.has_value(),"atom scene")) return false;
            const auto 场景ID=场景.信息->场景节点;
            引文.reset();
            const bool 原文例=row.正文=="甲体不知道“原文”";
            if (原文例) {
                新接收认知来源键 键{消息->消息节点,0,9,{}};
                const auto 前置=语言.建立或取得前置来源({键},外设);
                if (!核(前置.信息.has_value(),"raw source")) return false;
                键.原文起点=6;
                键.原文终点=8;
                const auto 材料=当前->自然语言世界树.建立或取得接收原文范围(语言,键,前置.信息->节点,*当前->中文语言节点);
                if (!核(材料.信息.has_value(),"raw span")) return false;
                引文=新原始语言材料引用{材料.信息->节点};
                新语言原文范围关系证据 证;
                const auto 独读=语言.读取认知原始语言材料(*引文,场景ID,当前->自然语言世界树,外设,服务.特征值服务,&证);
                if (!核(独读.信息 && 独读.信息->范围UTF8原文=="原文" && 证.原消息==消息->消息节点 && !证.完整保护.empty(),"raw provenance")) return false;
            }
            std::vector<正式含义模式视图> 范围;
            const auto 加=[&](const std::string& id,bool 子) {
                if (!模式.contains(id)) return false;
                const auto& m=*模式.at(id);
                const auto& d=结构.at(m.结构概念节点).信息->定义;
                范围.push_back({m,*d.含义网模板,d.含义角色组,子,!子,识别正式句号闭合句组(m,d)});
                return true;
            };
            if (!核(加(row.名,false) && (!row.递归 || 加("存在类属.系词是无终止标记",true)),"atom views")) return false;
            const auto parse=[&](std::string_view t){return 解释正式含义网文本(t,范围,读,场景ID,&关系);};
            const auto r=parse(消息->UTF8正文);
            std::printf("ATOM text=%s status=%u candidates=%zu\n",row.正文.c_str(),static_cast<unsigned>(r.状态),r.候选组.size());
            if (!核(r.状态==S::已完成 && r.候选组.size()==1 && r.候选组.front().模式==范围.front().模式.节点,"atom parse")) return false;
            const auto& 网=r.候选组.front().含义网;
            const auto 项=[&](auto id){return std::ranges::find(网.内容项组,id,&新含义内容项::编号);};
            if (!核(网.所属语言场景==场景ID && 网.顶层项组.size()==1 && 网.顶层项组.front().表达用途==U::陈述,"statement scope")) return false;
            auto it=项(网.顶层项组.front().内容引用);
            for (char k:row.域序) {
                const auto* a=it==网.内容项组.end()?nullptr:std::get_if<新内容算子>(&it->内容);
                if (!核(a && a->内容引用组.size()==1,"atom child edge")) return false;
                if (k=='-') {
                    if (!核(a->种类==新内容算子种类::否定,"negation scope")) return false;
                } else if (k=='?') {
                    if (!核(a->态度种类==A::询问 && a->角色组.empty() && a->确认范围==新确认范围::真值,"embedded truth")) return false;
                } else {
                    if (!核(k=='Q' ? a->种类==新内容算子种类::引述 : a->态度种类==(k=='U'?A::理解:A::知道),"attitude scope")) return false;
                    if (!核(a->角色组.size()==1 && a->角色组.front().名称==(k=='Q'?"原说话者":"持有者")
                        && a->角色组.front().指称==新表达指称{新绑定指称{I::存在,E}},"speaker role")) return false;
                }
                it=项(a->内容引用组.front());
            }
            if (!核(it!=网.内容项组.end(),"leaf reachable")) return false;
            if (原文例) {
                const auto* raw=std::get_if<新原始语言材料引用>(&it->内容);
                if (!核(raw && *raw==*引文,"original words preserved")) return false;
                const auto 组=按正式态度取材(语言,场景ID,E,A::知道,true,{C::子含义,*raw});
                if (!核(组.信息 && 正式含义语义等价(*组.信息,网),"raw material binding")) return false;
            } else {
                if (!核(std::holds_alternative<新静态含义单元>(it->内容),"understood proposition")) return false;
                if (row.递归) {
                    std::vector<正式含义模式视图> 子;
                    const auto& v=范围.back();
                    子.push_back({v.模式,v.模板,v.角色组});
                    const auto 载=解释正式含义网文本("乙体是乙类",子,读,场景ID,&关系);
                    if (!核(载.状态==S::已完成 && 载.候选组.size()==1,"material independent parse")) return false;
                    const auto 组=按正式态度取材(语言,场景ID,E,row.域序.back()=='U'?A::理解:A::知道,
                        row.域序.front()=='-',{C::子含义,std::cref(载.候选组.front().含义网)});
                    if (!核(组.信息 && 正式含义语义等价(*组.信息,网),"nested projection")) return false;
                }
            }
            const auto out=按正式含义模板成文并回读(网,范围,写,parse);
            std::printf("ATOM generated=%s status=%u\n",out.正文.c_str(),static_cast<unsigned>(out.状态));
            return 核(out.状态==S::已完成 && out.正文==row.正文 && out.独立回读 && 正式含义语义等价(网,out.独立回读->含义网),"atom roundtrip");
        };
        std::size_t 通过=0;
        for (const auto& row:表) if (check(row)) ++通过;
        if (通过!=std::size(表)) return false;
        std::printf("ATOM PASS semantic=%zu\n",通过);
        return true;
    }
    if (单关系验收=="clause-combinations") {
        using K=新语言知识状态;
        using C=新语言知识角色类别;
        using I=新指称类别;
        using S=表达模式匹配状态;
        using D=新篇章组合种类;
        auto& 语言=服务.语言服务;
        const auto 目录=语言.枚举全部表达模式(*当前->中文语言节点,服务.词服务,true);
        if (!核(整体.专属存在概念节点 && 非部分.专属存在概念节点 && 目录.状态==K::已完成,"clause catalogue")) return false;
        const auto 域=*整体.专属存在概念节点,别域=*非部分.专属存在概念节点;
        std::map<稳定编码,新语言结构概念结果> 结构;
        std::map<std::string,const 新语言表达模式信息*> 模式;
        std::set<稳定编码> 本批;
        std::size_t 总数=0;
        for (const auto& a:目录.信息组) {
            auto [it,首次]=结构.try_emplace(a.结构概念节点);
            if (首次) it->second=语言.获取结构概念(a.结构概念节点);
            const auto& sc=it->second;
            if (sc.状态!=K::已完成 || !sc.信息 || sc.完整保护.empty()) return 核(false,"structure evidence");
            const auto& d=sc.信息->定义;
            const auto& g=d.组合;
            if (!g || !g->篇章 || std::ranges::none_of(g->子项组,[](const auto& c){return c.基元=="子句";})) {
                if (d.含义网模板) 模式.emplace(a.定义.模式标识,&a);
                continue;
            }
            if (*g->篇章==D::并列 && g->子项组.size()==2) continue;
            auto copy=d;
            copy.含义网模板.reset();
            if (!copy.展开组合() || copy!=d || !模式.emplace(a.定义.模式标识,&a).second) return 核(false,"rebuild from clause references");
            const auto m=语言.获取表达模式(a.节点,服务.词服务);
            if (!m.信息 || m.状态!=K::已完成 || m.完整保护.empty() || m.信息->定义!=a.定义
                || m.信息->结构概念节点!=a.结构概念节点 || m.信息->可执行语法!=a.可执行语法)
                return 核(false,"clause grammar evidence");
            ++总数;
            本批.insert(a.结构概念节点);
            std::printf("CLAUSE mode=%llu sc=%llu name=%s\n",a.节点.值,a.结构概念节点.值,a.定义.模式标识.c_str());
        }
        std::printf("CLAUSE total=%zu structures=%zu\n",总数,本批.size());
        if (!核(总数==233 && 本批.size()==9,"clause totals")) return false;
        const auto 读=[&](const 新语言结构含义角色&,std::optional<std::string_view> s,
            std::span<const 新含义原文范围>)->std::optional<正式强类型角色取材>{
            if (s=="甲体" || s=="乙体" || s=="丙体")
                return 正式强类型角色取材{C::存在,新绑定指称{I::存在,s=="甲体"?E:s=="乙体"?部:非,{}}};
            if (s=="甲类" || s=="乙类")
                return 正式强类型角色取材{C::存在概念,新绑定指称{I::概念,s=="甲类"?域:别域,{}}};
            return {};
        };
        const auto 写=[&](const 新语言结构含义角色&,const 正式成文角色材料& arg)->std::optional<std::string>{
            const auto* v=std::get_if<新表达指称>(&arg);
            const auto* b=v ? std::get_if<新绑定指称>(v):nullptr;
            if (!b) return {};
            if (b->节点==E) return "甲体";
            if (b->节点==部) return "乙体";
            if (b->节点==非) return "丙体";
            if (b->节点==域) return "甲类";
            if (b->节点==别域) return "乙类";
            return {};
        };
        struct 例 {std::string 名,正文; D 种类; std::string 嵌入;};
        const 例 表[]{
            {"篇章因果.因为所以","因为甲体是甲类，所以乙体是乙类。",D::因果},
            {"篇章时间顺序.先再","先甲体是甲类，再乙体是乙类。",D::时间顺序},
            {"篇章说明.也就是说","甲体是甲类，也就是说乙体是乙类。",D::说明},
            {"篇章转折.固然类属但是全文","甲体固然是甲类，但是乙体是乙类。",D::转折,"存在类属.固然是无终止标记"},
            {"篇章转折.却否定归类全文","甲体是甲类，乙体却不是乙类。",D::转折},
            {"篇章文本顺序.句号闭合全文","甲体是甲类。乙体是乙类。",D::文本顺序,"篇章文本顺序.句号闭合子句"},
            {"篇章文本顺序.单句后虽然但全文","甲体是甲类，虽然乙体是乙类，但丙体是甲类。",D::文本顺序,"篇章转折.虽然但子句"},
            {"篇章多项并列.首先是其次是最后是全文","首先是甲体属于甲类，其次是乙体属于乙类，最后是丙体属于甲类。",D::并列,"存在类属.谓词属于无终止标记"},
            {"方法说明.一种方法","乙体是乙类的一种方法是甲体是甲类。",D::目的},
            {"方法说明.手段在前","一种方法是甲体是甲类，目的是乙体是乙类。",D::目的}
        };
        std::optional<稳定编码> 原场景;
        std::vector<稳定编码> 原关系;
        std::uint64_t 序=100;
        const auto check=[&](const 例& row) {
            const auto 消息=建消息("first",row.正文,++序);
            if (!核(消息 && 消息->UTF8正文==row.正文,"formal clause message")) return false;
            const auto 场景=当前->自然语言世界树.建立或取得接收来源场景(消息->消息节点);
            if (!核(场景.信息.has_value(),"clause scene")) return false;
            const auto 场景ID=场景.信息->场景节点;
            std::vector<正式含义模式视图> 范围;
            const auto 加=[&](const std::string& id,bool 子) {
                if (!模式.contains(id)) return false;
                const auto& m=*模式.at(id);
                const auto& d=结构.at(m.结构概念节点).信息->定义;
                范围.push_back({m,*d.含义网模板,d.含义角色组,子,!子,识别正式句号闭合句组(m,d)});
                return true;
            };
            if (!核(加(row.名,false) && 加("存在类属.系词是无终止标记",true)
                    && (row.嵌入.empty() || 加(row.嵌入,true)),"clause views")) return false;
            const auto& sc=结构.at(范围.front().模式.结构概念节点).信息->定义;
            const auto parse=[&](std::string_view t){return 解释正式含义网文本(t,范围,读,场景ID,&关系);};
            const auto r=parse(消息->UTF8正文);
            std::printf("CLAUSE text=%s status=%u candidates=%zu\n",row.正文.c_str(),static_cast<unsigned>(r.状态),r.候选组.size());
            if (!核(r.状态==S::已完成 && r.候选组.size()==1 && r.候选组.front().模式==范围.front().模式.节点,"clause parse")) return false;
            const auto& 网=r.候选组.front().含义网;
            const auto 项=[&](auto id){return std::ranges::find(网.内容项组,id,&新含义内容项::编号);};
            const auto 根=项(网.顶层项组.front().内容引用);
            const auto* 组=根==网.内容项组.end()?nullptr:std::get_if<新篇章组合>(&根->内容);
            if (!核(组 && 组->种类==row.种类 && 组->有序子项组.size()==(row.种类==D::并列 ? 3:2),"clause positions")) return false;
            if (!核(网.所属语言场景==场景ID,"same source scene")) return false;
            if (row.种类==D::目的) {
                std::vector<基础联合节点快照> 保护;
                const auto 说明=读取正式子句说明(sc,网,所有者,保护);
                if (!核(说明.size()==2 && !保护.empty() && 说明[0].关系!=说明[1].关系
                    && 说明[0].有序内容==std::vector{组->有序子项组.front()} && 说明[1].有序内容==std::vector{组->有序子项组.back()}
                    && 说明[0].逻辑位置==1 && 说明[1].逻辑位置==1,"formal explanation parameters")) return false;
                const auto 指向=[&](std::size_t i,稳定编码 主体,稳定编码 类) {
                    const auto part=项(说明[i].有序内容.front());
                    if (part==网.内容项组.end() || part->原文范围组.empty()) return false;
                    const auto* v=std::get_if<新静态含义单元>(&part->内容);
                    if (!v || v->时间 || v->范围) return false;
                    const auto* k=std::get_if<新概念归属谓项>(&v->谓项);
                    return k && v->主体==新表达指称{新绑定指称{I::存在,主体,{}}}
                        && k->概念==新表达指称{新绑定指称{I::概念,类,{}}};
                };
                const std::vector roles{说明[0].关系,说明[1].关系};
                if (!核(指向(0,E,域) && 指向(1,部,别域),"ordered means and purpose")) return false;
                if (原场景 && !核(*原场景!=场景ID && 原关系==roles,"surface reversal preserves meaning")) return false;
                原场景=场景ID;
                原关系=roles;
            }
            if (row.种类==D::并列) {
                auto invalid=sc;
                invalid.组合->子项组.back()=invalid.组合->子项组.front();
                if (!核(!invalid.展开组合(),"duplicate position rejected")) return false;
            }
            if (row.嵌入=="篇章转折.虽然但子句") {
                const auto second=项(组->有序子项组.back());
                const auto* nested=second==网.内容项组.end()?nullptr:std::get_if<新篇章组合>(&second->内容);
                if (!核(nested && nested->种类==D::转折 && nested->有序子项组.size()==2,"nested scope")) return false;
            }
            if (row.嵌入=="存在类属.固然是无终止标记") {
                const auto wrong=parse("甲体是甲类，但是乙体是乙类。");
                if (!核(wrong.候选组.empty(),"child grammar rejects wrong pattern")) return false;
            }
            const auto out=按正式含义模板成文并回读(网,范围,写,parse);
            std::printf("CLAUSE generated=%s status=%u\n",out.正文.c_str(),static_cast<unsigned>(out.状态));
            return 核(out.状态==S::已完成 && out.正文==row.正文 && out.独立回读 && 正式含义语义等价(网,out.独立回读->含义网),"clause roundtrip");
        };
        std::size_t 通过=0;
        for (const auto& row:表) if (check(row)) ++通过;
        if (通过!=std::size(表)) return false;
        std::printf("CLAUSE PASS semantic=%zu\n",通过);
        return true;
    }
    if (单关系验收=="branch-combinations") {
        using K=新语言知识状态;
        using C=新语言知识角色类别;
        using I=新指称类别;
        using P=新语言知识参数角色;
        using S=表达模式匹配状态;
        using O=新内容算子种类;
        auto& 语言=服务.语言服务;
        const auto F=服务.存在服务.添加无当前值特征(E,ft).特征节点;
        const auto 目录=语言.枚举全部表达模式(*当前->中文语言节点,服务.词服务,true);
        if (!核(F && 整体.专属存在概念节点 && 非部分.专属存在概念节点 && 目录.状态==K::已完成,"combination catalogue")) return false;
        const auto 域=*整体.专属存在概念节点,别域=*非部分.专属存在概念节点;
        struct 对照 {std::string_view 名,正文;};
        constexpr 对照 表[]{
            {"期望选择.状态或变化","甲方希望甲体的温度达到某个状态，还是发生变化？"},
            {"期望选择.增加或减少","甲方希望甲体的温度增加，还是减少？"},
            {"类属询问.到底是还是","甲体到底是甲类还是乙类？"},
            {"量化组成.全称","每个甲类的一个直接组成部分都是乙体。"},
            {"量化组成.存在","有一个甲类的一个直接组成部分是乙体。"},
            {"量化组成.任指","任意一个甲类的一个直接组成部分都是乙体。"},
            {"假设条件.类属与需要","如果甲体是甲类，甲方就需要乙体。"},
            {"必要条件.类属与需要","只有甲体是甲类，甲方才需要乙体。"},
            {"条件组合.共享对象","如果乙体是甲体的一个直接组成部分，那么它就有甲特征。"},
            {"篇章共享主体归类.又是又是全文","甲体又是甲类又是乙类。"}
        };
        std::map<稳定编码,新语言结构概念结果> 结构;
        std::map<稳定编码,正式句式句型对应结果> 对应;
        std::vector<正式含义模式视图> 范围;
        std::size_t 总数=0,条件数=0,篇章数=0,单选数=0,量化数=0;
        for (const auto& a:目录.信息组) {
            auto [it,首次]=结构.try_emplace(a.结构概念节点);
            if (首次) it->second=语言.获取结构概念(a.结构概念节点);
            const auto& sc=it->second;
            if (sc.状态!=K::已完成 || !sc.信息 || sc.完整保护.empty()) return 核(false,"structure evidence");
            const auto& d=sc.信息->定义;
            if (!d.组合 || d.组合->一元() || 有效(d.组合->固定特征类型) || d.组合->选项展开()) {结构.erase(it);continue;}
            const auto& g=*d.组合;
            const auto 独读=语言.获取表达模式(a.节点,服务.词服务);
            if (!独读.信息 || 独读.状态!=K::已完成 || 独读.信息->定义!=a.定义 || 独读.完整保护.empty()
                || 独读.信息->结构概念节点!=a.结构概念节点) return 核(false,"pattern evidence");
            ++总数;
            if (g.量化) ++量化数;
            else if (g.篇章) ++篇章数;
            else if (g.算子==O::条件) ++条件数;
            else ++单选数;
            std::printf("BRANCH mode=%llu sc=%llu name=%s\n",a.节点.值,a.结构概念节点.值,a.定义.模式标识.c_str());
            if (std::ranges::none_of(表,[&](const auto& r){return a.定义.模式标识==r.名;})) continue;
            if (std::ranges::any_of(sc.信息->子句型组,[](auto id){return 有效(id);})) {
                auto map=读取组合句型对应(a,sc);
                if (!核(map.状态==RS::已读取 && !map.句型读据.empty(),"child references")) return false;
                for (const auto& item:map.项组) {
                    const auto q=所有者.读取先天句型组(item.关系);
                    if (!核(q.状态==RS::已读取 && std::ranges::count_if(q.句型组,[&](const auto& x){
                        return x.身份==item.句型 && x.关系==item.关系 && x.用途==U::陈述;
                    })==1,"predicate schema")) return false;
                }
                对应.emplace(a.节点,std::move(map));
            }
            范围.push_back({a,*d.含义网模板,d.含义角色组,false,true});
        }
        std::printf("BRANCH totals=%zu structures=%zu conditional=%zu choice=%zu quantified=%zu discourse=%zu selected=%zu\n",
            总数,结构.size(),条件数,单选数,量化数,篇章数,范围.size());
        if (!核(结构.size()==33 && 总数==577 && 条件数==116 && 单选数==4 && 量化数==3 && 篇章数==454
            && 范围.size()==std::size(表),"combination totals")) return false;
        const auto 读=[&](const 新语言结构含义角色& r,std::optional<std::string_view> s,
            std::span<const 新含义原文范围>)->std::optional<正式强类型角色取材>{
            if (!s && r.可选 && (r.参数角色==P::受询者 || r.参数角色==P::询求者))
                return 正式强类型角色取材{C::存在,新绑定指称{I::存在,r.参数角色==P::受询者 ? 非:人,{}}};
            if (s=="甲方" || s=="甲体" || s=="乙体")
                return 正式强类型角色取材{C::存在,新绑定指称{I::存在,s=="甲方"?人:s=="甲体"?E:部,{}}};
            if (s=="甲类" || s=="乙类")
                return 正式强类型角色取材{C::存在概念,新绑定指称{I::概念,s=="甲类"?域:别域,{}}};
            if (s=="甲特征") return 正式强类型角色取材{C::特征实例,新绑定指称{I::特征,*F,{}}};
            if (s=="温度") return 正式强类型角色取材{C::正式特征类型,新绑定指称{I::特征类型,ft,{}}};
            return {};
        };
        const auto 写=[&](const 新语言结构含义角色&,const 正式成文角色材料& arg)->std::optional<std::string>{
            const auto* v=std::get_if<新表达指称>(&arg);
            const auto* b=v ? std::get_if<新绑定指称>(v):nullptr;
            if (!b) return {};
            if (b->节点==E) return "甲体";
            if (b->节点==部) return "乙体";
            if (b->节点==ft) return "温度";
            if (b->节点==人) return "甲方";
            if (b->节点==*F) return "甲特征";
            if (b->节点==域) return "甲类";
            if (b->节点==别域) return "乙类";
            return {};
        };
        const auto parse=[&](std::string_view t){return 解释正式含义网文本(t,范围,读,{},&关系);};
        const auto check=[&](std::size_t i) {
            const auto& row=表[i];
            const auto r=parse(row.正文);
            std::printf("BRANCH text=%s status=%u candidates=%zu\n",row.正文.data(),static_cast<unsigned>(r.状态),r.候选组.size());
            if (!核(r.状态==S::已完成 && r.候选组.size()==1,"combination parse")) return false;
            const auto& x=r.候选组.front();
            const auto& 网=x.含义网;
            const auto v=std::ranges::find_if(范围,[&](const auto& a){return a.模式.节点==x.模式;});
            if (!核(v!=范围.end() && v->模式.定义.模式标识==row.名,"independent pattern")) return false;
            const auto& 项=网.内容项组;
            const auto& root=项.front().内容;
            if (对应.contains(x.模式)) {
                auto m=核对正式入站句型组合(网,对应.at(x.模式),{});
                if (!核(!x.关系读据.empty() && m.状态==RS::已读取,"formal binding")) return false;
                if (i==8) {
                    auto bad=网;
                    auto& p=std::get<新关系含义单元>(bad.内容项组[2].内容).参数组.front().取值;
                    if (!核(m.项组.size()==2 && std::get<新绑定指称>(p).节点==部,"shared role")) return false;
                    std::get<新绑定指称>(p).节点=非;
                    if (!核(核对正式入站句型组合(bad,对应.at(x.模式),{}).状态==RS::定义冲突,"shared conflict")) return false;
                }
            }
            if (i<3) {
                const auto& a=std::get<新内容算子>(root);
                if (!核(a.确认范围==新确认范围::单项选择 && a.内容引用组.size()==2
                    && std::get<新绑定指称>(a.角色组[0].指称).节点==人 && std::get<新绑定指称>(a.角色组[1].指称).节点==非,"choice")) return false;
                if (i<2) {
                    const auto& e=*std::get<新事件含义单元>(项[4].内容).状态变化;
                    if (!核(e.特征类型==ft && std::get<新绑定指称>(e.对象).节点==E
                        && (i==0 ? !e.后值或方向 && std::holds_alternative<新明确未知>(std::get<新关系含义单元>(项[2].内容).参数组[2].取值)
                        : std::get<新表达方向>(*e.后值或方向)==新表达方向::减少
                            && std::get<新表达方向>(*std::get<新事件含义单元>(项[2].内容).状态变化->后值或方向)==新表达方向::增加),"state versus change")) return false;
                }
            } else if (i<6) {
                const auto& a=std::get<新内容算子>(root);
                const auto& q=std::get<新限域变量>(std::get<新关系含义单元>(项[1].内容).参数组[0].取值);
                if (!核(a.量化方式==static_cast<新量化方式>(i-2) && q.限域概念==域
                    && q.绑定算子==项[0].编号 && q==std::get<新限域变量>(a.角色组[0].指称),"quantified domain")) return false;
                auto bad=网;
                std::get<新限域变量>(std::get<新关系含义单元>(bad.内容项组[1].内容).参数组[0].取值).限域概念=别域;
                if (!核(核对正式入站句型组合(bad,对应.at(x.模式),{}).状态!=RS::已读取,"wrong domain")) return false;
            } else if (i<8) {
                const auto& a=std::get<新内容算子>(root);
                if (!核(a.种类==O::条件 && a.内容引用组==std::vector<std::int64_t>{1,2}
                    && std::holds_alternative<新静态含义单元>(项[i==6?1:2].内容)
                    && std::get<新内容算子>(项[i==6?2:1].内容).态度种类==新态度种类::需要,"conditional direction")) return false;
            }
            const auto out=按正式含义模板成文并回读(网,范围,写,parse);
            std::printf("BRANCH generated=%s status=%u\n",out.正文.c_str(),static_cast<unsigned>(out.状态));
            return 核(out.状态==S::已完成 && out.正文==row.正文 && out.独立回读 && 正式含义语义等价(网,out.独立回读->含义网),"branch roundtrip");
        };
        std::size_t 通过=0;
        for (std::size_t i=0;i<std::size(表);++i) if (check(i)) ++通过;
        if (通过!=std::size(表)) return false;
        std::printf("BRANCH PASS semantic=%zu\n",通过);
        return true;
    }
    if (单关系验收=="scoped-relations") {
        using K=新语言知识状态;
        using C=新语言知识角色类别;
        using I=新指称类别;
        using P=新语言知识参数角色;
        using S=表达模式匹配状态;
        auto& 语言=服务.语言服务;
        const auto F=服务.存在服务.添加无当前值特征(E,ft).特征节点;
        const auto 目录=语言.枚举全部表达模式(*当前->中文语言节点,服务.词服务,true);
        if (!核(F && 目录.状态==K::已完成,"scope catalogue")) return false;
        // 来自迁移前的独立预期。方法类按受询双方、关系定义、待求外参和正式类型核验。
        struct 对照 {std::string_view 模式,正文,层; int 待求; bool 声明; std::string_view 底册={},限制={}; unsigned 概念槽=0; bool 请求=false; std::string_view 角色值={};};
        constexpr 对照 表[]={
            {"需求陈述.目标准确值","甲方需要甲体的温度达到37摄氏度。","需要",-1,false},
            {"需求陈述.仅特征","甲方需要调整甲体的温度。","需要",-1,false},
            {"特征取值询问.准确值是非","甲体的温度是37摄氏度吗？","询问",-1,false},
            {"期望询问.特征准确值","您希望甲体的温度是几度？","询问/期望",2,false},
            {"期望询问.特征准确值疑问词","您希望甲体的温度是多少？","询问/期望",2,false},
            {"特征持有.实例否定","甲体没有甲特征。","否定",-1,false},
            {"特征取值询问.准确值填项","甲体的温度是几度？","询问",2,false},
            {"特征取值询问.准确值填项疑问词","甲体的温度是多少？","询问",2,false},
            {"期望答语.特征状态省略","达到某个状态。","期望",-1,false},
            {"期望答语.特征状态省略无句号","达到某个状态","期望",-1,false},
            {"期望答语.特征状态完整","甲方希望甲体的温度达到某个状态。","期望",-1,false},
            {"认知陈述.知道内嵌取值","甲方知道甲体的温度是多少。","知道",2,false},
            {"认知陈述.不知道内嵌取值","甲方不知道甲体的温度是多少。","否定/知道",2,false},
            {"直接组成.部分不是整体的一个直接组成部分全文","乙体不是甲体的一个直接组成部分。","否定",-1,false},
            {"直接组成.部分不是整体的一个直接组成部分子句","乙体不是甲体的一个直接组成部分","否定",-1,false},
            {"需求陈述.需调整仅特征","甲方需调整甲体的温度。","需要",-1,false},
            {"需求陈述.需使目标准确值","甲方需使甲体的温度达到37摄氏度。","需要",-1,false},
            {"特征取值询问.到底是多少","甲体的温度到底是多少？","询问",2,false},
            {"特征取值询问.究竟是多少","甲体的温度究竟是多少？","询问",2,false},
            {"期望询问.特征准确值为多少","您希望甲体的温度为多少？","询问/期望",2,false},
            {"特征取值询问.是什么数值","甲体的温度是什么数值？","询问",2,false},
            {"特征取值询问.是何数值","甲体的温度是何数值？","询问",2,false},
            {"方法.参数规格.陈述","方法甲的第二个参数要求丙。","",-1,true,"B069-1","",0,false,"甲|二|丙"},
            {"方法.参数规格.填问","方法甲的第二个参数要求什么？","询问",2,true,"B069-1","参数规格",304,false,"甲|二|?"},
            {"方法.参数规格.真值问","方法甲的第二个参数是否要求丙？","询问",-1,true,"B069-1","参数规格",304,false,"甲|二|丙"},
            {"方法.参数规格.核实请求","请核实方法甲的第二个参数是否要求丙。","询问",-1,true,"B069-1","参数规格",304,true,"甲|二|丙"},
            {"方法.参数规格.填项请求","请说明方法甲的第二个参数要求什么。","询问",2,true,"B069-1","参数规格",304,true,"甲|二|?"},
            {"方法.条件结果配对.陈述","方法甲有条件结果对乙。","",-1,true,"B070-1","",0,false,"甲|乙"},
            {"方法.条件结果配对.填问","方法甲包含哪些条件结果对？","询问",1,true,"B070-1","I",405,false,"甲|?"},
            {"方法.条件结果配对.真值问","方法甲是否有条件结果对乙？","询问",-1,true,"B070-1","I",405,false,"甲|乙"},
            {"方法.条件结果配对.核实请求","请核实方法甲是否有条件结果对乙。","询问",-1,true,"B070-1","I",405,true,"甲|乙"},
            {"方法.条件结果配对.填项请求","请说明方法甲包含哪些条件结果对。","询问",1,true,"B070-1","I",405,true,"甲|?"},
            {"方法.适用条件.陈述","条件结果对乙要求丙。","",-1,true,"B070-2","",0,false,"乙|丙"},
            {"方法.适用条件.填问","条件结果对乙要求什么？","询问",1,true,"B070-2","条件项",512,false,"乙|?"},
            {"方法.适用条件.真值问","条件结果对乙是否要求丙？","询问",-1,true,"B070-2","条件项",512,false,"乙|丙"},
            {"方法.适用条件.核实请求","请核实条件结果对乙是否要求丙。","询问",-1,true,"B070-2","条件项",512,true,"乙|丙"},
            {"方法.适用条件.填项请求","请说明条件结果对乙要求什么。","询问",1,true,"B070-2","条件项",512,true,"乙|?"},
            {"方法.预期结果.陈述","条件结果对乙的预期结果是丁。","",-1,true,"B070-3","",0,false,"乙|丁"},
            {"方法.预期结果.填问","条件结果对乙的预期结果是什么？","询问",1,true,"B070-3","结果项",513,false,"乙|?"},
            {"方法.预期结果.真值问","条件结果对乙的预期结果是否为丁？","询问",-1,true,"B070-3","结果项",513,false,"乙|丁"},
            {"方法.预期结果.核实请求","请核实条件结果对乙的预期结果是否为丁。","询问",-1,true,"B070-3","结果项",513,true,"乙|丁"},
            {"方法.预期结果.填项请求","请说明条件结果对乙的预期结果是什么。","询问",1,true,"B070-3","结果项",513,true,"乙|?"},
            {"方法.组合入口.陈述","方法甲从步骤丙开始。","",-1,true,"B071-1","",0,false,"甲|丙"},
            {"方法.组合入口.填问","方法甲从哪一步开始？","询问",1,true,"B071-1","步骤",405,false,"甲|?"},
            {"方法.组合入口.真值问","方法甲是否从步骤丙开始？","询问",-1,true,"B071-1","步骤",405,false,"甲|丙"},
            {"方法.组合入口.核实请求","请核实方法甲是否从步骤丙开始。","询问",-1,true,"B071-1","步骤",405,true,"甲|丙"},
            {"方法.组合入口.填项请求","请说明方法甲从哪一步开始。","询问",1,true,"B071-1","步骤",405,true,"甲|?"},
            {"方法.步骤次序.陈述","方法甲的第二步是丙。","",-1,true,"B071-2","",0,false,"甲|丙|二"},
            {"方法.步骤次序.填问","方法甲的第二步是什么？","询问",1,true,"B071-2","步骤",405,false,"甲|?|二"},
            {"方法.步骤次序.真值问","方法甲的第二步是否为丙？","询问",-1,true,"B071-2","步骤",405,false,"甲|丙|二"},
            {"方法.步骤次序.核实请求","请核实方法甲的第二步是否为丙。","询问",-1,true,"B071-2","步骤",405,true,"甲|丙|二"},
            {"方法.步骤次序.填项请求","请说明方法甲的第二步是什么。","询问",1,true,"B071-2","步骤",405,true,"甲|?|二"},
            {"方法.调用方法.陈述","步骤丙调用方法乙。","",-1,true,"B071-3","",0,false,"丙|乙"},
            {"方法.调用方法.填问","步骤丙调用哪个方法？","询问",1,true,"B071-3","M",3,false,"丙|?"},
            {"方法.调用方法.真值问","步骤丙是否调用方法乙？","询问",-1,true,"B071-3","M",3,false,"丙|乙"},
            {"方法.调用方法.核实请求","请核实步骤丙是否调用方法乙。","询问",-1,true,"B071-3","M",3,true,"丙|乙"},
            {"方法.调用方法.填项请求","请说明步骤丙调用哪个方法。","询问",1,true,"B071-3","M",3,true,"丙|?"},
            {"方法.结果转移.陈述","步骤丙得到结果丁后转到步骤戊。","",-1,true,"B072-1","",0,false,"丙|丁|戊"},
            {"方法.结果转移.填问","步骤丙得到结果丁后转到哪一步？","询问",2,true,"B072-1","步骤",405,false,"丙|丁|?"},
            {"方法.结果转移.真值问","步骤丙得到结果丁后是否转到步骤戊？","询问",-1,true,"B072-1","步骤",405,false,"丙|丁|戊"},
            {"方法.结果转移.核实请求","请核实步骤丙得到结果丁后是否转到步骤戊。","询问",-1,true,"B072-1","步骤",405,true,"丙|丁|戊"},
            {"方法.结果转移.填项请求","请说明步骤丙得到结果丁后转到哪一步。","询问",2,true,"B072-1","步骤",405,true,"丙|丁|?"},
            {"方法.方法头.陈述","方法甲的方法头是乙。","",-1,true,"B068-1","",0,false,"甲|乙"},
            {"方法.方法头.真值问","方法甲的方法头是否为乙？","询问",-1,true,"B068-1","",0,false,"甲|乙"},
            {"方法.方法头.核实请求","请核实方法甲的方法头是否为乙。","询问",-1,true,"B068-1","",0,true,"甲|乙"},
            {"方法.本能登记.陈述","本能方法甲的登记名是乙。","",-1,true,"B068-2","",0,false,"甲|乙"},
            {"方法.本能登记.真值问","本能方法甲的登记名是否为乙？","询问",-1,true,"B068-2","",0,false,"甲|乙"},
            {"方法.本能登记.核实请求","请核实本能方法甲的登记名是否为乙。","询问",-1,true,"B068-2","",0,true,"甲|乙"},
            {"方法.执行参数绑定.陈述","执行甲的第二个实参是丙。","",-1,true,"B069-2","",0,false,"甲|二|丙"},
            {"方法.执行参数绑定.真值问","执行甲的第二个实参是否为丙？","询问",-1,true,"B069-2","",0,false,"甲|二|丙"},
            {"方法.执行参数绑定.核实请求","请核实执行甲的第二个实参是否为丙。","询问",-1,true,"B069-2","",0,true,"甲|二|丙"},
            {"方法.副本来源.陈述","方法副本甲来自方法乙。","",-1,true,"B073-1","",0,false,"甲|乙"},
            {"方法.副本来源.真值问","方法副本甲是否来自方法乙？","询问",-1,true,"B073-1","",0,false,"甲|乙"},
            {"方法.副本来源.核实请求","请核实方法副本甲是否来自方法乙。","询问",-1,true,"B073-1","",0,true,"甲|乙"},
            {"方法.副本实例根.陈述","方法副本甲属于实例根乙。","",-1,true,"B073-2","",0,false,"甲|乙"},
            {"方法.副本实例根.真值问","方法副本甲是否属于实例根乙？","询问",-1,true,"B073-2","",0,false,"甲|乙"},
            {"方法.副本实例根.核实请求","请核实方法副本甲是否属于实例根乙。","询问",-1,true,"B073-2","",0,true,"甲|乙"},
            {"方法.定义父代.陈述","方法定义甲的父代是乙。","",-1,true,"B073-3","",0,false,"甲|乙"},
            {"方法.定义父代.真值问","方法定义甲的父代是否为乙？","询问",-1,true,"B073-3","",0,false,"甲|乙"},
            {"方法.定义父代.核实请求","请核实方法定义甲的父代是否为乙。","询问",-1,true,"B073-3","",0,true,"甲|乙"},
            {"方法.虚拟存在.陈述","方法甲对应虚拟存在乙。","",-1,true,"B074-1","",0,false,"甲|乙"},
            {"方法.虚拟存在.真值问","方法甲是否对应虚拟存在乙？","询问",-1,true,"B074-1","",0,false,"甲|乙"},
            {"方法.虚拟存在.核实请求","请核实方法甲是否对应虚拟存在乙。","询问",-1,true,"B074-1","",0,true,"甲|乙"},
            {"方法.启用状态.陈述","方法甲的启用状态是已启用。","",-1,true,"B074-2","",0,false,"甲|已启用"},
            {"方法.启用状态.真值问","方法甲的启用状态是否为已启用？","询问",-1,true,"B074-2","",0,false,"甲|已启用"},
            {"方法.启用状态.核实请求","请核实方法甲的启用状态是否为已启用。","询问",-1,true,"B074-2","",0,true,"甲|已启用"},
            {"方法.状态特征.陈述","方法甲的状态特征丙属于类型乙。","",-1,true,"B074-3","",0,false,"甲|乙|丙"},
            {"方法.状态特征.真值问","方法甲的状态特征丙是否属于类型乙？","询问",-1,true,"B074-3","",0,false,"甲|乙|丙"},
            {"方法.状态特征.核实请求","请核实方法甲的状态特征丙是否属于类型乙。","询问",-1,true,"B074-3","",0,true,"甲|乙|丙"},
            {"方法.学习来源.陈述","学习记录甲源自方法乙。","",-1,true,"B075-1","",0,false,"甲|乙"},
            {"方法.学习来源.真值问","学习记录甲是否源自方法乙？","询问",-1,true,"B075-1","",0,false,"甲|乙"},
            {"方法.学习来源.核实请求","请核实学习记录甲是否源自方法乙。","询问",-1,true,"B075-1","",0,true,"甲|乙"},
            {"方法.学习配对.陈述","学习记录甲作用于条件结果对乙。","",-1,true,"B075-2","",0,false,"甲|乙"},
            {"方法.学习配对.真值问","学习记录甲是否作用于条件结果对乙？","询问",-1,true,"B075-2","",0,false,"甲|乙"},
            {"方法.学习配对.核实请求","请核实学习记录甲是否作用于条件结果对乙。","询问",-1,true,"B075-2","",0,true,"甲|乙"},
            {"方法.分支条件.陈述","方法甲的分支乙需要条件丙。","",-1,true,"B076-1","",0,false,"甲|乙|丙"},
            {"方法.分支条件.真值问","方法甲的分支乙是否需要条件丙？","询问",-1,true,"B076-1","",0,false,"甲|乙|丙"},
            {"方法.分支条件.核实请求","请核实方法甲的分支乙是否需要条件丙。","询问",-1,true,"B076-1","",0,true,"甲|乙|丙"},
            {"方法.模拟材料来源.陈述","模拟调用甲从乙取得材料丙。","",-1,true,"B077-1","",0,false,"甲|乙|丙"},
            {"方法.模拟材料来源.真值问","模拟调用甲是否从乙取得材料丙？","询问",-1,true,"B077-1","",0,false,"甲|乙|丙"},
            {"方法.模拟材料来源.核实请求","请核实模拟调用甲是否从乙取得材料丙。","询问",-1,true,"B077-1","",0,true,"甲|乙|丙"},
            {"方法.模拟局部变化.陈述","模拟调用甲产生局部变化乙。","",-1,true,"B077-2","",0,false,"甲|乙"},
            {"方法.模拟局部变化.真值问","模拟调用甲是否产生局部变化乙？","询问",-1,true,"B077-2","",0,false,"甲|乙"},
            {"方法.模拟局部变化.核实请求","请核实模拟调用甲是否产生局部变化乙。","询问",-1,true,"B077-2","",0,true,"甲|乙"},
            {"方法.方法头范围.陈述","方法甲作用于乙的丙并以丁为结果范围。","",-1,true,"B207-1","",0,false,"甲|乙|丙|丁"},
            {"方法.方法头范围.真值问","方法甲是否作用于乙的丙并以丁为结果范围？","询问",-1,true,"B207-1","",0,false,"甲|乙|丙|丁"},
            {"方法.方法头范围.核实请求","请核实方法甲是否作用于乙的丙并以丁为结果范围。","询问",-1,true,"B207-1","",0,true,"甲|乙|丙|丁"},
            {"方法.声明结果证据.陈述","方法甲的结果项乙使用取证方案丙。","",-1,true,"B207-2","",0,false,"甲|乙|丙"},
            {"方法.声明结果证据.真值问","方法甲的结果项乙是否使用取证方案丙？","询问",-1,true,"B207-2","",0,false,"甲|乙|丙"},
            {"方法.声明结果证据.核实请求","请核实方法甲的结果项乙是否使用取证方案丙。","询问",-1,true,"B207-2","",0,true,"甲|乙|丙"},
            {"方法.参数内容关系.陈述","方法甲按规则丁比较参数乙和参数丙。","",-1,true,"B207-3","",0,false,"甲|乙|丙|丁"},
            {"方法.参数内容关系.真值问","方法甲是否按规则丁比较参数乙和参数丙？","询问",-1,true,"B207-3","",0,false,"甲|乙|丙|丁"},
            {"方法.参数内容关系.核实请求","请核实方法甲是否按规则丁比较参数乙和参数丙。","询问",-1,true,"B207-3","",0,true,"甲|乙|丙|丁"},
            {"方法.模拟输入.陈述","方法甲的模拟输入方案乙使用第三个消息位置。","",-1,true,"B207-4","",0,false,"甲|乙|三"},
            {"方法.模拟输入.真值问","方法甲的模拟输入方案乙是否使用第三个消息位置？","询问",-1,true,"B207-4","",0,false,"甲|乙|三"},
            {"方法.模拟输入.核实请求","请核实方法甲的模拟输入方案乙是否使用第三个消息位置。","询问",-1,true,"B207-4","",0,true,"甲|乙|三"},
            {"方法.直接调用.陈述","调用记录甲指向方法乙和来源丙。","",-1,true,"B207-5","",0,false,"甲|乙|丙"},
            {"方法.直接调用.真值问","调用记录甲是否指向方法乙和来源丙？","询问",-1,true,"B207-5","",0,false,"甲|乙|丙"},
            {"方法.直接调用.核实请求","请核实调用记录甲是否指向方法乙和来源丙。","询问",-1,true,"B207-5","",0,true,"甲|乙|丙"},
            {"方法.缺失事项.陈述","缺失方法事项甲对应需求乙和任务丙。","",-1,true,"B207-6","",0,false,"甲|乙|丙"},
            {"方法.缺失事项.真值问","缺失方法事项甲是否对应需求乙和任务丙？","询问",-1,true,"B207-6","",0,false,"甲|乙|丙"},
            {"方法.缺失事项.核实请求","请核实缺失方法事项甲是否对应需求乙和任务丙。","询问",-1,true,"B207-6","",0,true,"甲|乙|丙"},
            {"方法.动作参数.陈述","动作定义甲的第二个参数采用规格丙。","",-1,true,"B207-7","",0,false,"甲|二|丙"},
            {"方法.动作参数.真值问","动作定义甲的第二个参数是否采用规格丙？","询问",-1,true,"B207-7","",0,false,"甲|二|丙"},
            {"方法.动作参数.核实请求","请核实动作定义甲的第二个参数是否采用规格丙。","询问",-1,true,"B207-7","",0,true,"甲|二|丙"},
            {"方法.实例根候选.陈述","方法实例根甲包含候选入口乙。","",-1,true,"B207-8","",0,false,"甲|乙"},
            {"方法.实例根候选.真值问","方法实例根甲是否包含候选入口乙？","询问",-1,true,"B207-8","",0,false,"甲|乙"},
            {"方法.实例根候选.核实请求","请核实方法实例根甲是否包含候选入口乙。","询问",-1,true,"B207-8","",0,true,"甲|乙"}
        };
        std::map<稳定编码,新语言结构概念结果> 结构;
        std::map<稳定编码,新语言表达模式信息> 模式;
        std::map<稳定编码,正式句式句型对应结果> 对应;
        std::vector<正式含义模式视图> 通用,约束问;
        const auto 读层=[](const 新语言含义网& 网) {
            using A=新态度种类;
            std::string 路;
            auto n=网.顶层项组.at(0).内容引用;
            for (std::size_t i=0;i<网.内容项组.size();++i) {
                const auto c=std::ranges::find(网.内容项组,n,&新含义内容项::编号);
                if (c==网.内容项组.end()) break;
                if (std::holds_alternative<新关系含义单元>(c->内容) && i+1==网.内容项组.size()) return 路;
                const auto* a=std::get_if<新内容算子>(&c->内容);
                if (!a || a->内容引用组.size()!=1) break;
                if (i) 路+="/";
                路+=a->种类==新内容算子种类::否定 ? "否定":a->态度种类==A::询问 ? "询问":
                    a->态度种类==A::知道 ? "知道":a->态度种类==A::需要 ? "需要":a->态度种类==A::期望 ? "期望":"?";
                n=a->内容引用组[0];
            }
            return std::string{};
        };
        const auto 先天=服务.存在概念服务.读取先天需求任务方法概念();
        if (!核(先天.信息.has_value(),"scope information types")) return false;
        std::map<const 新语言结构含义角色*,稳定编码> 待求宿主;
        for (const auto& 例:表) {
            const auto it=std::ranges::find_if(目录.信息组,[&](const auto& m){return m.定义.模式标识==例.模式;});
            if (!核(it!=目录.信息组.end(),"scope mode present")) return false;
            const auto m=语言.获取表达模式(it->节点,服务.词服务);
            if (!核(m.状态==K::已完成 && m.信息 && !m.完整保护.empty(),"scope mode read")) return false;
            const auto& a=模式.emplace(it->节点,*m.信息).first->second;
            auto [sc,首次]=结构.try_emplace(a.结构概念节点);
            if (首次) sc->second=语言.获取结构概念(a.结构概念节点);
            const auto& map=对应.emplace(a.节点,读取单关系句型对应(a,sc->second)).first->second;
            if (!核(map.状态==RS::已读取 && map.项组.size()==1 && !map.句型读据.empty(),"scope mapping")) return false;
            const auto& row=map.项组.front();
            const auto& d=sc->second.信息->定义;
            const auto& 网=*d.含义网模板;
            const auto q=所有者.读取先天句型组(row.关系);
            const auto 用途=例.请求 ? U::祈使 : 例.层.starts_with("询问")?U::疑问:U::陈述;
            const auto 待求=例.待求<0 ? std::vector<std::int64_t>{}:std::vector<std::int64_t>{例.待求};
            if (!核(q.状态==RS::已读取 && std::ranges::count_if(q.句型组,[&](const auto& s){
                return s.身份==row.句型 && s.用途==(!待求.empty() && 用途==U::陈述 ? U::疑问 : 用途) && s.待求角色位==待求;
            })==1 && row.用途==用途 && 读层(网)==例.层 && row.有序路径.size()==网.内容项组.size(),"scope identity")) return false;
            const 正式含义模式视图 v{a,网,d.含义角色组,false,true};
            const auto 匹配=匹配正式含义模式(例.正文,v,true,{});
            std::printf("SCOPE mode=%llu structure=%llu R=%llu schema=%llu depth=%zu query=%d name=%s\n",
                a.节点.值,a.结构概念节点.值,row.关系.值,row.句型.值,row.有序路径.size()-1,例.待求,例.模式.data());
            if (!核(匹配.状态==S::已完成 && !匹配.候选组.empty(),"scope surface")) return false;
            if (例.声明) {
                const auto 键=std::string("HY-Ego/7280/统一关系/底册定义/")+std::string(例.底册);
                const auto ref=读取基础结构自键(全局基础数据集,std::array<std::string_view,1>{键});
                if (!核(ref.节点组==std::vector{row.关系} && q.状态==RS::已读取,"method relation")) return false;
                if (例.待求>=0) {
                    const auto schema=std::ranges::find(q.句型组,row.句型,&先天关系句型项::身份);
                    if (!核(schema->对外角色组.at(例.待求).声明类型==例.限制,"method domain")) return false;
                    for (const auto& r:d.含义角色组) if (r.种类==新语言知识角色种类::查询变量)
                        待求宿主.emplace(&r,a.节点);
                }
                通用.push_back(v);
                continue;
            }
            const bool 词槽=std::ranges::any_of(a.定义.组成项组,[](const auto& t){return t.种类==新语言表达组成种类::词条约束槽位;});
            (词槽 ? 约束问:通用).push_back(v);
        }
        if (!核(结构.size()==116 && 模式.size()==std::size(表) && 通用.size()+约束问.size()==std::size(表),"scope totals")) return false;
        // 只为夹具提供隔离词义和会话身份，不给独读回调传入已选模式、原网或预期作用域。
        const auto 读=[&](const 新语言结构含义角色& r,std::optional<std::string_view> s,
            std::span<const 新含义原文范围>)->std::optional<正式强类型角色取材>{
            if (!s && !r.可选) return {};
            if (s && !s->empty() && r.允许类别组==std::vector{C::正式信息节点}) {
                if (r.种类==新语言知识角色种类::领域对象引用)
                    return 正式强类型角色取材{C::正式信息节点,新名称描述指称{std::string(*s),{}}};
                const auto id=待求宿主.at(&r);
                std::vector<基础联合节点快照> 保护;
                const auto [状态,类型]=语言取材内部::读取声明待求类型(对应.at(id).项组.at(0),r.局部编号,服务.存在概念服务,保护);
                if (状态!=RS::已读取 || 保护.empty()) return {};
                const auto& 网=*结构.at(模式.at(id).结构概念节点).信息->定义.含义网模板;
                return 正式强类型角色取材{C::正式信息节点,新疑问代词实例{0,类型,网.顶层项组.front().内容引用,{}}};
            }
            if (!s && r.参数角色==P::受询者) return 正式强类型角色取材{C::存在,新绑定指称{I::存在,非,{}}};
            if ((!s && (r.参数角色==P::询求者 || r.参数角色==P::主体)) || s=="甲方")
                return 正式强类型角色取材{C::存在,新绑定指称{I::存在,人,{}}};
            if ((!s && r.参数角色==P::目标存在) || s=="甲体" || s=="乙体")
                return 正式强类型角色取材{C::存在,新绑定指称{I::存在,s=="乙体"?部:E,{}}};
            if (s=="甲特征") return 正式强类型角色取材{C::特征实例,新绑定指称{I::特征,*F,{}}};
            if ((!s && r.参数角色==P::特征类型) || s=="温度")
                return 正式强类型角色取材{r.允许类别组.at(0),新绑定指称{I::特征类型,ft,{}}};
            if (s=="37摄氏度") return 正式强类型角色取材{C::I64标量,新类型化表达值{ft,单位,std::int64_t{37}}};
            if (s=="几度") return 正式强类型角色取材{C::查询特征值,新疑问代词实例{0,ft,0,{}},{},单位};
            return {};
        };
        const auto 写=[&](const 新语言结构含义角色&,const 正式成文角色材料& arg)->std::optional<std::string>{
            const auto* v=std::get_if<新表达指称>(&arg);
            if (!v) return {};
            if (const auto* n=std::get_if<新名称描述指称>(v)) return n->名称;
            if (const auto* b=std::get_if<新绑定指称>(v)) {
                if (b->节点==E) return "甲体";
                if (b->节点==部) return "乙体";
                if (b->节点==ft) return "温度";
                if (b->节点==人) return "甲方";
                if (b->节点==*F) return "甲特征";
            }
            if (const auto* x=std::get_if<新类型化表达值>(v);x && *x==新类型化表达值{ft,单位,std::int64_t{37}}) return "37摄氏度";
            if (std::holds_alternative<新疑问代词实例>(*v)) return "几度";
            return {};
        };
        const auto parse=[&](std::string_view 正文) {
            auto r=解释正式含义网文本(正文,通用,读,{},&关系);
            if (r.状态!=S::已完成) return r;
            for (const auto& v:约束问) {
                auto q=解释正式特征取值填项(正文,v,读,服务.特征服务,关系,{});
                if (q.状态!=S::已完成) return q;
                for (auto& x:q.候选组) r.候选组.push_back(std::move(x));
            }
            return r;
        };
        const auto 验一项=[&](const 对照& 例) {
            const auto 结果=parse(例.正文);
            std::printf("SCOPE text=%s status=%u candidates=%zu\n",例.正文.data(),static_cast<unsigned>(结果.状态),结果.候选组.size());
            if (!核(结果.状态==S::已完成 && 结果.候选组.size()==1,"scope parse")) return false;
            const auto& x=结果.候选组.front();
            const auto& 网=x.含义网;
            const auto map=核对正式入站句型组合(网,对应.at(x.模式),{});
            std::printf("SCOPE binding mode=%llu status=%u layers=%s evidence=%zu\n",x.模式.值,
                static_cast<unsigned>(map.状态),读层(网).c_str(),x.关系读据.size());
            if (!核(模式.at(x.模式).定义.模式标识==例.模式 && map.状态==RS::已读取
                && 读层(网)==例.层 && !x.关系读据.empty(),"scope semantics")) return false;
            const auto& row=map.项组.front();
            const auto& p=std::get<新关系含义单元>(网.内容项组.back().内容).参数组;
            if (例.待求>=0) {
                const auto& v=p.at(例.待求);
                const auto* q=std::get_if<新疑问代词实例>(&v.取值);
                auto 预期=ft;
                if (例.声明) {
                    预期=例.概念槽==3 ? 先天.信息->方法 : 稳定编码{};
                    for (const auto& [slot,id]:先天.信息->子类与支持定义) if (slot==例.概念槽) 预期=id;
                }
                if (!核(q && 有效(预期) && q->待求类型概念==预期 && (例.声明 ? !有效(v.待求单位) : v.待求单位==单位)
                    && q->询问内容==(row.用途==U::陈述 ? row.内容编号:网.顶层项组.front().内容引用),"query scope")) return false;
            }
            if (例.声明) {
                std::string 串;
                for (const auto& 参数:p) {
                    if (!串.empty()) 串+="|";
                    if (const auto* 名称=std::get_if<新名称描述指称>(&参数.取值)) 串+=名称->名称;
                    else 串+="?";
                }
                if (!核((例.角色值.empty() || 例.角色值==串)
                    && 网.顶层项组.front().表达用途==(例.请求 ? U::祈使 : 例.层.empty() ? U::陈述 : U::疑问)
                    && 是只读关系描述请求(网,false)==例.请求
                    && std::ranges::all_of(p,[&](const auto& v) {
                        return v.逻辑位置==例.待求 || std::holds_alternative<新名称描述指称>(v.取值);
                    }),"description only")) return false;
                if (例.请求) {
                    auto 坏=网;
                    std::get<新内容算子>(坏.内容项组.front().内容).角色组.pop_back();
                    if (!核(!是只读关系描述请求(坏,false),"missing recipient")) return false;
                }
            }
            if (row.用途==U::疑问 || row.用途==U::祈使) {
                const auto& a=std::get<新内容算子>(网.内容项组.front().内容);
                if (!核(a.确认范围==(例.待求<0?新确认范围::真值:新确认范围::填项内容)
                    && std::get<新绑定指称>(a.角色组.at(0).指称).节点==人
                    && std::get<新绑定指称>(a.角色组.at(1).指称).节点==非,"actual participants")) return false;
                if (例.层=="询问/期望" && !核(std::get<新绑定指称>(std::get<新内容算子>(
                    网.内容项组.at(1).内容).角色组.at(0).指称).节点==非,"shared holder")) return false;
            }
            const auto& d=结构.at(模式.at(x.模式).结构概念节点).信息->定义;
            const std::array<正式含义模式视图,1> view{{{模式.at(x.模式),*d.含义网模板,d.含义角色组,false,true}}};
            const auto out=按正式含义模板成文并回读(网,view,写,parse);
            std::printf("SCOPE generated=%s status=%u read=%d\n",out.正文.c_str(),static_cast<unsigned>(out.状态),int(bool(out.独立回读)));
            if (!核(out.状态==S::已完成 && out.正文==例.正文 && out.独立回读 && 正式含义语义等价(网,out.独立回读->含义网),
                "scope roundtrip")) return false;
            return true;
        };
        std::size_t 通过=0;
        for (const auto& 例:表) if (验一项(例)) ++通过;
        if (!核(通过==std::size(表),"scope all semantic checks")) return false;
        std::printf("SCOPE PASS structures=116 modes=128 semantic=128 schema-only=0\n");
        return true;
    }
    if (单关系验收=="direct-statements") {
        using K=新语言知识状态;
        using C=新语言知识角色类别;
        using I=新指称类别;
        auto& 语言=服务.语言服务;
        const auto F=服务.存在服务.添加无当前值特征(E,ft).特征节点;
        const auto 目录=语言.枚举全部表达模式(*当前->中文语言节点,服务.词服务,true);
        if (!核(F && 目录.状态==K::已完成,"direct catalogue")) return false;
        // 仅隔离词面指向本次夹具身份。方法陈述保持名称描述，不建立方法或执行动作。
        struct 对照 { std::string_view 模式,正文,参数; };
        constexpr 对照 表[]={
            {"特征持有.实例陈述","甲体有甲特征。","EF"},
            {"特征取值.准确值陈述","甲体的温度是37摄氏度。","ECV"},
            {"特征取值.准确值陈述子句","甲体的温度是37摄氏度","ECV"},
            {"直接组成.整体的一个直接组成部分是全文","甲体的一个直接组成部分是乙体。","WP"},
            {"直接组成.整体的一个直接组成部分是子句","甲体的一个直接组成部分是乙体","WP"},
            {"直接组成.部分是整体的一个直接组成部分全文","乙体是甲体的一个直接组成部分。","WP"},
            {"直接组成.部分是整体的一个直接组成部分子句","乙体是甲体的一个直接组成部分","WP"},
            {"直接组成.整体的直接组成部分包括全文","甲体的直接组成部分包括乙体。","WP"},
            {"直接组成.整体的直接组成部分包括子句","甲体的直接组成部分包括乙体","WP"},
            {"方法.参数规格.陈述","方法甲的第二个参数要求丙。","MNS"},
            {"方法.条件结果配对.陈述","方法甲有条件结果对乙。","MI"},
            {"方法.适用条件.陈述","条件结果对甲要求乙。","IC"},
            {"方法.预期结果.陈述","条件结果对甲的预期结果是乙。","IR"},
            {"方法.组合入口.陈述","方法甲从步骤乙开始。","MS"},
            {"方法.步骤次序.陈述","方法甲的第三步是乙。","MSN"},
            {"方法.调用方法.陈述","步骤甲调用方法乙。","SM"},
            {"方法.结果转移.陈述","步骤甲得到结果乙后转到步骤丙。","SRT"}
        };
        std::map<稳定编码,新语言结构概念结果> 结构;
        std::map<稳定编码,新语言表达模式信息> 模式;
        std::vector<正式含义模式视图> 全文,子句;
        for (const auto& 例:表) {
            const auto it=std::ranges::find_if(目录.信息组,[&](const auto& m){return m.定义.模式标识==例.模式;});
            if (!核(it!=目录.信息组.end(),"direct mode absent")) return false;
            const auto m=语言.获取表达模式(it->节点,服务.词服务);
            if (!核(m.状态==K::已完成 && m.信息 && !m.完整保护.empty(),"direct mode read")) return false;
            const auto& a=模式.emplace(it->节点,*m.信息).first->second;
            auto [sc,新增]=结构.try_emplace(a.结构概念节点);
            if (新增) sc->second=语言.获取结构概念(a.结构概念节点);
            const auto map=读取单关系句型对应(a,sc->second);
            if (!核(map.状态==RS::已读取 && map.项组.size()==1 && !map.句型读据.empty(),"direct schema")) return false;
            const auto& row=map.项组.front();
            const auto q=所有者.读取先天句型组(row.关系);
            if (!核(q.状态==RS::已读取 && std::ranges::count_if(q.句型组,[&](const auto& s){
                return s.身份==row.句型 && s.用途==U::陈述 && s.待求角色位.empty();
            })==1 && row.局部槽位.size()==例.参数.size(),"owner identity")) return false;
            for (std::size_t i=0;i<例.参数.size();++i)
                if (!核(row.局部槽位[i].first==static_cast<std::int64_t>(i)
                    && row.局部槽位[i].second==例.参数.substr(i,1),"external position")) return false;
            const auto& d=sc->second.信息->定义;
            const bool 内嵌=!例.正文.ends_with("。");
            (内嵌 ? 子句:全文).push_back({a,*d.含义网模板,d.含义角色组,false,!内嵌});
            std::printf("DIRECT mode=%llu structure=%llu R=%llu schema=%llu clause=%d\n",
                a.节点.值,a.结构概念节点.值,row.关系.值,row.句型.值,内嵌);
            if (例.参数=="EF") {
                auto 破损=sc->second;
                破损.完整保护.clear();
                if (!核(读取单关系句型对应(a,破损).状态!=RS::已读取,"missing evidence")) return false;
                const auto reuse=语言.建立或取得结构概念(d,sc->second.信息->种子版本);
                if (!核(reuse.信息 && reuse.信息->节点==a.结构概念节点
                    && reuse.发布种类==新语言知识发布种类::已复用,"owner reuse")) return false;
                for (int k=0;k<4;++k) {
                    auto bad=d;
                    if (k!=3) bad.种子标识+=".拒绝"+std::to_string(k);
                    auto& p=std::get<新关系含义单元>(bad.含义网模板->内容项组.front().内容).参数组;
                    if (k==0) p.pop_back();
                    else if (k==1) p[1].逻辑位置=p[0].逻辑位置;
                    else std::swap(p[0].取值,p[1].取值);
                    const auto reject=语言.建立或取得结构概念(bad,sc->second.信息->种子版本);
                    if (!核(reject.状态==K::输入拒绝 && !reject.信息 && !reject.发布种类,"bad mapping")) return false;
                }
            }
        }
        if (!核(结构.size()==11 && 模式.size()==17 && 全文.size()==13 && 子句.size()==4,"direct scope")) return false;
        const auto 读=[&](const 新语言结构含义角色&,std::optional<std::string_view> s,
            std::span<const 新含义原文范围> span)->std::optional<正式强类型角色取材>{
            if (!s || span.size()!=1) return {};
            if (*s=="甲体" || *s=="乙体") return 正式强类型角色取材{C::存在,新绑定指称{I::存在,*s=="甲体"?E:部,{}},{span.front()}};
            if (*s=="甲特征") return 正式强类型角色取材{C::特征实例,新绑定指称{I::特征,*F,{}},{span.front()}};
            if (*s=="温度") return 正式强类型角色取材{C::I64标量特征类型,新绑定指称{I::特征类型,ft,{}},{span.front()}};
            if (*s=="37摄氏度") return 正式强类型角色取材{C::I64标量,新类型化表达值{ft,单位,std::int64_t{37}},{span.front()}};
            if (*s=="甲" || *s=="乙" || *s=="丙" || *s=="二" || *s=="三")
                return 正式强类型角色取材{C::正式信息节点,新名称描述指称{std::string(*s),{}},{span.front()}};
            return {};
        };
        const auto 写=[&](const 新语言结构含义角色&,const 正式成文角色材料& arg)->std::optional<std::string>{
            const auto* v=std::get_if<新表达指称>(&arg);
            if (!v) return {};
            if (const auto* n=std::get_if<新名称描述指称>(v)) return n->名称;
            if (const auto* b=std::get_if<新绑定指称>(v)) {
                if (b->节点==E) return "甲体";
                if (b->节点==部) return "乙体";
                if (b->节点==ft) return "温度";
                if (b->节点==*F) return "甲特征";
            }
            if (const auto* x=std::get_if<新类型化表达值>(v); x && *x==新类型化表达值{ft,单位,std::int64_t{37}}) return "37摄氏度";
            return {};
        };
        // 子句只在已取出的局部正文范围内解释。独读给全组同范围候选，不带出站选择。
        for (const auto& 例:表) {
            const auto& 范围=例.正文.ends_with("。")?全文:子句;
            const auto parse=[&](std::string_view t){return 解释正式含义网文本(t,范围,读,{},&关系);};
            const auto r=parse(例.正文);
            std::printf("DIRECT text=%s candidates=%zu status=%u\n",例.正文.data(),r.候选组.size(),static_cast<unsigned>(r.状态));
            if (!核(r.候选组.size()==1 && 模式.at(r.候选组.front().模式).定义.模式标识==例.模式,"direct parse")) return false;
            const auto& net=r.候选组.front().含义网;
            const auto& p=std::get<新关系含义单元>(net.内容项组.front().内容).参数组;
            if (例.参数=="WP" && !核(std::get<新绑定指称>(p[0].取值).节点==E
                && std::get<新绑定指称>(p[1].取值).节点==部,"whole-part direction")) return false;
            const auto view=std::ranges::find_if(范围,[&](const auto& v){return v.模式.节点==r.候选组.front().模式;});
            if (view==范围.end()) return false;
            const auto out=按正式含义模板成文并回读(net,std::span{&*view,1},写,parse);
            if (!核(out.正文==例.正文 && out.独立回读 && 正式含义语义等价(net,out.独立回读->含义网),"direct regeneration")) return false;
        }
        std::printf("DIRECT PASS structures=11 full=13 clause-bodies=4 negative=5\n");
        return true;
    }
    // 隔离登记与目录投影沿用现有材料，具名模式额外核验真实双向。
    const auto 核验句式多句型 = [&]() {
        const auto 多线失败=[&](int 行) { if (定向多句型) std::printf("REL-MULTI-STAGE failed-line=%d\n",行); return false; };
        std::optional<稳定编码> 正式建立F;
        if (定向多句型) {
            const auto 注册名=[&](const auto& e,const char* 名) {
                const auto t=服务.词服务.建立或取得词条({*当前->中文语言节点,
                    严格UTF8字节精确规范化合同节点,名,std::nullopt});
                return t.词条节点 && e.专属存在概念节点 && 服务.名称关系服务.建立或取得名称关系(
                    *e.专属存在概念节点,*t.词条节点).名称关系节点.has_value();
            };
            if (!注册名(部分,"隔离共享部件")) return 多线失败(__LINE__);
            正式建立F=服务.存在服务.添加无当前值特征(E,ft).特征节点;
            if (!正式建立F) return 多线失败(__LINE__);
        }
        const auto 正式组成 = 所有者.按底册编号读取关系定义("B001-1");
        if (正式组成.状态 != RS::已读取 || 正式组成.闭包.size() != 1) return 多线失败(__LINE__);
        const auto 组成关系 = 正式组成.闭包.front().身份;
        const auto 陈述句型组 = 所有者.读取先天句型组(组成关系);
        const auto 是陈述 = [](const auto& x){return x.用途==新表达用途::陈述;};
        const auto 陈述句型 = std::ranges::find_if(陈述句型组.句型组,是陈述);
        if (陈述句型组.状态!=RS::已读取
            || std::ranges::count_if(陈述句型组.句型组,是陈述)!=1
            || 陈述句型->关系!=组成关系
            || 陈述句型->输入角色位!=std::vector<std::int64_t>{0,1}
            || !陈述句型->待求角色位.empty()) return 多线失败(__LINE__);
        using K = 新语言知识状态;
        using P = 新语言知识参数角色;
        using C = 新语言知识角色类别;
        using T = 新语言知识角色种类;
        using W = 新语言表达组成种类;
        const auto 持有定义 = 所有者.按底册编号读取关系定义("B021-1");
        if (持有定义.状态 != RS::已读取 || 持有定义.闭包.size() != 1) return 多线失败(__LINE__);
        const auto 持有关系 = 持有定义.闭包.front().身份;
        if (持有关系 == 组成关系) return 多线失败(__LINE__);
        const auto 持有句型组 = 所有者.读取先天句型组(持有关系);
        const auto 持有陈述 = std::ranges::find_if(持有句型组.句型组,是陈述);
        if (持有句型组.状态 != RS::已读取 || 持有句型组.读据.empty()
            || 持有陈述 == 持有句型组.句型组.end()
            || std::ranges::count_if(持有句型组.句型组,是陈述) != 1
            || 持有陈述->输入角色位 != std::vector<std::int64_t>{0,1}
            || !持有陈述->待求角色位.empty()) return 多线失败(__LINE__);
        新语言结构概念定义 结构定义{};
        结构定义.种子标识 = "SC-隔离-直接组成和特征持有共享整体";
        结构定义.种类 = 新语言结构信息种类::复合含义;
        结构定义.细目 = 新语言结构目的细目::陈述;
        结构定义.含义角色组 = {{"W",T::领域对象引用,P::整体,{C::存在},false},
            {"P",T::领域对象引用,P::部分,{C::存在},false},
            {"F",T::领域对象引用,P::目标内容,{C::特征实例},false}};
        auto& 组合=结构定义.组合.emplace();
        组合.篇章=新篇章组合种类::文本顺序;
        组合.子项组={{"关系",{"W","P"},组成关系},{"关系",{"W","F"},持有关系}};
        if (!结构定义.展开组合()) return 多线失败(__LINE__);
        auto& 语言 = 服务.语言服务;
        auto& 词 = 服务.词服务;
        const auto 中文 = *当前->中文语言节点;
        constexpr auto 版本 = "隔离-有序多先天句型-v1";
        const auto 结构登记 = 语言.建立或取得结构概念(结构定义,版本);
        if (结构登记.状态 != K::已完成 || !结构登记.信息) return 多线失败(__LINE__);
        新语言表达模式定义 模式定义{};
        模式定义.模式标识 = "隔离.直接组成随后特征持有.共享整体";
        模式定义.槽位表 = {{"p",false,{}},{"w",false,{}},{"f",false,{}}};
        模式定义.组成项组 = {
            {W::模式槽位,{},"p"},{W::固定词面,"是",{}},{W::模式槽位,{},"w"},
            {W::固定词面,"的",{}},{W::固定词面,"一个",{}},{W::固定词面,"直接组成部分",{}},
            {W::固定词面,"，",{}},{W::固定词面,"有",{}},{W::模式槽位,{},"f"},
            {W::固定词面,"。",{}}
        };
        模式定义.映射组 = {{"p","P"},{"w","W"},{"f","F"}};
        const auto 模式登记 = 语言.建立或取得表达模式(中文,结构登记.信息->节点,模式定义,版本,词);
        if (模式登记.状态 != K::已完成 || !模式登记.信息) return 多线失败(__LINE__);
        const auto 模式读 = 语言.获取表达模式(模式登记.信息->节点,词);
        if (模式读.状态 != K::已完成 || !模式读.信息 || 模式读.完整保护.empty()
            || 模式读.信息->定义 != 模式登记.信息->定义) return 多线失败(__LINE__);
        const auto 结构读 = 语言.获取结构概念(模式读.信息->结构概念节点);
        if (结构读.状态 != K::已完成 || !结构读.信息 || 结构读.完整保护.empty()
            || !结构读.信息->定义.含义网模板) return 多线失败(__LINE__);
        // 本次投影故意重编号为 2→1，保持按引用而非物理顺序验证。
        auto 回读模板 = *结构读.信息->定义.含义网模板;
        auto& 项组=回读模板.内容项组;
        if (项组.size()!=3 || std::get<新篇章组合>(项组[0].内容).有序子项组!=std::vector<std::int64_t>{1,2}) return 多线失败(__LINE__);
        std::swap(项组[1].内容,项组[2].内容);
        std::get<新篇章组合>(项组[0].内容).有序子项组={2,1};
        const auto& 角色组 = 结构读.信息->定义.含义角色组;
        const 正式含义模式视图 视图{*模式读.信息,回读模板,角色组,false,true};
        const auto 投影 = 投影正式句式句型对应(视图,所有者);
        if (投影.状态 != RS::已读取 || 投影.句型读据.empty() || 投影.项组.size() != 2) return 多线失败(__LINE__);
        using 槽表 = std::vector<std::pair<std::int64_t,std::string>>;
        const auto& a = 投影.项组[0];
        const auto& b = 投影.项组[1];
        if (a.内容编号 != 2 || b.内容编号 != 1
            || a.有序路径 != std::vector<std::size_t>{0,0} || b.有序路径 != std::vector<std::size_t>{0,1}
            || a.关系 != 组成关系 || b.关系 != 持有关系
            || a.句型 != 陈述句型->身份 || b.句型 != 持有陈述->身份
            || a.用途 != 新表达用途::陈述 || b.用途 != 新表达用途::陈述
            || a.局部槽位 != 槽表{{0,"W"},{1,"P"}} || b.局部槽位 != 槽表{{0,"W"},{1,"F"}}
            || a.模式 != 模式读.信息->节点 || b.模式 != a.模式) return 多线失败(__LINE__);
        const auto& 文面 = 模式读.信息->定义;
        if (std::ranges::count(文面.映射组,std::string("W"),&新语言槽位含义映射::含义角色局部编号)!=1
            || std::ranges::count(文面.组成项组,std::string("w"),&新语言表达组成项::槽位字母)!=1)
            return 多线失败(__LINE__);
        // 用独立读回的语言身份在正式模式目录中确认双句型返回同一模式。
        std::vector<基础联合节点快照> 目录保护;
        const auto 目录 = 语言.枚举全部表达模式(中文,词,true,&目录保护);
        const auto d = std::ranges::find(目录.信息组,模式读.信息->节点,&新语言表达模式信息::节点);
        if (目录.状态 != K::已完成 || 目录保护.empty() || d == 目录.信息组.end()) return 多线失败(__LINE__);
        const auto 反查 = 投影正式句式句型对应({*d,回读模板,角色组,false,true},所有者);
        if (反查.状态 != RS::已读取 || 反查.项组 != 投影.项组 || 反查.句型读据.empty()) return 多线失败(__LINE__);
        const auto 模式归属 = [&](稳定编码 p) {
            const auto i=std::ranges::find(反查.项组,p,&正式句式句型对应项::句型);
            return i==反查.项组.end() ? 稳定编码{} : i->模式;
        };
        if (模式归属(陈述句型->身份) != 模式读.信息->节点
            || 模式归属(持有陈述->身份) != 模式读.信息->节点
            || (反查.项组[0].句型 == 持有陈述->身份 && 反查.项组[1].句型 == 陈述句型->身份)) return 多线失败(__LINE__);
        // 与所有正式读据重核在同一视图。重复身份只有完全相同的快照才能合并。
        std::vector<基础联合节点快照> 联合;
        const auto 并入 = [&](const auto& 组) {
            for (const auto& p : 组) {
                const auto i=std::ranges::find_if(联合,[&](const auto& q){return q.结构.节点.编码==p.结构.节点.编码;});
                if(i==联合.end()) 联合.push_back(p);
                else if(i->结构.节点!=p.结构.节点 || i->结构.字段组!=p.结构.字段组
                    || i->入向字段组!=p.入向字段组 || i->入向外部关系组!=p.入向外部关系组
                    || i->出向外部关系组!=p.出向外部关系组) return 多线失败(__LINE__);
            } return true;
        };
        if (!并入(模式读.完整保护) || !并入(结构读.完整保护) || !并入(目录保护)
            || !并入(投影.句型读据) || !并入(反查.句型读据)
            || 全局基础数据集.核验联合节点预期(联合) != 基础节点组追加状态::已完成) return 多线失败(__LINE__);
        if (定向多句型) {
            using I=新指称类别;
            using M=表达模式匹配状态;
            using N=语言场景转换内部::读取状态;
            const auto 保护读名称=[&](稳定编码 概念)->std::optional<std::string>{
                const auto 名=语言场景转换内部::读取概念当前名称完整(概念,中文,词,服务.名称关系服务,
                    服务.存在概念服务,服务.特征概念服务);
                std::printf("REL-MULTI-NAME concept=%llu status=%u candidates=%zu\n",
                    static_cast<unsigned long long>(概念.值),static_cast<unsigned>(名.状态),名.完整普通名称材料组.size());
                if (名.状态!=N::已完成 || 名.完整普通名称材料组.size()!=1) return {};
                const auto& 正=名.完整普通名称材料组.front();
                const auto t=词.按规范化词面查询保护(中文,严格UTF8字节精确规范化合同节点,正.词条.规范化词面);
                if (t.状态!=新词条保护状态::已读取 || !t.信息 || t.信息->节点!=正.词条.节点
                    || t.完整保护.empty() || !并入(t.完整保护)) return {};
                const auto n=服务.名称关系服务.读取词条名称候选保护(t.信息->节点);
                if (n.状态!=概念名称关系查询状态::已找到 || n.完整保护.empty() || !并入(n.完整保护)
                    || std::ranges::none_of(n.候选组,[&](const auto& x){
                        const auto* c=std::get_if<概念名称关系信息>(&x);
                        return c && *c==正.名称关系;
                    })) return {};
                return 正.词条.规范化词面;
            };
            bool 保护漂移=false;
            const auto 收=[&](const auto& 读据){if (读据.empty() || !并入(读据)) {保护漂移=true;return 多线失败(__LINE__);} return true;};
            const auto 查词义=[&](std::string_view 文,bool 是FT)->std::optional<稳定编码>{
                const auto t=词.按规范化词面查询保护(中文,严格UTF8字节精确规范化合同节点,std::string(文));
                if (t.状态!=新词条保护状态::已读取 || !t.信息 || !收(t.完整保护)) return {};
                const auto ns=服务.名称关系服务.读取词条名称候选保护(t.信息->节点);
                if (ns.状态!=概念名称关系查询状态::已找到 || !收(ns.完整保护)) return {};
                std::set<稳定编码> 候选;
                for (const auto& n:ns.候选组) {
                    const auto* c=std::get_if<概念名称关系信息>(&n);
                    if (!c) continue;
                    if (是FT) {
                        const auto Ty=服务.特征服务.读取正式特征类型保护(c->概念节点);
                        if (Ty.状态==特征概念规则状态::资源失败 || Ty.状态==特征概念规则状态::前提已变化) return {};
                        if (Ty.信息) {
                            if (!收(Ty.保护)) return {};
                            候选.insert(c->概念节点);
                        }
                    } else {
                        const auto ec=服务.存在概念服务.读取普通存在概念定义保护(c->概念节点);
                        if (ec.状态==正式概念读取状态::前提已变化 || ec.状态==正式概念读取状态::依赖未就绪) return {};
                        if (!ec.信息 || ec.信息->种类!=存在概念种类::专属 || !ec.信息->对应存在节点) continue;
                        if (!收(ec.完整保护组)) return {};
                        const auto e=服务.存在服务.读取存在身份保护(*ec.信息->对应存在节点);
                        if (e.前提已变化 || e.状态==基础结构操作状态::资源失败) return {};
                        if (e.信息 && e.信息->专属存在概念节点==c->概念节点) {
                            if (!收(e.预期节点组)) return {};
                            候选.insert(e.信息->存在节点);
                        }
                    }
                }
                return 候选.size()==1 ? std::optional{*候选.begin()} : std::nullopt;
            };
            const auto 唯一特征=[&](稳定编码 宿,稳定编码 类)->std::optional<稳定编码>{
                const auto ty=服务.特征服务.读取正式特征类型保护(类);
                if (ty.状态!=特征概念规则状态::已完成 || !ty.信息 || !收(ty.保护)) return {};
                const auto 组=服务.存在服务.读取存在顶层特征定位保护(宿);
                if (组.状态!=新存在顶层特征定位状态::已读取 || !组.信息 || !收(组.完整保护)) return {};
                std::optional<稳定编码> 唯一;
                for (const auto f:组.信息->顶层特征节点组) {
                    const auto 头=服务.特征服务.读取特征头保护(f);
                    if (头.状态!=新特征头保护状态::已读取 || !头.信息 || !收(头.完整保护)) return {};
                    if (头.信息->特征类型根!=类) continue;
                    if (唯一) return {};
                    唯一=f;
                }
                return 唯一;
            };
            const auto EW=服务.存在服务.读取存在身份保护(E);
            const auto EP=服务.存在服务.读取存在身份保护(部);
            const auto 边=服务.存在服务.读取存在直接组成保护(E);
            if (!EW.信息 || !EP.信息 || EW.前提已变化 || EP.前提已变化 || 边.前提已变化
                || 边.状态!=基础结构操作状态::已完成 || !收(EW.预期节点组) || !收(EP.预期节点组) || !收(边.预期节点组)
                || std::ranges::count_if(边.组成边组,[&](const auto& x){return x.源节点==E && x.目标节点==部;})!=1) return 多线失败(__LINE__);
            const auto F=唯一特征(E,ft);
            const auto W名=保护读名称(EW.信息->专属存在概念节点);
            const auto P名=保护读名称(EP.信息->专属存在概念节点);
            const auto F类名=保护读名称(ft);
            if (!F || F!=正式建立F || !W名 || !P名 || !F类名 || *W名==*P名) {
                std::printf("REL-MULTI-MATERIAL feature=%u same-feature=%u whole=%u part=%u type=%u drift=%u\n",
                    static_cast<unsigned>(F.has_value()),static_cast<unsigned>(F==正式建立F),
                    static_cast<unsigned>(W名.has_value()),static_cast<unsigned>(P名.has_value()),
                    static_cast<unsigned>(F类名.has_value()),static_cast<unsigned>(保护漂移));
                return 多线失败(__LINE__);
            }
            const auto mk=[&](bool 交换次序,bool 另宿主) {
                新语言含义网 新网{};
                新网.顶层项组={{std::nullopt,U::陈述,0}};
                新网.内容项组={{0,新篇章组合{新篇章组合种类::文本顺序,交换次序 ?
                    std::vector<std::int64_t>{1,2}:std::vector<std::int64_t>{2,1}}},
                    {1,新关系含义单元{持有关系,{{0,新绑定指称{I::存在,另宿主 ? 部:E,{}}},
                        {1,新绑定指称{I::特征,*F,{}}}}}},
                    {2,新关系含义单元{组成关系,{{0,新绑定指称{I::存在,E,{}}},
                        {1,新绑定指称{I::存在,部,{}}}}}}};
                return 新网;
            };
            const auto 新网=mk(false,false);
            const auto 写=[&](const 新语言结构含义角色& 槽,const 正式成文角色材料& 材料)->std::optional<std::string>{
                const auto* p=std::get_if<新表达指称>(&材料);
                const auto* b=p ? std::get_if<新绑定指称>(p) : nullptr;
                if (!b || 有效(b->范围概念)) return {};
                if (槽.参数角色==P::整体 && b->类别==I::存在 && b->节点==E) return W名;
                if (槽.参数角色==P::部分 && b->类别==I::存在 && b->节点==部) return P名;
                if (槽.参数角色==P::目标内容 && b->类别==I::特征 && b->节点==*F) return F类名;
                return {};
            };
            const auto 独读=[&](std::string_view 正文)->正式含义文本解释结果{
                const auto m=语言.获取表达模式(a.模式,词);
                if (m.状态!=K::已完成 || !m.信息 || !收(m.完整保护)) return {M::前提变化};
                const auto s=语言.获取结构概念(m.信息->结构概念节点);
                if (s.状态!=K::已完成 || !s.信息 || !s.信息->定义.含义网模板 || !收(s.完整保护)) return {M::前提变化};
                const auto& d=s.信息->定义;
                const std::array<正式含义模式视图,1> vs{{{*m.信息,*d.含义网模板,d.含义角色组,false,true}}};
                const auto 对=投影正式句式句型对应(vs.front(),所有者);
                if (对.状态!=RS::已读取 || 对.项组!=投影.项组 || !收(对.句型读据)) return {M::前提变化};
                const auto 形=匹配正式含义模式(正文,vs.front(),false,{});
                if (形.状态!=M::已完成 || 形.候选组.size()!=1) return {M::含义未支持};
                const auto 字=绑定正式模式局部角色(m.信息->定义,形.候选组.front().材料);
                if (!字 || 字->size()!=3 || !字->contains("W") || !字->contains("P") || !字->contains("F")) return {M::含义未支持};
                const auto w=查词义(字->at("W"),false), p=查词义(字->at("P"),false), ft读=查词义(字->at("F"),true);
                if (!w || !p || !ft读 || *w==*p) return {M::含义未支持};
                const auto f=唯一特征(*w,*ft读);
                if (!f) return {M::含义未支持};
                const auto 词槽读=[&](const 新语言结构含义角色& 槽,std::optional<std::string_view> 文,
                    std::span<const 新含义原文范围> 范围)->std::optional<正式强类型角色取材>{
                    const auto i=字->find(槽.局部编号);
                    if (!文 || i==字->end() || *文!=i->second || 范围.size()!=1) return {};
                    if (槽.参数角色==P::整体) return 正式强类型角色取材{C::存在,新绑定指称{I::存在,*w,{}},{范围.front()}};
                    if (槽.参数角色==P::部分) return 正式强类型角色取材{C::存在,新绑定指称{I::存在,*p,{}},{范围.front()}};
                    if (槽.参数角色==P::目标内容) return 正式强类型角色取材{C::特征实例,新绑定指称{I::特征,*f,{}},{范围.front()}};
                    return {};
                };
                return 解释正式含义网文本(正文,vs,词槽读,{},&关系);
            };
            const std::array<正式含义模式视图,1> 成文视图{视图};
            const auto 成=按正式含义模板成文并回读(新网,成文视图,写,独读);
            if (定向多句型) std::printf("REL-MULTI-STAGE render-status=%u readback=%u\n",static_cast<unsigned>(成.状态),static_cast<unsigned>(成.独立回读.has_value()));
            if (成.状态!=M::已完成 || 成.正文.empty() || !成.独立回读 || 成.独立回读->模式!=a.模式
                || !收(成.独立回读->关系读据) || 保护漂移) return 多线失败(__LINE__);
            const auto& 回=成.独立回读->含义网;
            const auto* 根=回.顶层项组.size()==1 && 回.顶层项组.front().表达用途==U::陈述 ?
                &回.顶层项组.front() : nullptr;
            if (!根 || 回.内容项组.size()!=3) return 多线失败(__LINE__);
            const auto 找=[&](std::int64_t id)->const 新含义内容项*{
                const auto i=std::ranges::find(回.内容项组,id,&新含义内容项::编号);
                return i==回.内容项组.end() ? nullptr : &*i;
            };
            const auto* 根项=找(根->内容引用);
            const auto* 篇=根项 ? std::get_if<新篇章组合>(&根项->内容) : nullptr;
            if (!篇 || 篇->种类!=新篇章组合种类::文本顺序 || 篇->有序子项组.size()!=2) return 多线失败(__LINE__);
            const auto 核叶=[&](std::size_t 序,稳定编码 R,稳定编码 X,I 类){
                const auto* 项=找(篇->有序子项组[序]);
                const auto* leaf=项 ? std::get_if<新关系含义单元>(&项->内容) : nullptr;
                if (!leaf || leaf->定义!=R || leaf->参数组.size()!=2) return 多线失败(__LINE__);
                const auto* w=std::get_if<新绑定指称>(&leaf->参数组[0].取值);
                const auto* x=std::get_if<新绑定指称>(&leaf->参数组[1].取值);
                return leaf->参数组[0].逻辑位置==0 && leaf->参数组[1].逻辑位置==1
                    && w && w->类别==I::存在 && w->节点==E && x && x->类别==类 && x->节点==X;
            };
            if (!核叶(0,组成关系,部,I::存在) || !核叶(1,持有关系,*F,I::特征)
                || !正式含义语义等价(新网,回) || 正式含义语义等价(mk(true,false),回)
                || 正式含义语义等价(mk(false,true),回)) return 多线失败(__LINE__);
            if (保护漂移 || 全局基础数据集.核验联合节点预期(联合)!=基础节点组追加状态::已完成) return 多线失败(__LINE__);
            std::printf("REL-MULTI-ORDERED-SHARED ROUNDTRIP PASS relations=2 ordered=1 shared-W=1 reversed-and-split-rejected=2 isolated-no-adoption\n");
        }
        std::printf("REL-FORM-MAP MULTI-ORDERED-SHARED PASS mode=%llu patterns=%llu,%llu shared=W paths=0/0,0/1\n",
            static_cast<unsigned long long>(模式读.信息->节点.值),
            static_cast<unsigned long long>(a.句型.值),static_cast<unsigned long long>(b.句型.值));
        return true;
    };
    if (定向多句型) return 核(核验句式多句型(),"isolated typed multi-ordered-shared round-trip");
    const auto 取语言身份 = [&](稳定编码 R,U 用途,
        const std::vector<std::int64_t>& 输入,const std::vector<std::int64_t>& 待求) -> std::optional<稳定编码> {
        const auto 组=所有者.读取先天句型组(R);
        if (组.状态!=RS::已读取 || 组.读据.empty()) return {};
        const auto 匹配=[&](const auto& p){
            return p.关系==R && 有效(p.身份) && p.用途==用途 && p.输入角色位==输入 && p.待求角色位==待求;
        };
        if (std::ranges::count_if(组.句型组,匹配)!=1) return {};
        return std::ranges::find_if(组.句型组,匹配)->身份;
    };
    std::optional<稳定编码> 实际定向语言句型;
    if (语言定向 && 语言定向!=24471u) {
        if (const auto R=所有者.读取首批特征取值身份().身份) {
            实际定向语言句型=取语言身份(*R,语言定向==25094u ? U::祈使 : U::疑问,
                语言定向==25091u ? std::vector<std::int64_t>{0,1,2} : std::vector<std::int64_t>{0,1},
                语言定向==25091u ? std::vector<std::int64_t>{} : std::vector<std::int64_t>{2});
        }
        if (!核(实际定向语言句型.has_value(),"targeted language formal pattern identity")) return false;
    }
    const auto 定向成功 = [&]() {
        std::printf("REL-LANGUAGE-TARGET SUMMARY id=%llu selector=%llu passed=1 boundary=%s\n",
            static_cast<unsigned long long>(实际定向语言句型 ? 实际定向语言句型->值 : 语言定向),
            static_cast<unsigned long long>(语言定向),
            语言定向==24471u ? (定向B003出站 ? "formal-outbound-production-independent-readback" : 定向B003接收 ? "production-inbound-claim-readback" : 定向B003主张 ? "formal-claim-readback" : "shape-surface-only")
                : "registered-language-case");
        std::fflush(stdout);
        return true;
    };
    // 陈述主张验证单列：不计入454条疑问/只读祈使。
    const auto 建陈述专名 = [&](const auto& 对象,const char* 文面) {
        const auto 词条 = 服务.词服务.建立或取得词条({*当前->中文语言节点,
            严格UTF8字节精确规范化合同节点,文面,std::nullopt});
        return 对象.专属存在概念节点 && 词条.词条节点
            && 服务.名称关系服务.建立或取得名称关系(
                *对象.专属存在概念节点,*词条.词条节点).名称关系节点.has_value();
    };
    if (!核(建陈述专名(整体,"隔离陈述杯") && 建陈述专名(部分,"隔离陈述盖")
        && 建陈述专名(非部分,"隔离陈述异物"),"statement formal names")) return false;
    if (!语言定向) {
    const auto 正式组成 = 所有者.按底册编号读取关系定义("B001-1");
    if (!核(正式组成.状态 == RS::已读取 && 正式组成.闭包.size() == 1,
        "statement formal definition")) return false;
    const auto 组成关系 = 正式组成.闭包.front().身份;
    const auto 陈述句型组 = 所有者.读取先天句型组(组成关系);
    const auto 是陈述 = [](const auto& x){return x.用途==新表达用途::陈述;};
    const auto 陈述句型 = std::ranges::find_if(陈述句型组.句型组,是陈述);
    if (!核(陈述句型组.状态 == RS::已读取
        && std::ranges::count_if(陈述句型组.句型组,是陈述) == 1
        && 陈述句型->关系 == 组成关系
        && 陈述句型->输入角色位 == std::vector<std::int64_t>{0,1}
        && 陈述句型->待求角色位.empty(),"one registered statement with exact role identity")) return false;
    const auto 组成前 = 服务.存在服务.读取存在直接组成保护(E);
    const auto 验证陈述 = [&](std::string_view 文本,std::uint64_t 序,稳定编码 声称部件) {
        using AS = 新语言含义采用状态;
        const auto 消息 = 建消息("first",文本,序);
        std::printf("REL-STATEMENT-STAGE %llu message=%d\n",static_cast<unsigned long long>(序),消息.has_value());
        if (!消息 || 消息->UTF8正文 != 文本) return false;
        const auto 角色 = 服务.语言服务.读取正式消息角色(消息->消息节点,新外设消息方向::接收);
        std::printf("REL-STATEMENT-STAGE %llu role=%u body=%d\n",static_cast<unsigned long long>(序),static_cast<unsigned>(角色.状态),角色.信息.has_value());
        if (角色.状态 != 新接收指代调用状态::已完成 || !角色.信息 || !角色.信息->事实
            || !角色.信息->说话者 || !角色.信息->受话者) return false;
        const auto 标量数 = static_cast<std::uint64_t>(std::ranges::count_if(消息->UTF8正文,
            [](unsigned char 字节){return (字节 & 0xc0u) != 0x80u;}));
        const 新接收认知来源键 源键{消息->消息节点,0,标量数,{}};
        const auto 前置 = 服务.语言服务.建立或取得前置来源({源键},外设);
        std::printf("REL-STATEMENT-STAGE %llu source=%u body=%d\n",static_cast<unsigned long long>(序),static_cast<unsigned>(前置.状态),前置.信息.has_value());
        if (!前置.信息 || 前置.信息->固定文本材料 != 消息->正文材料节点) return false;
        const auto 语言场景 = 当前->自然语言世界树.建立或取得接收来源场景(消息->消息节点);
        if (!语言场景.信息) return false;
        const auto 场景ID = 语言场景.信息->场景节点;
        std::vector<基础联合节点快照> 解释读据;
        const auto 已发布模式 = 服务.语言服务.枚举全部表达模式(*当前->中文语言节点,
            服务.词服务,true,&解释读据);
        if (已发布模式.状态 != 新语言知识状态::已完成 || 解释读据.empty()) return false;
        const auto 模式 = std::ranges::find_if(已发布模式.信息组,[](const auto& x) {
            return x.定义.模式标识=="直接组成.部分是整体的一个直接组成部分全文";
        });
        if (模式 == 已发布模式.信息组.end()) return false;
        const auto 结构 = 服务.语言服务.获取结构概念(模式->结构概念节点);
        if (结构.状态 != 新语言知识状态::已完成 || !结构.信息
            || !结构.信息->定义.含义网模板 || 结构.完整保护.empty()) return false;
        const auto 并读据 = [&](const auto& 读据) {
            for (const auto& p:读据)
                if (std::ranges::none_of(解释读据,[&](const auto& q){return p.结构.节点.编码==q.结构.节点.编码;}))
                    解释读据.push_back(p);
        };
        并读据(结构.完整保护);
        const std::array<正式含义模式视图,1> 视图{{{*模式,*结构.信息->定义.含义网模板,
            结构.信息->定义.含义角色组,false,true}}};
        const auto 对应 = 投影正式句式句型对应(视图.front(),所有者);
        std::printf("REL-STATEMENT-STAGE %llu form=%u count=%zu\n",static_cast<unsigned long long>(序),static_cast<unsigned>(对应.状态),对应.项组.size());
        if (对应.状态 != RS::已读取 || 对应.句型读据.empty() || 对应.项组.size() != 1
            || 对应.项组.front().句型 != 陈述句型->身份 || 对应.项组.front().关系 != 组成关系
            || 对应.项组.front().模式 != 模式->节点 || 对应.项组.front().局部槽位.size() != 2) return false;
        并读据(对应.句型读据);
        const auto 取材 = [&](const 新语言结构含义角色& 声明,std::optional<std::string_view> 词面,
            std::span<const 新含义原文范围> 范围) -> std::optional<正式强类型角色取材> {
            if (!词面 || std::ranges::find(声明.允许类别组,新语言知识角色类别::存在)==声明.允许类别组.end()
                || 范围.size()!=1) return {};
            const auto 词 = 服务.词服务.按规范化词面查询保护(*当前->中文语言节点,
                严格UTF8字节精确规范化合同节点,std::string(*词面));
            if (词.状态!=新词条保护状态::已读取 || !词.信息 || 词.完整保护.empty()) return {};
            const auto 名 = 服务.名称关系服务.读取词条名称候选保护(词.信息->节点);
            if (名.状态!=概念名称关系查询状态::已找到 || 名.完整保护.empty()) return {};
            std::optional<稳定编码> 唯一;
            for (const auto& p:名.候选组) if (const auto* 绑定=std::get_if<概念名称关系信息>(&p)) {
                const auto 概念=服务.存在概念服务.获取存在概念(绑定->概念节点);
                if (!概念 || 概念->种类!=存在概念种类::专属 || !概念->对应存在节点) continue;
                if (唯一 && 唯一!=概念->对应存在节点) return {};
                唯一=概念->对应存在节点;
            }
            if (!唯一) return {};
            并读据(词.完整保护);
            并读据(名.完整保护);
            return 正式强类型角色取材{新语言知识角色类别::存在,
                新绑定指称{新指称类别::存在,*唯一}, {范围.front()}};
        };
        const auto 解释=解释正式含义网文本(消息->UTF8正文,视图,取材,场景ID,&关系,{},0,true);
        std::printf("REL-STATEMENT-STAGE %llu interpret=%u count=%zu\n",static_cast<unsigned long long>(序),static_cast<unsigned>(解释.状态),解释.候选组.size());
        if (解释.状态!=表达模式匹配状态::已完成 || 解释.候选组.size()!=1) return false;
        const auto& 候选=解释.候选组.front();
        if (候选.模式!=模式->节点 || 候选.关系读据.empty()) return false;
        并读据(候选.关系读据);
        const auto 已登记 = 关系.核验已登记陈述外参(组成关系,陈述句型->身份,{{0,E},{1,声称部件}});
        if (已登记.状态!=RS::已读取 || !已登记.使用 || 已登记.正式读据.empty()) return false;
        并读据(已登记.正式读据);
        auto 网 = 候选.含义网;
        const auto 根 = std::ranges::find(网.内容项组,网.顶层项组.front().内容引用,&新含义内容项::编号);
        if (根 == 网.内容项组.end() || !根->所用知识组.empty()) return false;
        根->所用知识组.push_back(候选.模式); // 同正式入站：根项携带本次实际选中的已发表句式。
        const 新接收统一含义 采用{{},*当前->中文语言节点,消息->正文材料节点,
            *角色.信息->说话者,*角色.信息->受话者,源键,std::move(网)};
        const auto 发布=服务.语言服务.建立或取得接收语言陈述(采用,解释读据,
            当前->自然语言世界树,服务.存在服务,服务.存在概念服务,服务.词服务);
        std::printf("REL-STATEMENT-STAGE %llu publish=%u\n",static_cast<unsigned long long>(序),static_cast<unsigned>(发布.状态));
        if (发布.状态!=AS::已采用 || !发布.信息) return false;
        const auto 读回=服务.语言服务.读取正式接收统一含义(源键);
        std::printf("REL-STATEMENT-STAGE %llu readback=%u\n",static_cast<unsigned long long>(序),static_cast<unsigned>(读回.状态));
        if (读回.状态!=AS::已采用 || !读回.信息 || 读回.完整保护.empty()
            || 读回.信息->节点!=发布.信息->节点 || 读回.信息->来源!=源键
            || 读回.信息->原文材料!=消息->正文材料节点
            || 读回.信息->网!=发布.信息->网
            || 读回.信息->网.所属语言场景!=场景ID
            || 读回.信息->网.顶层项组.size()!=1
            || 读回.信息->网.顶层项组.front().表达用途!=新表达用途::陈述
            || 读回.信息->网.内容项组.size()!=1) return false;
        const auto& 项=读回.信息->网.内容项组.front();
        const auto* 叶=std::get_if<新关系含义单元>(&项.内容);
        const auto 端=叶 ? 读取二元存在关系外参(*叶) : std::nullopt;
        return 端 && 叶->定义==组成关系 && !项.原文范围组.empty()
            && (*端)[0]->节点==E && (*端)[1]->节点==声称部件;
    };
    if (!核(验证陈述("隔离陈述盖是隔离陈述杯的一个直接组成部分。",5,部)
        && 验证陈述("隔离陈述异物是隔离陈述杯的一个直接组成部分。",6,非),
        "registered statement to official language-scene use and independent readback for differing facts")) return false;
    const auto 组成后 = 服务.存在服务.读取存在直接组成保护(E);
    if (!核(组成前.状态==基础结构操作状态::已完成 && 组成后.状态==基础结构操作状态::已完成
        && !组成后.预期节点组.empty() && 组成前.组成边组==组成后.组成边组
        && std::ranges::count(组成后.组成边组,部,&基础外部关系::目标节点)==1
        && std::ranges::count(组成后.组成边组,非,&基础外部关系::目标节点)==0,
        "both claims preserved without changing formal world composition")) return false;
    std::printf("REL-STATEMENT-RESTORE B001-1 PASS id=%llu source-role-and-scene-readback world-unchanged\n",
        static_cast<unsigned long long>(陈述句型->身份.值));
    }
// C030-1 / 25093: assemble an open question from protected existing fields, not prior parse.
if (!语言定向 || 语言定向==25093u) {
    using namespace 语言场景转换内部;
    using N = 新语言知识状态;
    using I = 新指称类别;
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    const auto R = 所有者.读取首批特征取值身份().身份;
    if (!核(R && 当前->中文语言节点,"outbound C030-1 identities")) return false;
    const auto 阳 = 所有者.读取先天句型组(*R);
    const auto 句 = std::ranges::find_if(阳.句型组,[](const auto& s) {
        return s.用途 == 新表达用途::疑问 && s.待求角色位 == std::vector<std::int64_t>{2}
            && s.输入角色位 == std::vector<std::int64_t>{0,1};
    });
    if (!核(阳.状态 == RS::已读取 && !阳.读据.empty() && 句 != 阳.句型组.end()
        && 句->身份 == 稳定编码{25093}, "outbound exact registered question")) return false;
    const auto E读 = 服务.存在服务.读取存在身份保护(宿主);
    const auto 类型读 = 服务.特征服务.读取正式特征类型保护(ft);
    if (!核(E读.信息 && !E读.预期节点组.empty() && 类型读.信息 && !类型读.保护.empty()
        && 类型读.信息->完整域.材料类型 == 特征概念材料物理类型::I64标量
        && 类型读.信息->完整域.单位 == std::optional{单位}, "outbound input identity and field unit")) return false;
    const auto lang = *当前->中文语言节点;
    const auto 宿名 = 服务.词服务.建立或取得词条({lang,严格UTF8字节精确规范化合同节点,"隔离取值实物",std::nullopt});
    if (!核(宿名.词条节点 && 服务.名称关系服务.建立或取得名称关系(
        E读.信息->专属存在概念节点,*宿名.词条节点).名称关系节点, "isolated declared object name")) return false;
    const auto modeRows = 服务.语言服务.枚举全部表达模式(lang,服务.词服务,true);
    const auto mode = std::ranges::find_if(modeRows.信息组,[](const auto& a){
        return a.定义.模式标识 == "特征取值询问.准确值填项疑问词";
    });
    if (!核(modeRows.状态 == N::已完成 && mode != modeRows.信息组.end(),"outbound declared query form")) return false;
    const auto def = 服务.语言服务.获取结构概念(mode->结构概念节点);
    if (!核(def.状态 == N::已完成 && def.信息 && def.信息->定义.含义网模板,
        "outbound form independently read")) return false;
    const auto H=*装配.自我->自我存在, L=人;
    if (!核(H!=L && 服务.存在服务.读取存在身份保护(H).信息
        && 服务.存在服务.读取存在身份保护(L).信息,"known isolated question participants")) return false;
    新内容算子 问{};
    问.种类=新内容算子种类::态度;
    问.态度种类=新态度种类::询问;
    问.确认范围=新确认范围::填项内容;
    问.内容引用组={1};
    问.角色组={{"询问者",新绑定指称{I::存在,H}},{"受询者",新绑定指称{I::存在,L}}};
    const 新关系含义单元 内容{*R,{{0,新绑定指称{I::存在,宿主}},
        {1,新绑定指称{I::特征类型,ft}},{2,新疑问代词实例{0,ft,0,{}},单位}}};
    新语言含义网 网{};
    网.顶层项组={{std::nullopt,新表达用途::疑问,0}};
    网.内容项组={{0,std::move(问)},{1,内容}};
    const auto& 定义=def.信息->定义;
    const std::array 同式{正式含义模式视图{*mode,*定义.含义网模板,定义.含义角色组,false,true}};
    const auto 出槽 = [&](const 新语言结构含义角色&,const 正式成文角色材料& 材料)->std::optional<std::string>{
        const auto* 指 = std::get_if<新表达指称>(&材料);
        const auto* 绑定 = 指 ? std::get_if<新绑定指称>(指) : nullptr;
        if (!绑定) return {};
        auto id = 绑定->节点;
        if (绑定->类别 == I::存在) {
            const auto fresh=服务.存在服务.读取存在身份保护(id);
            if (!fresh.信息 || fresh.预期节点组.empty()) return {};
            id=fresh.信息->专属存在概念节点;
        } else if (绑定->类别 != I::特征类型) return {};
        const auto 名=读取概念当前名称完整(id,lang,服务.词服务,服务.名称关系服务,服务.存在概念服务,服务.特征概念服务);
        if (名.状态!=读取状态::已完成 || 名.完整普通名称材料组.size()!=1) return {};
        return 名.完整普通名称材料组.front().词条.规范化词面;
    };
    const auto 独立 = [&](std::string_view 正文) -> 正式含义文本解释结果 {
        const auto fresh=服务.语言服务.获取表达模式(mode->节点,服务.词服务);
        if (fresh.状态!=N::已完成 || !fresh.信息) return {};
        const auto sd=服务.语言服务.获取结构概念(fresh.信息->结构概念节点);
        if (sd.状态!=N::已完成 || !sd.信息 || !sd.信息->定义.含义网模板) return {};
        const auto& d=sd.信息->定义;
        const 正式含义模式视图 view{*fresh.信息,*d.含义网模板,d.含义角色组,false,true};
        return 解释正式特征取值填项(正文,view,
            [&](const 新语言结构含义角色& 角色,std::optional<std::string_view> 字,
                std::span<const 新含义原文范围>)->std::optional<正式强类型角色取材>{
                if (!字) {
                    using P=新语言知识参数角色;
                    稳定编码 party{};
                    if (角色.参数角色 == P::询求者) party = H;
                    else if (角色.参数角色 == P::受询者) party = L;
                    if (!有效(party)) return {};
                    const auto id=服务.存在服务.读取存在身份保护(party);
                    if (!id.信息 || id.预期节点组.empty()) return {};
                    return 正式强类型角色取材{C::存在,新绑定指称{I::存在,party}};
                }
                const auto W=服务.词服务.按规范化词面查询保护(lang,严格UTF8字节精确规范化合同节点,std::string(*字));
                if (!W.信息 || W.完整保护.empty()) return {};
                const auto 名=读取词条普通名称完整(W.信息->节点,lang,服务.词服务,服务.名称关系服务,
                    服务.存在概念服务,服务.特征概念服务);
                if (名.状态!=读取状态::已完成) return {};
                std::set<稳定编码> ids;
                const bool FT槽=角色.种类==K::特征类型引用;
                for(const auto& a:名.完整普通名称材料组){
                    const auto cid=a.名称关系.概念节点;
                    if (FT槽){
                        const auto ft读=服务.特征服务.读取正式特征类型保护(cid);
                        if(ft读.信息 && !ft读.保护.empty()) ids.insert(cid);
                    } else {
                        const auto c读=服务.存在概念服务.读取普通存在概念定义保护(cid);
                        if (!c读.信息 || c读.信息->种类!=存在概念种类::专属 || !c读.信息->对应存在节点) continue;
                        const auto e=服务.存在服务.读取存在身份保护(*c读.信息->对应存在节点);
                        if(e.信息 && !e.预期节点组.empty() && e.信息->专属存在概念节点==cid) ids.insert(e.信息->存在节点);
                    }
                }
                if(ids.size()!=1) return {};
                if (FT槽) return 正式强类型角色取材{C::I64标量特征类型,
                    新绑定指称{I::特征类型,*ids.begin(),{}}};
                return 正式强类型角色取材{C::存在,新绑定指称{I::存在,*ids.begin(),{}}};
            },服务.特征服务,关系,{});
    };
    const auto 成文=按正式含义模板成文并回读(网,同式,出槽,独立);
    if (!核(成文.状态==表达模式匹配状态::已完成 && !成文.正文.empty() && 成文.独立回读
        && 成文.独立回读->模式==mode->节点 && 正式含义语义等价(网,成文.独立回读->含义网),
        "outbound information-built open question independently recovered")) return false;
    const auto& rr=成文.独立回读->含义网;
    const auto p=std::ranges::find_if(rr.内容项组,[](const auto& n){return std::holds_alternative<新关系含义单元>(n.内容);});
    const auto* rl = p == rr.内容项组.end() ? nullptr : std::get_if<新关系含义单元>(&p->内容);
    const auto 外参 = rl ? 读取特征取值外参(*rl) : std::nullopt;
    if (!核(rl && rl->定义==*R && 外参 && 外参->对象->节点==宿主 && 外参->类型->节点==ft
        && 外参->值->待求单位==单位 && std::holds_alternative<新疑问代词实例>(外参->值->取值),
        "outbound independently resolved E FT and open typed V")) return false;
    const auto 用=关系.按已登记句型读取(*R,句->身份,
        {{0,外参->对象->节点},{1,统一关系正式特征类型{外参->类型->节点}}});
    if (!核(用.状态==RS::已完整枚举 && 用.候选==std::vector<统一关系参数值>{V} && !用.正式读据.empty(),
        "outbound readback invokes accepted question on original formal fields")) return false;
    std::printf("REL-LANGUAGE-OUTBOUND C030-1 PASS id=25093 from-formal-fields open-slot syntax-readback\n");
}
    // 独立入站：正式疑问的含义发表与基础读值回执分别验证。
    const auto 读入站类型名 = [&] {
        return 语言场景转换内部::读取概念当前名称完整(ft,*当前->中文语言节点,
            服务.词服务,服务.名称关系服务,服务.存在概念服务,服务.特征概念服务);
    };
    const auto 入站类型名 = 语言定向==24471u ? decltype(读入站类型名()){} : 读入站类型名();
    if (语言定向!=24471u && !核(建陈述专名(值体,"隔离取值实物") && 建陈述专名(非部分,"隔离陈述异物")
        && 入站类型名.状态==语言场景转换内部::读取状态::已完成
        && 入站类型名.完整普通名称材料组.size()==1
        && !入站类型名.完整普通名称材料组.front().词条.规范化词面.empty(),
        "inbound existing unique formal feature name")) return false;
    const auto 含类型正文 = [&](std::string_view 主体,std::string_view 余文) {
        return std::string(主体)+"的"+入站类型名.完整普通名称材料组.front().词条.规范化词面+std::string(余文);
    };
    if (!语言定向 || 语言定向==25093u) {
    const auto 验证入站查询 = [&](std::string_view 文本,std::uint64_t 序,稳定编码 预期对象,RS 预期状态) {
        using AS = 新语言含义采用状态;
        using RC = 新语言知识角色类别;
        const auto 消息 = 建消息("first",文本,序);
        if (!消息 || 消息->UTF8正文 != 文本) return false;
        const auto 角色 = 服务.语言服务.读取正式消息角色(消息->消息节点,新外设消息方向::接收);
        if (角色.状态 != 新接收指代调用状态::已完成 || !角色.信息 || !角色.信息->事实
            || !角色.信息->说话者 || !角色.信息->受话者) return false;
        const auto 标量数 = static_cast<std::uint64_t>(std::ranges::count_if(消息->UTF8正文,
            [](unsigned char 字节){return (字节 & 0xc0u) != 0x80u;}));
        const 新接收认知来源键 源键{消息->消息节点,0,标量数,{}};
        const auto 前置 = 服务.语言服务.建立或取得前置来源({源键},外设);
        const auto 语言场景 = 当前->自然语言世界树.建立或取得接收来源场景(消息->消息节点);
        if (!前置.信息 || 前置.信息->固定文本材料 != 消息->正文材料节点 || !语言场景.信息) return false;
        const auto 场景ID = 语言场景.信息->场景节点;
        std::vector<基础联合节点快照> 解释读据;
        const auto 并读据 = [&](const auto& 读据) {
            for (const auto& p:读据)
                if (std::ranges::none_of(解释读据,[&](const auto& q){return p.结构.节点.编码==q.结构.节点.编码;}))
                    解释读据.push_back(p);
        };
        const auto 查词 = 服务.语言服务.按已登记词条最长匹配(*当前->中文语言节点,消息->UTF8正文,服务.词服务);
        if (查词.状态 != 新语言查询状态::已找到) return false;
        struct 词义 {新含义原文范围 范围; std::string 文面; 新绑定指称 指称;};
        std::vector<词义> 候选词义;
        for (const auto& 片:查词.片段组) {
            if (!片.词条节点) continue;
            const auto 词 = 服务.词服务.按规范化词面查询保护(*当前->中文语言节点,
                严格UTF8字节精确规范化合同节点,片.原文);
            if (词.状态!=新词条保护状态::已读取 || !词.信息 || 词.信息->节点!=*片.词条节点) continue;
            const auto 名 = 服务.名称关系服务.读取词条名称候选保护(*片.词条节点);
            if (名.状态!=概念名称关系查询状态::已找到 || 名.完整保护.empty()) continue;
            并读据(词.完整保护); 并读据(名.完整保护);
            const 新含义原文范围 范围{static_cast<std::int64_t>(片.原文码点起点),
                static_cast<std::int64_t>(片.原文码点数量)};
            for (const auto& p:名.候选组) if (const auto* n=std::get_if<概念名称关系信息>(&p)) {
                const auto EC = 服务.存在概念服务.获取存在概念(n->概念节点);
                if (EC && EC->种类==存在概念种类::专属 && EC->对应存在节点)
                    候选词义.push_back({范围,片.原文,{新指称类别::存在,*EC->对应存在节点}});
                const auto FT保护 = 服务.特征服务.读取正式特征类型保护(n->概念节点);
                if (FT保护.状态==特征概念规则状态::已完成 && FT保护.信息 && !FT保护.保护.empty()
                    && FT保护.信息->完整域.材料类型==特征概念材料物理类型::I64标量) {
                    并读据(FT保护.保护);
                    候选词义.push_back({范围,片.原文,{新指称类别::特征类型,n->概念节点}});
                }
            }
        }
        if (!std::ranges::any_of(候选词义,[](const auto& x){return x.指称.类别==新指称类别::存在;})
            || !std::ranges::any_of(候选词义,[](const auto& x){return x.指称.类别==新指称类别::特征类型;})) return false;
        const auto 已发布模式 = 服务.语言服务.枚举全部表达模式(*当前->中文语言节点,
            服务.词服务,true,&解释读据);
        if (已发布模式.状态 != 新语言知识状态::已完成 || 解释读据.empty()) return false;
        const auto 模式 = std::ranges::find_if(已发布模式.信息组,[](const auto& x) {
            return x.定义.模式标识=="特征取值询问.准确值填项疑问词";
        });
        if (模式==已发布模式.信息组.end()) return false;
        const auto 结构=服务.语言服务.获取结构概念(模式->结构概念节点);
        if (结构.状态!=新语言知识状态::已完成 || !结构.信息
            || !结构.信息->定义.含义网模板 || 结构.完整保护.empty()) return false;
        并读据(结构.完整保护);
        const 正式含义模式视图 视图{*模式,*结构.信息->定义.含义网模板,结构.信息->定义.含义角色组,false,true};
        const auto 对应=投影正式句式句型对应(视图,所有者);
        if (对应.状态!=RS::已读取 || 对应.项组.size()!=1 || 对应.句型读据.empty()) return false;
        const auto& 槽=对应.项组.front();
        const auto C030=所有者.按底册编号读取关系定义("C030-1");
        if (C030.状态!=RS::已读取 || C030.闭包.empty() || 槽.用途!=新表达用途::疑问 || 槽.句型 != 稳定编码{25093}
            || std::ranges::find(C030.闭包,槽.关系,&统一关系定义项::身份)==C030.闭包.end()) return false;
        const auto 句型组=所有者.读取先天句型组(槽.关系);
        const auto 句型=std::ranges::find_if(句型组.句型组,[&](const auto& x){return x.身份==槽.句型;});
        if (句型组.状态!=RS::已读取 || 句型==句型组.句型组.end()
            || 句型->输入角色位!=std::vector<std::int64_t>{0,1}
            || 句型->待求角色位!=std::vector<std::int64_t>{2}) return false;
        并读据(对应.句型读据);
        const auto 取材=[&](const 新语言结构含义角色& 声明,std::optional<std::string_view> 词面,
            std::span<const 新含义原文范围> 范围) -> std::optional<正式强类型角色取材> {
            using PR = 新语言知识参数角色;
            if (!词面) {
                if (声明.参数角色==PR::询求者) return 正式强类型角色取材{RC::存在,
                    新绑定指称{新指称类别::存在,*角色.信息->说话者},{}};
                if (声明.参数角色==PR::受询者) return 正式强类型角色取材{RC::存在,
                    新绑定指称{新指称类别::存在,*角色.信息->受话者},{}};
                return {};
            }
            if (范围.size()!=1) return {};
            const bool 是FT=声明.参数角色==PR::特征类型;
            const auto 类型=是FT ? 新指称类别::特征类型 : 新指称类别::存在;
            std::optional<新绑定指称> 唯一;
            for (const auto& x:候选词义) if (x.范围==范围.front() && x.文面==*词面 && x.指称.类别==类型) {
                if (唯一 && *唯一!=x.指称) return {};
                唯一=x.指称;
            }
            if (!唯一) return {};
            return 正式强类型角色取材{是FT ? RC::I64标量特征类型 : RC::存在,*唯一,{范围.front()}};
        };
        const auto 解释=解释正式特征取值填项(消息->UTF8正文,视图,取材,服务.特征服务,关系,场景ID,{},0,true);
        std::printf("REL-INBOUND-STAGE %llu interpret=%u count=%zu\n",static_cast<unsigned long long>(序),static_cast<unsigned>(解释.状态),解释.候选组.size());
        if (解释.状态!=表达模式匹配状态::已完成 || 解释.候选组.size()!=1) return false;
        const auto& 候选=解释.候选组.front();
        if (候选.模式!=模式->节点 || 候选.关系读据.empty()) return false;
        并读据(候选.关系读据);
        const auto 关系项=std::ranges::find(候选.含义网.内容项组,槽.内容编号,&新含义内容项::编号);
        const auto* 叶=关系项==候选.含义网.内容项组.end() ? nullptr : std::get_if<新关系含义单元>(&关系项->内容);
        const auto 外参=叶 ? 读取特征取值外参(*叶) : std::nullopt;
        const auto* 待求=外参 ? std::get_if<新疑问代词实例>(&外参->值->取值) : nullptr;
        if (!外参 || !待求 || 叶->定义!=槽.关系 || 外参->对象->节点!=预期对象 || 外参->类型->节点!=ft
            || 待求->待求类型概念!=ft || 外参->值->待求单位!=单位 || 关系项->原文范围组.empty()) return false;
        const auto 回执=关系.按已登记句型读取(槽.关系,槽.句型,{{0,外参->对象->节点},
            {1,统一关系正式特征类型{外参->类型->节点}}});
        if (回执.状态!=预期状态 || !回执.已核使用 || 回执.已核使用->定义!=槽.关系
            || 回执.正式读据.empty() || (预期状态==RS::已完整枚举
                ? (回执.候选.size()!=1 || 回执.候选.front()!=统一关系参数值{V}) : !回执.候选.empty())) return false;
        auto 网 = 候选.含义网;
        const auto 根 = std::ranges::find(网.内容项组,网.顶层项组.front().内容引用,&新含义内容项::编号);
        if (根 == 网.内容项组.end() || !根->所用知识组.empty()) return false;
        根->所用知识组.push_back(候选.模式);
        const 新接收统一含义 采用{{},*当前->中文语言节点,消息->正文材料节点,
            *角色.信息->说话者,*角色.信息->受话者,源键,std::move(网)};
        const auto 发布=服务.语言服务.建立或取得接收语言疑问(采用,解释读据,
            当前->自然语言世界树,服务.存在服务,服务.存在概念服务,服务.词服务);
        std::printf("REL-INBOUND-STAGE %llu publish=%u\n",static_cast<unsigned long long>(序),static_cast<unsigned>(发布.状态));
        if (发布.状态!=AS::已采用 || !发布.信息) return false;
        const auto 读回=服务.语言服务.读取正式接收统一含义(源键);
        if (读回.状态!=AS::已采用 || !读回.信息 || 读回.完整保护.empty()
            || 读回.信息->节点!=发布.信息->节点 || 读回.信息->原文材料!=消息->正文材料节点
            || 读回.信息->来源!=源键 || 读回.信息->网!=发布.信息->网
            || 读回.信息->网.所属语言场景!=场景ID || 读回.信息->网.顶层项组.size()!=1
            || 读回.信息->网.顶层项组.front().表达用途!=新表达用途::疑问) return false;
        const auto 复读=std::ranges::find(读回.信息->网.内容项组,槽.内容编号,&新含义内容项::编号);
        const auto* 复读叶=复读==读回.信息->网.内容项组.end() ? nullptr : std::get_if<新关系含义单元>(&复读->内容);
        const auto 复读外参=复读叶 ? 读取特征取值外参(*复读叶) : std::nullopt;
        return 复读外参 && 复读叶->定义==槽.关系
            && 复读外参->对象->节点==预期对象 && 复读外参->类型->节点==ft
            && std::holds_alternative<新疑问代词实例>(复读外参->值->取值);
    };
    if (!定向有源需求准备) {
        if (!核(验证入站查询(含类型正文("隔离取值实物","是多少？"),7,宿主,RS::已完整枚举)
            && 验证入站查询(含类型正文("隔离陈述异物","是多少？"),8,非,RS::当前值未知),
            "registered query from real text; known/unknown; independent question readback")) return false;
        std::printf("REL-LANGUAGE-INBOUND C030-1 PASS id=25093 known=23 unknown=current-value query-readback=2\n");
    }
    // 通过正式接收调度入口验证生产路径，不直接调用解释器、关系读取或语言发表。
    constexpr std::string_view 生产会话="isolated-relation-production-inbound", 生产窗口="inbound-only";
    const auto 生产窗口定位=外设.建立或取得对话框场景(生产会话,生产窗口);
    const auto 生产确认=外设.明确确认本次网页交互(生产会话,生产窗口);
    const auto 生产来源=外设.读取已确认临时场景来源(生产会话,生产窗口);
    if (!核(生产窗口定位.定位 && 生产确认.状态==新外设事实状态::已完成
        && 生产来源.确认.场景 && 生产来源.确认.窗口 && 生产来源.确认.确认
        && 生产来源.本窗外设对端,"production inbound actual window and confirmation")) return false;
    const auto 生产临时=当前->世界树.采用已确认临时交互场景({*生产来源.确认.场景,
        *生产来源.确认.窗口,*生产来源.确认.确认,*生产来源.本窗外设对端});
    if (!核(生产临时.状态==新场景范围成员读取状态::已完成 && 生产临时.信息
        && 生产临时.信息->自我==*装配.自我->自我存在,"production inbound adopted window")) return false;
    当前->接收认知.装配本窗认知(当前->世界树);
    const auto 生产语境=当前->接收认知.登记会话语境({std::string(生产会话),std::nullopt,
        *装配.世界树->世界树根场景,*当前->中文语言节点,*装配.自我->自我存在});
    if (!核(生产语境==接收认知语境接纳状态::已登记,"production inbound registered scope")) return false;
    const auto 正式查询定义=所有者.按底册编号读取关系定义("C030-1");
    if (!核(正式查询定义.状态==RS::已读取,"production inbound expected definition")) return false;
    const auto 验生产入站=[&](std::string_view 文本,std::uint64_t 序,稳定编码 预期节点,std::string_view 回执) {
        const auto 采样=std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        if (外设.更新接收(*生产窗口定位.定位,序,文本,{新状态时间语义::实例绝对UTC,采样+1'000'000})
            !=新外设事实状态::已完成) return false;
        const auto M=外设.查找消息({std::string(生产会话),std::string(生产窗口),新外设消息方向::接收,序});
        if (!M || M->UTF8正文!=文本) return false;
        const auto 观察=当前->接收认知.推进一次({});
        if (!观察 || 观察->M!=M->消息节点 || 观察->阶段!=接收需求认知阶段::已保存场景信息
            || !观察->U || 观察->D || 观察->原因.find(回执)==std::string::npos) {
            if (观察) std::printf("REL-LANGUAGE-PRODUCTION-INBOUND C030-1 PENDING phase=%u reason=%s\n",
                static_cast<unsigned>(观察->阶段),观察->原因.c_str());
            return false;
        }
        const auto N=static_cast<std::uint64_t>(std::ranges::count_if(M->UTF8正文,
            [](unsigned char c){return (c&0xc0u)!=0x80u;}));
        const auto 复查=服务.语言服务.读取正式接收统一含义({M->消息节点,0,N,{}});
        if (复查.状态!=新语言含义采用状态::已采用 || !复查.信息 || 复查.完整保护.empty()
            || 复查.信息->节点!=*观察->U || 复查.信息->原文材料!=M->正文材料节点
            || 复查.信息->网.顶层项组.size()!=1
            || 复查.信息->网.顶层项组.front().表达用途!=新表达用途::疑问) return false;
        const auto& 项=复查.信息->网.内容项组;
        const auto 叶=std::ranges::find_if(项,[](const auto& x) {
            return std::holds_alternative<新关系含义单元>(x.内容);
        });
        const auto* R=叶==项.end() ? nullptr : std::get_if<新关系含义单元>(&叶->内容);
        const auto 参数=R ? 读取特征取值外参(*R) : std::nullopt;
        return 参数 && std::ranges::find(正式查询定义.闭包,R->定义,&统一关系定义项::身份)!=正式查询定义.闭包.end()
            && 参数->对象->节点==预期节点 && 参数->类型->节点==ft && 参数->值->待求单位==单位
            && std::holds_alternative<新疑问代词实例>(参数->值->取值);
    };
    const auto 已知所求回执="已取得受保护的待求项：I64=23；单位="+std::to_string(单位.值);
    const bool 生产已知=验生产入站(含类型正文("隔离取值实物","是多少？"),1,宿主,已知所求回执);
    const bool 生产未知=生产已知 && 验生产入站(含类型正文("隔离陈述异物","是多少？"),2,非,"当前值未知");
    当前->接收认知.封存会话(生产会话);
    if (!核(生产已知 && 生产未知,"production receipt known/unknown plus independent retained question")) return false;
    std::printf("REL-LANGUAGE-PRODUCTION-INBOUND C030-1 PASS known=23 unknown=current-value ready=2\n");
    if (语言定向==25093u) return 定向成功();
    }
    // C030-1：用正式陈述独立复读主张，不从正式现值填入陈述槽。
    const auto 取值陈述语言=*当前->中文语言节点;
    if ((!语言定向 || 语言定向==25091u || 语言定向==25094u)
        && !核(服务.语言服务.选取计量名称(取值陈述语言,单位).匹配节点.has_value(),"C030 unit name"))return false;
    if (!语言定向) {
    稳定编码 取值陈述身份{},取值关系身份{};
    const auto 验证取值陈述 = [&](std::string_view 文本,std::uint64_t 序,std::int64_t 声称值) {
        using AS = 新语言含义采用状态;
        using RC = 新语言知识角色类别;
        const auto 消息 = 建消息("first",文本,序);
        if (!消息 || 消息->UTF8正文 != 文本) return false;
        const auto 角色 = 服务.语言服务.读取正式消息角色(消息->消息节点,新外设消息方向::接收);
        if (角色.状态 != 新接收指代调用状态::已完成 || !角色.信息 || !角色.信息->事实
            || !角色.信息->说话者 || !角色.信息->受话者) return false;
        const auto 标量数 = static_cast<std::uint64_t>(std::ranges::count_if(消息->UTF8正文,
            [](unsigned char 字节){return (字节 & 0xc0u) != 0x80u;}));
        const 新接收认知来源键 源键{消息->消息节点,0,标量数,{}};
        const auto 前置 = 服务.语言服务.建立或取得前置来源({源键},外设);
        const auto 语言场景 = 当前->自然语言世界树.建立或取得接收来源场景(消息->消息节点);
        if (!前置.信息 || 前置.信息->固定文本材料 != 消息->正文材料节点 || !语言场景.信息) return false;
        const auto 场景ID = 语言场景.信息->场景节点;
        std::vector<基础联合节点快照> 解释读据;
        const auto 并读据 = [&](const auto& 读据) {
            for (const auto& p:读据)
                if (std::ranges::none_of(解释读据,[&](const auto& q){return p.结构.节点.编码==q.结构.节点.编码;}))
                    解释读据.push_back(p);
        };
        std::vector<基础联合节点快照> 模式全集保护;
        const auto 查词 = 服务.语言服务.按已登记词条最长匹配(*当前->中文语言节点,消息->UTF8正文,服务.词服务);
        if (查词.状态 != 新语言查询状态::已找到) return false;
        struct 词义 {新含义原文范围 范围; std::string 文面; 新绑定指称 指称;};
        std::vector<词义> 候选词义;
        for (const auto& 片:查词.片段组) {
            if (!片.词条节点) continue;
            const auto 词 = 服务.词服务.按规范化词面查询保护(*当前->中文语言节点,
                严格UTF8字节精确规范化合同节点,片.原文);
            if (词.状态!=新词条保护状态::已读取 || !词.信息 || 词.信息->节点!=*片.词条节点) continue;
            const auto 名 = 服务.名称关系服务.读取词条名称候选保护(*片.词条节点);
            if (名.状态!=概念名称关系查询状态::已找到 || 名.完整保护.empty()) continue;
            并读据(词.完整保护); 并读据(名.完整保护);
            const 新含义原文范围 范围{static_cast<std::int64_t>(片.原文码点起点),
                static_cast<std::int64_t>(片.原文码点数量)};
            for (const auto& p:名.候选组) if (const auto* n=std::get_if<概念名称关系信息>(&p)) {
                const auto EC = 服务.存在概念服务.获取存在概念(n->概念节点);
                if (EC && EC->种类==存在概念种类::专属 && EC->对应存在节点)
                    候选词义.push_back({范围,片.原文,{新指称类别::存在,*EC->对应存在节点}});
                const auto FT保护 = 服务.特征服务.读取正式特征类型保护(n->概念节点);
                if (FT保护.状态==特征概念规则状态::已完成 && FT保护.信息 && !FT保护.保护.empty()
                    && FT保护.信息->完整域.材料类型==特征概念材料物理类型::I64标量) {
                    并读据(FT保护.保护);
                    候选词义.push_back({范围,片.原文,{新指称类别::特征类型,n->概念节点}});
                }
            }
        }
        const auto 已发布模式 = 服务.语言服务.枚举全部表达模式(*当前->中文语言节点,
            服务.词服务,true,&模式全集保护);
        if (已发布模式.状态 != 新语言知识状态::已完成 || 模式全集保护.empty()) return false;
        并读据(模式全集保护);
        const auto 模式 = std::ranges::find_if(已发布模式.信息组,[](const auto& x) {
            return x.定义.模式标识=="特征取值.准确值陈述";
        });
        if (模式==已发布模式.信息组.end()) return false;
        const auto 结构=服务.语言服务.获取结构概念(模式->结构概念节点);
        if (结构.状态!=新语言知识状态::已完成 || !结构.信息
            || !结构.信息->定义.含义网模板 || 结构.完整保护.empty()) return false;
        并读据(结构.完整保护);
        const auto 详细模式=服务.语言服务.获取表达模式(模式->节点,服务.词服务);
        if (详细模式.状态!=新语言知识状态::已完成 || !详细模式.信息 || 详细模式.完整保护.empty()) return false;
        并读据(详细模式.完整保护);
        const std::array<正式含义模式视图,1> 视图{{{*详细模式.信息,
            *结构.信息->定义.含义网模板,结构.信息->定义.含义角色组,false,true}}};
        const auto 对应=投影正式句式句型对应(视图.front(),所有者);
        if (对应.状态!=RS::已读取 || 对应.项组.size()!=1 || 对应.句型读据.empty()) return false;
        const auto& 槽=对应.项组.front();
        const auto C030=所有者.按底册编号读取关系定义("C030-1");
        if (C030.状态!=RS::已读取 || C030.闭包.empty() || 槽.用途!=新表达用途::陈述
            || std::ranges::find(C030.闭包,槽.关系,&统一关系定义项::身份)==C030.闭包.end()) return false;
        const auto 句型组=所有者.读取先天句型组(槽.关系);
        const auto 句型=std::ranges::find_if(句型组.句型组,[&](const auto& x){return x.身份==槽.句型;});
        if (句型组.状态!=RS::已读取 || 句型==句型组.句型组.end()
            || 句型->输入角色位!=std::vector<std::int64_t>{0,1,2} || !句型->待求角色位.empty()) return false;
        并读据(对应.句型读据);
        std::optional<稳定编码> 从原文正式确认FT;
        for (const auto& x : 候选词义) if (x.指称.类别==新指称类别::特征类型) {
            if (从原文正式确认FT && *从原文正式确认FT!=x.指称.节点) return false;
            从原文正式确认FT=x.指称.节点;
        }
        if (!从原文正式确认FT) return false;
        const auto 取材=[&](const 新语言结构含义角色& 声明,std::optional<std::string_view> 词面,
            std::span<const 新含义原文范围> 范围) -> std::optional<正式强类型角色取材> {
            using PR = 新语言知识参数角色;
            if (!词面 || 范围.size()!=1) return {};
            if (声明.参数角色==PR::特征值) {
                const auto 值=服务.语言服务.读取显式带单位I64(*当前->中文语言节点,*词面,服务.词服务);
                if (值.状态!=新语言分界工程状态::已完成 || !值.信息 || 值.信息->保护.empty()) return {};
                并读据(值.信息->保护);
                return 正式强类型角色取材{RC::I64标量,新类型化表达值{
                    *从原文正式确认FT,值.信息->单位,值.信息->值},{范围.front()}};
            }
            const bool 是FT=声明.参数角色==PR::特征类型;
            if (!是FT && 声明.参数角色!=PR::主体) return {};
            const auto 类型=是FT ? 新指称类别::特征类型 : 新指称类别::存在;
            std::optional<新绑定指称> 唯一;
            for (const auto& x:候选词义) if (x.范围==范围.front() && x.文面==*词面 && x.指称.类别==类型) {
                if (唯一 && *唯一!=x.指称) return {};
                唯一=x.指称;
            }
            if (!唯一) return {};
            return 正式强类型角色取材{是FT ? RC::I64标量特征类型 : RC::存在,*唯一,{范围.front()}};
        };
        const auto 解释=解释正式含义网文本(消息->UTF8正文,视图,取材,场景ID,&关系,{},0,true);
        std::printf("REL-STATEMENT-VALUE-STAGE %llu interpret=%u count=%zu\n",
            static_cast<unsigned long long>(序),static_cast<unsigned>(解释.状态),解释.候选组.size());
        if (解释.状态!=表达模式匹配状态::已完成 || 解释.候选组.size()!=1) return false;
        const auto& 候选=解释.候选组.front();
        if (候选.模式!=模式->节点 || 候选.关系读据.empty()) return false;
        并读据(候选.关系读据);
        const auto 已登记=关系.核验已登记陈述外参(槽.关系,句型->身份,{{0,宿主},
            {1,统一关系正式特征类型{ft}},{2,统一关系带单位I64{声称值,单位}}});
        if (已登记.状态!=RS::已读取 || !已登记.使用 || 已登记.正式读据.empty()) return false;
        并读据(已登记.正式读据);
        auto 网=候选.含义网;
        if (网.顶层项组.size()!=1) return false;
        const auto 根=std::ranges::find(网.内容项组,网.顶层项组.front().内容引用,&新含义内容项::编号);
        if (根==网.内容项组.end()) return false;
        根->所用知识组.push_back(候选.模式);
        const 新接收统一含义 采用{{},*当前->中文语言节点,消息->正文材料节点,
            *角色.信息->说话者,*角色.信息->受话者,源键,std::move(网)};
        const auto 发布=服务.语言服务.建立或取得接收语言陈述(采用,解释读据,
            当前->自然语言世界树,服务.存在服务,服务.存在概念服务,服务.词服务);
        const auto 读回=服务.语言服务.读取正式接收统一含义(源键);
        std::printf("REL-STATEMENT-VALUE-STAGE %llu publish=%u readback=%u\n",
            static_cast<unsigned long long>(序),static_cast<unsigned>(发布.状态),static_cast<unsigned>(读回.状态));
        if (发布.状态!=AS::已采用 || !发布.信息 || 读回.状态!=AS::已采用 || !读回.信息
            || 读回.完整保护.empty() || 读回.信息->节点!=发布.信息->节点
            || 读回.信息->来源!=源键 || 读回.信息->原文材料!=消息->正文材料节点
            || 读回.信息->网!=发布.信息->网 || 读回.信息->网.所属语言场景!=场景ID
            || 读回.信息->网.顶层项组.size()!=1
            || 读回.信息->网.顶层项组.front().表达用途!=新表达用途::陈述
            || 读回.信息->网.内容项组.size()!=1) return false;
        const auto& 项=读回.信息->网.内容项组.front();
        const auto* 叶=std::get_if<新关系含义单元>(&项.内容);
        const auto 外参=叶 ? 读取特征取值外参(*叶) : std::nullopt;
        const auto* 材料=外参 ? std::get_if<新类型化表达值>(&外参->值->取值) : nullptr;
        const auto* 值=材料 ? std::get_if<std::int64_t>(&材料->准确值) : nullptr;
        if (!外参 || !值 || *值!=声称值 || 材料->单位!=单位 || 叶->定义!=槽.关系
            || 外参->对象->节点!=宿主 || 外参->类型->节点!=ft || 项.原文范围组.size()!=3) return false;
        取值陈述身份=句型->身份;
        取值关系身份=槽.关系;
        return true;
    };
    if (!核(验证取值陈述(含类型正文("隔离取值实物","是23摄氏度。"),9,23)
        && 验证取值陈述(含类型正文("隔离取值实物","是24摄氏度。"),10,24),
        "C030 registered statement publishes and independently preserves both stated values")) return false;
    const auto 取值后=关系.按已登记句型读取(取值关系身份,稳定编码{25093},
        {{0,宿主},{1,统一关系正式特征类型{ft}}});
    if (!核(取值后.状态==RS::已完整枚举 && 取值后.候选==std::vector<统一关系参数值>{V}
        && !取值后.正式读据.empty(),"C030 claim content did not overwrite the real 23 value")) return false;
    std::printf("REL-STATEMENT-RESTORE C030-1 PASS id=%llu claimed=23,24 world=23 independently-read-back\n",
        static_cast<unsigned long long>(取值陈述身份.值));
    }
    if (!语言定向 || 语言定向==25091u) {
    // 隔离核对关系真值问的正式发表、源键读回和独立成文。
    const auto 验证真值问 = [&](std::string_view 文本, std::uint64_t 序, 稳定编码 预期对象,
        std::int64_t 声称值, RS 预期状态) -> bool {
        using AS = 新语言含义采用状态;
        using RC = 新语言知识角色类别;
        using 语言场景转换内部::读取概念当前名称完整;
        using 语言场景转换内部::读取状态;
        const auto 消息 = 建消息("first",文本,序);
        if (!消息 || 消息->UTF8正文 != 文本) return false;
        const auto 角色 = 服务.语言服务.读取正式消息角色(消息->消息节点,新外设消息方向::接收);
        if (角色.状态 != 新接收指代调用状态::已完成 || !角色.信息 || !角色.信息->事实
            || !角色.信息->说话者 || !角色.信息->受话者) return false;
        const auto 标量数 = static_cast<std::uint64_t>(std::ranges::count_if(消息->UTF8正文,
            [](unsigned char 字节){return (字节 & 0xc0u) != 0x80u;}));
        const 新接收认知来源键 源键{消息->消息节点,0,标量数,{}};
        const auto 前置 = 服务.语言服务.建立或取得前置来源({源键},外设);
        const auto 语言场景 = 当前->自然语言世界树.建立或取得接收来源场景(消息->消息节点);
        if (!前置.信息 || 前置.信息->固定文本材料 != 消息->正文材料节点 || !语言场景.信息) return false;
        const auto 场景ID = 语言场景.信息->场景节点;
        std::vector<基础联合节点快照> 解释读据;
        const auto 并读据 = [&](const auto& 读据) {
            for (const auto& p:读据)
                if (std::ranges::none_of(解释读据,[&](const auto& q){return p.结构.节点.编码==q.结构.节点.编码;}))
                    解释读据.push_back(p);
        };
        std::vector<基础联合节点快照> 模式全集保护;
        const auto 已发布模式 = 服务.语言服务.枚举全部表达模式(*当前->中文语言节点,
            服务.词服务,true,&模式全集保护);
        if (已发布模式.状态 != 新语言知识状态::已完成 || 模式全集保护.empty()) return false;
        并读据(模式全集保护);
        const auto 模式 = std::ranges::find_if(已发布模式.信息组,[](const auto& x) {
            return x.定义.模式标识=="特征取值询问.准确值是非";
        });
        if (模式==已发布模式.信息组.end()) return false;
        const auto 结构=服务.语言服务.获取结构概念(模式->结构概念节点);
        if (结构.状态!=新语言知识状态::已完成 || !结构.信息
            || !结构.信息->定义.含义网模板 || 结构.完整保护.empty()) return false;
        并读据(结构.完整保护);
        const auto 详细模式=服务.语言服务.获取表达模式(模式->节点,服务.词服务);
        if (详细模式.状态!=新语言知识状态::已完成 || !详细模式.信息 || 详细模式.完整保护.empty()) return false;
        并读据(详细模式.完整保护);
        const std::array<正式含义模式视图,1> 视图{{{*详细模式.信息,
            *结构.信息->定义.含义网模板,结构.信息->定义.含义角色组,false,true}}};
        const auto 对应=投影正式句式句型对应(视图.front(),所有者);
        if (对应.状态!=RS::已读取 || 对应.项组.size()!=1 || 对应.句型读据.empty()) return false;
        const auto& 槽=对应.项组.front();
        const auto C030=所有者.按底册编号读取关系定义("C030-1");
        if (C030.状态!=RS::已读取 || C030.闭包.empty() || 槽.用途!=新表达用途::疑问 || 槽.句型!=稳定编码{25091}
            || 槽.内容编号!=1 || 槽.有序路径!=std::vector<std::size_t>{0,0}
            || std::ranges::find(C030.闭包,槽.关系,&统一关系定义项::身份)==C030.闭包.end()) return false;
        const auto 句型组=所有者.读取先天句型组(槽.关系);
        const auto 句型=std::ranges::find_if(句型组.句型组,[&](const auto& x){return x.身份==槽.句型;});
        if (句型组.状态!=RS::已读取 || 句型==句型组.句型组.end()
            || 句型->输入角色位!=std::vector<std::int64_t>{0,1,2} || !句型->待求角色位.empty()) return false;
        并读据(对应.句型读据);
        const auto lang=*当前->中文语言节点;
        const auto 独立重解=[&](std::string_view 输入)->正式含义文本解释结果 {
        const auto 查词 = 服务.语言服务.按已登记词条最长匹配(*当前->中文语言节点,std::string(输入),服务.词服务);
        if (查词.状态 != 新语言查询状态::已找到) return {};
        struct 词义 {新含义原文范围 范围; std::string 文面; 新绑定指称 指称;};
        std::vector<词义> 候选词义;
        for (const auto& 片:查词.片段组) {
            if (!片.词条节点) continue;
            const auto 词 = 服务.词服务.按规范化词面查询保护(*当前->中文语言节点,
                严格UTF8字节精确规范化合同节点,片.原文);
            if (词.状态!=新词条保护状态::已读取 || !词.信息 || 词.信息->节点!=*片.词条节点) continue;
            const auto 名 = 服务.名称关系服务.读取词条名称候选保护(*片.词条节点);
            if (名.状态!=概念名称关系查询状态::已找到 || 名.完整保护.empty()) continue;
            并读据(词.完整保护); 并读据(名.完整保护);
            const 新含义原文范围 范围{static_cast<std::int64_t>(片.原文码点起点),
                static_cast<std::int64_t>(片.原文码点数量)};
            for (const auto& p:名.候选组) if (const auto* n=std::get_if<概念名称关系信息>(&p)) {
                const auto EC = 服务.存在概念服务.获取存在概念(n->概念节点);
                if (EC && EC->种类==存在概念种类::专属 && EC->对应存在节点)
                    候选词义.push_back({范围,片.原文,{新指称类别::存在,*EC->对应存在节点}});
                const auto FT保护 = 服务.特征服务.读取正式特征类型保护(n->概念节点);
                if (FT保护.状态==特征概念规则状态::已完成 && FT保护.信息 && !FT保护.保护.empty()
                    && FT保护.信息->完整域.材料类型==特征概念材料物理类型::I64标量) {
                    并读据(FT保护.保护);
                    候选词义.push_back({范围,片.原文,{新指称类别::特征类型,n->概念节点}});
                }
            }
        }

            const auto fresh=服务.语言服务.获取表达模式(模式->节点,服务.词服务);
            if (fresh.状态!=新语言知识状态::已完成 || !fresh.信息 || fresh.完整保护.empty()) return {};
            并读据(fresh.完整保护);
            const auto sd=服务.语言服务.获取结构概念(fresh.信息->结构概念节点);
            if (sd.状态!=新语言知识状态::已完成 || !sd.信息 || !sd.信息->定义.含义网模板
                || sd.完整保护.empty()) return {};
            并读据(sd.完整保护);
            const auto& d=sd.信息->定义;
            const std::array<正式含义模式视图,1> fresh视图{{{*fresh.信息,*d.含义网模板,d.含义角色组,false,true}}};
            const auto m=匹配正式表达模式(输入,*fresh.信息,true);
            if (m.状态!=表达模式匹配状态::已完成 || m.候选组.size()!=1) return {};
            const auto& 文面=m.候选组.front();
            const auto 角色字面=绑定正式模式局部角色(fresh.信息->定义,文面.材料);
            if (!角色字面) return {};
            using PR=新语言知识参数角色;
            const auto 读角色位=[&](PR 参数)->std::optional<std::pair<std::string_view,新含义原文范围>> {
                const auto 声明=std::ranges::find(d.含义角色组,参数,&新语言结构含义角色::参数角色);
                if (声明==d.含义角色组.end()) return {};
                const auto 字=角色字面->find(声明->局部编号);
                if (字==角色字面->end()) return {};
                const auto& 模式定义=fresh.信息->定义;
                std::optional<新含义原文范围> 唯一区域;
                const auto 字符数=[](std::string_view v) {
                    return static_cast<std::int64_t>(std::ranges::count_if(v,
                        [](unsigned char b){return (b&0xc0u)!=0x80u;}));
                };
                for (const auto& 出现 : 文面.出现组) {
                    const auto& 项=模式定义.组成项组.at(出现.模式项);
                    const auto 映射=std::ranges::find(模式定义.映射组,项.槽位字母,&新语言槽位含义映射::槽位字母);
                    if (映射==模式定义.映射组.end() || 映射->含义角色局部编号!=声明->局部编号) continue;
                    if (唯一区域 || 输入.substr(出现.字节起点,出现.字节长度)!=字->second) return {};
                    唯一区域=新含义原文范围{字符数(输入.substr(0,出现.字节起点)),
                        字符数(输入.substr(出现.字节起点,出现.字节长度))};
                }
                if (!唯一区域) return {};
                return std::pair{字->second,*唯一区域};
            };
            const auto C位=读角色位(PR::特征类型), V位=读角色位(PR::特征值);
            if (!C位 || !V位) return {};
            const auto 读绑定=[&](std::string_view 字,const 新含义原文范围& 范围,新指称类别 类型)
                ->std::optional<新绑定指称>{
                std::optional<新绑定指称> 唯一;
                for (const auto& x:候选词义) if (x.范围==范围 && x.文面==字 && x.指称.类别==类型) {
                    if (唯一 && *唯一!=x.指称) return {};
                    唯一=x.指称;
                }
                return 唯一;
            };
            const auto 本次类型=读绑定(C位->first,C位->second,新指称类别::特征类型);
            if (!本次类型) return {};
            const auto 取材=[&](const 新语言结构含义角色& 声明,std::optional<std::string_view> 词面,
                std::span<const 新含义原文范围> 范围)->std::optional<正式强类型角色取材>{
                if (!词面 && 范围.empty()) {
                    if (声明.参数角色==PR::询求者) return 正式强类型角色取材{RC::存在,
                        新绑定指称{新指称类别::存在,*角色.信息->说话者},{}};
                    if (声明.参数角色==PR::受询者) return 正式强类型角色取材{RC::存在,
                        新绑定指称{新指称类别::存在,*角色.信息->受话者},{}};
                    return {};
                }
                if (!词面 || 范围.size()!=1) return {};
                if (声明.参数角色==PR::特征值) {
                    if (*词面!=V位->first || 范围.front()!=V位->second) return {};
                    const auto 值=服务.语言服务.读取显式带单位I64(lang,*词面,服务.词服务);
                    if (值.状态!=新语言分界工程状态::已完成 || !值.信息 || 值.信息->保护.empty()) return {};
                    并读据(值.信息->保护);
                    return 正式强类型角色取材{RC::I64标量,新类型化表达值{
                        本次类型->节点,值.信息->单位,值.信息->值},{范围.front()}};
                }
                if (声明.参数角色==PR::特征类型) {
                    if (*词面!=C位->first || 范围.front()!=C位->second) return {};
                    return 正式强类型角色取材{RC::正式特征类型,*本次类型,{范围.front()}};
                }
                if (声明.参数角色!=PR::主体) return {};
                const auto 对象=读绑定(*词面,范围.front(),新指称类别::存在);
                if (!对象) return {};
                return 正式强类型角色取材{RC::存在,*对象,{范围.front()}};
            };
            return 解释正式含义网文本(输入,fresh视图,取材,场景ID,&关系,{},0,true);
        };
        const auto 复核真值网=[&](const 新语言含义网& 网)->bool {
            if (网.顶层项组.size()!=1 || 网.顶层项组.front().表达用途!=新表达用途::疑问
                || 网.所属语言场景!=场景ID || 网.内容项组.size()!=2) return false;
            const auto 根=std::ranges::find(网.内容项组,网.顶层项组.front().内容引用,&新含义内容项::编号);
            const auto* 问=根==网.内容项组.end() ? nullptr : std::get_if<新内容算子>(&根->内容);
            if (!问 || 问->种类!=新内容算子种类::态度 || 问->态度种类!=新态度种类::询问
                || 问->确认范围!=新确认范围::真值 || 问->内容引用组.size()!=1) return false;
            const auto 叶=std::ranges::find(网.内容项组,问->内容引用组.front(),&新含义内容项::编号);
            const auto* 命题=叶==网.内容项组.end() ? nullptr : std::get_if<新关系含义单元>(&叶->内容);
            const auto 外参=命题 ? 读取特征取值外参(*命题) : std::nullopt;
            const auto* 真值对象=外参 ? std::get_if<新类型化表达值>(&外参->值->取值) : nullptr;
            const auto* 整数=真值对象 ? std::get_if<std::int64_t>(&真值对象->准确值) : nullptr;
            if (!整数 || *整数!=声称值 || 真值对象->单位!=单位 || 真值对象->类型!=ft
                || 命题->定义!=槽.关系 || 外参->对象->节点!=预期对象
                || 外参->类型->节点!=真值对象->类型 || 有效(外参->值->待求单位)
                || 叶->原文范围组.size()!=3) return false;
            const auto 回执=关系.按已登记句型读取(槽.关系,槽.句型,{{0,外参->对象->节点},
                {1,统一关系正式特征类型{外参->类型->节点}},
                {2,统一关系带单位I64{*整数,真值对象->单位}}});
            return 回执.状态==预期状态 && 回执.已核使用 && 回执.已核使用->定义==槽.关系
                && !回执.正式读据.empty();
        };
        const auto 入站=独立重解(消息->UTF8正文);
        std::printf("REL-LANGUAGE-POLAR-STAGE %llu interpret=%u count=%zu\n",
            static_cast<unsigned long long>(序),static_cast<unsigned>(入站.状态),入站.候选组.size());
        if (入站.状态!=表达模式匹配状态::已完成 || 入站.候选组.size()!=1) return false;
        const auto& 入选=入站.候选组.front();
        if (入选.模式!=模式->节点 || 入选.关系读据.empty() || !复核真值网(入选.含义网)) return false;
        并读据(入选.关系读据);
        const auto 发布试次=[&](新语言含义网 网) {
            return 服务.语言服务.建立或取得接收语言疑问(
                新接收统一含义{{},lang,消息->正文材料节点,*角色.信息->说话者,
                    *角色.信息->受话者,源键,std::move(网)},解释读据,
                当前->自然语言世界树,服务.存在服务,服务.存在概念服务,服务.词服务);
        };
        auto 接收网=入选.含义网;
        const auto 接收根=std::ranges::find(接收网.内容项组,接收网.顶层项组.front().内容引用,&新含义内容项::编号);
        if (接收根==接收网.内容项组.end() || !接收根->所用知识组.empty()) return false;
        const auto 根号=接收根->编号;
        接收根->所用知识组.push_back(入选.模式);
        const auto 改形试次=[&](bool 条件) {
            auto 包装=接收网;
            auto& 根=包装.内容项组.at(static_cast<std::size_t>(接收根-接收网.内容项组.begin()));
            auto& 询问=std::get<新内容算子>(根.内容);
            const auto 叶号=询问.内容引用组.front();
            // All fixture items are addressed by their actual IDs, not a production selector.
            const auto 额外号=[&] {
                std::int64_t 大=0;
                for (const auto& i:包装.内容项组) 大=std::max(大,i.编号);
                return 大+1;
            }();
            新内容算子 另形{};
            if (条件) {
                另形.种类=新内容算子种类::条件;
                const auto 叶=std::ranges::find(包装.内容项组,叶号,&新含义内容项::编号);
                if (叶==包装.内容项组.end()) throw std::logic_error("polar fixture leaf missing");
                另形.内容引用组={叶号,额外号+1};
                auto 后件=*叶;
                后件.编号=额外号+1;
                询问.内容引用组={额外号};
                包装.内容项组.push_back(std::move(后件));
            } else {
                另形.种类=新内容算子种类::态度;
                另形.态度种类=新态度种类::期望;
                另形.角色组={{"持有者",新绑定指称{新指称类别::存在,*角色.信息->说话者}}};
                另形.内容引用组={叶号};
                询问.内容引用组={额外号};
            }
            包装.内容项组.push_back({额外号,std::move(另形)});
            return 发布试次(std::move(包装)).状态;
        };
        if (改形试次(false)!=AS::输入拒绝 || 改形试次(true)!=AS::输入拒绝
            || 服务.语言服务.读取正式接收统一含义(源键).信息) return false;
        const auto 发布=发布试次(std::move(接收网));
        const auto 回读=服务.语言服务.读取正式接收统一含义(源键);
        if (发布.状态!=AS::已采用 || !发布.信息 || 回读.状态!=AS::已采用 || !回读.信息
            || 回读.完整保护.empty() || 回读.信息->节点!=发布.信息->节点 || 回读.信息->来源!=源键
            || 回读.信息->原文材料!=消息->正文材料节点 || 回读.信息->网!=发布.信息->网
            || !复核真值网(回读.信息->网)) return false;
        const auto 回读根=std::ranges::find(回读.信息->网.内容项组,根号,&新含义内容项::编号);
        if (回读根==回读.信息->网.内容项组.end() || 回读根->所用知识组!=std::vector{入选.模式}) return false;

        // 单独从正式节点、FT、单位及实验声明值构造，不复用上游解析的语义网。
        const auto 宿主保护=服务.存在服务.读取存在身份保护(预期对象);
        const auto 类型保护=服务.特征服务.读取正式特征类型保护(ft);
        if (!宿主保护.信息 || 宿主保护.预期节点组.empty() || !类型保护.信息 || 类型保护.保护.empty()
            || 类型保护.信息->完整域.单位!=std::optional{单位}) return false;
        新内容算子 问{};
        问.种类=新内容算子种类::态度;
        问.态度种类=新态度种类::询问;
        问.确认范围=新确认范围::真值;
        问.内容引用组={1};
        using I=新指称类别;
        问.角色组={{"询问者",新绑定指称{I::存在,*角色.信息->说话者}},
            {"受询者",新绑定指称{I::存在,*角色.信息->受话者}}};
        const 新关系含义单元 待文命题{槽.关系,{{0,新绑定指称{I::存在,预期对象}},
            {1,新绑定指称{I::特征类型,ft}},{2,新类型化表达值{ft,单位,声称值}}}};
        新语言含义网 待文{};
        待文.所属语言场景=场景ID;
        待文.顶层项组={{std::nullopt,新表达用途::疑问,0}};
        待文.内容项组={{0,std::move(问)},{1,待文命题}};
        const auto 出槽=[&](const 新语言结构含义角色&,const 正式成文角色材料& 材料)
            ->std::optional<std::string> {
            const auto* 指=std::get_if<新表达指称>(&材料);
            if (!指) return {};
            if (const auto* 字面=std::get_if<新类型化表达值>(指)) {
                const auto* 整数=std::get_if<std::int64_t>(&字面->准确值);
                std::vector<基础联合节点快照> 量词保护;
                const auto 单位双向=服务.语言服务.选取计量名称(lang,字面->单位);
                if (!整数 || !单位双向.匹配节点) return {};
                const auto 单位词=服务.词服务.读取词条保护(*单位双向.匹配节点);
                if (单位词.状态!=新词条保护状态::已读取 || !单位词.信息 || 单位词.完整保护.empty()
                    || 单位词.信息->语言节点!=lang
                    || 服务.语言服务.读取量词候选保护(lang,*单位双向.匹配节点,量词保护).匹配节点!=字面->单位) return {};
                return std::to_string(*整数)+单位词.信息->规范化词面;
            }
            const auto* 绑定=std::get_if<新绑定指称>(指);
            if (!绑定) return {};
            auto id=绑定->节点;
            if (绑定->类别==I::存在) {
                if (id!=预期对象) return {};
                id=宿主保护.信息->专属存在概念节点;
            } else if (绑定->类别!=I::特征类型) return {};
            const auto 名=读取概念当前名称完整(id,lang,服务.词服务,服务.名称关系服务,
                服务.存在概念服务,服务.特征概念服务);
            std::printf("REL-LANGUAGE-POLAR-NAME role=%u status=%u count=%zu\n",
                static_cast<unsigned>(绑定->类别),static_cast<unsigned>(名.状态),名.完整普通名称材料组.size());
            if (名.状态!=读取状态::已完成 || 名.完整普通名称材料组.size()!=1) return {};
            return 名.完整普通名称材料组.front().词条.规范化词面;
        };
        const auto 成文=按正式含义模板成文并回读(待文,视图,出槽,独立重解);
        std::printf("REL-LANGUAGE-POLAR-STAGE %llu outbound=%u bytes=%zu\n",
            static_cast<unsigned long long>(序),static_cast<unsigned>(成文.状态),成文.正文.size());
        return 成文.状态==表达模式匹配状态::已完成 && !成文.正文.empty() && 成文.独立回读
            && 成文.独立回读->模式==模式->节点 && !成文.独立回读->关系读据.empty()
            && 正式含义语义等价(待文,成文.独立回读->含义网) && 复核真值网(成文.独立回读->含义网);
    };
    if (!核(验证真值问(含类型正文("隔离取值实物","是23摄氏度吗？"),11,宿主,23,RS::成立)
        && 验证真值问(含类型正文("隔离取值实物","是24摄氏度吗？"),12,宿主,24,RS::不成立)
        && 验证真值问(含类型正文("隔离陈述异物","是23摄氏度吗？"),13,非,23,RS::当前值未知),
        "registered C030-1 polar real text and independently produced; true/false/missing")) return false;
    std::puts("REL-LANGUAGE-POLAR C030-1 PASS id=25091 true=23 false=24 unknown=current-value independent-roundtrip");
    if (语言定向==25091u) return 定向成功();
    }
    if (!语言定向 || 语言定向==24471u) {
    // Isolated B003-1 only: explicit-R mode publication, registered sentence-pattern projection and surface role round-trip.
    // Does not run the current EC relation-leaf ingestion, does not write a received meaning, and does not count semantic conversion.
    const auto 核验实例类属显式句式=[&]() -> bool {
        struct 映射诊断 final {
            const char* 阶段="node-ids"; int 状态=-1; std::size_t 数=0; bool 完成=false;
            ~映射诊断(){ if(!完成) std::printf("REL-B003-MODE-FAIL stage=%s status=%d evidence=%zu\n",阶段,状态,数); }
            void 记(const char* s,int a=-1,std::size_t n=0){ 阶段=s; 状态=a; 数=n; }
        } 诊断;
        using KS=新语言知识状态;
        using RC=新语言知识角色类别;
        using RK=新语言知识角色种类;
        using PR=新语言知识参数角色;
        using W=新语言表达组成种类;
        using 语言场景转换内部::读取概念当前名称完整;
        using 语言场景转换内部::读取词条普通名称完整;
        using 语言场景转换内部::读取状态;
        if (!直接上位概念 || !整体.专属存在概念节点) return false;
        const auto c=*直接上位概念;
        const auto x=*整体.存在节点;
        const auto lang=*当前->中文语言节点;
        auto& 语言=服务.语言服务;
        auto& 词=服务.词服务;
        const auto E读=服务.存在服务.读取存在身份保护(x);
        const auto C读=服务.存在概念服务.读取普通存在概念定义保护(c);
        诊断.记("diagnostic-types",static_cast<int>(C读.状态),C读.完整保护组.size());
        if (!E读.信息 || E读.预期节点组.empty() || E读.信息->专属存在概念节点!=*整体.专属存在概念节点
            || C读.状态!=正式概念读取状态::已读取 || !C读.信息 || C读.完整保护组.empty()
            || C读.信息->种类!=存在概念种类::抽象 || C读.信息->对应存在节点) return false;
        const auto 定义=所有者.按底册编号读取关系定义("B003-1");
        诊断.记("definition",static_cast<int>(定义.状态),定义.闭包.size());
        if (定义.状态!=RS::已读取 || 定义.闭包.size()!=1 || 定义.读据.empty()) return false;
        const auto& 正式=定义.闭包.front();
        const auto& p=正式.定义.角色;
        if (p.size()!=2 || p[0].逻辑位置!=0 || p[1].逻辑位置!=1
            || p[0].可见性!=统一关系可见性::对外 || p[1].可见性!=统一关系可见性::对外
            || p[0].最小!=1 || p[0].最大!=1 || p[1].最小!=1 || p[1].最大!=1
            || p[0].声明类型!="E" || p[1].声明类型!="EC") return false;
        const auto R=正式.身份;
        const auto 登记组=所有者.读取先天句型组(R);
        const auto 是本陈述=[](const auto& q){
            return q.用途==新表达用途::陈述 && q.输入角色位==std::vector<std::int64_t>{0,1}
                && q.待求角色位.empty();
        };
        if (登记组.状态!=RS::已读取 || 登记组.读据.empty()
            || std::ranges::count_if(登记组.句型组,是本陈述)!=1) return false;
        const auto 句=std::ranges::find_if(登记组.句型组,是本陈述);
        诊断.记("innate-registered",-1,0);
        if (语言定向) {
            实际定向语言句型=取语言身份(R,U::陈述,{0,1},{});
            if (!实际定向语言句型 || 句->身份!=*实际定向语言句型 || 句->关系!=R) return false;
        }

        const auto 读正式名称=[&](稳定编码 节点) {
            return 读取概念当前名称完整(节点,lang,词,服务.名称关系服务,
                服务.存在概念服务,服务.特征概念服务);
        };
        // E 沿用已具名的 fixture 对象。人工抽象EC尚未具名时，只给该隔离抽象概念登记一项名称。
        const auto E名=读正式名称(E读.信息->专属存在概念节点);
        诊断.记("names",-1,0);
        auto C名=读正式名称(c);
        if (C名.完整普通名称材料组.empty()) {
            const auto t=词.建立或取得词条({lang,严格UTF8字节精确规范化合同节点,"隔离抽象归类标本",std::nullopt});
            if (!t.词条节点 || !服务.名称关系服务.建立或取得名称关系(c,*t.词条节点).名称关系节点)
                return false;
            C名=读正式名称(c);
        }
        诊断.记("names-ready",static_cast<int>(C名.状态),100u*E名.完整普通名称材料组.size()+C名.完整普通名称材料组.size());
        if (E名.状态!=读取状态::已完成 || C名.状态!=读取状态::已完成
            || C名.完整普通名称材料组.size()!=1) return false;
        // 隔离样本可有多个合法名称。本例明确选用既有正式测试词，并在反向按其词条独立核验唯一指向。
        const auto E选名=[](const auto& n){return n.词条.规范化词面=="隔离陈述杯";};
        if (std::ranges::count_if(E名.完整普通名称材料组,E选名)!=1) return false;
        const auto& X字=std::ranges::find_if(E名.完整普通名称材料组,E选名)->词条.规范化词面;
        const auto& C字=C名.完整普通名称材料组.front().词条.规范化词面;
        if (X字.empty() || C字.empty() || X字==C字) return false;

        新语言结构概念定义 结构{};
        结构.种子标识="SC-隔离-B003-显式关系实例归类-v2";
        结构.种类=新语言结构信息种类::归类;
        结构.细目=新语言结构目的细目::陈述;
        结构.含义角色组={{"X",RK::领域对象引用,PR::主体,{RC::存在},false},
            {"C",RK::概念引用,PR::归类概念,{RC::存在概念},false}};
        新语言含义网 网{};
        网.顶层项组={{std::nullopt,新表达用途::陈述,0}};
        网.内容项组={{0,新关系含义单元{R,{{0,新模板局部指称{"X"}},{1,新模板局部指称{"C"}}}}}};
        结构.含义网模板=网;
        constexpr auto 版本="隔离-实例归类显式关系-v2";
        const auto 新结构=语言.建立或取得结构概念(结构,版本);
        诊断.记("publish-structure",static_cast<int>(新结构.状态),新结构.信息 ? 1u : 0u);
        if (新结构.状态!=KS::已完成 || !新结构.信息) return false;
        新语言表达模式定义 模式{};
        模式.模式标识="隔离.B003.实例归类.显式关系-v2";
        模式.槽位表={{"x",false,{}},{"c",false,{}}};
        模式.映射组={{"x","X"},{"c","C"}};
        模式.组成项组={{W::模式槽位,{},"x"},{W::固定词面,"归入",{}},
            {W::模式槽位,{},"c"},{W::固定词面,"这一类别",{}},{W::固定词面,"。",{}}};
        for (const auto* 字:{"归入","这一类别","。"}) {
            const auto t=词.建立或取得词条({lang,严格UTF8字节精确规范化合同节点,字,std::nullopt});
            if (!t.词条节点) return false;
        }
        const auto 新模式=语言.建立或取得表达模式(lang,新结构.信息->节点,模式,版本,词);
        诊断.记("publish-mode",static_cast<int>(新模式.状态),新模式.信息 ? 1u : 0u);
        if (新模式.状态!=KS::已完成 || !新模式.信息) return false;

        std::vector<基础联合节点快照> 目录证据;
        const auto 目录=语言.枚举全部表达模式(lang,词,true,&目录证据);
        if (目录.状态!=KS::已完成 || 目录证据.empty()
            || std::ranges::count(目录.信息组,新模式.信息->节点,&新语言表达模式信息::节点)!=1) return false;
        const auto 模式读=语言.获取表达模式(新模式.信息->节点,词);
        const auto 结构读=语言.获取结构概念(新结构.信息->节点);
        if (模式读.状态!=KS::已完成 || !模式读.信息 || 模式读.完整保护.empty()
            || 结构读.状态!=KS::已完成 || !结构读.信息 || 结构读.完整保护.empty()
            || 模式读.信息->结构概念节点!=结构读.信息->节点 || !结构读.信息->定义.含义网模板) return false;
        const auto& d=结构读.信息->定义;
        const 正式含义模式视图 视图{*模式读.信息,*d.含义网模板,d.含义角色组,false,true};
        const auto 对应=投影正式句式句型对应(视图,所有者);
        诊断.记("projection",static_cast<int>(对应.状态),对应.项组.size());
        if (对应.状态!=RS::已读取 || 对应.项组.size()!=1 || 对应.句型读据.empty()) return false;
        const auto& q=对应.项组.front();
        using 已核槽=std::vector<std::pair<std::int64_t,std::string>>;
        if (q.模式!=模式读.信息->节点 || q.关系!=R || q.句型!=句->身份 || q.用途!=新表达用途::陈述
            || q.内容编号!=0 || q.有序路径!=std::vector<std::size_t>{0}
            || q.局部槽位!=已核槽{{0,"X"},{1,"C"}}) return false;

        // 只验正式文面匹配和两个词项正式反查；不制造一份临时语义网来冒充生产语义采用。
        const auto 文面=按正式表达模式成文(*模式读.信息,表达槽取材{{"x",X字},{"c",C字}});
        if (!文面 || 文面->empty()) return false;
        const auto 反模式=语言.获取表达模式(q.模式,词);
        if (反模式.状态!=KS::已完成 || !反模式.信息 || 反模式.完整保护.empty()) return false;
        const auto 反匹配=匹配正式表达模式(*文面,*反模式.信息);
        诊断.记("surface-match",static_cast<int>(反匹配.状态),反匹配.候选组.size());
        if (反匹配.状态!=表达模式匹配状态::已完成 || 反匹配.候选组.size()!=1) return false;
        const auto 反槽=绑定正式模式局部角色(反模式.信息->定义,反匹配.候选组.front().材料);
        if (!反槽 || 反槽->size()!=2 || !反槽->contains("X") || !反槽->contains("C")) return false;
        const auto 反查概念=[&](std::string_view 字)->std::optional<稳定编码>{
            const auto t=词.按规范化词面查询保护(lang,严格UTF8字节精确规范化合同节点,std::string(字));
            if (t.状态!=新词条保护状态::已读取 || !t.信息 || t.完整保护.empty()) return {};
            const auto unq=读取词条普通名称完整(t.信息->节点,lang,词,服务.名称关系服务,
                服务.存在概念服务,服务.特征概念服务);
            if (unq.状态!=读取状态::已完成 || unq.完整普通名称材料组.size()!=1) return {};
            return unq.完整普通名称材料组.front().名称关系.概念节点;
        };
        if (反查概念(反槽->at("X"))!=E读.信息->专属存在概念节点 || 反查概念(反槽->at("C"))!=c)
            return false;

        // 历史/现役模式仍独立读回，不声称它具有R引用。
        const auto 原式=std::ranges::find_if(目录.信息组,[](const auto& m){
            return m.定义.模式标识=="存在类属.系词是";
        });
        if (原式==目录.信息组.end() || 原式->节点==q.模式 || 原式->结构概念节点==结构读.信息->节点)
            return false;
        const auto 原结构=语言.获取结构概念(原式->结构概念节点);
        if (原结构.状态!=KS::已完成 || !原结构.信息 || 原结构.完整保护.empty()
            || !原结构.信息->定义.含义网模板) return false;
        const auto& 原=原结构.信息->定义;
        const 正式含义模式视图 原视图{*原式,*原.含义网模板,原.含义角色组,false,true};
        if (投影正式句式句型对应(原视图,所有者).状态!=RS::未支持) return false;
        诊断.完成=true;
        std::printf("REL-FORM-MAP B003-1 SHAPE-SURFACE PASS mode=%llu pattern=%llu no-semantic-adoption\n",
            static_cast<unsigned long long>(q.模式.值),static_cast<unsigned long long>(q.句型.值));
        // Only the explicit 24471-claim directed case may enter this phase.
        // Receipt is formal owner adoption of isolated messages, not the ordinary production consumer.
        if (!定向B003主张 && !定向B003接收 && !定向B003出站) return true;
        using AS=新语言含义采用状态;
        using G=特征成员概念归属;
        constexpr auto 已完成比较=特征概念规则状态::已完成;
        constexpr auto 时间语义=新状态时间语义::实例绝对UTC;
        const auto 正式现实根=*装配.世界树->世界树根场景;
        const auto 甲=服务.场景服务.建立成员存在(正式现实根,{{},{{ft,23}}},新状态强时间{时间语义,1});
        const auto 同值=服务.场景服务.建立成员存在(正式现实根,{{},{{ft,23}}},新状态强时间{时间语义,1});
        const auto 异值=服务.场景服务.建立成员存在(正式现实根,{{},{{ft,31}}},新状态强时间{时间语义,1});
        诊断.完成=false;
        诊断.记("claim-world-fixture");
        if (!甲.存在节点 || !同值.存在节点 || !异值.存在节点
            || !甲.专属存在概念节点 || !同值.专属存在概念节点 || !异值.专属存在概念节点
            || *甲.存在节点==*同值.存在节点 || *甲.存在节点==*异值.存在节点) return false;
        const auto 类=服务.存在概念服务.抽象共同存在概念({*甲.专属存在概念节点,*同值.专属存在概念节点});
        诊断.记("claim-abstract-ft",static_cast<int>(类.状态),类.共同特征组.size());
        if (!类.抽象概念节点 || 类.共同特征组.size()!=1
            || 类.共同特征组.front().特征类型概念!=ft) return false;
        const auto EC=*类.抽象概念节点;
        const auto 定义前=服务.存在概念服务.读取普通存在概念定义保护(EC);
        if (定义前.状态!=正式概念读取状态::已读取 || !定义前.信息 || 定义前.完整保护组.empty()
            || 定义前.信息->种类!=存在概念种类::抽象 || 定义前.信息->对应存在节点) return false;
        const auto 正E=*甲.存在节点, 反E=*异值.存在节点;
        const auto 比较=[&](稳定编码 E) { return 服务.存在服务.比较存在与概念信息(E,EC,true); };
        const auto 正前=比较(正E), 反前=比较(反E);
        诊断.记("claim-world-positive-negative",static_cast<int>(反前.归属),反前.冲突特征类型组.size());
        if (正前.状态!=已完成比较 || 正前.归属!=G::属于 || 正前.依据保护.empty()
            || 反前.状态!=已完成比较 || 反前.归属!=G::不属于 || 反前.依据保护.empty()
            || std::ranges::find(反前.冲突特征类型组,ft)==反前.冲突特征类型组.end()) return false;

        const auto 甲名="隔离B003主张甲", 乙名="隔离B003主张乙", 类名="隔离B003温值抽象类";
        const auto 类词=词.建立或取得词条({lang,严格UTF8字节精确规范化合同节点,类名,std::nullopt});
        诊断.记("claim-formal-lexemes");
        if (!建陈述专名(甲,甲名) || !建陈述专名(异值,乙名) || !类词.词条节点
            || !服务.名称关系服务.建立或取得名称关系(EC,*类词.词条节点).名称关系节点) return false;
        const auto 独立成文=[&](稳定编码 主体,稳定编码 类别)->std::optional<std::string>{
            using M=表达模式匹配状态;
            using I=新指称类别;
            const auto e=服务.存在服务.读取存在身份保护(主体);
            const auto c=服务.存在概念服务.读取普通存在概念定义保护(类别);
            if (!e.信息 || e.前提已变化 || e.预期节点组.empty() || e.信息->存在节点!=主体
                || c.状态!=正式概念读取状态::已读取 || !c.信息 || c.信息->种类!=存在概念种类::抽象
                || c.信息->对应存在节点 || c.完整保护组.empty()) return {};
            const auto 主体名=读正式名称(e.信息->专属存在概念节点);
            const auto 类别名=读正式名称(类别);
            if (主体名.状态!=读取状态::已完成 || 类别名.状态!=读取状态::已完成
                || 主体名.完整普通名称材料组.size()!=1 || 类别名.完整普通名称材料组.size()!=1) return {};
            // 重新读模式和结构。角色/用途先由已登记关系身份选定，不用 24471 作业务分派。
            const auto 模=语言.获取表达模式(q.模式,词);
            const auto 结=语言.获取结构概念(结构读.信息->节点);
            if (模.状态!=KS::已完成 || !模.信息 || 模.完整保护.empty() || 结.状态!=KS::已完成
                || !结.信息 || 结.完整保护.empty() || 模.信息->结构概念节点!=结.信息->节点
                || !结.信息->定义.含义网模板) return {};
            const auto& d=结.信息->定义;
            const std::array<正式含义模式视图,1> 出视图{{{*模.信息,*d.含义网模板,d.含义角色组,false,true}}};
            const auto 对应=投影正式句式句型对应(出视图.front(),所有者);
            if (对应.状态!=RS::已读取 || 对应.句型读据.empty() || 对应.项组.size()!=1 || 对应.项组.front()!=q)
                return {};
            新语言含义网 新网{};
            新网.顶层项组={{std::nullopt,U::陈述,0}};
            新网.内容项组={{0,新关系含义单元{R,{{0,新绑定指称{I::存在,主体,{}}},
                {1,新绑定指称{I::概念,类别,{}}}}}}};
            std::vector<基础联合节点快照> 证据;
            bool 漂移=false;
            const auto 加=[&](const auto& 组){
                for (const auto& p : 组) {
                    const auto 旧=std::ranges::find_if(证据,[&](const auto& a){
                        return a.结构.节点.编码==p.结构.节点.编码;
                    });
                    if (旧==证据.end()) 证据.push_back(p);
                    else if (!语言场景转换内部::依据快照相同(*旧,p)) 漂移=true;
                }
            };
            for (const auto* 名 : {&主体名.完整普通名称材料组.front(),&类别名.完整普通名称材料组.front()}) {
                const auto 词查=词.按规范化词面查询保护(lang,严格UTF8字节精确规范化合同节点,名->词条.规范化词面);
                if (词查.状态!=新词条保护状态::已读取 || !词查.信息 || 词查.完整保护.empty()
                    || 词查.信息->节点!=名->词条.节点) return {};
                const auto 名查=服务.名称关系服务.读取词条名称候选保护(词查.信息->节点);
                if (名查.状态!=概念名称关系查询状态::已找到 || 名查.完整保护.empty()
                    || !std::ranges::any_of(名查.候选组,[&](const auto& 备){
                        const auto* 关系=std::get_if<概念名称关系信息>(&备);
                        return 关系 && *关系==名->名称关系;
                    })) return {};
                加(词查.完整保护); 加(名查.完整保护);
            }
            // 该样本在早期定义读取之后登记了隔离语言结构和词条，成文只合并当前整组证据。
            const auto 当前关系=所有者.读取关系定义(R);
            if (当前关系.状态!=RS::已读取 || 当前关系.闭包.size()!=1 || 当前关系.读据.empty()
                || 当前关系.闭包.front().身份!=R || 当前关系.闭包.front().定义!=正式.定义) return {};
            加(e.预期节点组); 加(c.完整保护组); 加(当前关系.读据); 加(对应.句型读据);
            加(模.完整保护); 加(结.完整保护);
            const auto 写=[&](const 新语言结构含义角色& 槽,const 正式成文角色材料& 材料)
                ->std::optional<std::string>{
                const auto* 指=std::get_if<新表达指称>(&材料);
                const auto* 绑=指 ? std::get_if<新绑定指称>(指) : nullptr;
                if (!绑 || 绑->范围概念 != 稳定编码{}) return {};
                if (槽.参数角色==PR::主体 && 绑->类别==I::存在 && 绑->节点==主体)
                    return 主体名.完整普通名称材料组.front().词条.规范化词面;
                if (槽.参数角色==PR::归类概念 && 绑->类别==I::概念 && 绑->节点==类别)
                    return 类别名.完整普通名称材料组.front().词条.规范化词面;
                return {};
            };
            const auto 念=[&](const 新语言结构含义角色& 槽,std::optional<std::string_view> 字,
                std::span<const 新含义原文范围> 范围)->std::optional<正式强类型角色取材>{
                if (!字 || 范围.size()!=1 || (槽.参数角色!=PR::主体 && 槽.参数角色!=PR::归类概念)) return {};
                const auto t=词.按规范化词面查询保护(lang,严格UTF8字节精确规范化合同节点,std::string(*字));
                if (t.状态!=新词条保护状态::已读取 || !t.信息 || t.完整保护.empty()) return {};
                const auto 名=服务.名称关系服务.读取词条名称候选保护(t.信息->节点);
                if (名.状态!=概念名称关系查询状态::已找到 || 名.完整保护.empty()) return {};
                加(t.完整保护); 加(名.完整保护);
                const bool 为类=槽.参数角色==PR::归类概念;
                std::set<稳定编码> 合格;
                for (const auto& n : 名.候选组) {
                    const auto* k=std::get_if<概念名称关系信息>(&n);
                    if (!k) continue;
                    const auto 概念=服务.存在概念服务.读取普通存在概念定义保护(k->概念节点);
                    if (概念.状态==正式概念读取状态::前提已变化
                        || 概念.状态==正式概念读取状态::依赖未就绪) return {};
                    if (概念.状态!=正式概念读取状态::已读取 || !概念.信息 || 概念.完整保护组.empty()) continue;
                    加(概念.完整保护组);
                    if (为类) {
                        if (概念.信息->种类==存在概念种类::抽象 && !概念.信息->对应存在节点)
                            合格.insert(k->概念节点);
                    } else if (概念.信息->种类==存在概念种类::专属 && 概念.信息->对应存在节点) {
                        const auto 所指=服务.存在服务.读取存在身份保护(*概念.信息->对应存在节点);
                        if (所指.前提已变化 || 所指.状态==基础结构操作状态::资源失败) return {};
                        if (!所指.信息 || 所指.预期节点组.empty() || 所指.信息->专属存在概念节点!=k->概念节点) continue;
                        加(所指.预期节点组);
                        合格.insert(所指.信息->存在节点);
                    }
                }
                if (合格.size()!=1) return {};
                return 正式强类型角色取材{为类 ? RC::存在概念 : RC::存在,
                    新绑定指称{为类 ? I::概念 : I::存在,*合格.begin(),{}},{范围.front()}};
            };
            const auto 成文=按正式含义模板成文并回读(新网,出视图,写,[&](std::string_view 正文)->正式含义文本解释结果{
                const auto 再模=语言.获取表达模式(q.模式,词);
                if (再模.状态!=KS::已完成 || !再模.信息 || 再模.完整保护.empty()) return {M::前提变化};
                const auto 再结=语言.获取结构概念(再模.信息->结构概念节点);
                if (再结.状态!=KS::已完成 || !再结.信息 || 再结.完整保护.empty() || !再结.信息->定义.含义网模板)
                    return {M::前提变化};
                加(再模.完整保护); 加(再结.完整保护);
                const auto& 再d=再结.信息->定义;
                const std::array<正式含义模式视图,1> 读视图{{{*再模.信息,*再d.含义网模板,再d.含义角色组,false,true}}};
                const auto 再对应=投影正式句式句型对应(读视图.front(),所有者);
                if (再对应.状态!=RS::已读取 || 再对应.句型读据.empty() || 再对应.项组.size()!=1
                    || 再对应.项组.front()!=q) return {M::含义未支持};
                加(再对应.句型读据);
                return 解释正式含义网文本(正文,读视图,念,{},&关系);
            });
            诊断.记("outbound-render-result",static_cast<int>(成文.状态),证据.size());
            if (成文.状态!=M::已完成 || !成文.独立回读 || 成文.正文.empty()) return {};
            诊断.记("outbound-independent-mode",-1,static_cast<std::size_t>(成文.独立回读->模式.值));
            if (成文.独立回读->模式!=q.模式) return {};
            诊断.记("outbound-independent-relation-proof",-1,成文.独立回读->关系读据.size());
            if (成文.独立回读->关系读据.empty()) return {};
            诊断.记("outbound-independent-semantic-equivalence",-1,成文.独立回读->含义网.内容项组.size());
            if (!正式含义语义等价(新网,成文.独立回读->含义网)) return {};
            诊断.记("outbound-proof-drift-before-relation-merge",-1,证据.size());
            if (漂移) return {};
            加(成文.独立回读->关系读据);
            诊断.记("outbound-relation-merge-drift",-1,证据.size());
            if (漂移) return {};
            const auto 核证=全局基础数据集.核验联合节点预期(证据);
            诊断.记("outbound-owner-proof-recheck",static_cast<int>(核证),证据.size());
            if (核证!=基础节点组追加状态::已完成) return {};
            return 成文.正文;
        };
        const auto 验证主张=[&](std::string_view 名,std::uint64_t 序,稳定编码 期待E)
            ->std::optional<稳定编码>{
            诊断.记("claim-real-message",static_cast<int>(序));
            const auto 正文=std::string(名)+"归入"+类名+"这一类别。";
            const auto 消息=建消息("first",正文,序);
            if (!消息 || 消息->UTF8正文!=正文) return {};
            const auto 角色=语言.读取正式消息角色(消息->消息节点,新外设消息方向::接收);
            if (角色.状态!=新接收指代调用状态::已完成 || !角色.信息 || !角色.信息->事实
                || !角色.信息->说话者 || !角色.信息->受话者) return {};
            const auto 长=static_cast<std::uint64_t>(std::ranges::count_if(正文,
                [](unsigned char 字){return (字&0xc0u)!=0x80u;}));
            const 新接收认知来源键 源{消息->消息节点,0,长,{}};
            const auto 前置=语言.建立或取得前置来源({源},外设);
            const auto 来源场景=当前->自然语言世界树.建立或取得接收来源场景(消息->消息节点);
            if (!前置.信息 || 前置.信息->固定文本材料!=消息->正文材料节点 || !来源场景.信息) return {};
            const auto 语言现场=来源场景.信息->场景节点;
            std::vector<基础联合节点快照> 保护;
            const auto 并读据=[&](const auto& 组) {
                for (const auto& p:组) if (std::ranges::none_of(保护,[&](const auto& t){
                    return t.结构.节点.编码==p.结构.节点.编码;})) 保护.push_back(p);
            };
            // Reread current catalog after registration of the test words and actual source.
            const auto 本次目录=语言.枚举全部表达模式(lang,词,true,&保护);
            const auto 本模式=语言.获取表达模式(q.模式,词);
            const auto 本结构=语言.获取结构概念(结构读.信息->节点);
            if (本次目录.状态!=KS::已完成 || 保护.empty() || 本模式.状态!=KS::已完成 || !本模式.信息
                || 本模式.完整保护.empty() || 本结构.状态!=KS::已完成 || !本结构.信息
                || 本结构.完整保护.empty() || !本结构.信息->定义.含义网模板
                || 本模式.信息->结构概念节点!=本结构.信息->节点
                || std::ranges::count(本次目录.信息组,q.模式,&新语言表达模式信息::节点)!=1) return {};
            并读据(本模式.完整保护);
            并读据(本结构.完整保护);
            const auto& 本d=本结构.信息->定义;
            const std::array<正式含义模式视图,1> 本视图{{{*本模式.信息,*本d.含义网模板,本d.含义角色组,false,true}}};
            const auto 本投影=投影正式句式句型对应(本视图.front(),所有者);
            if (本投影.状态!=RS::已读取 || 本投影.项组.size()!=1 || 本投影.句型读据.empty()
                || 本投影.项组.front().句型!=q.句型 || 本投影.项组.front().关系!=R
                || 本投影.项组.front().局部槽位!=q.局部槽位) return {};
            并读据(本投影.句型读据);
            const auto 取词义=[&](const 新语言结构含义角色& 声明,std::optional<std::string_view> 字,
                std::span<const 新含义原文范围> 范围)->std::optional<正式强类型角色取材>{
                if (!字 || 范围.size()!=1 || (声明.参数角色!=PR::主体 && 声明.参数角色!=PR::归类概念))
                    return {};
                const auto 词证=词.按规范化词面查询保护(lang,严格UTF8字节精确规范化合同节点,std::string(*字));
                if (词证.状态!=新词条保护状态::已读取 || !词证.信息 || 词证.完整保护.empty()) return {};
                const auto 名组=服务.名称关系服务.读取词条名称候选保护(词证.信息->节点);
                if (名组.状态!=概念名称关系查询状态::已找到 || 名组.完整保护.empty()) return {};
                并读据(词证.完整保护); 并读据(名组.完整保护);
                const bool 类别=声明.参数角色==PR::归类概念;
                std::set<稳定编码> 身份;
                for (const auto& 候选 : 名组.候选组) {
                    const auto* n=std::get_if<概念名称关系信息>(&候选);
                    if (!n) continue;
                    const auto c=服务.存在概念服务.读取普通存在概念定义保护(n->概念节点);
                    if (c.状态!=正式概念读取状态::已读取 || !c.信息 || c.完整保护组.empty()) continue;
                    if (类别) {
                        if (c.信息->种类!=存在概念种类::抽象 || c.信息->对应存在节点) continue;
                        并读据(c.完整保护组);
                        身份.insert(n->概念节点);
                    } else {
                        if (c.信息->种类!=存在概念种类::专属 || !c.信息->对应存在节点) continue;
                        const auto e=服务.存在服务.读取存在身份保护(*c.信息->对应存在节点);
                        if (!e.信息 || e.预期节点组.empty() || e.信息->专属存在概念节点!=n->概念节点) continue;
                        并读据(c.完整保护组); 并读据(e.预期节点组);
                        身份.insert(e.信息->存在节点);
                    }
                }
                if (身份.size()!=1) return {};
                return 正式强类型角色取材{类别 ? RC::存在概念 : RC::存在,
                    新绑定指称{类别 ? 新指称类别::概念 : 新指称类别::存在,*身份.begin()},{范围.front()}};
            };
            const auto 解释=解释正式含义网文本(消息->UTF8正文,本视图,取词义,语言现场,&关系,{},0,true);
            诊断.记("claim-interpret",static_cast<int>(解释.状态),解释.候选组.size());
            if (解释.状态!=表达模式匹配状态::已完成 || 解释.候选组.size()!=1) return {};
            const auto& 解=解释.候选组.front();
            if (解.模式!=q.模式 || 解.关系读据.empty() || 解.含义网.内容项组.size()!=1) return {};
            并读据(解.关系读据);
            const auto 核网=[&](const 新语言含义网& 结果,bool 正式发表) {
                if (结果.所属语言场景!=语言现场 || 结果.顶层项组.size()!=1 || 结果.内容项组.size()!=1
                    || 结果.顶层项组.front().表达用途!=新表达用途::陈述
                    || 结果.顶层项组.front().内容引用!=结果.内容项组.front().编号) return false;
                const auto& 项=结果.内容项组.front();
                const auto* 叶=std::get_if<新关系含义单元>(&项.内容);
                if (!叶 || 叶->定义!=R || 项.原文范围组.size()!=2 || !项.角色映射.empty()
                    || (正式发表 && 项.所用知识组!=std::vector{q.模式})) return false;
                const auto 材料=读取实例归类关系外参(*叶);
                return 材料 && (*材料)[0]->节点==期待E && (*材料)[1]->节点==EC;
            };
            if (!核网(解.含义网,false)) return {};
            auto 拟发=解.含义网;
            if (!拟发.内容项组.front().所用知识组.empty()) return {};
            拟发.内容项组.front().所用知识组.push_back(q.模式);
            const auto 发布=语言.建立或取得接收语言陈述(
                {{},lang,消息->正文材料节点,*角色.信息->说话者,*角色.信息->受话者,源,std::move(拟发)},
                保护,当前->自然语言世界树,服务.存在服务,服务.存在概念服务,词);
            const auto 独读=语言.读取正式接收统一含义(源);
            诊断.记("claim-source-owner-readback",static_cast<int>(发布.状态),独读.完整保护.size());
            if (发布.状态!=AS::已采用 || !发布.信息 || 独读.状态!=AS::已采用 || !独读.信息
                || 独读.完整保护.empty() || 独读.信息->节点!=发布.信息->节点 || 独读.信息->来源!=源
                || 独读.信息->原文材料!=消息->正文材料节点 || 独读.信息->说话者!=*角色.信息->说话者
                || 独读.信息->受话者!=*角色.信息->受话者 || 独读.信息->网!=发布.信息->网
                || !核网(独读.信息->网,true)
                || 语言.读取接收需求含义(源).状态!=AS::未找到) return {};
            return 独读.信息->节点;
        };
        const auto 验证普通接收=[&]() -> bool {
            constexpr std::string_view 会话="isolated-b003-production-inbound",窗口="claim-only";
            const auto 窗=外设.建立或取得对话框场景(会话,窗口);
            const auto 确=外设.明确确认本次网页交互(会话,窗口);
            const auto 来源=外设.读取已确认临时场景来源(会话,窗口);
            诊断.记("intake-window",static_cast<int>(确.状态));
            if (!窗.定位 || 确.状态!=新外设事实状态::已完成 || !来源.确认.场景
                || !来源.确认.窗口 || !来源.确认.确认 || !来源.本窗外设对端) return false;
            const auto 临时=当前->世界树.采用已确认临时交互场景({*来源.确认.场景,*来源.确认.窗口,
                *来源.确认.确认,*来源.本窗外设对端});
            if (临时.状态!=新场景范围成员读取状态::已完成 || !临时.信息
                || 临时.信息->自我!=*装配.自我->自我存在) return false;
            当前->接收认知.装配本窗认知(当前->世界树);
            const auto 语境=当前->接收认知.登记会话语境({std::string(会话),std::nullopt,
                正式现实根,lang,*装配.自我->自我存在});
            if (语境!=接收认知语境接纳状态::已登记) return false;
            const auto 验证=[&](std::string_view 名,std::uint64_t 序,稳定编码 期待E)
                ->std::optional<稳定编码> {
                const auto 成文=定向B003出站 ? 独立成文(期待E,EC)
                    : std::optional{std::string(名)+"归入"+类名+"这一类别。"};
                if (!成文) return {};
                const auto& 正文=*成文;
                const auto 采样=std::chrono::duration_cast<std::chrono::nanoseconds>(
                    std::chrono::system_clock::now().time_since_epoch()).count();
                if (外设.更新接收(*窗.定位,序,正文,{新状态时间语义::实例绝对UTC,采样+1'000'000})
                    !=新外设事实状态::已完成) return {};
                const auto M=外设.查找消息({std::string(会话),std::string(窗口),新外设消息方向::接收,序});
                if (!M || M->UTF8正文!=正文) return {};
                const auto 观察=当前->接收认知.推进一次({});
                诊断.记("intake-production-receipt",观察 ? static_cast<int>(观察->阶段) : -1,序);
                if (!观察 || 观察->M!=M->消息节点 || 观察->阶段!=接收需求认知阶段::已保存场景信息
                    || !观察->U || !观察->S || 观察->D
                    || 观察->原因!="已独立读回同源正式语言陈述") return {};
                const auto 角色=语言.读取正式消息角色(M->消息节点,新外设消息方向::接收);
                const auto 长=static_cast<std::uint64_t>(std::ranges::count_if(正文,
                    [](unsigned char 字){return (字&0xc0u)!=0x80u;}));
                const 新接收认知来源键 源{M->消息节点,0,长,{}};
                const auto 独读=语言.读取正式接收统一含义(源);
                诊断.记("intake-independent-owner-readback",static_cast<int>(独读.状态),序);
                if (角色.状态!=新接收指代调用状态::已完成 || !角色.信息 || !角色.信息->事实
                    || !角色.信息->说话者 || !角色.信息->受话者 || 独读.状态!=AS::已采用
                    || !独读.信息 || 独读.完整保护.empty() || 独读.信息->节点!=*观察->U
                    || 独读.信息->来源!=源 || 独读.信息->原文材料!=M->正文材料节点
                    || 独读.信息->说话者!=*角色.信息->说话者 || 独读.信息->受话者!=*角色.信息->受话者
                    || 语言.读取接收需求含义(源).状态!=AS::未找到) return {};
                const auto& 网=独读.信息->网;
                if (网.所属语言场景!=*观察->S || 网.顶层项组.size()!=1 || 网.内容项组.size()!=1
                    || 网.顶层项组.front().表达用途!=新表达用途::陈述
                    || 网.顶层项组.front().内容引用!=网.内容项组.front().编号) return {};
                const auto& 项=网.内容项组.front();
                const auto* 叶=std::get_if<新关系含义单元>(&项.内容);
                if (!叶 || 叶->定义!=R || 项.所用知识组!=std::vector{q.模式}
                    || 项.原文范围组.size()!=2 || !项.角色映射.empty()) return {};
                const auto 材料=读取实例归类关系外参(*叶);
                return 材料 && (*材料)[0]->节点==期待E && (*材料)[1]->节点==EC
                    ? std::optional{独读.信息->节点} : std::nullopt;
            };
            const auto 正=验证(甲名,1,正E);
            const auto 反=正 ? 验证(乙名,2,反E) : std::nullopt;
            当前->接收认知.封存会话(会话);
            return 正 && 反 && *正!=*反;
        };
        if ((定向B003接收 || 定向B003出站) && !验证普通接收()) return false;
        if (!定向B003接收 && !定向B003出站) {
        const auto 正主张=验证主张(甲名,21,正E);
        if (!正主张) return false;
        const auto 反主张=验证主张(乙名,22,反E);
        if (!反主张 || *反主张==*正主张) return false;
        }
        const auto 正后=比较(正E), 反后=比较(反E);
        const auto 定义后=服务.存在概念服务.读取普通存在概念定义保护(EC);
        诊断.记("claim-world-unchanged",static_cast<int>(反后.归属),反后.冲突特征类型组.size());
        if (正后.状态!=已完成比较 || 正后.归属!=正前.归属 || 正后.路径!=正前.路径 || 正后.依据保护.empty()
            || 反后.状态!=已完成比较 || 反后.归属!=反前.归属 || 反后.路径!=反前.路径 || 反后.依据保护.empty()
            || 反后.冲突特征类型组!=反前.冲突特征类型组
            || 定义后.状态!=正式概念读取状态::已读取 || !定义后.信息 || 定义后.完整保护组.empty()
            || 定义后.信息->种类!=定义前.信息->种类
            || 定义后.信息->特征组!=定义前.信息->特征组) return false;
        诊断.完成=true;
        if (定向B003出站) {
            std::printf("REL-B003-OUTBOUND PASS pattern=%llu renders=2 independent-production-readbacks=2 claims-only facts-unchanged\n",
                static_cast<unsigned long long>(q.句型.值));
            return true;
        }
        std::printf("REL-STATEMENT-RESTORE B003-1 PASS pattern=%llu claims=2 domain=true,false unchanged %s\n",
            static_cast<unsigned long long>(q.句型.值),
            定向B003接收 ? "production-intake source-key-readback" : "direct-language-owner non-production-intake");
        return true;
    };
    if (!核(核验实例类属显式句式(),"isolated B003 explicit mode projection and typed surface; no semantic adoption")) return false;
    if (语言定向==24471u) return 定向成功();
    }
    if (!语言定向 || 语言定向==25094u) {
    // 25094: named isolated fixture only. Requires 1, 2A and merged production diff.
    const auto 核验只读祈使填项 = [&]() -> bool {
        struct 只读诊断 final {
            const char* 阶段="begin";
            std::uint64_t 序=0,模式=0;
            int 状态=-1;
            std::size_t 材料=0;
            bool 通过=false;
            ~只读诊断() {
                if (通过) return;
                std::printf("REL-25094-FAIL stage=%s seq=%llu mode=%llu status=%d evidence=%zu\n",
                    阶段,static_cast<unsigned long long>(序),static_cast<unsigned long long>(模式),状态,材料);
                std::fflush(stdout);
            }
            void 记(const char* 名,int 值=-1,std::size_t 数=0) noexcept {
                阶段=名; 状态=值; 材料=数;
            }
        } 诊断;
        using KS=新语言知识状态;
        using AS=新语言含义采用状态;
        using I=新指称类别;
        using W=新语言表达组成种类;
        using RC=新语言知识角色类别;
        const auto lang=*当前->中文语言节点;
        const auto self=*装配.自我->自我存在;
        constexpr auto 会话="isolated-pattern-25094-request";
        constexpr auto 窗名="readonly";

        auto& 语言=服务.语言服务;
        auto& 词=服务.词服务;
        // 真正发布新的隔离句式。仅复用已正式初始化的槽位/计数语法，不复制其顶层用途。
        const auto 模式全集=语言.枚举全部表达模式(lang,词,true);
        const auto 原式=std::ranges::find_if(模式全集.信息组,[](const auto& x){
            return x.定义.模式标识=="特征取值询问.准确值填项疑问词";
        });
        诊断.记("source-mode",static_cast<int>(模式全集.状态),模式全集.信息组.size());
        if (模式全集.状态!=KS::已完成 || 原式==模式全集.信息组.end() || 原式->定义.实现知识节点) return false;
        // 新结构和模式使用独立正式身份，但引用同版本的已登记角色计数约束。
        const auto& 版本=原式->种子版本;
        const auto 原结构=语言.获取结构概念(原式->结构概念节点);
        诊断.记("source-structure",static_cast<int>(原结构.状态),原结构.完整保护.size());
        if (原结构.状态!=KS::已完成 || !原结构.信息 || 原结构.完整保护.empty()
            || !原结构.信息->定义.含义网模板) return false;
        auto 结构=原结构.信息->定义;
        auto& 根模板=*结构.含义网模板;
        诊断.记("template-original-root",-1,根模板.顶层项组.size());
        if (根模板.顶层项组.size()!=1 || 根模板.顶层项组.front().表达用途!=新表达用途::疑问) return false;
        结构.种子标识="SC-隔离-只读特征值信息请求";
        结构.细目=新语言结构目的细目::指令;
        根模板.顶层项组.front().表达用途=新表达用途::祈使;
        诊断.记("template-readonly-shape",-1,根模板.内容项组.size());
        if (!读取直接只读祈使取值形状(根模板,true)) return false;
        const auto r=读取直接只读祈使取值形状(根模板,true)->关系->定义;
        const auto 登记结构=语言.建立或取得结构概念(结构,版本);
        诊断.记("publish-structure",static_cast<int>(登记结构.状态),登记结构.信息 ? 1u : 0u);
        if (登记结构.状态!=KS::已完成 || !登记结构.信息) return false;
        auto 模式=原式->定义;
        模式.模式标识="隔离.特征取值请求.准确值填项";
        诊断.记("mode-source-token",-1,模式.组成项组.size());
        if (模式.组成项组.empty() || 模式.组成项组.back().种类!=W::固定词面
            || 模式.组成项组.back().词面!="？") return false;
        模式.组成项组.back().词面="。";
        模式.组成项组.insert(模式.组成项组.begin(),
            {{W::固定词面,"请",{}},{W::固定词面,"查出",{}}});
        诊断.记("publish-fixed-word");
        for (const auto* 字 : {"请","查出","。"}) {
            const auto 发布词=词.建立或取得词条({lang,严格UTF8字节精确规范化合同节点,字,std::nullopt});
            if (!发布词.词条节点) return false;
        }
        const auto 登记模式=语言.建立或取得表达模式(lang,登记结构.信息->节点,模式,版本,词);
        诊断.记("publish-mode",static_cast<int>(登记模式.状态),登记模式.信息 ? 1u : 0u);
        if (登记模式.状态!=KS::已完成 || !登记模式.信息) return false;
        const auto 模式id=登记模式.信息->节点;
        诊断.模式=模式id.值;

        const auto 窗=外设.建立或取得对话框场景(会话,窗名);
        诊断.记("session-window");
        if (!窗.定位) return false;
        const auto 确认=外设.明确确认本次网页交互(会话,窗名);
        诊断.记("session-confirm",static_cast<int>(确认.状态),确认.确认 ? 1u : 0u);
        if (确认.状态!=新外设事实状态::已完成 || !确认.确认) return false;
        const auto 现场=外设.读取已确认临时场景来源(会话,窗名);
        const auto& c=现场.确认;
        诊断.记("session-source",static_cast<int>(c.状态),现场.本窗外设对端 ? 1u : 0u);
        if (c.状态!=新外设事实状态::已完成 || !c.场景 || !c.窗口 || !c.确认 || !现场.本窗外设对端)
            return false;
        const auto 内部=当前->世界树.采用已确认临时交互场景({*c.场景,*c.窗口,*c.确认,*现场.本窗外设对端});
        诊断.记("session-adopt",static_cast<int>(内部.状态),内部.信息 ? 1u : 0u);
        if (内部.状态!=新场景范围成员读取状态::已完成 || !内部.信息 || 内部.信息->自我!=self
            || 内部.信息->本窗对端==self) return false;
        const auto 说话者=内部.信息->本窗对端;
        当前->接收认知.装配本窗认知(当前->世界树);
        const auto 接纳=当前->接收认知.登记会话语境({std::string(会话),std::nullopt,*装配.世界树->世界树根场景,lang,self});
        using CS=接收认知语境接纳状态;
        诊断.记("session-register",static_cast<int>(接纳));
        if (接纳!=CS::已登记 && 接纳!=CS::精确重复) return false;
        struct 会话守卫 {
            接收需求认知服务& 服务;
            std::string_view 会话;
            ~会话守卫() { 服务.封存会话(会话); }
        } 会话结束{当前->接收认知,会话};

        using 语言场景转换内部::读取概念当前名称完整;
        using 语言场景转换内部::读取状态;
        const auto 正式名称=[&](稳定编码 节点)->std::optional<std::string>{
            const auto n=读取概念当前名称完整(节点,lang,词,服务.名称关系服务,
                服务.存在概念服务,服务.特征概念服务);
            if (n.状态!=读取状态::已完成 || n.完整普通名称材料组.size()!=1) return {};
            return n.完整普通名称材料组.front().词条.规范化词面;
        };
        const auto 验证=[&](稳定编码 对象,std::uint64_t 序,RS 预期)->bool{
            诊断.序=序;
            诊断.记("input-entity-ft");
            const auto E读=服务.存在服务.读取存在身份保护(对象);
            const auto FT读=服务.特征服务.读取正式特征类型保护(ft);
            if (!E读.信息 || E读.预期节点组.empty() || !FT读.信息 || FT读.保护.empty()
                || FT读.信息->完整域.单位!=std::optional{单位}) return false;
            const auto E文=正式名称(E读.信息->专属存在概念节点), C文=正式名称(ft);
            诊断.记("input-names",-1,static_cast<std::size_t>(E文.has_value())+C文.has_value());
            if (!E文 || !C文 || 入站类型名.完整普通名称材料组.size()!=1
                || *C文!=入站类型名.完整普通名称材料组.front().词条.规范化词面) return false;
            const auto 正文="请查出"+*E文+"的"+*C文+"是多少。";
            const auto 采样=std::chrono::duration_cast<std::chrono::nanoseconds>(
                std::chrono::system_clock::now().time_since_epoch()).count();
            const 新状态强时间 送达时间{新状态时间语义::实例绝对UTC,采样+1'000'000};
            const 新外设消息来源键 消息键{会话,窗名,新外设消息方向::接收,序};
            const auto 窗口来源=外设.读取对话框来源(窗.定位->窗口节点);
            诊断.记("input-window-source",-1,
                (窗口来源 ? 1u : 0u) | (窗口来源 && 窗口来源->定位==*窗.定位 ? 2u : 0u)
                | (窗口来源 && 窗口来源->公开宿主会话==会话 && 窗口来源->对话框标识==窗名 ? 4u : 0u));
            if (!窗口来源 || 窗口来源->定位!=*窗.定位 || 窗口来源->公开宿主会话!=会话
                || 窗口来源->对话框标识!=窗名) return false;
            const auto 送达=外设.更新接收(*窗.定位,序,正文,送达时间);
            诊断.记("input-deliver",static_cast<int>(送达));
            if (送达!=新外设事实状态::已完成) return false;
            const auto 消息=外设.查找消息(消息键);
            const bool 同源=消息 && 消息->来源==消息键;
            const bool 同窗=消息 && 消息->窗口节点==窗.定位->窗口节点 && 消息->场景节点==窗.定位->场景节点;
            const bool 同时=消息 && 消息->正式记录时间==送达时间;
            const bool 同文=消息 && 消息->UTF8正文==正文;
            诊断.记("input-read-message",static_cast<int>(送达),
                (消息 ? 1u : 0u)|(同源 ? 2u : 0u)|(同窗 ? 4u : 0u)|(同时 ? 8u : 0u)|(同文 ? 16u : 0u));
            if (!消息 || !同源 || !同窗 || !同时 || !同文) {
                std::size_t 同前缀=0;
                if (消息) {
                    const auto 共长=(std::min)(正文.size(),消息->UTF8正文.size());
                    while (同前缀<共长 && 正文[同前缀]==消息->UTF8正文[同前缀]) ++同前缀;
                    const auto 按身份=外设.读取消息保护(消息->消息节点);
                    const auto 材料=服务.特征值服务.读取特征值保护(消息->正文材料节点);
                    const auto* 材料文=材料.信息 ? std::get_if<std::string>(&材料.信息->材料) : nullptr;
                    std::printf("REL-25094-READBACK-DIFF byMaterial=%d sameWithKey=%u sameExpected=%u\n",
                        static_cast<int>(材料.状态),static_cast<unsigned>(材料文 && *材料文==消息->UTF8正文),
                        static_cast<unsigned>(材料文 && *材料文==正文));
                    std::printf("REL-25094-READBACK-DIFF byId=%d proof=%zu sameWithKey=%u sameExpected=%u\n",
                        static_cast<int>(按身份.状态),按身份.完整保护.size(),
                        static_cast<unsigned>(按身份.消息 && 按身份.消息->来源==消息键
                            && 按身份.消息->正文材料节点==消息->正文材料节点
                            && 按身份.消息->UTF8正文==消息->UTF8正文),
                        static_cast<unsigned>(按身份.消息 && 按身份.消息->UTF8正文==正文));
                }
                std::printf("REL-25094-READBACK-DIFF expectedBytes=%zu actualBytes=%zu equalPrefixBytes=%zu\n",
                    正文.size(),消息 ? 消息->UTF8正文.size() : 0u,同前缀);
                return false;
            }

            const auto 标量=static_cast<std::uint64_t>(std::ranges::count_if(正文,
                [](unsigned char b){return (b&0xc0u)!=0x80u;}));
            const 新接收认知来源键 键{消息->消息节点,0,标量,{}};

            // 必须由生产队列消费该独立隔离会话。不可因没有回执而改走手工发表。
            const auto 入站前角色=语言.读取正式消息角色(消息->消息节点,新外设消息方向::接收);
            const auto 角色证据=(入站前角色.信息 ? 1u : 0u)
                | (入站前角色.信息 && 入站前角色.信息->事实 ? 2u : 0u)
                | (入站前角色.信息 && 入站前角色.信息->说话者==说话者 ? 4u : 0u)
                | (入站前角色.信息 && 入站前角色.信息->受话者==self ? 8u : 0u)
                | (入站前角色.信息 && 入站前角色.信息->内部交互场景==内部.信息->场景 ? 16u : 0u);
            std::printf("REL-25094-PRE-DISPATCH roleStatus=%d roleBits=%u\n",
                static_cast<int>(入站前角色.状态),角色证据);
            std::fflush(stdout);
            std::optional<接收需求认知观察> 观察;
            诊断.记("intake-dispatch");
            try {
                auto o=当前->接收认知.推进一次({});
                诊断.记("intake-call-return",o ? static_cast<int>(o->阶段) : -1,
                    (o ? 1u : 0u) | (o && o->M==消息->消息节点 ? 2u : 0u)
                    | (o && o->U ? 4u : 0u) | (o && o->D ? 8u : 0u));
                if (!o || o->M!=消息->消息节点) return false;
                观察=std::move(o);
            } catch (const std::logic_error& x) {
                // 仅按字节比较项目固定文案；不输出 what()、正文、词面或运行材料。
                constexpr std::pair<std::string_view,const char*> 项目静态类别[] {
                    {"scene inbound record enumeration failed","queue-read"},
                    {"sealed scene question does not resolve its original message","queue-sealed-source"},
                    {"answer source role read incomplete","reply-role"},
                    {"prior sent question transport evidence incomplete","reply-transport"},
                    {"formal cognition claim missing","cognition-owner"},
                    {"inbound word lookup incomplete","lexical-word"},
                    {"inbound name material unavailable","lexical-name"},
                    {"query lexical evidence malformed","lexical-segments"},
                    {"proper name concept read corrupt","name-concept"},
                    {"proper name concept and existence identity differ","name-existence-pair"},
                    {"proper name existence identity protection missing","name-existence-proof"},
                    {"proper name identity reverse read failed","name-reverse"},
                    {"proper name reality scope unavailable","name-reality-scope"},
                    {"formal statement knowledge read incomplete","mode-list"},
                    {"formal statement structure missing","mode-structure"},
                    {"statement message role evidence invalid","role-message-protection"},
                    {"statement source scene unavailable","role-language-scene"},
                    {"formal query slot mapping missing","slot-mapping"},
                    {"formal query feature type evidence unavailable","slot-feature-type"},
                    {"meaning template query lacks a type source","slot-query-type-source"},
                    {"formal relation evidence invalid","relation-proof"},
                    {"含义网结构不合法","meaning-shape"},
                    {"instantiated query relation missing","meaning-relation"},
                    {"formal fact question mode catalog evidence unavailable","catalog-protection"},
                    {"formal query lost its registered pattern","pattern-missing"},
                    {"formal query lost its open slot","pattern-open-slot"},
                    {"formal question knowledge read invalid","owner-question-knowledge"},
                    {"question mode protection unavailable","owner-mode-proof"},
                    {"formal fact question feature evidence unavailable","owner-feature-proof"},
                    {"formal read-only request definition is invalid","owner-readonly-definition"},
                    {"formal fact question relation evidence invalid","owner-relation-invalid"},
                    {"formal fact question relation evidence missing","owner-relation-missing"},
                    {"formal statement mode catalog unavailable","owner-catalog"},
                    {"formal statement catalog omitted its language","owner-catalog-language"},
                    {"表达组织知识或出站含义记录结构不一致","owner-serialized-graph"},
                    {"adopted formal language differs from owner readback","owner-independent-readback"},
                };
                constexpr std::pair<std::string_view,const char*> 步骤类别[] {
                    {"正在读取正式会话语境","context"},
                    {"正在建立或取得正式原文来源","original-source"},
                    {"正在读取原问并尝试绑定所求信息","associated-reply"},
                    {"正在读取或保存正式认知主张","cognition"},
                    {"正在读取或保存正式身份含义","identity"},
                    {"正在读取或保存正式语言表达","language-expression"},
                    {"正在读取或采用正式需求含义","demand"},
                    {"正在需求所有者读取或建立被认知需求","demand-owner"},
                };
                const auto 对照=[](const auto& 表,std::string_view s,const char* 否则) {
                    const auto i=std::ranges::find_if(表,[&](const auto& 项){return 项.first==s;});
                    return i==std::end(表) ? 否则 : i->second;
                };
                const auto 最近=当前->接收认知.读取最近观察();
                const bool 同消息=最近 && 最近->M==消息->消息节点;
                const auto* 固定步骤=同消息 ? 对照(步骤类别,最近->原因,"unlisted-step") : "no-current-message-step";
                const auto* 类别=对照(项目静态类别,x.what(),
                    dynamic_cast<const std::out_of_range*>(&x) ? "stl-out-of-range" : "unlisted-logic");
                std::printf("REL-25094-INTAKE-TRACE category=%s checkpoint=%s sameMessage=%u observedPhase=%d\n",
                    类别,固定步骤,static_cast<unsigned>(同消息),同消息 ? static_cast<int>(最近->阶段) : -1);
                std::fflush(stdout);
                诊断.记("intake-exception-logic-error");
                throw;
            } catch (const std::runtime_error&) {
                诊断.记("intake-exception-runtime-error");
                return false;
            } catch (const std::exception&) {
                诊断.记("intake-exception-std");
                return false;
            } catch (...) {
                诊断.记("intake-exception-other");
                return false;
            }
            诊断.记("intake-observation",static_cast<int>(观察->阶段),
                观察->U ? 1u : 0u);
            if (!观察 || 观察->阶段!=接收需求认知阶段::已保存场景信息 || !观察->U || 观察->D
                || 观察->待交接请求 || 观察->待交接前置输入) return false;
            // 和既有生产入站夹具一致，先由正式接收调度消费，随后独立核对角色材料。
            const auto 真实角色=语言.读取正式消息角色(消息->消息节点,新外设消息方向::接收);
            诊断.记("after-intake-message-roles",static_cast<int>(真实角色.状态),
                (真实角色.信息 && 真实角色.信息->事实 ? 1u : 0u) |
                (真实角色.信息 && 真实角色.信息->说话者==说话者 ? 2u : 0u) |
                (真实角色.信息 && 真实角色.信息->受话者==self ? 4u : 0u));
            if (真实角色.状态!=新接收指代调用状态::已完成 || !真实角色.信息 || !真实角色.信息->事实
                || 真实角色.信息->说话者!=说话者 || 真实角色.信息->受话者!=self) return false;
            const auto& 原因=观察->原因;
            诊断.记("intake-receipt",static_cast<int>(观察->阶段));
            const auto 回执=预期==RS::已完整枚举
                ? "已取得受保护的待求项：I64=23；单位="+std::to_string(单位.值) : std::string("当前值未知");
            if (原因.find(回执)==std::string::npos) {
                std::printf("REL-25094-OBSERVATION %s\n",原因.c_str());
                return false;
            }
            const auto 回读=语言.读取正式接收统一含义(键);
            诊断.记("source-readback",static_cast<int>(回读.状态),回读.完整保护.size());
            if (回读.状态!=AS::已采用 || !回读.信息 || 回读.完整保护.empty()
                || 回读.信息->节点!=*观察->U || 回读.信息->来源!=键
                || 回读.信息->原文材料!=消息->正文材料节点 || 回读.信息->说话者!=说话者
                || 回读.信息->受话者!=self || !回读.信息->网.所属语言场景
                || 回读.信息->网.所属语言场景!=观察->S
                || 语言.读取接收需求含义(键).状态!=AS::未找到) return false;
            const auto 当前模式=语言.获取表达模式(模式id,词);
            const auto 当前结构=语言.获取结构概念(登记结构.信息->节点);
            诊断.记("read-mode-structure",static_cast<int>(当前模式.状态),当前结构.完整保护.size());
            if (当前模式.状态!=KS::已完成 || !当前模式.信息 || 当前模式.完整保护.empty()
                || 当前结构.状态!=KS::已完成 || !当前结构.信息 || 当前结构.完整保护.empty()
                || !当前结构.信息->定义.含义网模板) return false;
            const auto& d=当前结构.信息->定义;
            const std::array<正式含义模式视图,1> 视图{{{*当前模式.信息,*d.含义网模板,d.含义角色组,false,true}}};
            const auto 对应=投影正式句式句型对应(视图.front(),所有者);
            诊断.记("project-pattern",static_cast<int>(对应.状态),对应.项组.size());
            if (对应.状态!=RS::已读取 || 对应.项组.size()!=1 || 对应.句型读据.empty()) return false;
            const auto& 槽=对应.项组.front();
            const auto 登记句型=取语言身份(r,U::祈使,{0,1},{2});
            if (!登记句型 || 槽.用途!=新表达用途::祈使 || 槽.关系!=r || 槽.句型!=*登记句型 ||
                (实际定向语言句型 && 槽.句型!=*实际定向语言句型)
                || 槽.有序路径!=std::vector<std::size_t>{0,0}) return false;
            const auto 核网及回执=[&](const 新语言含义网& 网,bool 已发表)->bool{
                const auto 形状=读取直接只读祈使取值形状(网);
                if (!形状 || 形状->关系->定义!=r || 形状->取值->原文范围组.size()!=3
                    || 形状->取值->所用知识组.size()!=1
                    || (已发表 && 形状->根->所用知识组!=std::vector{模式id})) return false;
                const auto 外参=读取特征取值外参(*形状->关系);
                if (!外参 || 外参->对象->节点!=对象 || 外参->类型->节点!=ft
                    || 外参->值->待求单位!=单位) return false;
                const auto 实=关系.按已登记句型读取(r,槽.句型,{{0,外参->对象->节点},
                    {1,统一关系正式特征类型{外参->类型->节点}}});
                return 实.状态==预期 && 实.已核使用 && 实.已核使用->定义==r && !实.正式读据.empty()
                    && (预期==RS::已完整枚举 ? 实.候选==std::vector<统一关系参数值>{V} : 实.候选.empty());
            };
            诊断.记("check-source-relation");
            if (!核网及回执(回读.信息->网,true)) return false;

            // 正例核对正式出站留档和对应本窗队列，缺值例不得伪造值回答。
            // 入列不等于输送/网页收件，隔离夹具不补造窗口收件时间。
            std::vector<基础联合节点快照> 答复读据;
            const auto 回答=语言.读取出站具体表达(*观察->U,&答复读据);
            const auto 队=外设.读取输出队列(*窗.定位);
            using Q=新外设输出队列状态;
            诊断.记("output-queue",static_cast<int>(队.状态),队.消息组.size());
            if (队.状态!=Q::已读取 && 队.状态!=Q::队列为空) return false;
            const auto 同源答复=[&](const auto& x) { return x.答复原消息==消息->消息节点; };
            const auto 已入列=std::ranges::find_if(队.消息组,同源答复);
            if (预期==RS::已完整枚举) {
                诊断.记("formal-window-answer",static_cast<int>(队.状态),答复读据.size());
                if (!回答 || !回答->所用回答句式 || 回答->来源!=*观察->U || 答复读据.empty()
                    || 已入列==队.消息组.end() || std::ranges::count_if(队.消息组,同源答复)!=1
                    || 已入列->答复正式表达!=回答->节点 || 已入列->UTF8正文!=回答->候选话语原文
                    || 已入列->窗口节点!=窗.定位->窗口节点 || 已入列->场景节点!=窗.定位->场景节点
                    || 已入列->窗口收件时间 || 已入列->关联问题 || 已入列->表达需求) {
                    std::printf("REL-25094-ANSWER-OBSERVATION %s\n",原因.c_str());
                    return false;
                }
                std::printf("REL-WINDOW-ANSWER QUEUED source=%llu meaning=%llu form=%llu output=%llu receipt=not-claimed\n",
                    static_cast<unsigned long long>(消息->消息节点.值),static_cast<unsigned long long>(回答->节点.值),
                    static_cast<unsigned long long>(回答->所用回答句式->值),static_cast<unsigned long long>(已入列->消息节点.值));
            } else if (回答 || 已入列!=队.消息组.end()) {
                诊断.记("unknown-value-must-not-publish");
                return false;
            }

            // 独立出站不使用回读语义的任一绑定。下面仅由正式 E/FT/单位及当前交互双方构造。
            新内容算子 问{};
            问.种类=新内容算子种类::态度;
            问.态度种类=新态度种类::询问;
            问.确认范围=新确认范围::填项内容;
            问.内容引用组={1};
            问.角色组={{"询问者",新绑定指称{I::存在,说话者}},{"受询者",新绑定指称{I::存在,self}}};
            const 新关系含义单元 命题{r,{{0,新绑定指称{I::存在,E读.信息->存在节点}},
                 {1,新绑定指称{I::特征类型,FT读.信息->节点}},
                 {2,新疑问代词实例{0,FT读.信息->节点,0,{}},*FT读.信息->完整域.单位}}};
            新语言含义网 出站{};
            出站.顶层项组={{std::nullopt,新表达用途::祈使,0}};
            出站.内容项组={{0,std::move(问)},{1,命题}};
            const auto 输出角色=[&](const 新语言结构含义角色&,const 正式成文角色材料& 材料)
                ->std::optional<std::string>{
                const auto* 指=std::get_if<新表达指称>(&材料);
                const auto* 绑定=指 ? std::get_if<新绑定指称>(指) : nullptr;
                if (!绑定) return {};
                if (绑定->类别==I::特征类型) return 正式名称(绑定->节点);
                if (绑定->类别!=I::存在) return {};
                const auto 身份=服务.存在服务.读取存在身份保护(绑定->节点);
                if (!身份.信息 || 身份.预期节点组.empty()) return {};
                return 正式名称(身份.信息->专属存在概念节点);
            };
            const auto 独立解析=[&](std::string_view 输入)->正式含义文本解释结果{
                const auto m=语言.获取表达模式(模式id,词);
                if (m.状态!=KS::已完成 || !m.信息 || m.完整保护.empty()) return {};
                const auto s=语言.获取结构概念(m.信息->结构概念节点);
                if (s.状态!=KS::已完成 || !s.信息 || s.完整保护.empty() || !s.信息->定义.含义网模板) return {};
                const auto& sd=s.信息->定义;
                const 正式含义模式视图 当前视图{*m.信息,*sd.含义网模板,sd.含义角色组,false,true};
                return 解释正式特征取值填项(输入,当前视图,
                    [&](const 新语言结构含义角色& 声明,std::optional<std::string_view> 字,
                        std::span<const 新含义原文范围> 范围)->std::optional<正式强类型角色取材>{
                        using PR=新语言知识参数角色;
                        if (!字 && 范围.empty()) {
                            if (声明.参数角色==PR::询求者) return 正式强类型角色取材{RC::存在,新绑定指称{I::存在,说话者},{}};
                            if (声明.参数角色==PR::受询者) return 正式强类型角色取材{RC::存在,新绑定指称{I::存在,self},{}};
                            return {};
                        }
                        if (!字 || 范围.size()!=1) return {};
                        const auto Wd=词.按规范化词面查询保护(lang,严格UTF8字节精确规范化合同节点,std::string(*字));
                        if (!Wd.信息 || Wd.完整保护.empty()) return {};
                        const auto 名=语言场景转换内部::读取词条普通名称完整(Wd.信息->节点,lang,词,
                            服务.名称关系服务,服务.存在概念服务,服务.特征概念服务);
                        if (名.状态!=读取状态::已完成) return {};
                        const bool 是类型=声明.参数角色==PR::特征类型;
                        if (!是类型 && 声明.参数角色!=PR::主体) return {};
                        std::set<稳定编码> 候选;
                        for (const auto& n:名.完整普通名称材料组) {
                            const auto C=n.名称关系.概念节点;
                            if (是类型) {
                                const auto t=服务.特征服务.读取正式特征类型保护(C);
                                if (t.信息 && !t.保护.empty() && t.信息->完整域.材料类型==特征概念材料物理类型::I64标量)
                                    候选.insert(t.信息->节点);
                            } else {
                                const auto c=服务.存在概念服务.读取普通存在概念定义保护(C);
                                if (!c.信息 || c.信息->种类!=存在概念种类::专属 || !c.信息->对应存在节点) continue;
                                const auto e=服务.存在服务.读取存在身份保护(*c.信息->对应存在节点);
                                if (e.信息 && !e.预期节点组.empty() && e.信息->专属存在概念节点==C)
                                    候选.insert(e.信息->存在节点);
                            }
                        }
                        if (候选.size()!=1) return {};
                        return 正式强类型角色取材{是类型 ? RC::I64标量特征类型 : RC::存在,
                            新绑定指称{是类型 ? I::特征类型 : I::存在,*候选.begin()},{范围.front()}};
                    },服务.特征服务,关系,{});
            };
            const auto 成文=按正式含义模板成文并回读(出站,视图,输出角色,独立解析);
            诊断.记("outbound-independent-readback",static_cast<int>(成文.状态),成文.独立回读 ? 1u : 0u);
            if (成文.状态!=表达模式匹配状态::已完成 || 成文.正文!=正文 || !成文.独立回读
                || 成文.独立回读->模式!=模式id || 成文.独立回读->关系读据.empty()
                || !正式含义语义等价(出站,成文.独立回读->含义网)
                || !核网及回执(成文.独立回读->含义网,false)) return false;

            // 只验证候选与只读所有者的拒绝；不将真实执行/目标请求交给治理。
            for (const auto& 反例 : {std::string("请执行加热方法。"),
                "请把"+*E文+"的"+*C文+"设为23摄氏度。",*E文+"的"+*C文+"是多少？"}) {
                const auto 反=独立解析(反例);
                诊断.记("negative-surface",static_cast<int>(反.状态),反.候选组.size());
                if (反.状态!=表达模式匹配状态::已完成 || !反.候选组.empty()) return false;
            }
            // 同一只读候选即使人为换为执行或达成态度，也只能被拒绝，不能占用任何新源键。
            for (const auto 态度 : {新态度种类::请求执行,新态度种类::请求达成}) {
                auto 假网=回读.信息->网;
                假网.身份.reset();
                const auto 根=std::ranges::find(假网.内容项组,假网.顶层项组.front().内容引用,&新含义内容项::编号);
                auto& 假问=std::get<新内容算子>(根->内容);
                假问.态度种类=态度;
                假问.确认范围.reset();
                假问.角色组={{"提出者",新绑定指称{I::存在,说话者}},{"受请求者",新绑定指称{I::存在,self}}};
                诊断.记("negative-keeps-scope",static_cast<int>(态度));
                if (读取直接只读祈使取值形状(假网)) return false;
                const auto 拒绝=语言.建立或取得接收语言疑问(
                    {{},lang,消息->正文材料节点,说话者,self,键,std::move(假网)},回读.完整保护,
                    当前->自然语言世界树,服务.存在服务,服务.存在概念服务,词);
                诊断.记("negative-owner",static_cast<int>(拒绝.状态),static_cast<std::size_t>(态度));
                if (拒绝.状态!=AS::输入拒绝) return false;
            }
            const auto 再读=语言.读取正式接收统一含义(键);
            诊断.记("final-source-readback",static_cast<int>(再读.状态),再读.完整保护.size());
            return 再读.状态==AS::已采用 && 再读.信息 && 再读.信息->节点==回读.信息->节点
                && 再读.信息->网==回读.信息->网 && 语言.读取接收需求含义(键).状态==AS::未找到;
        };
        if (!验证(宿主,1,RS::已完整枚举) || !验证(非,2,RS::当前值未知)) return false;
        诊断.通过=true;
        std::puts("REL-LANGUAGE-READONLY-IMPERATIVE C030-1 PASS known=23 unknown=current-value owner-source-readback independent-text same-window-queue no-governance");
        return true;
    };
    if (!核(核验只读祈使填项(),"25094 production read-only imperative and independent generation/readback")) return false;
    if (语言定向==25094u) return 定向成功();
    }
    if (语言定向) return false; // 定向语言绝不进入聚合/基础计数。

    if (!核(核验句式多句型(),"isolated formal multi-relation form and ordered shared slot reverse lookup")) return false;
    return std::nullopt;
}
}
