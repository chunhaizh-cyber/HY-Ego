#include "初始化.表达组织知识.h"
#include "../核心/日志系统.h"
#include <sstream>
#include <stdexcept>

namespace 海中鱼巣 {
namespace {
// 首批种子语法有限：逐行解码，未知选项和重复声明拒绝，不忽略多余材料。
struct 组织种子 { 新表达组织知识定义 定义; 稳定编码 句型{}; };
std::vector<组织种子> 解码组织知识(const std::string& 文本,const 新_语言类& 语言,稳定编码 目标域,稳定编码 取值关系) {
    const auto catalog=语言.枚举全部结构概念();
    if(catalog.状态==新语言知识状态::额度不足)throw std::bad_alloc{};
    if(catalog.状态!=新语言知识状态::已完成)throw std::logic_error("sentence pattern catalog unavailable");
    std::map<std::string,稳定编码> index;
    for(const auto& sc:catalog.信息组)if(sc.定义.句型展开)
        if(!index.emplace(sc.定义.种子标识,sc.节点).second)throw std::logic_error("ambiguous sentence pattern");
    稳定编码 target{};
    std::istringstream 流(文本);std::string 行;std::vector<std::vector<std::string>> 行组;
    while(std::getline(流,行)) {
        if(!行.empty()&&行.back()=='\r')行.pop_back();
        if(行组.empty()&&行.starts_with("\xEF\xBB\xBF"))行.erase(0,3);
        std::istringstream 行流(行);std::vector<std::string> 词组;std::string 词;
        while(行流>>词)词组.push_back(词);
        if(!词组.empty())行组.push_back(std::move(词组));
    }
    const auto 要求=[](bool ok){if(!ok)throw std::logic_error("表达组织知识种子语法或静态签名不支持");};
    const auto 编号=[&](const std::string& t){
        要求(!t.empty()&&t.find_first_not_of("0123456789")==std::string::npos);
        std::size_t end=0;const auto n=std::stoll(t,&end);要求(end==t.size()&&n>0);return static_cast<std::int64_t>(n);
    };
    const auto 用途=[&](const std::string& t){
        if(t=="陈述")return 新表达用途::陈述;if(t=="疑问")return 新表达用途::疑问;
        if(t=="招呼")return 新表达用途::招呼;
        要求(t=="祈使");return 新表达用途::祈使;
    };
    const auto 角色=[&](const std::string& t){
        if(t=="字段值域概念")return 新组织绑定角色::字段值域概念;
        if(t=="目标存在范围")return 新组织绑定角色::目标存在范围;
        if(t=="正式信息")return 新组织绑定角色::正式信息;
        if(t=="需求D")return 新组织绑定角色::需求D;if(t=="字段特征类型")return 新组织绑定角色::字段特征类型;
        if(t=="说话者")return 新组织绑定角色::说话者;if(t=="问题主体")return 新组织绑定角色::问题主体;
        要求(t=="受话者");return 新组织绑定角色::受话者;
    };
    std::vector<组织种子> out;std::optional<新表达组织知识定义> 当前;
    bool 有适用=false,有缺材=false;std::set<std::string> 标题;
    std::map<std::int64_t,新组织绑定角色> 步骤;
    for(const auto& t:行组){
        if (!当前 && t[0]=="促进") continue; // 由因果筹办服务校验、登记
        if(t[0]=="组织"){
            要求(t.size()==2&&!当前&&标题.insert(t[1]).second);target={};当前.emplace();有适用=false;有缺材=false;步骤.clear();continue;
        }
        要求(当前.has_value());auto& d=*当前;
        if(t[0]=="适用"){
            要求(t.size()==3&&!有适用&&(t[2]=="需求字段"||t[2]=="招呼对象"||t[2]=="需求目标栏"||t[2]=="正式信息字段"||t[2]=="外部服务结果"));
            // 正式表达需求的组织类别：0 需求字段，1 招呼（CONV-EXPR-TEXT §3.5），2 需求目标栏（R120），3 正式信息字段。
            d.适用类型={用途(t[1]),t[2]=="招呼对象"?1:t[2]=="需求目标栏"?2:t[2]=="正式信息字段"?3:t[2]=="外部服务结果"?7:0};
            要求((d.适用类型.对象种类==1)==(d.适用类型.用途==新表达用途::招呼));
            要求((d.适用类型.对象种类!=2&&d.适用类型.对象种类!=3)||d.适用类型.用途==新表达用途::疑问);有适用=true;
        } else if(t[0]=="条件"){
            要求(t.size()==4&&(t[1]=="需求字段内容状态"||t[1]=="正式字段内容状态")&&t[2]=="等于"&&t[3]=="当前未知");
            要求(d.适用条件组.empty());
            d.适用条件组.push_back(t[1]=="正式字段内容状态"
                ? 新组织取材算子::正式字段内容状态 : 新组织取材算子::需求字段内容状态);
        } else if(t[0]=="取材"){
            要求(t.size()>=4);新组织取材步骤 step;step.编号=编号(t[1]);
            if(t[2]=="绑定角色"){
                要求(t.size()==4);step.算子=新组织取材算子::绑定角色;step.输出角色=角色(t[3]);
            } else if(t[2]=="读先天概念"){
                要求(t.size()==4&&t[3]=="存在根");step.算子=新组织取材算子::存在根概念;step.输出角色=新组织绑定角色::目标存在范围;
            } else {
                要求(t.size()==6&&t[2]=="读具名字段"&&t[5]=="字段特征类型");
                const bool 通用=t[3]=="正式字段值域概念";
                要求(通用 ? t[4]=="正式信息" : t[3]=="需求字段值域概念"&&t[4]=="需求D");
                step.算子=通用 ? 新组织取材算子::正式字段值域概念 : 新组织取材算子::需求字段值域概念;
                step.输出角色=新组织绑定角色::字段值域概念;
            }
            要求(步骤.emplace(step.编号,step.输出角色).second);d.取材步骤组.push_back(step);
        } else if(t[0]=="零槽文面"){
            要求(有适用&&t.size()>=2&&d.零槽文面.empty()&&d.适用类型.用途==新表达用途::招呼);
            d.零槽文面.assign(t.begin()+1,t.end());
        } else if(t[0]=="模板"&&t.size()==4&&t[2]=="招呼"){
            要求(t[3].starts_with("种类="));const auto k=t[3].substr(7);
            新招呼含义单元 g;
            if(k=="发起")g.种类=新招呼种类::发起;else if(k=="维持")g.种类=新招呼种类::维持;
            else {要求(k=="结束");g.种类=新招呼种类::结束;}
            d.句型展开.内容项组.push_back({编号(t[1]),g,{},{},{}});
        } else if(t[0]=="模板"){
            要求(t.size()==5 && t[1]=="顶层" && t[2]=="招呼" && t[3]=="内容" && !d.句型展开.根);
            d.句型展开.根=新关系根定位{std::nullopt,用途(t[2]),编号(t[4])};
        } else if(t[0]=="关系字段"){
            要求(t.size()==2 && t[1]=="目标域" && !d.关系字段 && 目标域.值 && 取值关系.值);
            d.关系字段=新表达组织知识定义::关系字段条件{目标域,取值关系};
        } else if(t[0]=="句型"){
            要求(有适用 && !target.值 && t.size()>=4 && t.size()%2==0 && index.contains(t[1]));
            target=index.at(t[1]);
            for(size_t j=2;j<t.size();j+=2)d.取材对应.push_back({t[j],角色(t[j+1])});
        } else if(t[0]=="缺材"){
            要求(t==std::vector<std::string>{"缺材","必需不足"}&&!有缺材);有缺材=true;
        } else {
            要求(t==std::vector<std::string>{"结束"}&&有适用&&有缺材);
            if(d.适用类型.用途==新表达用途::招呼){
                要求(!target.值 && d.句型展开.根 && d.句型展开.内容项组.size()==1);
                核验关系实例树结构(d.句型展开,true);
            }else 要求(target.值 && !d.取材对应.empty() && !d.句型展开.根 && d.句型展开.内容项组.empty());
            out.push_back({std::move(d),target});当前.reset();
        }
    }
    要求(!当前&&!out.empty());return out;
}
}
void 初始化表达组织知识(const std::string& 文本,新_语言类& 语言,稳定编码 字段,稳定编码 关系) {
    for(const auto& [d,sc]:解码组织知识(文本,语言,字段,关系)){
        const auto r=语言.建立或取得表达组织知识(d,sc);
        const auto b=语言.读取表达组织知识(r.节点);
        if(b.节点!=r.节点||b.目标句型!=sc||b.定义!=r.定义)throw std::logic_error("表达组织知识初始化读回不一致");
        if(sc.值)(void)记录运行日志(L"语言知识",L"句型取材独读",L"组织="+std::to_wstring(r.节点.值)
            +L" 句型="+std::to_wstring(sc.值)+L" 绑定="+std::to_wstring(b.定义.取材对应.size()));
    }
}
void 读取表达组织知识种子(const std::string& 文本,const 新_语言类& 语言,稳定编码 字段,稳定编码 关系) {
    for(const auto& [d,sc]:解码组织知识(文本,语言,字段,关系)) {
        const auto 候选=语言.查询适用表达组织知识(d.适用类型);
        const auto 数=std::count_if(候选.候选组.begin(),候选.候选组.end(),[&](const auto& i){
            if(i.目标句型!=sc)return false;
            auto copy=i.定义;
            if(sc.值) copy.句型展开={};
            return copy==d;
        });
        if(数!=1)throw std::logic_error("表达组织知识只读重载缺失或重复");
    }
}
} // namespace 海中鱼巣
