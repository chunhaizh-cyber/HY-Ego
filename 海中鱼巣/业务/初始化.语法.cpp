#include "初始化.语法.h"
#include "世界树.引用组合.h"
#include <charconv>
#include <set>
#include <sstream>

namespace 海中鱼巣 {
using namespace 定键内部;
重构_语法签发结果 重构_语法初始化::签发中文基础组(const 重构_语言类& 语言, 重构_材料身份 原文) noexcept {
    return 受理<重构_语法签发结果>([&](重构_语法签发结果& 回) {
        auto 中=语言.按登记键查询("zh-CN");
        if (!中.信息) { static_cast<答&>(回)=std::move(static_cast<答&>(中)); return; }
        auto 文=语言.材料_.获取材料(原文);
        if (!文.信息) { static_cast<答&>(回)=std::move(static_cast<答&>(文)); return; }
        回.状态=判::输入非法;
        回.步骤=步::核验;
        if (文.信息->用途!=重构_条款::接入原文 || 文.信息->来源.文档!="最小语言知识种子" ||
            文.信息->原文.find('\0')!=std::string::npos) return;
        重构_规则组 组;
        组.归属_=&语言;
        组.语种_=中.信息->身份;
        组.原文_=原文;
        using 类=重构_语法种类;
        std::map<std::string,类> 已见;
        std::set<std::array<std::string,4>> 计量;
        std::istringstream 流(文.信息->原文);
        bool 结束=false;
        std::size_t 总数{};
        for (std::string 行;std::getline(流,行);) {
            if (++回.当前行==1 && 行.starts_with("\xEF\xBB\xBF")) 行.erase(0,3);
            std::istringstream 字(行);
            std::string 令,余;
            if (!(字>>令)) continue;
            if (令=="语法种子组") {
                std::string 数;
                if (!组.版本_.empty() || !(字>>组.版本_>>数) || 字>>余) return;
                auto 尾=数.data()+数.size();
                auto 解=std::from_chars(数.data(),尾,总数);
                if (解.ec!=std::errc{} || 解.ptr!=尾 || !总数) return;
                continue;
            }
            if (令=="语法种子结束") {
                if (组.版本_.empty() || 结束 || 字>>余) return;
                结束=true;
                continue;
            }
            if (组.版本_.empty() || 结束) continue;
            if (令=="概念单选") {
                std::string a,b,c;
                if (!(字>>a>>b>>c)) return;
                continue;
            }
            if (令=="计量用名") {
                std::array<std::string,4> 名;
                for (auto& 项 : 名) if (!(字>>项)) return;
                std::string 形;
                if ((字>>形 && (形!="离散个体" || 字>>余)) || !已见.contains(名[0]) ||
                    已见.at(名[0])!=类::一致 || !计量.insert(名).second) return;
                组.计量_.push_back({std::move(名),回.当前行,形=="离散个体"});
                continue;
            }
            重构_规则声明 项;
            auto& 定=项.定义;
            std::string 类名;
            if (令!="语法" || !(字>>定.编号>>类名>>定.条件>>定.结果文本) || 字>>余) return;
            if (类名=="语序") 定.种类=类::语序;
            else if (类名=="形态") 定.种类=类::形态;
            else if (类名=="一致") 定.种类=类::一致;
            else return;
            if (!已见.emplace(定.编号,定.种类).second) { 回.状态=判::重复; return; }
            项.来源行=回.当前行;
            组.项_.push_back(std::move(项));
        }
        if (流.bad() || !结束 || 总数!=组.项_.size()) { 回.状态=判::材料缺失; return; }
        回.声明=std::move(组);
        回.状态=判::就绪;
        回.步骤=步::交付;
    });
}
重构_语法签发结果 重构_语法初始化::签发角色规则(const 重构_语言类& 语言,const 重构_语法类& 语法,
    重构_材料身份 原文,std::span<const std::string> 所求,const 重构_表达模式类* 子句) noexcept {
    return 受理<重构_语法签发结果>([&](重构_语法签发结果& 回) {
        if (&语法.语言_!=&语言 || (子句 && &子句->语言_!=&语言)) { 回.状态=判::输入非法; return; }
        auto 基础=签发中文基础组(语言,原文);
        if (!基础.声明) { 回=std::move(基础); return; }
        auto 文=语言.材料_.获取材料(原文);
        if (!文.信息) { static_cast<答&>(回)=std::move(static_cast<答&>(文)); return; }
        回.状态=判::输入非法;
        回.步骤=步::核验;
        重构_规则组 组;
        组.归属_=&语言;
        组.原文_=原文;
        组.语种_=基础.声明->语种_;
        std::map<std::string,std::size_t> 已见;
        std::set<std::string> 筛(所求.begin(),所求.end());
        std::vector<std::string> 依据;
        std::map<std::string,基础数据::稳定码> 待核;
        std::set<std::string> 角色;
        std::map<std::string,std::string> 对应;
        std::map<std::array<std::string,3>,基础数据::稳定码> 子项;
        std::vector<重构_规则声明> 局部;
        std::string 版本;
        std::istringstream 流(文.信息->原文);
        for (std::string 行;std::getline(流,行);) {
            ++回.当前行;
            std::istringstream 字(行);
            std::string 令,余;
            if (!(字>>令)) continue;
            if (令=="含义网模式") {
                std::string 锚,模式,类,目;
                if (!版本.empty() || !(字>>锚>>模式>>版本>>类>>目) || 字>>余) return;
                角色.clear(); 对应.clear(); 局部.clear();
                continue;
            }
            if (版本.empty()) continue;
            if (令=="网角色") {
                std::string 号;
                if (!(字>>号) || !角色.insert(号).second) return;
            } else if (令=="网语法依据") {
                std::string 号,原,批;
                if (!(字>>号>>原>>批) || 字>>余 || !对应.emplace(号,原).second) return;
                if (筛.contains(号) && 批!=基础.声明->版本_) { 回.状态=判::引用冲突; return; }
            } else if (子句 && 令=="网按子项模式") {
                std::string 号,角,名,模式,批;
                if (!(字>>号>>角>>名>>模式>>批) || 字>>余) return;
                if (!筛.empty() && !筛.contains(号)) continue;
                auto& 码=子项[{名,模式,批}];
                if (码==基础数据::稳定码{}) {
                    auto 锚=子句->句型_.按标识读取(名);
                    if (!锚.信息) { static_cast<答&>(回)=std::move(static_cast<答&>(锚)); return; }
                    auto 实=子句->按键读取(组.语种_,锚.信息->身份,模式);
                    if (!实.信息) { static_cast<答&>(回)=std::move(static_cast<答&>(实)); return; }
                    if (锚.信息->定义.双子句() || 实.信息->版本!=批 || 实.信息->原文.编码!=原文.编码) {
                        回.状态=判::引用冲突; return;
                    }
                    码=实.信息->身份.编码;
                }
                auto& 项=局部.emplace_back();
                项.来源行=回.当前行;
                项.来源批次=版本;
                auto& 定=项.定义;
                定.编号=号;
                定.种类=重构_语法种类::语序;
                定.条件="指定必需子句槽的正式模式";
                定.结果文本="实际子句须采用指定的正式表达模式";
                定.约束=重构_子模式约束{角,码};
            } else if (令=="网按角色出现数" || 令=="网按角色先后") {
                auto& 项=局部.emplace_back();
                项.来源行=回.当前行;
                项.来源批次=版本;
                auto& 定=项.定义;
                if (!(字>>定.编号)) return;
                if (令=="网按角色出现数") {
                    auto& 次=定.约束.emplace<重构_角色出现数>();
                    if (!(字>>次.局部>>次.最少>>次.最多) || 字>>余 || 次.最少<0 || 次.最多<次.最少) return;
                    定.种类=重构_语法种类::一致;
                    定.条件="局部角色出现数"; 定.结果文本="出现数须在声明区间内";
                } else {
                    auto& 序=定.约束.emplace<重构_角色先后>();
                    if (!(字>>序.前>>序.后) || 字>>余 || 序.前==序.后) return;
                    定.种类=重构_语法种类::语序;
                    定.条件="两个必需角色各有唯一出现"; 定.结果文本="前角色先于后角色且范围不交叉";
                }
            } else if (令=="结束含义网模式") {
                if (字>>余) return;
                std::set<std::string> 本次;
                for (auto& 项 : 局部) {
                    auto& 定=项.定义;
                    if (!本次.insert(定.编号).second) { 回.状态=判::重复; return; }
                    if (auto* 次=std::get_if<重构_角色出现数>(&定.约束)) {
                        if (!角色.contains(次->局部)) return;
                    } else if (auto* 子=std::get_if<重构_子模式约束>(&定.约束)) {
                        if (!角色.contains(子->局部) || !对应.contains(定.编号)) return;
                    } else {
                        auto& 序=std::get<重构_角色先后>(定.约束);
                        if (!角色.contains(序.前) || !角色.contains(序.后)) return;
                    }
                    if (!筛.empty() && !筛.contains(定.编号)) continue;
                    auto& 原=对应[定.编号];
                    auto [首,新]=已见.try_emplace(定.编号,组.项_.size());
                    if (!新) {
                        if (组.项_.at(首->second).定义!=定 || 依据.at(首->second)!=原) { 回.状态=判::引用冲突; return; }
                        continue;
                    }
                    if (!原.empty()) 待核.try_emplace(原);
                    依据.push_back(原);
                    组.项_.push_back(std::move(项));
                }
                版本.clear();
            }
        }
        if (流.bad() || !版本.empty() || 组.项_.empty() || (!筛.empty() && 已见.size()!=筛.size())) { 回.状态=判::材料缺失; return; }
        for (auto& [号,码] : 待核) 回.所需基础编号.push_back(号);
        for (auto& 项 : 基础.声明->规则()) {
            auto 需=待核.find(项.定义.编号);
            if (需==待核.end()) continue;
            auto 读=语法.按编号读取(组.语种_,需->first);
            if (!读.信息) { static_cast<答&>(回)=std::move(static_cast<答&>(读)); return; }
            if (读.信息->声明.定义!=项.定义) { 回.状态=判::引用冲突; return; }
            需->second=读.信息->身份.编码;
        }
        for (size_t i=0;i<依据.size();++i) if (!依据[i].empty()) {
            auto 码=待核.at(依据[i]);
            if (码==基础数据::稳定码{}) { 回.状态=判::材料缺失; return; }
            组.项_[i].定义.依据=码;
        }
        回.声明=std::move(组);
        回.状态=判::就绪;
        回.步骤=步::交付;
    });
}

重构_句型签发结果 重构_语法初始化::签发二元陈述(const 重构_语言类& 语言,重构_材料身份 原文,bool 双,bool 含入站) noexcept {
    return 受理<重构_句型签发结果>([&](重构_句型签发结果& 回) {
        auto 文=语言.材料_.获取材料(原文);
        if (!文.信息) { static_cast<答&>(回)=std::move(static_cast<答&>(文)); return; }
        回.状态=判::输入非法;
        回.步骤=步::核验;
        if (文.信息->用途!=重构_条款::接入原文 || 文.信息->来源.文档!="最小语言知识种子" ||
            文.信息->原文.find('\0')!=std::string::npos) return;
        重构_句型组 组;
        组.归属_=&语言;
        std::map<std::string,std::size_t> 首项;
        std::set<std::string> 其它;
        std::istringstream 流(文.信息->原文);
        std::optional<重构_句型记录> 项;
        std::array<std::string,2> 位;
        bool 入站=false,内容已核=false;
        std::size_t 数{};
        bool 支持{};
        std::size_t 子数{};
        std::set<std::string> 直接,可嵌;
        if (双) {
            auto 原=签发二元陈述(语言,原文,false);
            if (!原.组) { 回=std::move(原); return; }
            for (auto& 叶 : 原.组->声明()) 可嵌.insert(叶.定义.标识);
        }
        for (std::string 行;std::getline(流,行);) {
            ++回.当前行;
            std::istringstream 字(行);
            std::string 令,余;
            if (!(字>>令)) continue;
            if (令=="含义网模式") {
                if (项) return;
                auto& 记=项.emplace();
                auto& 定=记.定义;
                记.原文=原文;
                记.行=回.当前行;
                std::string 模式;
                if (!(字>>定.标识>>模式>>记.版本>>定.种类>>定.目的) || 字>>余) return;
                支持=定.目的=="陈述" && (定.种类=="同一指认" || 定.种类=="归类" || 定.种类=="特征值");
                if (双) 支持=定.目的=="陈述" && 定.双子句();
                入站=含入站 && !双 && 记.版本=="统一关系入站需求-v3";
                内容已核=false;
                if(入站)支持=定.目的=="陈述" && 定.种类=="需求";
                子数=0;
                直接.clear();
                数=0;
                continue;
            }
            if (!项) continue;
            auto& 定=项->定义;
            if (令=="结束含义网模式") {
                if (字>>余) return;
                if (双) 支持=支持 && 子数==2 && 直接.size()==2 && 直接.contains(位[0]) && 直接.contains(位[1]);
                if(入站 && (!支持 || !内容已核 || !定.合法()))return;
                if (支持 && !定.基元.empty()) {
                    if(!入站){
                    if (数==2 && 位[0]==定.位置[1].局部) std::swap(定.位置[0],定.位置[1]);
                    if (数!=2 || 位[0]!=定.位置[0].局部 || 位[1]!=定.位置[1].局部 || !定.合法()) return;
                    }
                    auto [首,新增]=首项.try_emplace(定.标识,组.项_.size());
                    if (其它.contains(定.标识) || (!新增 && 组.项_.at(首->second).定义!=定)) {
                        回.状态=判::引用冲突; return;
                    }
                    组.项_.push_back(std::move(*项));
                } else if (!双) {
                    if (首项.contains(定.标识)) { 回.状态=判::引用冲突; return; }
                    其它.insert(定.标识);
                }
                项.reset();
            } else if (支持 && 双 && 令=="句型组合") {
                std::string 类,接;
                if (!定.基元.empty() || !(字>>类)) return;
                if (类=="篇章" && 字>>接) 定.基元=类+"/"+接;
                else if (类=="条件") 定.基元=类;
                else 支持=false;
                if (字>>余) 支持=false;
            } else if (支持 && 双 && 令=="句型子项") {
                std::string 类;
                if (!(字>>类)) return;
                if (类=="否定") {
                    if (子数 || !(字>>类)) { 支持=false; continue; }
                    定.否定=true;
                }
                if (子数>=2 || 类!="子句" || !(字>>位[子数]) || 字>>余) 支持=false;
                else ++子数;
            } else if (支持 && 双 && 令=="网按子项模式") {
                std::string 号,角,锚,名,批;
                if (!(字>>号>>角>>锚>>名>>批) || 字>>余 || !可嵌.contains(锚) || !直接.insert(角).second) 支持=false;
            } else if (支持 && 令=="句型否定" && 定.种类=="特征值") {
                if (定.否定 || !定.基元.empty() || 字>>余) { 支持=false; continue; }
                定.否定=true;
            } else if (支持 && !入站 && (令=="句型陈述" || 令=="句型内容")) {
                std::string 键;
                if (!(字>>键)) return;
                if (键!="HY-Ego/7280/统一关系/定义/直接组成") { 支持=false; continue; }
                if (定.否定!=(令=="句型内容") || !定.基元.empty()) return;
                std::array<bool,2> 见{};
                for (size_t i=0;i<位.size();++i) {
                    size_t 序{};
                    if (!(字>>序) || 序>=位.size() || 见[序] || !(字>>位[序])) return;
                    见[序]=true;
                }
                if (字>>余) return;
                定.基元="直接组成";
            } else if (支持 && 令=="句型基元") {
                if (定.种类=="特征值") { 支持=false; continue; }
                if (!定.基元.empty() || !(字>>定.基元>>位[0]>>位[1]) || 字>>余) return;
                支持=定.基元=="同一" || 定.基元=="类属";
            } else if(入站 && 支持 && 令=="网角色"){
                if(数>=4 || !定.基元.empty())return;
                auto& 角=数<2 ? 定.位置[数] : 定.后续.emplace_back();
                if(!(字>>角.局部>>角.种类>>角.用途>>角.基数>>角.类别) || 字>>余)return;
                ++数;
            } else if(入站 && 支持 && 令=="句型态度"){
                std::string 持有,角色;
                if(!定.基元.empty() || !(字>>定.基元>>持有>>角色) || 字>>余 || !定.入站需要() ||
                   持有!="持有者" || 角色!=定.位置[0].局部 || !定.合法())return;
            } else if(入站 && 支持 && 令=="句型内容"){
                std::string 原键,甲,乙,丙,目,型,值;
                if(内容已核 || !定.入站需要() || !(字>>原键>>甲>>目>>乙>>型>>丙>>值) || 字>>余 ||
                   原键!="HY-Ego/7280/统一关系/定义/存在当前特征唯一取值" ||
                   甲!="0" || 乙!="1" || 丙!="2" || 目!=定.位置[1].局部 ||
                   型!=定.后续.at(0).局部 || 值!=(数==4 ? 定.后续.at(1).局部 : "-"))return;
                内容已核=true;
            } else if (支持 && 令=="网角色") {
                if (数>=2) { 支持=false; continue; }
                auto& 角=定.位置[数++];
                if (!(字>>角.局部>>角.种类>>角.用途>>角.基数>>角.类别) || 字>>余) 支持=false;
            } else if (令!="网词" && 令!="网槽" && 令!="网按角色出现数" &&
                       令!="网按角色先后" && 令!="网语法依据") 支持=false;
        }
        if (流.bad() || 项 || 组.项_.empty()) { 回.状态=判::材料缺失; return; }
        回.组=std::move(组);
        回.状态=判::就绪;
        回.步骤=步::交付;
    });
}
重构_模式签发结果 重构_语法初始化::签发二元模式(const 重构_语言类& 语言,重构_不可变材料类& 材料,
    重构_词条类& 词条,const 重构_句型类& 句型,const 重构_语法类& 语法,重构_材料身份 原文,const 重构_表达模式类* 子句,重构_语法类* 首建规则,bool 含入站) noexcept {
    return 受理<重构_模式签发结果>([&](重构_模式签发结果& 回) {
        回.状态=判::输入非法;
        if (&语言.材料_!=&材料 || &词条.语言_!=&语言 || &词条.材料_!=&材料 ||
            &句型.语言_!=&语言 || &语法.语言_!=&语言) return;
        auto 故障=[&](答& 实){ static_cast<答&>(回)=std::move(实); };
        auto 锚=签发二元陈述(语言,原文,子句!=nullptr,含入站);
        if (!锚.组) { 故障(锚); return; }
        auto 文=材料.获取材料(原文);
        if (!文.信息) { 故障(文); return; }
        auto 中=语言.按登记键查询("zh-CN");
        if (!中.信息) { 故障(中); return; }
        auto 合=材料.读取规范化合同();
        if (!合.信息) { 故障(合); return; }
        auto 语=中.信息->身份;
        重构_模式组 组;
        组.归属_=&语言;
        std::istringstream 流(文.信息->原文);
        std::string 行;
        std::vector<std::vector<std::string>> 引用;
        std::vector<std::string> 所需;
        for (auto& 据 : 锚.组->声明()) {
            while (回.当前行<据.行) {
                if (!std::getline(流,行)) return;
                ++回.当前行;
            }
            auto 查=句型.按标识读取(据.定义.标识);
            if (!查.信息) { 故障(查); return; }
            if (查.信息->定义!=据.定义) { 回.状态=判::引用冲突; return; }
            auto& 记=组.项_.emplace_back();
            auto& 定=记.定义;
            记.原文=原文; 记.行=据.行; 记.版本=据.版本;
            定.语种=语.编码; 定.句型=查.信息->身份.编码;
            std::istringstream 首(行);
            std::string 令,名;
            if (!(首>>令>>名>>定.标识) || 令!="含义网模式" || 名!=据.定义.标识 || 定.标识=="-") return;
            auto& 列=引用.emplace_back();
            while (std::getline(流,行)) {
                ++回.当前行;
                std::istringstream 字(行);
                std::string 余;
                if (!(字>>令)) continue;
                if (令=="结束含义网模式") break;
                if (令=="网槽") {
                    auto& 槽=定.组成.emplace_back();
                    if (!(字>>槽.槽>>槽.角色) || 字>>余) return;
                } else if (令=="网词") {
                    std::string 面;
                    if (!(字>>面) || 字>>余) return;
                    auto 材=材料.取得词面(*文.信息,回.当前行,面);
                    if (!材.信息) { 故障(材); return; }
                    auto 词=重构_世界树引用组合::建立或取得词条(词条,{语,合.信息->字节精确.身份,材.信息->身份,面});
                    if (!词.信息) { 故障(词); return; }
                    定.组成.push_back({词.信息->身份.编码});
                } else if (令=="网按角色出现数" || 令=="网按角色先后" || (子句 && 令=="网按子项模式")) {
                    if (!(字>>名)) return;
                    列.push_back(名);
                    所需.push_back(名);
                }
            }
            if (令!="结束含义网模式") return;
        }
        if (!所需.empty()) {
            回.所求规则=所需;
            auto 应=签发角色规则(语言,语法,原文,所需,子句);
            if (!应.声明) { 故障(应); return; }
            if(首建规则){
                if(首建规则!=&语法 || 子句){回.状态=判::输入非法;return;}
                auto 批=首建规则->登记规则组(*应.声明);
                if(批.完成数!=应.声明->规则().size()){
                    故障(批);if(回.状态==判::就绪)回.状态=判::内部不一致;return;
                }
            }
            std::map<std::string,基础数据::稳定码> 码;
            for (auto& 项 : 应.声明->规则()) {
                auto 查=语法.按编号读取(语,项.定义.编号);
                if (!查.信息) { 故障(查); return; }
                if (查.信息->声明.定义!=项.定义) { 回.状态=判::引用冲突; return; }
                码.emplace(项.定义.编号,查.信息->身份.编码);
            }
            for (size_t i=0;i<引用.size();++i)
                for (auto& 名 : 引用[i]) 组.项_[i].定义.规则.push_back(码.at(名));
        }
        回.组=std::move(组);
        回.状态=判::就绪;
        回.步骤=步::交付;
    });
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
答 重构_语法初始化::首建简单句(const 重构_语言类& 语,重构_不可变材料类& 材,
    重构_词条类& 词,const 重构_句型类& 句,重构_语法类& 法,重构_材料身份 源,
    const 重构_表达模式类& 模,重构_关系概念类& 关,const 重构_签发服务& 主) noexcept {
    return 受理<答>([&](答& 回){
        if(!模.首建_ || &模.语言_!=&语 || &模.句型_!=&句 || &模.语法_!=&法 ||
           &模.词条_!=&词){回.状态=判::输入非法;return;}
        auto 拒=[&](答& 错){回=std::move(错);if(回.状态==判::就绪)回.状态=判::内部不一致;};
        for(int 编:{1,4}){
            const 重构_规范连接 选{重构_关系所有者::存在,编};
            auto 定=关.建立或取得基础定义(主,选);
            if(!定.信息){拒(定);return;}
            auto 述=关.建立或取得基础陈述(主,选);
            if(!述.信息){拒(述);return;}
            if(述.信息->定义.身份.编码!=定.信息->身份.编码){回.状态=判::引用冲突;return;}
        }
        // 旧自键只识别种子出处，实际用同库定义身份，逐叶核原编号。
        const auto 目=关.已签发目录(),取值=关.当前取值组();
        if(目.size()<=40 || 取值.empty()){回.状态=判::材料缺失;return;}
        for(const auto& [选,号]:std::array{std::pair{目[1],"B021-1"},std::pair{目[39],"B023-1"},
            std::pair{目[40],"B025-1"},std::pair{取值.front(),"C030-1"}}){
            auto 项=关.建立或取得基础定义(主,选);
            if(!项.信息){拒(项);return;}
            if(项.信息->签名.正式编号!=号){回.状态=判::引用冲突;return;}
        }
        auto 确认=取单值问式(语,材,词,源,true);
        if(!确认.问式){拒(确认);return;}
        auto 形=签发二元陈述(语,源,false,true);
        if(!形.组){拒(形);return;}
        std::set<std::string> 见;
        std::size_t i=0;
        for(const auto& 项:形.组->声明()){
            if(见.insert(项.定义.标识).second){
                auto 锚=句.登记(*形.组,i);
                if(!锚.信息){拒(锚);return;}
            }
            ++i;
        }
        auto 发=签发二元模式(语,材,词,句,法,源,nullptr,&法,true);
        if(!发.组){拒(发);return;}
        if(见.size()!=6 || i!=33 || 发.组->声明().size()!=i){回.状态=判::材料缺失;return;}
        std::set<基础数据::稳定码> 已见;
        for(std::size_t j=0;j<i;++j){
            auto 登=模.登记(*发.组,j);
            if(!登.信息){拒(登);return;}
            if(登.信息->定义!=发.组->声明()[j].定义 || !已见.insert(登.信息->身份.编码).second){
                回.状态=判::引用冲突;return;
            }
        }
        回.状态=判::就绪;
    });
}
}

#include "../领域/结构.表达组织.h"
namespace 海中鱼巣 {
重构_模式结果 重构_语法初始化::办理引述模式(重构_语法类& 语法,const 重构_表达模式类& 模,重构_不可变材料类& 材,
    重构_词条类& 词,const 重构_组织定义& 组织,重构_材料身份 首建原文) noexcept {
    return 受理<重构_模式结果>([&](重构_模式结果& 回){
        using 码=基础数据::稳定码;
        const bool 述=组织.标识=="原服务当前能力陈述";
        const std::string_view 编号=述 ? "任务陈述.当前无法履行服务" : "正式信息字段.同窗原句引述填项";
        const bool 建=首建原文.编码!=码{};
        auto 错=[&](答& 事){static_cast<答&>(回)=std::move(事);};
        回.状态=判::引用冲突;
        if(!模.就绪_ || 模.首建_!=建 || &模.词条_!=&词 || &模.语言_.材料_!=&材 ||
           &语法!=&模.语法_ || 组织.句型==码{} ||
           (述 ? (组织.用途!="陈述" || 组织.对象!="外部服务结果" ||
                  组织.取材[0].参数!="说话者" || 组织.取材[1].参数!="需求D") :
                 (组织.标识!="询问需求字段" || 组织.用途!="疑问" || 组织.对象!="需求字段" ||
                  组织.取材[2].参数!="需求字段值域概念")))return;
        auto 中=模.语言_.按登记键查询("zh-CN");
        if(!中.信息)return 错(中);
        const auto 语=中.信息->身份;
        auto 查=模.句型_.按码读取({组织.句型});
        if(!查.信息)return 错(查);
        const auto& 句=*查.信息;
        const auto& 型=句.定义;
        if(!型.合法() || (述 ? 型.标识!="SC-任务-服务反馈" :
            (型.标识!="SC-信息取值-填项" || !型.取材() || 型.后续.size()!=3)) ||
           句.行<=0 || 句.原文.编码==码{})return;
        if(!建){
            auto 读=模.按键读取(语,句.身份,编号);
            if(!读.信息)return 错(读);
            if(读.信息->行!=句.行 || 读.信息->原文.编码!=句.原文.编码 || 读.信息->版本!=句.版本)return;
            回=std::move(读);return;
        }
        if(首建原文.编码!=句.原文.编码)return;
        auto 文=材.获取材料(句.原文);
        if(!文.信息)return 错(文);
        auto 合=材.读取规范化合同();
        if(!合.信息)return 错(合);
        std::istringstream 流(文.信息->原文);
        std::string 行;
        for(std::int64_t i=1;i<句.行;++i)if(!std::getline(流,行))return;
        auto 一行=[&](std::initializer_list<std::string_view> 应){
            if(!std::getline(流,行))return false;
            std::istringstream 列(行);
            std::string 项;
            for(auto 值:应)if(!(列>>项) || 项!=值)return false;
            return !(列>>项);
        };
        if(述){
            auto& A=型.位置[0];auto& D=型.位置[1];
            if(!一行({"含义网模式",型.标识,编号,句.版本,型.种类,型.目的}) ||
               !一行({"句型基元",型.基元,A.局部,D.局部}))return;
            for(auto& r:型.位置)if(!一行({"网角色",r.局部,r.种类,r.用途,r.基数,r.类别}))return;
            const std::array<std::string,1> 需{"网.服务事项.需求.恰一"};
            if(!一行({"网按角色出现数",需[0],D.局部,"1","1"}) ||
               !一行({"网语法依据",需[0],"GR-A01","zh-base-grammar-v1"}))return;
            auto 应=签发角色规则(模.语言_,语法,句.原文,需);
            if(!应.声明)return 错(应);
            auto 批=语法.登记规则组(*应.声明);
            if(批.完成数!=1)return 错(批);
            auto 据=语法.按编号读取(语,需[0]);
            if(!据.信息)return 错(据);
            重构_模式组 组;组.归属_=&模.语言_;
            auto& 记=组.项_.emplace_back();
            记.原文=句.原文;记.行=句.行;记.版本=句.版本;
            auto& 定=记.定义;
            定.标识=编号;定.语种=语.编码;定.句型=句.身份.编码;
            定.规则.push_back(据.信息->身份.编码);
            std::string 上词,右界;
            bool 槽=false;
            for(auto 行号=句.行+6;std::getline(流,行);++行号){
                std::istringstream 列(行);
                std::string 令,面,余;
                if(!(列>>令))return;
                if(令=="结束含义网模式"){
                    if(!槽 || !右界.empty() || 列>>余)return;
                    回=模.登记(组,0);return;
                }
                if(令=="网槽"){
                    if(槽 || !(列>>面>>余) || 面!="D" || 余!=D.局部 || 列>>令 ||
                       !std::getline(流,行))return;
                    std::istringstream 界(行);++行号;
                    if(!(界>>令>>面>>余>>右界) || 令!="网槽界" || 面!=D.局部 || 余!=上词 || 界>>余)return;
                    定.组成.push_back({{},"D",D.局部});槽=true;continue;
                }
                if(令!="网词" || !(列>>面) || 列>>余 || (!右界.empty() && 面!=右界))return;
                上词=面;右界.clear();
                auto 料=材.取得词面(*文.信息,行号,面);
                if(!料.信息)return 错(料);
                auto W=重构_世界树引用组合::建立或取得词条(词,{语,合.信息->字节精确.身份,料.信息->身份,面});
                if(!W.信息)return 错(W);
                定.组成.push_back({W.信息->身份.编码});
            }
            return;
        }
        const auto& 主=型.后续[0].局部;
        const auto& 特=型.后续[1].局部;
        if(!一行({"含义网模式",型.标识,编号,句.版本,型.种类,型.目的}) ||
           !一行({"句型态度","询问","填项内容","询问者",型.位置[0].局部,"受询者",型.位置[1].局部}) ||
           !一行({"句型基元",型.基元,主,特,型.后续[2].局部}))return;
        auto 角色=[&](const 重构_句型角色& r){
            return 一行({"网角色",r.局部,r.种类,r.用途,r.基数,r.类别});
        };
        for(auto& r:型.位置)if(!角色(r))return;
        for(auto& r:型.后续)if(!角色(r))return;
        std::array<std::string,3> 面;
        for(size_t j=0;j<面.size();++j){
            if(!std::getline(流,行))return;
            std::istringstream 列(行);
            std::string 令,余;
            if(!(列>>令>>面[j]) || 令!="网词" || 列>>余)return;
            if((j==0 && !一行({"网槽","D",主})) || (j==1 && !一行({"网槽","FT",特})))return;
        }
        if(!一行({"结束含义网模式"}))return;
        重构_模式组 组;
        组.归属_=&模.语言_;
        auto& 记=组.项_.emplace_back();
        记.原文=句.原文;记.行=句.行;记.版本=句.版本;
        auto& 定=记.定义;
        定.标识=编号;定.语种=语.编码;定.句型=句.身份.编码;
        for(std::int64_t j=0;j<3;++j){
            auto 料=材.取得词面(*文.信息,句.行+8+2*j,面[j]);
            if(!料.信息)return 错(料);
            auto W=重构_世界树引用组合::建立或取得词条(词,{语,合.信息->字节精确.身份,料.信息->身份,面[j]});
            if(!W.信息)return 错(W);
            定.组成.push_back({W.信息->身份.编码});
            if(j==0)定.组成.push_back({{},"D",主});
            if(j==1)定.组成.push_back({{},"FT",特});
        }
        回=模.登记(组,0);
        if(回.信息 && (回.信息->行!=句.行 || 回.信息->原文.编码!=句.原文.编码 ||
           回.信息->版本!=句.版本)){回.信息.reset();失败(回,判::引用冲突);}
    });
}
}

#include "../领域/需求.目标材料.h"
namespace 海中鱼巣 {
重构_结构回执 重构_语法初始化::办理目标形式词义(const 重构_语言类& 语,重构_不可变材料类& 材,
    重构_词条类& 词,const 重构_先天概念类& 图,基础数据::稳定码 域,bool 建,基础数据::稳定码& 相等词) noexcept {
    return 受理<答>([&](答& 回){
        if(&语.材料_!=&材 || &词.语言_!=&语 || 语.首建_!=建){回.状态=判::输入非法;return;}
        auto 中=语.按登记键查询("zh-CN");
        if(!中.信息){回=std::move(中);return;}
        auto 合=材.读取规范化合同();
        if(!合.信息){回=std::move(合);return;}
        const auto 中文=中.信息->身份;
        const auto 合同=合.信息->字节精确.身份;
        // 4181 §4.1 的同域标量相等。这里只核词条来源，404 不是枚举，语义须结合所问 FT 和实际参照恢复。
        重构_词条结果 等;
        if(建){
            auto 面=材.取声明词面("4181","47ddcdfbaa6d5eb4e419be5d3301b9b7155bc122",48,"相等",true);
            if(!面.信息){回=std::move(面);return;}
            等=重构_世界树引用组合::建立或取得词条(词,{中文,合同,面.信息->身份,"相等"});
        }else 等=词.按片段查询(中文,合同,"相等");
        if(!等.信息){回=std::move(等);return;}
        相等词=等.信息->身份.编码;
        constexpr auto 文档="装配.普通应用.cpp";
        constexpr auto 版本="b826e28f82f7dd7c5f5af79f20b1a3fb6161765b";
        struct 声明 {const char* 面;新需求目标形式 形式;int 行;};
        constexpr 声明 表[]={{"值",新需求目标形式::值,8471},{"值目标",新需求目标形式::值,8471},
            {"变化方向",新需求目标形式::变化方向,8472}};
        for(const auto& x:表){
            重构_词条结果 W;
            if(建){
                auto 面=材.取声明词面(文档,版本,x.行,x.面,true);
                if(!面.信息){回=std::move(面);return;}
                W=重构_世界树引用组合::建立或取得词条(词,{中文,合同,面.信息->身份,x.面});
            }else W=词.按片段查询(中文,合同,x.面);
            if(!W.信息){回=std::move(W);return;}
            重构_枚举词义 义{{},W.信息->身份.编码,域,static_cast<std::int64_t>(x.形式),
                std::string(文档)+"@"+版本+"#"+std::to_string(x.行)};
            auto 查=语.办枚举义(词,图,中文,义.词,412,域,建 ? &义 : nullptr,nullptr);
            if(!查.项){回=std::move(查);return;}
            if(std::none_of(查.项->begin(),查.项->end(),[&](const auto& 项){
                return 项.成员==义.成员 && 项.出处==义.出处;
            })){回.状态=判::材料缺失;return;}
        }
        回.状态=判::已读;回.步骤=步::交付;
    });
}
}

namespace 海中鱼巣 {
// ARCH-L3-01 v0.41，保留原 S11 问法，替换目标子项。知识与词条同库独读。
重构_结构回执 重构_语法初始化::核显式比较(const 重构_语言类& 语言,重构_不可变材料类& 材,
    const 重构_词条类& 词,基础数据::稳定码 相等词,bool 建,重构_单值问式& 式,const 重构_表达组织类& 组织) noexcept {
    return 受理<答>([&](答& 回){
        using 码=基础数据::稳定码;
        constexpr auto 证="ARCH-L3-01-v0.41";
        constexpr auto 文="知识 S11需求确认-显式同域相等\n用途 SC-需求确认-单值 主张成立与否\n"
            "内嵌 S11需求内嵌-达到单值 目标子项替换 S03需求目标-同域相等\n"
            "目标 主体 的 特征类型 与 准确值 相等\n比较 目标判断 实际B 目标A 同域精确相等\n"
            "单位 H-AGR-FTUNIT-01\n结束";
        auto 据=材.取声明原文(证,文,建,nullptr);
        if(!据.信息){回=std::move(据);return;}
        回.状态=判::引用冲突;
        if(据.信息->来源.文档!=证 || 据.信息->原文!=文 || 相等词==码{})return;
        std::istringstream 行流(据.信息->原文);
        std::string 行;
        for(int i=0;i<4;++i)if(!std::getline(行流,行))return;
        std::istringstream 项(行);
        std::string 类,主体,属,型,介,值,谓,余;
        if(!(项>>类>>主体>>属>>型>>介>>值>>谓) || (项>>余) || 类!="目标" ||
           主体!="主体" || 型!="特征类型" || 值!="准确值" || 属!=式.面[1])return;
        auto 中=语言.按登记键查询("zh-CN");
        if(!中.信息){回=std::move(中);return;}
        auto 合=材.读取规范化合同();
        if(!合.信息){回=std::move(合);return;}
        const auto 语=中.信息->身份;
        const auto 键=合.信息->字节精确.身份;
        if(语.编码!=式.语种 || 键.编码!=式.合同)return;
        auto 等=词.按片段查询(语,键,谓);
        if(!等.信息){回=std::move(等);return;}
        if(等.信息->身份.编码!=相等词)return;
        auto 引=词.按片段查询(语,键,介);
        if(!引.信息 && 建 && 引.状态==判::未找到){
            auto 面=材.取声明词面(证,"eba39a2b2078b69906f4718757d2fc67769aae18",182,介,true);
            if(!面.信息){回=std::move(面);return;}
            引=重构_世界树引用组合::建立或取得词条(词,{语,键,面.信息->身份,介});
        }
        if(!引.信息){回=std::move(引);return;}
        if(引.信息->身份.编码==相等词)return;
        式.比较出处=据.信息->身份.编码;式.引介词=引.信息->身份.编码;式.相等词=相等词;
        式.引介=std::move(介);式.比较面=std::move(谓);
        if(&组织.句_.语言_!=&语言 || 式.据行[4]<=0)return;
        重构_句型记录 句{};
        句.定义.标识="SC-需求确认-单值";句.定义.种类="需求";句.定义.目的="是非问";句.定义.基元="信息请求";
        句.定义.位置[0]={"H","子含义引用","被询内容","必要","子含义"};
        句.行=式.据行[4];句.原文={式.出处};句.版本="S11需求确认-单值";
        auto 句回=组织.句_.处理(句.定义.标识,{},建 ? &句 : nullptr);
        if(!句回.信息){回=std::move(句回);return;}
        if(句回.信息->原文.编码!=式.出处 || 句回.信息->定义!=句.定义 ||
           句回.信息->版本!=句.版本 || 句回.信息->行!=句.行)return;
        式.句型=句回.信息->身份.编码;
        constexpr auto 组织文=R"HY(组织 整条需求内容确认 疑问 原被认知需求 对同版需要取确定回应 必需不足
句型 SC-需求确认-单值
取材 绑定参数 原被认知需求
取材 读原版本 目标完整内容
取材 组织命题 S11需求确认-显式同域相等
对应 H 被询内容
结束)HY";
        auto 组织据=材.取声明原文("ARCH-L3-01-v0.42",组织文,建,nullptr);
        if(!组织据.信息){回=std::move(组织据);return;}
        重构_组织定义 定{};
        定.标识="整条需求内容确认";定.用途="疑问";定.对象="原被认知需求";定.条件="对同版需要取确定回应";
        定.缺材="必需不足";定.对应[0]=句.定义.位置[0].用途;定.来源=组织据.信息->身份.编码;
        定.行=188;定.句型=式.句型;
        定.取材[0]={"绑定参数",定.对象};定.取材[1]={"读原版本","目标完整内容"};
        定.取材[2]={"组织命题","S11需求确认-显式同域相等"};
        auto 组=组织.办(定.标识,{},建 ? &定 : nullptr);
        if(!组.信息){回=std::move(组);return;}
        if(*组.信息!=定)return;
        式.组织=组.身份;
        constexpr auto 助文=R"HY(组织 整条需求求助澄清 疑问 原被认知需求 对同版已确认需要取求助回应 必需不足
句型 SC-需求确认-单值
取材 绑定参数 原被认知需求
取材 读原版本 目标完整内容
取材 组织命题 S11求助澄清-显式同域相等
对应 H 被询内容
结束)HY";
        auto 助据=材.取声明原文("ARCH-L3-01-v0.44",助文,建,nullptr);
        if(!助据.信息){回=std::move(助据);return;}
        定.标识="整条需求求助澄清";定.条件="对同版已确认需要取求助回应";
        定.取材[2].参数="S11求助澄清-显式同域相等";
        定.行=199;定.来源=助据.信息->身份.编码;
        auto 助=组织.办(定.标识,{},建 ? &定 : nullptr);
        if(!助.信息){回=std::move(助);return;}
        if(*助.信息!=定 || 助.身份==式.组织)return;
        式.求助组织=助.身份;
        for(const auto& [行,面]:{std::pair{196,"确认"},std::pair{197,"不确认"},std::pair{200,"需要帮助使"},std::pair{201,"需要帮助"},std::pair{202,"不需要帮助"}}){
            auto 见=词.按片段查询(语,键,面);
            if(!见.信息 && 建 && 见.状态==判::未找到){
                auto 据词=行>=200 ? 材.取声明词面("ARCH-L3-01-v0.44","b2257b2977338c6ded3bfd556966d94ae6041a56",行,面,true) : 材.取声明词面("ARCH-L3-01-v0.43","3f7ac3ee759be2eab559ecf2233aa28c6caf5e57",行,面,true);
                if(!据词.信息){回=std::move(据词);return;}
                见=重构_世界树引用组合::建立或取得词条(词,{语,键,据词.信息->身份,面});
            }
            if(!见.信息){回=std::move(见);return;}
            if(行==200)式.求助引介=面;
        }
        回.状态=判::已读;
    });
}

