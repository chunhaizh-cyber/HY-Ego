#include "验证.先天句型.内部.h"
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
#include "领域/新_二次特征类.h"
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
#include <limits>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace 海中鱼巣 {

namespace {
// 具名入口只在同一线程的夹具调用期间选择验收分支，不改变原 friend 签名。
thread_local bool 验证登记句型调用 = false;
// 仅具名隔离基础验收使用；普通应用和旧汇总验收不读取选择范围。
thread_local const std::set<稳定编码>* 定向基础句型身份组 = nullptr;
thread_local std::uint64_t 定向语言句型身份 = 0;
// Only the separate formal-claim fixture consumes this option.
thread_local bool 定向B003主张 = false;
thread_local bool 定向B003接收 = false;
thread_local bool 定向B003出站 = false;
thread_local bool 定向有源需求准备 = false;
thread_local bool 定向多句型 = false;
thread_local std::string_view 定向单关系;
thread_local std::uint8_t 定向类型化新批 = 0;
thread_local bool 定向验证方法结果证据新批 = false;
thread_local std::uint8_t 定向普通X新批 = 0;
}

bool 验证已登记采用需求服务联接() {
    using namespace 句型隔离验收内部;
    using RS = 统一关系状态;
    const auto 装配 = 构造普通应用上下文();
    struct 回收作用域 { ~回收作用域() { 回收普通应用上下文(); } } 回收;
    const auto 当前 = 取得已装配句型夹具借用();
    const auto 核 = [](bool 通过, const char* 项) {
        std::printf("REL-ADOPTED-SERVICE %s %s\n", 通过 ? "PASS" : "FAIL", 项);
        std::fflush(stdout);
        return 通过;
    };
    if (!核(装配.成功() && 当前 && 装配.自我 && 装配.自我->完成服务需求
        && 装配.第一权限人存在节点 && 装配.自我->服务根需求, "isolated formal owners")) return false;
    auto& 服务 = 当前->世界事实;
    auto& 需求 = 当前->需求服务;
    auto& 任务 = 当前->任务服务;
    const auto 人 = *装配.第一权限人存在节点;
    const auto 父 = *装配.自我->完成服务需求;
    const auto 父任务 = 任务.建立或取得任务(父);
    const auto 无关任务 = 任务.建立或取得任务(*装配.自我->服务根需求);
    if (!核(父任务.任务节点 && 无关任务.任务节点
        && 需求.配置服务要求采用来源已核验(父,*父任务.任务节点,任务) == 新需求操作状态::已修改,
        "formal adoption source configured without starting governance threads")) return false;
    const auto 温度 = 服务.特征服务.建立或取得先天温度类型概念();
    if (!核(温度.信息.has_value(), "formal temperature type")) return false;
    新需求目标定义 目标{};
    目标.目标特征类型概念节点 = 温度.信息->节点;
    目标.目标形式 = 新需求目标形式::变化方向;
    目标.目标变化方向 = 新需求变化方向::增加;
    const auto 建确认 = [&](std::string_view 会话, const 新需求目标定义& t) -> std::optional<稳定编码> {
        const auto u = 当前->服务要求.建立或取得理解({std::string(会话),人,人,t,{}});
        if (!u.理解) return {};
        const auto c = 当前->服务要求.确认理解(会话,人,u.理解->节点);
        return c.确认 ? std::optional<稳定编码>{c.确认->节点} : std::nullopt;
    };
    const auto 另需 = 需求.建立或取得普通需求({父,人,目标,新需求来源类型::本能定义,{}});
    if (!核(另需.需求节点 && 另需.需求列表项节点, "distinct formal demand with matching target")) return false;
    const auto C = 建确认("isolated-relation-adoption",目标);
    if (!核(C.has_value(), "formal fixed confirmation")) return false;
    关系概念类 所有者;
    const auto 定义 = 所有者.按底册编号读取关系定义("C082-1");
    const auto 合取 = std::ranges::find_if(定义.闭包, [](const auto& x) {
        const auto* d = std::get_if<统一关系声明体>(&x.定义.体);
        return d && d->子项.size() == 2;
    });
    if (!核(定义.状态 == RS::已读取 && 合取 != 定义.闭包.end(), "original composite definition")) return false;
    关系处理服务 关系(所有者,服务.存在服务,服务.特征服务,&需求,&任务,&当前->外设世界树,&服务.状态服务,&服务.动态服务,&服务.场景服务,&服务.名称关系服务,&服务.词服务,&当前->方法服务,&当前->内部治理世界.治理场景读取服务(),&当前->世界树,&服务.因果服务,&服务.特征值服务,当前->正式信息读取.get(),&服务.二次特征概念服务,&当前->自然语言世界树,&服务.语言服务,&当前->外设世界树);
    const auto 查询 = [&](稳定编码 c, 稳定编码 t) {
        return 关系.判断关系({合取->身份,{{0,统一关系服务确认{c}},{1,统一关系任务{t}}}});
    };
    const auto 同视图 = [](const auto& r) { return !r.正式读据.empty()
        && 全局基础数据集.核验联合节点预期(r.正式读据) == 基础节点组追加状态::已完成; };
    const auto 未采用 = 查询(*C,*无关任务.任务节点);
    if (!核(未采用.状态 == RS::确认未采用 && 同视图(未采用), "fixed confirmation without adoption")) return false;
    const auto 采用 = 需求.建立或取得服务要求需求已核验(*C);
    if (!核(采用.建立结果 && 采用.建立结果->需求节点 && 采用.建立结果->需求节点 != 另需.需求节点
        && 采用.建立结果->需求列表项节点 == 另需.需求列表项节点, "formal adoption distinct from establishing demand")) return false;
    const auto 无任务 = 查询(*C,*无关任务.任务节点);
    if (!核(无任务.状态 == RS::需求无服务任务 && 同视图(无任务), "adopted demand without service task")) return false;
    const auto T = 任务.建立或取得任务(*另需.需求节点);
    if (!核(T.任务节点 && 任务.读取任务所属需求(*T.任务节点).需求节点 == 另需.需求节点,
        "task established for other member of same item")) return false;
    const auto 同项 = 查询(*C,*T.任务节点);
    const auto 不同任务 = 查询(*C,*无关任务.任务节点);
    if (!核(同项.状态 == RS::成立 && 同项.见证.size() == 1 && 同项.见证.front().size() == 3
        && 同项.见证.front().back() == 统一关系绑定{2,统一关系需求{*采用.建立结果->需求节点}}
        && 不同任务.状态 == RS::不成立 && 同视图(同项) && 同视图(不同任务),
        "shared adopted demand; unrelated task rejected")) return false;

    if (验证登记句型调用) {
        using U = 新表达用途;
        std::set<稳定编码> 本场定向身份;
        struct 本场身份恢复 final {
            const std::set<稳定编码>* 原 = 定向基础句型身份组;
            ~本场身份恢复() { 定向基础句型身份组 = 原; }
        } 恢复定向身份;
        if (定向验证方法结果证据新批) {
            if (!定向基础句型身份组 || 定向基础句型身份组->size()>18) return false;
            本场定向身份=*定向基础句型身份组;
            const auto R=所有者.按底册编号读取关系定义("B207-2");
            if (R.状态!=RS::已读取 || R.闭包.size()!=1 || R.读据.empty()) return false;
            const auto rel=R.闭包.front().身份;
            const auto 正式句型=所有者.读取先天句型组(rel);
            if (正式句型.状态!=RS::已读取 || 正式句型.读据.empty()) return false;
            for (const auto 用途:{U::疑问,U::祈使}) {
                const auto 匹配=[&](const auto& p) {
                    return p.关系==rel && p.用途==用途 && p.输入角色位==std::vector<std::int64_t>{0,1,2}
                        && p.待求角色位.empty();
                };
                const auto p=std::ranges::find_if(正式句型.句型组,匹配);
                if (p==正式句型.句型组.end() || std::ranges::count_if(正式句型.句型组,匹配)!=1
                    || !本场定向身份.insert(p->身份).second) return false;
                std::printf("REL-PATTERN-TARGET EXPECTED relation=B207-2 use=%s id=%llu\n",
                    用途==U::疑问 ? "question" : "imperative",static_cast<unsigned long long>(p->身份.值));
            }
            定向基础句型身份组=&本场定向身份;
        }
        if (定向普通X新批) {
            const auto n=定向普通X新批==2 ? 4u : 2u;
            if (!定向基础句型身份组 || 定向基础句型身份组->size()+n>20u) return false;
            本场定向身份=*定向基础句型身份组;
            const auto 接=[&](std::string_view 底册) {
                const auto R=所有者.按底册编号读取关系定义(底册);
                if (R.状态!=RS::已读取 || R.闭包.size()!=1 || R.读据.empty()) return false;
                const auto rel=R.闭包.front().身份;
                const auto G=所有者.读取先天句型组(rel);
                if (G.状态!=RS::已读取 || G.读据.empty()) return false;
                for (const auto u:{U::疑问,U::祈使}) {
                    const auto match=[&](const auto& p) {
                        return p.关系==rel && p.用途==u && p.输入角色位==std::vector<std::int64_t>{0,1}
                            && p.待求角色位.empty();
                    };
                    const auto p=std::ranges::find_if(G.句型组,match);
                    if (p==G.句型组.end() || std::ranges::count_if(G.句型组,match)!=1
                        || !本场定向身份.insert(p->身份).second) return false;
                    std::printf("REL-PATTERN-TARGET EXPECTED relation=%.*s use=%s id=%llu\n",
                        static_cast<int>(底册.size()),底册.data(),u==U::疑问 ? "question" : "imperative",
                        static_cast<unsigned long long>(p->身份.值));
                }
                return true;
            };
            if (!接("B062-4") || (定向普通X新批==2 && !接("B065-3"))) return false;
            定向基础句型身份组=&本场定向身份;
        }
        if (定向类型化新批) {
            if (!定向基础句型身份组 || 定向基础句型身份组->size()+2u>20u) return false;
            本场定向身份=*定向基础句型身份组;
            const std::string_view 编号=定向类型化新批==1 ? "B060-1" : "B045-2";
            const std::vector<std::int64_t> 输入=定向类型化新批==1 ? std::vector<std::int64_t>{0,1}
                : std::vector<std::int64_t>{0,1,2};
            const auto 读=所有者.按底册编号读取关系定义(编号);
            if (读.状态!=RS::已读取 || 读.读据.empty() || 读.闭包.size()!=1) return false;
            const auto R=读.闭包.front().身份;
            const auto 组=所有者.读取先天句型组(R);
            if (组.状态!=RS::已读取 || 组.读据.empty()) return false;
            for (const auto 用途:{U::疑问,U::祈使}) {
                const auto 匹配=[&](const auto& p) {
                    return p.关系==R && p.用途==用途 && p.输入角色位==输入
                        && p.待求角色位.empty();
                };
                const auto p=std::ranges::find_if(组.句型组,匹配);
                if (p==组.句型组.end() || std::ranges::count_if(组.句型组,匹配)!=1
                    || !本场定向身份.insert(p->身份).second) return false;
                std::printf("REL-PATTERN-TARGET EXPECTED relation=%.*s use=%s id=%llu\n",
                    static_cast<int>(编号.size()),编号.data(),用途==U::疑问 ? "question" : "imperative",static_cast<unsigned long long>(p->身份.值));
            }
            定向基础句型身份组=&本场定向身份;
        }
        using B = 统一关系绑定;
        using P = 统一关系参数值;
        if (!装配.世界树 || !装配.世界树->世界树根场景 || !装配.自我->自我存在
            || !温度.信息->完整域.单位) return 核(false,"pattern fixture owners and unit");
        const auto 场景 = *装配.世界树->世界树根场景;
        const auto 整体 = 服务.场景服务.建立区间成员存在(场景,{});
        if (!整体.存在节点 || !整体.专属存在概念节点) return 核(false,"pattern whole");
        const auto 部分 = 服务.场景服务.建立区间成员存在(场景,{整体.存在节点,{}});
        const auto 另一部 = 服务.场景服务.建立区间成员存在(场景,{整体.存在节点,{}});
        const auto 非部分 = 服务.场景服务.建立区间成员存在(场景,{});
        const auto ft = 温度.信息->节点;
        const auto 单位 = *温度.信息->完整域.单位;
        const auto 值体 = 服务.场景服务.建立成员存在(场景,{{},{{ft,23}}},
            新状态强时间{新状态时间语义::实例绝对UTC,1});
        if (!部分.存在节点 || !另一部.存在节点 || !非部分.存在节点 || !非部分.专属存在概念节点
            || !值体.存在节点 || 值体.初始状态节点组.size() != 1)
            return 核(false,"pattern existence and temperature material");
        const auto 状态 = 服务.状态服务.获取状态(值体.初始状态节点组.front());
        const auto 先天 = 服务.特征概念服务.获取先天特征概念();
        if (!状态 || !先天) return 核(false,"pattern feature identity");
        const auto 无值 = 服务.存在服务.添加无当前值特征(*非部分.存在节点,ft);
        const auto 他型 = 服务.存在服务.添加无当前值特征(*值体.存在节点,先天->RGB颜色);
        新待完善被认知需求建立请求 定向需求{};
        定向需求.需求主体存在节点 = *装配.自我->自我存在;
        定向需求.已知目标.目标存在节点 = *部分.存在节点;
        const auto 目标需求 = 需求.建立待完善被认知需求(定向需求);
        if (!无值.特征节点 || !他型.特征节点 || !目标需求.需求节点)
            return 核(false,"pattern held Features and exact demand target");

        const auto E = *整体.存在节点, 部 = *部分.存在节点, 他 = *另一部.存在节点;
        const auto 非 = *非部分.存在节点, 宿主 = *值体.存在节点;
        const auto EC = 统一关系存在概念{*整体.专属存在概念节点};
        const auto 非EC = 统一关系存在概念{*非部分.专属存在概念节点};
        auto& 语言场景服务 = 当前->自然语言世界树;
        const auto 语言实例场景 = 语言场景服务.建立空场景();
        if (!核(语言实例场景.状态 == 新自然语言场景操作状态::已建立 && 语言实例场景.场景节点,
            "formal language instance scene")) return false;
        const auto 语言实例 = 语言场景服务.实例化概念(*语言实例场景.场景节点,EC.身份);
        if (!核(语言实例.成功() && 语言实例.实例 && 语言实例.实例->概念节点 == EC.身份
            && 语言实例.实例->所属场景节点 == *语言实例场景.场景节点 && 语言实例.实例->节点 != E,
            "formal language concept source")) return false;
        const auto 语言实例独读 = 语言场景服务.读取复制场景(*语言实例场景.场景节点);
        if (!核(语言实例独读.状态 == 新自然语言场景结构比较状态::已完成 && 语言实例独读.信息
            && !语言实例独读.完整保护.empty() && 语言实例独读.信息->概念实例组.size() == 1
            && 语言实例独读.信息->概念实例组.front() == *语言实例.实例,
            "independent language concept source readback")) return false;
        const auto 语言E = 语言实例.实例->节点;
        const auto F = 统一关系特征实例{状态->来源实例特征节点};
        const auto 空F = 统一关系特征实例{*无值.特征节点};
        const auto FT = 统一关系正式特征类型{ft};
        const auto V = 统一关系带单位I64{23,单位}, 错V = 统一关系带单位I64{24,单位};
        const auto D = 统一关系需求{*目标需求.需求节点};
        const auto 确认 = 统一关系服务确认{*C};
        const auto 同项任务 = 统一关系任务{*T.任务节点};
        const auto 异项任务 = 统一关系任务{*无关任务.任务节点};
        const auto 采用D = 统一关系需求{*采用.建立结果->需求节点};
        const auto 建立D = 统一关系需求{*另需.需求节点};
        const auto 他目标D = 统一关系需求{*装配.自我->服务根需求};
        const auto 缺失D = 需求.获取需求(采用D.身份);
        const auto 缺失对象 = 缺失D ? 服务.存在服务.获取存在(缺失D->目标存在节点) : std::nullopt;
        std::vector<基础联合节点快照> 缺失源保护;
        const auto 缺失源任务 = 任务.读取任务服务需求集保护(同项任务.身份,缺失源保护);
        if (!核(缺失D && 缺失对象 && 有效(缺失对象->专属存在概念节点)
            && 缺失D->目标.目标特征类型概念节点 == ft && 缺失D->目标.目标形式 == 新需求目标形式::变化方向
            && 缺失D->目标.目标变化方向 == 新需求变化方向::增加
            && 缺失源任务.状态 == 新任务服务需求集状态::已读取 && !缺失源保护.empty()
            && std::ranges::find(缺失源任务.服务需求组,采用D.身份) != 缺失源任务.服务需求组.end(),
            "actual source target, demand and serving task")) return false;
        const auto 缺失差值 = 服务.二次特征概念服务.建立或取得默认二次特征概念(二次特征算法::有向特征差值,
            {{0,二次特征输入角色::左输入,二次特征输入来源种类::特征准确值,ft},
             {1,二次特征输入角色::右输入,二次特征输入来源种类::特征准确值,ft}});
        if (!核(缺失差值.概念节点.has_value(),"formal target difference definition")) return false;
        const auto 缺失方向 = 服务.二次特征概念服务.建立或取得参照结果域概念(*缺失差值.概念节点,
            二次特征结果域种类::大于);
        if (!核(缺失方向.概念节点.has_value(),"formal increasing target domain")) return false;
        新缺失方法登记请求 缺失请求{};
        缺失请求.来源需求节点 = 采用D.身份;
        缺失请求.来源任务节点 = 同项任务.身份;
        缺失请求.目标变化方向概念节点 = 缺失方向.概念节点;
        缺失请求.方法头.作用存在概念组 = {缺失对象->专属存在概念节点};
        缺失请求.方法头.涉及特征类型概念组 = {ft};
        缺失请求.方法头.可能结果概念组 = {*缺失方向.概念节点};
        const auto 缺失登记 = 当前->方法服务.登记缺失方法(缺失请求);
        const auto 缺失独读 = 缺失登记.信息 ? 当前->方法服务.读取缺失方法(缺失登记.信息->方法头节点) : std::nullopt;
        if (!核(缺失独读 && 缺失独读->定义 == 缺失请求,"independent published missing-method source pair")) return false;
        // 只在具名隔离夹具创建独立任务并使用正式召回发表。保留待查找状态，不消费候选或运行方法。
        const auto 召回需求 = 需求.建立或取得普通需求({父,宿主,目标,新需求来源类型::本能定义,{}});
        if (!核(召回需求.需求节点 && *召回需求.需求节点 != 建立D.身份
                && *召回需求.需求节点 != 采用D.身份, "independent ordinary demand on the actual temperature object")) return false;
        const auto 召回任务 = 任务.建立或取得任务(*召回需求.需求节点);
        if (!核(召回任务.任务节点 && *召回任务.任务节点 != 同项任务.身份
                && *召回任务.任务节点 != 异项任务.身份
                && 任务.读取任务所属需求(*召回任务.任务节点).需求节点 == 召回需求.需求节点,
                "independently established recall task with exact own demand")) return false;
        const auto 召回D = 统一关系需求{*召回需求.需求节点};
        const auto 召回T = 统一关系任务{*召回任务.任务节点};
        if (!核(任务.准备任务查找方法(召回T.身份) == 新任务操作状态::已修改,
                "formal isolated recall preparation")) return false;
        const auto 召回 = 任务.查询任务方法候选并发布(召回T.身份);
        using 召回状态 = 新任务治理方法召回状态;
        if (!核(召回.候选材料节点 && (召回.状态 == 召回状态::已发布有候选
                || 召回.状态 == 召回状态::已发布完整无候选),
                "authoritative complete isolated candidate publication")) return false;
        const auto 召回独读 = 任务.读回任务方法候选(召回T.身份,*召回.候选材料节点);
        using 召回读回状态 = 新任务治理候选读回状态;
        const auto 无材料T = 任务.获取任务(异项任务.身份);
        if (!核(召回独读.材料 && (召回独读.状态 == 召回读回状态::已读回有候选
                || 召回独读.状态 == 召回读回状态::已读回完整无候选)
                && 召回独读.材料->任务节点 == 召回T.身份 && 召回独读.材料->需求节点 == 召回D.身份
                && 召回独读.材料->需求目标 == 目标 && 召回独读.材料->查询完整
                && 召回独读.材料->查询.涉及特征类型概念组 == std::vector<稳定编码>{ft}
                && 无材料T && !无材料T->当前候选方法材料节点,
                "independent full candidate source and a task without any material")) return false;
        const auto 召回I = 统一关系任务候选材料{*召回.候选材料节点};
        const auto 缺失事项 = 统一关系缺失方法事项{缺失独读->方法头节点};
        auto 次目标 = 目标;
        次目标.目标变化方向 = 新需求变化方向::减少;
        const auto 未采用C = 建确认("isolated-pattern-unadopted",次目标);
        const auto 无任务C = 建确认("isolated-pattern-without-task",次目标);
        if (!未采用C || !无任务C) return 核(false,"new pattern confirmations");
        const auto 无任务采用 = 需求.建立或取得服务要求需求已核验(*无任务C);
        if (!无任务采用.建立结果 || !无任务采用.建立结果->需求节点)
            return 核(false,"isolated adopted demand without task");
        const auto 读夹具关系 = [&](std::string_view 编号) {
            const auto 读定义 = 所有者.按底册编号读取关系定义(编号);
            稳定编码 R{};
            if (读定义.状态 == RS::已读取 && 读定义.闭包.size() == 1)
                R = 读定义.闭包.front().身份;
            else if (读定义.状态 == RS::已读取) {
                const auto 主 = std::ranges::find_if(读定义.闭包,[&](const auto& d){
                    const auto* 体 = std::get_if<统一关系声明体>(&d.定义.体);
                    return 体 && 体->底册编号 == 编号;
                });
                if (主 != 读定义.闭包.end()) R = 主->身份;
                else if (std::string_view(编号) == "C030-1")
                    R = 所有者.读取首批特征取值身份().身份.value_or(稳定编码{});
            }
            return R;
        };
        // 领域组仅决定在隔离夹具中是否备料；不授予调用权限，不计通过。
        const auto 需要夹具领域 = [&](std::initializer_list<std::string_view> 编号组) {
            if (!定向基础句型身份组) return true;
            for (const auto 编号 : 编号组) {
                const auto R = 读夹具关系(编号);
                if (!有效(R)) continue;
                const auto 组 = 所有者.读取先天句型组(R);
                if (组.状态 != RS::已读取 || 组.读据.empty()) continue;
                if (std::ranges::any_of(组.句型组,[&](const auto& p) {
                    return p.关系==R && (p.用途==U::疑问 || p.用途==U::祈使)
                        && 定向基础句型身份组->contains(p.身份);
                })) return true;
            }
            return false;
        };
        struct 行例 {
            const char* 编号;
            std::int64_t 待求位; // -1 表示两端或全部外参已给定。
            std::vector<B> 输入;
            std::vector<P> 候选;
            std::vector<B> 反例输入{};
            RS 反例预期 = RS::不成立;
            std::vector<B> 未知输入{};
        };
        const auto 直接上位 = 服务.存在概念服务.建立人工抽象存在概念({EC.身份});
        const auto 间接上位 = 直接上位.概念节点 ? 服务.存在概念服务.建立人工抽象存在概念({*直接上位.概念节点}) : 存在概念建立结果{};
        const auto 归组宿主 = 服务.场景服务.建立成员存在(场景,{{},{{ft,23}}},
            新状态强时间{新状态时间语义::实例绝对UTC,2});
        稳定编码 独立父特征{};
        std::optional<稳定编码> 正式子;
        if (归组宿主.初始状态节点组.size() == 1) {
            const auto 首状态 = 服务.状态服务.获取状态(归组宿主.初始状态节点组.front());
            if (首状态) {
                独立父特征 = 首状态->来源实例特征节点;
                const auto 次值 = 服务.特征服务.添加特征值(独立父特征,std::int64_t{100});
                if (次值.状态 == 新特征写入状态::已完成) 正式子 = 次值.接收子特征节点;
            }
        }
        const auto 同虚拟 = 任务.查找任务虚拟存在引用(同项任务.身份);
        const auto 异虚拟 = 任务.查找任务虚拟存在引用(异项任务.身份);
        if (!同虚拟 || !异虚拟 || 同虚拟->虚拟存在节点 == 异虚拟->虚拟存在节点)
            return 核(false,"formal task virtual existences");
        const auto 任务已建 = 统一关系任务治理状态{static_cast<std::int64_t>(新任务状态::已建立)};
        const auto 待找方法 = 统一关系任务治理状态{static_cast<std::int64_t>(新任务状态::待查找方法)};
        const auto 先天需求组 = 服务.存在概念服务.读取先天需求任务方法概念();
        if (!先天需求组.信息) return 核(false,"formal demand category registry");
        const auto 被认知槽 = std::ranges::find(先天需求组.信息->子类与支持定义,208u,
            [](const auto& a) { return a.first; });
        if (被认知槽 == 先天需求组.信息->子类与支持定义.end()) return 核(false,"formal recognized demand category");
        const auto 被认知类 = 统一关系需求结构概念{被认知槽->second};
        if (!当前->中文语言节点) return 核(false,"formal lexical language");
        const auto W0 = 服务.词服务.建立或取得词条({*当前->中文语言节点,
            严格UTF8字节精确规范化合同节点,"隔离句型名称样本",std::nullopt});
        if (!W0.词条节点 || !服务.名称关系服务.建立或取得名称关系(EC.身份,*W0.词条节点).名称关系节点)
            return 核(false,"formal ordinary concept name");
        const auto W = 统一关系名称词条{*W0.词条节点};
        const auto 词条挂接 = 服务.词服务.读取词条特征信息(W.身份);
        if (!核(词条挂接.状态 == 新词条查询状态::已找到 && 词条挂接.信息
            && !词条挂接.信息->特征组.empty(), "independent formal word feature from the existing concept-name attachment")) return false;
        const auto 正式词特征 = 统一关系特征实例{词条挂接.信息->特征组.front().特征节点};
        if (!核(正式词特征.身份 != F.身份, "distinct ordinary instance feature and actual lexical feature")) return false;
        const auto 代id = 当前->读取第三方指代();
        const auto 代名 = 服务.名称关系服务.查询指代概念名称(代id);
        const auto 代名首选 = std::ranges::find_if(代名.信息组,[&](const auto& x){
            return x.角色 == 指代名称角色::首选名称 && x.词条.语言节点 == *当前->中文语言节点;
        });
        if (代名.状态 != 指代名称读取状态::已读取 || 代名首选 == 代名.信息组.end())
            return 核(false,"formal preferred pronoun name in initialization");
        const auto 代 = 统一关系指代概念{代id};
        // 隔离专用已知来源材料，只验证保存的创建来源，不声明外部知识内容或归类。
        const auto 中文ID = *当前->中文语言节点;
        const auto 词源甲 = 服务.语言服务.建立或取得知识先天来源({
            新语言知识来源种类::经确认先天定义,中文ID,"隔离夹具原始词条取材甲"});
        const auto 词源乙 = 服务.语言服务.建立或取得知识先天来源({
            新语言知识来源种类::经确认先天定义,中文ID,"隔离夹具原始词条取材乙"});
        if (!核(词源甲.信息 && 词源乙.信息 && 词源甲.信息->节点 != 词源乙.信息->节点,
            "two separately registered real lexical provenance records in isolation")) return false;
        const auto 有源词 = 服务.词服务.建立或取得词条({中文ID,严格UTF8字节精确规范化合同节点,
            "隔离具源词条",词源甲.信息->节点});
        const auto 词源独读 = 有源词.词条节点 ? 服务.词服务.读取词条特征信息(*有源词.词条节点)
            : 新词条特征读取结果{};
        if (!核(有源词.词条节点 && 词源独读.信息 && 词源独读.信息->词条.创建来源节点 == 词源甲.信息->节点
            && 有效(词源独读.信息->所属自然语言场景) && 词条挂接.信息
            && !词条挂接.信息->词条.创建来源节点,"actual word with a registered origin, and separate word with no origin")) return false;
        const auto 来源词条 = 统一关系名称词条{*有源词.词条节点};
        const auto 来源甲 = 统一关系词条知识来源{词源甲.信息->节点}, 来源乙 = 统一关系词条知识来源{词源乙.信息->节点};
        const auto 词条场景 = 统一关系词条场景材料{词源独读.信息->所属自然语言场景,*有源词.词条节点};
        if (!当前->英文语言节点) return 核(false,"second formal language identity");
        const auto Zh = 服务.语言服务.获取语言(*当前->中文语言节点);
        const auto En = 服务.语言服务.获取语言(*当前->英文语言节点);
        const auto Lex = 服务.词服务.获取词条(W.身份);
        if (!Zh.信息 || !En.信息 || !Lex.信息 || Zh.信息->登记键 == En.信息->登记键)
            return 核(false,"exact registered language and word");
        const auto L = 统一关系语言节点{Zh.信息->节点};
        if (!装配.自我->安全根需求) return 核(false,"second formal value goal");
        const auto 服务值目标 = 需求.获取需求(他目标D.身份);
        const auto 安全值目标 = 需求.获取需求(*装配.自我->安全根需求);
        if (!服务值目标 || !安全值目标 || !服务值目标->目标.目标值域概念节点
            || !服务值目标->目标.目标比较关系概念节点 || !安全值目标->目标.目标值域概念节点
            || !安全值目标->目标.目标比较关系概念节点)
            return 核(false,"independent formal demand value definitions");
        const auto 安全FT = 统一关系正式特征类型{安全值目标->目标.目标特征类型概念节点};
        const auto 安全域 = 统一关系目标值域概念{*安全值目标->目标.目标值域概念节点};
        const auto 有效结构 = 服务.存在概念服务.读取正式结构有效内容保护(被认知类.身份);
        if (!有效结构.信息 || 有效结构.信息->内容项组.size() < 2) return 核(false,"formal effective content items");
        // 位置来自正式有效内容；直接内容项允许空附加路径。
        const auto 主项 = 有效结构.信息->内容项组.begin();
        const auto 另项 = std::ranges::find_if(有效结构.信息->内容项组,[&](const auto& x){
            return x.内容概念 != 主项->内容概念 && x.特征类型 != 主项->特征类型;
        });
        if (另项 == 有效结构.信息->内容项组.end()) return 核(false,"distinct formal content range");
        const auto 正式结构 = 统一关系结构定义{被认知类.身份};
        const auto 项型 = 统一关系正式特征类型{主项->特征类型};
        const auto 方法目录 = 当前->方法服务.读取方法目录();
        if (!核(方法目录.状态 == 新方法目录读取状态::已读取, "formal method catalog")) return false;
        const auto 抽象方法 = [](const 新方法目录项& v) { return !v.来源方法节点 && !v.实例根节点; };
        const auto 方法甲信息 = std::ranges::find_if(方法目录.项组,抽象方法);
        if (!核(方法甲信息 != 方法目录.项组.end(), "first abstract registered method")) return false;
        const auto 方法乙信息 = std::ranges::find_if(方法目录.项组,[&](const auto& v) {
            return 抽象方法(v) && v.节点 != 方法甲信息->节点 && v.方法虚拟存在节点 != 方法甲信息->方法虚拟存在节点;
        });
        if (!核(方法乙信息 != 方法目录.项组.end(), "second abstract registered method")) return false;
        const auto 句型方法 = 统一关系方法{方法甲信息->节点};
        const bool 已启用 = 方法甲信息->启用状态 == 新方法启用状态::启用;
        const auto 方法预期启用 = 已启用 ? 统一关系方法启用::启用 : 统一关系方法启用::停用;
        const auto 方法反例启用 = 已启用 ? 统一关系方法启用::停用 : 统一关系方法启用::启用;
        // 仅在隔离夹具建立真实方法知识，不登记函数、不运行方法。
        新方法知识建立请求 测试配对方法{};
        测试配对方法.方法头.作用存在概念组 = {EC.身份};
        测试配对方法.方法头.涉及特征类型概念组 = {ft};
        测试配对方法.方法头.可能结果概念组 = {ft};
        新方法条件结果定义 温度配对{};
        新方法参数规格 温度参数{};
        温度参数.有序规格 = 新方法有序参数规格{1,新方法参数信息类型::存在,EC.身份,{ft}};
        测试配对方法.参数规格组.push_back(温度参数);
        新方法条件项定义 存在条件{};
        存在条件.参数序号 = 1;
        存在条件.存在概念节点 = EC.身份;
        温度配对.条件.条件项组.push_back(存在条件);
        新方法结果项定义 温度结果{};
        温度结果.结果作用存在 = 宿主;
        温度结果.特征类型概念节点 = ft;
        温度结果.精确数值域 = 特征概念I64闭区间{23,23};
        温度结果.主要结果 = true;
        温度配对.结果.结果项组.push_back(温度结果);
        温度配对.结果.确认要求.最大等待纳秒=30;
        测试配对方法.条件结果组.push_back(温度配对);
        const auto 分词注册 = 当前->方法服务.查询本能登记(std::string(新本能函数登记名_语言片段分词));
        const auto 准入注册 = 当前->方法服务.查询本能登记(std::string(新本能函数登记名_未登记片段建立或取得词条));
        const auto 分支方法 = 分词注册.方法节点 ? 当前->方法服务.获取方法(*分词注册.方法节点) : std::nullopt;
        const auto 异分支方法 = 准入注册.方法节点 ? 当前->方法服务.获取方法(*准入注册.方法节点) : std::nullopt;
        if (!核(分支方法 && 异分支方法 && 分支方法->节点 != 异分支方法->节点
            && 分支方法->执行分支组.size() == 2 && 异分支方法->执行分支组.size() == 1
            && 分支方法->执行分支组.back().定义.顺序 == 1 && 异分支方法->执行分支组.front().定义.顺序 == 0
            && 分支方法->执行分支组.back().定义.必要条件.条件项组.size() == 2
            && 异分支方法->执行分支组.front().定义.必要条件.条件项组.size() == 1,
            "two startup-owned branches and independently read declared conditions")) return false;
        const auto 分支M = 统一关系方法{分支方法->节点};
        const auto 分支甲 = 统一关系方法执行分支{分支方法->执行分支组.back().节点};
        const auto 分支乙 = 统一关系方法执行分支{异分支方法->执行分支组.front().节点};
        const auto 甲项 = 当前->方法服务.读取分支条件项保护(分支甲.身份);
        const auto 乙项 = 当前->方法服务.读取分支条件项保护(分支乙.身份);
        using B项状态 = 新_方法类::执行结构读取状态;
        if (!核(甲项.状态 == B项状态::已读取 && 乙项.状态 == B项状态::已读取
            && 甲项.项组.size() == 2 && 乙项.项组.size() == 1 && 甲项.项组.back() != 乙项.项组.back(),
            "separate formally owned stable branch item identities")) return false;
        const auto 测试方法 = 当前->方法服务.建立方法知识(测试配对方法);
        const auto 配对方法信息 = 测试方法.方法节点 ? 当前->方法服务.获取方法(*测试方法.方法节点) : std::nullopt;
        if (!核(配对方法信息 && 配对方法信息->节点 != 句型方法.身份
            && 配对方法信息->条件结果组.size() == 1, "formal method condition and result pair")) return false;
        if (!核(配对方法信息->参数规格组.size() == 1 && 配对方法信息->参数规格组.front().有序规格
            && 配对方法信息->参数规格组.front().有序规格 == 温度参数.有序规格,
            "method parameters independently read by declared logical position")) return false;
        const auto& 已读规格 = *配对方法信息->参数规格组.front().有序规格;
        const auto 参数材料 = 统一关系方法有序规格材料{已读规格.序号,static_cast<std::int64_t>(已读规格.信息类型),
            已读规格.范围概念节点,已读规格.必需特征类型组,已读规格.所属存在位置};
        const auto 内容方法登记 = 当前->方法服务.查询本能登记(std::string(新本能函数登记名_按归类材料挂接词条));
        const auto 内容方法 = 内容方法登记.方法节点 ? 当前->方法服务.获取方法(*内容方法登记.方法节点) : std::nullopt;
        constexpr auto 内容规则 = 新方法参数关系种类::内容引用参数;
        if (!核(内容方法 && std::ranges::any_of(内容方法->初始模拟关系组,[](const auto& r) {
            return r.种类 == 内容规则 && r.左参数序号 == 3 && r.右参数序号 == 1
                && r.左正式内容路径.size() == 1 && 有效(r.左正式内容路径.front());
            }),"registered ordered content reference declaration")) return false;
        const auto 读内容参数 = [&](std::uint32_t 序号) -> std::optional<统一关系方法有序规格材料> {
            for (const auto& p : 内容方法->参数规格组)
                if (p.有序规格 && p.有序规格->序号 == 序号) {
                    const auto& a = *p.有序规格;
                    return 统一关系方法有序规格材料{a.序号,static_cast<std::int64_t>(a.信息类型),
                        a.范围概念节点,a.必需特征类型组,a.所属存在位置};
                }
            return {};
        };
        const auto 内容左 = 读内容参数(3), 内容右 = 读内容参数(1);
        if (!核(内容左 && 内容右 && *内容左 != *内容右,"two independently declared ordered parameters")) return false;
        const auto 内容M = 统一关系方法{内容方法->节点};
        auto 另一参数材料 = 参数材料;
        另一参数材料.范围 = 非EC.身份;
        const auto 配对材料 = 统一关系方法配对{配对方法信息->条件结果组.front().配对节点};
        auto 另一配对请求 = 测试配对方法;
        另一配对请求.条件结果组.front().结果.结果项组.front().精确数值域 = 特征概念I64闭区间{24,24};
        另一配对请求.条件结果组.front().结果.确认要求.最大等待纳秒=60;
        const auto 另方法 = 当前->方法服务.建立方法知识(另一配对请求);
        const auto 另方法信息 = 另方法.方法节点 ? 当前->方法服务.获取方法(*另方法.方法节点) : std::nullopt;
        if (!核(另方法信息 && 另方法信息->节点 != 配对方法信息->节点
            && 另方法信息->条件结果组.size() == 1,"other formal method pair")) return false;
        const auto 异配对 = 另方法信息->条件结果组.front().配对节点;
        const auto 条件甲 = 当前->方法服务.读取抽象方法配对项保护(配对材料.身份,true);
        const auto 条件乙 = 当前->方法服务.读取抽象方法配对项保护(异配对,true);
        const auto 结果甲 = 当前->方法服务.读取抽象方法配对项保护(配对材料.身份,false);
        const auto 结果乙 = 当前->方法服务.读取抽象方法配对项保护(异配对,false);
        for (const auto* v : {&条件甲,&条件乙,&结果甲,&结果乙})
            if (!核(v->状态 == 新_方法类::执行结构读取状态::已读取 && v->项组.size() == 1,
                "actual declared pair item")) return false;
        const auto& 已读甲确认=配对方法信息->条件结果组.front();
        const auto& 已读乙确认=另方法信息->条件结果组.front();
        if (!核(已读甲确认.结果.确认要求.最大等待纳秒==30 && 已读乙确认.结果.确认要求.最大等待纳秒==60
            && 结果甲.结果确认 && 结果乙.结果确认
            && *结果甲.结果确认==已读甲确认.结果.确认要求 && *结果乙.结果确认==已读乙确认.结果.确认要求
            && 已读甲确认.结果节点==结果甲.结果确认宿主 && 已读乙确认.结果节点==结果乙.结果确认宿主
            && 结果甲.结果确认宿主!=结果乙.结果确认宿主,
            "independent declared method evidence requirements with distinct explicit waiting limits")) return false;
        const auto 甲结果项=统一关系方法结果项{结果甲.项组.front()};
        const auto 甲确认方案=统一关系方法结果证据方案{结果甲.结果确认宿主,甲结果项.身份,30};
        const auto 乙确认方案=统一关系方法结果证据方案{结果乙.结果确认宿主,结果乙.项组.front(),60};
        auto 组合请求 = 测试配对方法;
        组合请求.实现方式 = 新方法实现方式::组合;
        const auto 组合方法 = 当前->方法服务.建立方法知识(组合请求);
        if (!核(组合方法.方法节点.has_value(),"formal combined method")) return false;
        const auto 第一步 = 当前->方法服务.添加组合步骤({*组合方法.方法节点,配对方法信息->节点,1});
        const auto 第二步 = 当前->方法服务.添加组合步骤({*组合方法.方法节点,另方法信息->节点,2});
        if (!核(第一步.节点 && 第二步.节点 && 第一步.节点 != 第二步.节点,"two actual method steps")) return false;
        const auto 组合M = 统一关系方法{*组合方法.方法节点};
        const auto 步骤一 = 统一关系方法步骤{*第一步.节点}, 步骤二 = 统一关系方法步骤{*第二步.节点};
        const auto 结果身份 = 配对方法信息->条件结果组.front().结果节点;
        const auto 正式转移 = 当前->方法服务.添加结果转移({组合M.身份,步骤一.身份,结果身份,std::nullopt,步骤二.身份});
        const auto 转移回读 = 当前->方法服务.读取抽象方法步骤保护(步骤一.身份);
        const auto 转移宿主 = std::ranges::find(转移回读.方法组,组合M.身份,&新方法信息::节点);
        if (!核(正式转移.节点 && 转移回读.状态 == 新_方法类::执行结构读取状态::已读取
            && !转移回读.完整保护组.empty() && 转移宿主 != 转移回读.方法组.end()
            && std::ranges::any_of(转移宿主->结果转移组,[&](const auto& 边) {
                return 边.转移节点 == *正式转移.节点 && 边.当前步骤节点 == 步骤一.身份
                    && 边.当前结果节点 == 结果身份 && 边.下一步骤节点 == 步骤二.身份;
            }),"independent formal result transition")) return false;
        const auto 实例甲 = 当前->方法服务.建立混合方法实例({配对方法信息->节点});
        const auto 实例乙 = 当前->方法服务.建立混合方法实例({另方法信息->节点});
        const auto 实例甲结构 = 实例甲.实例根节点 ? 当前->方法服务.获取混合方法实例(*实例甲.实例根节点) : std::nullopt;
        const auto 实例乙结构 = 实例乙.实例根节点 ? 当前->方法服务.获取混合方法实例(*实例乙.实例根节点) : std::nullopt;
        if (!核(实例甲结构 && 实例乙结构 && 实例甲结构->节点 != 实例乙结构->节点
            && 实例甲结构->候选方法实例根组.size() == 1 && 实例乙结构->候选方法实例根组.size() == 1,
            "two actual mixed method instance roots")) return false;
        // 正式绑定已建立的完整混合实例根；不执行方法或采纳候选结果。
        if (!核(任务.绑定方法实例(召回T.身份,实例甲结构->节点) == 新任务操作状态::已修改,
                "formal adoption of an actual task method instance")) return false;
        const auto 候选仍同 = 任务.读回任务方法候选(召回T.身份,召回I.身份);
        const auto 实例绑定独读 = 任务.获取任务(召回T.身份);
        const auto 未绑定实例 = 任务.获取任务(异项任务.身份);
        if (!核(实例绑定独读 && 实例绑定独读->方法实例节点 == 实例甲结构->节点
                && 未绑定实例 && !未绑定实例->方法实例节点
                && 候选仍同.状态 == 召回独读.状态 && 候选仍同.材料 == 召回独读.材料,
                "independent adopted root and separate task still without an instance")) return false;
        const auto 采用实例甲 = 统一关系方法实例根{实例甲结构->节点};
        const auto 非采用实例乙 = 统一关系方法实例根{实例乙结构->节点};
        const auto 副本甲 = 统一关系方法{实例甲结构->候选方法实例根组.front()};
        const auto 启用正式类型 = 当前->方法服务.获取方法启用特征类型();
        const auto 甲方法本体 = 当前->方法服务.获取方法(方法甲信息->节点);
        const auto 乙方法本体 = 当前->方法服务.获取方法(方法乙信息->节点);
        if (!核(启用正式类型 && 甲方法本体 && 乙方法本体
            && 甲方法本体->启用特征节点 != 乙方法本体->启用特征节点,"actual method-governance feature identities"))
            return false;
        const auto 启用FT = 统一关系正式特征类型{*启用正式类型};
        // 只在隔离夹具用正式启停入口建立一条治理记录，不调用方法。
        const auto 学习记录前 = 当前->方法服务.读取方法学习记录身份组(另方法信息->节点);
        const auto 状态更换 = 另方法信息->启用状态 == 新方法启用状态::启用
            ? 新方法启用状态::停用 : 新方法启用状态::启用;
        if (!核(学习记录前 && 当前->方法服务.修改启用状态(另方法信息->节点,状态更换) == 新方法操作状态::已修改,
            "formal method-governance change")) return false;
        const auto 学习记录后 = 当前->方法服务.读取方法学习记录身份组(另方法信息->节点);
        if (!核(学习记录后.has_value(),"formal method-governance record list")) return false;
        std::vector<稳定编码> 新记录;
        for (const auto n : *学习记录后)
            if (std::ranges::find(*学习记录前,n) == 学习记录前->end()) 新记录.push_back(n);
        if (!核(新记录.size() == 1,"one actual method-governance record")) return false;
        const auto 方法记录 = 统一关系方法学习记录{新记录.front()};
        constexpr std::string_view 配对学习登记名="fixture.relation.b075-2.no-execution.v1";
        const auto 本能登记=新_本能函数管理类::登记(配对学习登记名,
            +[](const 方法参数场景&) noexcept -> 新本能函数本次条件结果对 { std::terminate(); });
        if (!核(本能登记==新本能函数登记状态::已登记 || 本能登记==新本能函数登记状态::精确重复,
            "B075-2 fixture-only function guard; invocation is forbidden")) return false;
        auto 配对学习请求=测试配对方法;
        配对学习请求.条件结果组.clear();
        const auto 学习M=当前->方法服务.确保本能方法登记(std::string(配对学习登记名),配对学习请求);
        if (!核(学习M.方法节点.has_value(),"B075-2 official isolated builtin knowledge owner without invocation")) return false;
        const auto 配对学习前=当前->方法服务.读取方法学习记录身份组(*学习M.方法节点);
        auto 新学习样例=测试配对方法.条件结果组.front();
        auto& 学习条件=新学习样例.条件.条件项组.front();
        学习条件.存在概念节点.reset();
        学习条件.特征类型概念节点=ft;
        学习条件.精确数值域=特征概念I64闭区间{23,23};
        新学习样例.结果={};
        if (!核(配对学习前.has_value(),"B075-2 independent before-learning census")) return false;
        const auto 配对学习=当前->方法服务.追加模拟条件结果(*学习M.方法节点,{新学习样例});
        std::printf("REL-B075-2-PUBLISH status=%u pairs=%zu\n",static_cast<unsigned>(配对学习.状态),配对学习.新配对节点组.size());
        if (!核(配对学习.状态==新方法学习发布状态::已发布 && 配对学习.新配对节点组.size()==1,
            "B075-2 actual learned condition pair publication; no method execution")) return false;
        const auto 学习P=统一关系方法配对{配对学习.新配对节点组.front()};
        const auto 配对学习后=当前->方法服务.读取方法学习记录身份组(*学习M.方法节点);
        if (!核(配对学习后.has_value(),"B075-2 independent record census")) return false;
        std::optional<稳定编码> 配对学习记录;
        for (const auto id:*配对学习后) if (std::ranges::find(*配对学习前,id)==配对学习前->end()) {
            const auto r=当前->方法服务.读取方法学习记录(id);
            if (!r || r->学习种类!=新方法学习种类::模拟发布 || r->特征种类!=新方法状态特征种类::条件结果配对数
                || r->方法引用.方法节点!=*学习M.方法节点
                || r->来源材料引用组!=std::vector<稳定编码>{学习P.身份}) continue;
            if (配对学习记录) return 核(false,"B075-2 non-unique learning record");
            配对学习记录=id;
        }
        if (!核(配对学习记录.has_value() && 学习P.身份!=异配对,
            "B075-2 one real learning record and distinct existing method pair")) return false;
        const auto 迁移前 = 任务.读取任务状态迁移身份组(异项任务.身份);
        if (!核(迁移前 && 任务.迁移任务状态(异项任务.身份,新任务状态::等待条件,
            {新任务状态迁移原因种类::前置材料父任务建立,{*装配.自我->服务根需求}})
            == 新任务操作状态::已修改,"formal task transition")) return false;
        const auto 迁移后 = 任务.读取任务状态迁移身份组(异项任务.身份);
        if (!核(迁移后.has_value(),"formal task transition record list")) return false;
        std::vector<稳定编码> 本次迁移;
        for (const auto n : *迁移后)
            if (std::ranges::find(*迁移前,n) == 迁移前->end()) 本次迁移.push_back(n);
        if (!核(本次迁移.size() == 1,"one actual task transition record")) return false;
        const auto 迁移材料 = 统一关系任务迁移记录{本次迁移.front()};
        const auto 任务场甲 = 当前->内部治理世界.读取任务治理场景(*同虚拟);
        const auto 任务场乙 = 当前->内部治理世界.读取任务治理场景(*异虚拟);
        const auto& 治理读取 = 当前->内部治理世界.治理场景读取服务();
        const auto 方法场甲 = 治理读取.读取方法治理场景(配对方法信息->节点);
        const auto 方法场乙 = 治理读取.读取方法治理场景(另方法信息->节点);
        if (!核(任务场甲 && 任务场乙 && 任务场甲->场景节点 != 任务场乙->场景节点
            && 方法场甲 && 方法场乙 && 方法场甲->场景节点 != 方法场乙->场景节点,
            "formal governance scenes by respective owners")) return false;
        const auto 场角色 = 统一关系治理参与角色::方法虚拟存在;
        const auto 方法场 = 统一关系治理场景{方法场甲->场景节点};
        const auto 挂接 = 新_全局根类::完整读回();
        const auto 未挂接子场景 = 服务.场景服务.建立或取得来源子场景(场景,确认.身份);
        if (!核(挂接.状态 == 全局根操作状态::已完成 && 挂接.全局根节点
            && 未挂接子场景.信息 && 未挂接子场景.信息->场景节点 != 场景,
            "formal physical root and an ordinary subordinate scene")) return false;
        const auto 物理根 = 统一关系物理世界总根{*挂接.全局根节点};
        const auto 异来源子场景 = 服务.场景服务.建立或取得来源子场景(场景,*另需.需求节点);
        if (!核(异来源子场景.信息 && 异来源子场景.信息->来源节点 != 未挂接子场景.信息->来源节点
            && 异来源子场景.信息->场景节点 != 未挂接子场景.信息->场景节点,
            "two formal source subscenes under the same parent")) return false;
        const auto 文本材料 = 服务.特征值服务.保存或取得特征值(材料物理类型::UTF8字符串,
            新特征值材料{std::string{"isolated-pattern-value-26"}});
        const auto 保护文本 = 服务.特征值服务.读取特征值保护(文本材料);
        const auto* 正式文本 = 保护文本.信息 ? std::get_if<std::string>(&保护文本.信息->材料) : nullptr;
        if (!核(正式文本 && *正式文本 == "isolated-pattern-value-26","immutable value material owner readback")) return false;
        const auto 域外文本 = 服务.特征值服务.保存或取得特征值(材料物理类型::UTF8字符串,
            新特征值材料{std::string{"isolated-actual-UTF8-outside-finite-domain"}});
        const 特征概念定义 定义文本枚举{特征概念材料物理类型::UTF8字符串,
            std::vector<稳定编码>{文本材料},std::nullopt,特征概念比较规则::完整材料精确,
            特征概念聚合规则::不自动聚合};
        const auto 文本枚举FC = 服务.特征概念服务.建立或取得特征概念(定义文本枚举,服务.特征值服务);
        const auto 枚举独读 = 有效(文本枚举FC) ? 服务.特征概念服务.获取特征概念(文本枚举FC) : std::nullopt;
        if (!核(枚举独读 && 枚举独读->值域 == 定义文本枚举.值域 && 有效(域外文本)
            && 域外文本 != 文本材料,"independent finite exact UTF8 domain and actual nonmember")) return false;
        // 只通过正式方法 owner 登记模拟方案，不执行模拟或消息处理。
        const auto 接收集合FT = 当前->外设世界树.获取接收消息特征类型();
        const auto 窗口方法登记 = 当前->方法服务.查询本能登记(std::string(新本能函数登记名_向交互窗口表达));
        const auto 窗口方法信息 = 窗口方法登记.方法节点 ? 当前->方法服务.获取方法(*窗口方法登记.方法节点) : std::nullopt;
        if (!核(接收集合FT && 窗口方法信息 && !窗口方法信息->参数规格组.empty()
                && 窗口方法信息->参数规格组.front().有序规格,
                "real formal message collection and window range")) return false;
        const auto 模拟窗范围 = 窗口方法信息->参数规格组.front().有序规格->范围概念节点;
        auto 模拟声明 = 测试配对方法;
        模拟声明.方法头.涉及特征类型概念组.push_back(*接收集合FT);
        std::sort(模拟声明.方法头.涉及特征类型概念组.begin(),模拟声明.方法头.涉及特征类型概念组.end());
        for (const auto& spec : {
            新方法有序参数规格{2,新方法参数信息类型::存在,模拟窗范围,{*接收集合FT},0},
            新方法有序参数规格{3,新方法参数信息类型::特征,*接收集合FT,{},2},
            新方法有序参数规格{4,新方法参数信息类型::特征,*接收集合FT,{},2},
            新方法有序参数规格{5,新方法参数信息类型::存在,非EC.身份,{},0}}) {
            新方法参数规格 v;
            v.有序规格 = spec;
            模拟声明.参数规格组.push_back(std::move(v));
        }
        for (std::uint32_t i=0; i<2; ++i) {
            新方法模拟消息输入定义 m{};
            m.目标特征参数序号 = 3+i;
            m.窗口存在参数序号 = 2;
            m.对端存在参数序号 = 5;
            m.方向 = 新外设消息方向::接收;
            m.正文范围概念 = 文本枚举FC;
            m.正文非空 = true;
            模拟声明.初始模拟输入方案组.push_back({i,{m}});
        }
        const auto 模拟方法登记 = 当前->方法服务.建立方法知识(模拟声明);
        const auto 模拟方法 = 模拟方法登记.方法节点 ? 当前->方法服务.获取方法(*模拟方法登记.方法节点) : std::nullopt;
        if (!核(模拟方法 && 模拟方法->初始模拟输入方案组 == 模拟声明.初始模拟输入方案组,
                "formal published simulated declaration read independently")) return false;
        const auto 模拟方案 = 当前->方法服务.读取模拟输入方案保护(模拟方法->节点);
        if (!核(模拟方案.状态 == 新_方法类::执行结构读取状态::已读取
                && 模拟方案.方案组.size()==2 && 模拟方案.方案组.front().first != 模拟方案.方案组.back().first
                && 模拟方案.方案组.front().second == 模拟声明.初始模拟输入方案组.front()
                && 模拟方案.方案组.back().second == 模拟声明.初始模拟输入方案组.back(),
                "formal plan identities and independent stored role positions")) return false;
        const auto 模拟声明M = 统一关系方法{模拟方法->节点};
        const auto 模拟方案I = 统一关系方法模拟输入方案{模拟方案.方案组.front().first};
        const auto 活动治理 = 需求.读取需求治理信息(D.身份);
        const auto 无阶段治理 = 需求.读取需求治理信息(*装配.自我->服务根需求);
        if (!核(活动治理 && 活动治理->信息完善阶段 == 新需求信息完善阶段::待完善
            && 无阶段治理 && !无阶段治理->信息完善阶段,
            "formal incomplete demand and separate root without information stage")) return false;
        const auto 当前活动 = static_cast<统一关系需求活动状态>(活动治理->活动状态);
        const auto 非当前活动 = 当前活动 == 统一关系需求活动状态::活动
            ? 统一关系需求活动状态::等待 : 统一关系需求活动状态::活动;
        const auto 无阶段根 = 统一关系需求{*装配.自我->服务根需求};
        const auto 异列表 = 需求.读取需求所在列表项(无阶段根.身份);
        if (!核(异列表.状态 == 新需求列表项读取状态::已读取
            && 异列表.列表项节点 != *另需.需求列表项节点 && 活动治理->权重 >= 0,
            "distinct formally grouped demand and real demand weight")) return false;
        const auto M询问 = 当前->方法服务.查询本能登记(std::string(新本能函数登记名_通用询问));
        const auto M查词 = 当前->方法服务.查询本能登记(std::string(新本能函数登记名_查词典));
        if (!核(M询问.方法节点 && M查词.方法节点 && M询问.方法节点 != M查词.方法节点
            && !实例甲结构->候选方法实例根组.empty() && !实例乙结构->候选方法实例根组.empty(),
            "two formal builtin names and authentic copied candidate roots")) return false;
        const auto 具名方法 = 统一关系方法{*M询问.方法节点};
        const auto 候选甲 = 统一关系方法{实例甲结构->候选方法实例根组.front()};
        const auto 候选乙 = 统一关系方法{实例乙结构->候选方法实例根组.front()};
        // 仅为读取具备正式方法归属的 X；不调用方法、发送消息或完成任务。
        std::vector<行例> 表达执行行组;
        if (定向普通X新批 || 需要夹具领域({"B063-1","B063-2","B063-3","B205-1","B206-3"})) {
        struct 正式表达执行材料 { 稳定编码 first, second, 补问, 复合来源; };
        const auto 准备表达执行材料 = [&](std::string_view 窗口) -> std::optional<正式表达执行材料> {
            using O = 新任务操作状态;
            if (!装配.自我->自我存在 || !装配.自我->服务根需求 || !装配.第一权限人存在节点
                || !当前->中文语言节点 || !窗口方法登记.方法节点 || !M询问.方法节点) return {};
            const auto 场景R = 当前->世界树.读取自我所在场景();
            if (!场景R) return {};
            const auto EO = 服务.场景服务.建立区间成员存在(*场景R,{});
            const auto 需求型 = 当前->世界树.获取先天特征概念();
            const auto 筹办 = 服务.存在概念服务.读取引用内容筹办概念();
            const auto 域FT = 服务.特征概念服务.读取先天特征类型槽(先天特征类型槽::目标域);
            if (!EO.存在节点 || !需求型 || !筹办.信息 || !域FT.类型根) return {};
            const auto 对象 = *EO.存在节点;
            const auto 目标域 = *域FT.类型根;
            新待完善被认知需求建立请求 字段D{对象};
            字段D.已知目标.目标存在节点 = 对象;
            字段D.已知目标.目标特征类型概念节点 = ft;
            字段D.已知目标.目标形式 = 新需求目标形式::值;
            const auto Dc = 需求.建立待完善被认知需求(字段D);
            if (!Dc.需求节点) return {};
            新普通需求建立请求 父Q;
            父Q.父需求节点=*装配.自我->服务根需求;
            父Q.目标存在节点=对象;
            父Q.目标.目标特征类型概念节点=需求型->需求;
            父Q.目标.目标值域概念节点=筹办.信息->完整被认知需求;
            父Q.目标.引用内容定位=新需求引用内容定位{*Dc.需求节点,{}};
            父Q.来源类型=新需求来源类型::本能定义;
            const auto P=需求.建立或取得普通需求(父Q);
            if (!P.需求节点) return {};
            const auto PT=任务.建立或取得任务(*P.需求节点);
            if (!PT.任务节点) return {};
            const auto 判定=需求.求值引用内容条件目标({对象,父Q.目标});
            const auto 已选=[](const auto& b){return b.所选分支.has_value();};
            if (std::ranges::count_if(判定.分支组,已选)!=1) return {};
            const auto 分支=std::ranges::find_if(判定.分支组,已选);
            const auto 结构=服务.存在概念服务.读取正式结构有效内容保护(*分支->所选分支);
            if (!结构.信息) return {};
            const auto 栏=std::ranges::find_if(结构.信息->内容项组,[&](const auto& item){
                return item.特征类型==目标域 && item.读取路径.empty();
            });
            if (栏==结构.信息->内容项组.end()) return {};
            新普通需求建立请求 补问;
            补问.父需求节点=*P.需求节点;
            补问.目标存在节点=对象;
            补问.目标.目标特征类型概念节点=需求型->需求;
            补问.目标.目标值域概念节点=栏->内容概念;
            补问.目标.引用内容定位=新需求引用内容定位{*Dc.需求节点,{目标域}};
            补问.来源承接节点=*PT.任务节点;
            补问.复合来源=新需求复合分解来源{*PT.任务节点,*P.需求节点,对象,父Q.目标,
                筹办.信息->完整被认知需求,分支->约束概念,分支->所选分支,{目标域},栏->内容概念};
            const auto Q=需求.建立或取得集成验证补问叶子(补问);
            if (!Q.需求节点) return {};
            const auto Q读=需求.读取需求治理信息(*Q.需求节点);
            if (!Q读 || Q读->复合来源!=补问.复合来源 || Q读->补问答案) return {};
            const auto 来源读=需求.读取需求关系正式字段保护(*Q.需求节点,true);
            if (来源读.状态!=特征概念规则状态::已完成 || 来源读.完整保护.empty()
                || !来源读.复合来源身份) return {};
            const std::string_view 会话 = 窗口=="field-question-no-send" ? "isolated-execution-owner" : "isolated-execution-owner-second";
            auto& 外设=当前->外设世界树;
            const auto W=外设.建立或取得对话框场景(会话,窗口);
            const auto WC=外设.明确确认本次网页交互(会话,窗口);
            const auto WS=外设.读取已确认临时场景来源(会话,窗口);
            const auto 输出类型=外设.获取输出队列特征类型();
            if (!W.定位 || !W.定位->输出队列特征 || !输出类型 || WC.状态!=新外设事实状态::已完成
                || WS.确认.场景!=W.定位->场景节点 || WS.确认.窗口!=W.定位->窗口节点
                || !WS.确认.确认 || !WS.本窗外设对端) return {};
            const auto 同窗=当前->世界树.采用已确认临时交互场景({*WS.确认.场景,*WS.确认.窗口,
                *WS.确认.确认,*WS.本窗外设对端});
            if (同窗.状态!=新场景范围成员读取状态::已完成 || !同窗.信息
                || 同窗.信息->自我!=*装配.自我->自我存在
                || 同窗.信息->本窗对端==*装配.自我->自我存在) return {};
            const auto third=当前->读取第三方指代();
            正式表达需求 E;
            E.表达对象=正式表达信息字段{{*Dc.需求节点,{目标域}},栏->内容概念,正式表达字段角色::载荷栏};
            E.说话者={新指称类别::存在,*装配.自我->自我存在,{}};
            E.受话者={新指称类别::存在,同窗.信息->本窗对端,{}};
            E.来源关联={*Q.需求节点,*M询问.方法节点,{}};
            E.成文参数={*当前->中文语言节点,W.定位->窗口节点,W.定位->场景节点,third,{},100};
            const auto E发布=服务.语言服务.建立或取得字段表达需求(E);
            if (!E发布.表达需求 || 服务.语言服务.读取正式表达需求(*E发布.表达需求)!=std::optional{E}) return {};
            const auto T=任务.建立或取得表达任务(*E发布.表达需求);
            if (!T.任务节点) return {};
        const auto te=*T.任务节点;
        if (任务.迁移任务状态(te,新任务状态::待查找方法,{新任务状态迁移原因种类::准备查找方法,{*E发布.表达需求}})!=O::已修改) return {};
        const auto 候选=任务.查询任务方法候选并发布(te);
        if (!候选.候选材料节点 || 任务.消费任务方法候选(te,*候选.候选材料节点).状态!=新任务治理候选消费状态::已进入条件检查
            || !任务.交付候选方法执行组织(te).组织) return {};
        const auto 选择=任务.选择任务方法结果(te);
        if (选择.状态!=新任务方法选择状态::已选定 || !选择.本能采用) return {};
        const auto M=选择.本能采用->来源方法节点;
        const auto 批准=任务.批准表达方法(te,*E发布.表达需求,*选择.本能采用,W.定位->窗口节点);
            if (批准!=O::已修改 && 批准!=O::精确重复) return {};
            const auto 时钟=UTC时钟适配器{}.读取当前UTC时间证据_v1({});
            if (!时钟.成功()) return {};
            const auto X=任务.开始方法执行({*T.任务节点,M,
                {新状态时间语义::实例绝对UTC,时钟.证据->UTC纳秒},{},{},{},*E发布.表达需求,*场景R});
            if (X.状态!=O::已开始执行 || !X.执行实例节点) return {};
            const auto X读=任务.获取执行实例(*X.执行实例节点);
            if (!X读 || X读->节点!=*X.执行实例节点 || X读->任务节点!=*T.任务节点 || X读->方法节点!=M
                || X读->表达需求节点!=E发布.表达需求 || X读->状态!=新任务执行状态::执行中
                || X读->结束时间 || X读->表达显示回执 || X读->普通动作节点) return {};
            return 正式表达执行材料{*X.执行实例节点,*T.任务节点,*Q.需求节点,*来源读.复合来源身份};
        };
        const auto 执行归属材料=准备表达执行材料("field-question-no-send");
        if (!核(执行归属材料.has_value(),"Q, E and formal started expression execution; no invocation or send")) return false;
        const auto 第二归属材料=准备表达执行材料("second-field-question-no-send");
        if (!核(第二归属材料 && 第二归属材料->first!=执行归属材料->first
            && 第二归属材料->second!=执行归属材料->second,"second independent started expression execution, no invocation or send"))
            return false;
        const auto 执行归属X=统一关系执行实例{执行归属材料->first};
        const auto 第二归属X=统一关系执行实例{第二归属材料->first};
        const auto 表达归属T=统一关系任务{执行归属材料->second};
        if (!核(执行归属材料->补问!=第二归属材料->补问 && 执行归属材料->复合来源!=第二归属材料->复合来源,
            "two distinct published decomposition origins under independently created demand leaves")) return false;
        const auto 复合来源子需=统一关系需求{执行归属材料->补问};
        const auto 本次复合来源=统一关系需求分解来源{执行归属材料->复合来源,执行归属材料->补问};
        const auto 另次复合来源=统一关系需求分解来源{第二归属材料->复合来源,第二归属材料->补问};
        const auto 正式归属T=任务.获取任务(表达归属T.身份);
        const auto 正式第二T=任务.获取任务(第二归属材料->second);
        if (!核(正式归属T && 正式第二T && 正式归属T->最近执行实例节点==执行归属X.身份
            && 正式第二T->最近执行实例节点==第二归属X.身份,"independently read each task's declared recent execution"))
            return false;
        const auto 执行中态=统一关系任务执行状态{static_cast<std::int64_t>(新任务执行状态::执行中)};
        const auto 已评估态=统一关系任务执行状态{static_cast<std::int64_t>(新任务执行状态::已评估)};
        const auto 表达采用M=统一关系方法{*窗口方法登记.方法节点};
        // 普通执行共享验收材料：仅模拟学习+正式起跑，不调用普通本能、发送、收束。
        struct 普通执行归属样本 { 稳定编码 X,T,服务D; std::optional<稳定编码> 被动D; };
        struct 正式普通执行原来源 { 稳定编码 M,U,D; };
        const auto 准备普通执行归属样本 = [&](const 正式普通执行原来源& 来) -> std::optional<普通执行归属样本> {
            using OS=新任务操作状态;
            auto& 世界=当前->世界树;
            auto& 外设=当前->外设世界树;
            if (!装配.自我->安全根需求 || !装配.自我->服务根需求 || !装配.自我->自我存在
                || !装配.第一权限人存在节点 || !当前->外设场景标识类型 || !M询问.方法节点) return {};
            const auto 自我=*装配.自我->自我存在;
            const auto 源D=需求.读取需求治理信息(来.D);
            const auto 源M=外设.读取消息保护(来.M);
            const auto 领域角色=服务.语言服务.读取正式消息角色(来.M,新外设消息方向::接收);
            if (!核(源D && 源D->节点==来.D && 源D->执行域==新需求执行域::被认知
                && 源D->已知目标 && 源D->已知目标->目标存在节点 && 源D->已知目标->目标特征类型概念节点==ft
                && !源D->已知目标->目标形式 && !源D->完整目标 && 源D->首次接收认知来源
                && 源D->首次接收认知来源->键.接收消息节点==来.M
                && 源D->首次接收认知来源->采用含义节点==来.U
                && 源M.状态==新外设事实状态::已完成 && 源M.消息 && !源M.完整保护.empty()
                && 领域角色.状态==新接收指代调用状态::已完成 && 领域角色.信息 && 领域角色.信息->事实
                && 领域角色.信息->说话者==源D->需求主体存在节点 && 领域角色.信息->受话者==自我,
                "ordinary-X: real admitted message, meaning, demand, and party roles with target-form missing")) return {};
            const auto 对端=源D->需求主体存在节点;
            const auto 聚焦=世界.激活新入站消息关注场景(*源M.消息);
            if (聚焦!=新场景操作状态::已完成 && 聚焦!=新场景操作状态::无变化) return {};

            const auto 同窗=当前->读取补问同窗副本(来.M);
            if (!核(同窗.状态==新补问同窗副本状态::已读取 && !同窗.完整保护.empty()
                && 同窗.外部窗口==源M.消息->窗口节点 && 同窗.外设场景==源M.消息->场景节点
                && 同窗.自我==自我 && 同窗.本窗对端==对端 && 有效(同窗.窗口副本) && 有效(同窗.标识特征),
                "ordinary-X: owner-protected focused window from the same actual inbound message")) return {};
            const auto 父=任务.读取服务需求补问父治理(*装配.自我->完成服务需求,自我);
            if (!核(父.状态==新服务需求补问父治理读取状态::已读取 && !父.完整保护.empty(),
                "ordinary-X: formal continuation parent governance proof")) return {};
            const auto 形式=服务.特征概念服务.读取先天特征类型槽(先天特征类型槽::需求目标形式);
            if (!形式.类型根) return {};
            新需求目标定义 完善目标;
            完善目标.目标特征类型概念节点=父.对象需求类型;
            完善目标.目标值域概念节点=父.完整被认知需求概念;
            完善目标.引用内容定位=新需求引用内容定位{来.D,{}};
            const auto P=需求.建立或取得同源自我需求(*源D->首次接收认知来源,来.D,自我,父.父需求,
                服务.语言服务,服务.特征服务,完善目标,父.完整保护,父.父任务);
            const auto 读回P=P.需求节点 ? 需求.读取同源自我需求来源(*P.需求节点,服务.语言服务,服务.特征服务)
                : 新接收认知需求读取结果{};
            if (!核(P.需求节点 && 读回P.状态==新需求操作状态::已找到 && 读回P.信息
                && 读回P.信息->节点==来.D && !读回P.完整保护.empty(),
                "ordinary-X: independently read owner-published same-source continuation demand")) return {};
            const auto PT=任务.建立或取得任务(*P.需求节点);
            if (!PT.任务节点) return {};
            const auto 建议=任务.提议任务复合目标(*PT.任务节点);
            const auto 同栏=[&](const auto& 子) {
                const auto& q=子.目标.目标.引用内容定位;
                return q && q->引用需求节点==来.D
                    && q->正式内容路径==std::vector<稳定编码>{*形式.类型根}
                    && 子.来源.子目标内容路径==q->正式内容路径
                    && 子.来源.父任务节点==*PT.任务节点 && 子.来源.父需求节点==*P.需求节点;
            };
            std::printf("REL-ORDINARY-X PROPOSAL status=%u aligned-parent=%u rows=%zu wanted=%llu match=%zu\n",
                static_cast<unsigned>(建议.状态),static_cast<unsigned>(建议.父需求节点==*P.需求节点),
                建议.子目标组.size(),static_cast<unsigned long long>(形式.类型根->值),
                static_cast<std::size_t>(std::ranges::count_if(建议.子目标组,同栏)));
            for (const auto& row:建议.子目标组) {
                const auto& path=row.目标.目标.引用内容定位;
                std::printf("REL-ORDINARY-X PROPOSAL-ROW same-source=%u path-size=%zu field=%llu parents=%u\n",
                    static_cast<unsigned>(path && path->引用需求节点==来.D),path ? path->正式内容路径.size() : 0u,
                    static_cast<unsigned long long>(path && !path->正式内容路径.empty() ? path->正式内容路径.front().值 : 0u),
                    static_cast<unsigned>(row.来源.父任务节点==*PT.任务节点 && row.来源.父需求节点==*P.需求节点));
            }
            std::fflush(stdout);
            if (!核((建议.状态==新任务复合分解状态::已形成 || 建议.状态==新任务复合分解状态::分支待定)
                && 建议.父需求节点==*P.需求节点 && std::ranges::count_if(建议.子目标组,同栏)==1,
                "ordinary-X: the task owner proposed the exact missing target-form field of the original D")) return {};
            const auto 子=std::ranges::find_if(建议.子目标组,同栏);
            新普通需求建立请求 补问;
            补问.父需求节点=*P.需求节点;
            补问.目标存在节点=子->目标.目标存在节点;
            补问.目标=子->目标.目标;
            补问.来源类型=新需求来源类型::任务子目标;
            补问.来源承接节点=*PT.任务节点;
            补问.复合来源=子->来源;
            const auto Q建=需求.建立或取得集成验证补问叶子(补问);
            if (!Q建.需求节点 || *Q建.需求节点==执行归属材料->补问
                || *Q建.需求节点==第二归属材料->补问) return {};
            const auto Q=*Q建.需求节点;
            const auto 独读Q=需求.获取需求(Q);
            if (!核(独读Q && 独读Q->目标.引用内容定位==子->目标.目标.引用内容定位
                && 独读Q->复合来源==补问.复合来源,
                "ordinary-X: independently read a new genuine Q on the source D's target-form slot")) return {};
            const auto M=*M询问.方法节点;
            const auto T建=任务.建立或取得任务(Q);
            if (!核(T建.任务节点 && 任务.读取任务所属需求(*T建.任务节点).需求节点==Q,
                "ordinary-X: real ordinary task and original Q")) return {};
            const auto T=*T建.任务节点;
            const auto 准备=任务.准备任务查找方法(T);
            const auto 准备后=任务.获取任务(T);
            std::printf("REL-ORDINARY-X prepare-recall status=%u task=%u\n",static_cast<unsigned>(准备),
                static_cast<unsigned>(准备后 ? 准备后->当前状态 : 新任务状态{}));
            if (!核(准备==OS::已修改 && 准备后 && 准备后->当前状态==新任务状态::待查找方法,
                "ordinary-X: official preparation before recall")) return {};
            auto 原方法=当前->方法服务.获取方法(M);
            if (!原方法 || 原方法->本能函数登记名!=新本能函数登记名_通用询问) return {};
            if (原方法->条件结果组.empty()) {
                try {
                    const auto 学习=当前->模拟学习.学习({M});
                    if (!核(学习.方法节点==M,"ordinary-X: isolated SIMULATION method-learning attempt")) return {};
                } catch (const 新学习运行异常& ex) {
                    std::printf("REL-ORDINARY-X learning-not-ready=%u\n",static_cast<unsigned>(ex.记录().原因));
                    return {};
                }
            }
            const auto 学后=当前->方法服务.读取方法执行结构闭包({M});
            const auto 学后方法=std::ranges::find(学后.方法组,M,&新方法信息::节点);
            if (!核(学后.状态==新_方法类::执行结构读取状态::已读取 && 学后方法!=学后.方法组.end()
                && !学后.完整保护组.empty() && !学后方法->条件结果组.empty(),
                "ordinary-X: independently read the official learned pairing, not an actual business invocation")) return {};
            const auto 窗=外设.读取对话框来源(同窗.外部窗口);
            const auto 自我场景=世界.读取自我所在场景();
            if (!窗 || !自我场景 || *自我场景!=同窗.直接父 || 窗->定位.场景节点!=同窗.外设场景
                || 窗->定位.输出队列特征!=同窗.输出队列) return {};
            const auto 交互者类型=当前->读取具名概念("交互者",false);
            const auto 自我材料=服务.存在服务.获取存在(自我);
            if (!交互者类型 || !自我材料 || 对端==自我) return {};
            const auto 交互者=std::ranges::find_if(自我材料->特征节点组,[&](稳定编码 f) {
                const auto F=服务.特征服务.获取特征(f);
                return F && 服务.特征概念服务.比较单特征概念(F->特征概念节点,F->特征概念节点).特征类型根==交互者类型;
            });
            const auto 钟=UTC时钟适配器{}.读取当前UTC时间证据_v1({});
            if (交互者==自我材料->特征节点组.end() || !钟.成功()) return {};
            const auto 关联=服务.场景服务.更新场景内存在特征值(*自我场景,自我,*交互者,新特征准确值{对端},
                {新状态时间语义::实例绝对UTC,钟.证据->UTC纳秒});
            if (!核(关联.状态==新场景操作状态::已完成,
                "ordinary-X: official isolated window-copy and current interlocutor prerequisites")) return {};
            const auto 队列前=外设.读取输出队列(窗->定位);
            std::printf("REL-ORDINARY-X queue-before status=%u size=%zu\n",static_cast<unsigned>(队列前.状态),队列前.消息组.size());
            if (!核(队列前.状态==新外设输出队列状态::已读取 && 队列前.特征节点 && 队列前.消息组.empty(),
                "ordinary-X: formally read isolated empty output queue")) return {};
            const auto 召回=任务.查询任务方法候选并发布(T);
            std::printf("REL-ORDINARY-X recall status=%u candidate=%d query=%d\n",static_cast<unsigned>(召回.状态),
                static_cast<int>(召回.候选材料节点.has_value()),召回.方法查询 ? static_cast<int>(召回.方法查询->状态) : -1);
            if (!核(召回.状态==新任务治理方法召回状态::已发布有候选 && 召回.候选材料节点,
                "ordinary-X: ordinary task candidate publication")) return {};
            const auto 候选=任务.读回任务方法候选(T,*召回.候选材料节点);
            std::printf("REL-ORDINARY-X recall-readback status=%u size=%zu\n",static_cast<unsigned>(候选.状态),
                候选.材料 ? 候选.材料->候选方法节点组.size() : 0u);
            if (!核(候选.材料 && 候选.材料->任务节点==T && 候选.材料->需求节点==Q
                && std::ranges::find(候选.材料->候选方法节点组,M)!=候选.材料->候选方法节点组.end(),
                "ordinary-X: independently read back candidate source, Q, and the method")) return {};
            const auto 消费=任务.消费任务方法候选(T,*召回.候选材料节点);
            std::printf("REL-ORDINARY-X consume status=%u write=%d\n",static_cast<unsigned>(消费.状态),
                消费.状态写入 ? static_cast<int>(*消费.状态写入) : -1);
            if (!核(消费.状态==新任务治理候选消费状态::已进入条件检查,
                "ordinary-X: candidate consumption before formal preparation")) return {};
            const auto 交付=任务.交付候选方法执行组织(T);
            std::printf("REL-ORDINARY-X organization status=%u\n",static_cast<unsigned>(交付.状态));
            if (!核(交付.组织.has_value(),"ordinary-X: independently established execution organization")) return {};
            const auto 条件=任务.筹办任务条件和参数(T);
            std::printf("REL-ORDINARY-X preparation status=%u sources=%zu\n",static_cast<unsigned>(条件.状态),条件.方法筹办组.size());
            if (!核(条件.状态==新任务治理条件筹办状态::已完成,"ordinary-X: formal condition and parameter preparation")) return {};
            const auto 选择=任务.选择任务方法结果(T);
            if (!核(选择.状态==新任务方法选择状态::已选定 && 选择.本能采用
                && 选择.本能采用->来源方法节点==M,"ordinary-X: selected actual formal method and parameters")) return {};
            const auto 方向=任务.核验任务执行方向(T,*选择.本能采用,自我,*装配.自我->安全根需求,
                *装配.自我->服务根需求);
            if (方向.状态!=新任务治理执行方向核验状态::已核验可执行 || !方向.结果获取方案
                || 方向.方法节点!=M || !方向.结果获取方案->完整()) return {};
            const auto 位置=std::ranges::find_if(选择.本能采用->参数绑定组,[](const auto& x) {
                return x.有序引用 && x.有序引用->序号==3;
            });
            const auto 标识位置=std::ranges::find_if(选择.本能采用->参数绑定组,[](const auto& x) {
                return x.有序引用 && x.有序引用->序号==4;
            });
            const auto 独立副本=当前->读取补问同窗副本(来.M);
            if (!核(位置!=选择.本能采用->参数绑定组.end() && 标识位置!=选择.本能采用->参数绑定组.end()
                && 位置->有序引用->信息节点==同窗.窗口副本 && 标识位置->有序引用->信息节点==同窗.标识特征
                && 独立副本.状态==新补问同窗副本状态::已读取 && !独立副本.完整保护.empty()
                && 独立副本.窗口副本==同窗.窗口副本 && 独立副本.标识特征==同窗.标识特征,
                "ordinary-X: chosen window and identifier parameters came from the same protected inbound Q source"))
                return {};
            const auto 确认=任务.确认任务进入待执行(T,*选择.本能采用);
            const auto 确认后=任务.获取任务(T);
            if (!核(确认==新任务治理待执行确认状态::已确认 && 确认后
                && 确认后->当前状态==新任务状态::待执行 && !确认后->最近执行实例节点,
                "ordinary-X: formal confirmation, task ready without an existing execution record")) return {};
            const auto 新钟=UTC时钟适配器{}.读取当前UTC时间证据_v1({});
            if (!新钟.成功()) return {};
            const auto 开始=任务.开始方法执行({T,M,{新状态时间语义::实例绝对UTC,新钟.证据->UTC纳秒},
                方向.预计变化阶段组,*方向.结果获取方案,选择.本能采用});
            std::printf("REL-ORDINARY-X begin-status=%u\n",static_cast<unsigned>(开始.状态));
            if (!核(开始.状态==OS::已开始执行 && 开始.执行实例节点,"ordinary-X: official start-only publication")) return {};
            const auto X=*开始.执行实例节点;
            const auto 独读=任务.获取执行实例(X);
            const auto 独立采用=任务.读取执行本能采用(X);
            const auto 队列后=外设.读取输出队列(窗->定位);
            if (!核(独读 && 独读->任务节点==T && 独读->方法节点==M && !独读->表达需求节点
                && 独读->执行服务需求==Q && 独立采用==选择.本能采用 && 独读->本能采用==独立采用
                && 独读->结果获取方案==*方向.结果获取方案 && 独读->预计变化阶段组==方向.预计变化阶段组
                && 独读->状态==新任务执行状态::执行中 && !独读->结束时间 && !独读->普通动作节点
                && 独读->动作输出状态节点组.empty() && 独读->实际状态节点组.empty() && !独读->表达显示回执
                && 队列后.状态==新外设输出队列状态::已读取 && 队列后.消息组.empty(),
                "ordinary-X: independent X/Ds/plan/parameter readback, no business action, output or completion")) return {};
            const auto 被动=独读->结果获取方案.被动达成需求节点;
            std::printf("REL-ORDINARY-X frozen-passive=%llu service=%llu\n",
                static_cast<unsigned long long>(被动.value_or(稳定编码{}).值),
                static_cast<unsigned long long>(独读->执行服务需求.值));
            // 缺被动字段是合法范围外，不造B065-3正例；该条件不阻止B062-4准备。
            return 普通执行归属样本{X,T,独读->执行服务需求,被动};
        };
        std::optional<普通执行归属样本> 普通执行样本;
        if (定向普通X新批 && 需要夹具领域({"B062-4","B065-3"})) {
            const auto 材料=准备隔离有源需求对(&*当前,装配,值体,非部分,ft,核);
            if (!材料) return false;
            const auto& 原=材料->front();
            普通执行样本=准备普通执行归属样本({原.来源.键.接收消息节点,原.来源.采用含义节点,原.D});
            if (!核(普通执行样本.has_value(),"ordinary-X: shared sample for frozen supply fields")) return false;
        }
        表达执行行组 = {
            {"B063-1",-1,{{0,执行归属X},{1,表达归属T}},{},{{0,执行归属X},{1,同项任务}}},
            {"B063-2",-1,{{0,执行归属X},{1,表达采用M}},{},{{0,执行归属X},{1,具名方法}}},
            {"B063-3",-1,{{0,表达归属T},{1,执行归属X}},{},{{0,表达归属T},{1,第二归属X}}},
            {"B205-1",-1,{{0,复合来源子需},{1,本次复合来源}},{},{{0,复合来源子需},{1,另次复合来源}}},
            {"B206-3",-1,{{0,执行归属X},{1,执行中态}},{},{{0,执行归属X},{1,已评估态}}},
        };
        if (普通执行样本) {
            const auto 普通执行X=统一关系执行实例{普通执行样本->X};
            const auto 真实普通服务D=统一关系需求{普通执行样本->服务D};
            const auto 独立另补问D=统一关系需求{第二归属材料->补问};
            if (!核(真实普通服务D!=独立另补问D && 需求.读取需求治理信息(独立另补问D.身份).has_value(),
                "ordinary-X: controlled genuine other Q for negative checks")) return false;
            表达执行行组.push_back({"B062-4",-1,{{0,普通执行X},{1,真实普通服务D}},{},
                {{0,普通执行X},{1,独立另补问D}}});
            if (普通执行样本->被动D && *普通执行样本->被动D!=独立另补问D.身份) {
                const auto 真实被动D=统一关系需求{*普通执行样本->被动D};
                表达执行行组.push_back({"B065-3",-1,{{0,普通执行X},{1,真实被动D}},{},
                    {{0,普通执行X},{1,独立另补问D}}});
            }
        }
        }
        const auto 同列表 = 统一关系需求目标列表{*另需.需求列表项节点};
        const 特征概念定义 正式引用定义{特征概念材料物理类型::存在节点引用,
            特征概念存在引用值域{EC.身份},std::nullopt,特征概念比较规则::存在身份精确,
            特征概念聚合规则::不自动聚合};
        const auto 引用FC = 服务.特征概念服务.建立或取得特征概念(正式引用定义,服务.特征值服务);
        const auto 引用独读 = 有效(引用FC) ? 服务.特征概念服务.获取特征概念(引用FC) : std::nullopt;
        if (!核(引用独读 && 引用独读->值域 == 正式引用定义.值域,"formal existence-reference concept scope"))
            return false;
        const auto 正式范围组 = 服务.存在概念服务.读取先天需求任务方法概念();
        const auto 主体项型 = 服务.特征概念服务.读取先天特征类型槽(先天特征类型槽::需求主体);
        if (!核(当前->正式信息读取 && 正式范围组.信息 && 主体项型.类型根,"formal demand range and subject-slot definition")) return false;
        const auto 需求参数范围 = 统一关系正式参数范围{正式范围组.信息->需求};
        const auto 正式宿主 = 统一关系正式参数宿主{D.身份};
        const auto 主体参数型 = 统一关系正式特征类型{*主体项型.类型根};
        const auto 参数独读 = 当前->正式信息读取->读取正式信息参数保护(正式宿主.身份,需求参数范围.身份);
        if (!核(参数独读.信息 && !参数独读.完整保护组.empty()
            && std::ranges::any_of(参数独读.信息->直接内容组,[&](const auto& 项) {
                return 项.特征类型 == 主体参数型.身份 && 项.内容.状态 == 正式内容值状态::已知
                    && 项.内容.种类 == 正式内容值种类::存在引用 && 项.内容.值
                    && std::get_if<稳定编码>(&*项.内容.值)
                    && std::get<稳定编码>(*项.内容.值) == *装配.自我->自我存在;
            }),"isolated registered direct demand subject")) return false;
        const auto 筹办读回 = 服务.存在概念服务.读取引用内容筹办概念();
        const auto 需求先天 = 当前->世界树.获取先天特征概念();
        if (!核(筹办读回.信息 && 需求先天,"formal reference-bearing demand type")) return false;
        新待完善被认知需求建立请求 引用原始请求{部};
        引用原始请求.已知目标.目标存在节点 = 部;
        引用原始请求.已知目标.目标特征类型概念节点 = ft;
        引用原始请求.已知目标.目标形式 = 新需求目标形式::值;
        const auto 引用原始需求 = 需求.建立待完善被认知需求(引用原始请求);
        if (!核(引用原始需求.需求节点.has_value(),"original isolated partial reference target")) return false;
        const auto 引用目标 = 统一关系正式参数宿主{*引用原始需求.需求节点};
        新普通需求建立请求 引用需求{};
        引用需求.父需求节点 = *装配.自我->服务根需求;
        引用需求.目标存在节点 = 部;
        引用需求.目标.目标特征类型概念节点 = 需求先天->需求;
        引用需求.目标.目标值域概念节点 = 筹办读回.信息->完整被认知需求;
        引用需求.目标.引用内容定位 = 新需求引用内容定位{引用目标.身份,{}};
        引用需求.来源类型 = 新需求来源类型::本能定义;
        const auto 正式引用需求 = 需求.建立或取得普通需求(引用需求);
        if (!核(正式引用需求.需求节点.has_value(),"formal referenced-demand link")) return false;
        const auto 引用宿主 = 统一关系正式参数宿主{*正式引用需求.需求节点};
        const auto 引用保护 = 当前->正式信息读取->读取正式信息参数保护(引用宿主.身份,需求参数范围.身份);
        if (!核(引用保护.信息 && 引用保护.信息->引用概念语义 && !引用保护.完整保护组.empty()
            && 引用保护.信息->引用概念语义->引用内容定位 == 正式内容引用定位{引用目标.身份,{}},
            "reference locator with explicit empty path independently read back")) return false;
        const auto 坐标独读 = 服务.特征概念服务.获取特征概念(先天->三维空间坐标);
        const auto 颜色独读 = 服务.特征概念服务.获取特征概念(先天->RGB颜色);
        const auto* 坐标分量 = 坐标独读 ? std::get_if<特征概念结构化I64值域>(&坐标独读->值域) : nullptr;
        const auto* 颜色分量 = 颜色独读 ? std::get_if<特征概念结构化I64值域>(&颜色独读->值域) : nullptr;
        const auto 取分量范围 = [](const 特征概念I64分量定义& d) {
            统一关系I64分量范围 r{d.单位,{}};
            for (const auto& i : d.值域) r.闭区间.emplace_back(i.下界,i.上界);
            return r;
        };
        if (!核(坐标分量 && 坐标分量->分量.size() >= 2 && 颜色分量 && !颜色分量->分量.empty()
            && 取分量范围(坐标分量->分量.front()) != 取分量范围(颜色分量->分量.front()),
            "independent formal coordinate and color component definitions")) return false;
        const auto 坐标结构 = 统一关系I64多分量域{先天->三维空间坐标};
        const auto 首分量 = 统一关系结构分量角色{坐标分量->分量.front().角色};
        const auto 坐标范围 = 取分量范围(坐标分量->分量.front());
        const auto 颜色范围 = 取分量范围(颜色分量->分量.front());
        constexpr auto 存在引用类 = 统一关系概念引用类别::存在引用;
        const 特征概念定义 集合非空定义{特征概念材料物理类型::U64数组,
            特征概念概念集合值域{{},true},std::nullopt,特征概念比较规则::概念集合身份判等,
            特征概念聚合规则::完整材料精确集合};
        const auto 集合非空FC = 服务.特征概念服务.建立或取得特征概念(集合非空定义,服务.特征值服务);
        const auto 集合非空独读 = 有效(集合非空FC) ? 服务.特征概念服务.获取特征概念(集合非空FC) : std::nullopt;
        if (!核(集合非空独读 && 集合非空独读->值域 == 集合非空定义.值域,
            "official nonempty rule of a concept set definition")) return false;
        auto 必含成员定义 = 集合非空定义;
        必含成员定义.值域 = 特征概念概念集合值域{{EC.身份},true};
        const auto 必含成员FC = 服务.特征概念服务.建立或取得特征概念(必含成员定义,服务.特征值服务);
        const auto 必含成员独读 = 有效(必含成员FC) ? 服务.特征概念服务.获取特征概念(必含成员FC) : std::nullopt;
        if (!核(必含成员FC != 集合非空FC && EC.身份 != 非EC.身份
            && 必含成员独读 && 必含成员独读->值域 == 必含成员定义.值域,
            "independent full required concept projections with an unrelated legal member")) return false;
        // 对照定义槽和同一真实成员集上的领域结果，避免把存在和全属约束混同。
        const 特征概念定义 存在成员定义{特征概念材料物理类型::U64数组,
            特征概念存在集合值域{{},false,{EC.身份},{}},std::nullopt,
            特征概念比较规则::存在集合身份判等,特征概念聚合规则::完整材料精确集合};
        auto 存在全属定义 = 存在成员定义;
        存在全属定义.值域 = 特征概念存在集合值域{{},false,{}, {EC.身份}};
        const auto 含成员FC = 服务.特征概念服务.建立或取得特征概念(存在成员定义,服务.特征值服务);
        const auto 全属FC = 服务.特征概念服务.建立或取得特征概念(存在全属定义,服务.特征值服务);
        const auto 含成员读 = 服务.特征概念服务.获取特征概念(含成员FC);
        const auto 全属读 = 服务.特征概念服务.获取特征概念(全属FC);
        const auto 混合材料 = 服务.特征值服务.保存或取得特征值(材料物理类型::U64数组,
            std::vector<std::uint64_t>{(std::min)(E.值,非.值),(std::max)(E.值,非.值)});
        if (!核(有效(混合材料) && 含成员FC != 全属FC && 含成员读 && 全属读
            && 含成员读->值域 == 存在成员定义.值域 && 全属读->值域 == 存在全属定义.值域,
            "independent existential and universal definitions with a genuine mixed set")) return false;
        const auto 混合含 = 服务.特征概念服务.比较存在集合值域(先天->交互对象集合,
            特征概念准确值{混合材料},std::get<特征概念存在集合值域>(含成员读->值域),服务.特征值服务);
        const auto 混合全 = 服务.特征概念服务.比较存在集合值域(先天->交互对象集合,
            特征概念准确值{混合材料},std::get<特征概念存在集合值域>(全属读->值域),服务.特征值服务);
        if (!核(混合含.状态 == 特征概念规则状态::已完成 && 混合含.满足 == 1
            && 混合全.状态 == 特征概念规则状态::已完成 && 混合全.满足 == 0
            && std::ranges::find(混合全.不属于概念组,EC.身份) != 混合全.不属于概念组.end(),
            "protected owner existential true and universal false on same actual members")) return false;
        if (!核(当前->语言语义差异二次特征类型根 && 当前->无法确认结果概念 && 当前->确认结果概念,
            "registered secondary feature source and independent result bins")) return false;
        const auto 二次输入定义 = 服务.二次特征概念服务.获取二次特征概念(*当前->语言语义差异二次特征类型根);
        const auto 温度比较读号 = 服务.二次特征概念服务.建立或取得语言温度比较方向(
            ft,服务.特征服务,服务.存在概念服务,服务.特征值服务);
        const auto 温度二次定义 = 温度比较读号.概念节点
            ? 服务.二次特征概念服务.获取二次特征概念(*温度比较读号.概念节点) : std::nullopt;
        if (!核(二次输入定义 && 温度二次定义 && !二次输入定义->输入定义组.empty()
            && !温度二次定义->输入定义组.empty(), "two independently read declared argument-source domains")) return false;
        const auto& 原输入 = 二次输入定义->输入定义组.front();
        const auto& 异输入 = 温度二次定义->输入定义组.front();
        const auto 输入位置 = 统一关系二次特征输入位置{原输入.顺序,static_cast<std::int64_t>(原输入.角色)};
        const auto 原范围 = 统一关系二次特征输入范围{static_cast<std::int64_t>(原输入.来源种类),原输入.特征类型概念节点};
        const auto 异范围 = 统一关系二次特征输入范围{static_cast<std::int64_t>(异输入.来源种类),异输入.特征类型概念节点};
        if (!核(原范围 != 异范围 && 原输入.顺序 == 异输入.顺序 && 原输入.角色 == 异输入.角色,
            "same ordered role, distinct formal input sources")) return false;
        const auto 取结果 = [&](稳定编码 id) -> std::optional<统一关系二次特征I64结果域> {
            const auto d = 服务.二次特征概念服务.获取二次特征概念(id);
            if (!d || d->二次特征类型根节点 != *当前->语言语义差异二次特征类型根) return std::nullopt;
            const auto* spans = std::get_if<std::vector<特征概念I64闭区间>>(&d->输出特征概念.值域);
            if (!spans || spans->empty() || d->结果域种类组.empty()) return std::nullopt;
            统一关系二次特征I64结果域 out{d->输出特征概念.单位,{},{}};
            for (const auto& n : *spans) out.闭区间.emplace_back(n.下界,n.上界);
            for (const auto k : d->结果域种类组) out.域解释.push_back(static_cast<std::int64_t>(k));
            return out;
        };
        const auto 区间甲 = 取结果(*当前->无法确认结果概念);
        const auto 区间乙 = 取结果(*当前->确认结果概念);
        if (!核(区间甲 && 区间乙 && 区间甲->单位 == 区间乙->单位 && 区间甲->闭区间 != 区间乙->闭区间,
            "same-unit, distinct formal secondary result domains")) return false;
        新部分服务要求目标 正式完整要求{};
        正式完整要求.目标存在节点 = 人;
        正式完整要求.目标特征类型概念节点 = ft;
        正式完整要求.目标形式 = 新需求目标形式::变化方向;
        正式完整要求.目标变化方向 = 新需求变化方向::增加;
        auto 另完整要求 = 正式完整要求;
        另完整要求.目标变化方向 = 新需求变化方向::减少;
        新部分服务要求目标 尚不完整要求{};
        尚不完整要求.目标存在节点 = 人;
        const auto 正式R = 当前->服务要求.提交或补充要求({"isolated-pattern-requirement","first",人,{},正式完整要求});
        const auto 正式另R = 当前->服务要求.提交或补充要求({"isolated-pattern-requirement","second",人,{},另完整要求});
        const auto 正式空R = 当前->服务要求.提交或补充要求({"isolated-pattern-requirement","partial",人,{},尚不完整要求});
        if (!核(正式R.材料 && 正式R.理解 && 正式另R.材料 && 正式另R.理解 && 正式空R.材料
            && !正式R.材料->确认节点 && !正式另R.材料->确认节点 && !正式空R.材料->理解节点
            && 正式R.理解->节点 != 正式另R.理解->节点,
            "two already published independent previews, neither confirmed, and one actual incomplete requirement")) return false;
        const auto 第一要求 = 统一关系正式部分服务要求{正式R.材料->要求节点};
        const auto 未完要求 = 统一关系正式部分服务要求{正式空R.材料->要求节点};
        const auto 原理解 = 统一关系正式要求理解{正式R.理解->节点,第一要求.身份};
        const auto 另理解 = 统一关系正式要求理解{正式另R.理解->节点,正式另R.材料->要求节点};
        constexpr auto 目标角色 = 新服务要求分项种类::目标存在;
        const auto 原项读回 = 当前->服务要求.读取服务要求分项({原理解.身份,目标角色});
        const auto 另项读回 = 当前->服务要求.读取服务要求分项({另理解.身份,目标角色});
        if (!核(原项读回.状态 == 新服务要求材料读取状态::已读取
            && 另项读回.状态 == 新服务要求材料读取状态::已读取 && 原项读回.材料 && 另项读回.材料
            && 原项读回.材料->引用.理解节点 == 原理解.身份 && 另项读回.材料->引用.理解节点 == 另理解.身份
            && 原项读回.材料->值 == 另项读回.材料->值
            && std::get_if<稳定编码>(&原项读回.材料->值)
            && std::get<稳定编码>(原项读回.材料->值) == 人,
            "same actual field value from two independent published structured requirements")) return false;
        const auto 原分项 = 统一关系正式要求分项{原理解.身份,原理解.原要求,static_cast<std::uint8_t>(目标角色)};
        const auto 另分项 = 统一关系正式要求分项{另理解.身份,另理解.原要求,static_cast<std::uint8_t>(目标角色)};
        const auto 隔离第二人 = 服务.场景服务.建立区间成员存在(场景,{});
        if (!核(当前->人类存在概念节点 && 隔离第二人.存在节点 && 隔离第二人.专属存在概念节点
            && *隔离第二人.存在节点 != 人,"independent isolated human candidate")) return false;
        const auto 分类 = 服务.存在概念服务.归入上位存在概念(
            *隔离第二人.专属存在概念节点,*当前->人类存在概念节点);
        if (!核((分类 == 存在概念操作状态::已更新 || 分类 == 存在概念操作状态::无变化)
            && 服务.存在服务.存在节点属于概念(*隔离第二人.存在节点,*当前->人类存在概念节点)
            && 服务.存在服务.存在节点属于概念(人,*当前->人类存在概念节点),
            "both fixture people have independent formal human qualifications")) return false;
        const auto 另一人确认材料 = 当前->服务要求.建立或取得理解({
            "isolated-pattern-second-human-confirmation",*隔离第二人.存在节点,人,目标,{}});
        const auto 他人确认 = 另一人确认材料.理解 ? 当前->服务要求.确认理解(
            "isolated-pattern-second-human-confirmation",*隔离第二人.存在节点,另一人确认材料.理解->节点)
            : 服务要求确认结果{};
        if (!核(他人确认.确认 && 他人确认.确认->节点 != *C
            && 他人确认.确认->理解.来源人类节点 == *隔离第二人.存在节点,
            "independent valid confirmation from the other human with the same target")) return false;
        const auto 另人确认 = 统一关系服务确认{他人确认.确认->节点};
        const auto 状态结果FT = 任务.获取任务状态特征类型();
        if (!核(状态结果FT && 当前->服务任务特征概念节点,"registered innate causal result types")) return false;
        const auto 状态先天规则组 = 服务.因果服务.查询关系先天结果(*状态结果FT,新关系先天结果种类::特征值域);
        const auto 投影先天规则组 = 服务.因果服务.查询关系先天结果(*当前->服务任务特征概念节点,
            新关系先天结果种类::正式服务任务投影);
        if (!核(!状态先天规则组.empty() && !投影先天规则组.empty(),
            "two independent formally registered relation-innate families")) return false;
        const auto& 状态先天 = 状态先天规则组.front();
        const auto& 投影先天 = 投影先天规则组.front();
        const auto 异先天条件 = std::ranges::find_if(投影先天.定义.全部条件,[&](const auto& x){
            return std::ranges::find(状态先天.定义.全部条件,x) == 状态先天.定义.全部条件.end();
        });
        const auto 状态先天独读 = 服务.因果服务.读取关系先天因果(状态先天.节点);
        if (!核(状态先天独读 && 状态先天独读->定义 == 状态先天.定义
            && !状态先天.定义.全部条件.empty() && 异先天条件 != 投影先天.定义.全部条件.end()
            && 状态先天.定义.唯一结果.结果特征类型 != 投影先天.定义.唯一结果.结果特征类型,
            "independent definition read; distinct formal condition and effect material")) return false;
        const auto 先天K = 统一关系先天因果定义{状态先天.节点};
        const auto 先天本条件 = 统一关系先天条件引用{状态先天.节点,状态先天.定义.全部条件.front().序号};
        const auto 先天异条件 = 统一关系先天条件引用{投影先天.节点,异先天条件->序号};
        const auto 本效果 = 统一关系先天效果材料{状态先天.节点}, 异效果 = 统一关系先天效果材料{投影先天.节点};
        const auto 投影动作 = 服务.动态概念服务.读取动作概念定义保护(投影先天.定义.动作概念);
        const auto 状态动作 = 服务.动态概念服务.读取动作概念定义保护(状态先天.定义.动作概念);
        if (!核(投影动作.信息 && 投影动作.信息->动作定义 && 状态动作.信息 && 状态动作.信息->动作定义
            && 投影动作.信息->动作定义->作用目标.存在概念节点
            && !状态动作.信息->动作定义->作用目标.存在概念节点,
            "formal action scope and a role with no ordinary existence range")) return false;
        const auto 投影目标范围 = 统一关系存在概念{*投影动作.信息->动作定义->作用目标.存在概念节点};
        if (!核(投影目标范围.身份 != 非EC.身份,"distinct legitimate ordinary existence concept for action role")) return false;
        constexpr auto 作用位置 = 统一关系动作概念位置::作用目标;
        const auto 正权重 = 统一关系需求权重{活动治理->权重};
        const auto 不同权重 = 统一关系需求权重{正权重.数量 == 0 ? 1 : 0};
        std::vector<行例> 行组{
            {"B027-1",-1,{{0,统一关系特征概念{文本枚举FC}},{1,统一关系特征值材料节点{文本材料}}}, {},
                {{0,统一关系特征概念{文本枚举FC}},{1,统一关系特征值材料节点{域外文本}}}},
            {"B058-1",-1,{{0,统一关系需求{引用宿主.身份}},{1,统一关系需求{引用目标.身份}},{2,统一关系正式参数内容路径{}}}, {},
                {{0,统一关系需求{引用宿主.身份}},{1,建立D},{2,统一关系正式参数内容路径{}}}},
            {"B011-2",-1,{{0,引用宿主},{1,需求参数范围},{2,引用目标},{3,统一关系正式参数内容路径{}}}, {},
                {{0,引用宿主},{1,需求参数范围},{2,统一关系正式参数宿主{建立D.身份}},{3,统一关系正式参数内容路径{}}},RS::不成立,
                {{0,引用目标},{1,需求参数范围},{2,引用目标},{3,统一关系正式参数内容路径{}}}},
            {"B011-1",-1,{{0,正式宿主},{1,需求参数范围},{2,主体参数型},{3,统一关系正式内容存在引用{*装配.自我->自我存在}}}, {},
                {{0,正式宿主},{1,需求参数范围},{2,主体参数型},{3,统一关系正式内容存在引用{人}}}},
            {"B203-1",-1,{{0,坐标结构},{1,统一关系结构分量序位{0}},{2,首分量},{3,坐标范围}}, {},
                {{0,坐标结构},{1,统一关系结构分量序位{0}},{2,首分量},{3,颜色范围}}},
            {"B204-2",-1,{{0,统一关系特征概念{必含成员FC}},{1,EC}}, {},
                {{0,统一关系特征概念{必含成员FC}},{1,非EC}}},
            {"B204-3",-1,{{0,统一关系特征概念{集合非空FC}},{1,统一关系集合非空要求::要求}}, {},
                {{0,统一关系特征概念{集合非空FC}},{1,统一关系集合非空要求::不要求}}},
            {"B204-4",-1,{{0,统一关系特征概念{含成员FC}},{1,EC}}, {},
                {{0,统一关系特征概念{全属FC}},{1,EC}}},
            {"B204-5",-1,{{0,统一关系特征概念{全属FC}},{1,EC}}, {},
                {{0,统一关系特征概念{含成员FC}},{1,EC}}},
            {"B204-1",-1,{{0,统一关系特征概念{引用FC}},{1,存在引用类},{2,EC}}, {},
                {{0,统一关系特征概念{引用FC}},{1,存在引用类},{2,非EC}}},
            {"B207-4",-1,{{0,模拟声明M},{1,模拟方案I},{2,统一关系方法参数位置{3}}},{},
                {{0,模拟声明M},{1,模拟方案I},{2,统一关系方法参数位置{4}}}},
            {"B207-3",-1,{{0,内容M},{1,*内容左},{2,*内容右},{3,内容规则}}, {},
                {{0,内容M},{1,*内容右},{2,*内容左},{3,内容规则}}},
            {"B069-1",-1,{{0,统一关系方法{配对方法信息->节点}},{1,统一关系方法参数位置{1}},{2,参数材料}}, {},
                {{0,统一关系方法{配对方法信息->节点}},{1,统一关系方法参数位置{1}},{2,另一参数材料}}},
            {"B068-2",-1,{{0,具名方法},{1,统一关系本能登记名{std::string(新本能函数登记名_通用询问)}}}, {},
                {{0,具名方法},{1,统一关系本能登记名{std::string(新本能函数登记名_查词典)}}}},
            {"B206-1",-1,{{0,召回T},{1,采用实例甲}},{},
                {{0,召回T},{1,非采用实例乙}},RS::不成立,
                {{0,异项任务},{1,采用实例甲}}},
            {"B206-2",-1,{{0,召回T},{1,召回I},{2,召回D}},{},
                {{0,召回T},{1,召回I},{2,建立D}},RS::不成立,
                {{0,异项任务},{1,召回I},{2,召回D}}},
            {"B207-6",-1,{{0,缺失事项},{1,采用D},{2,同项任务}}, {},
                {{0,缺失事项},{1,采用D},{2,异项任务}}},
            {"B207-8",-1,{{0,统一关系方法实例根{实例甲结构->节点}},{1,候选甲}}, {},
                {{0,统一关系方法实例根{实例甲结构->节点}},{1,候选乙}}},
            {"B205-2",-1,{{0,同列表},{1,建立D}}, {},{{0,同列表},{1,无阶段根}}},
            {"B205-8",-1,{{0,D},{1,正权重}}, {},{{0,D},{1,不同权重}}},
            {"B205-6",-1,{{0,D},{1,当前活动}}, {},{{0,D},{1,非当前活动}}},
            {"B205-7",-1,{{0,D},{1,统一关系需求完善阶段::待完善}}, {},
                {{0,D},{1,统一关系需求完善阶段::已完善}},RS::不成立,
                {{0,无阶段根},{1,统一关系需求完善阶段::待完善}}},
            {"B019-1",-1,{{0,物理根},{1,统一关系普通场景{场景}}}, {},
                {{0,物理根},{1,统一关系普通场景{未挂接子场景.信息->场景节点}}}},
            {"B202-1",-1,{{0,统一关系普通场景{场景}},{1,统一关系子场景来源节点{确认.身份}},
                {2,统一关系普通场景{未挂接子场景.信息->场景节点}}}, {},
                {{0,统一关系普通场景{场景}},{1,统一关系子场景来源节点{确认.身份}},
                    {2,统一关系普通场景{异来源子场景.信息->场景节点}}}},
            {"B026-1",-1,{{0,统一关系特征值材料节点{文本材料}},{1,统一关系UTF8值材料{*正式文本}}},
                {},{{0,统一关系特征值材料节点{文本材料}},{1,统一关系UTF8值材料{"isolated-other-value-26"}}}},
            {"B018-3",-1,{{0,方法场},{1,场角色},{2,统一关系方法虚拟存在{方法场甲->方法引用.虚拟存在节点}}},{},
                {{0,方法场},{1,场角色},{2,统一关系方法虚拟存在{方法场乙->方法引用.虚拟存在节点}}}},
            {"B018-1",-1,{{0,同项任务},{1,统一关系治理场景{任务场甲->场景节点}}},{},
                {{0,同项任务},{1,统一关系治理场景{任务场乙->场景节点}}}},
            {"B018-2",-1,{{0,统一关系方法{配对方法信息->节点}},{1,统一关系治理场景{方法场甲->场景节点}}},{},
                {{0,统一关系方法{配对方法信息->节点}},{1,统一关系治理场景{方法场乙->场景节点}}}},
            {"B064-3",-1,{{0,异项任务},{1,迁移材料}},{},{{0,同项任务},{1,迁移材料}}},
            {"B075-2",-1,{{0,统一关系方法学习记录{*配对学习记录}},{1,学习P}},{},
                {{0,统一关系方法学习记录{*配对学习记录}},{1,统一关系方法配对{异配对}}}},
            {"B075-1",-1,{{0,方法记录},{1,统一关系方法{另方法信息->节点}}},{},
                {{0,方法记录},{1,统一关系方法{配对方法信息->节点}}}},
            {"B074-3",-1,{{0,句型方法},{1,启用FT},{2,统一关系特征实例{甲方法本体->启用特征节点}}},{},
                {{0,句型方法},{1,启用FT},{2,统一关系特征实例{乙方法本体->启用特征节点}}}},
            {"B073-1",-1,{{0,副本甲},{1,统一关系方法{配对方法信息->节点}}},{},
                {{0,副本甲},{1,统一关系方法{另方法信息->节点}}}},
            {"B073-2",-1,{{0,副本甲},{1,统一关系方法实例根{实例甲结构->节点}}},{},
                {{0,副本甲},{1,统一关系方法实例根{实例乙结构->节点}}}},
            {"B071-1",-1,{{0,组合M},{1,步骤一}},{},{{0,组合M},{1,步骤二}}},
            {"B071-2",-1,{{0,组合M},{1,步骤一},{2,统一关系方法步骤序位{1}}},{},
                {{0,组合M},{1,步骤一},{2,统一关系方法步骤序位{2}}}},
            {"B071-3",-1,{{0,步骤一},{1,统一关系方法{配对方法信息->节点}}},{},
                {{0,步骤一},{1,统一关系方法{另方法信息->节点}}}},
            {"B076-1",-1,{{0,分支M},{1,分支甲},{2,统一关系方法条件项{甲项.项组.back()}}},{},
                {{0,分支M},{1,分支甲},{2,统一关系方法条件项{乙项.项组.back()}}}},
            {"B072-1",-1,{{0,步骤一},{1,统一关系方法结果项{结果甲.项组.front()}},{2,步骤二}},{},
                {{0,步骤一},{1,统一关系方法结果项{结果乙.项组.front()}},{2,步骤二}}},
            {"B070-2",-1,{{0,配对材料},{1,统一关系方法条件项{条件甲.项组.front()}}},{},
                {{0,配对材料},{1,统一关系方法条件项{条件乙.项组.front()}}}},
            {"B207-2",-1,{{0,统一关系方法{配对方法信息->节点}},{1,甲结果项},{2,甲确认方案}},{},
                {{0,统一关系方法{配对方法信息->节点}},{1,甲结果项},{2,乙确认方案}}},
            {"B070-3",-1,{{0,配对材料},{1,统一关系方法结果项{结果甲.项组.front()}}},{},
                {{0,配对材料},{1,统一关系方法结果项{结果乙.项组.front()}}}},
            {"B070-1",-1,{{0,统一关系方法{配对方法信息->节点}},{1,配对材料}},{},
                {{0,句型方法},{1,配对材料}}},
            {"B074-1",-1,{{0,句型方法},{1,统一关系方法虚拟存在{方法甲信息->方法虚拟存在节点}}},{},
                {{0,句型方法},{1,统一关系方法虚拟存在{方法乙信息->方法虚拟存在节点}}}},
            {"B074-2",-1,{{0,句型方法},{1,方法预期启用}},{},
                {{0,句型方法},{1,方法反例启用}}},
            {"B078-1",-1,{{0,*装配.自我->自我存在},{1,统一关系自我根角色::安全},{2,统一关系需求{*装配.自我->安全根需求}}},{},
                {{0,*装配.自我->自我存在},{1,统一关系自我根角色::安全},{2,他目标D}}},
            {"B005-1",-1,{{0,正式结构},{1,项型},{2,统一关系结构内容范围{主项->内容概念}}},{},
                {{0,正式结构},{1,项型},{2,统一关系结构内容范围{另项->内容概念}}}},
            {"B090-1",-1,{{0,*装配.自我->自我存在},{1,安全FT},{2,安全域}},{},
                {{0,非},{1,安全FT},{2,安全域}}},
            {"B057-2",-1,{{0,他目标D},{1,统一关系目标值域概念{*服务值目标->目标.目标值域概念节点}},
                {2,统一关系目标比较概念{*服务值目标->目标.目标比较关系概念节点}}},{},
                {{0,他目标D},{1,统一关系目标值域概念{*安全值目标->目标.目标值域概念节点}},
                {2,统一关系目标比较概念{*安全值目标->目标.目标比较关系概念节点}}}},
            {"B056-2",-1,{{0,D},{1,统一关系需求执行域::被认知}},{},{{0,D},{1,统一关系需求执行域::自我执行}}},
            {"B057-3",-1,{{0,采用D},{1,统一关系需求目标方向::增加}},{},{{0,采用D},{1,统一关系需求目标方向::减少}}},
            {"B101-1",-1,{{0,L},{1,统一关系语言登记键{Zh.信息->登记键}}},{},{{0,L},{1,统一关系语言登记键{En.信息->登记键}}}},
            {"B209-4",-1,{{0,统一关系二次特征定义{二次输入定义->节点}},{1,输入位置},{2,原范围}}, {},
                {{0,统一关系二次特征定义{二次输入定义->节点}},{1,输入位置},{2,异范围}}},
            {"B209-5",-1,{{0,统一关系二次特征定义{*当前->无法确认结果概念}},{1,*区间甲}}, {},
                {{0,统一关系二次特征定义{*当前->无法确认结果概念}},{1,*区间乙}}},
            {"B080-1",-1,{{0,第一要求},{1,原理解}}, {}, {{0,第一要求},{1,另理解}},RS::不成立,
                {{0,未完要求},{1,原理解}}},
            {"B080-2",-1,{{0,第一要求},{1,原分项}}, {}, {{0,第一要求},{1,另分项}},RS::不成立,
                {{0,未完要求},{1,原分项}}},
            {"B080-3",-1,{{0,人},{1,确认}}, {}, {{0,人},{1,另人确认}}},
            {"B051-1",-1,{{0,先天K},{1,先天本条件}}, {}, {{0,先天K},{1,先天异条件}}},
            {"B051-2",-1,{{0,先天K},{1,本效果}}, {}, {{0,先天K},{1,异效果}}},
            {"B208-1",-1,{{0,统一关系动态概念{投影动作.信息->节点}},{1,作用位置},{2,投影目标范围}}, {},
                {{0,统一关系动态概念{投影动作.信息->节点}},{1,作用位置},{2,非EC}},RS::不成立,
                {{0,统一关系动态概念{状态动作.信息->节点}},{1,作用位置},{2,投影目标范围}}},
            {"B209-1",-1,{{0,来源词条},{1,来源甲},{2,词条场景}}, {},
                {{0,来源词条},{1,来源乙},{2,词条场景}},RS::不成立,{{0,W},{1,来源甲},{2,词条场景}}},
            {"B209-2",-1,{{0,W},{1,正式词特征}}, {}, {{0,W},{1,F}}},
            {"B209-3",-1,{{0,语言E},{1,EC}}, {}, {{0,语言E},{1,非EC}}},
            {"B101-2",-1,{{0,L},{1,W},{2,统一关系规范词面{Lex.信息->规范化词面}}},{},
                {{0,L},{1,W},{2,统一关系规范词面{代名首选->词条.规范化词面}}}},
            {"B008-1",-1,{{0,EC},{1,W}},{},{{0,非EC},{1,W}}},
            {"B008-2",-1,{{0,代},{1,统一关系名称词条{代名首选->词条.节点}}},{},{{0,代},{1,W}}},
            {"B009-1",-1,{{0,D},{1,被认知类}},{},{{0,建立D},{1,被认知类}}},
            {"B064-2",-1,{{0,同项任务},{1,任务已建}},{},{{0,同项任务},{1,待找方法}}},
            {"B064-1",-1,{{0,同项任务},{1,统一关系任务虚拟存在{同虚拟->虚拟存在节点}}},{},
                {{0,同项任务},{1,统一关系任务虚拟存在{异虚拟->虚拟存在节点}}}},
            {"B001-1",-1,{{0,E},{1,部}},{},{{0,E},{1,非}}},
            {"B001-1",1,{{0,E}},{部,他}},
            {"B002-1",-1,{{0,E},{1,EC}},{},{{0,E},{1,非EC}}},
            {"B002-1",1,{{0,E}},{EC}},
            {"B021-1",-1,{{0,宿主},{1,F}},{},{{0,宿主},{1,空F}}},
            {"B021-1",1,{{0,宿主}},{F,统一关系特征实例{*他型.特征节点}}},
            {"B023-1",-1,{{0,F},{1,FT}},{},{{0,空F},{1,FT}},RS::成立},
            {"B023-1",1,{{0,F}},{FT}},
            {"B025-1",-1,{{0,F},{1,V}},{},{{0,F},{1,错V}}},
            {"B025-1",1,{{0,F}},{V},{{0,空F}},RS::当前值未知},
            {"B055-1",-1,{{0,D},{1,部}},{},{{0,D},{1,他}}},
            {"B055-1",1,{{0,D}},{部}},
            {"C030-1",-1,{{0,宿主},{1,FT},{2,V}},{},{{0,宿主},{1,FT},{2,错V}}},
            {"C030-1",2,{{0,宿主},{1,FT}},{V},{{0,非},{1,FT}},RS::当前值未知},
            {"C030-2",-1,{{0,宿主},{1,FT},{2,V}},{},{{0,宿主},{1,FT},{2,错V}}},
            {"C061-1",-1,{{0,E},{1,部},{2,D}},{},{{0,E},{1,他},{2,D}}},
            {"C061-1",1,{{0,E},{2,D}},{部}},
            {"C082-1",-1,{{0,确认},{1,同项任务}},{},{{0,确认},{1,异项任务}}},
            {"B003-1",-1,{{0,E},{1,EC}},{},{{0,E},{1,非EC}}},
            {"B054-1",-1,{{0,统一关系需求{父}},{1,建立D}},{},{{0,他目标D},{1,建立D}}},
            {"B056-1",-1,{{0,D},{1,*装配.自我->自我存在}},{},{{0,D},{1,人}}},
            {"B057-1",-1,{{0,采用D},{1,FT}},{},{{0,D},{1,FT}},RS::目标未知},
            {"B062-1",-1,{{0,同项任务},{1,建立D}},{},{{0,同项任务},{1,采用D}}},
            {"B025-2",-1,{{0,F},{1,V}},{},{{0,空F},{1,V}},RS::当前值未知},
            {"B025-4",-1,{{0,F},{1,V}},{},{{0,F},{1,错V}}},
            {"B082-1",-1,{{0,确认},{1,采用D}},{},{{0,确认},{1,建立D}}},
            {"B082-1",1,{{0,确认}},{采用D},{{0,统一关系服务确认{*未采用C}}},RS::确认未采用},
            {"B062-2",-1,{{0,同项任务},{1,采用D}},{},{{0,同项任务},{1,他目标D}}},
            {"B062-2",1,{{0,同项任务}},{建立D,采用D}},
            {"B062-2",0,{{1,采用D}},{同项任务}},
            {"C082-1",1,{{0,确认}},{同项任务},{{0,统一关系服务确认{*无任务C}}},RS::需求无服务任务},
        };
        if (需要夹具领域({"B060-1"}) && !定向语言句型身份) {
            const auto 源=准备隔离有源需求对(&*当前,装配,值体,非部分,ft,核);
            if (!源) return false;
            const auto& 首=源->front();
            const auto& 次=源->back();
            const auto A=统一关系需求首次接收来源{首.来源};
            const auto B源=统一关系需求首次接收来源{次.来源};
            行组.push_back({"B060-1",-1,{{0,统一关系需求{首.D}},{1,A}},{},
                {{0,统一关系需求{首.D}},{1,B源}},RS::不成立,
                {{0,D},{1,A}}});
        }
        const auto 原任务行位 = std::ranges::find_if(行组,[](const auto& 行) {
            return std::string_view(行.编号)=="B064-2";
        });
        if (原任务行位 == 行组.end()) return 核(false,"original expression execution fixture row order");
        行组.insert(原任务行位,表达执行行组.begin(),表达执行行组.end());
        if (!核(有效(配对方法信息->方法头节点) && 有效(另方法信息->方法头节点)
            && 配对方法信息->方法头节点 != 另方法信息->方法头节点,
            "two independent registered method headers")) return false;
        if (!核(配对方法信息->方法头 == 测试配对方法.方法头,"three registered method-header applicability groups")) return false;
        行组.push_back({"B207-1",-1,
            {{0,统一关系方法{配对方法信息->节点}},{1,EC},{2,FT},{3,统一关系特征概念{ft}}},{},
            {{0,统一关系方法{配对方法信息->节点}},{1,非EC},{2,FT},{3,统一关系特征概念{ft}}}});
        行组.push_back({"B068-1",-1,
            {{0,统一关系方法{配对方法信息->节点}},{1,统一关系正式方法头{配对方法信息->方法头节点,配对方法信息->节点}}},{},
            {{0,统一关系方法{配对方法信息->节点}},{1,统一关系正式方法头{另方法信息->方法头节点,另方法信息->节点}}}});
        if (直接上位.概念节点)
            行组.push_back({"B004-1",-1,{{0,EC},{1,统一关系存在概念{*直接上位.概念节点}}},{},{{0,EC},{1,非EC}}});
        else 核(false,"B004-1 isolated concept fixture");
        if (间接上位.概念节点)
            行组.push_back({"B004-2",-1,{{0,EC},{1,统一关系存在概念{*间接上位.概念节点}}},{},{{0,EC},{1,EC}}});
        else 核(false,"B004-2 isolated concept fixture");
        if (正式子)
            行组.push_back({"B022-1",-1,{{0,统一关系特征实例{*正式子}},{1,统一关系特征实例{独立父特征}}},{},{{0,F},{1,统一关系特征实例{独立父特征}}}});
        else 核(false,"B022-1 isolated feature fixture");
        auto& 外设 = 当前->外设世界树;
        const auto 建消息 = [&](std::string_view 窗口, std::string_view 文本, std::uint64_t 序号)
                -> std::optional<新外设消息信息> {
            const auto 窗 = 外设.建立或取得对话框场景("isolated-message-relation",窗口);
            if (!窗.定位) return {};
            // 窗口初始化会写正式的 UTC 基准状态；隔离消息必须严格晚于它。
            const auto 采样 = std::chrono::duration_cast<std::chrono::nanoseconds>(
                std::chrono::system_clock::now().time_since_epoch()).count();
            if (外设.更新接收(*窗.定位,序号,文本,{新状态时间语义::实例绝对UTC,采样+1'000'000})
                != 新外设事实状态::已完成) return {};
            return 外设.查找消息({"isolated-message-relation",std::string(窗口),新外设消息方向::接收,序号});
        };
        const auto msg = 建消息("first","first-isolated-body",1);
        const auto other = 建消息("second","second-isolated-body",2);
        if (!核(当前->中文语言节点.has_value(),"formal language for received local scene")) return false;
        if (!定向语言句型身份) {
        const auto 模式组 = 服务.语言服务.枚举全部表达模式(*当前->中文语言节点,服务.词服务,true);
        const auto 构式 = std::ranges::find_if(模式组.信息组,[](const auto& x) {
            return x.定义.模式标识 == "身份自述.无句号";
        });
        if (!核(模式组.状态 == 新语言知识状态::已完成 && 构式 != 模式组.信息组.end(),
            "registered identity construction for explicit fixture publication")) return false;
        struct 已验局部对象材料 { 新接收局部对象信息 对象; 稳定编码 消息,范围; };
        const auto 局部对象 = [&](std::string_view 窗, std::string_view 正文, std::string_view 期望正文)
            -> std::optional<已验局部对象材料> {
            const auto 消息 = 建消息(窗,正文,1);
            if (!消息) return {};
            const 新接收认知来源键 键{消息->消息节点,0,5,{}};
            const auto 前置 = 服务.语言服务.建立或取得前置来源({键},外设);
            if (!前置.信息) return {};
            const auto 场景 = 当前->自然语言世界树.建立或取得接收来源场景(消息->消息节点);
            if (!场景.信息) return {};
            const auto 建立 = 当前->自然语言世界树.建立或取得接收局部对象(*前置.信息,2,5,构式->节点);
            if (!建立.信息 || 建立.信息->场景 != 场景.信息->场景节点) return {};
            const auto 独读 = 当前->自然语言世界树.读取接收局部对象组(消息->消息节点);
            if (独读.状态 != 新来源子场景状态::已存在 || 独读.对象组.size() != 1) return {};
            const auto& 项 = 独读.对象组.front();
            if (项.存在 != 建立.信息->存在 || 项.场景 != 场景.信息->场景节点
                || 项.声明.前置来源 != 前置.信息->节点 || 项.声明.构式 != 构式->节点
                || 项.声明.起始标量 != 2 || 项.声明.结束标量 != 5) return {};
            auto 小键 = 键;
            小键.原文起点 = 2;
            const auto 原文范围 = 当前->自然语言世界树.建立或取得接收原文范围(服务.语言服务,小键,
                前置.信息->节点,*当前->中文语言节点);
            if (!原文范围.信息) return {};
            新语言原文范围关系证据 p;
            const auto 原文 = 服务.语言服务.读取认知原始语言材料({原文范围.信息->节点},项.场景,
                当前->自然语言世界树,外设,服务.特征值服务,&p);
            if (原文.状态 != 新语言分界工程状态::已完成 || !原文.信息 || 原文.信息->范围UTF8原文 != 期望正文
                || p.原消息 != 消息->消息节点 || p.完整保护.empty()) return {};
            return 已验局部对象材料{项,消息->消息节点,原文范围.信息->节点};
        };
        const auto 局部甲 = 局部对象("local-object-a","我是隔离甲","隔离甲");
        const auto 局部乙 = 局部对象("local-object-b","我是隔离乙","隔离乙");
        if (!核(局部甲 && 局部乙 && 局部甲->对象.场景 != 局部乙->对象.场景 && 局部甲->对象.存在 != 局部乙->对象.存在,
            "independent local objects and formally bound raw ranges")) return false;
        const auto 差异空场景 = 当前->自然语言世界树.建立空场景();
        if (!核(差异空场景.状态==新自然语言场景操作状态::已建立 && 差异空场景.场景节点,
            "formal empty comparison scene")) return false;
        const auto 差异空独读 = 当前->自然语言世界树.读取复制场景(*差异空场景.场景节点);
        const auto 差异实独读 = 当前->自然语言世界树.读取复制场景(*语言实例场景.场景节点);
        using 场景比较态 = 新自然语言场景结构比较状态;
        if (!核(差异空独读.状态==场景比较态::已完成 && 差异空独读.信息
            && 差异空独读.信息->概念实例组.empty() && 差异空独读.信息->普通成员存在组.empty()
            && !差异空独读.完整保护.empty() && 差异实独读.状态==场景比较态::已完成 && 差异实独读.信息
            && 差异实独读.信息->概念实例组.size()==1 && 差异实独读.信息->普通成员存在组.empty()
            && !差异实独读.完整保护.empty() && 差异实独读.信息->概念实例组.front()==*语言实例.实例,
            "independent complete comparison source readback: zero versus one concept instance")) return false;
        const auto 左差S = 统一关系普通场景{*差异空场景.场景节点};
        const auto 右差S = 统一关系普通场景{*语言实例场景.场景节点};
        const auto 差异预期 = 统一关系语言场景差异{static_cast<std::int64_t>(差异实独读.信息->概念实例组.size())};
        行组.push_back({"B044-1",-1,{{0,左差S},{1,右差S},{2,差异预期}},{},
            {{0,左差S},{1,右差S},{2,统一关系语言场景差异{0}}}});
        行组.push_back({"B106-1",-1,{{0,统一关系普通场景{局部甲->对象.场景}},{1,局部甲->对象.存在}},{},
            {{0,统一关系普通场景{局部甲->对象.场景}},{1,局部乙->对象.存在}}});
        行组.push_back({"B104-1",-1,{{0,统一关系外设消息{局部甲->消息}},{1,统一关系消息原文范围{局部甲->范围}}},{},
            {{0,统一关系外设消息{局部甲->消息}},{1,统一关系消息原文范围{局部乙->范围}}}});
        }
        if (msg && other) {
            const auto id = 统一关系外设消息{msg->消息节点};
            const auto 同窗 = 统一关系外设窗口{msg->窗口节点}, 异窗 = 统一关系外设窗口{other->窗口节点};
            const auto 正文 = 统一关系外设正文{msg->正文材料节点}, 异文 = 统一关系外设正文{other->正文材料节点};
            const auto 场景 = 统一关系外设场景{msg->场景节点}, 异景 = 统一关系外设场景{other->场景节点};
            const auto 键 = 统一关系外设消息来源{"isolated-message-relation","first",1,1};
            const auto 异键 = 统一关系外设消息来源{"isolated-message-relation","second",1,2};
            行组.push_back({"B083-1",-1,
                {{0,同窗},{1,统一关系宿主窗口键{"isolated-message-relation","first"}}},{},
                {{0,同窗},{1,统一关系宿主窗口键{"isolated-message-relation","second"}}}});
            行组.push_back({"B083-2",-1,{{0,同窗},{1,场景}},{},{{0,同窗},{1,异景}}});
            const auto 网页确认 = 外设.明确确认本次网页交互("isolated-message-relation","first");
            if (!核(网页确认.状态 == 新外设事实状态::已完成 && 网页确认.确认
                && 网页确认.窗口 == 同窗.身份 && 网页确认.场景 == 场景.身份,
                "isolated formal webpage confirmation attached to original window")) return false;
            const auto 首窗计数 = 外设.读取接收数量变化(msg->来源,msg->消息节点);
            const auto 次窗计数 = 外设.读取接收数量变化(other->来源,other->消息节点);
            if (!核(首窗计数.变化 && 次窗计数.变化 && 首窗计数.变化->窗口 == 同窗.身份
                && 次窗计数.变化->窗口 == 异窗.身份 && 首窗计数.变化->后.节点 != 次窗计数.变化->后.节点,
                "independent receive-count snapshots from both formal windows")) return false;
            行组.push_back({"B087-3",-1,{{0,同窗},{1,统一关系来源保护接收变化{首窗计数.变化->动态,msg->消息节点}}},{},
                {{0,同窗},{1,统一关系来源保护接收变化{次窗计数.变化->动态,other->消息节点}}}});
            行组.push_back({"B087-2",-1,{{0,同窗},{1,统一关系状态节点{首窗计数.变化->后.节点}}},{},
                {{0,同窗},{1,统一关系状态节点{次窗计数.变化->后.节点}}}});
            const auto 本次确认 = 统一关系外设网页确认{*网页确认.确认};
            const auto 次窗确认 = 外设.明确确认本次网页交互("isolated-message-relation","second");
            if (!核(次窗确认.状态 == 新外设事实状态::已完成 && 次窗确认.确认,
                "second genuine webpage window confirmation for cross-window counterexample")) return false;
            const auto 建临时 = [&](std::string_view 名) -> std::optional<新临时交互场景信息> {
                const auto 材料 = 外设.读取已确认临时场景来源("isolated-message-relation",名);
                const auto& c = 材料.确认;
                if (c.状态 != 新外设事实状态::已完成 || !c.场景 || !c.窗口 || !c.确认 || !材料.本窗外设对端) return {};
                const auto 采用 = 当前->世界树.采用已确认临时交互场景(
                    {*c.场景,*c.窗口,*c.确认,*材料.本窗外设对端});
                return 采用.状态 == 新场景范围成员读取状态::已完成 ? 采用.信息 : std::nullopt;
            };
            const auto 临时甲 = 建临时("first"), 临时乙 = 建临时("second");
            if (!核(临时甲 && 临时乙 && 临时甲->场景 != 临时乙->场景
                && 临时甲->本窗对端 != 临时乙->本窗对端
                && 临时甲->来源.确认 == 本次确认.身份 && 临时乙->来源.确认 == *次窗确认.确认
                && 临时甲->自我 == 临时乙->自我,
                "same self, separate formally adopted temporary scenes and peer roles")) return false;
            const auto 待采用消息 = 建消息("third","third-isolated-body",3);
            const auto 待采用确认 = 待采用消息 ? 外设.明确确认本次网页交互("isolated-message-relation","third")
                : 新外设网页交互确认结果{};
            if (!核(待采用确认.状态 == 新外设事实状态::已完成 && 待采用确认.确认,
                "actual third confirmation without any adopted temporary scene")) return false;
            行组.push_back({"B088-1",-1,{{0,本次确认},{1,统一关系普通场景{临时甲->场景}}},{},
                {{0,本次确认},{1,统一关系普通场景{临时乙->场景}}},RS::不成立,
                {{0,统一关系外设网页确认{*待采用确认.确认}},{1,统一关系普通场景{临时甲->场景}}}});
            行组.push_back({"B084-2",-1,{{0,本次确认},{1,临时甲->自我},{2,临时甲->本窗对端}},{},
                {{0,本次确认},{1,临时甲->自我},{2,临时乙->本窗对端}}});
            const auto 带角色消息 = 建消息("first","with-published-role",4);
            if (!核(带角色消息 && 带角色消息->消息节点 != msg->消息节点,
                "actual received message after formal temporary-scene adoption")) return false;
            const auto 消息角色 = 当前->世界树.读取原消息场景角色事实({带角色消息->消息节点,
                带角色消息->场景节点,带角色消息->窗口节点,带角色消息->正文材料节点,带角色消息->来源.方向});
            if (!核(消息角色.状态 == 新原消息角色状态::已完成 && 消息角色.事实
                && 消息角色.事实->场景 == 临时甲->场景 && 消息角色.事实->说话者 == 临时甲->本窗对端
                && 消息角色.事实->受话者 == 临时甲->自我,
                "independent published original-message roles for the selected window")) return false;

            if (!定向基础句型身份组) {
                // 有返回值即定向验收完成或失败；全量语言验证成功才继续原基础流程。
                const auto 语言结果 = 验证句型语言路径(
                    &*当前, 装配, 所有者, 关系, 整体, 部分, 非部分, 值体, 直接上位.概念节点, E, 部, 非, 宿主,
                    ft, 单位, 人, V, 核, 建消息, 定向语言句型身份, 定向B003主张, 定向B003接收,
                    定向B003出站, 定向有源需求准备, 定向多句型, 定向单关系);
                if (语言结果.has_value()) return *语言结果;
            }
            // B088-2 的后续接收改变现时集合；在发布完成后重新取得同窗当前载体。
            const auto 来源首窗 = 外设.读取对话框来源(同窗.身份);
            if (!核(来源首窗 && 来源首窗->定位.接收消息特征,"formal receive-collection feature in original window")) return false;
            const auto 集保护 = 服务.特征服务.捕获引用集合更新保护(*来源首窗->定位.接收消息特征);
            if (!核(集保护.信息 && 有效(集保护.信息->当前准确材料节点) && !集保护.信息->完整保护组.empty(),
                "actual protected message collection material")) return false;
            const auto 消息集合 = 统一关系正式消息集合{
                集保护.信息->当前准确材料节点,同窗.身份,统一关系当前消息方向::接收};
            行组.push_back({"B026-2",-1,{{0,消息集合},{1,id}}, {},
                {{0,消息集合},{1,统一关系外设消息{other->消息节点}}}});
            const auto 正式消息 = 统一关系外设消息{带角色消息->消息节点};
            constexpr auto 说话位 = 统一关系原消息角色::说话者;
            行组.push_back({"B088-2",-1,{{0,正式消息},{1,说话位},{2,临时甲->本窗对端}},{},
                {{0,正式消息},{1,说话位},{2,临时乙->本窗对端}},RS::不成立,
                {{0,id},{1,说话位},{2,临时甲->本窗对端}}});
            行组.push_back({"B084-1",-1,{{0,本次确认},{1,场景}}, {},{{0,本次确认},{1,异景}}});
            行组.push_back({"B084-3",-1,{{0,本次确认},{1,同窗}}, {},{{0,本次确认},{1,异窗}}});
            行组.push_back({"B085-1",-1,{{0,id},{1,同窗}},{},{{0,id},{1,异窗}}});
            行组.push_back({"B085-2",-1,{{0,id},{1,键}},{},{{0,id},{1,异键}}});
            行组.push_back({"B085-3",-1,{{0,id},{1,正文}},{},{{0,id},{1,异文}}});
            行组.push_back({"B085-4",-1,{{0,id},{1,场景}},{},{{0,id},{1,异景}}});
        } else 核(false,"B085 isolated official message fixtures");
        const auto B086前 = 行组.size();
        const auto 链窗 = 外设.建立或取得对话框场景("isolated-message-relation","reply");
        const auto 读时 = []{
            const auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
                std::chrono::system_clock::now().time_since_epoch()).count();
            return 新状态强时间{新状态时间语义::实例绝对UTC,ns+1'000'000};
        };
        if (链窗.定位 && msg) {
            const auto& w = *链窗.定位;
            const auto out = 外设.输出入列({w,1,"isolated-answer"});
            const auto wrong = 外设.输出入列({w,2,"isolated-unrelated-output"});
            if (out.消息 && wrong.消息) {
                const auto oid = out.消息->消息节点;
                if (外设.更新发送(w,1,"isolated-answer",读时(),oid) == 新外设事实状态::已完成
                    && 外设.更新接收(w,1,"isolated-ack",读时(),oid) == 新外设事实状态::已完成) {
                    const auto 来 = 外设.查找消息({"isolated-message-relation","reply",新外设消息方向::接收,1});
                    const auto 送 = 外设.查找消息({"isolated-message-relation","reply",新外设消息方向::发送,1});
                    if (来 && 送) {
                        const auto 目标 = 统一关系外设消息{oid};
                        const auto 异目标 = 统一关系外设消息{wrong.消息->消息节点};
                        行组.push_back({"B086-1",-1,{{0,统一关系外设消息{来->消息节点}},{1,目标}},{},{{0,统一关系外设消息{msg->消息节点}},{1,目标}}});
                        行组.push_back({"B086-2",-1,{{0,统一关系外设消息{送->消息节点}},{1,目标}},{},{{0,统一关系外设消息{送->消息节点}},{1,异目标}}});
                    }
                }
            }
        }
        if (!核(行组.size() == B086前 + 2u,"B086 isolated output-send-response fixtures")) return false;
        if (msg && other) {
            const auto W = 统一关系外设窗口{msg->窗口节点};
            const auto 接收 = 统一关系当前消息方向::接收;
            行组.push_back({"B087-1",-1,{{0,W},{1,接收},{2,统一关系外设消息{msg->消息节点}}},
                {},{{0,W},{1,接收},{2,统一关系外设消息{other->消息节点}}}});
        }
        const auto 区间F = 服务.特征服务.建立区间值特征(ft,
            特征概念值域{std::vector<特征概念I64闭区间>{{21,25}}});
        if (有效(区间F)) {
            const auto 区间 = 统一关系I64区间材料{单位,{{21,25}}};
            const auto 历史 = 统一关系I64区间材料{单位,{{23,23}}};
            行组.push_back({"B025-3",-1,{{0,统一关系特征实例{区间F}},{1,区间}},{},{{0,F},{1,区间}},RS::当前值未知});
            行组.push_back({"B025-5",-1,{{0,F},{1,历史}},{},{{0,F},{1,区间}}});
        } else 核(false,"B025-3 isolated exact interval fixture");
        const auto 坐标定义=服务.特征概念服务.获取特征概念(服务.特征概念服务.获取先天特征概念().value().三维空间坐标);
        const auto 毫米编码=坐标定义 ? std::get<特征概念结构化I64值域>(坐标定义->值域).分量.at(0).单位 : std::nullopt;
        if (毫米编码) {
            const auto 摄氏 = 统一关系正式单位{单位};
            const auto 毫米 = 统一关系正式单位{*毫米编码};
            const auto 名字 = 服务.语言服务.选取计量名称(L.身份,摄氏.身份);
            if (!名字.匹配节点) return 核(false,"formal unit lexical readback");
            const auto W单位 = 统一关系名称词条{*名字.匹配节点};
            行组.push_back({"B102-1",-1,{{0,L},{1,W单位},{2,摄氏}},{},{{0,L},{1,W单位},{2,毫米}}});
            const auto FC = 统一关系特征概念{ft};
            const auto 完整温域 = 统一关系I64区间材料{单位,{{-273,(std::numeric_limits<std::int64_t>::max)()}}};
            const auto 实例点域 = 统一关系I64区间材料{单位,{{23,23}}};
            const auto I64规则 = 统一关系比较规则材料{static_cast<std::int64_t>(特征概念比较规则::I64数值)};
            const auto 异规则 = 统一关系比较规则材料{static_cast<std::int64_t>(特征概念比较规则::完整材料精确)};
            行组.push_back({"B028-1",-1,{{0,F},{1,摄氏}},{},{{0,F},{1,毫米}}});
            行组.push_back({"B028-2",-1,{{0,FC},{1,摄氏}},{},{{0,FC},{1,毫米}}});
            行组.push_back({"B029-1",-1,{{0,FC},{1,完整温域}},{},{{0,FC},{1,实例点域}}});
            行组.push_back({"B029-2",-1,{{0,FC},{1,I64规则}},{},{{0,FC},{1,异规则}}});
        }
        const auto 温FC = 服务.特征服务.读取关系特征概念定义保护(状态->特征类型概念节点);
        const auto RGB定义 = 服务.特征服务.读取关系特征概念定义保护(先天->RGB颜色);
        if (!温FC.信息 || !RGB定义.信息 || 温FC.信息->类型根 == RGB定义.信息->类型根)
            return 核(false,"distinct formal feature definition roots");
        行组.push_back({"B007-1",-1,
            {{0,统一关系特征概念{状态->特征类型概念节点}},{1,统一关系特征类型根{温FC.信息->类型根}}},{},
            {{0,统一关系特征概念{状态->特征类型概念节点}},{1,统一关系特征类型根{RGB定义.信息->类型根}}}});
        const auto 场父 = 服务.场景服务.建立场景(场景);
        if (!场父.场景节点) return 核(false,"formal parent scene");
        const auto 场子 = 服务.场景服务.建立场景(*场父.场景节点);
        if (!场子.场景节点) return 核(false,"formal child scene");
        const auto 场孙 = 服务.场景服务.建立场景(*场子.场景节点);
        const auto 父内 = 服务.场景服务.建立区间成员存在(*场父.场景节点,{});
        const auto 子内 = 服务.场景服务.建立区间成员存在(*场子.场景节点,{});
        if (!场孙.场景节点 || !父内.存在节点 || !子内.存在节点)
            return 核(false,"formal scene range and members");
        const auto 场甲 = 统一关系普通场景{*场父.场景节点};
        const auto 场乙 = 统一关系普通场景{*场子.场景节点};
        const auto 场丙 = 统一关系普通场景{*场孙.场景节点};
        constexpr auto 严格 = 统一关系场景范围形态::严格后代;
        行组.push_back({"B013-1",-1,{{0,场甲},{1,*父内.存在节点}},{},{{0,场甲},{1,*子内.存在节点}}});
        行组.push_back({"B014-1",-1,{{0,场甲},{1,场乙}},{},{{0,场甲},{1,场丙}}});
        行组.push_back({"B014-2",-1,{{0,场甲},{1,严格},{2,场丙}},{},{{0,场甲},{1,严格},{2,场甲}}});
        if (服务.场景服务.添加边界存在(场甲.身份,非) != 新场景操作状态::已完成)
            return 核(false,"formal scene boundary reference");
        行组.push_back({"B015-1",-1,{{0,场甲},{1,非}},{},{{0,场甲},{1,*父内.存在节点}}});
        const auto St = 统一关系状态节点{状态->节点};
        const auto 场根 = 统一关系普通场景{场景};
        行组.push_back({"B016-1",-1,{{0,场根},{1,St}},{},{{0,场甲},{1,St}}});
        const auto 固定FC = 统一关系特征概念{状态->特征类型概念节点};
        const auto 异FC = 统一关系特征概念{先天->RGB颜色};
        const auto 无值实例材料 = 服务.特征服务.获取特征(空F.身份);
        if (!核(无值实例材料 && !无值实例材料->当前值
            && 无值实例材料->特征概念节点 != 异FC.身份,"formal concept of a real value-unknown feature")) return false;
        行组.push_back({"B024-1",-1,{{0,空F},{1,统一关系特征概念{无值实例材料->特征概念节点}}},
            {},{{0,空F},{1,异FC}}});
        行组.push_back({"B033-1",-1,{{0,St},{1,宿主}},{},{{0,St},{1,非}}});
        行组.push_back({"B033-2",-1,{{0,St},{1,F}},{},{{0,St},{1,空F}}});
        行组.push_back({"B033-3",-1,{{0,St},{1,统一关系强时间材料{1,1}}},{},{{0,St},{1,统一关系强时间材料{1,2}}}});
        行组.push_back({"B033-4",-1,{{0,St},{1,V}},{},{{0,St},{1,错V}}});
        行组.push_back({"B033-5",-1,{{0,St},{1,固定FC}},{},{{0,St},{1,异FC}}});
        if (需要夹具领域({"B042-2","B041-3","B041-4","B016-2","B035-1","B035-2","B037-1",
                "B208-3","B036-1","B208-2","B042-1","B045-1","B045-2","B038-1","B038-2","B038-3","B038-4","B038-5","B039-1","B040-1",
                            "B208-4","B207-7","B048-1","B048-2","B049-1","B050-1","B050-2","B046-1","B046-2","B047-1",
                            "B006-1","B041-1","B053-1","B053-2","B053-3"})) {
        const auto 变化宿主 = 服务.场景服务.建立成员存在(场景,{{},{{ft,23}}},
            新状态强时间{新状态时间语义::实例绝对UTC,3});
        if (变化宿主.存在节点 && 变化宿主.初始状态节点组.size() == 1) {
            const auto 前 = 服务.状态服务.获取状态(变化宿主.初始状态节点组.front());
            if (前) {
                const auto X = *变化宿主.存在节点;
                const auto 后 = 服务.场景服务.更新场景内存在特征值(场景,X,前->来源实例特征节点,
                    std::int64_t{24},{新状态时间语义::实例绝对UTC,4});
                if (后.状态节点) {
                    const auto 定序规则 = 统一关系比较规则材料{static_cast<std::int64_t>(特征概念比较规则::I64数值)};
                    const auto 参照材料 = 统一关系状态冻结准确材料{前->节点};
                    const auto 目标材料 = 统一关系状态冻结准确材料{*后.状态节点};
                    const auto expected = 统一关系带单位I64{-1,单位};
                    行组.push_back({"B042-2",-1,{{0,定序规则},{1,参照材料},{2,目标材料},{3,expected}}, {},
                        {{0,定序规则},{1,目标材料},{2,参照材料},{3,expected}}});
                    const auto 动 = 服务.动态服务.建立原子动态(X,前->节点,*后.状态节点);
                    if (动.动态节点) {
                        const auto Δ = 统一关系动态节点{*动.动态节点};
                        if (!动.动态概念节点) return 核(false,"formal change concept identity");
                        const auto C定义 = 服务.动态概念服务.获取动态概念(*动.动态概念节点);
                        const auto 项ID = 服务.动态概念服务.读取状态变化项身份(*动.动态概念节点,0);
                        if (!C定义 || C定义->状态变化组.size() != 1 || !项ID)
                            return 核(false,"formal dynamic change item");
                        const auto& 项材 = C定义->状态变化组.front();
                        if (!项材.前值域概念节点 || !项材.后值域概念节点
                            || 项材.前值域概念节点 == 项材.后值域概念节点)
                            return 核(false,"distinct formal pre and post domains");
                        const auto 项 = 统一关系动态定义项{*项ID};
                        const auto 前域 = 统一关系目标值域概念{*项材.前值域概念节点};
                        const auto 后域 = 统一关系目标值域概念{*项材.后值域概念节点};
                        行组.push_back({"B041-3",-1,{{0,项},{1,前域}},{},{{0,项},{1,后域}}});
                        行组.push_back({"B041-4",-1,{{0,项},{1,后域}},{},{{0,项},{1,前域}}});
                        if (服务.场景服务.添加动态(场景,Δ.身份) != 新场景操作状态::已完成)
                            return 核(false,"formal dynamic scene attachment");
                        行组.push_back({"B016-2",-1,{{0,场根},{1,Δ}},{},{{0,场甲},{1,Δ}}});
                        const auto 前S = 统一关系状态节点{前->节点}, 后S = 统一关系状态节点{*后.状态节点};
                        行组.push_back({"B035-1",-1,{{0,Δ},{1,前S}},{},{{0,Δ},{1,后S}}});
                        if (需要夹具领域({"B045-2"})) {
                            新_二次特征类 二次(服务.特征服务,服务.二次特征概念服务);
                            const auto 后状态=服务.状态服务.获取状态(*后.状态节点);
                            if (!核(后状态 && 前->固定准确值 && 后状态->固定准确值,"B045-2 real fixed endpoints")) return false;
                            新二次跨类型变化比较请求 req;
                            req.参照变化=二次特征时间变化输入{Δ.身份,前->强时间.纳秒,后状态->强时间.纳秒};
                            req.目标变化=二次特征类型变化输入{Δ.身份,ft,*前->固定准确值,*后状态->固定准确值};
                            const auto 预期=二次.比较跨特征类型变化(req);
                            const auto 规则差=服务.特征服务.按概念比较特征值(ft,*后状态->固定准确值,*前->固定准确值);
                            const auto refer=后状态->强时间.纳秒-前->强时间.纳秒;
                            if (!核(预期.状态==新二次跨类型变化比较状态::已完成
                                && 预期.二次特征类型概念节点 && 预期.单位参照目标变化量
                                && 规则差.状态==新特征比较状态::已完成 && 规则差.比较值
                                && refer>0 && 预期.参照原始变化量==refer && 预期.目标原始变化量==规则差.比较值
                                && 预期.单位参照目标变化量==*规则差.比较值/refer,
                                "B045-2 expected quotient from actual signed FT rule divided by UTC nanoseconds")) return false;
                            // 只读事实服务不提供写权限，沿世界树已登记动态的正式入口产生结果。
                            const auto 处理=当前->世界树.处理已登记动态概念(服务.场景服务,场景,Δ.身份);
                            if (!核(处理.原实例概念节点==动.动态概念节点,
                                "B045-2 formal owner processes the same registered dynamic")) return false;
                            const auto root=*预期.二次特征类型概念节点;
                            const auto id=服务.动态概念服务.读取动态二次特征项身份(*动.动态概念节点,0,root);
                            if (!核(id.has_value(),"B045-2 formal published result identity")) return false;
                            稳定编码 actualC{};
                            动态概念特征项 actual{};
                            std::vector<基础联合节点快照> actualProof;
                            if (!核(服务.动态服务.读取动态二次特征项保护(*id,actualC,actual,actualProof)==基础结构操作状态::已完成
                                && !actualProof.empty() && actualC==*动.动态概念节点 && actual.状态间位置==0
                                && actual.前来源状态节点==前->节点 && actual.后来源状态节点==*后.状态节点
                                && actual.二次特征类型概念节点==root && actual.准确结果==预期.单位参照目标变化量,
                                "B045-2 independent persisted result and exact source/role order")) return false;
                            const auto dp=服务.二次特征概念服务.读取二次特征定义保护(root);
                            if (!核(dp.信息 && !dp.预期节点组.empty() && !dp.信息->输出特征概念.单位,
                                "B045-2 unitless formal output root")) return false;
                            const auto* 域=std::get_if<std::vector<特征概念I64闭区间>>(&dp.信息->输出特征概念.值域);
                            std::optional<std::int64_t> 反;
                            if (域) for (const auto& i:*域) {
                                if (i.下界!=*actual.准确结果) {反=i.下界;break;}
                                if (i.上界!=*actual.准确结果) {反=i.上界;break;}
                            }
                            if (!核(反.has_value(),"B045-2 distinct value in same formally read root range")) return false;
                            const auto inA=统一关系变化材料{Δ.身份,前S.身份,后S.身份,统一关系变化种类::时间,std::nullopt};
                            const auto inB=统一关系变化材料{Δ.身份,前S.身份,后S.身份,统一关系变化种类::特征,ft};
                            行组.push_back({"B045-2",-1,{{0,inA},{1,inB},{2,统一关系二次准确I64{root,*actual.准确结果}}},{},
                                {{0,inA},{1,inB},{2,统一关系二次准确I64{root,*反}}}});
                        }
                        行组.push_back({"B035-2",-1,{{0,Δ},{1,后S}},{},{{0,Δ},{1,前S}}});
                        行组.push_back({"B037-1",-1,{{0,Δ},{1,X}},{},{{0,Δ},{1,非}}});
                        特征概念定义 长度定义;
                        长度定义.材料类型 = 特征概念材料物理类型::I64标量;
                        长度定义.值域 = std::vector<特征概念I64闭区间>{{0,100}};
                        长度定义.单位 = 毫米编码;
                        const auto 长度 = 服务.特征概念服务.建立或取得特征概念强类型(长度定义,服务.特征值服务);
                        if (!核(长度定义.单位 && 长度.状态 == 特征概念规则状态::已完成 && 长度.概念节点
                            && 服务.特征概念服务.读取所属类型根概念(*长度.概念节点) == 长度.概念节点
                            && *长度.概念节点 != ft,"second independent formal scalar FT")) return false;
                        const auto 双特征 = 服务.场景服务.建立成员存在(场景,{{},{{ft,23},{*长度.概念节点,50}}},
                            新状态强时间{新状态时间语义::实例绝对UTC,6});
                        if (!核(双特征.存在节点 && 双特征.初始状态节点组.size() == 2,"two different formal FT on one object")) {
                            std::printf("REL-PATTERN-MATERIAL B036 scene-status=%d\n",static_cast<int>(双特征.状态));
                            return false;
                        }
                        std::vector<稳定编码> 原子成员;
                        for (const auto s : 双特征.初始状态节点组) {
                            const auto before = 服务.状态服务.获取状态(s);
                            if (!核(before && before->固定准确值 && std::holds_alternative<std::int64_t>(*before->固定准确值),
                                "formal initial state with fixed scalar")) return false;
                            const bool isLength = 服务.特征概念服务.读取所属类型根概念(before->特征类型概念节点) == 长度.概念节点;
                            const auto after = 服务.场景服务.更新场景内存在特征值(场景,*双特征.存在节点,
                                before->来源实例特征节点,std::int64_t{isLength ? 51 : 24},
                                {新状态时间语义::实例绝对UTC,isLength ? 8 : 7});
                            if (!核(after.状态节点.has_value(),"changed state of that same FT")) return false;
                            const auto unit = 服务.动态服务.建立原子动态(*双特征.存在节点,s,*after.状态节点);
                            if (!核(unit.动态节点.has_value(),"genuine atomic member for composite")) return false;
                            原子成员.push_back(*unit.动态节点);
                            if (isLength) {
                                const auto 次概念 = unit.动态概念节点;
                                const auto 次项 = 次概念 ? 服务.动态概念服务.读取状态变化项身份(*次概念,0) : std::nullopt;
                                if (!核(次概念 && 次项 && *次概念 != *动.动态概念节点 && *次项 != *项ID,
                                    "different actual dynamic concept with an independently read item at the same ordinal")) return false;
                                const auto 当前C = 统一关系动态概念{*动.动态概念节点};
                                const auto 顺位 = 统一关系结构分量序位{0};
                                行组.push_back({"B208-3",-1,{{0,当前C},{1,项},{2,顺位}}, {},
                                    {{0,当前C},{1,统一关系动态定义项{*次项}},{2,顺位}}});
                            }
                        }
                        const auto 合 = 服务.动态服务.建立复合动态(*双特征.存在节点,原子成员);
                        if (!核(合.动态节点.has_value(),"formal composite from distinct FT")) {
                            std::printf("REL-PATTERN-MATERIAL B036 composite-status=%d\n",static_cast<int>(合.状态));
                            return false;
                        }
                        const auto 宿主Δ = 统一关系动态节点{*合.动态节点};
                        行组.push_back({"B036-1",-1,{{0,宿主Δ},{1,统一关系动态节点{原子成员.front()}}},{},{{0,宿主Δ},{1,Δ}}});
                        const auto 复合读回 = 服务.动态服务.获取动态(宿主Δ.身份);
                        if (!核(复合读回.has_value(),"independent composite readback for time relation")) return false;
                        const auto& times = 复合读回->跨特征时间组;
                        const auto 复合概念 = 合.动态概念节点
                            ? 服务.动态概念服务.获取动态概念(*合.动态概念节点) : std::nullopt;
                        if (!核(复合概念 && 复合概念->动态特征组.size() >= 2,
                            "real composite definition retains multiple formal secondary feature items")) return false;
                        const auto& 本二次项 = 复合概念->动态特征组[0];
                        const auto& 异二次项 = 复合概念->动态特征组[1];
                        const auto 本二次项ID = 服务.动态概念服务.读取动态二次特征项身份(
                            复合概念->节点,本二次项.状态间位置,本二次项.二次特征类型概念节点);
                        const auto 异二次项ID = 服务.动态概念服务.读取动态二次特征项身份(
                            复合概念->节点,异二次项.状态间位置,异二次项.二次特征类型概念节点);
                        if (!核(本二次项ID && 异二次项ID && *本二次项ID != *异二次项ID
                            && 本二次项.状态间位置 >= 0 && 本二次项.状态间位置 != 异二次项.状态间位置
                            && std::ranges::any_of(times,[&](const auto& t) {
                                return 本二次项.二次特征类型概念节点 == t.二次特征类型概念节点
                                    && 本二次项.结果值域概念节点 == t.结果值域概念节点
                                    && 本二次项.准确结果 == t.时间差纳秒 && 本二次项.前来源状态节点 == t.前状态节点
                                    && 本二次项.后来源状态节点 == t.后状态节点;
                            }),"verified stored type, result, range and both real source states")) return false;
                        const auto 二次DC = 统一关系动态概念{复合概念->节点};
                        const auto 存储顺位 = 统一关系结构分量序位{static_cast<std::size_t>(本二次项.状态间位置)};
                        行组.push_back({"B208-2",-1,{{0,二次DC},{1,统一关系动态二次特征项{*本二次项ID}},{2,存储顺位}},
                            {},{{0,二次DC},{1,统一关系动态二次特征项{*异二次项ID}},{2,存储顺位}}});
                        const auto diff = std::ranges::find_if(times,[](const auto& x){ return x.时间差纳秒 > 0; });
                        if (!核(diff != times.end(),"formal positive-duration cross-FT time row")) return false;
                        const auto before = 服务.状态服务.获取状态(diff->前状态节点);
                        const auto after = 服务.状态服务.获取状态(diff->后状态节点);
                        if (!核(before && after && after->强时间.纳秒-before->强时间.纳秒 == diff->时间差纳秒
                            && diff->前特征类型概念节点 != diff->后特征类型概念节点,
                            "ordered states and corroborated formal interval")) return false;
                        const auto first = 统一关系状态节点{diff->前状态节点};
                        const auto second = 统一关系状态节点{diff->后状态节点};
                        行组.push_back({"B042-1",-1,{{0,first},{1,second},{2,统一关系时间差纳秒{diff->时间差纳秒}}}, {},
                            {{0,second},{1,first},{2,统一关系时间差纳秒{diff->时间差纳秒}}}});
                        行组.push_back({"B045-1",-1,{{0,宿主Δ},{1,first},{2,second},{3,统一关系时间差纳秒{diff->时间差纳秒}}},
                            {},{{0,宿主Δ},{1,first},{2,second},{3,统一关系时间差纳秒{diff->时间差纳秒+1}}}});
                        if (需要夹具领域({"B038-1","B038-2","B038-3","B038-4","B038-5","B039-1","B040-1",
                            "B208-4","B207-7","B048-1","B048-2","B049-1","B050-1","B050-2","B046-1","B046-2","B047-1",
                            "B006-1","B041-1","B053-1","B053-2","B053-3"})) {
                        const auto 迁移动作 = 服务.动态服务.按来源查询动作(迁移材料.身份);
                        if (!核(迁移动作.状态 == 新动态操作状态::已完成 && 迁移动作.动作,
                            "actual action published from the formal transition")) return false;
                        const auto& 结果组 = 迁移动作.动作->动作结果组;
                        const auto 导致 = std::ranges::find_if(结果组,[](const auto& x) {
                            return x.类型 == 新动作结果关系类型::导致变化;
                        });
                        if (!核(导致 != 结果组.end() && 导致->结果动态节点 != Δ.身份,
                            "actual linked change and distinct real counterexample")) return false;
                        const auto A = 统一关系动作动态{迁移动作.动作->节点};
                        const auto 迁移原件 = 任务.读取任务状态迁移记录(迁移材料.身份);
                        if (!核(迁移原件 && 迁移原件->动作时间.纳秒 > 0, "original formal action timestamp")) return false;
                        const auto& 当时 = 迁移原件->动作时间;
                        const auto 发生 = 统一关系强时间材料{static_cast<std::int64_t>(当时.语义),当时.纳秒};
                        const auto 另时 = 统一关系强时间材料{static_cast<std::int64_t>(当时.语义),当时.纳秒-1};
                        行组.push_back({"B038-5",-1,{{0,A},{1,发生}},{},{{0,A},{1,另时}}});
                        const auto 目标F = 统一关系特征实例{迁移原件->任务引用.状态特征节点};
                        if (!核(目标F.身份 != F.身份, "actual action feature and distinct real feature")) return false;
                        行组.push_back({"B038-4",-1,{{0,A},{1,目标F}},{},{{0,A},{1,F}}});
                        if (!核(迁移原件->任务引用.虚拟存在节点 == 异虚拟->虚拟存在节点,
                            "original formal virtual action target")) return false;
                        行组.push_back({"B038-3",-1,{{0,A},{1,统一关系任务虚拟存在{异虚拟->虚拟存在节点}}},{},
                            {{0,A},{1,统一关系任务虚拟存在{同虚拟->虚拟存在节点}}}});
                        const auto 学习动作 = 服务.动态服务.按来源查询动作(方法记录.身份);
                        if (!核(学习动作.状态 == 新动态操作状态::已完成 && 学习动作.动作
                            && 学习动作.动作->节点 != A.身份, "formal method-governance action and source")) return false;
                        行组.push_back({"B038-2",-1,{{0,A},{1,迁移材料}},{},{{0,A},{1,方法记录}}});
                        const auto 迁移C = 迁移动作.动作->动态概念节点;
                        const auto 启停C = 学习动作.动作->动态概念节点;
                        const auto 迁移动作定义 = 迁移C ? 服务.动态概念服务.获取动态概念(*迁移C) : std::nullopt;
                        const auto 启停动作定义 = 启停C ? 服务.动态概念服务.获取动态概念(*启停C) : std::nullopt;
                        if (!核(迁移动作定义 && 迁移动作定义->动作定义 && 启停动作定义 && 启停动作定义->动作定义
                            && 迁移动作定义->动作定义->能力定义节点 != 启停动作定义->动作定义->能力定义节点,
                            "different genuinely registered task and method governance capabilities")) return false;
                        行组.push_back({"B208-4",-1,{{0,A},{1,统一关系动作能力材料{*迁移C}}},{},
                            {{0,A},{1,统一关系动作能力材料{*启停C}}}});
                        const auto& 任务动作参数 = 状态动作.信息->动作定义->参数规格组;
                        const auto& 方法动作参数 = 启停动作定义->动作定义->参数规格组;
                        if (!核(任务动作参数.size() == 1 && 方法动作参数.size() == 1
                            && 任务动作参数.front().参数角色节点 != 方法动作参数.front().参数角色节点
                            && 任务动作参数.front().对象类别 != 方法动作参数.front().对象类别,
                            "independently registered task and method governance role parameter specifications")) return false;
                        const auto 动作来源 = 统一关系治理动作定义材料{
                            状态动作.信息->动作定义->能力定义节点,状态动作.信息->节点};
                        const auto 任务角色 = 统一关系动作参数角色{任务动作参数.front().参数角色节点};
                        const auto 任务规格 = 统一关系动作参数规格引用{动作来源.动作概念,任务角色.身份};
                        const auto 方法规格 = 统一关系动作参数规格引用{*启停C,方法动作参数.front().参数角色节点};
                        行组.push_back({"B207-7",-1,{{0,动作来源},{1,任务角色},{2,任务规格}},{},
                            {{0,动作来源},{1,任务角色},{2,方法规格}}});
                        // 仅在隔离环境重复真实方法启停，owner 自动交付正式已知动作发生；不运行方法本体。
                        const auto back = 另方法信息->启用状态;
                        for (int i = 0; i < 2; ++i) {
                            if (!核(当前->方法服务.修改启用状态(另方法信息->节点,back) == 新方法操作状态::已修改
                                && 当前->方法服务.修改启用状态(另方法信息->节点,状态更换) == 新方法操作状态::已修改,
                                "formal governance enable change cycle")) return false;
                        }
                        std::optional<稳定编码> knownK;
                        for (const auto id : 服务.因果服务.查询具体因果()) {
                            const auto q = 服务.因果服务.获取因果(id);
                            if (!q || !q->定义.动作 || q->定义.动作->触发方式 != 新因果动作触发方式::被动触发
                                || !q->定义.动作->作用对象方法虚拟存在
                                || q->定义.动作->作用对象方法虚拟存在->方法节点 != 另方法信息->节点
                                || q->已计数发生身份组.size() < 2) continue;
                            // 两个正式支持须各自读回，且与实际因果定义中的动作概念、目标相符。
                            std::size_t supported = 0;
                            for (const auto witness : q->已计数发生身份组) {
                                const auto projection = 当前->内部治理世界.读取自我动作事实(witness);
                                if (projection && *projection == *q->定义.动作) ++supported;
                            }
                            if (supported < 2) continue;
                            if (!knownK || id < *knownK) knownK = id;
                        }
                        if (!核(knownK.has_value(),"concrete cause based on actual passive governance occurrences")) return false;
                        const auto 正式K = 统一关系具体因果{*knownK};
                        行组.push_back({"B048-2",-1,{{0,正式K},{1,统一关系因果触发::被动触发}},{},
                            {{0,正式K},{1,统一关系因果触发::主动调用}}});
                        const auto secondMethod = 当前->方法服务.获取方法(配对方法信息->节点);
                        if (!核(secondMethod && secondMethod->节点 != 另方法信息->节点,"separate governance action target")) return false;
                        const auto off = secondMethod->启用状态 == 新方法启用状态::启用
                            ? 新方法启用状态::停用 : 新方法启用状态::启用;
                        for (int i = 0; i < 2; ++i) {
                            if (!核(当前->方法服务.修改启用状态(secondMethod->节点,off) == 新方法操作状态::已修改
                                && 当前->方法服务.修改启用状态(secondMethod->节点,secondMethod->启用状态) == 新方法操作状态::已修改,
                                "second isolated governance enable cycle")) return false;
                        }
                        std::optional<稳定编码> otherK;
                        for (const auto id : 服务.因果服务.查询具体因果()) {
                            const auto q = 服务.因果服务.获取因果(id);
                            if (!q || !q->定义.动作 || !q->定义.动作->作用对象方法虚拟存在
                                || q->定义.动作->作用对象方法虚拟存在->方法节点 != secondMethod->节点) continue;
                            std::size_t n = 0;
                            for (const auto witness : q->已计数发生身份组) {
                                const auto a = 当前->内部治理世界.读取自我动作事实(witness);
                                if (a && *a == *q->定义.动作) ++n;
                            }
                            if (n >= 2 && (!otherK || id < *otherK)) otherK = id;
                        }
                        const auto 动作引用 = [&](稳定编码 id)
                            -> std::optional<std::pair<统一关系因果动作定义引用,新因果动作定义>> {
                            std::optional<稳定编码> child;
                            std::optional<新因果动作定义> action;
                            std::vector<基础联合节点快照> proof;
                            if (服务.因果服务.读取具体因果动作保护(id,action,proof,&child)
                                != 特征概念规则状态::已完成 || !action || !child || proof.empty()) return {};
                            return std::pair{统一关系因果动作定义引用{*child,id},*action};
                        };
                        const auto firstAction = 动作引用(*knownK);
                        const auto otherAction = otherK ? 动作引用(*otherK) : std::nullopt;
                        if (!核(firstAction && otherAction && firstAction->second != otherAction->second,
                            "two frozen action definitions with distinct actual targets")) return false;
                        行组.push_back({"B048-1",-1,{{0,正式K},{1,firstAction->first}}, {},
                            {{0,正式K},{1,otherAction->first}}});
                        const auto dc = 迁移动作.动作->动态概念节点;
                        const auto otherDc = 学习动作.动作->动态概念节点;
                        if (!核(dc && otherDc && dc != otherDc,"distinct actual governance action concepts")) return false;
                        const auto actionDef = 服务.动态概念服务.读取动作概念定义保护(*dc);
                        if (!核(actionDef.信息 && actionDef.信息->动作定义
                            && actionDef.信息->动作定义->能力定义节点 == 迁移原件->动作定义节点,
                            "frozen action definition anchors its formal DC")) return false;
                        行组.push_back({"B038-1",-1,{{0,A},{1,统一关系动态概念{*dc}}},{},
                            {{0,A},{1,统一关系动态概念{*otherDc}}}});
                        行组.push_back({"B039-1",-1,{{0,A},{1,统一关系动态节点{导致->结果动态节点}}},{},{{0,A},{1,Δ}}});
                        // 隔离夹具建立同一目标的后一条治理动作。仅按正式关系入口登记其观察到的旧动态。
                        if (!核(任务.迁移任务状态(异项任务.身份,新任务状态::待查找方法,
                            {新任务状态迁移原因种类::准备查找方法,{*装配.自我->服务根需求}})
                            == 新任务操作状态::已修改,"later formal transition for observation relation sample")) return false;
                        const auto 两轮 = 任务.读取任务状态迁移身份组(异项任务.身份);
                        if (!核(两轮.has_value(),"read formal later source")) return false;
                        std::vector<稳定编码> laterRecords;
                        for (const auto n : *两轮)
                            if (std::ranges::find(*迁移后,n) == 迁移后->end()) laterRecords.push_back(n);
                        if (!核(laterRecords.size() == 1,"unique later source")) return false;
                        const auto later = 服务.动态服务.按来源查询动作(laterRecords.front());
                        if (!核(later.状态 == 新动态操作状态::已完成 && later.动作 &&
                            later.动作->节点 != A.身份,"real later action")) return false;
                        const auto& otherResults = later.动作->动作结果组;
                        const auto newCause = std::ranges::find_if(otherResults,[](const auto& e) {
                            return e.类型 == 新动作结果关系类型::导致变化;
                        });
                        if (!核(newCause != otherResults.end() && newCause->结果动态节点 != 导致->结果动态节点,
                            "separate caused result cannot substitute for observation")) return false;
                        if (!核(服务.动态服务.关联动作结果(later.动作->节点,导致->结果动态节点,
                            新动作结果关系类型::观察取得) == 新动态操作状态::已完成,
                            "owner accepts the observation link of an earlier real change")) return false;
                        const auto laterA = 统一关系动作动态{later.动作->节点};
                        行组.push_back({"B040-1",-1,{{0,laterA},{1,统一关系动态节点{导致->结果动态节点}}},
                            {},{{0,laterA},{1,统一关系动态节点{newCause->结果动态节点}}}});
                        // 结果由两个真实、分别登记的状态发生共同支持。以相同语义而不同身份的状态投影复验。
                        const auto 回到 = 服务.场景服务.更新场景内存在特征值(场景,X,前->来源实例特征节点,
                            std::int64_t{23},{新状态时间语义::实例绝对UTC,9});
                        const auto 重现 = 服务.场景服务.更新场景内存在特征值(场景,X,前->来源实例特征节点,
                            std::int64_t{24},{新状态时间语义::实例绝对UTC,10});
                        if (!核(回到.状态节点 && 重现.状态节点 && *回到.状态节点 != 前->节点
                            && *重现.状态节点 != *后.状态节点,"two separately published occurrences")) return false;
                        // 首轮更新会收窄或归并实例概念；正式模式包含冻结FC，只使用已稳定状态的两个发生。
                        const auto 同条件 = 服务.场景服务.更新场景内存在特征值(场景,X,前->来源实例特征节点,
                            std::int64_t{23},{新状态时间语义::实例绝对UTC,11});
                        const auto 同结果 = 服务.场景服务.更新场景内存在特征值(场景,X,前->来源实例特征节点,
                            std::int64_t{24},{新状态时间语义::实例绝对UTC,12});
                        if (!核(同条件.状态节点 && 同结果.状态节点 && *同结果.状态节点 != *重现.状态节点,
                            "second real occurrence after the feature concept stabilizes")) return false;
                        const auto firstK = 服务.因果服务.处理结果状态({*重现.状态节点,场景,{*回到.状态节点},{Δ.身份},*重现.状态节点});
                        const auto secondK = 服务.因果服务.处理结果状态({*同结果.状态节点,场景,{*同条件.状态节点},{Δ.身份},*同结果.状态节点});
                        if (!核(firstK.状态 == 新因果操作状态::已记录首例 && secondK.状态 == 新因果操作状态::已建立
                            && secondK.因果节点,"ordinary concrete causal definition formed from two occurrences")) {
                            std::printf("REL-PATTERN-CAUSAL first=%d second=%d\n",
                                static_cast<int>(firstK.状态),static_cast<int>(secondK.状态));
                            return false;
                        }
                        const auto K = 统一关系具体因果{*secondK.因果节点};
                        const auto 范围因果 = 服务.因果服务.查询当前场景树因果();
                        const auto 在范围内 = [&](稳定编码 id) {
                            return std::ranges::find(范围因果.具体因果节点组,id) != 范围因果.具体因果节点组.end();
                        };
                        if (!核(范围因果.世界根节点 == 场景
                            && 在范围内(K.身份) && !在范围内(正式K.身份),
                            "ordinary causal membership vs real governance-world cause")) return false;
                        const auto 世界角色 = 统一关系普通场景{场景};
                        行组.push_back({"B049-1",-1,{{0,世界角色},{1,K}}, {},
                            {{0,世界角色},{1,正式K}}});
                        const auto 计数普通 = 服务.因果服务.获取因果(K.身份);
                        const auto 计数治理 = 服务.因果服务.获取因果(正式K.身份);
                        if (!核(计数普通 && !计数普通->已计数发生身份组.empty()
                            && 计数治理 && !计数治理->已计数发生身份组.empty(),
                            "independent counted occurrence in each real cause")) return false;
                        const auto 同因来源 = 新因果形成来源::结果状态筛选;
                        if (!核(计数普通->发生场景节点 == 场景
                            && 计数治理->发生场景节点 != 计数普通->发生场景节点
                            && std::ranges::find(计数普通->形成来源组,同因来源) != 计数普通->形成来源组.end()
                            && !计数治理->形成来源组.empty(),
                            "independent concrete cause formation sources and original scopes")) return false;
                        const auto 原形成来源 = 统一关系因果形成来源材料{
                            K.身份,static_cast<std::int64_t>(同因来源),计数普通->发生场景节点};
                        const auto 他形成来源 = 统一关系因果形成来源材料{
                            正式K.身份,static_cast<std::int64_t>(计数治理->形成来源组.front()),计数治理->发生场景节点};
                        行组.push_back({"B050-1",-1,{{0,K},{1,原形成来源}}, {}, {{0,K},{1,他形成来源}}});
                        const auto 正例发生 = 计数普通->已计数发生身份组.front();
                        const auto 异例发生 = 计数治理->已计数发生身份组.front();
                        if (!核(std::ranges::find(计数普通->已计数发生身份组,异例发生)
                            == 计数普通->已计数发生身份组.end(),"other independently counted occurrence")) return false;
                        行组.push_back({"B050-2",-1,{{0,K},{1,统一关系已知因果发生身份{正例发生,K.身份}}}, {},
                            {{0,K},{1,统一关系已知因果发生身份{异例发生,正式K.身份}}}});
                        const auto unknownActionRow = std::ranges::find_if(行组,[](const auto& row) {
                            return std::string_view(row.编号) == "B048-1";
                        });
                        if (!核(unknownActionRow != 行组.end(),"positive action row before unknown case")) return false;
                        unknownActionRow->未知输入 = {{0,K},{1,firstAction->first}};
                        const auto Cnd = 统一关系状态模式样本{*回到.状态节点};
                        const auto Res = 统一关系状态模式样本{*重现.状态节点};
                        行组.push_back({"B046-1",-1,{{0,K},{1,Cnd}},{},{{0,K},{1,Res}}});
                        行组.push_back({"B047-1",-1,{{0,K},{1,Res}},{},{{0,K},{1,Cnd}}});
                        行组.push_back({"B046-2",-1,{{0,K},{1,统一关系动态模式样本{Δ.身份}}},{},
                            {{0,K},{1,统一关系动态模式样本{宿主Δ.身份}}}});
                        const auto 再后 = 服务.场景服务.更新场景内存在特征值(场景,X,前->来源实例特征节点,
                            std::int64_t{25},{新状态时间语义::实例绝对UTC,13});
                        if (再后.状态节点 && 动.动态概念节点) {
                            const auto 后动态 = 服务.动态服务.建立原子动态(X,*同结果.状态节点,*再后.状态节点);
                            if (后动态.动态概念节点 && 后动态.动态概念节点 != 动.动态概念节点) {
                                const auto 上位 = 服务.动态概念服务.查询上位动态概念(*动.动态概念节点);
                                if (!核(上位.size() == 1 && 上位.front() != *后动态.动态概念节点,
                                    "formal registered upper concept and distinct actual dynamic concept")) return false;
                                const auto 下 = 统一关系动态概念{*动.动态概念节点};
                                行组.push_back({"B006-1",-1,{{0,下},{1,统一关系动态概念{上位.front()}}}, {},
                                    {{0,下},{1,统一关系动态概念{*后动态.动态概念节点}}}});
                            }
                            if (后动态.动态概念节点 && 后动态.动态概念节点 != 动.动态概念节点)
                                行组.push_back({"B041-1",-1,{{0,Δ},{1,统一关系动态概念{*动.动态概念节点}}},
                                    {},{{0,Δ},{1,统一关系动态概念{*后动态.动态概念节点}}}});
                        }
                        if (需要夹具领域({"B053-1","B053-2","B053-3"})) {
                        std::optional<稳定编码> 新源K;
                        for (std::int64_t n = 0; n < 2; ++n) {
                            const auto c = 服务.场景服务.更新场景内存在特征值(场景,X,前->来源实例特征节点,
                                std::int64_t{23},{新状态时间语义::实例绝对UTC,14 + 2*n});
                            const auto r = 服务.场景服务.更新场景内存在特征值(场景,X,前->来源实例特征节点,
                                std::int64_t{25},{新状态时间语义::实例绝对UTC,15 + 2*n});
                            if (!核(c.状态节点 && r.状态节点,"two genuine temperature values for a distinct cause")) return false;
                            const auto result = 服务.因果服务.处理结果状态({
                                *r.状态节点,场景,{*c.状态节点},{Δ.身份},*r.状态节点});
                            if (!核(result.状态 == (n ? 新因果操作状态::已建立 : 新因果操作状态::已记录首例)
                                && (!n || result.因果节点.has_value()), "independent causal formation of a second branch")) return false;
                            if (n) 新源K = result.因果节点;
                        }
                        if (!核(新源K && *新源K != K.身份,"distinct actual source causal identities")) return false;
                        const auto 抽象 = 服务.因果服务.抽象共同因果({K.身份,*新源K});
                        if (!核((抽象.状态 == 新因果共同抽象状态::已建立 || 抽象.状态 == 新因果共同抽象状态::已复用)
                            && 抽象.信息 && 抽象.信息->定义.分支组.size() == 2 && !抽象.信息->定义.角色组.empty(),
                            "actual abstract cause through the existing two-source owner")) {
                            std::printf("REL-PATTERN-CAUSAL common=%d\n",static_cast<int>(抽象.状态));
                            return false;
                        }
                        const auto 抽象独读 = 服务.因果服务.获取概念因果(抽象.信息->节点);
                        if (!核(抽象独读.状态 == 新因果共同抽象状态::已读取 && 抽象独读.信息
                            && 抽象独读.信息->定义 == 抽象.信息->定义, "independent read of actual abstract cause")) return false;
                        const auto& ADef = 抽象独读.信息->定义;
                        const auto 独场 = 服务.场景服务.获取场景(场景);
                        if (!核(独场 && 独场->专属存在概念节点 == ADef.场景概念节点
                            && ADef.场景概念节点 != 非EC.身份 && ADef.角色组.front().存在概念节点 != 非EC.身份,
                            "abstract scene classification and role classification with an unrelated legitimate concept")) return false;
                        const auto AK = 统一关系概念因果定义{抽象独读.信息->节点};
                        const auto 角色位置 = 统一关系概念因果角色位置{ADef.角色组.front().角色};
                        const auto 角色概念 = 统一关系存在概念{ADef.角色组.front().存在概念节点};
                        const auto 场C = 统一关系存在概念{ADef.场景概念节点};
                        const auto 第一源 = 统一关系具体因果{ADef.分支组[0].来源具体因果节点};
                        const auto 异分支源 = 统一关系具体因果{ADef.分支组[1].来源具体因果节点};
                        if (!核(第一源.身份 != 异分支源.身份,"two bound source branches in the fixed definition")) return false;
                        行组.push_back({"B053-1",-1,{{0,AK},{1,场C}}, {},{{0,AK},{1,非EC}}});
                        行组.push_back({"B053-2",-1,{{0,AK},{1,角色位置},{2,角色概念}}, {},
                            {{0,AK},{1,角色位置},{2,非EC}}});
                        行组.push_back({"B053-3",-1,{{0,AK},{1,统一关系概念因果分支位置{0}},{2,第一源}}, {},
                            {{0,AK},{1,统一关系概念因果分支位置{0}},{2,异分支源}}});
                        }
                        }
                    }
                }
            }
        }
        }
        std::set<稳定编码> 已接;
        std::size_t 通过 = 0;
        // 隔离夹具内沿正式自我迁移区分原场景和当前场景，不更改实际工作环境。
        const auto 初场 = 当前->世界树.读取自我原场景();
        const auto 前当前 = 当前->世界树.读取自我所在场景();
        if (!核(初场 && 前当前 && *初场 != 场甲.身份 && *前当前 != 场甲.身份,
            "separate original and target scene")) return false;
        if (!核(当前->世界树.迁移自我(场甲.身份) == 新场景操作状态::已完成
            && 当前->世界树.读取自我所在场景() == std::optional{场甲.身份}
            && 当前->世界树.读取自我原场景() == 初场,"formal isolated self relocation preserves origin")) return false;
        const auto 自我身份 = *装配.自我->自我存在;
        const auto 原场 = 统一关系普通场景{*初场};
        行组.push_back({"B017-1",-1,{{0,自我身份},{1,场甲}},{},{{0,自我身份},{1,原场}}});
        行组.push_back({"B017-2",-1,{{0,自我身份},{1,原场}},{},{{0,自我身份},{1,场甲}}});
        const auto 总数 = 定向基础句型身份组 ? 定向基础句型身份组->size() : 行组.size()*2u;
        std::set<稳定编码> 定向已执行;
        bool 定向失败 = false;
        bool 拒绝额外槽 = false, 拒绝跨关系身份 = false;
        稳定编码 首关系{}, 首句{};
        for (const auto& 行 : 行组) {
            const auto R = 读夹具关系(行.编号);
            const auto 登记句型 = 所有者.读取先天句型组(R);
            const auto 待求 = 行.待求位 < 0 ? std::vector<std::int64_t>{}
                : std::vector<std::int64_t>{行.待求位};
            std::vector<std::int64_t> 槽位;
            for (const auto& b : 行.输入) 槽位.push_back(b.逻辑位置);
            for (const auto 用途 : {U::疑问,U::祈使}) {
                const auto 名 = 用途 == U::疑问 ? "question" : "imperative";
                const auto 句 = std::ranges::find_if(登记句型.句型组,[&](const auto& p){
                    return p.用途 == 用途 && p.待求角色位 == 待求;
                });
                const auto 报 = [&](const char* 阶段, RS 实际, RS 应为, 稳定编码 Pid = {}) {
                    std::printf("REL-PATTERN-CALL %s %s %s id=%llu sought=%lld actual=%u expected=%u\n",
                        行.编号,名,阶段,static_cast<unsigned long long>(Pid.值),
                        static_cast<long long>(行.待求位),static_cast<unsigned>(实际),static_cast<unsigned>(应为));
                    std::fflush(stdout);
                };
                if (登记句型.状态 != RS::已读取 || 句 == 登记句型.句型组.end()) {
                    if (!定向基础句型身份组) 报("MISSING_PATTERN",登记句型.状态,RS::已读取);
                    continue;
                }
                if (定向基础句型身份组 && !定向基础句型身份组->contains(句->身份)) continue;
                if (句->输入角色位 != 槽位 || !已接.insert(句->身份).second) {
                    定向失败 = true;
                    报("INPUT_SLOTS_OR_DUPLICATE",RS::输入不合法,RS::已读取,句->身份); continue;
                }
                if (定向基础句型身份组) 定向已执行.insert(句->身份);
                const auto 应得状态 = 待求.empty() ? RS::成立 : RS::已完整枚举;
                const auto 反馈 = 关系.按已登记句型读取(R,句->身份,行.输入);
                if (反馈.状态 != 应得状态) { 报("RESULT_STATUS",反馈.状态,应得状态,句->身份); continue; }
                auto 应得值 = 行.候选;
                std::sort(应得值.begin(),应得值.end());
                auto 实得值 = 反馈.候选;
                std::sort(实得值.begin(),实得值.end());
                const auto 证据含句型 = std::ranges::any_of(反馈.正式读据,[&](const auto& s) {
                    return s.结构.节点.编码 == 句->身份;
                });
                const auto 见证相合 = [&] {
                    if (反馈.见证.empty()) return false;
                    for (const auto& 见证 : 反馈.见证)
                        for (const auto& 入 : 行.输入)
                            if (std::ranges::find(见证,入) == 见证.end()) return false;
                    for (const auto& 值 : 应得值)
                        if (!std::ranges::any_of(反馈.见证,[&](const auto& w){
                            return std::ranges::find(w,B{行.待求位,值}) != w.end();
                        })) return false;
                    return true;
                };
                if (实得值 != 应得值 || !反馈.已核使用 || 反馈.已核使用->定义 != R
                    || 反馈.已核使用->外参 != 行.输入 || !证据含句型 || !同视图(反馈) || !见证相合()) {
                    报("CANDIDATE_WITNESS_OR_PROOF",反馈.状态,应得状态,句->身份); continue;
                }
                if (!行.反例输入.empty()) {
                    const auto 反 = 关系.按已登记句型读取(R,句->身份,行.反例输入);
                    if (反.状态 != 行.反例预期 || !同视图(反)) {
                        报("SECONDARY_RESULT",反.状态,行.反例预期,句->身份); continue;
                    }
                }
                if (!行.未知输入.empty()) {
                    const auto 未知 = 关系.按已登记句型读取(R,句->身份,行.未知输入);
                    if (未知.状态 != RS::目标未知 || !未知.候选.empty()
                        || !未知.见证.empty() || !同视图(未知)) {
                        报("UNKNOWN_RESULT",未知.状态,RS::目标未知,句->身份); continue;
                    }
                    std::printf("REL-PATTERN-UNKNOWN %s id=%llu target-unknown\n",行.编号,
                        static_cast<unsigned long long>(句->身份.值));
                }
                if (!有效(首句)) { 首关系 = R; 首句 = 句->身份; }
                if (首关系 != R)
                    拒绝跨关系身份 = 拒绝跨关系身份
                        || 关系.按已登记句型读取(R,首句,行.输入).状态 == RS::输入不合法;
                if (!待求.empty() && !应得值.empty()) {
                    auto 多给 = 行.输入;
                    多给.push_back({行.待求位,应得值.front()});
                    拒绝额外槽 = 拒绝额外槽
                        || (关系.按已登记句型读取(R,句->身份,std::move(多给)).状态 == RS::输入不合法
                            && 关系.按已登记句型读取(R,句->身份,{}).状态 == RS::未绑定);
                }
                for (const auto& 见证 : 反馈.见证) {
                    for (const auto& 槽 : 见证) {
                        const auto pid = static_cast<unsigned long long>(句->身份.值);
                        const auto pos = static_cast<long long>(槽.逻辑位置);
                        std::visit([&](const auto& v) {
                            if constexpr (std::is_same_v<std::remove_cvref_t<decltype(v)>,统一关系正式参数内容路径>) {
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu path-size=%zu\n",
                                    pid,pos,槽.值.index(),v.有序项.size());
                                for (const auto 节点 : v.有序项)
                                    std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu path-node=%llu\n",
                                        pid,pos,槽.值.index(),static_cast<unsigned long long>(节点.值));
                            }
                            else if constexpr (std::is_same_v<std::remove_cvref_t<decltype(v)>,统一关系I64多分量域>)
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu definition=%llu\n",
                                    pid,pos,槽.值.index(),static_cast<unsigned long long>(v.定义.值));
                            else if constexpr (std::is_same_v<std::remove_cvref_t<decltype(v)>,统一关系结构分量序位>)
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu component-order=%llu\n",
                                    pid,pos,槽.值.index(),static_cast<unsigned long long>(v.顺序));
                            else if constexpr (std::is_same_v<std::remove_cvref_t<decltype(v)>,统一关系I64分量范围>) {
                                for (const auto& [lo,hi] : v.闭区间)
                                    std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu lo=%lld hi=%lld unit=%llu\n",
                                        pid,pos,槽.值.index(),static_cast<long long>(lo),static_cast<long long>(hi),
                                        static_cast<unsigned long long>(v.单位 ? v.单位->值 : 0));
                            }
                            else if constexpr (std::is_same_v<std::remove_cvref_t<decltype(v)>,统一关系方法结果证据方案>)
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu confirmation=%llu result=%llu wait-ns=%lld\n",
                                    pid,pos,槽.值.index(),static_cast<unsigned long long>(v.结果确认宿主.值),
                                    static_cast<unsigned long long>(v.所属结果项.值),static_cast<long long>(v.最大等待纳秒));
                            else if constexpr (requires { v.单位; v.数值; })
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu i64=%lld unit=%llu\n",
                                    pid,pos,槽.值.index(),static_cast<long long>(v.数值),
                                    static_cast<unsigned long long>(v.单位.值));
                            else if constexpr (requires { v.公开宿主会话; v.对话框标识; v.序号; v.方向; })
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu session=%s window=%s direction=%lld ordinal=%llu\n",
                                    pid,pos,槽.值.index(),v.公开宿主会话.c_str(),v.对话框标识.c_str(),
                                    static_cast<long long>(v.方向),static_cast<unsigned long long>(v.序号));
                            else if constexpr (std::is_same_v<std::remove_cvref_t<decltype(v)>,统一关系来源保护接收变化>)
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu node=%llu source-message=%llu\n",
                                    pid,pos,槽.值.index(),static_cast<unsigned long long>(v.身份.值),
                                    static_cast<unsigned long long>(v.原消息.值));
                            else if constexpr (std::is_same_v<std::remove_cvref_t<decltype(v)>,统一关系正式要求分项>)
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu understanding=%llu requirement=%llu field=%u\n",
                                    pid,pos,槽.值.index(),static_cast<unsigned long long>(v.理解.值),
                                    static_cast<unsigned long long>(v.原要求.值),static_cast<unsigned>(v.分项));
                            else if constexpr (requires { v.身份; })
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu node=%llu\n",
                                    pid,pos,槽.值.index(),static_cast<unsigned long long>(v.身份.值));
                            else if constexpr (std::is_same_v<std::remove_cvref_t<decltype(v)>,统一关系二次特征输入位置>)
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu order=%lld direction=%lld\n",
                                    pid,pos,槽.值.index(),static_cast<long long>(v.顺位),static_cast<long long>(v.角色));
                            else if constexpr (std::is_same_v<std::remove_cvref_t<decltype(v)>,统一关系二次特征输入范围>)
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu source-kind=%lld type-node=%llu\n",
                                    pid,pos,槽.值.index(),static_cast<long long>(v.来源),
                                    static_cast<unsigned long long>(v.类型 ? v.类型->值 : 0));
                            else if constexpr (std::is_same_v<std::remove_cvref_t<decltype(v)>,统一关系二次特征I64结果域>) {
                                for (const auto& [lo,hi] : v.闭区间)
                                    std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu lo=%lld hi=%lld unit=%llu\n",
                                        pid,pos,槽.值.index(),static_cast<long long>(lo),static_cast<long long>(hi),
                                        static_cast<unsigned long long>(v.单位 ? v.单位->值 : 0));
                                for (const auto kind : v.域解释)
                                    std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu domain-kind=%lld\n",
                                        pid,pos,槽.值.index(),static_cast<long long>(kind));
                            }
                            else if constexpr (requires { v.闭区间; v.单位; }) {
                                for (const auto& [lo,hi] : v.闭区间)
                                    std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu lo=%lld hi=%lld unit=%llu\n",
                                        pid,pos,槽.值.index(),static_cast<long long>(lo),static_cast<long long>(hi),
                                        static_cast<unsigned long long>(v.单位.值));
                            }
                            else if constexpr (requires { v.语义; v.纳秒; })
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu time-kind=%lld ns=%lld\n",
                                    pid,pos,槽.值.index(),static_cast<long long>(v.语义),static_cast<long long>(v.纳秒));
                            else if constexpr (requires { v.公开宿主会话; v.对话框标识; })
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu host=%s dialog=%s\n",
                                    pid,pos,槽.值.index(),v.公开宿主会话.c_str(),v.对话框标识.c_str());
                            else if constexpr (std::is_same_v<std::remove_cvref_t<decltype(v)>,统一关系需求首次接收来源>)
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu source-message=%llu adopted-meaning=%llu\n",
                                    pid,pos,槽.值.index(),static_cast<unsigned long long>(v.材料.键.接收消息节点.值),
                                    static_cast<unsigned long long>(v.材料.采用含义节点.值));
                            else if constexpr (std::is_same_v<std::remove_cvref_t<decltype(v)>,统一关系变化材料>)
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu dynamic=%llu before=%llu after=%llu aspect=%u\n",
                                    pid,pos,槽.值.index(),static_cast<unsigned long long>(v.动态.值),
                                    static_cast<unsigned long long>(v.前.值),static_cast<unsigned long long>(v.后.值),
                                    static_cast<unsigned>(v.种类));
                            else if constexpr (std::is_same_v<std::remove_cvref_t<decltype(v)>,统一关系二次准确I64>)
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu dtype=%llu val=%lld no-unit\n",
                                    pid,pos,槽.值.index(),static_cast<unsigned long long>(v.类型.值),static_cast<long long>(v.数值));
                            else if constexpr (requires { v.文本; })
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu text=%s\n",
                                    pid,pos,槽.值.index(),v.文本.c_str());
                            else if constexpr (requires { v.枚举值; })
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu task-state=%lld\n",
                                    pid,pos,槽.值.index(),static_cast<long long>(v.枚举值));
                            else if constexpr (requires { v.序位; v.信息类型; v.范围; v.所属存在位置; })
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu position=%llu info-type=%lld range=%llu parent-position=%llu required-count=%zu\n",
                                    pid,pos,槽.值.index(),static_cast<unsigned long long>(v.序位),
                                    static_cast<long long>(v.信息类型),static_cast<unsigned long long>(v.范围.值),
                                    static_cast<unsigned long long>(v.所属存在位置),v.必需特征组.size());
                            else if constexpr (requires { v.数量; })
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu quantity=%lld\n",
                                    pid,pos,槽.值.index(),static_cast<long long>(v.数量));
                            else if constexpr (requires { v.序位; })
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu step-order=%lld\n",
                                    pid,pos,槽.值.index(),static_cast<long long>(v.序位));
                            else if constexpr (requires { v.编号; })
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu rule=%lld\n",
                                    pid,pos,槽.值.index(),static_cast<long long>(v.编号));
                            else if constexpr (std::is_enum_v<std::remove_cvref_t<decltype(v)>>)
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu enum=%lld\n",
                                    pid,pos,槽.值.index(),static_cast<long long>(v));
                            else if constexpr (requires { static_cast<unsigned long long>(v.值); })
                                std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu node=%llu\n",
                                    pid,pos,槽.值.index(),static_cast<unsigned long long>(v.值));
                            else std::printf("REL-PATTERN-MATERIAL id=%llu role=%lld variant=%zu typed-material\n",
                                    pid,pos,槽.值.index());
                        },槽.值);
                    }
                }
                ++通过;
                报("PASS",反馈.状态,应得状态,句->身份);
            }
        }
        if (定向基础句型身份组) {
            std::size_t 缺失=0;
            for (const auto id:*定向基础句型身份组) if (!已接.contains(id)) {
                ++缺失;
                std::printf("REL-PATTERN-TARGET MISSING id=%llu\n",static_cast<unsigned long long>(id.值));
            }
            std::printf("REL-PATTERN-TARGET SUMMARY requested=%zu seen=%zu executed=%zu passed=%zu missing=%zu\n",
                总数,已接.size(),定向已执行.size(),通过,缺失);
            // 原全量夹具负责跨关系守卫；定向结果只证明请求列出的身份逐条通过。
            return !定向失败 && 缺失==0 && 已接.size()==总数 && 定向已执行.size()==总数 && 通过==总数;
        }
        std::printf("REL-PATTERN-CALL SUMMARY total=%zu wired=%zu passed=%zu blocked=%zu guards=%u\n",
            总数,已接.size(),通过,总数>=通过 ? 总数-通过 : 0u,
            static_cast<unsigned>(拒绝额外槽 && 拒绝跨关系身份));
        return 总数>0 && !定向失败 && 已接.size() == 总数 && 通过 == 总数 && 拒绝额外槽 && 拒绝跨关系身份;
    }

    目标.目标变化方向 = 新需求变化方向::减少;
    const auto C2 = 建确认("isolated-relation-direct",目标);
    if (!核(C2.has_value(), "separate fixed confirmation")) return false;
    const auto A2 = 需求.建立或取得服务要求需求已核验(*C2);
    if (!核(A2.建立结果 && A2.建立结果->需求节点, "second formal adoption")) return false;
    const auto T2 = 任务.建立或取得任务(*A2.建立结果->需求节点);
    if (!核(T2.任务节点.has_value(), "direct establishing task")) return false;
    const auto 直接 = 查询(*C2,*T2.任务节点);
    if (!核(直接.状态 == RS::成立 && 同视图(直接), "direct establishment also matches")) return false;
    const auto 类型错误 = 关系.判断关系({合取->身份,{{0,人},{1,统一关系任务{*T.任务节点}}}});
    const auto 身份不存在 = 查询(稳定编码{(std::numeric_limits<std::uint64_t>::max)()},*T.任务节点);
    return 核(类型错误.状态 == RS::类型不适用 && 身份不存在.状态 == RS::身份不存在,
        "same-view evidence and distinct input failures");
}

