#include "结构.窗口消息.h"

#include "结构.场景.h"
#include "结构.不可变材料.h"
#include <algorithm>
#include <set>

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
namespace {
using 向=重构_消息方向;

constexpr std::array 消息名{
    "HY-Ego/外设消息/类型字段/v1",
    "HY-Ego/外设消息/所属根/v1",
    "HY-Ego/外设消息/场景/v1",
    "HY-Ego/外设消息/窗口/v1",
    "HY-Ego/外设消息/公开会话/v1",
    "HY-Ego/外设消息/对话框/v1",
    "HY-Ego/外设消息/方向/v1",
    "HY-Ego/外设消息/来源序号/v1",
    "HY-Ego/外设消息/正文材料/v1",
    "HY-Ego/外设消息/记录时间/v1",
    "HY-Ego/外设消息/成员/v1",
    "HY-Ego/外设消息/消息类型/v1",
    "HY-Ego/外设消息/接收回应/v1",
    "HY-Ego/外设消息/发送对应输出/v1",
    "HY-Ego/外设消息/输出关联问题/v1",
    "HY-Ego/外设消息/接纳会话绑定人/v1",
    "HY-Ego/外设消息/本窗身份自述/v1",
    "HY-Ego/外设消息/输出表达需求/v1",
    "HY-Ego/外设消息/窗口收件时间/v1",
    "HY-Ego/外设消息/答复原消息/v1",
    "HY-Ego/外设消息/答复正式表达/v1",
    "HY-Ego/外设消息/登记根/v1",
    "HY-Ego/外设确认/窗口确认/v1","HY-Ego/外设确认/场景/v1","HY-Ego/外设确认/窗口/v1",
    "HY-Ego/外设确认/会话/v1","HY-Ego/外设确认/对话框/v1","HY-Ego/外设确认/时间/v1",
    "HY-Ego/7241/原接收序号/v1","HY-Ego/7241/原内部场景/v1","HY-Ego/7241/原窗口副本/v1",
    "HY-Ego/7241/原接收说话者/v1","HY-Ego/7241/原接收受话者/v1","HY-Ego/4202/临时交互自我字段/v1",
    "HY-Ego/5380/原窗来话/隔离操作者单栏文本补问许可/v1",
    "HY-Ego/5380/原窗来话/显式许可时刻/v1","HY-Ego/5380/原窗来话/许可已用于输出/v1"
};
判 材料问题(const 重构_特征值回执& 失,答& 回){
    using 原=重构_特征值结论;
    回.底座=失.底座;
    switch(失.状态){
    case 原::未初始化:return 判::未初始化;
    case 原::资源失败:return 判::资源失败;
    case 原::前提变化:return 判::前提变化;
    case 原::并发冲突:return 判::并发冲突;
    case 原::输入非法:return 判::输入非法;
    case 原::未找到:case 原::材料缺失:return 判::材料缺失;
    case 原::发布未定:return 判::发布未定;
    case 原::未开放或已停门:return 判::停门;
    case 原::保存故障:return 判::保存故障;
    case 原::已发表读回失败:return 判::已发表读回失败;
    case 原::内部不一致:return 判::内部不一致;
    default:return 判::损坏;
    }
}
}
答 重构_窗口消息类::初始化(新_基础数据集& 库,重构_引导方式 式) noexcept {
    库_=nullptr;
    return 受理<答>([&](答& 回){
        constexpr std::array<std::size_t,2> 序键{7,28};
        if(初始化键(库,式,消息名,键_,回,{},序键))库_=&库;
    });
}
bool 重构_窗口消息类::核键(变化组& 组,答& 回) const {
    读取请求 求;
    for(auto 名:消息名)求.项.push_back(标记项(名));
    读取结果 读;
    if(!取保护(*库_,求,读,组,回))return false;
    for(std::size_t i=0;i<键_.size();++i)
        if(!正确标记(读.逐项.at(i),消息名[i],键_[i],回))return false;
    return true;
}
namespace {
// 许可是原消息的直属记录。核签和消费用签文字段，回查用实际 O，均核唯一父链。
bool 读许可(新_基础数据集& 库,const auto& 键,稳定码 M,稳定码 字,稳定码 O,
    变化组& 组,重构_结构回执& 回,std::string& 文,std::int64_t& 时,稳定码& 点) {
    auto 拒=[&](){回.状态=判::引用冲突;return false;};
    const bool 已用=O!=稳定码{};
    读取结果 定,读;
    const auto 项=已用 ? 读取项{目标引用项{O,键[36]}} : 读取项{按码项{种类::字段,字}};
    if(!取保护(库,读取请求{{项}},定,组,回))return false;
    const auto& 行=定.逐项.at(0);
    const auto* 据=行.size()==1 && 行[0].全项 ? std::get_if<字段关系>(&*行[0].全项) : nullptr;
    if(!据 || 据->宿主==稳定码{} || 据->键!=键[已用 ? 36 : 34] ||
        (已用 ? 据->内容!=字段内容{O} : 据->编码!=字))return 拒();
    点=据->宿主;
    读取请求 求;
    for(int i:{34,35,36})求.项.emplace_back(读取项{宿主字段项{点,键[i]}});
    求.项.emplace_back(读取项{邻接项{点,方向::入向,边类::父子}});
    if(!取保护(库,求,读,组,回))return false;
    const auto& 列=读.逐项;
    const auto& 父=列.at(3);
    const auto* 边=父.size()==1 && 父[0].全项 ? std::get_if<外部关系>(&*父[0].全项) : nullptr;
    if(!边 || 边->源!=M || 边->目标!=点 || 边->角色!=0)return 拒();
    if(已用){if(!核引用(列.at(2),点,键[36],O,回))return false;}
    else if(!列.at(2).empty() || 列.at(0).size()!=1 || 列.at(0)[0].编码!=字)return 拒();
    auto* 签=条文内部::取值(列.at(0),点,键[34],回);
    auto* 刻=条文内部::取值(列.at(1),点,键[35],回);
    auto* 值=签 ? std::get_if<std::string>(签) : nullptr;
    auto* 纳秒=刻 ? std::get_if<std::int64_t>(刻) : nullptr;
    if(!值 || !值->starts_with("ALLOW-HY-ASK-ONCE/1 ") || !纳秒 || *纳秒<=0)return 拒();
    文=*值;时=*纳秒;return true;
}
}
bool 重构_窗口消息类::核单次(码 M,码& 字,std::string_view 据,std::int64_t 时,变化组& 联,答& 回) const {
    auto 拒=[&](判 p){回.状态=p;return false;};
    if(!库_ || M==码{} || 据.empty() || 时<=0 || 联.前提.empty() || !联.项.empty())return 拒(判::输入非法);
    auto 查=[&](){
        码 点{};std::string 文;std::int64_t 刻{};
        if(!读许可(*库_,键_,M,字,{},联,回,文,刻,点))return false;
        if(文!=据 || 刻!=时)return 拒(判::引用冲突);
        return 同根复核(*库_,联,回);
    };
    if(字!=码{})return 查();
    auto 写=联;
    读取结果 旧;
    if(!取保护(*库_,读取请求{{读取项{邻接项{M,方向::出向,边类::父子,0}}}},旧,写,回))return false;
    // 同一原句可有多次不同补问。先前未消费或结果未明的许可不以新签覆盖。
    for(const auto& 记:旧.逐项.at(0)){
        auto* 边=记.全项 ? std::get_if<外部关系>(&*记.全项) : nullptr;
        if(!边 || 边->源!=M || 边->角色!=0 || 边->目标==码{})return 拒(判::损坏);
        读取结果 消;
        if(!取保护(*库_,读取请求{{读取项{宿主字段项{边->目标,键_[36]}}}},消,写,回))return false;
        const auto& 列=消.逐项.at(0);
        auto* 用=列.size()==1 && 列[0].全项 ? std::get_if<字段关系>(&*列[0].全项) : nullptr;
        auto* O=用 ? std::get_if<码>(&用->内容) : nullptr;
        if(!O || *O==码{})return 拒(判::停门);
        码 点{};std::string 文;std::int64_t 刻{};
        if(!读许可(*库_,键_,M,{},*O,写,回,文,刻,点))return false;
        if(点!=边->目标 || 文==据 || 刻>=时)return 拒(判::重复);
    }
    写.项.emplace_back(变化项{新节点{端点{M},0}});
    写.项.emplace_back(变化项{新字段{本片位置{0},键_[34],直接值{std::string(据)}}});
    写.项.emplace_back(变化项{新字段{本片位置{0},键_[35],直接值{时}}});
    if(!准备发表(写,回) || !核发表(库_->发布({std::move(写)}),3,回))return false;
    字=回.发表->映射.at(1).编码;
    if(字!=码{} && 查())return true;
    回.读回原因=回.状态;回.状态=判::已发表读回失败;return false;
}
bool 重构_窗口消息类::核同次出站(码 M,码 E,码 O,std::int64_t 开始,变化组& 联,答& 回) const {
    码 出{};
    if(!查出站(17,E,出,联,回))return false;
    if(出!=O || 出==码{} || M==码{}){回.状态=判::引用冲突;return false;}
    码 点{};std::int64_t 时{};std::string 文;
    if(!读许可(*库_,键_,M,{},O,联,回,文,时,点))return false;
    if(时>=开始){回.状态=判::引用冲突;return false;}
    return true;
}
bool 重构_窗口消息类::消费单次(const 重构_传输凭据& 入,端点 O,变化组& 组,答& 回) const {
    auto 拒=[&](){回.状态=判::停门;return false;};
    const auto M=入.许可原件;
    if(!库_ || M==码{} || 入.许可字段==码{} || 入.表达需求==码{} || !std::holds_alternative<本片位置>(O))return 拒();
    码 点{};std::int64_t 时{};std::string 文;
    if(!读许可(*库_,键_,M,入.许可字段,{},组,回,文,时,点))return false;
    if(时>=入.时间)return 拒();
    组.项.emplace_back(变化项{新字段{点,键_[36],O}});
    return true;
}

