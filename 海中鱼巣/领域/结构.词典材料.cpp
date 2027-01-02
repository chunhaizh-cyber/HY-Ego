#include "结构.词典材料.h"
#include "结构.场景.h"
#include <map>
#include <set>
namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
namespace {
constexpr std::array<const char*,31> 名{类型标记,
    "HY-Ego/DICT-QUERY-MATERIAL/内部/技术根/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/组织/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/材料/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/内部义项/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/所属场景/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/来源存在/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/词条语言/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/释义语言/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/合同/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/原词面/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/查询词面/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/语种/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/批次/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/原包/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/外设场景/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/查询记录/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/外设消息/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/正文/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/记录键/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/词头语种/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/词面/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/义项键/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/例句原文/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/例句汉译/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/读音/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/来源页/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/来源版本/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/许可/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/署名/v1",
    "HY-Ego/DICT-QUERY-MATERIAL/内部/来源定位/v1"};
bool 拒(答& 回,判 因=判::损坏){回.状态=因;return false;}
bool 写码(稳定码 本,std::string& 文,答& 回){
    if(本==稳定码{})return 拒(回,判::输入非法);
    auto 转=本.转十进制();
    if(auto* 错=std::get_if<结论>(&转))return 拒(回,映射失败(*错));
    文=std::get<std::string>(std::move(转));return true;
}
bool 读码(const std::string& 文,稳定码& 本,答& 回){
    auto 转=稳定码::解析十进制(文);
    if(auto* 错=std::get_if<结论>(&转))return 拒(回,映射失败(*错)==判::资源失败 ? 判::资源失败 : 判::损坏);
    本=std::get<稳定码>(转);return 本!=稳定码{} || 拒(回);
}
bool 核父(const std::vector<命中>& 行,稳定码 子,稳定码& 父,std::int64_t 序,答& 回){
    auto* 边=行.size()==1 && 行[0].全项 ? std::get_if<外部关系>(&*行[0].全项) : nullptr;
    if(!边 || 边->目标!=子 || 边->源==稳定码{} || 边->源==子 || 边->角色!=序)return 拒(回);
    父=边->源;return true;
}
bool 完整(const 重构_内部词典材料& 实){
    if(实.组织==稳定码{} || 实.来源==稳定码{} || 实.词条语言==稳定码{} || 实.释义语言==稳定码{} ||
       实.合同==稳定码{} || 实.外设场景==稳定码{} || 实.查询记录==稳定码{} || 实.原词面.empty() ||
       实.查询词面.empty() || 实.语种.empty() || 实.批次.empty() || 实.原包.empty() || 实.义项.empty())return false;
    std::set<稳定码> 已见;
    for(const auto& 行 : 实.义项)if(行.正文==稳定码{} || 行.外设消息==稳定码{} ||
        !已见.insert(行.外设消息).second || 行.内容.词头语种!=实.语种 || 行.内容.词面!=实.查询词面)return false;
    return true;
}
}
重构_结构回执 重构_词典材料类::初始化(新_基础数据集& 库,重构_引导方式 式) noexcept {
    库_=nullptr;
    return 受理<答>([&](答& 回){
        constexpr std::array<std::size_t,1> 有序{16};
        if(初始化键(库,式,名,键_,回,{},有序))库_=&库;
    });
}
bool 重构_词典材料类::核键(组& 联,答& 回) const {
    if(!库_)return 拒(回,判::未初始化);
    读取请求 求;for(auto 文 : 名)求.项.push_back(标记项(文));
    读取结果 果;if(!取保护(*库_,求,果,联,回))return false;
    for(std::size_t i=0;i<名.size();++i)if(!正确标记(果.逐项.at(i),名[i],键_[i],回))return false;
    return true;
}
bool 重构_词典材料类::查组织(码 场,码& O,组& 联,答& 回) const {
    读取结果 果;
    if(!取保护(*库_,读取请求{{读取项{目标引用项{场,键_[5]}}}},果,联,回))return false;
    const auto& 行=果.逐项.at(0);
    if(行.empty()){O={};return true;}
    auto* 字=行.size()==1 && 行[0].全项 ? std::get_if<字段关系>(&*行[0].全项) : nullptr;
    if(!字 || 字->内容!=字段内容{场})return 拒(回);
    O=字->宿主;
    读取请求 求{{读取项{宿主字段项{O,键_[0]}},读取项{宿主字段项{O,键_[5]}},读取项{邻接项{O,方向::入向,边类::父子}}}};
    if(!取保护(*库_,求,果,联,回))return false;
    码 父{};
    return 核引用(果.逐项.at(0),O,键_[0],键_[2],回) && 核引用(果.逐项.at(1),O,键_[5],场,回)
        && 核父(果.逐项.at(2),O,父,0,回) && (父==键_[1] || 拒(回));
}
重构_结构回执 重构_词典材料类::核交组织(const 重构_世界根信息& 世界,重构_引导方式 式,码& 交付) const noexcept {
    交付={};
    return 受理<答>([&](答& 回){
        组 联;码 O{};const auto 场=世界.场景.编码;
        if(场==码{}){拒(回,判::输入非法);return;}
        if(!核键(联,回)||!查组织(场,O,联,回))return;
        if(O==码{}){
            if(式!=重构_引导方式::受控首建){拒(回,判::材料缺失);return;}
            std::get<集合要求>(联.前提.back()).最终唯一=true;
            联.项.push_back(变化项{新节点{端点{键_[1]},0}});
            联.项.push_back(变化项{新字段{本片位置{0},键_[0],端点{键_[2]}}});
            联.项.push_back(变化项{新字段{本片位置{0},键_[5],端点{场}}});
            if(!核发表(库_->发布({std::move(联)}),3,回))return;
            联={};
            if(!核键(联,回)||!查组织(场,O,联,回))return;
            if(O!=回.发表->映射.at(0).编码){拒(回);return;}
        }
        if(!同根复核(*库_,联,回))return;
        交付=O;回.状态=判::就绪;回.步骤=步::交付;
    });
}
bool 重构_词典材料类::定位(码 O,码 C,码 R,码& Q,组& 联,答& 回) const {
    std::string 场,录;
    if(!写码(C,场,回)||!写码(R,录,回))return false;
    const auto 查=编号范围(键_[16],录,{{键_[15],字段内容{直接值{场}}}});
    读取结果 果;
    if(!取保护(*库_,读取请求{{查}},果,联,回))return false;
    Q={};
    // 键域只取同 C/R 的实有候选，O 由真实父边限定；模拟复制与原件不互相排斥。
    for(const auto& 命 : 果.逐项.at(0)){
        const auto 点=核编号({命},键_[16],录,回);
        if(点==码{})return false;
        读取结果 属;
        if(!取保护(*库_,读取请求{{读取项{邻接项{点,方向::入向,边类::父子}}}},属,联,回))return false;
        码 父{};
        if(!核父(属.逐项.at(0),点,父,0,回))return false;
        if(父!=O)continue;
        if(Q!=码{})return 拒(回,判::重复);
        Q=点;
    }
    return true;
}
bool 重构_词典材料类::读(码 Q,重构_内部词典材料& 出,组& 联,答& 回,std::vector<按码项>* 退出) const {
    if(Q==码{})return 拒(回,判::输入非法);
    if(!核键(联,回))return false;
    重构_内部词典材料 实{};
    实.身份=Q;
    std::map<std::int64_t,码> 序;
    auto 取点=[&](码 点,std::int64_t 位){
        const std::size_t 起=位 ? 17 : 6,止=位 ? 30 : 16;
        读取请求 求{{读取项{宿主字段项{点,键_[0]}},读取项{邻接项{点,方向::入向,边类::父子}},
            读取项{邻接项{点,方向::出向,边类::父子}}}};
        for(auto i=起;i<=止;++i)求.项.push_back(读取项{宿主字段项{点,键_[i]}});
        读取结果 果;
        if(!取保护(*库_,求,果,联,回))return false;
        const auto& 行=果.逐项;
        if(!位 && 行.at(0).empty())return 拒(回,判::未找到);
        if(!核引用(行.at(0),点,键_[0],键_[位 ? 4 : 3],回))return false;
        码 父{};
        if(!核父(行.at(1),点,父,位,回))return false;
        if(位){
            if(父!=Q || !行.at(2).empty())return 拒(回);
        }else{
            实.组织=父;
            std::set<码> 已见{Q,父};
            for(const auto& 项 : 行.at(2)){
                auto* 边=项.全项 ? std::get_if<外部关系>(&*项.全项) : nullptr;
                if(!边 || 边->源!=Q || 边->角色<1 || 边->目标==码{} ||
                  !已见.insert(边->目标).second || !序.emplace(边->角色,边->目标).second)return 拒(回);
            }
        }
        std::array<const 字段关系*,31> 栏{};
        for(auto i=起;i<=止;++i)if(!(栏[i]=单字段(行.at(3+i-起),点,键_[i],回)))return false;
        if(退出){
            const auto* 型=单字段(行.at(0),点,键_[0],回);
            if(!型)return false;
            退出->push_back({种类::字段,型->编码});
            for(auto i=起;i<=止;++i)退出->push_back({种类::字段,栏[i]->编码});
            退出->push_back({种类::边,std::get<外部关系>(*行.at(1).front().全项).编码});
            退出->push_back({种类::节点,点});
        }
        auto 引=[&](int i,码& 到){
            auto* 值=std::get_if<码>(&栏[i]->内容);
            if(!值 || *值==码{})return 拒(回);
            到=*值;return true;
        };
        auto 文=[&](int i,std::string& 到){
            auto* 值=std::get_if<直接值>(&栏[i]->内容);
            auto* 字=值 ? std::get_if<std::string>(值) : nullptr;
            if(!字)return 拒(回);
            到=*字;return true;
        };
        auto 号=[&](int i,码& 到){std::string 原;return 文(i,原)&&读码(原,到,回);};
        if(!位)return 引(6,实.来源)&&引(7,实.词条语言)&&引(8,实.释义语言)&&引(9,实.合同)&&
            文(10,实.原词面)&&文(11,实.查询词面)&&文(12,实.语种)&&文(13,实.批次)&&文(14,实.原包)&&
            号(15,实.外设场景)&&号(16,实.查询记录);
        auto& 项=实.义项.emplace_back();项.身份=点;
        if(!号(17,项.外设消息)||!引(18,项.正文))return false;
        for(int i=0;i<12;++i)if(!文(i+19,项.内容.*词典原栏[i]))return false;
        return true;
    };
    if(!取点(Q,0))return false;
    for(const auto& [位,点] : 序){
        if(位-1!=static_cast<std::int64_t>(实.义项.size()))return 拒(回);
        if(!取点(点,位))return false;
    }
    if(!完整(实))return 拒(回);
    读取结果 属;
    if(!取保护(*库_,读取请求{{读取项{宿主字段项{实.组织,键_[5]}}}},属,联,回))return false;
    auto* 字=单字段(属.逐项.at(0),实.组织,键_[5],回);
    if(!字)return false;
    auto* 场=std::get_if<码>(&字->内容);
    if(!场 || *场==码{})return 拒(回);
    码 O{},同{};
    if(!查组织(*场,O,联,回)||!定位(实.组织,实.外设场景,实.查询记录,同,联,回))return false;
    if(O!=实.组织 || 同!=Q)return 拒(回,判::引用冲突);
    出=std::move(实);return true;
}
// 模拟所有者先核本样例的本地语言场景；此处不代删本地 N/F、语言、正文或外设记录。
bool 重构_词典材料类::准备组织退出(码 场,码 O,组& 联,答& 回) const {
    if(场==码{} || O==码{})return 拒(回,判::输入非法);
    码 实{};
    if(!核键(联,回)||!查组织(场,实,联,回))return false;
    if(实!=O)return 拒(回,判::引用冲突);
    读取结果 果;
    if(!取保护(*库_,读取请求{{读取项{宿主字段项{O,键_[0]}},读取项{宿主字段项{O,键_[5]}},
        读取项{邻接项{O,方向::入向,边类::父子}},读取项{邻接项{O,方向::出向,边类::父子}}}},果,联,回))return false;
    const auto& 行=果.逐项;
    std::vector<按码项> 退;
    for(auto i : {0,1}){
        const auto* 字=单字段(行.at(i),O,键_[i ? 5 : 0],回);
        if(!字 || 字->内容!=字段内容{i ? 场 : 键_[2]})return 拒(回);
        退.push_back({种类::字段,字->编码});
    }
    码 父{};
    if(!核父(行.at(2),O,父,0,回)||父!=键_[1])return 拒(回);
    退.push_back({种类::边,std::get<外部关系>(*行.at(2).front().全项).编码});
    std::set<码> 已见{O};
    for(const auto& 项 : 行.at(3)){
        auto* 边=项.全项 ? std::get_if<外部关系>(&*项.全项) : nullptr;
        if(!边 || 边->角色!=0 || 边->源!=O || !已见.insert(边->目标).second)return 拒(回);
        重构_内部词典材料 Q;
        if(!读(边->目标,Q,联,回,&退))return false;
        if(Q.组织!=O)return 拒(回,判::引用冲突);
    }
    退.push_back({种类::节点,O});
    for(auto 类 : {种类::字段,种类::边,种类::节点})
        for(const auto& 点 : 退)if(点.类别==类)联.项.push_back(变化项{删除项{点}});
    return true;
}
bool 重构_词典材料类::准备(const 重构_内部词典材料& 实,组& 联,端点& Q,答& 回) const {
    if(!完整(实)||实.身份!=码{}||实.义项.size()>static_cast<std::size_t>(INT64_MAX))return 拒(回,判::输入非法);
    码 同{};
    if(!核键(联,回)||!定位(实.组织,实.外设场景,实.查询记录,同,联,回))return false;
    if(同!=码{})return 拒(回,判::重复);
    std::string C,R;
    if(!写码(实.外设场景,C,回)||!写码(实.查询记录,R,回))return false;
    本片位置 槽{联.项.size()};
    Q=槽;
    联.项.push_back(变化项{新节点{端点{实.组织},0}});
    auto 加=[&](int i,写入内容 值){联.项.push_back(变化项{新字段{槽,键_[i],std::move(值)}});};
    加(0,端点{键_[3]});加(6,端点{实.来源});加(7,端点{实.词条语言});加(8,端点{实.释义语言});加(9,端点{实.合同});
    加(10,直接值{实.原词面});加(11,直接值{实.查询词面});加(12,直接值{实.语种});加(13,直接值{实.批次});
    加(14,直接值{实.原包});加(15,直接值{C});加(16,直接值{R});
    std::int64_t i=0;
    for(const auto& 项 : 实.义项){
        if(项.身份!=码{} || 项.内容.汉语释义.empty())return 拒(回,判::输入非法);
        std::string M;if(!写码(项.外设消息,M,回))return false;
        槽=本片位置{联.项.size()};
        联.项.push_back(变化项{新节点{Q,++i}});
        加(0,端点{键_[4]});加(17,直接值{M});加(18,端点{项.正文});
        for(int j=0;j<12;++j)加(j+19,直接值{项.内容.*词典原栏[j]});
    }
    return true;
}
}
