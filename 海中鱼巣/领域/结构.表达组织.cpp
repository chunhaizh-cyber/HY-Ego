#include "结构.表达组织.h"
#include "结构.特征.h"

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
namespace {
constexpr std::array<const char*,44> 组织键{类型标记,
    "HY-Ego/7232/表达组织类型/v1",
    "HY-Ego/7232/表达组织标识/v1",
    "HY-Ego/7232/表达组织来源/v1",
    "HY-Ego/7232/表达组织行/v1",
    "HY-Ego/7232/表达组织句型/v1",
    "HY-Ego/7232/表达组织目标域/v1",
    "HY-Ego/7232/表达组织取值关系/v1",
    "HY-Ego/7232/表达组织用途/v1",
    "HY-Ego/7232/表达组织对象/v1",
    "HY-Ego/7232/表达组织条件/v1",
    "HY-Ego/7232/表达组织缺材/v1",
    "HY-Ego/7232/表达组织招呼/v1",
    "HY-Ego/7232/表达组织取材1算子/v1",
    "HY-Ego/7232/表达组织取材1参数/v1",
    "HY-Ego/7232/表达组织取材1主体/v1",
    "HY-Ego/7232/表达组织取材1字段/v1",
    "HY-Ego/7232/表达组织取材2算子/v1",
    "HY-Ego/7232/表达组织取材2参数/v1",
    "HY-Ego/7232/表达组织取材2主体/v1",
    "HY-Ego/7232/表达组织取材2字段/v1",
    "HY-Ego/7232/表达组织取材3算子/v1",
    "HY-Ego/7232/表达组织取材3参数/v1",
    "HY-Ego/7232/表达组织取材3主体/v1",
    "HY-Ego/7232/表达组织取材3字段/v1",
    "HY-Ego/7232/表达组织对应1/v1",
    "HY-Ego/7232/表达组织对应2/v1",
    "HY-Ego/7232/表达组织对应3/v1",
    "HY-Ego/7232/表达组织对应4/v1",
    "HY-Ego/7232/表达组织对应5/v1",
    "HY-Ego/7232/表达组织零槽文面1/v1",
    "HY-Ego/7232/表达组织零槽文面2/v1",
    "HY-Ego/7232/表达组织零槽文面3/v1",
    "HY-Ego/7232/表达组织零槽文面4/v1",
    "HY-Ego/7232/表达组织零槽文面5/v1",
    "HY-Ego/7232/表达组织零槽文面6/v1",
    "HY-Ego/7232/表达组织零槽文面7/v1",
    "HY-Ego/7232/表达组织零槽文面8/v1",
    "HY-Ego/7232/表达组织零槽文面9/v1",
    "HY-Ego/7232/表达组织零槽文面10/v1",
    "HY-Ego/7232/表达组织零槽文面11/v1",
    "HY-Ego/7232/表达组织零槽文面12/v1",
    "HY-Ego/7232/表达组织零槽文面13/v1",
    "HY-Ego/7232/表达组织零槽文面14/v1"};
template<class T,class F> bool 逐列(T& d,F f){
    size_t i=8;
    for(auto* p:{&d.用途,&d.对象,&d.条件,&d.缺材,&d.招呼})if(!f(i++,*p))return false;
    for(auto& 步:d.取材)for(auto* p:{&步.算子,&步.参数,&步.主体,&步.字段})if(!f(i++,*p))return false;
    for(auto& 角:d.对应)if(!f(i++,角))return false;
    for(auto& 文:d.零槽文面)if(!f(i++,文))return false;
    return i==组织键.size();
}
bool 核组织(const 重构_组织定义& d,const 重构_句型定义* 句){
    if(d.标识.empty() || d.行<=0 || d.缺材!="必需不足")return false;
    const bool 期=句 && 句->基元=="统一期望取值问";
    if((d.目标域!=稳定码{})!=期 || (d.取值关系!=稳定码{})!=期)return false;
    size_t n=0;
    for(auto& 文:d.零槽文面){
        if(文.empty())break;
        for(size_t i=0;i<n;++i)if(d.零槽文面[i]==文)return false;
        ++n;
    }
    for(auto i=n;i<d.零槽文面.size();++i)if(!d.零槽文面[i].empty())return false;
    if(!句)return n>0 && d.用途=="招呼" && d.对象=="招呼对象" && d.条件.empty() &&
        (d.招呼=="发起" || d.招呼=="维持" || d.招呼=="结束") &&
        d.取材==decltype(d.取材){} && d.对应==decltype(d.对应){};
    if(n || !d.招呼.empty() || !句->取材())return false;
    const bool 陈=句->目的=="陈述",通=d.对象=="正式信息字段";
    if(d.用途!=(陈 ? "陈述" : "疑问") || d.条件!=(陈 ? "" : 通 ? "正式字段内容状态" : "需求字段内容状态") ||
        d.对象!=(陈 ? "外部服务结果":句->基元=="需要" ? "需求目标栏" : 通 && 句->基元=="特征值" ? "正式信息字段" : "需求字段"))return false;
    using 步骤=重构_组织定义::步骤;
    std::array<步骤,3> 步组{};
    std::array<std::string,5> 角{};
    auto 绑=[&](size_t i,const char* 角色){步组[i]={"绑定角色",角色};};
    if(陈){绑(0,"说话者");绑(1,"需求D");角={"说话者","需求D"};}
    else if(期){
        绑(0,"问题主体");绑(1,"正式信息");绑(2,"字段值域概念");
        角={"说话者","受话者","正式信息","字段值域概念","字段值域概念"};
    }else if(句->基元=="需要"){
        绑(0,"问题主体");步组[1]={"读先天概念","存在根"};
        角={"说话者","受话者","问题主体","目标存在范围"};
    }else{
        const auto* 主=通 ? "正式信息" : "需求D";
        绑(0,主);绑(1,"字段特征类型");
        步组[2]={"读具名字段",通 ? "正式字段值域概念" : "需求字段值域概念",主,"字段特征类型"};
        角={"说话者","受话者",主,"字段特征类型","字段值域概念"};
    }
    return 角==d.对应 && 步组==d.取材;
}
}
答 重构_表达组织类::初始化(重构_引导方式 式) noexcept {
    就绪_=false;
    return 受理<答>([&](答& 回){
        首建_=式==重构_引导方式::受控首建;
        if(!句_.就绪_ || (首建_ && !句_.首建_)){回.状态=判::未初始化;return;}
        就绪_=初始化键(句_.语言_.库_,式,组织键,键_,回,{},std::array<size_t,1>{2});
    });
}
重构_组织结果 重构_表达组织类::办(std::string_view 名,稳定码 本,const 重构_组织定义* 入) const noexcept {
    return 受理<重构_组织结果>([&](重构_组织结果& 回){
        if(!就绪_ || !句_.就绪_){回.状态=判::未初始化;return;}
        auto& 库=句_.语言_.库_;
        读取请求 求;
        读取结果 读;
        变化组 组;
        auto 范围=[&](std::string_view id){
            求.项={编号范围(键_[2],id,{{键_[0],字段内容{键_[1]}}})};
            return 取保护(库,求,读,组,回);
        };
        const bool 点=本!=稳定码{};
        if(!点){
            if(名.empty()){回.状态=判::输入非法;return;}
            if(!范围(名))return;
            if(!读.逐项[0].empty()){
                本=核编号(读.逐项[0],键_[2],名,回);
                if(本==稳定码{})return;
            }else if(!入 || !首建_){回.状态=判::未找到;return;}
        }
        const bool 建=本==稳定码{};
        重构_组织定义 d;
        if(建){
            d=*入;
            std::get<集合要求>(组.前提.front()).最终唯一=true;
        }else{
            求.项={读取项{宿主字段项{本,键_[0]}}};
            for(size_t i=2;i<键_.size();++i)求.项.push_back(读取项{宿主字段项{本,键_[i]}});
            if(!取保护(库,求,读,组,回))return;
            if(读.逐项[0].empty()){回.状态=点 ? 判::未找到 : 判::前提变化;return;}
            if(!核引用(读.逐项[0],本,键_[0],键_[1],回))return;
            auto 取列=[&]<class T>(size_t i,T& 出){
                if(读.逐项[i-1].empty() && i>=5)return true;
                auto* 值=条文内部::取值(读.逐项[i-1],本,键_[i],回);
                if(!值)return false;
                auto* 指=std::get_if<T>(值);
                if(!指){回.状态=判::损坏;return false;}
                if constexpr(std::is_same_v<T,std::string>)if(指->empty()){回.状态=判::损坏;return false;}
                出=*指;
                return true;
            };
            if(!取列(2,d.标识) || !取列(4,d.行) || !逐列(d,取列))return;
            size_t i=3;
            for(auto* 出:{&d.来源,&d.句型,&d.目标域,&d.取值关系}){
                auto k=i++;if(i==4)++i;
                if(k!=3 && 读.逐项[k-1].empty())continue;
                auto* 字=特征结构内部::单字段(读.逐项[k-1],本,键_[k],回);
                if(!字)return;
                auto* 码=std::get_if<稳定码>(&字->内容);
                if(!码 || *码==稳定码{}){回.状态=判::损坏;return;}
                *出=*码;
            }
            if(点){
                if(!范围(d.标识))return;
                auto 唯=核编号(读.逐项[0],键_[2],d.标识,回);
                if(唯==稳定码{})return;
                if(唯!=本){回.状态=判::前提变化;return;}
            }else if(d.标识!=名){回.状态=判::前提变化;return;}
        }
        auto& 材=句_.语言_.材料_.键_;
        auto 据=[&](稳定码 源,std::string_view 摘){
            求.项={读取项{宿主字段项{源,键_[0]}},读取项{宿主字段项{源,材[7]}}};
            if(!取保护(库,求,读,组,回) || !核引用(读.逐项[0],源,键_[0],材[2],回))return false;
            auto* 值=条文内部::取值(读.逐项[1],源,材[7],回);
            if(!值)return false;
            auto* 串=std::get_if<std::string>(值);
            if(!串 || *串!=摘){回.状态=判::损坏;return false;}
            return true;
        };
        if(!据(d.来源,"01266AC581A87DB1B194C95BC5F523EFB56800112B339077D5C3A6A3358E3E5B"))return;
        重构_句型结果 句;
        if(d.句型!=稳定码{}){
            句=句_.处理({},{d.句型},nullptr,&组);
            if(!句.信息){static_cast<答&>(回)=std::move(句);return;}
            if(!据(句.信息->原文.编码,"262FC593E475F890F48F40C67623084EDBE7FAC4CEE1E08A98C28A754E48CAD3"))return;
        }
        if(!核组织(d,句.信息 ? &句.信息->定义 : nullptr)){回.状态=建 ? 判::输入非法 : 判::损坏;return;}
        if(d.目标域!=稳定码{}){
            auto 图=图_.读取根目标定义();
            if(图.状态!=判::已读){static_cast<答&>(回)=std::move(图);return;}
            if(图.定义.at(1008).身份!=d.目标域){回.状态=判::引用冲突;return;}
            for(auto& 条:图.保护.前提)组.前提.emplace_back(std::move(条));
            auto 关=句_.关系_.基础(句_.主_,重构_关系概念类::当前取值组().front(),false,重构_关系定义身份{d.取值关系},&组);
            if(!关.信息){static_cast<答&>(回)=std::move(关);return;}
        }
        if(入 && d!=*入){回.状态=判::引用冲突;return;}
        if(建){
            组.项.push_back(变化项{新节点{}});
            auto 加=[&](size_t i,写入内容 值){组.项.push_back(变化项{新字段{本片位置{0},键_[i],std::move(值)}});};
            加(0,端点{键_[1]});加(2,直接值{d.标识});加(3,端点{d.来源});加(4,直接值{d.行});
            if(d.句型!=稳定码{})加(5,端点{d.句型});
            if(d.目标域!=稳定码{}){加(6,端点{d.目标域});加(7,端点{d.取值关系});}
            逐列(d,[&](size_t i,const auto& 文){if(!文.empty())加(i,直接值{文});return true;});
            auto 数=组.项.size();
            if(!准备发表(组,回))return;
            回.步骤=步::发布;
            if(!核发表(库.发布({std::move(组)}),数,回))return;
            auto 验=按码读取(回.发表->映射[0].编码);
            回.底座=std::move(验.底座);
            if(!验.信息 || *验.信息!=d){失败(回,验.信息 ? 判::前提变化:验.状态);return;}
            本=验.身份;
        }else if(!同根复核(库,组,回))return;
        回.信息=std::move(d);回.身份=本;
        回.状态=建 ? 判::新建 : 入 ? 判::复用 : 判::已读;
        回.步骤=步::交付;
    });
}
}