bool 重构_窗口消息类::定位(const 重构_外设窗口& 页,向 方向值,std::uint64_t 序,码& 点,变化组& 组,答& 回) const {
    点={};
    字段内容 号{直接值{std::vector<std::uint64_t>{序}}};
    读取项 项{逆查项{键_[7],号,true},{{键_[3],字段内容{页.窗口}},{键_[6],字段内容{直接值{std::int64_t(方向值)}}}}};
    读取结果 读;
    if(!取保护(*库_,读取请求{{项}},读,组,回))return false;
    auto& 行=读.逐项.at(0);
    if(行.empty())return true;
    if(行.size()!=1){回.状态=判::重复;return false;}
    auto* 字=行[0].全项 ? std::get_if<字段关系>(&*行[0].全项) : nullptr;
    if(!字 || 字->编码!=行[0].编码 || 字->键!=键_[7] || 字->内容!=号 || 字->宿主==码{}){
        回.状态=判::损坏;return false;
    }
    点=字->宿主;
    return true;
}
bool 重构_窗口消息类::查出站(int k,码 源,码& 出,变化组& 组,答& 回) const {
    出={};
    if((k!=14 && k!=17 && k!=19) || 源==码{}){回.状态=判::输入非法;return false;}
    读取结果 读;
    if(!取保护(*库_,读取请求{{读取项{目标引用项{源,键_[k]}}}},读,组,回))return false;
    auto& 行=读.逐项.at(0);
    if(行.empty())return true;
    if(行.size()!=1){回.状态=判::重复;return false;}
    auto* 字=行[0].全项 ? std::get_if<字段关系>(&*行[0].全项) : nullptr;
    if(!字 || 字->编码!=行[0].编码 || 字->键!=键_[k] || 字->内容!=字段内容{源}
        || 字->宿主==码{} || 字->宿主==源){回.状态=判::损坏;return false;}
    出=字->宿主;
    return true;
}
bool 重构_窗口消息类::核自述来源(const 重构_窗口消息& M,端点 义,变化组& 组,答& 回) const {
    if(M.方向==向::接收 && M.身份!=码{} && M.关联输出==码{}){
        if(auto* 点=std::get_if<码>(&义)){
            if(*点!=码{} && *点==M.自述)return true;
        }else if(M.自述==码{}){
            // M 从核消息交付，原空位保护随组提交。
            组.项.emplace_back(变化项{新字段{端点{M.身份},键_[16],义}});
            return true;
        }
    }
    回.状态=判::引用冲突;return false;
}
bool 重构_窗口消息类::核消息(const 重构_外设窗口& 页,码 点,const 重构_特征值类& 值,
    重构_窗口消息& 实,变化组& 组,答& 回,bool 允许输出,重构_窗口消息* 答复来话) const {
    auto 拒=[&](判 因=判::损坏){回.状态=因;return false;};
    if(点==码{})return 拒(判::输入非法);
    读取请求 求;
    for(std::size_t i=0;i<21;++i){
        if(i==10)求.项.emplace_back(读取项{目标引用项{点,键_[10]}});
        else 求.项.emplace_back(读取项{宿主字段项{点,键_[i]}});
    }
    读取结果 读;
    if(!取保护(*库_,求,读,组,回))return false;
    auto& 行=读.逐项;
    if(行.at(0).empty()){
        读取结果 节;
        if(!取(*库_,读取请求{{读取项{按码项{种类::节点,点}}}},节,回))return false;
        return 拒(节.逐项.at(0).empty()?判::未找到:判::非本类);
    }
    if(!核引用(行[0],点,键_[0],键_[11],回) || !核引用(行[1],点,键_[1],键_[21],回) ||
       !核引用(行[2],点,键_[2],页.场景,回) || !核引用(行[3],点,键_[3],页.窗口,回) ||
       !核引用(行[10],键_[21],键_[10],点,回))return false;
    auto 取原=[&](int i){return 条文内部::取值(行.at(i),点,键_[i],回);};
    for(auto i:{4,5}){
        auto* 文=取原(i);
        if(!文)return false;
        if(*文!=直接值{页.来源[i-4]})return 拒(判::引用冲突);
    }
    auto 数=[&](int i,std::int64_t& 出){
        auto* v=取原(i);
        if(!v)return false;
        auto* n=std::get_if<std::int64_t>(v);
        if(!n || *n<=0)return 拒();
        出=*n;return true;
    };
    std::int64_t 类{};
    if(!数(6,类) || !数(9,实.时间))return false;
    if(类>3)return 拒(判::非本类);
    实.方向=向(类);实.身份=点;实.窗口=页.窗口;实.场景=页.场景;
    auto* v=取原(7);
    if(!v)return false;
    auto* 序=std::get_if<std::vector<std::uint64_t>>(v);
    if(!序 || 序->size()!=1 || !序->front())return 拒();
    实.序号=序->front();
    码 原{};
    if(!定位(页,实.方向,实.序号,原,组,回))return false;
    if(原!=点)return 拒(判::前提变化);
    auto 引=[&](int i,码& 出,bool 必须=false){
        if(行[i].empty() && !必须)return true;
        auto* 字=定键内部::单字段(行[i],点,键_[i],回);
        if(!字)return false;
        auto* p=std::get_if<码>(&字->内容);
        if(!p || *p==码{} || *p==点)return 拒();
        出=*p;return true;
    };
    if(!引(8,实.原文,true) || !引(16,实.自述))return false;
    if(实.自述!=码{} && (实.方向!=向::接收 || !行[12].empty()))return 拒();
    auto 文=值.获取特征值(实.原文);
    if(!文.信息)return 拒(材料问题(文,回));
    auto* 字节=std::get_if<std::string>(&文.信息->内容.材料);
    if(!字节 || 字节->empty() || 文.信息->内容.类型!=重构_材料类型::UTF8字符串)return 拒();
    实.正文=*字节;
    if(实.方向!=向::接收 && (!行[12].empty() || !行[15].empty()))return 拒();
    if(实.方向!=向::发送 && !行[13].empty())return 拒();
    if(实.方向!=向::输出 && (!行[14].empty() || !行[17].empty() || !行[18].empty() || !行[19].empty() || !行[20].empty()))return 拒();
    if(实.方向==向::接收 && (!引(12,实.关联输出) || !引(15,实.绑定人)))return false;
    if(实.方向==向::发送 && !引(13,实.关联输出,true))return false;
    if(实.方向==向::输出){
        if(!允许输出)return 拒(判::引用冲突);
        if(!引(14,实.关联问题) || !引(17,实.表达需求) || !引(19,实.答复原消息) || !引(20,实.答复正式表达))return false;
        if(实.关联问题!=码{} && 实.表达需求!=码{})return 拒(判::引用冲突);
        if((实.答复原消息==码{})!=(实.答复正式表达==码{}))return 拒();
        if(实.答复原消息!=码{} && (实.答复原消息==实.答复正式表达 ||
            实.表达需求!=码{} || 实.关联问题!=码{}))return 拒();
        for(auto k:{14,17,19}){
            auto 源=k==14 ? 实.关联问题 : k==17 ? 实.表达需求 : 实.答复原消息;
            if(源==码{})continue;
            码 唯{};
            if(!查出站(k,源,唯,组,回))return false;
            if(唯!=点)return 拒(判::引用冲突);
        }
        if(实.答复原消息!=码{}){
            // 先按方向核原件，损坏的输出环不可递归。
            读取结果 见;
            auto 原=实.答复原消息;
            if(!取保护(*库_,读取请求{{读取项{宿主字段项{原,键_[6]}}}},见,组,回))return false;
            auto* 方向据=条文内部::取值(见.逐项.at(0),原,键_[6],回);
            if(!方向据)return false;
            if(*方向据!=直接值{std::int64_t(向::接收)})return 拒(判::引用冲突);
            重构_窗口消息 问{};
            if(!核消息(页,原,值,问,组,回,false))return false;
            if(问.方向!=向::接收 || 问.时间>实.时间)return 拒(判::引用冲突);
            if(答复来话)*答复来话=std::move(问);
        }
        if(!行[18].empty() && !数(18,实.收件时间))return false;
        if(实.收件时间 && (实.收件时间<实.时间 || (实.表达需求==码{} && 实.答复原消息==码{})))return 拒();
    }
    return true;
}

