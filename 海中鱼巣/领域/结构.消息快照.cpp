#include "结构.消息快照.h"
#include "结构.概念.h"
#include "结构.特征概念.h"
#include "结构.不可变材料.h"
#include "结构.词条.h"
#include <algorithm>
#include <set>

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
namespace {
using 源类 = 重构_非标量来源;
constexpr std::array 消息标记{
    "HY-Ego/7160/消息快照/v1", "HY-Ego/7160/空消息快照所属类型/v1",
    "HY-Ego/7160/非空消息快照所属类型/v1", "HY-Ego/7160/消息快照基数/v1",
    "HY-Ego/7160/消息历史成员/v1", "HY-Ego/7160/消息队列槽成员/v1", "HY-Ego/7160/完整材料有限域成员/v1"
};
const 字段关系* 引用行(const 命中& 行,稳定码 键) {
    auto* 字=行.全项 ? std::get_if<字段关系>(&*行.全项) : nullptr;
    if(!字 || 字->编码!=行.编码 || 字->键!=键 || 字->宿主==稳定码{})return nullptr;
    auto* 引=std::get_if<稳定码>(&字->内容);
    return 引 && *引!=稳定码{} ? 字 : nullptr;
}
}
答 重构_特征概念类::初始化消息快照(重构_引导方式 方式) noexcept {
    消息就绪_=false;
    return 受理<答>([&](答& 回){
        if(!就绪_ || !所属_.就绪_){回.状态=判::未初始化;return;}
        if(方式!=(允许建立_ ? 重构_引导方式::受控首建 : 重构_引导方式::原库重开)){
            回.状态=判::输入非法;return;
        }
        消息就绪_=初始化键(所属_.库_,方式,消息标记,消息键_,回);
    });
}

