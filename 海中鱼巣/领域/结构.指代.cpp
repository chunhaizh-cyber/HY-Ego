#include "结构.指代.h"
#include <algorithm>

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
using namespace 条文内部;
namespace {
constexpr std::int64_t 定义角色=9761;
constexpr std::array<const char*,5> 标记{类型标记,"HY-Ego/1110/代词定义类型/v1",
    "HY-Ego/7233/指代规范定义/v1","HY-Ego/7233/原始声明全文/v1","HY-Ego/7233/声明标量范围/v1"};
using 数组=std::vector<std::int64_t>;

数组 规范值(const 重构_指代规格& 规格) {
    // 变量长度仅来自参数对。第三项为特征约束数，身份引用一律另存为正式引用。
    数组 值{static_cast<std::int64_t>(规格.目标范围),static_cast<std::int64_t>(规格.规则),0};
    for(const auto& 参:规格.参数组){
        值.push_back(static_cast<std::int64_t>(参.角色));
        值.push_back(static_cast<std::int64_t>(参.类型));
    }
    return 值;
}
bool 解定义(const 数组& 值,重构_指代规格& 出) {
    if(值.size()<7 || 值.size()>11 || 值.size()%2==0 || 值[2]!=0)return false;
    if(!std::all_of(值.begin(),值.end(),[](auto 项){return 0<=项 && 项<=255;}))return false;
    出.目标范围=static_cast<指代目标范围>(值[0]);
    出.规则=static_cast<指代声明规则>(值[1]);
    for(std::size_t i=3;i<值.size();i+=2)
        出.参数组.push_back({static_cast<指代参数角色>(值[i]),static_cast<指代参数类型>(值[i+1])});
    return 空约束参数相容(出.目标范围,出.规则,出.参数组);
}
读取项 同定义(稳定码 根,稳定码 键,const 数组& 值) {
    return 读取项{邻接项{根,方向::出向,边类::父子,定义角色},{{键,字段内容{直接值{值}}}}};
}
bool 核文界(const 重构_指代声明& 项,const 重构_条文& 文) {
    if(文.身份.编码!=项.原文.编码 || 文.用途!=重构_条款::接入原文 ||
        项.起始<0 || 项.结束<=项.起始)return false;
    std::int64_t 位=0;
    for(unsigned char 字:文.原文)if((字&0xc0)!=0x80 && ++位==项.结束)return true;
    return false;
}
}

答 重构_指代类::初始化(重构_引导方式 方式) noexcept {
    就绪_=false;
    return 受理<答>([&](答& 回){
        if(&材料_.库_!=&场景_.库_){回.状态=判::输入非法;return;}
        if(!材料_.就绪_ || !场景_.就绪_){回.状态=判::未初始化;return;}
        首建_=方式==重构_引导方式::受控首建;
        if(首建_ && !材料_.首建_){回.状态=判::范围未开放;return;}
        auto 世界=场景_.查询世界根({场景_.键_[8]});
        if(!世界.信息){回=std::move(世界);return;}
        根_=世界.信息->场景;
        就绪_=初始化键(材料_.库_,方式,标记,键_,回);
    });
}

bool 重构_指代类::核归属(变化组& 保护,答& 回) const {
    if(!就绪_ || !场景_.就绪_ || !材料_.就绪_){回.状态=判::未初始化;return false;}
    重构_场景类::核路径 路{{&根_,1},&保护,{}};
    auto 世界=场景_.世界({场景_.键_[8]},false,&路);
    if(!世界.信息){回=std::move(世界);return false;}
    if(世界.信息->场景.编码!=根_.编码){回.状态=判::前提变化;return false;}
    读取请求 求;
    for(auto 名:标记)求.项.push_back(标记项(名));
    读取结果 读;
    if(!取保护(材料_.库_,求,读,保护,回))return false;
    for(std::size_t i=0;i<标记.size();++i)
        if(!正确标记(读.逐项[i],标记[i],键_[i],回))return false;
    return true;
}