void 重构_窗口消息类::核读消息(const 重构_外设窗口& 页,const 重构_组成服务& 服务,const 重构_特征值类& 值,码 消息,const 重构_外设窗口* 本窗,std::uint64_t 实发序号,变化组* 来话联收,bool 按输出,变化组& 组,重构_窗口消息结果& 回) const {
        重构_窗口消息 实{};
        if(!核键(组,回))return;
        if(本窗){
            if(页.场景!=本窗->场景 || 页.窗口!=本窗->窗口 || 页.来源!=本窗->来源 ||
               页.本窗对端!=本窗->本窗对端){回.状态=判::引用冲突;return;}
            for(std::size_t i=0;i<页.特征.size();++i)
                if(页.特征[i].值史.当前.特征.编码!=本窗->特征[i].值史.当前.特征.编码){
                    回.状态=判::引用冲突;return;
                }
            if(!按输出 && !定位(页,向::发送,实发序号,消息,组,回))return;
            if(消息==码{}){if(同根复核(*库_,组,回))回.状态=判::未找到;return;}
        }
        重构_窗口消息 来话{};
        if(!核消息(页,消息,值,实,组,回,true,&来话))return;
        if((来话联收 && !按输出 && 实.方向!=向::接收) || (按输出 && 实.方向!=向::输出) ||
           (实发序号 && (实.方向!=向::发送 || 实.序号!=实发序号 || 实.关联输出==码{}))){
            回.状态=判::引用冲突;return;
        }
        // 读取正式收发记录时，以当前同窗历史核其成员及数量，不能用孤立的同向记录证明收发。
        auto 核历史=[&](const 重构_窗口消息& 件)->bool{
            const bool 收=件.方向==向::接收;
            const auto& 历=页.特征[收 ? 6 : 7].值史.当前.当前值;
            auto* 指=历 ? std::get_if<码>(&*历) : nullptr;
            if(!指){回.状态=判::材料缺失;return false;}
            auto 快=服务.类型.办消息快照(收 ? 重构_非标量来源::接收消息 : 重构_非标量来源::发送消息,
                *指,false,false,&组);
            if(!快.信息){static_cast<答&>(回)=std::move(快);return false;}
            auto& 集=快.信息->成员;
            if(集.size()>std::size_t(INT64_MAX) || !std::binary_search(集.begin(),集.end(),件.身份) ||
               页.特征[收 ? 2 : 4].值史.当前.当前值!=重构_准确值载体{std::int64_t(集.size())}){
                回.状态=判::引用冲突;return false;
            }
            auto& 文=页.特征[收 ? 3 : 5].值史;
            auto 余=std::int64_t(集.size());
            bool 命中=false;
            for(auto& 项:文.历史){
                if(项.次数<=0 || 项.次数>余){回.状态=判::损坏;return false;}
                余-=项.次数;
                if(项.值==重构_准确值载体{件.原文})命中=true;
            }
            if(余 || !命中){回.状态=判::引用冲突;return false;}
            return true;
        };
        if(实.方向!=向::输出 && !核历史(实))return;
        重构_窗口消息 原{};
        if(实.关联输出!=码{}){
            if(!核消息(页,实.关联输出,值,原,组,回,true,实.方向==向::发送 ? &来话 : nullptr))return;
            if(原.方向!=向::输出 || 原.时间>实.时间 ||
              (实.方向==向::发送 && (原.序号!=实.序号 || 原.原文!=实.原文))){回.状态=判::引用冲突;return;}
        }
        if(来话.身份!=码{} && !核历史(来话))return;
        std::optional<重构_窗口消息> 对件;
        if(实.方向==向::发送){
            if(实.正文!=原.正文 || (原.收件时间 && 实.时间>原.收件时间)){回.状态=判::引用冲突;return;}
            对件.emplace(std::move(原));
        }
        std::optional<码> 已发;
        std::optional<重构_窗口消息结果::关联原据> 原据;
        if(实.方向==向::输出 || (实.方向==向::接收 && 实.关联输出!=码{})){
            const auto& 出=实.方向==向::输出 ? 实 : 原;
            码 发{};
            if(!定位(页,向::发送,出.序号,发,组,回))return;
            if(发==码{}){
                if(实.收件时间 || 实.方向==向::接收){回.状态=判::材料缺失;return;}
            }else{
                重构_窗口消息 送{};
                if(!核消息(页,发,值,送,组,回))return;
                if(送.方向!=向::发送 || 送.序号!=出.序号 || 送.关联输出!=出.身份 ||
                   送.原文!=出.原文 || 送.时间<出.时间 ||
                   (出.收件时间 && 送.时间>出.收件时间) ||
                   (实.方向==向::接收 && 送.时间>实.时间)){回.状态=判::引用冲突;return;}
                if(!核历史(送))return;
                if(实.方向==向::输出){
                    if(送.正文!=实.正文){回.状态=判::引用冲突;return;}
                    已发=发;
                    对件.emplace(std::move(送));
                }
                else if(来话联收){
                    if(出.正文!=送.正文 || (出.关联问题!=码{} && 出.表达需求!=码{})){
                        回.状态=判::引用冲突;return;
                    }
                    原据.emplace(重构_窗口消息结果::关联原据{std::move(原),std::move(送)});
                }
            }
        }
        if(来话联收){
            for(auto& 条:组.前提)来话联收->前提.push_back(std::move(条));
            if(!同根复核(*库_,*来话联收,回))return;
        }else if(!同根复核(*库_,组,回))return;
        回.回应=std::move(原据);
        回.实发身份=已发;
        回.出站对件=std::move(对件);
        回.信息.emplace(std::move(实));回.状态=判::已读;回.步骤=步::交付;
}