bool 验证先天句型实际调用() {
    struct 具名验收作用域 final {
        具名验收作用域() { 验证登记句型调用 = true; }
        ~具名验收作用域() { 验证登记句型调用 = false; }
    } 作用域;
    return 验证已登记采用需求服务联接();
}

bool 验证先天句型定向基础调用(std::string_view 文本) {
    // 新项目先以已确认的关系、用途及精确槽位定位身份；任何校验不符整批失败。
    constexpr std::string_view 需求来源新批=",@B060-1", 变化比较新批=",@B045-2";
    const std::uint8_t 类型化批=文本.ends_with(需求来源新批) ? 1 : 文本.ends_with(变化比较新批) ? 2 : 0;
    if (类型化批) 文本.remove_suffix((类型化批==1 ? 需求来源新批 : 变化比较新批).size());
    constexpr std::string_view 方法新批=",@B207-2";
    const bool 方法证据批=文本.ends_with(方法新批);
    if (方法证据批) 文本.remove_suffix(方法新批.size());
    constexpr std::string_view 普通X双组=",@B062-4+B065-3", 普通X单组=",@B062-4";
    const std::uint8_t 普通X批=文本.ends_with(普通X双组) ? 2 : 文本.ends_with(普通X单组) ? 1 : 0;
    if ((方法证据批 && 普通X批) || (类型化批 && (方法证据批 || 普通X批))) return false;
    if (普通X批) 文本.remove_suffix((普通X批==2 ? 普通X双组 : 普通X单组).size());
    std::set<稳定编码> 身份组;
    for (;;) {
        const auto 分隔=文本.find(',');
        const auto 段=文本.substr(0,分隔);
        if (段.empty() || 段.size()>20 || 段.front()=='0') return false;
        std::uint64_t v{};
        const auto [尾,错误]=std::from_chars(段.data(),段.data()+段.size(),v,10);
        if (错误!=std::errc{} || 尾!=段.data()+段.size() || !v
            || !身份组.insert(稳定编码{v}).second || 身份组.size()>20) return false;
        if (分隔==std::string_view::npos) break;
        文本.remove_prefix(分隔+1);
    }
    struct 身份作用域 final {
        const std::set<稳定编码>* 原;
        explicit 身份作用域(const std::set<稳定编码>& 组)
            : 原(std::exchange(定向基础句型身份组,&组)) {}
        ~身份作用域() { 定向基础句型身份组=原; }
    } 选择{身份组};
    struct 类型化批恢复 final {
        std::uint8_t 原;
        explicit 类型化批恢复(std::uint8_t v) : 原(std::exchange(定向类型化新批,v)) {}
        ~类型化批恢复() { 定向类型化新批=原; }
    } 类型化范围{类型化批};
    struct 方法批恢复 final {
        bool 原;
        explicit 方法批恢复(bool 选) : 原(std::exchange(定向验证方法结果证据新批,选)) {}
        ~方法批恢复() { 定向验证方法结果证据新批=原; }
    } 批次{方法证据批};
    struct 普通X批恢复 final {
        std::uint8_t 原;
        explicit 普通X批恢复(std::uint8_t v) : 原(std::exchange(定向普通X新批,v)) {}
        ~普通X批恢复() { 定向普通X新批=原; }
    } 普通批{普通X批};
    return 验证先天句型实际调用();
}