重构_消息快照结果 重构_特征概念类::办消息快照(源类 类,稳定码 点,bool 定空,bool 建,变化组* 联) const noexcept {
    return 受理<重构_消息快照结果>([&](重构_消息快照结果& 回){
        auto 拒=[&](判 原因=判::损坏){回.状态=原因;};
        if(!消息就绪_ || !就绪_){拒(判::未初始化);return;}
        const bool 队=类==源类::输出队列;
        if(!队 && 类!=源类::接收消息 && 类!=源类::发送消息){拒(判::非本类);return;}
        if(定空!=(点==稳定码{}) || (建 && (!定空 || 联))){拒(判::输入非法);return;}
        if(建 && !允许建立_){拒(判::范围未开放);return;}
        变化组 局;
        auto& 组=联 ? *联 : 局;
        auto& 库=所属_.库_;
        auto& 键=消息键_;
        回.步骤=步::定位;
        auto 型=取非标量(类,false,&组);
        if(!型.信息){词条内部::交付概念失败(型,回);return;}
        const auto FT=型.信息->身份.编码;
        auto 类键=所属_.取本体标识().类型字段;
        读取请求 求;
        for(auto 标:消息标记)求.项.emplace_back(标记项(标));
        读取结果 读;
        if(!取保护(库,求,读,组,回))return;
        for(std::size_t i=0;i<键.size();++i)
            if(!正确标记(读.逐项.at(i),消息标记[i],键[i],回))return;
        if(定空){
            求.项={读取项{目标引用项{FT,键[1]}}};
            if(!取保护(库,求,读,组,回))return;
            const auto& 行=读.逐项.at(0);
            if(行.empty()){
                if(!建){拒(判::未找到);return;}
                std::get<集合要求>(组.前提.back()).最终唯一=true;
                const 本片位置 槽{0};
                组.项.emplace_back(变化项{新节点{}});
                组.项.emplace_back(变化项{新字段{槽,类键,端点{键[0]}}});
                组.项.emplace_back(变化项{新字段{槽,键[1],端点{FT}}});
                组.项.emplace_back(变化项{新字段{槽,键[3],直接值{std::int64_t{0}}}});
                回.步骤=步::发布;
                if(!核发表(库.发布({std::move(组)}),4,回))return;
                auto 后=定位空消息快照(类);
                回.底座=std::move(后.底座);
                if(!后.信息){失败(回,后.状态);return;}
                if(后.信息->身份!=回.发表->映射.at(0).编码 || 后.信息->类型!=FT){失败(回,判::损坏);return;}
                回.信息=std::move(后.信息);回.状态=判::新建;回.步骤=步::交付;return;
            }
            if(行.size()!=1){拒(判::重复);return;}
            auto* 字=引用行(行.front(),键[1]);
            if(!字 || 字->内容!=字段内容{FT}){拒();return;}
            点=字->宿主;
        }
        回.步骤=步::核验;
        求.项={读取项{宿主字段项{点,类键}}};
        for(std::size_t i=1;i<6;++i)求.项.emplace_back(读取项{宿主字段项{点,键[i]}});
        求.项.emplace_back(读取项{邻接项{点,方向::出向,边类::父子}});
        求.项.emplace_back(读取项{邻接项{点,方向::入向,边类::父子}});
        if(!取保护(库,求,读,组,回))return;
        auto& 行=读.逐项;
        if(行.at(0).empty()){
            读取结果 节;
            求.项={读取项{按码项{种类::节点,点}}};
            if(!取(库,求,节,回))return;
            拒(节.逐项.at(0).empty() ? 判::未找到 : 判::非本类);return;
        }
        if(!核引用(行[0],点,类键,键[0],回))return;
        const bool 空=!行.at(1).empty();
        if(空==!行[2].empty() || (定空 && !空) || !行[5].empty() || !行.at(7).empty()){拒();return;}
        auto 位=空 ? 1u : 2u;
        auto* 属=行[位].size()==1 ? 引用行(行[位].front(),键[位]) : nullptr;
        if(!属 || 属->宿主!=点){拒();return;}
        if(属->内容!=字段内容{FT}){拒(判::引用冲突);return;}
        auto* 数值=条文内部::取值(行[3],点,键[3],回);
        if(!数值)return;
        auto* 数=std::get_if<std::int64_t>(数值);
        auto N=队 ? 行[6].size() : 行[4].size();
        if(!数 || *数<0 || std::uint64_t(*数)!=N || 空!=(N==0) || !(队 ? 行[4] : 行[6]).empty()){拒();return;}
        重构_消息快照 实{点,FT,{}};
        std::set<稳定码> 唯一;
        if(队 && N){
            读取请求 槽求;
            std::vector<稳定码> 槽(N);
            for(auto& 命:行[6]){
                auto* 边=命.全项 ? std::get_if<外部关系>(&*命.全项) : nullptr;
                if(!边 || 边->编码!=命.编码 || 边->源!=点 || 边->类型!=边类::父子 ||
                    边->目标==稳定码{} || 边->角色<=0 || 边->角色>*数 || 槽[边->角色-1]!=稳定码{}){拒();return;}
                槽[边->角色-1]=边->目标;
            }
            for(auto 子:槽){
                槽求.项.emplace_back(读取项{邻接项{子,方向::入向,边类::父子}});
                槽求.项.emplace_back(读取项{宿主字段项{子,键[5]}});
            }
            读取结果 槽读;
            if(!取保护(库,槽求,槽读,组,回))return;
            for(std::size_t i=0;i<N;++i){
                auto* 边=条文内部::取边(槽读.逐项.at(2*i),回);
                if(!边)return;
                auto& 字组=槽读.逐项.at(2*i+1);
                auto* 字=字组.size()==1 ? 引用行(字组.front(),键[5]) : nullptr;
                if(边->源!=点 || 边->目标!=槽[i] || 边->角色!=std::int64_t(i+1) || !字 || 字->宿主!=槽[i]){拒();return;}
                auto 码=std::get<稳定码>(字->内容);
                if(!唯一.insert(码).second){拒(判::重复);return;}
                实.成员.push_back(码);
            }
        }else if(!队){
            for(auto& 命:行[4]){
                auto* 字=引用行(命,键[4]);
                if(!字 || 字->宿主!=点){拒();return;}
                if(!唯一.insert(std::get<稳定码>(字->内容)).second){拒(判::重复);return;}
            }
            实.成员.assign(唯一.begin(),唯一.end());
        }
        if(!联 && !同根复核(库,组,回))return;
        回.信息.emplace(std::move(实));回.状态=建 ? 判::复用 : 判::已读;回.步骤=步::交付;
    });
}