bool 重构_窗口消息类::核在先(const 重构_外设窗口& 页,const 重构_组成服务& 服务,const 重构_特征值类& 值,
    const 重构_窗口消息& 实,变化组& 组,答& 回,std::vector<重构_窗口消息结果::在先原据>& 候) const {
        if(实.关联输出!=码{}){回.状态=判::前提变化;return false;}
        const auto& 历=页.特征[7].值史.当前.当前值;
        const auto* 指=历 ? std::get_if<码>(&*历) : nullptr;
        if(!指){回.状态=判::材料缺失;return false;}
        auto 快=服务.类型.办消息快照(重构_非标量来源::发送消息,*指,false,false,&组);
        if(!快.信息){static_cast<答&>(回)=std::move(快);return false;}
        const auto& 集=快.信息->成员;
        if(集.size()>std::size_t(INT64_MAX) ||
           页.特征[4].值史.当前.当前值!=重构_准确值载体{std::int64_t(集.size())}){
            回.状态=判::引用冲突;return false;
        }
        // 单次核本窗实发内容多重集，不按每个候选重读整份值史。
        std::map<码,std::int64_t> 余;
        for(const auto& 项:页.特征[5].值史.历史){
            auto* 文=std::get_if<码>(&项.值);
            if(!文 || 项.次数<=0 || !余.emplace(*文,项.次数).second){回.状态=判::损坏;return false;}
        }
        for(const auto& 点:集){
            重构_窗口消息 送{};
            if(!核消息(页,点,值,送,组,回,false))return false;
            auto 位=余.find(送.原文);
            if(送.方向!=向::发送 || 位==余.end()){回.状态=判::引用冲突;return false;}
            if(!--位->second)余.erase(位);
            if(送.时间>实.时间)continue;
            重构_窗口消息 出{};
            if(!核消息(页,送.关联输出,值,出,组,回))return false;
            if(出.方向!=向::输出 || 送.序号!=出.序号 || 送.原文!=出.原文 ||
               送.正文!=出.正文 || 送.时间<出.时间 || (出.收件时间 && 送.时间>出.收件时间) ||
               (出.关联问题!=码{} && 出.表达需求!=码{})){回.状态=判::引用冲突;return false;}
            if(出.关联问题!=码{} || 出.表达需求!=码{})
                候.push_back({出.关联问题,出.身份,送.身份,出.原文,出.时间,送.时间,出.表达需求,std::move(出.正文)});
        }
        if(!余.empty()){回.状态=判::引用冲突;return false;}
        return true;
}

