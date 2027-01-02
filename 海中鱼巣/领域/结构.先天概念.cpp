#include "结构.先天概念.h"
#include "结构.概念.h"
#include <set>
#include <algorithm>

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
namespace {
using 形=重构_先天形状;
using 角=重构_定义角色;
using 源=重构_治理类型来源;
using 数=std::int64_t;
using 列=std::vector<数>;
using 对=std::pair<int,int>;
struct 模板 {
    形 类;
    int 父{};
    列 参数;
    std::map<角,std::vector<int>> 引;
};
using 表=std::map<int,模板>;
// 负位只在展开模板时表示既有根和业务来源。三统计只用原槽。
const std::map<int,源> 业务{
    {-3,源::任务状态},{-4,源::任务服务值},{-5,源::方法启用},
    {1302,源::方法运行次数},{1303,源::方法成功次数},{1304,源::方法可靠度},
    {-6,源::任务承接依据},{-7,源::任务候选结论},{-8,源::任务条件结论},
    {-9,源::任务执行进入结论},{-10,源::任务影响评估结论},{-11,源::任务后继决议}};
模板 基础原语(int 槽) { return {形::基础,0,{槽-400}}; }
表 生成() {
    表 t;
    for(int i=401;i<=406;++i)t[i]=基础原语(i);
    t[407]={形::基础,0,{7,INT64_MIN,INT64_MAX}};
    t[408]={形::基础,0,{7,0,INT64_MAX}};
    t[409]={形::基础,0,{7,0,10000}};
    t[410]={形::基础,0,{7,1,UINT32_MAX}};
    constexpr int 上[]{2,2,4,2,2,15,2,2,2,1,8,2,3,2,21,5};
    for(int i=411;i<=426;++i) {
        auto& a=t[i]; a={形::基础,0,{8}};
        for(int j=i==420 ? 0 : 1;j<=上[i-411];++j)a.参数.push_back(j);
    }
    for(int i=1;i<=13;++i)t[500+i]={形::基础,0,{9,i}};
    t[810]={形::基础,0,{8,12}};
    t[821]={形::基础,0,{8,1}};
    t[822]={形::基础,0,{8,2}};

    for(auto [首,末]:{对{1001,1015},{1018,1018},{1101,1107},{1201,1213},{1301,1301},{1311,1313},{1401,1405}}) {
        for(int i=首;i<=末;++i) {
            auto& a=t[i]; a={形::特征类型,-2};
            switch(i) {
            case 1002:case 1005:case 1010:case 1013:case 1018:case 1202:case 1203:case 1204:a.参数={1,2};break;
            case 1007:a.参数={1,4};break;
            case 1006:a.参数={0,INT64_MAX};break;
            case 1311:a.参数={1,UINT32_MAX};break;
            case 1004:case 1008:case 1009:case 1312:case 1313:a.引[角::引用域]={406};break;
            default:a.引[角::引用域]={405};break;
            }
        }
    }
    using 项组=std::initializer_list<对>;
    auto 结构=[&](int s,int 父,项组 项={},项组 窄={},std::vector<int> 限={}) {
        auto& a=t[s]; a={形::结构,父};
        for(auto [f,c]:项){a.引[角::项目].push_back(f);a.引[角::内容].push_back(c);}
        for(auto [f,c]:窄){a.引[角::收窄项目].push_back(f);a.引[角::收窄范围].push_back(c);}
        if(!限.empty())a.引[角::约束]=std::move(限);
    };
    结构(1,-1,{{1001,401},{1002,411},{1003,405},{1004,402},{1005,412},{1006,408},{1007,413}});
    结构(202,1,{},{{1002,821}});
    结构(204,1,{{1008,403},{1009,404}},{{1005,821}},{801,802});
    结构(205,1,{{1010,414}},{{1005,822}});
    结构(208,1,{},{{1002,822}});
    结构(2,-1,{{1101,202},{1102,301},{-3,416},{-4,407}});
    t[2].引[角::路径首]={1102,1102};
    t[2].引[角::路径末]={-3,-4};
    结构(211,2,{{1103,3}});
    for(int i=212;i<=215;++i)结构(i,2,{{1104+i-212,504+i-212}});
    t[215].引[角::收窄项目]={-3};
    t[215].引[角::收窄范围]={810};
    结构(3,-1,{{1201,303},{1202,417},{1203,418},{1204,419},{1205,508},{1206,509},{1207,302},{1208,701},{1209,702}});
    结构(221,3,{{1210,510}},{{1203,821}});
    结构(222,3,{{1104,504}},{{1203,822}});
    结构(301,0,{{-3,416},{-4,407}});
    for(int i=0;i<6;++i) {
        t[301].引[角::项目].push_back(-6-i);
        t[301].引[角::内容].push_back(421+i);
        t[301].引[角::约束].push_back(813+i);
    }
    结构(302,0,{{-5,420},{1301,706},{1302,408},{1303,408},{1304,409}},{},{804,805,809});
    结构(303,0,{{1211,703},{1212,704},{1213,705}});
    结构(304,0,{{1311,410},{1312,406},{1313,406}});
    结构(305,0,{{1401,3},{1402,707},{1404,708}});
    结构(306,305,{{1403,305}},{},{806});
    结构(307,0,{{1401,3},{1405,709}});
    结构(308,305,{},{},{807});
    结构(309,305,{},{},{808});
    constexpr int 成员[]{511,305,406,402,406,304,512,307,513};
    for(int i=701;i<=709;++i)t[i]={形::成员组,0,{i==709,i==706,i==707},{{角::成员,{成员[i-701]}}}};
    auto 限=[&](int i,列 p,std::vector<int> fs,int ref=0) {
        t[i]={形::约束,0,std::move(p),{{角::项目,std::move(fs)}}};
        if(ref)t[i].引[角::引用参数]={ref};
    };
    限(801,{2},{1008,1004}); 限(802,{3},{1009,1004,1008}); 限(803,{1},{1011,1012});
    限(804,{4},{1303,1302}); 限(805,{5},{1301},1311); 限(806,{6},{1401,1403});
    限(807,{7,1,1},{1404}); 限(808,{7,2,-1},{1404}); 限(809,{8},{1304}); 限(811,{9},{1011},1013);
    for(int i=0;i<6;++i)限(813+i,{8},{-6-i});
    return t;
}
std::string 名(int i) { return "HY-Ego/7165/先天定义/"+std::to_string(i)+"/v1"; }
using 栏=std::pair<角,std::size_t>;
struct 字典 {
    std::vector<std::string> 名组{"基础范围类型","定义整数参数","信息结构类型","成员组类型","结构约束类型"};
    std::map<栏,std::size_t> 位;
    explicit 字典(const 表& t) {
        for(auto& [s,a]:t)for(auto& [k,v]:a.引) {
            if(k==角::引用域)continue;
            for(std::size_t i=0;i<v.size();++i)
                if(位.emplace(栏{k,i},名组.size()).second)
                    名组.push_back("定义引用/"+std::to_string(static_cast<int>(k))+"/"+std::to_string(i+1));
        }
        for(auto& n:名组)n="HY-Ego/7165/"+n+"/v1";
    }
};
// 仅编译期声明的角色名称与位次。这里没有任何库编码或实例数据。
const 字典& 定义字典() {
    static const 字典 角色(生成());
    return 角色;
}
void 转交(const 重构_概念回执& x,答& 回) {
    using 原=重构_概念结论;
    回.底座=x.底座;
    switch(x.状态) {
    case 原::未初始化:回.状态=判::未初始化;break;
    case 原::未找到:case 原::材料缺失:回.状态=判::材料缺失;break;
    case 原::重复身份:回.状态=判::重复;break;
    case 原::结构损坏:回.状态=判::损坏;break;
    case 原::前提变化:回.状态=判::前提变化;break;
    case 原::并发冲突:回.状态=判::并发冲突;break;
    case 原::引用冲突:回.状态=判::引用冲突;break;
    case 原::非本类:回.状态=判::非本类;break;
    case 原::资源失败:回.状态=判::资源失败;break;
    case 原::已停门:回.状态=判::停门;break;
    case 原::保存故障:回.状态=判::保存故障;break;
    default:回.状态=判::内部不一致;
    }
}
}
重构_结构回执 重构_先天概念类::初始化(重构_引导方式 方式) noexcept {
    return 受理<答>([&](答& 回){
        if(!概念_.就绪_ || !概念_.特征_.就绪_){回.状态=判::未初始化;return;}
        if(方式==重构_引导方式::受控首建 && !概念_.首建_){回.状态=判::输入非法;return;}
        const auto& 字=定义字典();
        std::vector<const char*> 标;
        for(auto& n:字.名组)标.push_back(n.c_str());
        auto 键=键_;
        键.resize(标.size());
        if(!初始化键(概念_.库_,方式,标,键,回))return;
        键_=std::move(键);
        回.步骤=步::交付;回.状态=判::就绪;
    });
}
重构_先天图结果 重构_先天概念类::读取(int 槽,稳定码 码) const noexcept {
    if(槽<=0 || 码==稳定码{}) {
        重构_先天图结果 回;回.状态=判::输入非法;return 回;
    }
    return 办(false,槽,码);
}