重构_消息组结果 重构_特征概念类::组合消息变更(重构_消息变更 操作,稳定码 原值,端点 消息,变化组& 组) const noexcept {
    return 组合批(操作,原值,消息,{},组,false);
}
重构_消息组结果 重构_特征概念类::组合批(重构_消息变更 操作,稳定码 原值,端点 消息,
    std::span<const 本片位置> 余,变化组& 组,bool 批收) const noexcept {
    return 受理<重构_消息组结果>([&](重构_消息组结果& 回){
        using 变=重构_消息变更;
        源类 类{};
        switch(操作){
        case 变::入尾: case 变::领取: 类=源类::输出队列;break;
        case 变::接收: 类=源类::接收消息;break;
        case 变::完整写出: 类=源类::发送消息;break;
        default:回.状态=判::输入非法;return;
        }
        auto* 码=std::get_if<稳定码>(&消息);
        if(!码){
            auto 位=std::get<本片位置>(消息).序位;
            if((操作!=变::入尾 && 操作!=变::接收 && 操作!=变::完整写出) || 位>=组.项.size() ||
                !std::holds_alternative<新节点>(组.项[位].操作)){回.状态=判::输入非法;return;}
        }else if(*码==稳定码{}){回.状态=判::材料缺失;return;}
        if((批收 && (操作!=变::接收 || 码)) || (!批收 && !余.empty())){
            回.状态=判::输入非法;return;
        }
        重构_消息快照结果 原;
        if(批收 && 原值==稳定码{}){
            if(!消息就绪_){回.状态=判::未初始化;return;}
            auto 定=取非标量(类,false,&组);
            if(!定.信息){词条内部::交付概念失败(定,回);return;}
            原.信息.emplace().类型=定.信息->身份.编码;
        }else 原=办消息快照(类,原值,false,false,&组);
        if(!原.信息){static_cast<答&>(回)=std::move(原);return;}
        auto& 旧=原.信息->成员;
        std::vector<端点> 新(旧.begin(),旧.end());
        if(操作==变::领取){
            if(旧.empty()){回.状态=判::未找到;return;}
            if(!码 || 旧.front()!=*码){回.状态=判::引用冲突;return;}
            新.erase(新.begin());
        }else{
            if(码 && std::find(旧.begin(),旧.end(),*码)!=旧.end()){回.状态=判::重复;return;}
            新.push_back(消息);
            if(批收){
                auto 先=std::get<本片位置>(消息).序位;
                for(const auto 位:余){
                    if(位.序位<=先 || 位.序位>=组.项.size() ||
                       !std::holds_alternative<新节点>(组.项[位.序位].操作)){回.状态=判::输入非法;return;}
                    先=位.序位;
                    新.emplace_back(位);
                }
                if(新.size()>static_cast<std::size_t>(INT64_MAX)){回.状态=判::资源失败;return;}
            }
        }
        if(新.empty()){
            auto 空=办消息快照(类,{},true,false,&组);
            if(!空.信息){static_cast<答&>(回)=std::move(空);return;}
            回.后值=端点{空.信息->身份};
        }else{
            const 本片位置 点{组.项.size()};
            auto& 键=消息键_;
            组.项.emplace_back(变化项{新节点{}});
            组.项.emplace_back(变化项{新字段{点,所属_.取本体标识().类型字段,端点{键[0]}}});
            组.项.emplace_back(变化项{新字段{点,键[2],端点{原.信息->类型}}});
            组.项.emplace_back(变化项{新字段{点,键[3],直接值{std::int64_t(新.size())}}});
            std::int64_t 序=0;
            for(auto& 成员:新){
                if(类==源类::输出队列){
                    const 本片位置 槽{组.项.size()};
                    组.项.emplace_back(变化项{新节点{端点{点},++序}});
                    组.项.emplace_back(变化项{新字段{槽,键[5],成员}});
                }else 组.项.emplace_back(变化项{新字段{点,键[4],成员}});
            }
            回.后值=端点{点};
        }
        回.状态=判::就绪;回.步骤=步::封存;
    });
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
// 一个窗口一个同类 F，非空成员只能来自该窗口。不同窗口的非空历史域不互含。
bool 重构_特征概念类::核消息域(const 重构_值史投影& 史,变化组& 组,答& 回) const {
    auto 拒=[&](){回.状态=判::损坏;return false;};
    if(!消息就绪_){回.状态=判::未初始化;return false;}
    const auto FC=史.当前.所属特征概念;
    const auto FT=史.类型根;
    const bool 根=FC==FT;
    if(根!=(史.历史.size()<=1))return 拒();
    读取请求 求;
    求.项={读取项{宿主字段项{FC,键_[6]}},读取项{宿主字段项{FC,消息键_[6]}}};
    if(!根){
        求.项.emplace_back(读取项{邻接项{FC,方向::入向,边类::父子}});
        for(auto i:{1,4,5})求.项.emplace_back(读取项{宿主字段项{FC,键_[i]}});
    }
    读取结果 读;
    if(!取保护(所属_.库_,求,读,组,回))return false;
    auto& 行=读.逐项;
    auto* 数=条文内部::取值(行.at(0),FC,键_[6],回);
    if(!数)return false;
    auto* 次=std::get_if<std::int64_t>(数);
    if(!次 || *次<1)return 拒();
    if(根)return 行.at(1).empty() || 拒();
    if(*次!=1 || 行.at(1).size()!=史.历史.size())return 拒();
    auto* 边=条文内部::取边(行.at(2),回);
    if(!边)return false;
    if(边->源!=FT || 边->目标!=FC || 边->角色)return 拒();
    const auto 比=史.材料==重构_特征材料::消息引用序列 ? 重构_特征比较::消息顺序判等 : 重构_特征比较::消息集合判等;
    std::size_t j=3;
    for(auto i:{1,4,5}){
        auto* 数项=条文内部::取值(行.at(j++),FC,键_[i],回);
        if(!数项)return false;
        const auto 应=i==1 ? std::int64_t(史.材料) : i==4 ? std::int64_t(比) : std::int64_t(重构_特征聚合::完整材料精确集合);
        if(*数项!=直接值{应})return 拒();
    }
    std::set<稳定码> 域;
    for(auto& 命:行[1]){
        auto* 字=引用行(命,消息键_[6]);
        if(!字 || 字->宿主!=FC || !域.insert(std::get<稳定码>(字->内容)).second)return 拒();
    }
    for(auto& 项:史.历史){
        auto* 值=std::get_if<稳定码>(&项.值);
        if(!值 || !域.erase(*值))return 拒();
    }
    return true;
}

bool 重构_特征概念类::扩消息域(const 重构_值史投影& 史,稳定码 所属栏,端点 新,变化组& 组,答& 回) const {
    if(!核消息域(史,组,回))return false;
    const auto FT=史.类型根;
    端点 FC=史.当前.所属特征概念;
    if(史.当前.所属特征概念==FT){
        读取结果 见;
        if(!取保护(所属_.库_,读取请求{{读取项{宿主字段项{FT,键_[6]}}}},见,组,回))return false;
        auto* 数=条文内部::取值(见.逐项.at(0),FT,键_[6],回);
        if(!数)return false;
        auto* 次=std::get_if<std::int64_t>(数);
        if(!次 || *次<1){回.状态=判::前提变化;return false;}
        FC=本片位置{组.项.size()};
        组.项.emplace_back(变化项{新节点{端点{FT},0}});
        组.项.emplace_back(变化项{新字段{FC,所属_.取本体标识().类型字段,端点{键_[0]}}});
        auto 记=[&](int i,std::int64_t v){组.项.emplace_back(变化项{新字段{FC,键_[i],直接值{v}}});};
        记(1,std::int64_t(史.材料));
        记(4,std::int64_t(史.材料==重构_特征材料::消息引用序列 ? 重构_特征比较::消息顺序判等 : 重构_特征比较::消息集合判等));
        记(5,std::int64_t(重构_特征聚合::完整材料精确集合));
        记(6,1);记(7,std::int64_t(重构_概念生命周期::活跃));
        组.项.emplace_back(变化项{新字段{FC,消息键_[6],端点{std::get<稳定码>(史.历史.front().值)}}});
        组.项.emplace_back(变化项{改字段{所属栏,FC}});
        组.项.emplace_back(变化项{改字段{见.逐项[0].front().编码,直接值{*次-1}}});
    }
    组.项.emplace_back(变化项{新字段{FC,消息键_[6],新}});
    return true;
}
}