bool 重构_窗口消息类::核出站凭据(const 重构_外设窗口& 页,const 重构_传输凭据& 入,
    变化组& 组,答& 回) const {
    auto 拒=[&](判 因=判::引用冲突){回.状态=因;return false;};
    const auto& 证=*入.原据;
    if(证.库_!=库_ || 证.场_!=页.场景 || 证.窗_!=页.窗口 || 证.来源_!=页.来源 ||
       证.正文_!=入.正文 || 证.问题_!=入.关联问题 || 证.需求_!=入.表达需求 ||
       证.来话_!=入.答复原消息 || 证.回答_!=入.答复正式表达)return 拒();
    std::set<码> 未证{页.场景,页.窗口};
    for(auto 源:{入.关联问题,入.表达需求,入.答复原消息,入.答复正式表达})
        if(源!=码{} && !未证.insert(源).second)return 拒();
    for(auto& 项:证.保护_){
        auto* 集=std::get_if<集合要求>(&项);
        auto* 记录组=集 ? std::get_if<std::vector<记录>>(&集->预期) : nullptr;
        // 唯一性前提随原记录进入入尾组，禁止扩大基数或用投影代证。
        if(!记录组 || (集->最终唯一 && 记录组->size()>1) || 集->范围.只取身份 || !集->范围.附带键.empty())
            return 拒(判::输入非法);
        for(auto& 记:*记录组){
            if(auto* 字=std::get_if<字段关系>(&记))未证.erase(字->宿主);
            if(auto* 边=std::get_if<外部关系>(&记)){未证.erase(边->源);未证.erase(边->目标);}
        }
        组.前提.push_back(项);
    }
    if(!未证.empty())return 拒(判::材料缺失);
    return true;
}