// 只验已登记模板和按正文独读的两项所求。不建立需求、执行或消息。
static bool 验证双栏原问语言() {
    using namespace 句型隔离验收内部;
    using namespace 语言场景转换内部;
    using C=新语言知识角色类别;
    using R=新语言知识参数角色;
    using I=新指称类别;
    using M=表达模式匹配状态;
    const auto 核=[](bool ok,const char* phase) {
        std::printf("DUAL-ASK %s %s\n",ok?"PASS":"FAIL",phase);
        std::fflush(stdout);
        return ok;
    };
    const auto 装配=构造普通应用上下文();
    struct 回收作用域 { ~回收作用域(){回收普通应用上下文();} } 回收;
    const auto 当前=取得已装配句型夹具借用();
    if (!核(装配.成功() && 当前 && 当前->中文语言节点 && 装配.自我 && 装配.自我->自我存在
        && 装配.第一权限人存在节点,"formal owners")) return false;
    auto& s=当前->世界事实;
    const auto 语种=*当前->中文语言节点;
    const auto A=*装配.自我->自我存在,B=*装配.第一权限人存在节点;
    const auto 根=s.存在概念服务.读取先天需求任务方法概念();
    if (!核(根.信息.has_value() && A!=B,"demand root and distinct participants")) return false;
    const auto 结构=s.存在概念服务.读取正式结构有效内容保护(根.信息->需求);
    if (!核(结构.信息.has_value(),"demand schema")) return false;
    const auto 范围=[&](std::uint32_t 槽)->稳定编码 {
        const auto ft=s.特征概念服务.读取先天特征类型槽(槽);
        if (!ft.类型根) return {};
        稳定编码 r{};
        for (const auto& 项:结构.信息->内容项组) if (项.特征类型==*ft.类型根) {
            if (有效(r)) return {};
            r=项.内容概念;
        }
        return r;
    };
    const auto X=范围(先天特征类型槽::需求目标存在),Y=范围(先天特征类型槽::需求目标FT);
    if (!核(有效(X) && 有效(Y) && X!=Y,"distinct target domains")) return false;
    const auto 读模式=[&]()->std::optional<新语言表达模式信息> {
        const auto 全部=s.语言服务.枚举全部表达模式(语种,s.词服务,true);
        if (全部.状态!=新语言知识状态::已完成) return {};
        std::optional<新语言表达模式信息> 结果;
        for (const auto& m:全部.信息组) if (m.定义.模式标识=="需求询问.对象与特征") {
            const auto 结构=s.语言服务.获取结构概念(m.结构概念节点);
            if (!结构.信息) return {};
            if (结构.信息->定义.种子标识!="SC-需求-目标双栏填问") continue;
            if (结果) return {};
            结果=m;
        }
        return 结果;
    };
    const auto 模式=读模式();
    if (!核(模式 && 模式->可执行语法.size()==3,"registered dual-slot pattern and grammar")) return false;
    const auto 原=s.语言服务.获取结构概念(模式->结构概念节点);
    if (!核(原.信息 && 原.信息->定义.句型展开,"registered semantic template")) return false;
    const auto& d=原.信息->定义;
    const auto& 模板=*d.句型展开;
    const auto 根项=模板.根.value().内容引用;
    正式模板角色取材组 材料;
    for (const auto& r:d.含义角色组) {
        if (r.参数角色==R::目标存在)
            材料.emplace(r.局部编号,正式强类型角色取材{C::查询存在,新疑问代词实例{0,X,根项,{}}});
        else if (r.参数角色==R::特征类型)
            材料.emplace(r.局部编号,正式强类型角色取材{C::正式特征类型,新疑问代词实例{1,Y,根项,{}}});
        else if (r.参数角色==R::主体 || r.参数角色==R::询求者 || r.参数角色==R::受询者)
            材料.emplace(r.局部编号,正式强类型角色取材{C::存在,新绑定指称{I::存在,(r.参数角色 == R::询求者) ? A : B,{}}});
    }
    const auto 网=实例化表达关系实例树(模板,{}, {},{d.含义角色组,std::move(材料),{}});
    const auto 核所求=[&](const 新关系实例树& v) {
        const auto p=读取双栏原问所求(v);
        return p && p->询问者==A && p->受询者==B && p->需求主体==B
            && p->目标存在.待求类型概念==X && p->目标特征类型.待求类型概念==Y
            && p->目标存在.局部指称编号!=p->目标特征类型.局部指称编号;
    };
    if (!核(网 && 核所求(*网),"two independent questions under one root")) return false;
    const auto 成词=[&](const 新语言结构含义角色& r,const 正式成文角色材料& v)->std::optional<std::string> {
        if (r.参数角色!=R::主体) return {};
        const auto& H=std::get<新绑定指称>(std::get<新表达指称>(v));
        const auto 身份=s.存在服务.读取存在身份保护(H.节点);
        if (!身份.信息) return {};
        const auto 名=读取概念当前名称完整(身份.信息->专属存在概念节点,语种,s.词服务,
            s.名称关系服务,s.存在概念服务,s.特征概念服务);
        if (!核(名.状态==读取状态::已完成 && 名.完整普通名称材料组.size()==1,"unique formal holder name")) return {};
        return 名.完整普通名称材料组.front().词条.规范化词面;
    };
    const auto 独读=[&](std::string_view 文)->正式含义文本解释结果 {
        std::printf("DUAL-ASK text=%.*s\n",static_cast<int>(文.size()),文.data());
        std::fflush(stdout);
        const auto 复=读模式();
        if (!复) return {M::前提变化};
        const auto 知识=s.语言服务.获取结构概念(复->结构概念节点);
        if (!知识.信息 || !知识.信息->定义.句型展开) return {M::前提变化};
        const auto& 定义=知识.信息->定义;
        const auto& t=*定义.句型展开;
        const auto id=t.根.value().内容引用;
        const auto 读角色=[&](const 新语言结构含义角色& r,std::optional<std::string_view> 字面,
            std::span<const 新含义原文范围> 区)->std::optional<正式强类型角色取材> {
            if (!字面 && 区.empty() && (r.参数角色==R::询求者 || r.参数角色==R::受询者))
                return 正式强类型角色取材{C::存在,新绑定指称{I::存在,(r.参数角色 == R::询求者) ? A : B,{}}};
            if (!字面 || 字面->empty() || 区.size()!=1 || 区.front().长度<=0) return {};
            if (r.参数角色==R::主体) {
                const auto 词=s.词服务.按规范化词面查询保护(语种,严格UTF8字节精确规范化合同节点,std::string(*字面));
                if (!词.信息) return {};
                const auto 候选=s.名称关系服务.读取词条名称候选保护(词.信息->节点);
                std::set<稳定编码> 身份;
                for (const auto& c:候选.候选组) if (const auto* 名=std::get_if<概念名称关系信息>(&c)) {
                    const auto 定=s.存在概念服务.读取普通存在概念定义保护(名->概念节点);
                    if (定.信息 && 定.信息->种类==存在概念种类::专属 && 定.信息->对应存在节点)
                        身份.insert(*定.信息->对应存在节点);
                }
                if (身份.size()!=1) return {};
                return 正式强类型角色取材{C::存在,新绑定指称{I::存在,*身份.begin(),{}}};
            }
            const bool 对象=r.参数角色==R::目标存在;
            if (!对象 && r.参数角色!=R::特征类型) return {};
            std::printf("DUAL-ASK %s offset=%lld count=%lld\n",对象 ? "object":"feature",
                static_cast<long long>(区.front().起始),static_cast<long long>(区.front().长度));
            const auto 类型=范围(对象 ? 先天特征类型槽::需求目标存在 : 先天特征类型槽::需求目标FT);
            return 正式强类型角色取材{对象 ? C::查询存在 : C::正式特征类型,
                新疑问代词实例{对象 ? 0 : 1,类型,id,{}}};
        };
        const 正式含义模式视图 v{*复,t,定义.含义角色组};
        return 解释正式关系实例树文本(文,std::span{&v,1},读角色,{},nullptr);
    };
    const 正式含义模式视图 v{*模式,模板,d.含义角色组};
    const auto 问=按正式含义模板成文并回读(*网,std::span{&v,1},成词,独读,{});
    std::printf("DUAL-ASK mode=%llu A=%llu B=%llu X=%llu Y=%llu state=%d\n",
        模式->节点.值,A.值,B.值,X.值,Y.值,static_cast<int>(问.状态));
    return 核(问.状态==M::已完成 && !问.正文.empty() && 问.独立回读
        && 问.独立回读->模式==模式->节点 && 核所求(问.独立回读->关系实例树)
        && 正式含义语义等价(*网,问.独立回读->关系实例树),"formal text independently read with both domains");
}

