#include "结构.词典记录.h"
#include <algorithm>
#include <limits>
#include <set>

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
namespace {
using 阶=重构_词典接收阶段;
using 因=重构_词典无变化原因;
using 时=重构_查询时基;
constexpr std::array<const char*,32> 名{类型标记,
    "HY-Ego/DICT-QUERY-MATERIAL/查询记录/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/义项消息/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/接收处理/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/外设场景/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/说话者/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/调用来源/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/语种/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/词面/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/可信批次/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/原包/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/时间语义/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/查询纳秒/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/查阅结局/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/正文/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/记录键/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/词头语种/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/原词面/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/义项键/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/例句原文/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/例句汉译/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/读音/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/来源页/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/来源版本/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/许可标识/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/署名/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/原始来源定位/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/接收阶段/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/前状态/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/后状态/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/变化动态/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/无需动态原因/v1"};
constexpr std::array<std::string 词典义项材料::*,12> 原栏{
    &词典义项材料::记录键,
    &词典义项材料::词头语种,
    &词典义项材料::词面,
    &词典义项材料::义项键,
    &词典义项材料::例句原文,
    &词典义项材料::例句汉译,
    &词典义项材料::读音,
    &词典义项材料::来源页URL,
    &词典义项材料::来源版本,
    &词典义项材料::许可标识,
    &词典义项材料::署名,
    &词典义项材料::原始来源定位};
bool 拒(答& 回,判 因由=判::损坏){回.状态=因由;return false;}
bool 合法(const 重构_查询记录& 实){
    return 实.说话者!=稳定码{} && 实.来源.场景!=稳定码{} && 实.来源.调用来源!=稳定码{} &&
        实.说话者!=实.来源.场景 && !实.语种.empty() && !实.词面.empty() && !实.批次.empty() &&
        !实.原包.empty() && (实.时基==时::实例绝对UTC || 实.时基==时::抽象相对) && 实.纳秒>=0 &&
        (实.结局==新词典查阅结局::命中 || 实.结局==新词典查阅结局::正式未命中) &&
        ((实.结局==新词典查阅结局::命中)==!实.义项.empty());
}
bool 数文(const 稳定码& 值,std::string& 文,答& 回){
    auto 转=值.转十进制();
    if(auto* 错=std::get_if<结论>(&转))return 拒(回,映射失败(*错));
    文=std::get<std::string>(std::move(转));return true;
}
读取项 查项(const auto& 键,const 稳定码& 场,const std::string& 文){
    return 编号范围(键[6],文,{{键[4],字段内容{场}}});
}
}
重构_结构回执 重构_词典记录类::初始化(新_基础数据集& 库,重构_引导方式 式) noexcept {
    库_=nullptr;
    return 受理<答>([&](答& 回){
        constexpr std::array<std::size_t,1> 有序{6};
        std::array<码,32> 新{};
        if(初始化键(库,式,名,新,回,{},有序)){键_=std::move(新);库_=&库;}
    });
}
bool 重构_词典记录类::核键(组& 联,答& 回) const {
    if(!库_)return 拒(回,判::未初始化);
    读取请求 求;
    for(auto 文:名)求.项.push_back(标记项(文));
    读取结果 果;
    if(!取保护(*库_,求,果,联,回))return false;
    for(std::size_t i=0;i<名.size();++i)
        if(!正确标记(果.逐项[i],名[i],键_[i],回))return false;
    return true;
}
bool 重构_词典记录类::定位(const 重构_查询来源& 源,码& 根,组& 联,答& 回) const {
    if(源.场景==码{} || 源.调用来源==码{})return 拒(回,判::输入非法);
    std::string 文;
    if(!数文(源.调用来源,文,回))return false;
    读取结果 果;
    if(!取保护(*库_,读取请求{{查项(键_,源.场景,文)}},果,联,回))return false;
    if(果.逐项[0].empty()){根={};return true;}
    根=核编号(果.逐项[0],键_[6],文,回);return 根!=码{};
}
// 查询、消息和处理项只用同一棵父子树，正角色为义项，-1 为续接。
bool 重构_词典记录类::读(码 根,码 消,原件& 原,组& 联,答& 回) const {
    if(!核键(联,回))return false;
    if(消!=码{}){
        读取结果 逆;
        if(!取保护(*库_,读取请求{{读取项{邻接项{消,方向::入向,边类::父子}}}},逆,联,回))return false;
        const auto& 行=逆.逐项[0];
        if(行.empty())return 拒(回,判::未找到);
        const auto* 边=行.size()==1 && 行[0].全项 ? std::get_if<外部关系>(&*行[0].全项) : nullptr;
        if(!边 || 边->目标!=消 || 边->角色<=0)return 拒(回,判::非本类);
        根=边->源;
    }
    if(根==码{})return 拒(回,判::输入非法);
    auto& 实=原.查询;
    实.身份=根;
    std::map<std::int64_t,码> 子;
    std::set<码> 见{根};
    auto 取点=[&](码 点,std::size_t 类,std::size_t 起,std::size_t 止,std::int64_t 序){
        读取请求 求{{读取项{宿主字段项{点,键_[0]}},读取项{邻接项{点,方向::入向,边类::父子}},
            读取项{邻接项{点,方向::出向,边类::父子}}}};
        for(auto i=起;i<=止;++i)求.项.push_back(读取项{宿主字段项{点,键_[i]}});
        读取结果 果;
        if(!取保护(*库_,求,果,联,回))return false;
        const auto& 行=果.逐项;
        if(类==1 && 行[0].empty())return 拒(回,判::未找到);
        auto* 型=单字段(行[0],点,键_[0],回);
        if(!型)return false;
        if(型->内容!=字段内容{键_[类]})return 拒(回,类==1 ? 判::非本类 : 判::损坏);
        原.退出.push_back({种类::字段,型->编码});
        if(类==1){
            if(!行[1].empty())return 拒(回);
            for(auto& 项:行[2]){
                auto* 边=项.全项 ? std::get_if<外部关系>(&*项.全项) : nullptr;
                if(!边 || 边->源!=根 || 边->目标==码{} || 边->角色< -1 || !边->角色 ||
                   !见.insert(边->目标).second || !子.emplace(边->角色,边->目标).second)return 拒(回);
            }
        }else{
            auto* 边=行[1].size()==1 && 行[1][0].全项 ? std::get_if<外部关系>(&*行[1][0].全项) : nullptr;
            if(!边 || 边->源!=根 || 边->角色!=序 || 边->目标!=点 || !行[2].empty())return 拒(回);
            原.退出.push_back({种类::边,边->编码});
        }
        std::array<const 字段关系*,32> 栏{};
        for(auto i=起;i<=止;++i){
            const auto& 格=行[3+i-起];
            if(类==3 && i>27 && 格.empty())continue;
            auto* 字=单字段(格,点,键_[i],回);
            if(!字)return false;
            栏[i]=字;
            原.退出.push_back({种类::字段,字->编码});
            if(类==3)原.续接字段[i-27]=字->编码;
        }
        auto 引=[&](int i,码& 出){
            auto* 值=std::get_if<码>(&栏[i]->内容);
            if(!值 || *值==码{})return false;
            出=*值;return true;
        };
        auto 直=[&](int i,auto& 出){
            const auto* 值=std::get_if<直接值>(&栏[i]->内容);
            auto* 明=值 ? std::get_if<std::decay_t<decltype(出)>>(值) : nullptr;
            if(!明)return false;
            出=*明;return true;
        };
        if(类==1){
            std::string 文;
            std::int64_t 基{},结{};
            if(!引(4,实.来源.场景)||!引(5,实.说话者)||!直(6,文)||!直(7,实.语种)||!直(8,实.词面)||
                !直(9,实.批次)||!直(10,实.原包)||!直(11,基)||!直(12,实.纳秒)||!直(13,结)||
                (结!=1 && 结!=2))return 拒(回);
            auto 候=码::解析十进制(文);
            if(auto* 错=std::get_if<结论>(&候))return 拒(回,映射失败(*错)==判::资源失败 ? 判::资源失败 : 判::损坏);
            实.来源.调用来源=std::get<码>(候);
            实.时基=static_cast<时>(基);实.结局=static_cast<新词典查阅结局>(结);
        }else if(类==2){
            auto& 项=实.义项.emplace_back();项.消息=点;
            if(!引(14,项.正文))return 拒(回);
            for(int i=0;i<12;++i)if(!直(i+15,项.内容.*原栏[i]))return 拒(回);
        }else{
            auto& 项=实.续接.emplace();项.身份=点;
            std::int64_t 步号{},原因{};
            if(!直(27,步号)||(栏[28]&&!引(28,项.前状态))||(栏[29]&&!引(29,项.后状态))||
                (栏[30]&&!引(30,项.动态))||(栏[31]&&(!直(31,原因)||原因<0||原因>2)))return 拒(回);
            项.阶段=static_cast<阶>(步号);
            if(栏[31])项.原因=static_cast<因>(原因);
            switch(项.阶段){
            case 阶::接收已发表:if(!栏[29]||栏[30]||栏[31])return 拒(回);break;
            case 阶::动态已建立:if(!栏[28]||!栏[29]||!栏[30]||栏[31])return 拒(回);break;
            case 阶::场景已挂接:if(栏[28]||栏[29]||栏[30]||栏[31])return 拒(回);break;
            case 阶::无需动态:if(栏[28]||栏[29]||栏[30]||!栏[31])return 拒(回);break;
            default:return 拒(回);
            }
        }
        return true;
    };
    if(!取点(根,1,4,13,0))return false;
    for(const auto& [序,点]:子){
        if(序==-1){if(!取点(点,3,27,31,序))return false;}
        else{
            if(static_cast<std::uint64_t>(序)!=实.义项.size()+1)return 拒(回);
            if(!取点(点,2,14,26,序))return false;
        }
        原.退出.push_back({种类::节点,点});
    }
    原.退出.push_back({种类::节点,根});
    if(!合法(实)||实.续接.has_value()!=!实.义项.empty()||(消!=码{}&&!见.contains(消)))return 拒(回);
    码 同;
    if(!定位(实.来源,同,联,回))return false;
    return 同==根 || 拒(回,判::前提变化);
}