bool 重构_窗口消息类::保存正文(重构_特征值类& 值,const 重构_传输凭据& 入,码& 正文码,重构_窗口消息结果& 回) const {
    回.保存=值.保存或取得特征值({重构_材料类型::UTF8字符串,入.正文});
    if(!回.保存->节点){回.状态=材料问题(*回.保存,回);return false;}
    正文码=*回.保存->节点;
    return true;
}

void 重构_窗口消息类::准备消息(const 重构_外设窗口& 页,const 重构_传输凭据& 入,
    重构_消息方向 方向值,码 据,码 正文码,端点& 目标,变化组& 组) const {
    const bool 收=方向值==向::接收,答复=入.答复原消息!=码{};
    目标=本片位置{组.项.size()};
    组.项.emplace_back(变化项{新节点{}});
    auto 加=[&](int i,写入内容 内容){组.项.emplace_back(变化项{新字段{目标,键_[i],std::move(内容)}});};
    加(0,端点{键_[11]});加(1,端点{键_[21]});加(2,端点{页.场景});加(3,端点{页.窗口});
    加(4,直接值{页.来源[0]});加(5,直接值{页.来源[1]});加(6,直接值{std::int64_t(方向值)});
    加(7,直接值{std::vector<std::uint64_t>{入.序号}});加(8,端点{正文码});加(9,直接值{入.时间});
    if(据!=码{})加(收 ? 12 : 13,端点{据});
    if(入.关联问题!=码{})加(14,端点{入.关联问题});
    if(入.表达需求!=码{})加(17,端点{入.表达需求});
    if(答复){加(19,端点{入.答复原消息});加(20,端点{入.答复正式表达});}
    组.项.emplace_back(变化项{新字段{键_[21],键_[10],目标}});
}

