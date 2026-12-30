#include "取材.词序.h"

namespace 海中鱼巣 {
重构_词序取材结果 重构_词序取材::读取(const 重构_解析类& 解析,const 重构_名称类& 名称,
    重构_自然句身份 句,重构_材料身份 合同,重构_句界 范围,std::size_t 区间预算) noexcept {
    return 联读(解析,名称,句,合同,范围,区间预算,nullptr);
}
重构_词序取材结果 重构_词序取材::联读(const 重构_解析类& 解析,const 重构_名称类& 名称,
    重构_自然句身份 句,重构_材料身份 合同,重构_句界 范围,std::size_t 区间预算,基础数据::变化组* 联) noexcept {
    using 判=重构_结构结论;
    return 定键内部::受理<重构_词序取材结果>([&](重构_词序取材结果& 回){
        if(范围.起始<0 || 范围.起始>=范围.结束 || 句.编码==基础数据::稳定码{} || 合同.编码==基础数据::稳定码{}){
            回.状态=判::输入非法;return;
        }
        const auto 长=static_cast<std::uint64_t>(范围.结束-范围.起始);
        const auto 甲=长%2 ? 长 : 长/2;
        const auto 乙=长%2 ? (长+1)/2 : 长+1;
        if(甲>区间预算/乙){回.状态=判::资源失败;return;}
        std::vector<重构_句界> 区间;
        区间.reserve(static_cast<std::size_t>(甲*乙));
        for(auto 首=范围.起始;首<范围.结束;++首)
            for(auto 末=首;末<范围.结束;++末)区间.push_back({首,末+1});
        auto 取=解析.合查(句,合同,区间,&名称,联);
        if(!取.信息){static_cast<重构_结构回执&>(回)=std::move(取);return;}
        重构_词序证据 实{范围,std::move(*取.信息),{}};
        auto 游=范围.起始;
        for(const auto& 片:实.片段.命中){
            if(游<片.范围.起始)实.未覆盖.push_back({游,片.范围.起始});
            if(游<片.范围.结束)游=片.范围.结束;
        }
        if(游<范围.结束)实.未覆盖.push_back({游,范围.结束});
        回.信息=std::move(实);
        回.状态=判::已读;
        回.步骤=重构_结构步骤::交付;
    });
}
} // namespace 海中鱼巣
namespace 海中鱼巣 {
重构_单句匹配 重构_词序取材::按当前解析(const 重构_解析类& 解,const 重构_表达模式类& 模,
    重构_自然句身份 句,基础数据::变化组& 联,std::size_t 匹配预算) noexcept {
    using namespace 定键内部;
    return 受理<重构_单句匹配>([&](重构_单句匹配& 回){
        if(&解.词_!=&模.词条_){回.状态=判::输入非法;return;}
        auto 原=解.句_.获取自然句(句);
        if(!原.信息){static_cast<答&>(回)=std::move(原);return;}
        auto 读=解.读解析(句,&联);
        if(!读.信息){static_cast<答&>(回)=std::move(读);return;}
        auto& 析=*读.信息;
        if(析.子句.size()!=1 || 析.子句.front().局部词序.size()!=析.词序.size() ||
            (!析.内容.无语境依赖 && 析.内容.入站双方==基础数据::稳定码{})){回.状态=判::范围未开放;return;}
        std::vector<基础数据::稳定码> 序;
        for(auto& 词:析.词序){
            if(析.子句.front().局部词序.at(序.size()).编码!=词.编码){回.状态=判::损坏;return;}
            序.push_back(词.词条.编码);
        }
        auto 集=模.查固定词(解.库_,原.信息->语言,序,联);
        if(!集.候选){static_cast<答&>(回)=std::move(集);return;}
        std::vector<重构_匹配片> 列;
        std::vector<重构_需要匹配> 需要;
        for(auto& 片:*集.候选){
            auto 型=模.句型_.按码读取({片.定义.句型});
            if(!型.信息){static_cast<答&>(回)=std::move(型);return;}
            auto& 定=型.信息->定义;
            if(定.双子句() || 定.取材() || (!定.入站需要() && !定.后续.empty()))continue;
            std::map<std::string,std::size_t> 位;
            for(std::size_t j=0;j<片.定义.组成.size();++j){
                const auto& 元=片.定义.组成.at(j);
                if(元.词条==基础数据::稳定码{} && !位.emplace(元.角色,j).second){
                    回.状态=判::范围未开放;return;
                }
            }
            if(位.size()!=2+定.后续.size() || !位.contains(定.位置[0].局部) || !位.contains(定.位置[1].局部)){
                回.状态=判::损坏;return;
            }
            bool 合=true;
            for(auto 编:片.定义.规则){
                auto 规=模.语法_.按码读取({编});
                if(!规.信息){static_cast<答&>(回)=std::move(规);return;}
                auto& 约=规.信息->声明.定义.约束;
                if(auto* 数=std::get_if<重构_角色出现数>(&约)){
                    if(!位.contains(数->局部) || 数->最少>1 || (数->最多!=-1 && 数->最多<1))合=false;
                }else if(auto* 顺=std::get_if<重构_角色先后>(&约)){
                    if(!位.contains(顺->前) || !位.contains(顺->后) || 位.at(顺->前)>=位.at(顺->后))合=false;
                }else{回.状态=判::范围未开放;return;}
            }
            if(!合)continue;
            auto 甲=位.at(定.位置[0].局部),乙=位.at(定.位置[1].局部);
            if(!定.入站需要()){
                列.push_back({std::move(片),std::move(*型.信息),{析.词序.at(甲),析.词序.at(乙)}});
                continue;
            }
            const auto& 组成=片.定义.组成;
            std::vector<std::size_t> 顺序{甲,乙};
            for(const auto& 角:定.后续){
                if(!位.contains(角.局部)){回.状态=判::损坏;return;}
                顺序.push_back(位.at(角.局部));
            }
            // 按固定词锚分割，每槽至少一个词。迭代回溯只保留本次路径。
            std::vector<std::size_t> 首(组成.size()+1),下次(组成.size()+1);
            std::size_t i=0;
            for(;;){
                if(!匹配预算){回.状态=判::资源失败;return;}
                --匹配预算;
                if(i==组成.size()){
                    if(首[i]==序.size()){
                        重构_需要匹配 项{片.身份.编码,型.信息->身份.编码,型.信息->内容定义,{}};
                        for(auto j:顺序)项.逻辑.push_back({首[j],首[j+1],
                            {析.词序.at(首[j]).原文范围.起始,析.词序.at(首[j+1]-1).原文范围.结束}});
                        需要.push_back(std::move(项));
                    }
                }else{
                    auto 固=组成[i].词条;
                    const bool 槽=固==基础数据::稳定码{};
                    auto 末=下次[i] ? 下次[i] : 首[i]+1;
                    const auto 最迟=序.size()-(组成.size()-i-1);
                    if(末<=最迟 && (槽 || (末==首[i]+1 && 序[首[i]]==固))){
                        下次[i]=末+1;
                        ++i;首[i]=末;下次[i]=0;
                        continue;
                    }
                }
                if(!i)break;
                --i;
            }
        }
        if(!同根复核(解.库_,联,回))return;
        回.信息.emplace(重构_当前词序{std::move(*原.信息),std::move(析),std::move(列),std::move(需要)});
        回.状态=判::已读;
    });
}
}