bool 验证先天句型定向语言调用(std::string_view 文本) {
    if (文本=="active-ask-dual") return 验证双栏原问语言();
    const bool 主张=文本=="24471-claim";
    const bool 接收=文本=="24471-intake";
    const bool 出站=文本=="24471-outbound";
    const bool 源准备=文本=="B060-1-source";
    const bool 多句型=文本=="multi-ordered-shared";
    const auto 单关系=(文本=="direct-statements" || 文本=="scoped-relations" || 文本=="branch-combinations" || 文本=="clause-combinations" || 文本=="atom-scopes" || 文本=="name-compositions" || (文本=="knowledge-relation-occurrences" || 文本=="knowledge-relation-learning" || 文本=="knowledge-relation-alignment") || 文本=="name-materials" || 文本=="knowledge-batch" || 文本=="knowledge-domain" || 文本=="knowledge-intake" || 文本=="knowledge-proof" || 文本=="knowledge-mix" || 文本=="knowledge-scope" || 文本=="knowledge-follow" || 文本=="knowledge-nested" || 文本=="knowledge-agreement" || 文本=="knowledge-measure" || 文本=="knowledge-measure-predicate" || 文本=="knowledge-measure-predicate-tail" || 文本=="knowledge-quantity-statement" || 文本=="knowledge-grammar" || 文本=="knowledge-cause" || 文本=="knowledge-reverse" || 文本=="knowledge-reformulate" || 文本=="knowledge-roles" || 文本=="knowledge-necessity" || 文本=="knowledge-hosts" || 文本=="knowledge-discourse" || 文本=="knowledge-cross" || 文本=="knowledge-quantified" || 文本=="knowledge-sufficiency" || 文本=="knowledge-protasis" || 文本=="knowledge-event-scope" || 文本=="knowledge-event-sequence" || 文本=="knowledge-event-purpose" || 文本=="knowledge-event-polarity" || 文本=="knowledge-event-contrast" || 文本=="knowledge-condition-binding" || 文本=="knowledge-necessary-order" || 文本=="knowledge-distributed-domain" || 文本=="knowledge-conditional-addition" || 文本=="knowledge-additive-predicates" || 文本=="knowledge-necessary-elided" || 文本=="knowledge-supplement-classes" || 文本=="knowledge-coordinate-classes" || 文本=="knowledge-event-object" || 文本=="knowledge-event-negated-object" || 文本=="knowledge-measure-attribution" || 文本=="knowledge-necessary-event" || 文本=="knowledge-coordinate-peer" || 文本=="knowledge-focus-order" || 文本=="knowledge-question-slots" || 文本=="knowledge-cognitive-truth" || 文本=="knowledge-confirmation" || 文本=="knowledge-confirmation-order" || 文本=="knowledge-order-gaps" || 文本=="knowledge-order-measure" || 文本=="knowledge-cognition-scope" || 文本=="knowledge-source-base" || 文本=="knowledge-source-know" || 文本=="knowledge-source-understand" || 文本=="knowledge-reference-order" || 文本=="knowledge-event-reference" || 文本=="knowledge-event-triggers" || 文本=="knowledge-event-orientation" || 文本=="knowledge-supplement" || 文本=="knowledge-premises" || 文本=="knowledge-nested-summary" || 文本=="knowledge-clause-order" || 文本=="knowledge-clause-tail" || 文本=="knowledge-choice-source" || 文本=="knowledge-paired-classes" || 文本=="knowledge-also-classes" || 文本=="knowledge-base-classes" || 文本=="knowledge-extra-classes" || 文本=="knowledge-parallel-lists" || 文本=="knowledge-parallel-signs" || 文本=="knowledge-parallel-nouns" || 文本=="knowledge-word-roles" || 文本=="knowledge-sibling-scopes" || 文本=="knowledge-sibling-unique" || 文本=="knowledge-outer-first" || 文本=="knowledge-inner-first" || 文本=="knowledge-written-reference" || 文本=="knowledge-dual-negation" || 文本=="knowledge-purpose-reference" || 文本=="knowledge-event-condition" || 文本=="knowledge-event-reason" || 文本=="knowledge-typed-source" || 文本=="knowledge-shared-order" || 文本=="knowledge-shared-pairs" || 文本=="knowledge-role-order" || 文本=="knowledge-order-claims" || 文本=="knowledge-synthesis" || 文本=="knowledge-parallel-clauses" || 文本=="knowledge-parallel-actions" || 文本=="knowledge-parallel-continuation" || 文本=="knowledge-host-aspect" || 文本=="knowledge-host-valency" || 文本=="knowledge-concession" || 文本=="knowledge-explanation" || 文本=="knowledge-exception" || 文本=="knowledge-premise" || 文本=="knowledge-counter" || 文本=="knowledge-ground" || 文本=="knowledge-coindex") ? 文本 : std::string_view{};
    if (源准备 || 多句型 || !单关系.empty()) 文本="25093"; // 复用定向夹具准备，模式及句型由登记动态确认。
    if (主张 || 接收 || 出站) 文本="24471";
    if (文本!="24471" && 文本!="25091" && 文本!="25093" && 文本!="25094") return false;
    std::uint64_t v{};
    const auto [尾,错误]=std::from_chars(文本.data(),文本.data()+文本.size(),v,10);
    if (错误!=std::errc{} || 尾!=文本.data()+文本.size() || 定向基础句型身份组
        || 定向语言句型身份 || 定向B003主张 || 定向B003接收 || 定向B003出站 || 定向多句型) return false;
    struct 身份作用域 final {
        身份作用域(std::uint64_t id,bool 需要主张,bool 普通接收,bool 出站验收,bool 来源准备,bool 多句验收,std::string_view 句型组) {
            定向语言句型身份=id; 定向B003主张=需要主张; 定向B003接收=普通接收; 定向B003出站=出站验收; 定向有源需求准备=来源准备; 定向多句型=多句验收; 定向单关系=句型组;
        }
        ~身份作用域() { 定向语言句型身份=0; 定向B003主张=false; 定向B003接收=false; 定向B003出站=false; 定向有源需求准备=false; 定向多句型=false; 定向单关系={}; }
    } 选择{v,主张,接收,出站,源准备,多句型,单关系};
    return 验证先天句型实际调用();
}

}