void 重构_窗口消息类::准备确认(码 据,std::int64_t 时,变化组& 组) const {
    组.项.emplace_back(变化项{新字段{据,键_[18],直接值{时}}});
}

bool 重构_窗口消息类::定位原据(const 重构_传输凭据& 入,码& 旧点,变化组& 组,答& 回) const {
    const bool 答复=入.答复原消息!=码{};
    auto 源=答复 ? 入.答复原消息 : 入.表达需求!=码{} ? 入.表达需求 : 入.关联问题;
    return 查出站(答复 ? 19 : 入.表达需求!=码{} ? 17 : 14,源,旧点,组,回);
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
void 重构_窗口消息类::核读队首(const 重构_外设窗口& 页,const 重构_组成服务& 服务,const 重构_特征值类& 值,const 重构_外设窗口& 原,变化组& 组,重构_窗口消息结果& 回) const {
        if(页.来源!=原.来源 || 页.窗口!=原.窗口 || 页.场景!=原.场景 || 页.本窗对端!=原.本窗对端){
            回.状态=判::引用冲突;return;
        }
        for(std::size_t i=0;i<页.特征.size();++i)
            if(页.特征[i].值史.当前.特征.编码!=原.特征[i].值史.当前.特征.编码){回.状态=判::前提变化;return;}
        const auto& 项=页.特征[8].值史.当前.当前值;
        const auto* 指=项 ? std::get_if<码>(&*项) : nullptr;
        if(!指 || *指==码{}){回.状态=判::材料缺失;return;}
        auto 队=服务.类型.办消息快照(重构_非标量来源::输出队列,*指,false,false,&组);
        if(!队.信息){static_cast<答&>(回)=std::move(队);return;}
        if(!核键(组,回))return;
        if(!队.信息->成员.empty()){
            重构_窗口消息 首{};
            const auto 点=队.信息->成员.front();
            if(!核消息(页,点,值,首,组,回))return;
            if(首.身份!=点 || 首.方向!=向::输出 || 首.收件时间 || 首.场景!=页.场景 ||
               首.窗口!=页.窗口 || !首.序号 || 首.正文.empty()){回.状态=判::引用冲突;return;}
            码 已送{};
            if(!定位(页,向::发送,首.序号,已送,组,回))return;
            if(已送!=码{}){回.状态=判::引用冲突;return;}
            if(!同根复核(*库_,组,回))return;
            回.信息.emplace(std::move(首));
        }else if(!同根复核(*库_,组,回))return;
        // 已读且无消息专指正式已知空。
        回.状态=判::已读;回.步骤=步::交付;
}
}

