#include "结构.表达模式.h"
#include <set>

namespace 海中鱼巣 {
using namespace 定键内部;
using namespace 基础数据;
namespace {
constexpr std::array<const char*,15> 模式键{
    类型标记,"HY-Ego/7232/表达模式类型/v1",
    "HY-Ego/7232/表达模式标识/v1",
    "HY-Ego/7232/模式所属语种/v1",
    "HY-Ego/7232/模式句型/v1",
    "HY-Ego/7232/模式出处/v1",
    "HY-Ego/7232/模式行/v1",
    "HY-Ego/7232/模式批次/v1",
    "HY-Ego/7232/固定词出现类型/v1",
    "HY-Ego/7232/模式槽类型/v1",
    "HY-Ego/7232/规则出现类型/v1",
    "HY-Ego/7232/模式词条/v1",
    "HY-Ego/7232/模式槽名/v1",
    "HY-Ego/7232/模式角色/v1",
    "HY-Ego/7232/模式规则/v1"};
}
答 重构_表达模式类::初始化(重构_引导方式 方式) noexcept {
    就绪_=false;
    return 受理<答>([&](答& 回){
        if (!语言_.就绪_ || !句型_.就绪_ || !语法_.就绪_ || !词条_.就绪_) { 回.状态=判::未初始化; return; }
        首建_=方式==重构_引导方式::受控首建;
        if (&句型_.语言_!=&语言_ || &语法_.语言_!=&语言_ || &词条_.语言_!=&语言_ ||
            &语言_.库_!=&词条_.库_ || &词条_.材料_!=&语言_.材料_ || (首建_ && !语言_.首建_)) {
            回.状态=判::输入非法; return;
        }
        就绪_=初始化键(语言_.库_,方式,模式键,键_,回,{},std::array<std::size_t,1>{2});
    });
}

重构_模式结果 重构_表达模式类::登记(const 重构_模式组& 组,std::size_t i) const noexcept {
    if (!组.归属_ || 组.归属_!=&语言_ || i>=组.项_.size()) {
        重构_模式结果 回;
        回.状态=组.归属_ ? 判::输入非法 : 判::材料缺失;
        return 回;
    }
    auto& 项=组.项_[i];
    return 处理({},{项.定义.语种},{项.定义.句型},项.定义.标识,&项);
}

重构_模式结果 重构_表达模式类::处理(重构_模式身份 点,重构_语言身份 语,重构_句型身份 句,
    std::string_view 名,const 重构_模式记录* 入,变化组* 保护,bool 作为子项) const noexcept {
    return 受理<重构_模式结果>([&](重构_模式结果& 回){
        if (!就绪_) { 回.状态=判::未初始化; return; }
        auto& 库=语言_.库_;
        读取请求 求;
        读取结果 读;
        变化组 组;
        auto 范围=[&](稳定码 语种,稳定码 锚,std::string_view 号) {
            return 编号范围(键_[2],号,{{键_[3],字段内容{语种}},{键_[4],字段内容{锚}}});
        };
        auto 故障=[&](答& 实){ static_cast<答&>(回)=std::move(实); return false; };
        auto 依赖=[&](const 重构_模式记录& 项) {
            auto& 定=项.定义;
            auto 锚=句型_.处理({},{定.句型},nullptr,&组);
            if (!锚.信息) return 故障(锚);
            const bool 双=锚.信息->定义.双子句();
            if (保护 && 作为子项 && (双 || 定.组成.size()<=2)) { 回.状态=判::引用冲突; return false; }
            auto& 位=锚.信息->定义.位置;
            std::set<std::string> 槽,角色;
            std::set<稳定码> 词,规则;
            for (auto& 元 : 定.组成) {
                if (元.词条!=稳定码{}) {
                    if (!元.槽.empty() || !元.角色.empty()) { 回.状态=判::损坏; return false; }
                    if (!词.insert(元.词条).second) continue;
                    auto 实=词条_.依赖读取({元.词条},&组);
                    if (!实.信息) return 故障(实);
                    if (保护 && 作为子项) {
                        auto 文=语言_.材料_.获取材料(实.信息->词面);
                        if (!文.信息) return 故障(文);
                        auto& 面=文.信息->原文;
                        if (面.empty() || 面=="。" || 面=="？" || 面=="！" || 面=="." || 面=="?" || 面=="!") {
                            回.状态=判::引用冲突; return false;
                        }
                    }
                    if (实.信息->语言.编码!=定.语种) { 回.状态=判::引用冲突; return false; }
                } else if (元.槽.empty() || !槽.insert(元.槽).second || !角色.insert(元.角色).second) {
                    回.状态=判::损坏; return false;
                }
            }
            const auto& 其余=锚.信息->定义.后续;
            if (角色.size()!=位.size()+其余.size() || !角色.contains(位[0].局部) || !角色.contains(位[1].局部)) {
                回.状态=判::引用冲突; return false;
            }
            for(const auto& 后:其余)if(!角色.contains(后.局部)){回.状态=判::引用冲突;return false;}
            std::set<std::string> 恰一;
            std::set<std::string> 子位;
            std::set<稳定码> 已核子;
            for (auto 码 : 定.规则) {
                if (!规则.insert(码).second) { 回.状态=判::重复; return false; }
                auto 实=语法_.处理({},{},{码},nullptr,&组);
                if (!实.信息) return 故障(实);
                auto& 约=实.信息->声明.定义.约束;
                if (auto* 子=std::get_if<重构_子模式约束>(&约)) {
                    if (!双 || 实.信息->语种.编码!=定.语种 || !角色.contains(子->局部) || !子位.insert(子->局部).second) {
                        回.状态=判::引用冲突; return false;
                    }
                    if (已核子.insert(子->子模式).second) {
                        auto 叶=处理({子->子模式},{},{},{},nullptr,&组);
                        if (!叶.信息) return 故障(叶);
                        if (叶.信息->定义.语种!=定.语种) { 回.状态=判::引用冲突; return false; }
                    }
                    continue;
                }
                auto* 次=std::get_if<重构_角色出现数>(&约);
                if(锚.信息->定义.入站需要() && (!次 || 次->最少!=1 || 次->最多!=1 ||
                    !实.信息->声明.定义.依据 || !恰一.insert(次->局部).second)){
                    回.状态=判::引用冲突;return false;
                }
                auto* 序=std::get_if<重构_角色先后>(&约);
                if (实.信息->语种.编码!=定.语种 || !(次 ? 角色.contains(次->局部) :
                    序 && 角色.contains(序->前) && 角色.contains(序->后))) { 回.状态=判::引用冲突; return false; }
            }
            if(锚.信息->定义.入站需要() && 恰一!=角色){回.状态=判::材料缺失;return false;}
            if (双 && 子位!=角色) { 回.状态=判::引用冲突; return false; }
            const auto 源=项.原文.编码;
            auto& 材=语言_.材料_.键_;
            求.项={读取项{宿主字段项{源,键_[0]}},读取项{宿主字段项{源,材[7]}},
                读取项{宿主字段项{定.语种,键_[0]}}};
            if (!取保护(库,求,读,组,回) || !核引用(读.逐项[0],源,键_[0],材[2],回) ||
                !核引用(读.逐项[2],定.语种,键_[0],语言_.键_[2],回)) return false;
            auto* 值=条文内部::取值(读.逐项[1],源,材[7],回);
            if (!值) return false;
            auto* 摘=std::get_if<std::string>(值);
            if (!摘 || 摘->size()!=64 || 项.行<=0 || 定.标识.empty()) { 回.状态=判::损坏; return false; }
            return true;
        };
        回.步骤=步::定位;
        const bool 按码=点.编码!=稳定码{};
        if (!按码) {
            if (语.编码==稳定码{} || 句.编码==稳定码{} || 名.empty() || 名.find('\0')!=名.npos) {
                回.状态=判::输入非法; return;
            }
            求.项={范围(语.编码,句.编码,名)};
            if (!取保护(库,求,读,组,回)) return;
            if (读.逐项[0].empty()) {
                if (!入 || !首建_) { 回.状态=判::未找到; return; }
                std::get<集合要求>(组.前提.front()).最终唯一=true;
                if (!依赖(*入)) return;
                组.项.push_back(变化项{新节点{}});
                本片位置 本{0};
                auto 加=[&](size_t i,写入内容 值) {
                    组.项.push_back(变化项{新字段{本,键_[i],std::move(值)}});
                };
                const auto& 定=入->定义;
                加(0,端点{键_[1]}); 加(2,直接值{定.标识}); 加(3,端点{定.语种}); 加(4,端点{定.句型});
                加(5,端点{入->原文.编码}); 加(6,直接值{入->行}); 加(7,直接值{入->版本});
                std::int64_t 序=0;
                auto 子=[&](size_t 类) {
                    本=本片位置{组.项.size()};
                    组.项.push_back(变化项{新节点{端点{本片位置{0}},++序}});
                    加(0,端点{键_[类]});
                };
                for (auto& 元 : 定.组成) {
                    if (元.词条!=稳定码{}) { 子(8); 加(11,端点{元.词条}); }
                    else { 子(9); 加(12,直接值{元.槽}); 加(13,直接值{元.角色}); }
                }
                for (auto 码 : 定.规则) { 子(10); 加(14,端点{码}); }
                const auto 数=组.项.size();
                回.步骤=步::发布;
                if (!核发表(库.发布({std::move(组)}),数,回)) return;
                auto 验=按码读取({回.发表->映射[0].编码});
                回.底座=std::move(验.底座);
                if (!验.信息) { 失败(回,验.状态); return; }
                if (验.信息->定义!=定 || 验.信息->原文.编码!=入->原文.编码 ||
                    验.信息->行!=入->行 || 验.信息->版本!=入->版本) { 失败(回,判::前提变化); return; }
                回.信息=std::move(验.信息);
                回.状态=判::新建;
                回.步骤=步::交付;
                return;
            }
            点.编码=核编号(读.逐项[0],键_[2],名,回);
            if (点.编码==稳定码{}) return;
        }
        回.步骤=步::核验;
        const auto 本=点.编码;
        求.项={读取项{宿主字段项{本,键_[0]}}};
        for (size_t i=2;i<=7;++i) 求.项.push_back(读取项{宿主字段项{本,键_[i]}});
        求.项.push_back(读取项{邻接项{本,方向::出向,边类::父子}});
        if (!取保护(库,求,读,组,回)) return;
        if (读.逐项[0].empty()) { 回.状态=按码 ? 判::未找到 : 判::前提变化; return; }
        if (!核引用(读.逐项[0],本,键_[0],键_[1],回)) {
            if (按码 && 回.状态==判::损坏) 回.状态=判::非本类;
            return;
        }
        auto 取出=[&]<class T>(size_t j,稳定码 主,size_t i,T& 出) {
            auto* 字=特征结构内部::单字段(读.逐项.at(j),主,键_[i],回);
            if (!字) return false;
            if constexpr (std::is_same_v<T,稳定码>) {
                auto* 引=std::get_if<稳定码>(&字->内容);
                if (!引 || *引==稳定码{}) { 回.状态=判::损坏; return false; }
                出=*引;
            } else {
                auto* 值=std::get_if<直接值>(&字->内容);
                auto* 指=值 ? std::get_if<T>(值) : nullptr;
                if (!指) { 回.状态=判::损坏; return false; }
                出=*指;
            }
            return true;
        };
        重构_模式记录 实{点};
        auto& 定=实.定义;
        if (!取出(1,本,2,定.标识) || !取出(2,本,3,定.语种) || !取出(3,本,4,定.句型) ||
            !取出(4,本,5,实.原文.编码) || !取出(5,本,6,实.行) || !取出(6,本,7,实.版本)) return;
        if (!按码 && (定.标识!=名 || 定.语种!=语.编码 || 定.句型!=句.编码)) { 回.状态=判::前提变化; return; }
        auto& 子=读.逐项[7];
        std::vector<稳定码> 序(子.size());
        for (auto& 项 : 子) {
            auto* 边=std::get_if<外部关系>(&*项.全项);
            if (!边 || 边->源!=本 || 边->角色<=0 || static_cast<size_t>(边->角色)>序.size() ||
                序[边->角色-1]!=稳定码{} || 边->目标==稳定码{}) { 回.状态=判::损坏; return; }
            序[边->角色-1]=边->目标;
        }
        求.项={范围(定.语种,定.句型,定.标识)};
        for (auto 码 : 序) for (auto i : {0,11,12,13,14})
            求.项.push_back(读取项{宿主字段项{码,键_[i]}});
        if (!取保护(库,求,读,组,回)) return;
        auto 唯一=核编号(读.逐项[0],键_[2],定.标识,回);
        if (唯一==稳定码{}) return;
        if (唯一!=本) { 回.状态=判::前提变化; return; }
        size_t j=1;
        for (auto 码 : 序) {
            稳定码 类{};
            if (!取出(j,码,0,类)) return;
            bool 词=类==键_[8],槽=类==键_[9],法=类==键_[10];
            if ((!词 && !槽 && !法) || (!法 && !定.规则.empty()) ||
                读.逐项[j+1].empty()==词 || 读.逐项[j+2].empty()==槽 ||
                读.逐项[j+3].empty()==槽 || 读.逐项[j+4].empty()==法) { 回.状态=判::损坏; return; }
            if (法) {
                if (!取出(j+4,码,14,定.规则.emplace_back())) return;
            } else {
                auto& 元=定.组成.emplace_back();
                if (词) { if (!取出(j+1,码,11,元.词条)) return; }
                else if (!取出(j+2,码,12,元.槽) || !取出(j+3,码,13,元.角色)) return;
            }
            j+=5;
        }
        if (!依赖(实) || !同根复核(库,组,回)) return;
        if (入 && 实.定义!=入->定义) { 回.状态=判::引用冲突; return; }
        if (保护) for (auto& 条 : 组.前提) 保护->前提.push_back(std::move(条));
        回.信息=std::move(实);
        回.状态=入 ? 判::复用 : 判::已读;
        回.步骤=步::交付;
    });
}
} // namespace 海中鱼巣