重构_单值问式结果 重构_语法初始化::取单值问式(const 重构_语言类& 语言,重构_不可变材料类& 材,
    const 重构_词条类& 词,重构_材料身份 源,bool 首建) noexcept {
    return 受理<重构_单值问式结果>([&](重构_单值问式结果& 回){
        auto 错=[&](答& r){static_cast<答&>(回)=std::move(r);if(回.状态==判::已读)回.状态=判::内部不一致;};
        auto 中=语言.按登记键查询("zh-CN");
        if(!中.信息)return 错(中);
        auto 文=材.获取材料(源);
        if(!文.信息)return 错(文);
        auto 合=材.读取规范化合同();
        if(!合.信息)return 错(合);
        回.状态=判::引用冲突;
        if(文.信息->用途!=重构_条款::接入原文 || 文.信息->来源.文档!="最小语言知识种子" ||
           文.信息->原文.find('\0')!=std::string::npos)return;
        const auto 语=中.信息->身份;
        const auto 键=合.信息->字节精确.身份;
        重构_单值问式 规{源.编码,语.编码,键.编码};
        // 仅解释该构式的具名三层映射。声明编号只定位出处，不作为关系实例。
        using 行项=std::pair<std::int64_t,std::string>;
        std::array<std::vector<行项>,4> 段;
        const std::array<std::string_view,4> 起{"知识 S03需求目标-达到单值","知识 S11需求内嵌-达到单值",
            "知识 S11需求确认-单值","结构概念 SC-需求确认-单值 需求 是非问 信息请求"};
        std::istringstream 流(文.信息->原文);
        std::size_t 当前=段.size();
        std::int64_t 行{};
        for(std::string s;std::getline(流,s);){
            ++行;
            if(!s.empty() && s.back()=='\r')s.pop_back();
            if(当前!=段.size()){
                if(s==(当前==3?"结束模式":"结束"))当前=段.size();
                else 段[当前].emplace_back(行,s);
                continue;
            }
            if(s.starts_with("语法 H-AGR-FTUNIT-01 ")){
                if(规.据行[3] || s!="语法 H-AGR-FTUNIT-01 一致 数值单位来源 由唯一FT定义隐含")return;
                规.据行[3]=行;
            }
            for(std::size_t i=0;i<起.size();++i)if(s==起[i]){
                auto& 行号=规.据行[i==3?4:i];
                if(行号)return;
                行号=行;当前=i;break;
            }
        }
        if(当前!=段.size() || !规.据行[3])return;
        std::array<std::int64_t,4> 词行{};
        for(std::size_t i=0;i<段.size();++i){
            std::size_t j{};
            auto 核=[&](std::string_view 句){return j<段[i].size() && 段[i][j++].second==句;};
            auto 读词=[&](std::size_t k,std::string_view 前){
                if(j>=段[i].size())return false;
                auto& [位,句]=段[i][j++];
                if(!句.starts_with(前))return false;
                词行[k]=位;规.面[k]=句.substr(前.size());
                return !规.面[k].empty() && 规.面[k].find_first_of(" \t")==std::string::npos;
            };
            if(i==3){
                if(!核("角色含义 H 子含义引用 被询内容 子含义 必要") || !核("结束概念") ||
                   !核("模式 SC-需求确认-单值 汉语 H") || !核("模式知识 S11需求确认-单值") ||
                   !核("知识角色映射 H 0") || !核("映射 H H") || !核("组成 槽 H") ||
                   !核("组成 词 "+规.面[3]) || !核("语法引用 H-AGR-FTUNIT-01") || j!=段[i].size())return;
                continue;
            }
            if(!核(i==2?"目的 提问":"目的 陈述") || !核("图根 1"))return;
            if(i==2 && (!核("图节点 1 信息请求 提问范围 主张成立与否") || !核("图角色 1 0 子含义引用 子含义") ||
               !核("图参数 1 被询内容 0") || !核("图边 1 0 被询内容 2")))return;
            if(i){
                auto n=std::to_string(i);
                if(!核("图节点 "+n+" 需求描述 "+(i==1?"普通陈述":"提问范围")) ||
                   !核("图角色 "+n+" 0 领域对象引用 存在") || !核("图角色 "+n+" 1 子含义引用 子含义") ||
                   !核("图参数 "+n+" 主体 0") || !核("图参数 "+n+" 目标内容 1") ||
                   !核("图边 "+n+" 1 需求目标 "+std::to_string(i+1)))return;
            }
            auto n=std::to_string(i+1);
            if(!核("图节点 "+n+" 特征描述 "+(i?"需求目标范围":"普通陈述")+" 准确值") ||
               !核("图角色 "+n+" 0 领域对象引用 存在") || !核("图角色 "+n+" 1 特征类型引用 I64标量特征类型") ||
               !核("图参数 "+n+" 主体 0") || !核("图参数 "+n+" 特征类型 1") ||
               !核("图角色 "+n+" 2 准确值 十进制整数") || !核("图参数 "+n+" 特征值 2"))return;
            if(i==0 && (!核("项 0 图角色 1 0 明确对象描述") || !读词(1,"项 1 词 ") ||
               !核("项 2 图角色 1 1 名称表达") || !读词(2,"项 3 词 ") || !核("项 4 图角色 1 2 类型化字面值")))return;
            if(i==1 && (!核("项 0 图角色 1 0 明确对象描述") || !读词(0,"项 1 词 ") ||
               !核("项 2 图子规则 1 1 S03需求目标-达到单值 2.0:1.0 2.1:1.1 2.2:1.2")))return;
            if(i==2 && (!核("项 0 图子规则 1 0 S11需求内嵌-达到单值 2.0:1.0 3.0:2.0 3.1:2.1 3.2:2.2") ||
               !读词(3,"项 1 词 ")))return;
            if(j!=段[i].size())return;
        }
        for(std::size_t i=0;i<规.面.size();++i){
            auto& 面=规.面[i];
            auto W=词.按片段查询(语,键,面);
            if(!W.信息 && W.状态==判::未找到 && 首建){
                auto 料=材.取得词面(*文.信息,词行[i],面);
                if(!料.信息)return 错(料);
                W=重构_世界树引用组合::建立或取得词条(词,{语,键,料.信息->身份,面});
            }
            if(!W.信息)return 错(W);
            规.词[i]=W.信息->身份.编码;
        }
        回.问式.emplace(std::move(规));回.状态=判::已读;
    });
}
}