重构_先天图结果 重构_先天概念类::独立范围(重构_独立领域 域,bool 建立) const noexcept {
    int 槽=static_cast<int>(域);
    if(槽<514 || 槽>521){重构_先天图结果 回;回.状态=判::输入非法;return 回;}
    return 办(建立,槽,{});
}

重构_先天图结果 重构_先天概念类::补全范围(新_基础数据集& 库) const noexcept {
    if(&库!=&概念_.库_){重构_先天图结果 回;回.状态=判::输入非法;return 回;}
    return 办(false,209,{},true,true);
}

重构_先天图结果 重构_先天概念类::参数定义组(重构_参数定义组 类,bool 建立) const noexcept {
    switch(类){
    case 重构_参数定义组::分界材料:return 办(建立,236,{});
    case 重构_参数定义组::方向名称:return 办(建立,237,{});
    case 重构_参数定义组::词典归类:return 办(建立,234,{});
    default:重构_先天图结果 回;回.状态=判::输入非法;return 回;
    }
}
重构_先天图结果 重构_先天概念类::核独立范围(重构_概念类& 本,重构_独立领域 域) noexcept {
    const auto 槽=static_cast<int>(域);
    if(槽<514 || 槽>521){重构_先天图结果 回;回.状态=判::输入非法;return 回;}
    return 核基础引用域(本,槽);
}
重构_先天图结果 重构_先天概念类::核基础引用域(重构_概念类& 本,int 槽,bool 建立) noexcept {
    return 受理<重构_先天图结果>([&](重构_先天图结果& 回){
        if(槽!=405 && 槽!=406 && (槽<514 || 槽>521)){回.状态=判::输入非法;return;}
        if(!本.就绪_ || !本.特征_.就绪_){回.状态=判::未初始化;return;}
        if(建立 && (槽!=406 || !本.首建_)){回.状态=判::输入非法;return;}
        // 早于三族图建立的正式概念范围仅用两个基础键。其它独立域只读。
        重构_先天概念类 点读(本);
        const 字典 字(表{});
        读取请求 求;
        for(std::size_t i=0;i<2;++i)求.项.push_back(标记项(字.名组.at(i).c_str()));
        读取结果 身;
        变化组 键证;
        if(!取保护(本.库_,求,身,键证,回))return;
        if(建立 && 身.逐项[0].empty() && 身.逐项[1].empty()){
            读取请求 查;
            for(int s:{406,1,2,3})查.项.push_back(标记项(名(s).c_str()));
            读取结果 旧;
            if(!取(本.库_,查,旧,回))return;
            for(const auto& 行:旧.逐项)if(!行.empty()){回.状态=判::材料缺失;return;}
            const char* 标[]{字.名组[0].c_str(),字.名组[1].c_str()};
            稳定码 实键[2]{};
            if(!初始化键(本.库_,重构_引导方式::受控首建,标,实键,回))return;
            键证.前提.clear();
            if(!取保护(本.库_,求,身,键证,回))return;
            for(std::size_t i=0;i<2;++i)
                if(!正确标记(身.逐项[i],标[i],实键[i],回))return;
        }
        for(std::size_t i=0;i<2;++i){
            const auto& 行=身.逐项[i];
            if(行.empty()){回.状态=判::材料缺失;return;}
            const auto 码=行.front().对应节点.value_or(稳定码{});
            if(!正确标记(行,字.名组[i].c_str(),码,回))return;
            点读.键_.push_back(码);
        }
        if(点读.键_[0]==点读.键_[1]){回.状态=判::损坏;return;}
        回=点读.办(建立,槽,{},false,true);
        if(回.状态==判::已读 || 回.状态==判::新建 || 回.状态==判::复用)
            for(auto& 项:键证.前提)回.保护.前提.push_back(std::move(项));
    });
}

