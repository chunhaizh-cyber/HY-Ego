#include "初始化.表达组织知识.h"
#include "../核心/日志系统.h"
#include <sstream>
#include <stdexcept>

// 新库仅在首建时解码已核原件。运行期由语言所有者按原身份取材。
namespace 海中鱼巣 {
namespace {
constexpr std::array<std::string_view,8> 开门组织{
    "询问需求字段","打招呼","维持招呼","结束招呼","询问期望取值","询问需求目标栏","原服务当前能力陈述","询问正式信息字段"};
constexpr std::array<std::string_view,4> 取材句型{
    "SC-信息取值-填项","SC-期望特征取值-填项","SC-持有者所需存在-填项","SC-任务-服务反馈"};
using 词行=std::vector<std::string>;
词行 拆行(std::string 行){
    if(行.starts_with("\xEF\xBB\xBF"))行.erase(0,3);
    std::istringstream 流(行);
    词行 词;
    for(std::string t;流>>t;)词.emplace_back(std::move(t));
    return 词;
}
bool 签句(const 重构_条文& 文,std::vector<重构_句型记录>& 项){
    std::istringstream 流(文.原文);
    std::int64_t 号=0;
    std::optional<重构_句型记录> 当前;
    size_t 数=0,次数=0;
    for(std::string 行;std::getline(流,行);){
        ++号;
        if(!当前 && 行.find("含义网模式 SC-")==std::string::npos)continue;
        auto t=拆行(std::move(行));
        if(t.empty())continue;
        if(!当前){
            if(t.size()!=6 || t[0]!="含义网模式" || std::find(取材句型.begin(),取材句型.end(),t[1])==取材句型.end())continue;
            auto& r=当前.emplace();
            r.行=号;r.原文=文.身份;r.版本=t[3];数=0;
            r.定义.标识=t[1];r.定义.种类=t[4];r.定义.目的=t[5];
            if(t[3]=="统一期望取值问-v1")r.定义.基元="统一期望取值问";
            continue;
        }
        auto& d=当前->定义;
        if(t[0]=="句型基元"){
            if(t.size()<4 || !d.基元.empty())return false;
            d.基元=t[1];
        }else if(t[0]=="网角色"){
            if(t.size()!=6 || 数>=5)return false;
            auto& 角=数<2?d.位置[数]:d.后续.emplace_back();
            角={t[1],t[2],t[3],t[4],t[5]};++数;
        }else if(t[0]=="结束含义网模式"){
            if(!d.合法() || !d.取材())return false;
            auto it=std::find_if(项.begin(),项.end(),[&](auto& x){return x.定义.标识==d.标识;});
            if(it==项.end())项.push_back(std::move(*当前));
            else if(it->定义!=d || it->版本!=当前->版本)return false;
            当前.reset();++次数;
        }
    }
    return !当前 && 次数==6 && 项.size()==4;
}
bool 签组织(const 重构_条文& 文,const std::vector<重构_句型记录>& 句,基础数据::稳定码 域,
    基础数据::稳定码 关系,std::array<重构_组织定义,8>& 组){
    std::istringstream 流(文.原文);
    std::int64_t 号=0;
    size_t i=0,n=0;
    bool 在内=false,顶=false;
    for(std::string 行;std::getline(流,行);){
        ++号;
        auto t=拆行(std::move(行));
        if(t.empty() || (!在内 && t[0]=="促进"))continue;
        if(i>=组.size())return false;
        auto& d=组[i];
        if(!在内){
            if(t.size()!=2 || t[0]!="组织" || t[1]!=开门组织[i])return false;
            在内=true;顶=false;n=0;
            d.行=号;d.来源=文.身份.编码;d.标识=t[1];
        }else if(t[0]=="适用" && t.size()==3 && d.用途.empty()){
            d.用途=t[1];d.对象=t[2];
        }else if(t[0]=="条件" && t.size()==4 && t[2]=="等于" && t[3]=="当前未知" && d.条件.empty()){
            d.条件=t[1];
        }else if(t[0]=="取材" && (t.size()==4 || t.size()==6) && n<3 && t[1]==std::to_string(n+1)){
            auto& 步=d.取材[n++];步.算子=t[2];步.参数=t[3];
            if(t.size()==6){步.主体=t[4];步.字段=t[5];}
        }else if(t==词行{"模板","顶层","招呼","内容","1"} && !顶)顶=true;
        else if(t.size()==4 && t[0]=="模板" && t[1]=="1" && t[2]=="招呼" && t[3].starts_with("种类=") && 顶 && d.招呼.empty())
            d.招呼=t[3].substr(std::string_view("种类=").size());
        else if(t[0]=="零槽文面" && t.size()>1 && t.size()<=15 && !d.招呼.empty() && d.零槽文面[0].empty())
            std::copy(t.begin()+1,t.end(),d.零槽文面.begin());
        else if(t==词行{"关系字段","目标域"} && d.目标域==基础数据::稳定码{}){d.目标域=域;d.取值关系=关系;}
        else if(t[0]=="句型" && t.size()>=4 && d.句型==基础数据::稳定码{}){
            auto it=std::find_if(句.begin(),句.end(),[&](auto& x){return x.定义.标识==t[1];});
            if(it==句.end() || t.size()!=6+it->定义.后续.size()*2)return false;
            d.句型=it->身份.编码;
            for(size_t j=0;j<2+it->定义.后续.size();++j){
                auto& 角=j<2?it->定义.位置[j]:it->定义.后续[j-2];
                if(t[2+j*2]!=角.局部)return false;
                d.对应[j]=t[3+j*2];
            }
        }else if(t==词行{"缺材","必需不足"} && d.缺材.empty())d.缺材=t[1];
        else if(t==词行{"结束"} && !d.缺材.empty() && 顶==!d.招呼.empty()){在内=false;++i;}
        else return false;
    }
    return !在内 && i==组.size();
}
}
重构_组织批 重构_表达初始化::首建(重构_表达组织类& 组织,重构_不可变材料类& 材料,
    重构_材料身份 语言原文,std::string_view 文) noexcept {
    using namespace 定键内部;
    return 受理<重构_组织批>([&](重构_组织批& 回){
        auto& 句=组织.句_;
        回.状态=判::输入非法;
        if(!组织.就绪_ || !组织.首建_ || &句.语言_.材料_!=&材料)return;
        auto 语=材料.获取材料(语言原文);
        if(!语.信息){static_cast<答&>(回)=std::move(语);return;}
        if(语.信息->摘要!="262FC593E475F890F48F40C67623084EDBE7FAC4CEE1E08A98C28A754E48CAD3" ||
            语.信息->来源.文档!="最小语言知识种子")return;
        auto 源=材料.登记接入原文({"表达组织知识种子","99a0748ceed6159bb8d845f8a1a4844b1679b3f2",
            "01266AC581A87DB1B194C95BC5F523EFB56800112B339077D5C3A6A3358E3E5B",3276,文});
        if(!源.信息){static_cast<答&>(回)=std::move(源);return;}
        重构_句型组 组;
        组.归属_=&句.语言_;
        if(!签句(*语.信息,组.项_))return;
        auto 图=组织.图_.读取根目标定义();
        if(图.状态!=判::已读){static_cast<答&>(回)=std::move(图);return;}
        auto 关=句.关系_.按编号读取定义(句.主_,"C030-1");
        if(!关.信息){static_cast<答&>(回)=std::move(关);return;}
        for(size_t i=0;i<组.项_.size();++i){
            auto r=句.登记(组,i);
            if(!r.信息){static_cast<答&>(回)=std::move(r);return;}
            auto& 原=组.项_[i];
            if(r.信息->行!=原.行 || r.信息->版本!=原.版本 || r.信息->原文.编码!=原.原文.编码){回.状态=判::引用冲突;return;}
            原.身份=r.信息->身份;
        }
        std::array<重构_组织定义,8> 项{};
        if(!签组织(*源.信息,组.项_,图.定义.at(1008).身份,关.信息->身份.编码,项))return;
        for(auto& d:项){
            auto r=组织.办(d.标识,{},&d);
            if(!r.信息){static_cast<答&>(回)=std::move(r);return;}
            回.身份[回.完成数++]=r.身份;
        }
        回.状态=判::就绪;回.步骤=步::交付;
    });
}
重构_组织批 重构_表达初始化::恢复(const 重构_表达组织类& 组织) noexcept {
    using namespace 定键内部;
    return 受理<重构_组织批>([&](重构_组织批& 回){
        if(!组织.就绪_ || 组织.首建_){回.状态=判::未初始化;return;}
        for(auto 名:开门组织){
            auto r=组织.按标识读取(名);
            if(!r.信息){static_cast<答&>(回)=std::move(r);return;}
            回.身份[回.完成数++]=r.身份;
        }
        回.状态=判::已读;回.步骤=步::交付;
    });
}
}