namespace 海中鱼巣 {
void 重构_窗口消息类::核办确认(const 重构_外设窗口& 页,const 重构_外设窗口& 原页,std::optional<std::int64_t> 提交时刻,变化组* 联,std::optional<本片位置>& 新,变化组& 组,重构_交互确认结果& 回) const {
        if(页.来源!=原页.来源 || 页.窗口!=原页.窗口 || 页.本窗对端!=原页.本窗对端 ||
           页.场景!=原页.场景 || 页.本窗对端==码{}){回.状态=判::引用冲突;return;}
        for(std::size_t i=0;i<页.特征.size();++i){
            if(页.特征[i].值史.当前.特征.编码!=原页.特征[i].值史.当前.特征.编码){
                回.状态=判::前提变化;return;
            }
        }
        if(!核键(组,回))return;
        读取结果 读;
        if(!取保护(*库_,读取请求{{读取项{宿主字段项{页.窗口,键_[22]}}}},读,组,回))return;
        if(读.逐项.at(0).empty()){
            if(!提交时刻){
                if(同根复核(*库_,组,回))回.状态=判::未找到;
                return;
            }
            auto* 空域=组.前提.empty() ? nullptr : std::get_if<集合要求>(&组.前提.back());
            if(!空域){回.状态=判::内部不一致;return;}
            空域->最终唯一=true;
            const 本片位置 位{组.项.size()};
            组.项.emplace_back(变化项{新节点{}});
            const 端点 点{位};
            auto 写=[&](int i,写入内容 内容){
                组.项.emplace_back(变化项{新字段{点,键_[i],std::move(内容)}});
            };
            写(23,端点{页.场景});写(24,端点{页.窗口});
            写(25,直接值{页.来源[0]});写(26,直接值{页.来源[1]});写(27,直接值{*提交时刻});
            组.项.emplace_back(变化项{新字段{页.窗口,键_[22],点}});
            if(!定键内部::准备发表(组,回))return;
            回.步骤=步::发布;
            const auto 数=组.项.size();
            if(!核发表(库_->发布({std::move(组)}),数,回))return;
            新=位;return;
        }
        auto* 字=定键内部::单字段(读.逐项[0],页.窗口,键_[22],回);
        if(!字)return;
        auto* 引=std::get_if<码>(&字->内容);
        if(!引 || *引==码{} || *引==页.窗口 || *引==页.场景 || *引==页.本窗对端){
            回.状态=判::损坏;return;
        }
        const 码 点=*引;
        读取请求 求{{读取项{目标引用项{点,键_[22]}}}};
        for(int i=23;i<=27;++i)求.项.push_back(读取项{宿主字段项{点,键_[i]}});
        if(!取保护(*库_,求,读,组,回))return;
        const auto& 行=读.逐项;
        if(!核引用(行.at(0),页.窗口,键_[22],点,回) || !核引用(行.at(1),点,键_[23],页.场景,回) ||
           !核引用(行.at(2),点,键_[24],页.窗口,回))return;
        for(int i=0;i<2;++i){
            auto* 文=条文内部::取值(行.at(3+i),点,键_[25+i],回);
            if(!文)return;
            if(*文!=直接值{页.来源[i]}){回.状态=判::引用冲突;return;}
        }
        auto* 时=条文内部::取值(行.at(5),点,键_[27],回);
        if(!时)return;
        auto* 数=std::get_if<std::int64_t>(时);
        if(!数 || *数<=0){回.状态=判::损坏;return;}
        const auto 时间=*数;
        if(!同根复核(*库_,组,回))return;
        if(联)for(auto& 项:组.前提)联->前提.emplace_back(std::move(项));
        回.信息=重构_交互确认{点,页.场景,页.窗口,页.本窗对端,时间};
        回.状态=提交时刻 ? 判::复用 : 判::已读;回.步骤=步::交付;
}
}

namespace 海中鱼巣 {
// 键 28 只记录原接收序号。内部场景限定唯一域，序号不能充作消息身份。
bool 重构_窗口消息类::核来话角色(
    const 重构_外设窗口& 页,const 重构_内窗参与& 内,std::uint64_t& 序,码& 点,bool 建,
    变化组& 组,答& 回) const {
    auto 拒=[&](判 因=判::引用冲突){回.状态=因;return false;};
    读取结果 读;
    if(!序){
        if(建 || 点==码{})return 拒(判::输入非法);
        if(!取保护(*库_,读取请求{{读取项{宿主字段项{点,键_[28]}}}},读,组,回))return false;
        auto* 值=条文内部::取值(读.逐项.at(0),点,键_[28],回);
        if(!值)return false;
        auto* 号=std::get_if<std::vector<std::uint64_t>>(值);
        if(!号 || 号->size()!=1 || !号->front())return 拒(判::损坏);
        序=号->front();
    }
    const 直接值 号{std::vector<std::uint64_t>{序}};
    读取项 域{逆查项{键_[28],字段内容{号},true},{{键_[29],字段内容{内.场景}}}};
    if(!取保护(*库_,读取请求{{域}},读,组,回))return false;
    const auto& 列=读.逐项.at(0);
    const std::array 角色{内.场景,内.窗口副本,内.本窗对端,内.自我};
    if(建){
        if(!列.empty() || 点!=码{})return 拒(判::重复);
        auto* 空=组.前提.empty() ? nullptr : std::get_if<集合要求>(&组.前提.back());
        if(!空)return 拒(判::内部不一致);
        空->最终唯一=true;
        const 端点 位{本片位置{组.项.size()}};
        组.项.emplace_back(变化项{新节点{}});
        组.项.emplace_back(变化项{新字段{位,键_[28],号}});
        for(std::size_t i=0;i<角色.size();++i)
            组.项.emplace_back(变化项{新字段{位,键_[29+i],端点{角色[i]}}});
        return true;
    }
    if(列.empty())return 拒(判::材料缺失);
    if(列.size()!=1)return 拒(判::重复);
    auto* 字=列.front().全项 ? std::get_if<字段关系>(&*列.front().全项) : nullptr;
    if(!字 || 字->编码!=列.front().编码 || 字->键!=键_[28] || 字->内容!=字段内容{号} ||
       字->宿主==码{} || (点!=码{} && 点!=字->宿主))return 拒();
    点=字->宿主;
    读取请求 求;
    for(int i=28;i<=32;++i)求.项.emplace_back(读取项{宿主字段项{点,键_[i]}});
    if(!取保护(*库_,求,读,组,回))return false;
    auto* 数=条文内部::取值(读.逐项.at(0),点,键_[28],回);
    if(!数)return false;
    if(*数!=号)return 拒();
    for(std::size_t i=0;i<角色.size();++i)
        if(!核引用(读.逐项.at(i+1),点,键_[29+i],角色[i],回))return false;
    return true;
}
}