重构_先天图结果 重构_先天概念类::核词条域(新_基础数据集& 库,稳定码 码) const noexcept {
    if(&库!=&概念_.库_ || 码==稳定码{}){
        重构_先天图结果 回;回.状态=判::输入非法;return 回;
    }
    return 办(false,516,码,false,true);
}

重构_先天图结果 重构_先天概念类::读取需求范围(重构_需求范围 类,稳定码 指定) const noexcept {
    using 域=重构_需求范围;
    if(类!=域::根 && 类!=域::被认知需求 && 类!=域::补问需求){
        重构_先天图结果 回;回.状态=判::范围未开放;return 回;
    }
    return 办(false,static_cast<int>(类),指定,false,true);
}

namespace {
constexpr std::array 字段槽位{1003,1004,1005,1008,1009,1010};
bool 是命名字段(int 槽){
    return std::find(字段槽位.begin(),字段槽位.end(),槽)!=字段槽位.end();
}
}
std::optional<重构_先天图结果::栏据> 重构_先天图结果::定位需求栏(稳定码 FT) const {
    if(状态!=判::已读 || FT==稳定码{} || !定义.contains(1))return {};
    std::optional<栏据> 命中;
    int 槽{};
    for(auto s:字段槽位){
        if(!定义.contains(s))return {};
        if(定义.at(s).身份==FT){if(槽)return {};槽=s;}
    }
    if(!槽)return {};
    for(auto 父:{1,204,205}){
        if(!定义.contains(父))return {};
        const auto& a=定义.at(父);
        if(父!=1 && a.上位!=定义.at(1).身份)return {};
        const auto& 项=a.引用.at(重构_定义角色::项目);
        const auto& 域=a.引用.at(重构_定义角色::内容);
        if(项.size()!=域.size())return {};
        for(size_t i=0;i<项.size();++i)if(项[i]==FT){
            if(命中 || 域[i]==稳定码{})return {};
            命中=栏据{槽,父,域[i]};
        }
    }
    return 命中;
}