namespace 海中鱼巣 {
重构_模式范围 重构_表达模式类::查固定词(新_基础数据集& 库,重构_语言身份 语,
    std::span<const 稳定码> 序,变化组& 联) const noexcept {
    return 受理<重构_模式范围>([&](重构_模式范围& 回){
        if(!就绪_ || &库!=&语言_.库_){回.状态=判::未初始化;return;}
        if(序.empty() || 语.编码==稳定码{}){回.状态=判::输入非法;return;}
        读取请求 求;读取结果 读;
        std::set<稳定码> 已查;
        for(auto w:序){
            if(w==稳定码{}){回.状态=判::材料缺失;return;}
            if(已查.insert(w).second)
                求.项.push_back(读取项{目标引用项{w,键_[11]},{{键_[0],字段内容{键_[8]}}}});
        }
        if(!取保护(库,求,读,联,回))return;
        std::map<稳定码,稳定码> 项词;
        for(std::size_t i=0;i<读.逐项.size();++i){
            const auto w=std::get<目标引用项>(求.项[i].范围).目标;
            for(auto& 记录项:读.逐项[i]){
                auto* f=记录项.全项 ? std::get_if<字段关系>(&*记录项.全项) : nullptr;
                if(!f || f->编码!=记录项.编码 || f->键!=键_[11] || f->内容!=字段内容{w} ||
                    !项词.emplace(f->宿主,w).second){回.状态=判::损坏;return;}
            }
        }
        求.项.clear();
        for(auto& p:项词)求.项.push_back(读取项{邻接项{p.first,方向::入向,边类::父子}});
        if(!求.项.empty() && !取保护(库,求,读,联,回))return;
        std::map<稳定码,std::vector<std::pair<std::int64_t,稳定码>>> 命中项;
        std::size_t i=0;
        for(auto& [子,w]:项词){
            auto* 边=条文内部::取边(读.逐项.at(i++),回);
            if(!边)return;
            if(边->目标!=子 || 边->角色<=0){回.状态=判::损坏;return;}
            命中项[边->源].emplace_back(边->角色,w);
        }
        std::vector<重构_模式记录> 列;
        for(auto& [本,命中组]:命中项){
            auto 实=处理({本},{},{},{},nullptr,&联,false);
            if(!实.信息){static_cast<答&>(回)=std::move(实);return;}
            const auto& 定=实.信息->定义;
            if(定.语种!=语.编码){回.状态=判::引用冲突;return;}
            for(auto [位,w]:命中组)if(static_cast<std::size_t>(位)>定.组成.size() ||
                定.组成[位-1].词条!=w){回.状态=判::损坏;return;}
            if(定.组成.size()>序.size())continue;
            if(定.组成.size()<序.size()){
                auto 型=句型_.按码读取({定.句型});
                if(!型.信息){static_cast<答&>(回)=std::move(型);return;}
                if(!型.信息->定义.入站需要())continue;
                // 多词槽只交固定词有序子序列，完整分配由词序所有者处理。
                auto 下=序.begin();bool 足=true;
                for(const auto& 元:定.组成){
                    if(元.词条!=稳定码{})下=std::find(下,序.end(),元.词条);
                    if(下==序.end()){足=false;break;}
                    ++下;
                }
                if(!足)continue;
                列.push_back(std::move(*实.信息));continue;
            }
            bool 合=true;
            for(std::size_t j=0;j<序.size();++j)
                if(定.组成[j].词条!=稳定码{} && 定.组成[j].词条!=序[j]){合=false;break;}
            if(合)列.push_back(std::move(*实.信息));
        }
        回.候选.emplace(std::move(列));回.状态=判::已读;
    });
}
}