重构_指代结果 重构_指代类::获取定义(重构_指代身份 码) const noexcept {
    return 读定义(码,nullptr);
}
重构_材料结果 重构_指代类::取得词面(const 重构_条文& 已核,std::int64_t 行,std::string_view 面) const noexcept {
    return 材料_.取得词面(已核,行,面);
}
重构_指代结果 重构_指代类::读定义(重构_指代身份 码,const 重构_条文* 已核,
    变化组* 共同,bool 写前,重构_条文* 原件) const noexcept {
    return 受理<重构_指代结果>([&](重构_指代结果& 回){
        if(!就绪_){回.状态=判::未初始化;return;}
        auto 点=码.编码;
        if(点==稳定码{}){回.状态=判::输入非法;return;}
        auto& 库=材料_.库_;
        变化组 保护;
        回.步骤=步::定位;
        读取请求 求;
        求.项={读取项{按码项{种类::节点,点}},读取项{邻接项{点,方向::入向,边类::父子}}};
        for(auto i:{0,2,3,4})求.项.push_back(读取项{宿主字段项{点,键_[i]}});
        读取结果 读;
        if(!取保护(库,求,读,保护,回))return;
        const auto& 行=读.逐项;
        if(行[0].empty()){回.状态=判::未找到;return;}
        if(行[1].empty()){回.状态=判::非本类;return;}
        auto* 入=取边(行[1],回);
        if(!入)return;
        if(入->源!=根_.编码 || 入->角色!=定义角色 || 入->目标!=点){回.状态=判::非本类;return;}
        if(!核引用(行[2],点,键_[0],键_[1],回))return;
        auto* 段=取值(行[3],点,键_[2],回);
        if(!段)return;
        auto* 界=取值(行[5],点,键_[4],回);
        if(!界)return;
        auto* 值=std::get_if<数组>(段);
        auto* 位置=std::get_if<数组>(界);
        重构_指代声明 实{};
        if(!值 || !位置 || 位置->size()!=2 || !解定义(*值,实.规格)){回.状态=判::损坏;return;}
        实.起始=位置->at(0);
        实.结束=位置->at(1);
        if(行[4].size()!=1){回.状态=行[4].empty() ? 判::材料缺失 : 判::重复;return;}
        auto* 字=行[4][0].全项 ? std::get_if<字段关系>(&*行[4][0].全项) : nullptr;
        auto* 源=字 ? std::get_if<稳定码>(&字->内容) : nullptr;
        if(!源 || *源==稳定码{}){回.状态=判::损坏;return;}
        实.原文={*源};
        if(!核引用(行[4],点,键_[3],实.原文.编码,回))return;
        const auto 边=*入;
        读取请求 查;
        查.项={同定义(根_.编码,键_[2],*值),读取项{按码项{种类::节点,实.原文.编码}}};
        读取结果 核;
        if(!取保护(库,查,核,保护,回))return;
        auto* 出=取边(核.逐项[0],回);
        if(!出)return;
        if(*出!=边){回.状态=判::前提变化;return;}
        if(核.逐项[1].empty()){回.状态=判::材料缺失;return;}
        重构_材料结果 原;
        if(!已核){
            原=材料_.获取材料(实.原文);
            if(!原.信息){
                static_cast<答&>(回)=std::move(原);
                if(回.状态==判::未找到)回.状态=判::材料缺失;
                return;
            }
        }
        const auto& 原始=已核 ? *已核 : *原.信息;
        if(原始.身份.编码!=实.原文.编码){回.状态=判::引用冲突;return;}
        if(!核文界(实,原始)){回.状态=判::损坏;return;}
        if(!核归属(保护,回))return;
        if(共同){
            for(auto& 前:保护.前提){
                const auto& 求项=std::get<集合要求>(前);
                auto* 在场=std::get_if<按码项>(&求项.范围.范围);
                // 只读联合沿用集合预期，组合发表单独交节点在场前提。
                if(写前 && 在场)共同->前提.emplace_back(*在场);
                else 共同->前提.push_back(std::move(前));
            }
        }else if(!同根复核(库,保护,回))return;
        if(原件 && !已核)*原件=std::move(*原.信息);
        回.信息=重构_指代定义{码,根_,std::move(实)};
        回.状态=判::已读;
        回.步骤=步::交付;
    });
}

重构_指代结果 重构_指代类::收取(const 重构_指代声明& 入,const 重构_条文& 文,bool 建) const noexcept {
    return 受理<重构_指代结果>([&](重构_指代结果& 回){
        if(!就绪_){回.状态=判::未初始化;return;}
        if(建 && !首建_){回.状态=判::范围未开放;return;}
        const auto& 规=入.规格;
        if(!空约束参数相容(规.目标范围,规.规则,规.参数组) || !核文界(入,文)){回.状态=判::输入非法;return;}
        auto& 库=材料_.库_;
        回.步骤=步::定位;
        读取请求 求;
        auto 值=规范值(规);
        求.项={同定义(根_.编码,键_[2],值),读取项{按码项{种类::节点,文.身份.编码}}};
        读取结果 读;
        if(!取(库,求,读,回))return;
        if(读.逐项[1].empty()){回.状态=判::材料缺失;return;}
        const bool 新=读.逐项[0].empty();
        重构_指代身份 点{};
        if(新){
            if(!建){回.状态=判::未找到;return;}
            变化组 组;
            if(!核归属(组,回))return;
            组.前提.emplace_back(集合要求{求.项.front(),std::vector<记录>{},true});
            // 不可变原文仅需同库节点存在。按码前提不能包装成集合要求。
            组.前提.emplace_back(按码项{种类::节点,文.身份.编码});
            本片位置 本{0};
            组.项.push_back(变化项{新节点{端点{根_.编码},定义角色}});
            组.项.push_back(变化项{新字段{本,键_[0],端点{键_[1]}}});
            组.项.push_back(变化项{新字段{本,键_[2],直接值{std::move(值)}}});
            组.项.push_back(变化项{新字段{本,键_[3],端点{文.身份.编码}}});
            组.项.push_back(变化项{新字段{本,键_[4],直接值{数组{入.起始,入.结束}}}});
            const auto 数=组.项.size();
            回.步骤=步::发布;
            if(!核发表(库.发布({std::move(组)}),数,回))return;
            点.编码=回.发表->映射.front().编码;
        } else {
            auto* 边=取边(读.逐项[0],回);
            if(!边)return;
            点.编码=边->目标;
        }
        回.步骤=步::独读;
        auto 独=读定义(点,&文);
        if(!独.信息){
            if(新)失败(回,独.状态);
            else static_cast<答&>(回)=std::move(独);
            return;
        }
        auto& 证=独.信息->声明;
        if(证.规格!=规 || 证.原文.编码!=入.原文.编码 || 证.起始!=入.起始 || 证.结束!=入.结束){
            失败(回,判::引用冲突);return;
        }
        回.信息=std::move(独.信息);
        回.状态=新 ? 判::新建 : 建 ? 判::复用 : 判::已读;
        回.步骤=步::交付;
    });
}
} // namespace 海中鱼巣