重构_先天图结果 重构_先天概念类::核命名字段(重构_概念类& 本,稳定码 点) noexcept {
    return 受理<重构_先天图结果>([&](重构_先天图结果& 回){
        读取请求 求{{读取项{宿主字段项{点,点}}}};
        读取结果 读;
        if(!取(本.库_,求,读,回))return;
        const auto& 行=读.逐项.at(0);
        回.状态=判::非本类;
        if(行.empty())return;
        auto* 字=行.size()==1 && 行.front().全项 ? std::get_if<字段关系>(&*行.front().全项) : nullptr;
        if(!字 || 字->宿主!=点 || 字->键!=点){回.状态=判::损坏;return;}
        auto* 值=std::get_if<直接值>(&字->内容);
        auto* 文=值 ? std::get_if<std::string>(值) : nullptr;
        if(!文)return;
        // 自键只选槽。由同一读口复核完整定义、唯一自键、上位和引用域。
        for(auto 槽:字段槽位)if(*文==名(槽)){
            回=重构_先天概念类{本}.办(false,槽,点,false,true);
            return;
        }
    });
}
bool 重构_先天概念类::同库(const 新_基础数据集& 库) const noexcept { return &概念_.库_==&库; }
重构_先天图结果 重构_先天概念类::办(bool 建,int 槽,稳定码 指定,bool 补问,bool 范围,bool 字段组) const noexcept {
    return 受理<重构_先天图结果>([&](重构_先天图结果& 回){
        auto& ft=概念_.特征_;
        auto& 库=概念_.库_;
        // 已指定单一字段时只有 FT 所有者的键参与，不能借此创建或读其它结构。
        const bool 单字段=!建 && !补问 && !字段组 && 范围 && 指定!=稳定码{} && 是命名字段(槽);
        if(字段组 && (建 || 补问 || !范围 || 槽!=1 || 指定!=稳定码{})){回.状态=判::输入非法;return;}
        if((键_.empty() && !单字段) || !概念_.就绪_ || !ft.就绪_){回.状态=判::未初始化;return;}
        const bool 单域=槽>=514 && 槽<=521 && !建;
        const bool 分界=槽==236 || (槽>=823 && 槽<=826);
        const bool 归类=槽==234 || 槽==235;
        const bool 方向组=槽==237 || 槽==427 || 槽==827;
        const bool 参数组=分界 || 归类 || 方向组;
        const bool 原域=槽==405 || 槽==406;
        auto t=(单域 || 原域 || 参数组) ? 表{} : 生成();
        if(原域)t.emplace(槽,基础原语(槽));
        const auto& 字=定义字典();
        补问=补问 || 槽==209 || (槽>=231 && 槽<=233) || 槽==812 || 槽==1016 || 槽==1017;
        if(补问){
            if(!范围)t.clear();
            t[1016]={形::特征类型,-2};
            t[1017]={形::特征类型,-2,{},{{角::引用域,{402}}}};
            t[812]={形::约束,0,{10},{{角::项目,{1005}},{角::引用参数,{204,205}}}};
            t[209]={形::结构,208,{},{{角::约束,{812}}}};
            t[231]={形::结构,202,{},{{角::收窄项目,{1005}},{角::收窄范围,{821}},
                {角::项目,{1008,1016}},{角::内容,{406,515}}}};
            t[232]={形::结构,231,{},{{角::项目,{1017}},{角::内容,{402}}}};
            t[233]={形::结构,232};
        }
        // 独立领域没有业务FT依赖，不改变原三类必备闭包。
        if(槽>=514 && 槽<=521){
            t.clear();
            t.emplace(槽,模板{形::基础,0,{9,槽-500}});
        }
        // 沿原字典的角色位，独立办理必要闭包，绝不把已有三族图拿来补写。
        if(参数组){
            t.clear();
            if(方向组){
                t[237]={形::结构,-1,{},{{角::项目,{1515}},{角::内容,{427}},{角::约束,{827}}}};
                t[427]={形::基础,0,{8,-1,0,1}};
                t[827]={形::约束,0,{8},{{角::项目,{1515}}}};
            }else if(分界){
                t[236]={形::结构,-1,{},{{角::项目,{1506,1507,1508,1509}},
                    {角::内容,{518,518,518,518}},{角::约束,{823,824,825,826}}}};
                for(int i=0;i<4;++i)t[823+i]={形::约束,0,{8},{{角::项目,{1506+i}}}};
            }else{
                t[234]={形::结构,-1,{},{{角::项目,{1504}},{角::内容,{516}}}};
                t[235]={形::结构,234,{},{{角::项目,{1505}},{角::内容,{406}}}};
            }
        }
        if(槽 && !t.contains(槽)){回.状态=判::非本类;return;}
        // 只展开所选结构的上位链，项目和收窄目标只取直接身份。
        if(范围){
            表 链;
            for(int s=槽;s>0;s=t.at(s).父){
                if(!链.emplace(s,t.at(s)).second){回.状态=判::内部不一致;return;}
            }
            if(字段组 || 槽==233){
                for(int s:字段槽位)链.emplace(s,t.at(s));
                for(int s:{204,205,402,403,404,405,406,412,414})链.emplace(s,t.at(s));
            }
            if(槽==209)链.emplace(812,t.at(812));
            if(槽==204){
                // 值目标和自我执行分别是 1 的收窄。方向有槽无值，不引入方向目标。
                for(int s:{202,801,802,1004,1005,1008,1009,1010,1018,405,406,821})链.emplace(s,t.at(s));
            }
            t.swap(链);
        }
        std::set<int> 需;
        for(auto& [s,a]:t)if(参数组 || 范围 || !槽 || s==槽) {
            需.insert(s);
            if(a.父)需.insert(a.父);
            for(auto& [k,v]:a.引)需.insert(v.begin(),v.end());
        }
        std::map<int,std::size_t> 新位;
        std::optional<稳定码> 既有范围;
        auto 核办=[&](bool 发表)->bool {
            回.步骤=步::定位;
            变化组 组;
            重构_概念回执 根回;
            重构_四本体根 根{};
            if(!概念_.核特征归属(true,根,根回,组)){转交(根回,回);return false;}
            std::map<int,稳定码> 码{{-1,概念_.取本体标识().存在根},{-2,概念_.取本体标识().特征根}};
            for(auto [s,源项]:业务)if((!槽 && !补问) || 需.contains(s)){
                auto r=ft.取类型(源项,false,&组);
                if(!r.信息){转交(r,回);return false;}
                码.emplace(s,r.信息->身份.编码);
            }
            if(方向组){
                auto 项=ft.取类型(源::名称对应方向,false,&组);
                if(!项.信息){转交(项,回);return false;}
                码.emplace(1515,项.信息->身份.编码);
            }else if(参数组){
                using 项源=重构_非标量来源;
                constexpr std::array 来源{项源::归类目标词条,项源::归类采用概念,项源::分词候选材料,
                    项源::分界依据,项源::有效分界结果,项源::词条准入结果};
                // 只对本组四项共享 518 的完整受保护点读，不跨调用保留。
                重构_先天图结果 共域;
                if(分界){
                    共域=核独立范围(概念_,重构_独立领域::语言分界材料);
                    if(共域.状态!=判::已读){
                        回.状态=共域.状态==判::未找到 ? 判::材料缺失 : 共域.状态;
                        回.底座=std::move(共域.底座);return false;
                    }
                }
                std::set<稳定码> 已取;
                for(std::size_t j=0;j<来源.size();++j){
                    const auto 编号=1504+static_cast<int>(j);
                    if(!需.contains(编号))continue;
                    auto 实=ft.取非标量(来源[j],false,&组,分界 ? &共域 : nullptr);
                    if(!实.信息){转交(实,回);return false;}
                    const auto& 型=*实.信息;
                    const int 域号=j==0 ? 516 : j==1 ? 406 : 518;
                    稳定码 域{};
                    if(j==1){
                        const auto* 定=std::get_if<重构_概念定义引用域>(&型.值域);
                        if(!定 || !定->范围 || !ft.是信息域(定->语义)){回.状态=判::损坏;return false;}
                        域=*定->范围;
                    }else{
                        const auto* 定=std::get_if<重构_信息对象引用域>(&型.值域);
                        if(!定){回.状态=判::损坏;return false;}
                        域=定->范围;
                    }
                    if(域==稳定码{} || !已取.insert(型.身份.编码).second || 型.身份.编码==域 ||
                        (码.contains(域号) && 码.at(域号)!=域)){回.状态=判::损坏;return false;}
                    码.emplace(域号,域);
                    码.emplace(编号,型.身份.编码);
                }
                for(auto& 项:共域.保护.前提)组.前提.push_back(std::move(项));
                if(归类 && 码.at(406)==码.at(516)){回.状态=判::损坏;return false;}
            }
            稳定码 第二{};
            constexpr const char* 名二="HY-Ego/7165/定义引用/8/2/v1";
            if(补问 || 范围){
                读取请求 查;
                std::vector<int> 外;
                for(int s:需)if(!t.contains(s) && !码.contains(s)){
                    外.push_back(s);
                    查.项.push_back(标记项(名(s).c_str()));
                }
                读取结果 依;
                if(!外.empty() && !取保护(库,查,依,组,回))return false;
                for(std::size_t j=0;j<外.size();++j){
                    auto& 行=依.逐项[j];
                    if(行.empty()){回.状态=判::材料缺失;return false;}
                    auto* 字段=行[0].全项 ? std::get_if<字段关系>(&*行[0].全项) : nullptr;
                    if(!字段){回.状态=判::损坏;return false;}
                    if(!正确标记(行,名(外[j]).c_str(),字段->宿主,回))return false;
                    码.emplace(外[j],字段->宿主);
                }
            }
            读取请求 求;
            for(int s:需)if(t.contains(s))求.项.push_back(标记项(名(s).c_str()));
            读取结果 读;
            if(!取(库,求,读,回))return false;
            std::set<稳定码> 见;
            std::size_t i=0;
            for(int s:需)if(t.contains(s)){
                auto& v=读.逐项[i++];
                if(v.empty())continue;
                auto* f=v[0].全项 ? std::get_if<字段关系>(&*v[0].全项) : nullptr;
                if(!f){回.状态=判::损坏;return false;}
                if(!正确标记(v,名(s).c_str(),f->宿主,回))return false;
                if(!见.insert(f->宿主).second){回.状态=判::重复;return false;}
                if(s==406 && 既有范围 && *既有范围!=f->宿主){回.状态=判::前提变化;return false;}
                if(新位.contains(s) && 回.发表->映射.at(新位.at(s)).编码!=f->宿主){回.状态=判::前提变化;return false;}
                码.emplace(s,f->宿主);
                组.前提.emplace_back(集合要求{求.项[i-1],std::vector<记录>{*v[0].全项},true});
            }
            // 仅完整的独立 406 可先于三族存在。只复用其身份，不给它重写任何栏。
            const bool 仅有范围=!槽 && !补问 && !范围 && 见.size()==1 && 码.contains(406);
            const bool 新=见.empty() || 仅有范围;
            if(新 && (!发表 || !概念_.首建_)){回.状态=判::未找到;return false;}
            if(仅有范围){
                auto 旧=正式概念身份范围();
                if(旧.状态!=判::已读){回.状态=旧.状态;回.底座=std::move(旧.底座);return false;}
                既有范围=旧.定义.at(406).身份;
                if(*既有范围!=码.at(406)){回.状态=判::前提变化;return false;}
                for(auto& 项:旧.保护.前提)组.前提.push_back(std::move(项));
            }
            if(新 && 原域){
                读取请求 查;
                for(int s:{1,2,3})查.项.push_back(标记项(名(s).c_str()));
                if(!取保护(库,查,读,组,回))return false;
                for(const auto& 行:读.逐项)if(!行.empty()){回.状态=判::材料缺失;return false;}
            }
            if(!新 && 见.size()!=i){回.状态=判::材料缺失;return false;}
            if(槽 && !建 && 指定!=稳定码{} && 指定!=码.at(槽)){回.状态=判::非本类;return false;}
            if(补问 && (!槽 || 槽==812 || 槽==209)){
                // 扩展角色键独立引导，原固定键组与只读路径不增写。
                const char* 标[]{名二};
                稳定码 键二[1]{};
                答 键回;
                auto 方式=新 ? 重构_引导方式::受控首建 : 重构_引导方式::原库重开;
                if(!初始化键(库,方式,标,键二,键回)){
                    回.状态=键回.状态;回.底座=键回.底座;回.发表=std::move(键回.发表);return false;
                }
                第二=键二[0];
                读取请求 查;
                查.项.push_back(标记项(名二));
                if(!取保护(库,查,读,组,回) || !正确标记(读.逐项[0],名二,第二,回))return false;
            }
            auto 点=[&](int s)->端点 {
                if(新位.contains(s) && 新)return 本片位置{新位.at(s)};
                return 码.at(s);
            };
            if(新) {
                读取请求 标;
                std::set<std::size_t> 用键;
                if(参数组){
                    for(const auto& [槽位,项]:t){
                        用键.insert(static_cast<std::size_t>(项.类));
                        if(!项.参数.empty())用键.insert(1);
                        for(const auto& [角色,组项]:项.引)
                            for(std::size_t j=0;j<组项.size();++j)用键.insert(字.位.at({角色,j}));
                    }
                }else for(std::size_t j=0;j<键_.size();++j)用键.insert(j);
                for(auto 位:用键)标.项.push_back(标记项(字.名组.at(位).c_str()));
                if(!取保护(库,标,读,组,回))return false;
                std::size_t k=0;
                for(auto 位:用键)
                    if(!正确标记(读.逐项.at(k++),字.名组.at(位).c_str(),键_.at(位),回))return false;
                for(auto& [s,a]:t) {
                    if(仅有范围 && s==406)continue;
                    新位.emplace(s,组.项.size());
                    std::optional<端点> 父;
                    if(a.父)父=点(a.父);
                    重构_概念类::加标记(组,名(s).c_str(),父);
                }
            }
            回.步骤=步::核验;
            读取请求 逐;
            using 检=std::tuple<int,稳定码,字段内容>;
            std::vector<检> 预期;
            std::map<int,重构_先天定义> 结果;
            for(auto& [s,a]:t)if(参数组 || 范围 || !槽 || s==槽) {
                if(仅有范围 && s==406)continue;
                const auto 本=点(s);
                if(!新) {
                    auto& d=结果[s];
                    d.身份=码.at(s);d.形状=a.类;d.参数=a.参数;
                    if(a.父)d.上位=码.at(a.父);
                    逐.项.push_back(读取项{邻接项{d.身份,方向::入向,边类::父子}});
                    预期.emplace_back(s,稳定码{},d.上位);
                }
                auto 写=[&](稳定码 k,写入内容 v) {
                    if(新){组.项.push_back(变化项{新字段{本,k,std::move(v)}});return;}
                    逐.项.push_back(读取项{宿主字段项{码.at(s),k}});
                    if(auto* 值=std::get_if<直接值>(&v))预期.emplace_back(s,k,*值);
                    else 预期.emplace_back(s,k,std::get<稳定码>(std::get<端点>(v)));
                };
                const bool 特=a.类==形::特征类型;
                const auto 类型字段=概念_.取本体标识().类型字段;
                if(特){
                    const bool 需求=s==1016;
                    if(!新)结果.at(s).需求全域=需求;
                    ft.签发结构类型(类型字段,a.参数,需求,是命名字段(s),写,[&](稳定码 名){
                        if(新)return;
                        逐.项.push_back(读取项{宿主字段项{码.at(s),名}});
                        预期.emplace_back(s,名,稳定码{});
                    });
                }else{
                    写(类型字段,端点{键_.at(static_cast<std::size_t>(a.类))});
                    if(!a.参数.empty())写(键_[1],直接值{a.参数});
                }
                for(auto& [k,v]:a.引)for(std::size_t j=0;j<v.size();++j) {
                    写(k==角::引用域 ? ft.引用域字段() : (k==角::引用参数 && j==1) ? 第二 : 键_.at(字.位.at({k,j})),点(v[j]));
                    if(!新)结果.at(s).引用[k].push_back(码.at(v[j]));
                }
            }
            if(新) {
                回.步骤=步::发布;
                const auto n=组.项.size();
                return 核发表(库.发布({std::move(组)}),n,回);
            }
            if(!取保护(库,逐,读,组,回))return false;
            for(std::size_t j=0;j<预期.size();++j) {
                auto& [s,k,v]=预期[j];
                auto& 行=读.逐项[j];
                if(v==字段内容{稳定码{}}){
                    if(!行.empty()){回.状态=判::损坏;return false;}
                    continue;
                }
                if(行.size()!=1){回.状态=行.empty() ? 判::材料缺失 : 判::重复;return false;}
                if(!行[0].全项){回.状态=判::内部不一致;return false;}
                auto& 记录项=*行[0].全项;
                if(k==稳定码{}) {
                    auto* e=std::get_if<外部关系>(&记录项);
                    if(!e || e->类型!=边类::父子 || e->角色 || e->目标!=码.at(s) ||
                        e->源!=std::get<稳定码>(v)){回.状态=判::损坏;return false;}
                    continue;
                }
                auto* f=std::get_if<字段关系>(&记录项);
                if(!f || f->宿主!=码.at(s) || f->键!=k || f->编码!=行[0].编码){回.状态=判::损坏;return false;}
                if(ft.是实例计数(k)){
                    auto* x=std::get_if<直接值>(&f->内容);
                    auto* y=x ? std::get_if<数>(x) : nullptr;
                    if(!y || *y<0){回.状态=判::损坏;return false;}
                }else if(f->内容!=v){回.状态=判::损坏;return false;}
            }
            if(!同根复核(库,组,回))return false;
            if(范围 || 参数组)回.保护.前提.swap(组.前提);
            回.定义.swap(结果);
            return true;
        };
        if(!核办(建))return;
        if(回.发表 && !核办(false)){失败(回,回.状态);return;}
        回.步骤=步::交付;
        回.状态=!建 ? 判::已读 : 回.发表 ? 判::新建 : 判::复用;
    });
}
}