namespace 海中鱼巣 {
bool 重构_特征概念类::取窗口类型(std::array<稳定码,9>& FT,std::array<std::int64_t,9>* 次,
    std::array<稳定码,9>* 首值,变化组& 组,答& 回) const {
    if((次==nullptr)!=(首值==nullptr)){回.状态=判::输入非法;return false;}
    using 类=重构_非标量来源;
    using 数类=重构_治理类型来源;
    constexpr std::array 文类{类::外设公开会话,类::外设窗口键,类::外设接收内容,类::外设发送内容,
        类::接收消息,类::发送消息,类::输出队列};
    constexpr std::array<std::size_t,7> 文位{0,1,3,5,6,7,8};
    for(std::size_t j=0;j<文位.size();++j){
        const auto i=文位[j];
        auto 定=取非标量(文类[j],false,&组);
        if(!定.信息){词条内部::交付概念失败(定,回);return false;}
        FT[i]=定.信息->身份.编码;
        if(次)(*次)[i]=定.信息->引用实例数;
        if(i>=6 && 首值){
            auto 空=办消息快照(文类[j],{},true,false,&组);
            if(!空.信息){static_cast<答&>(回)=std::move(空);return false;}
            (*首值)[i]=空.信息->身份;
        }
    }
    for(auto i:{2,4}){
        auto 定=取类型(i==2 ? 数类::外设接收数量 : 数类::外设发送数量,false,&组);
        if(!定.信息){词条内部::交付概念失败(定,回);return false;}
        FT[i]=定.信息->身份.编码;
        if(次)(*次)[i]=定.信息->引用实例数;
    }
    if(std::set<稳定码>(FT.begin(),FT.end()).size()!=FT.size()){回.状态=判::重复;return false;}
    return true;
}
}