bool 重构_词典记录类::准备(const 重构_查询记录& 实,组& 联,std::vector<本片位置>& 槽,答& 回) const {
    if(!合法(实)||实.身份!=码{}||实.续接||!槽.empty())return 拒(回,判::输入非法);
    if(实.义项.size()>static_cast<std::size_t>(INT64_MAX))return 拒(回,判::资源失败);
    码 同;
    if(!核键(联,回)||!定位(实.来源,同,联,回))return false;
    if(同!=码{})return 拒(回,判::重复);
    std::get<集合要求>(联.前提.back()).最终唯一=true;
    std::string 来;
    if(!数文(实.来源.调用来源,来,回))return false;
    auto 加=[&](int i,写入内容 值){联.项.push_back(变化项{新字段{槽.back(),键_[i],std::move(值)}});};
    槽.push_back({联.项.size()});
    联.项.push_back(变化项{新节点{}});
    加(0,端{键_[1]});加(4,端{实.来源.场景});加(5,端{实.说话者});加(6,直接值{来});
    加(7,直接值{实.语种});加(8,直接值{实.词面});加(9,直接值{实.批次});加(10,直接值{实.原包});
    加(11,直接值{static_cast<std::int64_t>(实.时基)});加(12,直接值{实.纳秒});加(13,直接值{static_cast<std::int64_t>(实.结局)});
    for(const auto& 项:实.义项){
        if(项.消息!=码{}||项.正文==码{})return 拒(回,判::输入非法);
        auto 序=static_cast<std::int64_t>(槽.size());
        槽.push_back({联.项.size()});
        联.项.push_back(变化项{新节点{端{槽.front()},序}});
        加(0,端{键_[2]});加(14,端{项.正文});
        for(int i=0;i<12;++i)加(15+i,直接值{项.内容.*原栏[i]});
    }
    return true;
}
bool 重构_词典记录类::初接(本片位置 根,std::optional<码> 前,端 后,组& 联,答& 回) const {
    auto* 位=std::get_if<本片位置>(&后);
    if(!位 || 位->序位>=联.项.size() || !std::holds_alternative<新节点>(联.项[位->序位].操作)
        || (前&&*前==码{}))return 拒(回,判::输入非法);
    本片位置 本{联.项.size()};
    联.项.push_back(变化项{新节点{端{根},-1}});
    auto 加=[&](int i,写入内容 值){联.项.push_back(变化项{新字段{本,键_[i],std::move(值)}});};
    加(0,端{键_[3]});加(27,直接值{static_cast<std::int64_t>(阶::接收已发表)});
    if(前)加(28,端{*前});
    加(29,后);
    return true;
}
bool 重构_词典记录类::续办(const 原件& 原,阶 到,std::optional<端> 动,std::optional<因> 理由,
    组& 联,答& 回) const {
    if(!原.查询.续接)return 拒(回,判::输入非法);
    const auto& 项=*原.查询.续接;
    const auto& 字=原.续接字段;
    if(到==阶::动态已建立){
        if(项.阶段!=阶::接收已发表||!动||理由||项.前状态==码{}||项.前状态==项.后状态)
            return 拒(回,判::引用冲突);
        联.项.push_back(变化项{新字段{项.身份,键_[30],*动}});
    }else{
        if(动)return 拒(回,判::输入非法);
        if(到==阶::场景已挂接){
            if(项.阶段!=阶::动态已建立||理由)return 拒(回,判::引用冲突);
        }else if(到==阶::无需动态){
            if(项.阶段!=阶::接收已发表||!理由||(*理由!=因::无前态&&*理由!=因::无值变化&&*理由!=因::时间不递增)
               ||((*理由==因::无前态)!=(项.前状态==码{})))return 拒(回,判::引用冲突);
            联.项.push_back(变化项{新字段{项.身份,键_[31],直接值{static_cast<std::int64_t>(*理由)}}});
        }else return 拒(回,判::输入非法);
        for(int i=1;i<=3;++i)if(字[i]!=码{})联.项.push_back(变化项{删除项{按码项{种类::字段,字[i]}}});
    }
    联.项.push_back(变化项{改字段{字[0],直接值{static_cast<std::int64_t>(到)}}});
    return true;
}
bool 重构_词典记录类::准备退出(const 原件& 原,组& 联,答& 回) const {
    const auto& 续=原.查询.续接;
    if(续 && 续->阶段!=阶::场景已挂接 && 续->阶段!=阶::无需动态)return 拒(回,判::引用冲突);
    if(原.退出.empty()||原.查询.时基!=时::抽象相对)return 拒(回,判::输入非法);
    // 由模拟所有者提供同组其余解除项。L1在最终视图禁止残留外部引用。
    for(auto 类:{种类::字段,种类::边,种类::节点})
        for(auto& 项:原.退出)if(项.类别==类)联.项.push_back(变化项{删除项{项}});
    return true;
}
}
