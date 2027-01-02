#include "表达.组织.h"
#include "世界树.引用组合.h"
#include "接收需求认知.服务.h"
#include "../核心/治理分段计时.h"
#include "../领域/新_方法类.h"
#include <future>
#include "解释.来话词出现.h"
#include "../领域/语言.方向称名.h"
#include "../领域/语言.方向答语.h"
#include "方向称名.语言服务.h"
#include "新_外设世界树类.h"
#include "字段询问.语言服务.h"
#include "新_世界树类.h"
#include "../适配/适配器.UTC时钟.h"
#include "转换.语言场景基础.h"
#include "表达.基础语言.h"
#include "解释.基础语言.h"
#include "转换.语言场景共同.h"
#include "查询.词典候选.h"
#include "../领域/新_自然语言世界树类.h"
#include "../领域/新_场景类.h"
#include "../领域/新_需求类.h"
#include "../领域/新_任务类.h"
#include "../领域/任务.学习来源.h"
#include "../领域/学习.需求治理.h"
#include "../领域/语言分界.数据.h"
#include "../领域/概念_二次特征类.h"
#include "../领域/概念_动态类.h"
#include "../领域/关系概念类.h"
#include "../领域/关系处理服务.h"
#include "../核心/容错检查.h"
#include "../核心/日志系统.h"
#ifdef HY_EGO_DEBUG_LOG_RECEIVED_DEMAND_PARSE
#include <atomic>
#endif
#include <sstream>
#include <algorithm>
#include <charconv>
#include <chrono>
#include <functional>
#include <iterator>
#include <map>
#include <mutex>
#include <set>
#include <stdexcept>
#include <tuple>

namespace 海中鱼巣 {
// 只读投影在进程内按语种复用。段之间只共享自持数据，不传持有局部引用的模式视图。
struct 来话枚举结果 final {
    新语言表达模式列表结果 列表;
    std::vector<基础联合节点快照> 保护;
};
struct 来话模式库 final {
    std::shared_ptr<const 来话枚举结果> 全集,模板;
    std::vector<稳定编码> 顺序;
    std::map<稳定编码,std::shared_ptr<const 新语言结构概念结果>> 结构;
    std::shared_ptr<const std::vector<基础联合节点快照>> 保护;
    bool 可复用=false;
};
struct 新来话模式材料 final {
    新来话模式定位 定位;
    std::shared_ptr<const 来话模式库> 库;
};
namespace {
struct 来话未命中见证 final {
    std::weak_ptr<const 来话模式库> 库;
    新来话模式定位 定位;
    新正式消息角色材料 角色;
    接收需求认知会话语境 会话;
    bool 原文槽=false,身份=false,场景=false,需求=false,可用=true;
    std::map<unsigned,std::vector<稳定编码>> 文面范围;
    bool 完整() const {return 可用&&原文槽&&身份&&场景&&需求&&文面范围.size()==8;}
};
using 阶段=接收需求认知阶段;
struct 推进中断 final {阶段 状态;std::string 原因;};
void 检查认知停止(std::stop_token stop){
    if(stop.stop_requested())throw 推进中断{阶段::停止未完成,"停止前保留已接纳消息及已发表材料"};
}
[[noreturn]] void 漂移(){throw 推进中断{阶段::前提变化,"正式来源或解释依据已变化"};}
[[noreturn]] void 资源(){throw 推进中断{阶段::资源延后,"正式读取或分配资源未完成"};}
bool 同结构(const 基础节点结构& a,const 基础节点结构& b){return a.节点==b.节点&&a.字段组==b.字段组;}
// 大组读据按节点定位，保留原顺序。重复项仍逐个核对同一份完整快照。
void 按节点并保护(std::vector<基础联合节点快照>& out,std::map<稳定编码,std::size_t>& ix,
    const std::vector<基础联合节点快照>& in,std::stop_token stop={}) {
    for (const auto& item:in) {
        检查认知停止(stop);
        const auto [it,added]=ix.emplace(item.结构.节点.编码,out.size());
        if (added) out.push_back(item);
        else if (!语言场景转换内部::依据快照相同(out.at(it->second),item)) 漂移();
    }
}
void 并保护(std::vector<基础联合节点快照>& out,const std::vector<基础联合节点快照>& in){
    if (in.size()>32) {
        std::map<稳定编码,std::size_t> ix;
        for (std::size_t i=0;i<out.size();++i) ix.emplace(out[i].结构.节点.编码,i);
        按节点并保护(out,ix,in);
        return;
    }
    for(const auto& p:in){const auto it=std::find_if(out.begin(),out.end(),[&](const auto& x){return x.结构.节点.编码==p.结构.节点.编码;});
        if(it==out.end())out.push_back(p);else if(!语言场景转换内部::依据快照相同(*it,p))漂移();}
}
void 并保护(基础只读预期& 目标,const 基础只读预期& 来源) {
    目标.节点组.insert(目标.节点组.end(),来源.节点组.begin(),来源.节点组.end());
    目标.字段集合组.insert(目标.字段集合组.end(),来源.字段集合组.begin(),来源.字段集合组.end());
    目标.外部关系集合组.insert(目标.外部关系集合组.end(),
        来源.外部关系集合组.begin(),来源.外部关系集合组.end());
}
bool 同消息(const 新外设消息信息& a,const 新外设消息信息& b){
    return a.消息节点==b.消息节点&&a.场景节点==b.场景节点&&a.窗口节点==b.窗口节点
        &&a.正文材料节点==b.正文材料节点&&a.来源==b.来源&&a.UTF8正文==b.UTF8正文
        &&a.回应消息节点==b.回应消息节点&&a.对应输出消息节点==b.对应输出消息节点;
}
std::uint64_t 标量数(const std::string& s){
    if(!新_语言类::严格UTF8字节串有效(s))throw std::logic_error("received UTF8 fact corrupt");
    return std::count_if(s.begin(),s.end(),[](unsigned char c){return (c&0xC0)!=0x80;});
}
struct 认知依赖 final {
    新_外设世界树类& 外设;新_自然语言世界树类& 语言世界;
    新_语言类& 语言;新_词类& 词;概念_名称关系类& 名称;概念_存在类& 存在概念;
    概念_特征类& 特征概念;概念_二次特征类& 二次概念;新_存在类& 存在;
    新_特征值类& 特征值;新_特征类& 特征;新_场景类& 现实场景;新_需求类& 需求;
    const 概念_动态类& 动作概念;
    新_世界树类* 本窗世界 = nullptr;
    const 新来话模式材料* 来话=nullptr;
    稳定编码 本次语种{};
    const 来话模式库* 本次句型=nullptr;
    来话未命中见证* 收集=nullptr;
    const 来话未命中见证* 未命中=nullptr;
};
bool 核来话保护(基础节点组追加状态 s) {
    using S=基础节点组追加状态;
    if(s==S::已完成)return true;
    if(s==S::预期不符||s==S::节点不存在)return false;
    if(s==S::资源失败)资源();
    throw std::logic_error("inbound read protection invalid");
}
// 只合并这一轮实际读取的知识。文件与成文只用句型展开目录，来话还要核全集。
// 完整保护包含语种入向成员。不同快照不能拼接，缺读据的目录不能跨次使用。
void 汇合模式保护(来话模式库& 库,std::stop_token stop) {
    using K=新语言知识状态;
    auto 保护=std::make_shared<std::vector<基础联合节点快照>>();
    std::map<稳定编码,std::size_t> 索引;
    const auto 汇入=[&](const auto& 组) { 按节点并保护(*保护,索引,组,stop); };
    库.可复用=库.全集 && 库.模板;
    for(const auto& 组:{库.全集,库.模板==库.全集 ? decltype(库.模板){} : 库.模板}) {
        if (!组) continue;
        汇入(组->保护);
        if(组->列表.状态!=K::已完成||组->保护.empty())库.可复用=false;
    }
    for(const auto& [id,r]:库.结构) {
        汇入(r->完整保护);
        if(r->状态!=K::已完成||r->完整保护.empty())库.可复用=false;
    }
    if(!保护->empty()&&!核来话保护(全局基础数据集.核验联合节点预期(*保护)))漂移();
    库.保护=std::move(保护);
}

std::shared_ptr<const 来话枚举结果> 枚举本次模式(认知依赖& d,稳定编码 语言,bool 仅模板) {
    auto r=std::make_shared<来话枚举结果>();
    r->列表=d.语言.枚举全部表达模式(语言,d.词,仅模板,&r->保护);
    return r;
}

// 单个文件段或一次认知成文的局部只读材料。绝不携带来话、任务、角色、候选或未命中结论。
来话模式库 取本次句型(认知依赖& d,稳定编码 语言,std::stop_token stop,
    std::optional<新语言结构目的细目> 目的={},std::optional<新语言结构信息种类> 类别={}) {
    检查认知停止(stop);
    来话模式库 库;
    auto 本次=std::make_shared<来话枚举结果>();
    本次->列表=d.语言.枚举全部表达模式(语言,d.词,true,&本次->保护,目的,类别);
    库.模板=std::move(本次);
    if (库.模板->列表.状态!=新语言知识状态::已完成) return 库;
    std::set<稳定编码> 已列;
    for(const auto& m:库.模板->列表.信息组) {
        检查认知停止(stop);
        if (已列.insert(m.结构概念节点).second) 库.顺序.push_back(m.结构概念节点);
    }
    for(std::size_t i=0;i<库.顺序.size();i+=32) {
        const auto 页=std::span<const 稳定编码>(库.顺序).subspan(i,(std::min)(std::size_t{32},库.顺序.size()-i));
        auto 段=d.语言.读取结构概念段(页,stop);
        检查认知停止(stop);
        if(段.size()!=页.size()) throw std::logic_error("incomplete statement concept segment");
        for(std::size_t j=0;j<页.size();++j) {
            auto& r=段[j];
            if (r.状态==新语言知识状态::已完成 && (!r.信息 || r.信息->节点!=页[j]))
                throw std::logic_error("statement structure identity mismatch");
            库.结构.emplace(页[j],std::make_shared<新语言结构概念结果>(std::move(r)));
        }
    }
    汇合模式保护(库,stop);
    return 库;
}

const 来话模式库* 同次知识(const 认知依赖& d,稳定编码 语言) {
    if (d.来话 && d.来话->定位.语言节点==语言) return d.来话->库.get();
    return d.本次语种==语言 ? d.本次句型 : nullptr;
}

新语言表达模式列表结果 取来话模式(认知依赖& d,稳定编码 语言,bool 仅模板,
    std::vector<基础联合节点快照>* 保护=nullptr) {
    if(!d.来话||d.来话->定位.语言节点!=语言)return d.语言.枚举全部表达模式(语言,d.词,仅模板,保护);
    const auto& 原=仅模板 ? *d.来话->库->模板 : *d.来话->库->全集;
    if(保护)*保护=原.保护;
    return 原.列表;
}
新语言结构概念结果 取来话结构(认知依赖& d,稳定编码 id) {
    if(d.来话) {
        const auto i=d.来话->库->结构.find(id);
        if(i!=d.来话->库->结构.end())return *i->second;
    }
    return d.语言.获取结构概念(id);
}
解释原文范围 专名标量范围(std::uint64_t 起点,std::uint64_t 终点) {
    if (起点>终点 || !std::in_range<std::size_t>(终点))
        throw std::logic_error("name range cannot be represented in the source text");
    return {static_cast<std::size_t>(起点),static_cast<std::size_t>(终点)};
}
struct 专名现场项 final {
    稳定编码 C;解释原文范围 范围;
    std::optional<存在概念信息> 概念;
    std::optional<新存在身份保护信息> 身份;
    语言图专名绑定状态 状态=语言图专名绑定状态::非实例专名;
    std::vector<基础联合节点快照> 保护;
};
// 仅本次解释使用。每个实际专名查询均记录，包括被筛除的候选。
class 接收专名读取器 final : public 语言图专名绑定读取接口 {
public:
    接收专名读取器(认知依赖& d,稳定编码 root,std::stop_token stop):d_(d),root_(root),stop_(stop){}
    语言图专名绑定结果 读取实例专名(稳定编码 c,const 解释原文范围& range) const override {
        auto r=读(c,range);项目.push_back(r);
        return {r.状态, r.身份 ? std::optional<稳定编码>{r.身份->存在节点} : std::nullopt, std::move(r.保护)};
    }
    专名现场项 读(稳定编码 c,const 解释原文范围& range) const {
        专名现场项 out{c,range};
        检查认知停止(stop_);
        const auto cp=d_.存在概念.读取普通存在概念定义保护(c);
        if(cp.状态==正式概念读取状态::前提已变化){out.状态=语言图专名绑定状态::前提已变化;return out;}
        if(cp.状态==正式概念读取状态::依赖未就绪){out.状态=语言图专名绑定状态::资源失败;return out;}
        if(cp.状态==正式概念读取状态::非本提供者概念)return out;
        if(cp.状态!=正式概念读取状态::已读取||!cp.信息||cp.完整保护组.empty())throw std::logic_error("proper name concept read corrupt");
        out.概念=cp.信息;out.保护=cp.完整保护组;
        if(cp.信息->种类!=存在概念种类::专属||!cp.信息->对应存在节点)return out;
        检查认知停止(stop_);
        const auto ep=d_.存在.读取存在身份保护(*cp.信息->对应存在节点);
        if(ep.前提已变化){out.状态=语言图专名绑定状态::前提已变化;return out;}
        if(ep.状态==基础结构操作状态::资源失败){out.状态=语言图专名绑定状态::资源失败;return out;}
        if(ep.状态!=基础结构操作状态::已完成||!ep.信息) {out.状态=语言图专名绑定状态::前提已变化;return out;}
        if(ep.信息->专属存在概念节点!=c||ep.信息->存在节点!=*cp.信息->对应存在节点)
            throw std::logic_error("proper name concept and existence identity differ");
        const auto e=std::find_if(ep.预期节点组.begin(),ep.预期节点组.end(),[&](const auto& x){return x.结构.节点.编码==ep.信息->存在节点;});
        if(e==ep.预期节点组.end())throw std::logic_error("proper name existence identity protection missing");
        检查认知停止(stop_);
        const auto back=d_.存在概念.读取专属存在概念身份保护(c,ep.信息->存在节点,*e);
        if(back.状态==专属存在概念身份读取状态::资源失败){out.状态=语言图专名绑定状态::资源失败;return out;}
        if(back.状态==专属存在概念身份读取状态::前提已变化){out.状态=语言图专名绑定状态::前提已变化;return out;}
        if(back.状态!=专属存在概念身份读取状态::已完成)throw std::logic_error("proper name identity reverse read failed");
        并保护(out.保护,ep.预期节点组);并保护(out.保护,back.身份保护);out.身份=ep.信息;
        检查认知停止(stop_);
        const auto scope=关系处理服务::读取场景成员视图(d_.现实场景,
            {root_,关系视图深度::含子场景},ep.信息->存在节点);
        if(scope.状态==统一关系状态::资源失败){out.状态=语言图专名绑定状态::资源失败;return out;}
        if(scope.状态==统一关系状态::前提已变化){out.状态=语言图专名绑定状态::前提已变化;return out;}
        if(scope.状态!=统一关系状态::已完整枚举)throw std::logic_error("proper name reality scope unavailable");
        并保护(out.保护,scope.正式读据);
        out.状态=scope.成员.empty() ? 语言图专名绑定状态::不在范围 : 语言图专名绑定状态::已绑定;
        检查认知停止(stop_);
        return out;
    }
    mutable std::vector<专名现场项> 项目;
private:认知依赖& d_;稳定编码 root_;std::stop_token stop_;
};
using 入站角色=新语言知识参数角色;
using 入站语段组=std::map<入站角色,std::string_view>;

std::vector<入站语段组> 匹配整句结构槽(std::string_view 原文,
    const 新语言表达模式信息& 正式, const 新语言结构概念定义& 结构, std::stop_token 停止,
    来话未命中见证* 收集=nullptr) {
    const auto& 模式=正式.定义;
    auto 匹配 = 匹配正式表达模式(原文, 正式, true, 停止);
    using S = 表达模式匹配状态;
    if (匹配.状态 == S::停止) 检查认知停止(停止);
    if (匹配.状态 == S::额度不足) 资源();
    if (匹配.状态 == S::语法未支持)
        throw 推进中断{阶段::语言解释待完善,"命中模式的正式语法尚无执行合同"};
    if(收集&&!匹配.候选组.empty())收集->可用=false;
    std::vector<入站语段组> 结果;
    for (const auto& 候选 : 匹配.候选组) {
        入站语段组 角色材料;
        bool 完备 = true;
        const auto 局部材料 = 绑定正式模式局部角色(模式, 候选.材料);
        if (!局部材料) continue;
        for (const auto& [局部编号, 字面] : *局部材料) {
            const auto 角色 = std::ranges::find(结构.含义角色组, 局部编号, &新语言结构含义角色::局部编号);
            if (角色 == 结构.含义角色组.end()) throw std::logic_error("inbound pattern role mapping missing");
            const auto [位置, 新增] = 角色材料.try_emplace(角色->参数角色, 字面);
            if (!新增 && 位置->second != 字面) { 完备 = false; break; }
        }
        if (完备) 结果.push_back(std::move(角色材料));
    }
    return 结果;
}


std::optional<稳定编码> 读入站词(认知依赖& d,稳定编码 语言,std::string_view 词面) {
    if(词面.empty()) return {};
    const auto 词=d.词.按规范化词面查询(语言,严格UTF8字节精确规范化合同节点,std::string(词面));
    using S=新词条查询状态;
    if(词.状态==S::资源失败) 资源();
    if(词.状态==S::已找到 && 词.信息) return 词.信息->节点;
    if(词.状态!=S::未找到) throw std::logic_error("inbound word lookup incomplete");
    return {};
}

std::optional<新语言显式带单位I64> 读取显式带单位整数(认知依赖& d,稳定编码 语言,std::string_view 词面) {
    using S = 新语言分界工程状态;
    auto 结果 = d.语言.读取显式带单位I64(语言,词面,d.词);
    if (结果.状态 == S::资源失败) 资源();
    if (结果.状态 == S::前提已变化) 漂移();
    if (结果.状态 == S::未找到 || 结果.状态 == S::输入拒绝) return {};
    if (结果.状态 != S::已完成 || !结果.信息)
        throw std::logic_error("formal unit quantity read incomplete");
    return std::move(结果.信息);
}

struct 期望整数所求 final {
    std::int64_t 问,期望,取值;
    稳定编码 定义,持有者,对象,类型,单位;
};

std::optional<期望整数所求> 读期望整数所求(const 新关系实例树& 网) {
    if (网.根.has_value()==false || 网.内容项组.size()!=3) return {};
    const auto 找=[&](std::int64_t 编号) -> const 新关系出现& {
        return *std::ranges::find(网.内容项组,编号,&新关系出现::编号);
    };
    const auto& 问项=找(网.根.value().内容引用);
    const auto* 问=std::get_if<新内容算子>(&问项.内容);
    if (!问 || 问->态度种类!=新态度种类::询问 || 问->确认范围!=新确认范围::填项内容
        || 问->内容引用组.size()!=1) return {};
    const auto& 期望项=找(问->内容引用组.front());
    const auto* 期望=std::get_if<新内容算子>(&期望项.内容);
    if (!期望 || 期望->态度种类!=新态度种类::期望 || 期望->内容引用组.size()!=1
        || 期望->角色组.size()!=1 || 期望->角色组.front().名称!="持有者") return {};
    const auto* H=std::get_if<新绑定指称>(&期望->角色组.front().指称);
    const auto& 取值项=找(期望->内容引用组.front());
    const auto* 关系=std::get_if<新定义关系实例>(&取值项.内容);
    const auto 参数=关系 ? 读取特征取值外参(*关系) : std::nullopt;
    if (!H || H->类别!=新指称类别::存在 || !参数 || !有效(参数->值->待求单位)) return {};
    const auto* 待求=std::get_if<新疑问代词实例>(&参数->值->取值);
    if (!待求 || 待求->询问内容!=问项.编号 || 待求->待求类型概念!=参数->类型->节点) return {};
    return 期望整数所求{问项.编号,期望项.编号,取值项.编号,关系->定义,H->节点,
        参数->对象->节点,参数->类型->节点,参数->值->待求单位};
}

新关系实例树 形成期望整数答网(const 新关系实例树& 原问,const 期望整数所求& 所求,
    const 新语言显式带单位I64& 整数) {
    auto 回答=原问;
    回答.身份.reset();
    回答.根.value()={{},新表达用途::陈述,所求.期望};
    auto& 取值=*std::ranges::find(回答.内容项组,所求.取值,&新关系出现::编号);
    auto& 参数=std::get<新定义关系实例>(取值.内容).参数组.back();
    参数.取值=新类型化表达值{所求.类型,整数.单位,整数.值};
    参数.待求单位={};
    取值.所用知识组.push_back(整数.词条);
    std::erase_if(回答.内容项组,[&](const auto& 项) { return 项.编号==所求.问; });
    核验关系实例树结构(回答);
    return 回答;
}

// 首批支持一个正式字段关系中的类型化标量。其它内容结构由现有语言入口处理。
std::optional<新关系实例树> 尝试绑定待求标量(const 新关系实例树& 原问,
    const 正式表达需求& 表达,const 正式表达信息字段& 字段,const 新类型化表达值& 值) {
    const auto 题=原问.根.value().内容引用;
    const auto 找=[&](auto 编号){return std::ranges::find(原问.内容项组,编号,&新关系出现::编号);};
    const auto 问=std::get_if<新内容算子>(&找(题)->内容);
    if (!问 || 问->态度种类!=新态度种类::询问 || 问->确认范围!=新确认范围::填项内容
        || 问->内容引用组.size()!=1 || !问->共享角色映射.empty()) return {};
    const auto 对应角色=[&](std::string_view 名称,const 新绑定指称& 预期) {
        const auto 角色=std::ranges::find_if(问->角色组,[&](const auto& 项){return 项.名称==名称;});
        return 角色!=问->角色组.end() && 角色->指称==新表达指称{预期};
    };
    if (!对应角色("询问者",表达.说话者) || !对应角色("受询者",表达.受话者)) return {};
    auto 项=找(问->内容引用组.front());
    if (const auto* 态度=std::get_if<新内容算子>(&项->内容)) {
        if (态度->种类!=新内容算子种类::态度 || 态度->态度种类!=新态度种类::期望
            || 态度->内容引用组.size()!=1 || !态度->共享角色映射.empty()) return {};
        项=找(态度->内容引用组.front());
    }
    const auto* 单元=std::get_if<新静态含义单元>(&项->内容);
    if (!单元 || 单元->时间 || 单元->范围 || !项->角色映射.empty()) return {};
    const auto* 主体=std::get_if<新绑定指称>(&单元->主体);
    const auto* 谓项=std::get_if<新特征值谓项>(&单元->谓项);
    if (!主体 || 主体->节点!=字段.定位.信息节点 || !谓项 || 字段.定位.正式内容路径.size()!=1) return {};
    const auto* 字段角色=std::get_if<新绑定指称>(&谓项->特征类型);
    const auto* 参数=std::get_if<新表达指称>(&谓项->值);
    const auto* 待求=参数 ? std::get_if<新疑问代词实例>(参数) : nullptr;
    if (!字段角色 || (字段角色->节点!=字段.定位.正式内容路径.front() && 字段角色->节点!=值.类型)
        || !待求 || 待求->询问内容!=题 || 待求->待求类型概念!=值.类型
        || (谓项->统一关系 ? 谓项->统一关系->单位 : 稳定编码{})!=值.单位) return {};
    auto 回答=原问;
    回答.身份.reset();
    回答.根.value()={std::nullopt,新表达用途::陈述,问->内容引用组.front()};
    auto& 回答项=*std::ranges::find(回答.内容项组,项->编号,&新关系出现::编号);
    std::get<新特征值谓项>(std::get<新静态含义单元>(回答项.内容).谓项).值=值;
    std::erase_if(回答.内容项组,[&](const auto& 内容){return 内容.编号==题;});
    核验关系实例树结构(回答);
    return 回答;
}

std::optional<新关系实例树> 形成单选字段答网(const 新关系实例树& 原问,
    const 正式表达需求& 表达,const 正式表达信息字段& 字段,const 新类型化表达值& 值) {
    const auto 根=std::ranges::find(原问.内容项组,原问.根.value().内容引用,&新关系出现::编号);
    const auto* 问=根==原问.内容项组.end() ? nullptr : std::get_if<新内容算子>(&根->内容);
    if (!问 || 问->确认范围!=新确认范围::单项选择 || 字段.定位.正式内容路径.size()!=1) return {};
    const auto 是本次角色=[&](std::string_view 名称,const 新绑定指称& 指称) {
        const auto 项=std::ranges::find(问->角色组,名称,&新含义具名角色::名称);
        return 项!=问->角色组.end() && 项->指称==新表达指称{指称};
    };
    if (!是本次角色("询问者",表达.说话者) || !是本次角色("受询者",表达.受话者)) return {};
    新关系实例树 网;
    网.所属语言场景=原问.所属语言场景;
    网.根=新关系根定位{{},新表达用途::陈述,0};
    网.内容项组.push_back({0,新静态含义单元{
        新绑定指称{新指称类别::需求,字段.定位.信息节点,{}},
        新特征值谓项{新绑定指称{新指称类别::特征类型,字段.定位.正式内容路径.front(),{}},值,{}}}});
    核验关系实例树结构(网);
    return 网;
}

struct 来话关联结果 final {
    std::optional<新提问回答> 回答;
    std::string 未决原因;
    std::optional<新原所求项答复信息> 场景答复;
    std::optional<新原所求项答复结果> 新场景答复写回执{};
    bool 开放询问 = false;
};

struct 正式选项答语 final {
    std::optional<std::int64_t> 选项编号;
    std::vector<基础联合节点快照> 保护;
    std::vector<稳定编码> 所用模式;
    bool 多义 = false;
};

正式选项答语 解释正式单选答语(认知依赖&,const 接收需求认知会话语境&,
    const 新语言前置来源信息&,const 新关系实例树&,std::span<const 新正式提问单选项>,
    稳定编码 说话者,std::stop_token);


enum class 场景期望答语候选状态 { 不相关, 不相容, 可绑定, 材料未支持 };

场景期望答语候选状态 核场景期望答语候选(认知依赖& d,const 新外设先发候选& 候选,
    const 新正式消息角色材料& 接收角色,const std::optional<新语言显式带单位I64>& 带单位整数,
    bool 无单位整数,std::vector<基础联合节点快照>& 保护,基础只读预期& 来源保护) {
    using C = 场景期望答语候选状态;
    using S = 新正式发送原提问状态;
    using R = 新接收指代调用状态;
    const auto& 发送 = 候选.实际发送;
    const auto& 输出 = 候选.对应输出;
    if ((!带单位整数 && !无单位整数) || !输出.关联问题) return C::不相关;

    const auto Q = d.语言.读取问题(*输出.关联问题);
    if (!Q) 漂移();
    if (Q->定义.被问种类 != 新问题被问种类::场景期望值) return C::不相关;

    std::optional<新正式发送原提问答复读据> 答复读据;
    const auto 读 = d.语言.读取正式发送原提问(发送.消息节点,&答复读据);
    if (读.状态 == S::资源失败) 资源();
    if (读.状态 == S::前提已变化) 漂移();
    if (读.状态 == S::未找到) {
        const auto 留档 = d.语言.读取出站具体表达(Q->定义.出站来源);
        if (!留档) throw std::logic_error("sent scene question has no registered expression");
        if (!有效(留档->所用组织知识)) 漂移();
        return C::材料未支持;
    }
    if (读.状态 != S::已完成 || !读.信息 || !答复读据)
        throw std::logic_error("sent scene question has incomplete answer evidence");

    const auto& 原问 = *读.信息;
    const auto& 规格 = 原问.原提问.整数所求;
    if (答复读据->原问题 != Q->问题节点 || !答复读据->所求项节点
        || 原问.发送M != 发送.消息节点 || 原问.对应O != 输出.消息节点
        || 原问.外设场景 != 发送.场景节点 || 原问.外设窗口 != 发送.窗口节点
        || 原问.发送UTC != 发送.正式记录时间.纳秒 || 原问.原提问.候选话语原文 != 发送.UTF8正文
        || 原问.所求项.所求角色 != 新正式所求项角色::场景期望值 || !规格
        || 规格->场景需求来源 != Q->定义.出站来源 || !有效(规格->单位)
        || 原问.所求项.待求类型概念 != 规格->特征类型)
        throw std::logic_error("stored scene question disagrees with its actual send");

    并保护(保护,答复读据->完整保护);
    if (答复读据->当前整数答复) return C::不相关;
    const auto 发送角色 = d.语言.读取正式消息角色(发送.消息节点,新外设消息方向::发送);
    if (发送角色.状态 == R::资源失败) 资源();
    if (发送角色.状态 == R::前提已变化 || 发送角色.状态 == R::未找到
        || 发送角色.状态 == R::材料未就绪 || 发送角色.状态 == R::引用失效) 漂移();
    if (发送角色.状态 != R::已完成 || !发送角色.信息)
        throw std::logic_error("scene question sent role evidence is unreadable");
    const auto& 角色 = *发送角色.信息;
    if (角色.事实 != 答复读据->发送角色事实 || 角色.内部交互场景 != 答复读据->内部交互场景
        || 角色.说话者 != 原问.所求项.询问者 || 角色.受话者 != 原问.所求项.受询者) 漂移();
    并保护(来源保护,角色.证据预期);
    if (角色.内部交互场景 != 接收角色.内部交互场景
        || 角色.说话者 != 接收角色.受话者 || 角色.受话者 != 接收角色.说话者)
        return C::不相关;
    if (带单位整数 && 带单位整数->单位 != 规格->单位) return C::不相容;
    return C::可绑定;
}

// 双栏回答沿既有需求陈述解释。先核本次已采用的全文，再将它作为原问的回答。
bool 核完整双栏答复(认知依赖& d,const 新接收统一含义结果& U,const 新语言前置来源信息& 来源,
    const 新外设消息信息& 接收,const 正式表达需求& 表达,const 正式表达信息字段& 字段,
    const 双栏原问所求& 问,const 正式信息参数读取结果& D,std::vector<基础联合节点快照>& 保护) {
    using S=新需求操作状态;
    using A=新语言含义采用状态;
    if (!U.信息 || !U.信息->网.所属语言场景 || U.信息->来源!=来源.来源
        || U.信息->网.身份!=U.信息->节点 || U.信息->原文材料!=接收.正文材料节点
        || U.信息->说话者!=问.受询者 || U.信息->受话者!=问.询问者
        || U.信息->语言!=表达.成文参数.语言节点 || 表达.说话者.节点!=问.询问者
        || 表达.受话者.节点!=问.受询者 || !表达.来源关联.触发需求节点) return false;
    const auto M=接收.消息节点;
    const auto& k=U.信息->来源;
    if (k.接收消息节点!=M || k.原文起点 || !k.根出现路径.empty()
        || k.原文终点!=static_cast<std::uint64_t>(std::ranges::count_if(接收.UTF8正文,
            [](unsigned char b){return (b&0xc0)!=0x80;}))) return false;
    const auto P=d.语言.读取采用指定需求目标(U.信息->节点,k,d.特征);
    if (P.状态==A::资源失败) 资源();
    if (P.状态==A::前提已变化) 漂移();
    if (P.状态!=A::已采用 || !P.信息 || P.信息->采用含义节点!=U.信息->节点
        || P.信息->需求来源!=k || P.信息->需求主体!=问.受询者
        || !有效(P.信息->目标存在) || !有效(P.信息->目标特征类型)) return false;
    const auto H=d.需求.读取双栏答复主体(M);
    if (H.状态==S::资源失败) 资源();
    if (H.状态==S::前提已变化) 漂移();
    if (H.状态!=S::已找到 || H.主体!=问.需求主体 || H.自我!=问.询问者) return false;
    const auto id=字段.定位.信息节点;
    const auto 原=d.需求.读取需求治理信息(id);
    if (!原 || 原->执行域!=新需求执行域::被认知 || 原->活动状态!=新需求活动状态::活动
        || 原->需求主体存在节点!=H.主体 || 原->信息完善阶段!=新需求信息完善阶段::待完善
        || 原->首次接收认知来源 || 原->行动请求来源 || 原->场景后答首次来源 || 原->现代场景后答首次来源
        || !原->已知目标 || 原->已知目标->目标存在节点 || 原->已知目标->目标特征类型概念节点) return false;
    const auto 补问=d.存在概念.读取补问需求概念保护();
    if (补问.状态==正式结构操作状态::前提已变化) 漂移();
    if (补问.状态!=正式结构操作状态::已读取 || !补问.信息) return false;
    const auto Q=d.需求.读取正式信息参数保护(*表达.来源关联.触发需求节点,补问.信息->节点);
    using F=正式信息参数读取状态;
    if (Q.状态==F::资源失败) 资源();
    if (Q.状态==F::前提已变化) 漂移();
    if (Q.状态!=F::已读取 || !Q.信息 || !Q.信息->引用概念语义
        || Q.信息->引用概念语义->引用内容定位!=字段.定位) return false;
    for (const auto* 组:{&U.完整保护,&P.完整保护,&H.完整保护,&补问.完整保护组,&Q.完整保护组,&D.完整保护组}) {
        if (组->empty()) throw std::logic_error("incomplete dual answer protection");
        并保护(保护,*组);
    }
    bool 是触发栏=false;
    for (auto 槽:{先天特征类型槽::需求目标存在,先天特征类型槽::需求目标FT}) {
        const auto 类=d.特征概念.读取先天特征类型槽(槽);
        if (类.状态==特征概念规则状态::资源失败) 资源();
        if (类.状态==特征概念规则状态::前提已变化) 漂移();
        if (!类.类型根) return false;
        const auto 栏=*类.类型根;
        是触发栏|=栏==字段.定位.正式内容路径.front();
        const auto 项=std::ranges::find(D.信息->直接内容组,栏,&正式直接内容项::特征类型);
        if (项==D.信息->直接内容组.end() || 项->内容.状态!=正式内容值状态::当前未知) return false;
        const auto 范围=读取正式字段询问范围(D,栏,d.存在概念,d.特征概念);
        if (范围.状态==结构项概念保护状态::前提已变化) 漂移();
        const auto& 待求=槽==先天特征类型槽::需求目标存在 ? 问.目标存在 : 问.目标特征类型;
        if (范围.状态!=结构项概念保护状态::已读取 || 范围.内容概念!=待求.待求类型概念) return false;
        并保护(保护,类.完整保护组);
        并保护(保护,范围.完整保护组);
    }
    if (d.需求.读取需求治理信息(id)!=原) 漂移();
    return 是触发栏 && 问.目标存在.待求类型概念!=问.目标特征类型.待求类型概念;
}

// 仅识别需要上下文的正式句式。具体词义及省略的名称关系和范围 仍由语言所有者逐问核取。
bool 命中称名省略句式(认知依赖& d,稳定编码 语种,std::string_view 原文,bool 已定位回复,std::stop_token 停止) {
    using K=新语言知识状态;
    using P=表达模式匹配状态;
    const auto 核知识=[](K s) {
        if (s==K::额度不足 || s==K::工程未完成) 资源();
        if (s==K::读取漂移 || s==K::未找到) 漂移();
        if (s!=K::已完成) throw std::logic_error("direction statement knowledge unavailable");
    };
    const auto 匹配=[&](const 新语言表达模式列表结果& 列表) {
        核知识(列表.状态);
        for (const auto& m:列表.信息组) {
            检查认知停止(停止);
            const auto k=取来话结构(d,m.结构概念节点);
            核知识(k.状态);
            if (!k.信息) throw std::logic_error("missing direction statement structure");
            const auto& 定义=k.信息->定义;
            if (!定义.句型展开 || 定义.句型展开->内容项组.size()!=1) continue;
            const auto* 叶=std::get_if<新静态含义单元>(&定义.句型展开->内容项组.front().内容);
            const auto* 项=叶 ? std::get_if<新特征值谓项>(&叶->谓项) : nullptr;
            const auto* 值=项 ? std::get_if<新类型化表达值>(&项->值) : nullptr;
            const auto* v=值 ? std::get_if<std::int64_t>(&值->准确值) : nullptr;
            const auto* ft=项 ? std::get_if<新绑定指称>(&项->特征类型) : nullptr;
            const bool 同义=ft && 有效(ft->节点) && 定义==首次名称结构(ft->节点,false);
            const bool 所指=ft && 有效(ft->节点) && 定义==概念所指结构(ft->节点,1);
            // 纯槽短答没有独立语境线索，须先定位原问；定位不能代替概念绑定。
            if (所指 && !已定位回复 && !std::ranges::any_of(m.定义.组成项组,[](const auto& t){
                return t.种类==新语言表达组成种类::固定词面 && !新_语言类::读取短答词面(t.词面).empty();
            })) continue;
            if (!所指 && !同义 && (!v || *v < -1 || *v > 1 || !有效(值->类型) || 定义!=方向答语结构(值->类型,*v))) continue;
            const auto r=匹配正式表达模式(原文,m,false,停止);
            if (r.状态==P::停止) 检查认知停止(停止);
            if (r.状态==P::前提变化) 漂移();
            if (r.状态==P::额度不足) 资源();
            if (r.状态!=P::已完成) throw std::logic_error("direction statement matching failed");
            if (!r.候选组.empty()) return true;
        }
        return false;
    };
    if (d.来话 && d.来话->定位.语言节点==语种) return 匹配(d.来话->库->模板->列表);
    return 匹配(取来话模式(d,语种,true));
}

来话关联结果 关联所求信息(认知依赖& d,const 接收需求认知会话语境& context,
    const 新语言前置来源信息& 来源,const 新外设消息信息& 接收,std::stop_token stop,
    const 新接收统一含义结果* 已采用需求=nullptr,bool 仅方向省略=false) {
    const auto 词面=新_语言类::读取短答词面(来源.固定UTF8原文);
    const auto 词=已采用需求 || 仅方向省略 ? std::nullopt : 读入站词(d,context.语言,词面);
    std::vector<基础联合节点快照> 词义保护;
    const auto 值组=词 ? d.语言.读取类型化词义(*词,词义保护) : std::vector<新类型化表达值>{};
    const auto 数值短答=已采用需求 || 仅方向省略 ? std::nullopt : 读取显式带单位整数(d,context.语言,词面);
    const bool 无单位整数 = !仅方向省略 && !已采用需求 && !数值短答 && 新_语言类::读取无单位整数答语(词面).has_value();
    if (!仅方向省略 && !已采用需求 && !接收.回应消息节点 && 值组.empty() && !数值短答 && !无单位整数) return {};
    if (数值短答 || 无单位整数) {
        using S=新原所求项答复状态;
        auto 旧答 = d.语言.按原消息读取整数答复(接收.消息节点);
        if (旧答.状态==S::资源失败) 资源();
        if (旧答.状态==S::前提已变化) 漂移();
        if (旧答.状态==S::已关联 && 旧答.信息 && 旧答.信息->发送)
            return {{},{},std::move(旧答.信息)};
    }
    using R=新接收指代调用状态;
    const auto 接收角色=d.语言.读取正式消息角色(接收.消息节点,新外设消息方向::接收);
    if (接收角色.状态==R::资源失败) 资源();
    if (接收角色.状态==R::前提已变化) 漂移();
    if (接收角色.状态!=R::已完成 || !接收角色.信息)
        throw std::logic_error("answer source role read incomplete");
    if (!接收角色.信息->事实 || !接收角色.信息->内部交互场景
        || !接收角色.信息->说话者 || 接收角色.信息->受话者!=context.已绑定自我)
        return {{}, "来话缺少本交互的正式双方依据"};
    struct 匹配 final {
        稳定编码 Q,E,发送;
        新关系实例树 网;
        std::optional<稳定编码> 选中项;
        std::vector<基础联合节点快照> 保护;
        bool 开放询问=false;
    };
    std::optional<匹配> 唯一;
    bool 有原问=false,范围不符=false,未支持=false;
    std::optional<稳定编码> 场景候选;
    std::vector<std::pair<稳定编码,稳定编码>> 方向候选;
    std::vector<基础联合节点快照> 候选保护;
    if (数值短答) 并保护(候选保护,数值短答->保护);
    using F=新外设事实状态;
    const auto 先发=d.外设.读取回复前同窗实发候选(接收.消息节点);
    if (先发.状态==F::资源失败) 资源();
    if (先发.状态==F::未就绪) 漂移();
    if (先发.状态!=F::已完成 || !先发.接收
        || 先发.证据预期.节点组.empty() || 先发.证据预期.字段集合组.empty())
        throw std::logic_error("prior sent question transport evidence incomplete");
    const auto& 原来话=*先发.接收;
    if (原来话.消息节点!=接收.消息节点 || 原来话.来源!=接收.来源
        || 原来话.场景节点!=接收.场景节点 || 原来话.窗口节点!=接收.窗口节点
        || 原来话.正文材料节点!=接收.正文材料节点 || 原来话.UTF8正文!=接收.UTF8正文
        || 原来话.正式记录时间.纳秒!=接收.正式记录时间.纳秒
        || 原来话.回应消息节点!=接收.回应消息节点) 漂移();
    auto 来源保护=先发.证据预期;
    并保护(来源保护,接收角色.信息->证据预期);
    for (const auto& 候选 : 先发.候选组) {
        检查认知停止(stop);
        const auto& 发送=候选.实际发送;
        const auto& 输出=候选.对应输出;
        if (接收.回应消息节点 && 接收.回应消息节点!=输出.消息节点) continue;
        using 场景候选状态 = 场景期望答语候选状态;
        if (!仅方向省略) switch (核场景期望答语候选(d,候选,*接收角色.信息,数值短答,无单位整数,候选保护,来源保护)) {
        case 场景候选状态::不相关: break;
        case 场景候选状态::不相容: 有原问=true; 范围不符=true; break;
        case 场景候选状态::材料未支持: 未支持=true; break;
        case 场景候选状态::可绑定:
            if (唯一 || 场景候选) return {{}, "本次来话存在多个正式绑定，未关联"};
            场景候选=发送.消息节点;
            break;
        }
        if (!输出.表达需求) continue;
        const auto E=*输出.表达需求;
        const auto 表达=d.语言.读取正式表达需求(E);
        if (仅方向省略 && !表达) 漂移();
        if (!表达 || !表达->来源关联.触发需求节点 || 表达->表达用途!=新表达用途::疑问) continue;
        if (仅方向省略!=std::holds_alternative<正式表达名称方向>(表达->表达对象)) continue;
        const auto Q=*表达->来源关联.触发需求节点;
        const auto 反读输出=d.外设.读取表达输出(E);
        if (仅方向省略 && (!反读输出 || 反读输出->消息节点!=输出.消息节点)) 漂移();
        if (!反读输出 || 反读输出->消息节点!=输出.消息节点
            || 表达->成文参数.交互窗口!=接收.窗口节点 || 表达->成文参数.交互作用域!=接收.场景节点) continue;
        const auto 发送角色=d.语言.读取正式消息角色(发送.消息节点,新外设消息方向::发送);
        if (发送角色.状态==R::资源失败) 资源();
        if (发送角色.状态==R::前提已变化) 漂移();
        if (发送角色.状态!=R::已完成 || !发送角色.信息)
            throw std::logic_error("sent question role read incomplete");
        const auto& 双方=*发送角色.信息;
        if (数值短答 || 无单位整数) 并保护(来源保护,双方.证据预期);
        if (!双方.事实 || 双方.内部交互场景!=接收角色.信息->内部交互场景
            || 双方.说话者!=接收角色.信息->受话者 || 双方.受话者!=接收角色.信息->说话者
            || 双方.说话者!=表达->说话者.节点 || 双方.受话者!=表达->受话者.节点) continue;
        if (仅方向省略) {
            const auto& 方向=std::get<正式表达名称方向>(表达->表达对象);
            if (方向.内部场景!=双方.内部交互场景 || 表达->成文参数.语言节点!=context.语言) continue;
            并保护(来源保护,双方.证据预期);
            方向候选.emplace_back(E,发送.消息节点);
            continue;
        }
        if (const auto* 开放=std::get_if<正式表达服务需求内容>(&表达->表达对象)) {
            // 第一次进入还未解释来话。仅在需求陈述经采用后，以发送时的角色与原网核对。
            if (!已采用需求 || !已采用需求->信息 || 开放->内部场景!=双方.内部交互场景) continue;
            const auto& u=*已采用需求->信息;
            if (u.来源!=来源.来源 || u.来源.接收消息节点!=接收.消息节点 || u.来源.原文起点
                || !u.来源.根出现路径.empty() || u.来源.原文终点!=标量数(接收.UTF8正文)
                || u.网.身份!=u.节点 || !u.网.所属语言场景 || u.原文材料!=接收.正文材料节点
                || u.语言!=表达->成文参数.语言节点 || u.说话者!=双方.受话者 || u.受话者!=双方.说话者) continue;
            const auto H=d.需求.读取双栏答复主体(接收.消息节点);
            if (H.状态==新需求操作状态::资源失败) 资源();
            if (H.状态==新需求操作状态::前提已变化) 漂移();
            if (H.状态!=新需求操作状态::已找到 || H.主体!=开放->服务对象 || H.自我!=双方.说话者
                || !H.来源 || H.来源->认知采用!=开放->登记来源) continue;
            const auto P=d.语言.读取采用指定需求目标(u.节点,u.来源,d.特征);
            if (P.状态==新语言含义采用状态::资源失败) 资源();
            if (P.状态==新语言含义采用状态::前提已变化) 漂移();
            if (P.状态!=新语言含义采用状态::已采用 || !P.信息 || P.信息->需求主体!=u.说话者
                || P.信息->需求来源!=u.来源 || P.信息->采用含义节点!=u.节点) continue;
            const auto 已答=d.语言.读取服务需求表达回答(E);
            if (已答 && (已答->发送消息!=发送.消息节点 || 已答->接收消息!=接收.消息节点)) continue;
            if (唯一 || 场景候选) return {{}, "同一需求陈述符合多个已发问题，保留原来话"};
            std::vector<基础联合节点快照> 保护;
            const auto 原问=d.语言.读取提问原含义(E,保护);
            if (!原问 || !服务需求原问核同(*原问,*表达)) {未支持=true;continue;}
            for (const auto* 组:{&已采用需求->完整保护,&P.完整保护,&H.完整保护}) {
                if (组->empty()) throw std::logic_error("missing open question answer protection");
                并保护(保护,*组);
            }
            并保护(来源保护,双方.证据预期);
            auto 网=u.网;
            网.身份.reset();
            唯一=匹配{Q,E,发送.消息节点,std::move(网),{},std::move(保护),true};
            continue;
        }
        const auto Q读=d.需求.读取需求治理信息(Q);
        const auto* 字段=std::get_if<正式表达信息字段>(&表达->表达对象);
        if (已采用需求 && (!字段 || 字段->角色!=正式表达字段角色::目标栏)) continue;
        if (!Q读 || !Q读->完整目标 || !Q读->完整目标->目标.引用内容定位
            || !字段 || 字段->定位.正式内容路径.size()!=1) continue;
        const auto& 所求=*Q读->完整目标->目标.引用内容定位;
        if (所求.引用需求节点!=字段->定位.信息节点 || 所求.正式内容路径!=字段->定位.正式内容路径) continue;
        const auto 旧答=d.语言.读取提问回答(Q);
        if (旧答) {
            if (数值短答 || 无单位整数) 并保护(候选保护,旧答->完整保护);
            if (旧答->表达需求==E && 旧答->发送消息==发送.消息节点
                && 旧答->接收消息==接收.消息节点) return {旧答,{}};
            if (接收.回应消息节点) return {{}, "原问题已有正式关联，保留本次来话"};
            continue;
        }
        if (Q读->补问答案) continue;
        std::vector<基础联合节点快照> 保护;
        std::vector<新正式提问单选项> 单选;
        const auto 原问=d.语言.读取提问原含义(E,保护,&单选);
        if (!原问) {未支持=true;continue;}
        const auto 双栏=字段->角色==正式表达字段角色::目标栏 ? 读取双栏原问所求(*原问) : std::nullopt;
        if (双栏 && !已采用需求) continue;
        if (已采用需求 && !双栏) continue;
        有原问=true;
        const auto 正式字段=d.需求.读取正式信息参数保护(字段->定位.信息节点,字段->范围概念);
        using F=正式信息参数读取状态;
        if (正式字段.状态==F::资源失败) 资源();
        if (正式字段.状态==F::前提已变化) 漂移();
        if (正式字段.状态!=F::已读取 || !正式字段.信息)
            throw std::logic_error("pending question field read incomplete");
        if (数值短答 || 无单位整数) {
            并保护(候选保护,保护);
            并保护(候选保护,正式字段.完整保护组);
        }
        const auto 字段码=字段->定位.正式内容路径.front();
        const auto 本栏=std::ranges::find(正式字段.信息->直接内容组,字段码,&正式直接内容项::特征类型);
        if (本栏==正式字段.信息->直接内容组.end() || 本栏->内容.状态!=正式内容值状态::当前未知) continue;
        const auto 建匹配=[&](新关系实例树 网,std::optional<稳定编码> 选中项) {
            if (!数值短答 && !无单位整数) 并保护(来源保护,双方.证据预期);
            唯一=匹配{Q,E,发送.消息节点,std::move(网),选中项,保护};
        };
        if (双栏) {
            if (!单选.empty() || !Q读->复合来源 || Q读->活动状态!=新需求活动状态::活动
                || 发送.正式记录时间.纳秒>=接收.正式记录时间.纳秒
                || !核完整双栏答复(d,*已采用需求,来源,接收,*表达,*字段,*双栏,正式字段,保护)) {
                未支持=true;
                continue;
            }
            if (唯一) return {{}, "同一需求陈述符合多个已发问题，保留原来话"};
            auto 网=已采用需求->信息->网;
            网.身份.reset();
            建匹配(std::move(网),{});
            continue;
        }
        if (const auto 数值=读期望整数所求(*原问)) {
            using C=特征概念规则状态;
            const auto 值域栏=d.特征概念.读取先天特征类型槽(先天特征类型槽::目标域);
            if (值域栏.状态==C::资源失败) 资源();
            if (值域栏.状态==C::前提已变化) 漂移();
            const auto 原需求=d.需求.读取需求治理信息(所求.引用需求节点);
            if (!单选.empty() || 值域栏.类型根!=字段码 || !原需求 || !原需求->首次接收认知来源
                || !原需求->已知目标) {未支持=true;continue;}
            const auto& 目标=*原需求->已知目标;
            if (目标.目标形式!=新需求目标形式::值 || 目标.目标值域概念节点
                || 目标.目标存在节点!=数值->对象 || 目标.目标特征类型概念节点!=数值->类型
                || 原需求->需求主体存在节点!=数值->持有者) continue;
            if (!数值短答 || 数值短答->单位!=数值->单位) {范围不符=true;continue;}
            const auto FT=d.特征.读取正式特征类型保护(数值->类型);
            if (FT.状态==C::资源失败) 资源();
            if (FT.状态==C::前提已变化) 漂移();
            if (!FT.信息 || FT.保护.empty() || FT.信息->完整域.单位!=数值->单位
                || FT.信息->完整域.材料类型!=特征概念材料物理类型::I64标量) {未支持=true;continue;}
            const auto* 域=std::get_if<std::vector<特征概念I64闭区间>>(&FT.信息->完整域.值域);
            if (!域) {未支持=true;continue;}
            并保护(候选保护,FT.保护);
            if (std::ranges::none_of(*域,[&](const auto& 区间) {
                return 区间.下界<=数值短答->值 && 数值短答->值<=区间.上界;
            })) {范围不符=true;continue;}
            const 关系概念类 登记;
            const auto 取值=登记.读取首批特征取值身份();
            if (取值.状态==统一关系状态::资源失败) 资源();
            if (!取值.身份 || 数值->定义!=*取值.身份) {未支持=true;continue;}
            const auto 定义=登记.读取关系定义(*取值.身份);
            if (定义.状态==统一关系状态::资源失败) 资源();
            if (定义.状态==统一关系状态::前提已变化) 漂移();
            if (定义.状态!=统一关系状态::已读取) {未支持=true;continue;}
            if (唯一 || 场景候选) return {{}, "本次来话存在多个正式绑定，未关联"};
            并保护(保护,值域栏.完整保护组);
            并保护(保护,正式字段.完整保护组);
            并保护(保护,定义.读据);
            建匹配(形成期望整数答网(*原问,*数值,*数值短答),{});
            continue;
        }
        const auto 范围=读取正式字段询问范围(正式字段,字段码,d.存在概念,d.特征概念);
        using C=结构项概念保护状态;
        if (范围.状态==C::前提已变化) 漂移();
        if (范围.状态!=C::已读取 || !范围.内容概念) {未支持=true;continue;}
        const auto 定义=d.存在概念.读取正式结构概念保护(*范围.内容概念);
        if (定义.状态==正式结构操作状态::前提已变化) 漂移();
        if (定义.状态!=正式结构操作状态::已读取 || !定义.信息)
            throw std::logic_error("pending question enumeration definition unavailable");
        const auto* 枚举=std::get_if<基础范围概念定义>(&定义.信息->定义);
        if (!枚举 || 枚举->原语!=基础概念原语::I64有限枚举) {未支持=true;continue;}
        auto 候选值组=值组;
        正式选项答语 语义答语;
        std::optional<新类型化表达值> 语义成员;
        if (!单选.empty() && 接收.回应消息节点) {
            语义答语=解释正式单选答语(d,context,来源,*原问,单选,*接收角色.信息->说话者,stop);
            if (语义答语.多义) return {{}, "本次答语对应多个正式含义，未关联"};
            if (语义答语.选项编号) {
                const auto 项=std::ranges::find_if(单选,[&](const auto& 候选) {
                    return 候选.绑定.内容编号==*语义答语.选项编号;
                });
                if (项==单选.end()) throw std::logic_error("answer option absent from the formal question");
                语义成员=项->绑定.成员;
                if (std::ranges::find(候选值组,*语义成员)==候选值组.end())
                    候选值组.push_back(*语义成员);
            }
        }
        for (const auto& 值 : 候选值组) {
            const auto* 成员=std::get_if<std::int64_t>(&值.准确值);
            if (值.类型!=*范围.内容概念 || 有效(值.单位) || !成员
                || std::ranges::find(枚举->整数参数,*成员)==枚举->整数参数.end()) {范围不符=true;continue;}
            std::optional<稳定编码> 选中项;
            std::optional<新关系实例树> 答网;
            if (单选.empty()) {
                答网=尝试绑定待求标量(*原问,*表达,*字段,值);
            } else {
                const auto 项=std::ranges::find_if(单选,[&](const auto& 候选){return 候选.绑定.成员==值;});
                if (项==单选.end()) {范围不符=true;continue;}
                选中项=项->节点;
                答网=形成单选字段答网(*原问,*表达,*字段,值);
            }
            if (!答网) {未支持=true;continue;}
            if (唯一 || 场景候选) return {{}, "本次来话存在多个正式绑定，未关联"};
            if (值==语义成员) 答网->内容项组.front().所用知识组=语义答语.所用模式;
            const std::array<const std::vector<基础联合节点快照>*,4> 保护组{
                &词义保护,&正式字段.完整保护组,&范围.完整保护组,&定义.完整保护组};
            for (const auto* 读据 : 保护组)
                保护.insert(保护.end(),读据->begin(),读据->end());
            并保护(保护,语义答语.保护);
            建匹配(std::move(*答网),选中项);
        }
    }
    if (仅方向省略) {
        if (来源.来源.接收消息节点!=接收.消息节点 || 来源.来源.原文起点
            || 来源.来源.原文终点!=标量数(接收.UTF8正文) || !来源.来源.根出现路径.empty()
            || 来源.固定文本材料!=接收.正文材料节点 || 来源.固定UTF8原文!=接收.UTF8正文) 漂移();
        using P=基础节点组追加状态;
        检查认知停止(stop);
        稳定编码 E{};
        const auto 状态=d.语言.关联名称方向回答(方向候选,接收.消息节点,来源保护,stop,E);
        if (状态==P::资源失败) 资源();
        if (状态==P::预期不符) { 检查认知停止(stop); 漂移(); }
        if (状态==P::入口拒绝) return {{}, "称名答语缺唯一有效上下文，保留原来话"};
        if (状态!=P::已完成 || !有效(E)) throw std::logic_error("direction answer publication failed");
        const auto 表达=d.语言.读取正式表达需求(E);
        if (!表达) 漂移();
        auto 读回=读取名称方向答据(d.语言,E,*表达,stop);
        if (读回.状态==R::资源失败) 资源();
        if (读回.状态==R::前提已变化 || 读回.状态==R::引用失效 || 读回.状态==R::未找到
            || 读回.状态==R::材料未就绪) { 检查认知停止(stop); 漂移(); }
        if (读回.状态==R::输入拒绝) return {{}, "原问答复与本次比较来源不符"};
        if (读回.状态!=R::已完成 || !读回.信息)
            throw std::logic_error("direction answer evidence unavailable");
        auto& a=读回.信息->回答;
        if (a.表达需求!=E || a.接收消息!=接收.消息节点 || a.含义.身份!=a.节点
            || std::ranges::count_if(先发.候选组,[&](const auto& p){
                return p.实际发送.消息节点==a.发送消息 && p.对应输出.消息节点==读回.信息->输出
                    && p.对应输出.表达需求==E;
            })!=1) throw std::logic_error("direction answer source readback mismatch");
        return {std::move(a),{}};
    }
    if (未支持) return {{}, "待答问题含有暂未支持或未完整取得的所求结构，保留来话"};
    if (场景候选) {
        检查认知停止(stop);
        const auto 场景 = d.语言世界.建立或取得接收来源场景(接收.消息节点);
        if (场景.状态==新来源子场景状态::资源失败) 资源();
        if (场景.状态==新来源子场景状态::前提已变化) 漂移();
        if (!场景.信息) throw std::logic_error("scene answer source scene unavailable");
        auto 答复=d.语言.保存正式整数所求答复(*场景候选,接收.消息节点,context.语言,候选保护,来源保护);
        using S=新原所求项答复状态;
        if (答复.本次已发表身份) {
            if (答复.状态==S::已关联 && (!答复.信息 || 答复.信息->发送!=场景候选))
                throw std::logic_error("published scene answer does not match its selected send");
            return {{},{},{},std::move(答复)};
        }
        if (答复.状态==S::资源失败) 资源();
        if (答复.状态==S::前提已变化) 漂移();
        if (答复.状态==S::待确认 || 答复.状态==S::输入拒绝 || 答复.状态==S::答复单位不符)
            return {{}, "正式原问复核未取得合法答复，保留来话"};
        if (答复.状态==S::正式材料暂不可用)
            throw 推进中断{阶段::前提变化,"正式答复关联材料尚未就绪，按原来话重读"};
        if (答复.状态!=S::已关联 || !答复.信息 || 答复.信息->原消息!=接收.消息节点
            || 答复.信息->发送!=场景候选)
            throw std::logic_error("scene question answer publication could not be read back");
        return {{},{},std::move(答复.信息)};
    }
    if (!唯一) {
        if (已采用需求 && 接收.回应消息节点) return {{}, "明示回复未核同原问，保留原来话"};
        if (有原问)
            return {{}, 范围不符 ? "来话的类型或成员不在本次所求范围" : "来话未取得合法的待求绑定"};
        return {};
    }
    检查认知停止(stop);
    const auto 语言场景=d.语言世界.建立或取得接收来源场景(接收.消息节点);
    if (语言场景.状态==新来源子场景状态::资源失败) 资源();
    if (语言场景.状态==新来源子场景状态::前提已变化) 漂移();
    if (!语言场景.信息) throw std::logic_error("answer source scene unavailable");
    if (已采用需求 && 唯一->网.所属语言场景!=语言场景.信息->场景节点) 漂移();
    唯一->网.所属语言场景=语言场景.信息->场景节点;
    // 原问中的场景参数沿用；本次回答的原文范围和词条来自实际来话。
    if (!已采用需求) for (auto& 项:唯一->网.内容项组) {
        项.原文范围组.clear();
        const auto* 单元=std::get_if<新静态含义单元>(&项.内容);
        if ((单元 && std::holds_alternative<新特征值谓项>(单元->谓项))
            || std::holds_alternative<新定义关系实例>(项.内容)) {
            项.原文范围组.push_back({static_cast<std::int64_t>(来源.来源.原文起点),
                static_cast<std::int64_t>(来源.来源.原文终点-来源.来源.原文起点)});
            if (单元 && 词) 项.所用知识组.push_back(*词);
        }
    }
    并保护(唯一->保护,候选保护);
    const auto 发表=d.语言.保存提问回答(唯一->E,唯一->发送,接收.消息节点,唯一->网,唯一->保护,
        来源保护,唯一->选中项);
    using P=基础节点组追加状态;
    if (发表==P::资源失败) 资源();
    if (发表==P::预期不符) 漂移();
    if (发表==P::入口拒绝) return {{}, "本次待求项已经改变，保留原来话"};
    if (发表!=P::已完成) throw std::logic_error("formal answer publication failed");
    auto 复读=唯一->开放询问 ? d.语言.读取服务需求表达回答(唯一->E) : d.语言.读取提问回答(唯一->Q);
    if (!复读 || 复读->表达需求!=唯一->E || 复读->接收消息!=接收.消息节点 || 复读->发送消息!=唯一->发送)
        throw std::logic_error("answer association readback mismatch");
    唯一->网.身份=复读->节点;
    if (复读->含义!=唯一->网) throw std::logic_error("answer meaning readback mismatch");
    if (唯一->开放询问) return {std::move(复读),{},{},{},true};
    if (已采用需求) {
        const auto 反查=d.语言.按答案节点读取提问回答(复读->节点);
        using L=新语言分界工程状态;
        if (反查.状态==L::资源失败) 资源();
        if (反查.状态==L::前提已变化) 漂移();
        if (反查.状态!=L::已完成 || !反查.信息 || 反查.信息->补问需求!=唯一->Q
            || 反查.信息->答复.含义!=复读->含义 || 反查.信息->答复.发送消息!=唯一->发送
            || 反查.信息->答复.接收消息!=接收.消息节点 || 反查.信息->答复.表达需求!=唯一->E)
            throw std::logic_error("dual answer reverse lookup mismatch");
    }
    return {std::move(复读),{}};
}

概念名称候选保护结果 读入站名称(认知依赖& d,稳定编码 语言,std::string_view 词面) {
    const auto 词=读入站词(d,语言,词面);
    using S=概念名称关系查询状态;
    if(!词) return {S::未找到};
    auto 名称=d.名称.读取词条名称候选保护(*词);
    if(名称.状态==S::资源失败 || 名称.状态==S::读取未完成 || 名称.状态==S::工程未完成) 资源();
    if(名称.状态==S::依赖已变化 || 名称.状态==S::读取漂移) 漂移();
    if(名称.状态!=S::未找到 && 名称.状态!=S::已找到)
        throw std::logic_error("inbound name material unavailable");
    return 名称;
}

struct 已读含义网模式 final {
    新关系实例树 模板;
    std::string 原文角色;
    稳定编码 模式;
    新语言表达模式信息 文面;
    std::string 原文槽;
    std::vector<基础联合节点快照> 保护;
    std::vector<新语言结构含义角色> 角色声明;
    std::string 说话角色;
};

std::vector<已读含义网模式> 读取原文槽模式(认知依赖& d, 稳定编码 语言, std::stop_token 停止,
    const std::vector<新语言表达模式信息>* 同次模式组 = nullptr) {
    using K = 新语言知识状态;
    using W = 新语言表达组成种类;
    const auto 核知识 = [](K 状态) {
        if (状态 == K::工程未完成 || 状态 == K::额度不足) 资源();
        if (状态 == K::读取漂移) 漂移();
        if (状态 == K::未支持) throw 推进中断{阶段::语言解释待完善,"正式表达模式承载未支持"};
        if (状态 != K::已完成) throw std::logic_error("meaning template mode read failed");
    };
    const auto* 库=同次知识(d,语言);
    新语言表达模式列表结果 模式组;
    if (!同次模式组) {
        if (!库) 模式组=取来话模式(d,语言,true);
        const auto& 列表=库 ? 库->模板->列表 : 模式组;
        if (列表.状态==K::未找到) return {};
        核知识(列表.状态);
        同次模式组=&列表.信息组;
    }
    std::vector<已读含义网模式> 结果;
    // 名称必须来自本轮正式查询。仅复用有读据的唯一说话者指代，未命中及歧义不缓存。
    std::map<std::string,std::vector<基础联合节点快照>> 说话者读据;
    for (const auto& 模式 : *同次模式组) {
        检查认知停止(停止);
        const 新语言结构概念结果* 缓存=nullptr;
        if (库) {
            const auto i=库->结构.find(模式.结构概念节点);
            if (i!=库->结构.end()) 缓存=i->second.get();
        }
        新语言结构概念结果 当次;
        if (!缓存) 当次=d.语言.获取结构概念(模式.结构概念节点);
        const auto& 结构=缓存 ? *缓存 : 当次;
        核知识(结构.状态);
        if (!结构.信息) throw std::logic_error("registered cognition structure missing");
        const auto& 定义 = 结构.信息->定义;
        if (!定义.句型展开 || 定义.种类 != 新语言结构信息种类::认知态度
            || 定义.句型展开->根.value().表达用途 != 新表达用途::陈述
            || !模式.定义.修饰槽标识组.empty()) continue;
        const 新模板原文槽* 原文槽 = nullptr;
        bool 多槽 = false;
        for (const auto& 项 : 定义.句型展开->内容项组) {
            if (const auto* 槽 = std::get_if<新模板原文槽>(&项.内容)) {
                if (原文槽) 多槽 = true;
                原文槽 = 槽;
            }
        }
        if (!原文槽 || 多槽) continue;
        const auto& 映射组 = 模式.定义.映射组;
        const auto 映射 = std::ranges::find(映射组, 原文槽->局部角色,
            &新语言槽位含义映射::含义角色局部编号);
        if (映射 == 映射组.end()) continue;
        已读含义网模式 读{*定义.句型展开, 原文槽->局部角色, 模式.节点,
            模式, 映射->槽位字母};
        for (const auto& 角色 : 定义.含义角色组) {
            if (角色.参数角色 != 新语言知识参数角色::主体 || 角色.种类 != 新语言知识角色种类::领域对象引用
                || std::ranges::find(角色.允许类别组,新语言知识角色类别::存在) == 角色.允许类别组.end()) continue;
            if (!读.说话角色.empty()) { 读.说话角色.clear(); break; }
            读.说话角色 = 角色.局部编号;
        }
        if (读.说话角色.empty()) continue;
        bool 已过内容 = false, 有效模式 = true;
        std::vector<基础联合节点快照> 角色保护;
        for (const auto& 项 : 模式.定义.组成项组) {
            if (项.种类 == W::模式槽位) {
                if (已过内容 || 项.槽位字母 != 映射->槽位字母) {
                    有效模式 = false;
                    break;
                }
                已过内容 = true;
                continue;
            }
            auto i=说话者读据.find(项.词面);
            if (i==说话者读据.end()) {
                auto 名称=读入站名称(d,语言,项.词面);
                if (名称.候选组.size()!=1) continue;
                const auto* 指代=std::get_if<指代名称关系信息>(&名称.候选组.front());
                if (!指代 || 指代->概念.定义.规则!=指代声明规则::作用域说话者) continue;
                if (名称.完整保护.empty()) 漂移();
                i=说话者读据.emplace(项.词面,std::move(名称.完整保护)).first;
            }
            if (!角色保护.empty()) { 有效模式=false; break; }
            角色保护=i->second;
        }
        if (!有效模式 || !已过内容 || 角色保护.empty()) continue;
        const auto 引文槽 = std::ranges::find(模式.定义.槽位表, 读.原文槽, &新语言表达模式槽位::字母);
        if (引文槽 == 模式.定义.槽位表.end() || !引文槽->配对边界) continue;
        const auto 读取结构 = 全局基础数据集.查询节点组完整结构({模式.节点, 模式.结构概念节点});
        if (读取结构.状态 == 基础结构操作状态::资源失败) 资源();
        if (读取结构.状态 != 基础结构操作状态::已完成 || 读取结构.节点组.size() != 2) 漂移();
        for (const auto& 项 : 读取结构.节点组) {
            if (!项.快照) 漂移();
            角色保护.push_back(*项.快照);
        }
        const auto 模式复读 = d.语言.获取表达模式(模式.节点, d.词);
        核知识(模式复读.状态);
        if (!模式复读.信息 || 模式复读.信息->定义 != 模式.定义
            || 模式复读.信息->结构概念节点 != 模式.结构概念节点
            || 模式复读.信息->可执行语法 != 模式.可执行语法) 漂移();
        const auto 结构复读 = d.语言.获取结构概念(模式.结构概念节点);
        核知识(结构复读.状态);
        if (!结构复读.信息 || 结构复读.信息->定义 != 定义) 漂移();
        并保护(角色保护, 结构.完整保护);
        并保护(角色保护, 结构复读.完整保护);
        并保护(角色保护, 模式复读.完整保护);
        读.保护 = std::move(角色保护);
        读.角色声明 = 定义.含义角色组;
        结果.push_back(std::move(读));
    }
    return 结果;
}

struct 原文槽匹配 final {
    const 已读含义网模式* 定义;
    std::string_view 引文;
    std::vector<表达槽出现> 出现组;
};

std::vector<原文槽匹配> 匹配原文槽模式(
    std::string_view 正文, const std::vector<已读含义网模式>& 模式组,
    std::stop_token 停止,来话未命中见证* 收集=nullptr) {
    std::vector<原文槽匹配> 成果;
    for (const auto& 模式 : 模式组) {
        const auto 匹配 = 匹配正式表达模式(正文, 模式.文面, false, 停止);
        using S = 表达模式匹配状态;
        if (匹配.状态 == S::停止) 检查认知停止(停止);
        if (匹配.状态 == S::额度不足) 资源();
        if (匹配.状态==S::语法未支持)
            throw 推进中断{阶段::语言解释待完善,"命中模式的正式语法尚无执行合同"};
        if(收集&&!匹配.候选组.empty())收集->可用=false;
        for (const auto& 候选 : 匹配.候选组) {
            const auto 角色材料 = 绑定正式模式局部角色(模式.文面.定义, 候选.材料);
            if (!角色材料) continue;
            const auto 材料 = 角色材料->find(模式.原文角色);
            if (材料 == 角色材料->end() || 材料->second.empty()) continue;
            std::vector<表达槽出现> 原文出现;
            for (const auto& 出现 : 候选.出现组)
                if (模式.文面.定义.组成项组.at(出现.模式项).槽位字母 == 模式.原文槽)
                    原文出现.push_back(出现);
            if (!原文出现.empty()) 成果.push_back({&模式,材料->second,std::move(原文出现)});
        }
    }
    return 成果;
}

正式含义文本解释结果 独立回读认知正文(认知依赖& d, 稳定编码 语言, const 新接收认知来源键& 来源,
    稳定编码 场景, const std::optional<新原始语言材料引用>& 分界范围,
    const std::vector<正式含义模式视图>& 模式组,const std::vector<基础联合节点快照>& 保护,
    std::string_view 正文, std::stop_token 停止,const 新当次认知依据* 所引=nullptr) {
    using M = 表达模式匹配状态;
    using S = 新语言分界工程状态;
    using R = 新接收指代调用状态;
    using A = 基础节点组追加状态;
    // 这是合法共同语境的正式读口。只使用原消息与范围证据；未取得正式范围时不能绑定引文。
    const auto 角色 = d.语言.读取正式消息角色(来源.接收消息节点,新外设消息方向::接收);
    if (角色.状态 == R::资源失败) return {M::额度不足};
    if (角色.状态 == R::前提已变化 || 角色.状态 == R::引用失效) return {M::前提变化};
    if (角色.状态 == R::结构不一致) throw std::logic_error("round-trip message role evidence invalid");
    if (角色.状态 != R::已完成 || !角色.信息 || !角色.信息->事实 || !角色.信息->受话者
        || !角色.信息->说话者 || !分界范围) return {M::含义未支持};
    const auto 引文读回 = d.语言.读取认知原始语言材料(*分界范围,场景,d.语言世界,d.外设,d.特征值);
    if (引文读回.状态 == S::资源失败) return {M::额度不足};
    if (引文读回.状态 == S::前提已变化) return {M::前提变化};
    if (引文读回.状态 != S::已完成 || !引文读回.信息) return {M::含义未支持};
    const auto& 定位 = 引文读回.信息->范围.定位;
    const auto 原文 = d.语言.读取前置来源(来源,d.外设);
    if (原文.状态 == S::资源失败) return {M::额度不足};
    if (原文.状态 == S::前提已变化) return {M::前提变化};
    if (原文.状态 != S::已完成 || !原文.信息 || 定位.前置来源节点 != 原文.信息->节点
        || 定位.语言节点 != 语言
        || 定位.起始标量 != (所引 ? 所引->起始 : 来源.原文起点)
        || 定位.结束标量 != (所引 ? 所引->结束 : 来源.原文终点)
        || 定位.起始标量<来源.原文起点 || 定位.结束标量>来源.原文终点
        || (!所引 && 引文读回.信息->范围UTF8原文 != 原文.信息->固定UTF8原文)
        || 角色.信息->消息.正文材料节点 != 原文.信息->固定文本材料) return {M::含义未支持};

    // 只借用同一轮正式模式；实际正文、引文边界和收发角色由本次读取重新绑定。
    治理分段计时::记(L"认知独读来源");
    const auto 读取 = [&](const 新语言结构含义角色& 声明, std::optional<std::string_view> 字面,
        std::span<const 新含义原文范围> 出现) -> std::optional<正式强类型角色取材> {
        using C = 新语言知识角色类别;
        using K = 新语言知识角色种类;
        using P = 新语言知识参数角色;
        if (!字面 && 声明.参数角色 == P::主体 && 声明.种类 == K::领域对象引用)
            return 正式强类型角色取材{C::存在,新绑定指称{新指称类别::存在,*角色.信息->受话者}};
        if (声明.种类 == K::子含义引用 && 出现.size() == 1 && 字面 == 引文读回.信息->范围UTF8原文)
            return 正式强类型角色取材{C::子含义,*分界范围};
        return {};
    };
    auto 结果 = 解释正式关系实例树文本(正文,模式组,读取,场景,nullptr,停止);
    治理分段计时::记(L"认知正文解释");
    if (结果.状态 != M::已完成 || 结果.候选组.size() != 1) return 结果;
    const auto 核知识 = 全局基础数据集.核验联合节点预期(保护);
    const auto 核角色 = 全局基础数据集.核验只读预期(角色.信息->证据预期);
    if (核知识 == A::资源失败 || 核角色 == A::资源失败) return {M::额度不足};
    if (核知识 == A::预期不符 || 核知识 == A::节点不存在
        || 核角色 == A::预期不符 || 核角色 == A::节点不存在) return {M::前提变化};
    if (核知识 != A::已完成 || 核角色 != A::已完成) throw std::logic_error("round-trip evidence invalid");
    return 结果;
}

std::optional<新接收统一含义结果> 采用接收认知表述(
    认知依赖& d, const 接收需求认知会话语境& 会话, const 新语言前置来源信息& 来源,
    std::stop_token 停止) {
    using S = 新语言分界工程状态;
    using U = 新语言含义采用状态;
    using R = 新接收指代调用状态;
    // 原文槽还依赖本次名称候选，须按次读取。
    const auto 模式组 = 读取原文槽模式(d, 会话.语言, 停止);
    const auto 候选组 = 匹配原文槽模式(来源.固定UTF8原文, 模式组, 停止,d.收集);
    if (候选组.empty()) {if(d.收集)d.收集->原文槽=true;return {};}
    const auto& 原根 = 来源.来源;
    const auto 角色 = d.语言.读取正式消息角色(原根.接收消息节点, 新外设消息方向::接收);
    if (角色.状态 == R::资源失败) 资源();
    if (角色.状态 == R::前提已变化) 漂移();
    if (角色.状态 == R::结构不一致) throw std::logic_error("cognition original message evidence invalid");
    if (角色.状态 != R::已完成 || !角色.信息 || !角色.信息->事实
        || !角色.信息->说话者 || 角色.信息->受话者 != 会话.已绑定自我
        || 角色.信息->说话者 == 角色.信息->受话者
        || 角色.信息->消息.来源.公开宿主会话 != 会话.公开宿主会话)
        throw 推进中断{阶段::语言解释待完善,"认知表述等待原消息双方正式角色"};
    const auto 标量数 = [](std::string_view s) {
        return static_cast<std::uint64_t>(std::ranges::count_if(s,
            [](unsigned char b) { return (b & 0xc0u) != 0x80u; }));
    };
    const auto H = *角色.信息->说话者;
    const 正式强类型角色取材 说话者{新语言知识角色类别::存在,新绑定指称{新指称类别::存在,H}};
    const std::string_view 全文 = 来源.固定UTF8原文;
    const 原文槽匹配* 解释 = nullptr;
    auto 引文定位 = 原根;
    for (const auto& 候选 : 候选组) {
        检查认知停止(停止);
        // 正式接收主张当前的原文证据只接受一个范围。多处出现必须保留未决。
        if (候选.出现组.size() != 1) continue;
        const auto& 出现 = 候选.出现组.front();
        if (出现.字节起点 > 全文.size() || 出现.字节长度 > 全文.size() - 出现.字节起点
            || 全文.substr(出现.字节起点, 出现.字节长度) != 候选.引文) continue;
        const auto 主体 = std::ranges::find(候选.定义->角色声明,候选.定义->说话角色,
            &新语言结构含义角色::局部编号);
        if (主体 == 候选.定义->角色声明.end() || !正式模板角色材料符合(*主体,说话者)) continue;
        const auto 偏移 = 标量数(全文.substr(0,出现.字节起点));
        const auto 长度 = 标量数(候选.引文);
        if (原根.原文终点 < 原根.原文起点 || 偏移 > 原根.原文终点 - 原根.原文起点
            || 长度 > 原根.原文终点 - 原根.原文起点 - 偏移) continue;
        if (解释) throw 推进中断{阶段::对象未决,"多条正式原文角色及作用域成立"};
        解释 = &候选;
        引文定位.原文起点 = 原根.原文起点 + 偏移;
        引文定位.原文终点 = 引文定位.原文起点 + 长度;
    }
    if (!解释) throw 推进中断{阶段::语言解释待完善,"正式原文角色、类型或作用域未能闭合"};
    检查认知停止(停止);
    const auto 范围 = d.语言世界.建立或取得接收原文范围(d.语言, 引文定位, 来源.节点, 会话.语言);
    if (范围.状态 == S::资源失败) 资源();
    if (范围.状态 == S::前提已变化) 漂移();
    if (范围.状态 != S::已完成 || !范围.信息)
        throw 推进中断{阶段::语言解释待完善,"认知表述的引文范围尚未取得"};
    const auto 场景 = 范围.信息->定位.所属语言场景;
    const 新原始语言材料引用 引文{范围.信息->节点};
    const auto 原文 = d.语言.读取认知原始语言材料(引文, 场景, d.语言世界, d.外设, d.特征值);
    if (原文.状态 == S::资源失败) 资源();
    if (原文.状态 == S::前提已变化) 漂移();
    if (原文.状态 != S::已完成 || !原文.信息 || 原文.信息->范围UTF8原文 != 解释->引文)
        throw 推进中断{阶段::语言解释待完善,"认知表述的正式引文尚未对齐"};
    if (!std::in_range<std::int64_t>(引文定位.原文终点)) 资源();

    const auto& 模式 = *解释->定义;
    const std::array 正式模式{正式含义模式视图{模式.文面,模式.模板,模式.角色声明}};
    const 新含义原文范围 正式区间{static_cast<std::int64_t>(引文定位.原文起点),
        static_cast<std::int64_t>(引文定位.原文终点 - 引文定位.原文起点)};
    const auto 读取角色 = [&](const 新语言结构含义角色& 声明, std::optional<std::string_view> 字面,
        std::span<const 新含义原文范围> 出现) -> std::optional<正式强类型角色取材> {
        if (声明.局部编号 == 模式.说话角色 && !字面) return 说话者;
        if (声明.局部编号 == 模式.原文角色 && 字面 == 解释->引文
            && 出现.size() == 1 && 出现.front() == 正式区间)
            return 正式强类型角色取材{新语言知识角色类别::子含义,引文};
        return {};
    };
    auto 回读 = 解释正式关系实例树文本(全文,正式模式,读取角色,场景,nullptr,停止,
        static_cast<std::int64_t>(原根.原文起点));
    using M = 表达模式匹配状态;
    if (回读.状态 == M::停止) 检查认知停止(停止);
    if (回读.状态 == M::额度不足) 资源();
    if (回读.状态 == M::前提变化) 漂移();
    if (回读.状态 != M::已完成 || 回读.候选组.size() != 1)
        throw 推进中断{阶段::语言解释待完善,"正式文本模板未能唯一闭合"};
    auto 网 = std::make_optional(std::move(回读.候选组.front().关系实例树));
    auto 根项 = std::ranges::find(网->内容项组, 网->根.value().内容引用, &新关系出现::编号);
    根项->所用知识组.push_back(模式.模式);
    核验关系实例树结构(*网);
    检查认知停止(停止);
    auto 采用 = d.语言.建立或取得接收认知主张(
        {{},会话.语言,来源.固定文本材料,H,*角色.信息->受话者,原根,std::move(*网)},
        解释->定义->保护,d.语言世界);
    if (采用.状态 == U::资源失败) 资源();
    if (采用.状态 == U::前提已变化) 漂移();
    if ((采用.状态 != U::已采用 && 采用.状态 != U::精确重复) || !采用.信息)
        throw 推进中断{阶段::对象未决,"同源认知主张未正式发表"};
    return 采用;
}

struct 接收入站需求 final {
    新接收统一含义 含义;
    std::vector<基础联合节点快照> 保护;
    std::vector<正式句式句型对应项> 句型组合{}; // 选定含义并核对句式后，才执行正式读口。
    std::optional<新接收词序凭据> 词序{};
};

struct 正式陈述模式集 final {
    std::shared_ptr<const 来话枚举结果> 目录;
    std::vector<新语言结构概念结果> 结构组;
    std::vector<正式含义模式视图> 视图;
    std::vector<基础联合节点快照> 完整模式保护;
    std::set<稳定编码> 直接组成模式;
    std::map<const 新语言结构含义角色*,bool> 方向称名槽;
    std::map<稳定编码,正式句式句型对应结果> 正式句型对应;
    std::set<稳定编码> 原文描述模式;
};

// 限定于有源的这一次出现。成文与独立回读均须重取所有者的选择，不能用待核含义给正文定词义。
struct 原词取材 final {
    新语境选择读据 据;
    std::string 名;
    bool 对应(const 正式陈述模式集& 集,const 新语言结构含义角色& 声明) const {
        const auto& p=据.位置;
        if(p.参数!=声明.参数角色 || p.角色编号<0) return false;
        return std::ranges::any_of(集.视图,[&](const auto& v){
            return v.模式.节点==据.模式 && static_cast<size_t>(p.角色编号)<v.角色组.size()
                && &v.角色组[p.角色编号]==&声明;
        });
    }
    std::optional<正式强类型角色取材> 解读(const 正式陈述模式集& 集,const 新语言结构含义角色& 声明,
        std::optional<std::string_view> 字面,std::span<const 新含义原文范围> 范围) const {
        if (!字面 || *字面!=名 || 范围.size()!=1 || !对应(集,声明)) return {};
        const auto& p=据.位置;
        if (范围.front().起始<0 || 范围.front().长度<=0
            || static_cast<std::uint64_t>(范围.front().起始)!=p.起始标量
            || static_cast<std::uint64_t>(范围.front().长度)!=p.结束标量-p.起始标量) return {};
        return 正式强类型角色取材{新语言知识角色类别::存在概念,新绑定指称{新指称类别::概念,据.概念}};
    }
};

std::optional<原词取材> 核取原词选择(认知依赖& d,const 新语言前置来源信息& 来源,稳定编码 语言,
    std::vector<基础联合节点快照>& 保护) {
    auto sel=d.语言.读取单次词义(来源.来源.接收消息节点,来源.固定文本材料);
    using B=新语言分界工程状态;
    if (sel.状态==B::资源失败) 资源();
    if (sel.状态==B::前提已变化) 漂移();
    if (!sel.信息) return {};
    const auto& s=*sel.信息;
    const auto opts=d.语言.读取单次词义候选(来源.节点,s.词序,d.词,d.名称,d.存在概念);
    if (opts.状态==B::资源失败) 资源();
    if (opts.状态==B::前提已变化) 漂移();
    if (!opts.信息 || opts.信息->位置!=s.位置 || opts.信息->词条!=s.词条
        || std::ranges::find(opts.信息->候选,s.概念,&新语境义项::概念)==opts.信息->候选.end())
        throw 推进中断{阶段::语言解释待完善,"单次词义已不属于本次候选，保留原消息"};
    并保护(保护,s.保护);
    并保护(保护,opts.信息->保护);
    const auto w=d.词.读取词条保护(s.词条);
    using T=新词条保护状态;
    if (w.状态==T::资源失败) 资源();
    if (w.状态==T::前提已变化 || w.状态==T::未找到) 漂移();
    if (w.状态!=T::已读取 || !w.信息 || w.信息->语言节点!=语言
        || w.信息->规范化合同节点!=严格UTF8字节精确规范化合同节点 || w.信息->节点!=s.词条)
        throw std::logic_error("occurrence word identity mismatch");
    并保护(保护,w.完整保护);
    return 原词取材{std::move(*sel.信息),w.信息->规范化词面};
}

enum class 陈述模板用途 {
    正常陈述, 理解成文, 单选答复, 类属真值问, 类属单选问, 类属主体填项, 事实取值填项, 事实准确值陈述, 认知内嵌类属,
    有界句组理解成文, 认知引文理解成文, 认知内嵌取值, 适用对象取值
};
constexpr std::array 普通陈述解释用途组{
    陈述模板用途::正常陈述,陈述模板用途::事实准确值陈述,陈述模板用途::认知内嵌类属,陈述模板用途::认知内嵌取值
};

const 新关系出现* 读取类属主体填项内容(const 新关系出现* 根,const 新关系实例树& 网) {
    const auto* 问 = 读取认知一元算子(根);
    if (!问 || 问->种类 != 新内容算子种类::态度 || 问->态度种类 != 新态度种类::询问
        || 问->确认范围 != 新确认范围::填项内容 || 问->角色组.size() != 2) return nullptr;
    const auto* 子项 = 读取认知内容项(网,问->内容引用组.front());
    const auto* 静态 = 子项 ? std::get_if<新静态含义单元>(&子项->内容) : nullptr;
    return 静态 && !静态->时间 && !静态->范围 && std::holds_alternative<新概念归属谓项>(静态->谓项)
        ? 子项 : nullptr;
}

bool 是类属主体填项模板(const 新关系出现* 根,const 新关系实例树& 网,
    std::span<const 新语言结构含义角色> 角色组) {
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    using R = 新语言知识参数角色;
    if (网.根.value().表达用途 != 新表达用途::疑问 || 网.内容项组.size() != 2
        || 角色组.size() != 4) return false;
    const auto* 子项 = 读取类属主体填项内容(根,网);
    if (!子项) return false;
    const auto& 静态 = std::get<新静态含义单元>(子项->内容);
    const auto 角色符合 = [&](const 新表达指称& 指称,R 参数,K 种类,C 类别) {
        const auto* 局部 = std::get_if<新模板局部指称>(&指称);
        if (!局部) return false;
        const auto 声明 = std::ranges::find(角色组,局部->局部角色,&新语言结构含义角色::局部编号);
        return 声明 != 角色组.end() && !声明->可选 && 声明->参数角色 == 参数
            && 声明->种类 == 种类 && 声明->允许类别组 == std::vector{类别};
    };
    return 角色符合(静态.主体,R::主体,K::查询变量,C::查询存在)
        && 角色符合(std::get<新概念归属谓项>(静态.谓项).概念,R::归类概念,K::概念引用,C::存在概念);
}

bool 是正式事实取值填项(const 新语言结构概念定义& 定义,const 新语言表达模式定义& 模式,
    稳定编码 取值关系,bool 内嵌取值) {
    const auto& 网 = *定义.句型展开;
    const auto 只读祈使=!内嵌取值 ? 读取直接只读祈使取值形状(网,true) : std::nullopt;
    const 新关系出现* 子项{};
    if (只读祈使) {
        if (定义.种类!=新语言结构信息种类::特征值 || 定义.细目!=新语言结构目的细目::指令)
            return false;
        子项=只读祈使->取值;
    } else if (内嵌取值) {
        if (定义.种类 != 新语言结构信息种类::认知态度 || 定义.细目 != 新语言结构目的细目::陈述) return false;
        const auto 认知 = 读取认知内嵌关系(网);
        if (!认知) return false;
        子项 = 认知->内容项;
    } else {
        if (定义.种类 != 新语言结构信息种类::特征值 || 定义.细目 != 新语言结构目的细目::填项问
            || 网.根.value().表达用途 != 新表达用途::疑问 || 网.内容项组.size() != 2) return false;
        const auto* 根 = 读取认知内容项(网,网.根.value().内容引用);
        const auto* 问 = 读取认知一元算子(根);
        if (!问 || 问->种类 != 新内容算子种类::态度 || 问->态度种类 != 新态度种类::询问
            || 问->确认范围 != 新确认范围::填项内容) return false;
        子项 = 读取认知内容项(网,问->内容引用组.front());
    }
    const auto* 关系 = 子项 ? std::get_if<新定义关系实例>(&子项->内容) : nullptr;
    if (!关系 || 关系->定义 != 取值关系 || 关系->参数组.size() != 3
        || 关系->参数组[0].逻辑位置 != 0 || 关系->参数组[1].逻辑位置 != 1 || 关系->参数组[2].逻辑位置 != 2)
        return false;
    const auto* V = std::get_if<新模板局部指称>(&关系->参数组[2].取值);
    if (!V) return false;
    const auto 映射 = std::ranges::find(模式.映射组,V->局部角色,&新语言槽位含义映射::含义角色局部编号);
    if (映射 == 模式.映射组.end()) return false;
    return std::ranges::count_if(模式.组成项组,[&](const auto& 项) {
        return 项.种类 == 新语言表达组成种类::词条约束槽位 && 项.槽位字母 == 映射->槽位字母;
    }) == 1;
}

void 核陈述知识(新语言知识状态 状态) {
    using K = 新语言知识状态;
    if (状态 == K::工程未完成 || 状态 == K::额度不足) 资源();
    if (状态 == K::读取漂移) 漂移();
    if (状态 != K::已完成) throw std::logic_error("formal statement knowledge read incomplete");
}

std::optional<std::array<const 新语言结构含义角色*,3>> 读取事实准确值角色(
    const 新关系实例树& 网,std::span<const 新语言结构含义角色> 角色组,稳定编码 取值关系,bool 有序对象=false) {
    using R = 新语言知识参数角色;
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    if (网.根.has_value()==false || 网.根.value().表达用途 != 新表达用途::陈述
        || 网.内容项组.size() != 1 || 角色组.size() != 3) return {};
    const auto* 关系 = std::get_if<新定义关系实例>(&网.内容项组.front().内容);
    if (!关系 || 关系->定义 != 取值关系 || 关系->参数组.size() != 3) return {};
    const std::array 参数角色{有序对象 ? R::目标存在 : R::主体,R::特征类型,R::特征值};
    const std::array 种类{K::领域对象引用,K::特征类型引用,K::准确值};
    const std::array 类别{C::存在,C::I64标量特征类型,C::I64标量};
    std::array<const 新语言结构含义角色*,3> 结果{};
    for (std::size_t i = 0; i < 结果.size(); ++i) {
        const auto& 参数 = 关系->参数组[i];
        const auto* 局部 = std::get_if<新模板局部指称>(&参数.取值);
        if (!局部 || 参数.逻辑位置 != static_cast<std::int64_t>(i) || 有效(参数.待求单位)) return {};
        const auto 声明 = std::ranges::find(角色组,局部->局部角色,&新语言结构含义角色::局部编号);
        if (声明 == 角色组.end() || 声明->可选 || 声明->参数角色 != 参数角色[i] || 声明->种类 != 种类[i]
            || std::ranges::find(声明->允许类别组,类别[i]) == 声明->允许类别组.end()) return {};
        结果[i] = &*声明;
    }
    return 结果;
}

std::optional<稳定编码> 读取事实取值关系() {
    const auto 正式 = 关系概念类{}.读取首批特征取值身份();
    using R = 统一关系状态;
    if (正式.状态 == R::资源失败) 资源();
    if (正式.状态 == R::前提已变化) 漂移();
    if (正式.状态 == R::定义未登记) return {};
    if (正式.状态 != R::已读取 || !正式.身份) throw std::logic_error("formal fact question relation unavailable");
    return 正式.身份;
}



const 新关系出现* 找认知内容项(const 新关系实例树& 网,std::int64_t 编号) {
    const auto 项 = std::ranges::find(网.内容项组,编号,&新关系出现::编号);
    return 项 == 网.内容项组.end() ? nullptr : &*项;
}

const 新内容算子* 取单内容认知态度(const 新关系出现* 项,新态度种类 种类) {
    const auto* 算子 = 项 ? std::get_if<新内容算子>(&项->内容) : nullptr;
    if (!算子 || 算子->种类 != 新内容算子种类::态度 || 算子->态度种类 != 种类
        || 算子->内容引用组.size() != 1 || 算子->角色组.size() != 1
        || 算子->角色组.front().名称 != "持有者") return nullptr;
    return 算子;
}

const 新内容算子* 取引文知态(const 新关系实例树& 网,const 新关系出现* 根) {
    const auto* 算子 = 根 ? std::get_if<新内容算子>(&根->内容) : nullptr;
    if (算子 && 算子->种类 == 新内容算子种类::否定 && 算子->内容引用组.size() == 1)
        根 = 找认知内容项(网,算子->内容引用组.front());
    return 取单内容认知态度(根,新态度种类::知道);
}

const 新关系出现* 取知态原文项(const 新关系实例树& 网,const 新关系出现* 根,稳定编码 持有者) {
    const auto* 知道 = 取引文知态(网,根);
    if (!知道 || 知道->角色组.front().指称 != 新表达指称{新绑定指称{新指称类别::存在,持有者}})
        return nullptr;
    const auto* 项 = 找认知内容项(网,知道->内容引用组.front());
    return 项 && std::holds_alternative<新原始语言材料引用>(项->内容) ? 项 : nullptr;
}

enum class 认知引文模式作用域 { 无, 全文, 子句, 有界句组 };

认知引文模式作用域 识别认知引文预览模式(
    const 新语言表达模式定义& 模式,const 新语言结构概念定义& 结构) {
    using T = 认知引文模式作用域;
    using W = 新语言表达组成种类;
    using A = 新态度种类;
    if (模式.实现知识节点 || !模式.修饰槽标识组.empty()) return T::无;
    const auto* 理解=读取单内容态度持有者(结构,A::理解,false);
    const auto* 主=理解 ? 理解 : 读取单内容态度持有者(结构,A::知道,false);
    if (!主) 主=读取单内容态度持有者(结构,A::知道,true);
    if (!主) return T::无;
    const auto 取槽 = [&](std::string_view 角色) -> const 新语言表达模式槽位* {
        const auto 映射 = std::ranges::find(模式.映射组,角色,&新语言槽位含义映射::含义角色局部编号);
        if (映射 == 模式.映射组.end()) return nullptr;
        const auto 槽 = std::ranges::find(模式.槽位表,映射->槽位字母,&新语言表达模式槽位::字母);
        if (槽 == 模式.槽位表.end() || 槽->可选) return nullptr;
        return std::ranges::count_if(模式.组成项组,[&](const auto& 项) {
            return 项.种类 == W::模式槽位 && 项.槽位字母 == 槽->字母;
        }) == 1 ? &*槽 : nullptr;
    };
    const auto& 叶=结构.子项组.front();
    const auto* 主槽=取槽(主->局部角色);
    const auto* 槽=取槽(叶.局部组.front());
    if (!主槽 || 主槽->配对边界 || !槽) return T::无;
    if (理解 && 叶.基元=="子句") return 槽->配对边界 ? T::有界句组 : T::全文;
    if (理解 || 叶.基元!="原文") return T::无;
    return 槽 && 槽->配对边界 && 模式.组成项组.back().种类 == W::固定词面
        && 模式.组成项组.back().词面 == 槽->配对边界->右 ? T::子句 : T::无;
}

std::optional<bool> 读取直接组成陈述文面(const 新语言结构概念定义& 定义,
    const 新关系出现& 根, const 新语言表达模式信息& 模式,
    std::vector<基础联合节点快照>& 保护) {
    if (定义.种类 != 新语言结构信息种类::特征值 || !定义.句型展开
        || 定义.含义角色组.size() != 2) return {};
    const auto& 网 = *定义.句型展开;
    const auto* 叶 = 读取单叶关系陈述(网,根);
    if (!叶 || 网.内容项组.size() != (叶 == &根 ? 1u : 2u) || !叶->角色映射.empty()) return {};
    const auto* 关系 = std::get_if<新定义关系实例>(&叶->内容);
    if (!关系 || 关系->参数组.size() != 2) return {};
    using W = 新语言表达组成种类;
    const auto& 组成 = 模式.定义.组成项组;
    const auto 仅子句 = 读取双槽陈述是否嵌入(模式.定义);
    if (!仅子句 || 模式.定义.映射组.size() != 2) return {};
    using R = 新语言知识参数角色;
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    const std::array 参数角色{R::整体,R::部分};
    for (std::size_t i = 0; i < 参数角色.size(); ++i) {
        const auto& 参数 = 关系->参数组[i];
        const auto* 局部 = std::get_if<新模板局部指称>(&参数.取值);
        if (!局部 || 参数.逻辑位置 != static_cast<std::int64_t>(i) || 有效(参数.待求单位)) return {};
        const auto 声明 = std::ranges::find(定义.含义角色组,局部->局部角色,&新语言结构含义角色::局部编号);
        const auto 映射 = std::ranges::find(模式.定义.映射组,局部->局部角色,&新语言槽位含义映射::含义角色局部编号);
        if (声明 == 定义.含义角色组.end() || 声明->可选 || 声明->种类 != K::领域对象引用
            || 声明->参数角色 != 参数角色[i] || 声明->允许类别组 != std::vector{C::存在}
            || 映射 == 模式.定义.映射组.end()
            || std::ranges::count(模式.定义.映射组,映射->槽位字母,&新语言槽位含义映射::槽位字母) != 1
            || std::ranges::count_if(组成,[&](const auto& 项) {
                return 项.种类 == W::模式槽位 && 项.槽位字母 == 映射->槽位字母;
            }) != 1) return {};
    }
    using S = 统一关系状态;
    using T = 统一关系信息类型;
    using V = 统一关系可见性;
    const auto 正式 = 关系概念类{}.读取关系定义(关系->定义);
    if (正式.状态 == S::资源失败) 资源();
    if (正式.状态 == S::前提已变化 || 正式.状态 == S::定义未登记) 漂移();
    if (正式.状态 != S::已读取 || 正式.读据.empty())
        throw std::logic_error("formal composition mode relation evidence unavailable");
    if (正式.闭包.size() != 1) return {};
    const auto& 项 = 正式.闭包.front();
    const auto* 基础 = std::get_if<统一关系基础体>(&项.定义.体);
    if (项.身份 != 关系->定义 || 项.输入位 != 0 || 项.输出位 != 1 || !基础
        || *基础 != 统一关系基础体{统一关系选择器::存在直接组成,0,1}
        || 项.定义.角色 != std::vector<统一关系角色规格>{{0,T::存在,V::对外,1,1},{1,T::存在,V::对外,0,-1}}) return {};
    并保护(保护,正式.读据);
    return 仅子句;
}

// 限制域由含义结构指向子问，不能拿待求类型当作限定范围。
const 新模板子含义槽* 读取投影槽(const 新关系实例树& 网) {
    if (网.根.has_value()==false || 网.根.value().表达用途!=新表达用途::陈述) return nullptr;
    const auto 算子=[&](std::int64_t id) {
        const auto* c=读取认知内容项(网,id);
        return c ? std::get_if<新内容算子>(&c->内容) : nullptr;
    };
    const auto* n=算子(网.根.value().内容引用);
    if (!n || n->种类!=新内容算子种类::否定 || n->内容引用组.size()!=1) return nullptr;
    const auto* q=算子(n->内容引用组.front());
    if (!q || q->种类!=新内容算子种类::量化 || q->量化方式!=新量化方式::存在
        || q->数量值域 || q->内容引用组.size()!=1) return nullptr;
    const auto* c=读取认知内容项(网,q->内容引用组.front());
    const auto* p=c ? std::get_if<新模板子含义槽>(&c->内容) : nullptr;
    for (const auto& r:q->角色组) if (r.名称=="限制域") {
        const auto* x=std::get_if<新模板局部指称>(&r.指称);
        if (p && x && p->局部角色==x->局部角色) return p;
    }
    return nullptr;
}

正式陈述模式集 读取正式陈述模式(认知依赖& d,稳定编码 语言,std::stop_token 停止,
    陈述模板用途 用途 = 陈述模板用途::正常陈述,bool 取查询投影=false) {
    const bool 有界理解 = 用途 == 陈述模板用途::有界句组理解成文;
    const bool 认知引文 = 用途 == 陈述模板用途::认知引文理解成文;
    const bool 内嵌取值 = 用途 == 陈述模板用途::认知内嵌取值;
    const bool 含理解 = 用途 == 陈述模板用途::理解成文 || 有界理解;
    const bool 有序对象 = 用途 == 陈述模板用途::适用对象取值;
    const bool 事实陈述 = 有序对象 || 用途 == 陈述模板用途::事实准确值陈述;
    const bool 含因果准确值 = 用途 == 陈述模板用途::正常陈述 || 用途 == 陈述模板用途::理解成文;
    const auto 准确值关系 = 事实陈述 ? 读取事实取值关系() : std::nullopt;
    std::optional<稳定编码> 取值关系;
    if (用途 == 陈述模板用途::事实取值填项 || 内嵌取值) {
        取值关系 = 读取事实取值关系();
        if (!取值关系) return {};
    }
    if (事实陈述 && !准确值关系) return {};
    正式陈述模式集 集;
    const auto 挂接类型 = 用途 == 陈述模板用途::正常陈述 ? d.词.读取已装配名称挂接类型() : std::nullopt;
    const bool 允许中性句组 = 用途 == 陈述模板用途::正常陈述 || 有界理解;
    const bool 允许否定陈述 = 用途 == 陈述模板用途::正常陈述 || 含理解;
    const bool 人项填问 = 用途 == 陈述模板用途::类属主体填项;
    const bool 类属单选 = 用途 == 陈述模板用途::类属单选问;
    // 同次目录保活文面引用。每种用途独立筛选，入选结构保留独立角色地址和对应读据。
    const auto* 库=取查询投影 ? nullptr : 同次知识(d,语言);
    集.目录=库 ? 库->模板 : 枚举本次模式(d,语言,true);
    const auto& 列表=集.目录->列表;
    if (列表.状态 == 新语言知识状态::未找到) return {};
    核陈述知识(列表.状态);
    集.完整模式保护=集.目录->保护;
    集.结构组.reserve(列表.信息组.size());
    for (const auto& 模式 : 列表.信息组) {
        检查认知停止(停止);
        const 新语言结构概念结果* 缓存=nullptr;
        if (库) {
            const auto it=库->结构.find(模式.结构概念节点);
            if (it!=库->结构.end()) 缓存=it->second.get();
        }
        新语言结构概念结果 当次;
        if (!缓存) 当次=d.语言.获取结构概念(模式.结构概念节点);
        const auto& 结构=缓存 ? *缓存 : 当次;
        const auto 保留结构=[&]() -> const 新语言结构概念定义& {
            if (有效(结构.信息->基础句型) || std::ranges::any_of(结构.信息->子句型组,[](auto id){return 有效(id);})) {
                auto 对应=读取组合句型对应(模式,结构);
                if (对应.状态!=统一关系状态::已读取
                    || !集.正式句型对应.emplace(模式.节点,std::move(对应)).second)
                    throw std::logic_error("invalid relation pattern binding");
            }
            auto& 已选=缓存 ? 集.结构组.emplace_back(*缓存) : 集.结构组.emplace_back(std::move(当次));
            return 已选.信息->定义;
        };
        核陈述知识(结构.状态);
        if (!结构.信息) throw std::logic_error("formal statement structure missing");
        const auto& 定义 = 结构.信息->定义;
        if (定义.句型展开 && 读取投影槽(*定义.句型展开)) {
            if (取查询投影) {
                const auto& 已读=保留结构();
                集.视图.push_back({模式,*已读.句型展开,已读.含义角色组,false,true});
            }
            continue;
        }
        if (取查询投影) continue;
        if (认知引文) {
            using T = 认知引文模式作用域;
            const auto 范围 = 识别认知引文预览模式(模式.定义,定义);
            if (范围 == T::全文 || 范围 == T::子句) {
                const auto& 已读 = 保留结构();
                集.视图.push_back({模式,*已读.句型展开,已读.含义角色组,范围 == T::子句,范围 == T::全文});
            }
            continue;
        }
        if (识别认知引文预览模式(模式.定义,定义)==认知引文模式作用域::有界句组) {
            if (有界理解) {
                const auto& 已读 = 保留结构();
                集.视图.push_back({模式,*已读.句型展开,已读.含义角色组,false,true,新句号闭合句组文面::非本类,true});
            }
            continue;
        }
        using W = 新句号闭合句组文面;
        const auto 句组文面 = 允许中性句组 ? 识别正式句号闭合句组(模式,定义) : W::非本类;
        if (句组文面 != W::非本类) {
            const auto& 已读 = 保留结构();
            集.视图.push_back({模式,*已读.句型展开,已读.含义角色组,
                句组文面 == W::子项,句组文面 == W::全文,句组文面});
            continue;
        }
        if (!定义.句型展开) {
            if (有效(结构.信息->基础句型)) throw std::logic_error("missing relation pattern projection");
            continue;
        }
        const auto& 网 = *定义.句型展开;
        if (挂接类型) {
            if (const auto 槽 = 取方向称名模板角色(定义,*挂接类型)) {
                const auto& 已读 = 保留结构();
                集.视图.push_back({模式,*已读.句型展开,已读.含义角色组,false,true});
                集.视图.back().有序比较例证 = 已读.篇章==新篇章组合种类::说明;
                for (const auto& 声明 : 已读.含义角色组)
                    if (声明.局部编号==槽->front() || 声明.局部编号==槽->back())
                        集.方向称名槽.emplace(&声明,声明.局部编号 == 槽->front());
                continue;
            }
        }
        if ((事实陈述 || 含因果准确值) && 定义.种类 == 新语言结构信息种类::特征值
            && 定义.细目 == 新语言结构目的细目::陈述 && 网.内容项组.size() == 1) {
            const auto* 关系 = std::get_if<新定义关系实例>(&网.内容项组.front().内容);
            const auto 角色 = 关系 && (!准确值关系 || 关系->定义 == *准确值关系)
                ? 读取事实准确值角色(网,定义.含义角色组,关系->定义,有序对象) : std::nullopt;
            if (角色 && !模式.定义.组成项组.empty()) {
                const auto& 末项 = 模式.定义.组成项组.back();
                const bool 是全文 = 末项.种类 == 新语言表达组成种类::固定词面 && 末项.词面 == "。";
                const bool 是子句 = 末项.种类 == 新语言表达组成种类::模式槽位
                    && std::ranges::any_of(模式.定义.映射组,[&](const auto& 映射) {
                        return 映射.槽位字母 == 末项.槽位字母 && 映射.含义角色局部编号 == (*角色)[2]->局部编号;
                    });
                if ((事实陈述 && (有序对象 ? 是子句 : 是全文)) || (含因果准确值 && 是子句)) {
                    const auto& 已读 = 保留结构();
                    集.视图.push_back({模式,*已读.句型展开,已读.含义角色组,是子句,是全文,W::非本类,false,是子句});
                }
                continue;
            }
        }
        if (事实陈述) continue;
        if (取值关系) {
            const bool 启用 = 是正式事实取值填项(定义,模式.定义,*取值关系,内嵌取值);
            if (启用) {
                const auto& 已读 = 保留结构();
                集.视图.push_back({模式,*已读.句型展开,已读.含义角色组,false,true});
            }
            continue;
        }
        if (类属单选) {
            if (定义.种类 != 新语言结构信息种类::归类 || 定义.细目 != 新语言结构目的细目::选择问
                || 网.根.has_value()==false || 网.根.value().表达用途 != 新表达用途::疑问
                || 网.内容项组.size() != 3) continue;
            const auto* 根 = 读取认知内容项(网,网.根.value().内容引用);
            if (!根 || !读取内联类属单选(网,*根)) continue;
            const auto& 已读 = 保留结构();
            集.视图.push_back({模式,*已读.句型展开,已读.含义角色组,false,true});
            continue;
        }
        if (人项填问) {
            const auto* 根 = 读取认知内容项(网,网.根.value().内容引用);
            if (定义.种类 != 新语言结构信息种类::归类 || 定义.细目 != 新语言结构目的细目::填项问
                || !是类属主体填项模板(根,网,定义.含义角色组)) continue;
            const auto& 已读 = 保留结构();
            集.视图.push_back({模式,*已读.句型展开,已读.含义角色组,false,true});
            continue;
        }
        if (用途 == 陈述模板用途::类属真值问) {
            if (定义.种类==新语言结构信息种类::认知态度 && 定义.细目==新语言结构目的细目::是非问
                && 读取真值问内知态(网)) {
                const auto& 已读=保留结构();
                集.视图.push_back({模式,*已读.句型展开,已读.含义角色组,false,true});
                continue;
            }
            if (定义.种类 != 新语言结构信息种类::归类 || 定义.细目 != 新语言结构目的细目::是非问
                || 网.根.value().表达用途 != 新表达用途::疑问 || 网.内容项组.size() != 2) continue;
            const auto 根 = std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
            const auto* 问 = std::get_if<新内容算子>(&根->内容);
            if (!问 || 问->种类 != 新内容算子种类::态度 || 问->态度种类 != 新态度种类::询问
                || 问->确认范围 != 新确认范围::真值 || 问->内容引用组.size() != 1) continue;
            const auto 子项 = std::ranges::find(网.内容项组,问->内容引用组.front(),&新关系出现::编号);
            const auto* 类属 = std::get_if<新静态含义单元>(&子项->内容);
            if (!类属 || !std::holds_alternative<新概念归属谓项>(类属->谓项)) continue;
            const auto& 已读 = 保留结构();
            集.视图.push_back({模式,*已读.句型展开,已读.含义角色组,false,true});
            continue;
        }
        const bool 请求假设=用途==陈述模板用途::正常陈述 && 定义.细目==新语言结构目的细目::指令
            && 网.根->表达用途==新表达用途::祈使 && 定义.有句型子项() && 定义.量化
            && 定义.作用域.size()==1 && 定义.作用域.front().态度种类==新态度种类::假设;
        if (!请求假设 && (定义.细目!=新语言结构目的细目::陈述 || 网.根->表达用途!=新表达用途::陈述)) continue;
        if (用途 == 陈述模板用途::认知内嵌类属) {
            if (const auto 内容=读取认知内嵌类属(网); 内容 && 定义.种类 ==
                (!内容->态度 ? 新语言结构信息种类::归类 : 内容->态度==新态度种类::期望
                    ? 新语言结构信息种类::需求 : 新语言结构信息种类::认知态度)) {
                const auto& 已读 = 保留结构();
                集.视图.push_back({模式,*已读.句型展开,已读.含义角色组,false,true});
            }
            continue;
        }
        const auto 根 = std::ranges::find(网.内容项组,
            网.根.value().内容引用,&新关系出现::编号);
        if (用途 == 陈述模板用途::正常陈述 || 用途 == 陈述模板用途::理解成文) {
            const auto 嵌入 = 读取直接组成陈述文面(定义,*根,模式,集.完整模式保护);
            if (嵌入) {
                if (*嵌入 && 用途 == 陈述模板用途::正常陈述) continue;
                const auto& 已读 = 保留结构();
                集.视图.push_back({模式,*已读.句型展开,已读.含义角色组,*嵌入,!*嵌入});
                集.直接组成模式.insert(模式.节点);
                continue;
            }
        }
        // 原文给出的名称只占据语言位置。不能拿网内位置或同名对象做领域身份。
        if ((用途==陈述模板用途::正常陈述 || 用途==陈述模板用途::理解成文)
            && 网.内容项组.size()==1 && !定义.含义角色组.empty()
            && std::holds_alternative<新定义关系实例>(根->内容)
            && std::ranges::all_of(定义.含义角色组,[](const auto& r){
                return r.种类==新语言知识角色种类::领域对象引用
                    && r.允许类别组==std::vector{新语言知识角色类别::正式信息节点};
            })) {
            if (!有效(结构.信息->基础句型)) throw std::logic_error("formal relation description lacks a unique schema");
            // 只允许带句界的陈述作根，理解预览的内容槽由外层提供句界。
            const auto& 组成 = 模式.定义.组成项组;
            if (组成.empty()) continue;
            const bool 全文 = 组成.back().种类 == 新语言表达组成种类::固定词面
                && 组成.back().词面.ends_with("。");
            if (全文 != (用途 == 陈述模板用途::正常陈述)) continue;
            集.原文描述模式.insert(模式.节点);
            const auto& 已读=保留结构();
            集.视图.push_back({模式,*已读.句型展开,已读.含义角色组,!全文,全文});
            continue;
        }
        if (用途 == 陈述模板用途::正常陈述 && 定义.种类 == 新语言结构信息种类::归类
            && 网.根.has_value() && 网.内容项组.size()==1 && 定义.含义角色组.size()==2
            && 模式.定义.映射组.size()==2 && !模式.定义.组成项组.empty()) {
            const auto* 关系叶=std::get_if<新定义关系实例>(&根->内容);
            const auto& 末=模式.定义.组成项组.back();
            if (关系叶 && 末.种类==新语言表达组成种类::固定词面 && 末.词面=="。") {
                const 关系概念类 登记;
                using RS=统一关系状态;
                const auto R=登记.读取关系定义(关系叶->定义);
                if (R.状态==RS::资源失败) 资源();
                if (R.状态==RS::前提已变化) 漂移();
                if (R.状态!=RS::已读取 || R.读据.empty())
                    throw std::logic_error("formal classified relation evidence unavailable");
                if (R.闭包.size()!=1 || R.闭包.front().身份!=关系叶->定义
                    || !关系处理服务::是存在实例归类定义(R.闭包.front())) continue;
                if (关系叶->参数组.size()!=2 || !根->角色映射.empty()) continue;
                using K=新语言知识角色种类; using C=新语言知识角色类别; using P=新语言知识参数角色;
                const auto 角色有效=[&](std::size_t i,K 类,C 允许,P 角色) {
                    const auto& 位=关系叶->参数组[i];
                    const auto* 局部=std::get_if<新模板局部指称>(&位.取值);
                    if (!局部 || 位.逻辑位置!=static_cast<std::int64_t>(i) || 有效(位.待求单位)) return false;
                    const auto 声明=std::ranges::find(定义.含义角色组,局部->局部角色,&新语言结构含义角色::局部编号);
                    return 声明!=定义.含义角色组.end() && !声明->可选 && 声明->种类==类
                        && 声明->参数角色==角色 && 声明->允许类别组==std::vector{允许};
                };
                if (!角色有效(0,K::领域对象引用,C::存在,P::主体)
                    || !角色有效(1,K::概念引用,C::存在概念,P::归类概念)) continue;
                const auto& 已读=保留结构();
                auto& 对应=集.正式句型对应.at(模式.节点);
                if (对应.项组.front().关系!=关系叶->定义 || 对应.项组.front().内容编号!=根->编号
                    || 对应.项组.front().局部槽位.size()!=2)
                    throw std::logic_error("formal class claim has no unique registered pattern");
                并保护(对应.句型读据,R.读据);
                集.视图.push_back({模式,*已读.句型展开,已读.含义角色组,false,true});
                continue;
            }
        }
        const auto* 静态 = std::get_if<新静态含义单元>(&根->内容);
        const bool 类属 = 定义.种类 == 新语言结构信息种类::归类 && 静态
            && std::holds_alternative<新概念归属谓项>(静态->谓项);
        const auto* 篇章内容 = std::get_if<新篇章组合>(&根->内容);
        const bool 篇章 = 篇章内容 && (定义.种类 == 新语言结构信息种类::复合含义
            || (定义.种类 == 新语言结构信息种类::方法 && 篇章内容->种类 == 新篇章组合种类::目的));
        const bool 内联转折 = 篇章 && 读取内联转折否定归类(网,*根).has_value();
        if (内联转折 && !允许否定陈述) continue;
        const bool 共享动作 = 篇章 && 读取内联共享主体动作(网,*根).has_value();
        if (共享动作 && 用途 != 陈述模板用途::正常陈述 && 用途 != 陈述模板用途::理解成文) continue;
        const auto* 态度 = std::get_if<新内容算子>(&根->内容);
        if (!允许否定陈述 && 定义.种类 == 新语言结构信息种类::动作陈述
            && 态度 && 态度->种类 == 新内容算子种类::否定) continue;
        if (篇章 && 篇章内容->种类 == 新篇章组合种类::文本顺序) {
            if (用途 != 陈述模板用途::正常陈述 && 用途 != 陈述模板用途::理解成文) continue;
            const auto 嵌入 = 读取受约束文本顺序是否嵌入(模式,定义);
            if (!嵌入) continue;
            const auto& 已读 = 保留结构();
            集.视图.push_back({模式,*已读.句型展开,已读.含义角色组,*嵌入,!*嵌入});
            continue;
        }
        if (定义.种类 == 新语言结构信息种类::特征值 && 态度
            && 态度->种类 == 新内容算子种类::态度 && 态度->态度种类 == 新态度种类::需要) continue;
        const bool 量化 = 态度 && 定义.有句型子项() && 定义.量化 &&
            (态度->种类==新内容算子种类::量化 || 态度->态度种类==新态度种类::假设);
        const bool 条件 = 态度 && 态度->种类 == 新内容算子种类::条件;
        const 新关系出现* 被否定项 = nullptr;
        if (允许否定陈述 && 网.内容项组.size() == 2
            && 态度 && 态度->种类 == 新内容算子种类::否定 && 态度->内容引用组.size() == 1) {
            const auto 子项 = std::ranges::find(网.内容项组,态度->内容引用组.front(),&新关系出现::编号);
            if (子项 != 网.内容项组.end()) 被否定项 = &*子项;
        }
        const auto* 否定内归类 = 被否定项 ? std::get_if<新静态含义单元>(&被否定项->内容) : nullptr;
        const bool 否定归类 = 定义.种类 == 新语言结构信息种类::否定归类 && 否定内归类
            && std::holds_alternative<新概念归属谓项>(否定内归类->谓项);
        const auto* 事件 = std::get_if<新事件含义单元>(&(被否定项 ? 被否定项->内容 : 根->内容));
        const bool 动作 = 定义.种类 == 新语言结构信息种类::动作陈述
            && 事件 && 事件->动作发生 && !事件->状态变化 && !事件->关联主张
            && (!被否定项 || 事件->动作发生->方式 == 新动作表达方式::完成);
        if (模式.定义.组成项组.empty()) throw std::logic_error("formal statement mode has no components");
        const auto& 末项 = 模式.定义.组成项组.back();
        const bool 变化 = (用途 == 陈述模板用途::正常陈述 || 含理解)
            && 定义.种类 == 新语言结构信息种类::特征方向
            && 网.内容项组.size() == 1 && 读取未限定状态变化(*根)
            && 末项.种类 == 新语言表达组成种类::固定词面
            && (末项.词面 == "。" || 末项.词面 == "发生变化");
        const bool 含子含义槽 = std::ranges::any_of(网.内容项组,[](const auto& 项){
            return std::holds_alternative<新模板子含义槽>(项.内容);
        });
        const bool 理解 = 含理解 && 定义.种类 == 新语言结构信息种类::认知态度 && 态度
            && 态度->种类 == 新内容算子种类::态度 && 态度->态度种类 == 新态度种类::理解
            && 含子含义槽;
        if (用途 != 陈述模板用途::单选答复 && !类属 && !动作 && !变化 && !篇章 && !条件 && !量化 && !理解 && !否定归类) continue;
        const bool 仅子句 = (量化 && 读取双槽陈述是否嵌入(模式.定义).value_or(false))
            || (变化 && 末项.词面 != "。") || ((类属 || 动作 || 篇章 || 条件 || 否定归类)
            && 末项.种类 == 新语言表达组成种类::模式槽位);
        const bool 有子句模式约束 = std::ranges::any_of(模式.可执行语法,[](const auto& 规则) {
            return std::holds_alternative<新语法子项模式约束>(规则);
        });
        const auto& 已读 = 保留结构();
        集.视图.push_back({模式,*已读.句型展开,已读.含义角色组,
            仅子句,(含理解 || 条件 || 量化 || 动作 || 变化 || 否定归类 || 内联转折 || 共享动作 || 有子句模式约束) && !仅子句});
    }
    return 集;
}

void 保护正式陈述模式(认知依赖& d,const 正式陈述模式集& 集,
    const std::set<稳定编码>& 所用模式,std::vector<基础联合节点快照>& 保护,std::stop_token 停止,
    bool 保护普通组合陈述 = false) {
    // 全集可能含多次重复的定义及词条，按节点定位，碰到重复仍逐份核同快照。
    std::map<稳定编码,std::size_t> ix;
    for(std::size_t i=0;i<保护.size();++i) ix.emplace(保护[i].结构.节点.编码,i);
    const auto 合并=[&](const std::vector<基础联合节点快照>& items) {
        按节点并保护(保护,ix,items,停止);
    };
    bool 需要全集保护 = false;
    for (std::size_t i=0;i<集.视图.size();++i) {
        const auto& 视图 = 集.视图[i];
        const auto& 模式 = 视图.模式;
        if (!所用模式.contains(模式.节点)) continue;
        const auto 种类 = 集.结构组[i].信息->定义.种类;
        const auto 根 = std::ranges::find(视图.模板.内容项组,视图.模板.根.value().内容引用,&新关系出现::编号);
        const auto* 算子 = 根 == 视图.模板.内容项组.end() ? nullptr : std::get_if<新内容算子>(&根->内容);
        const bool 否定陈述 = (视图.仅全文 || 视图.仅子句)
            && (种类 == 新语言结构信息种类::否定归类 || 种类 == 新语言结构信息种类::动作陈述)
            && 算子 && 算子->种类 == 新内容算子种类::否定;
        const bool 条件陈述 = 根 != 视图.模板.内容项组.end()
            && (种类 == 新语言结构信息种类::需求 || 种类 == 新语言结构信息种类::复合含义)
            && 是双分支条件算子(*根);
        需要全集保护 = 需要全集保护 || 视图.句组文面 != 新句号闭合句组文面::非本类
            || 视图.有界句组理解 || 视图.仅因果父槽 || 否定陈述 || 集.直接组成模式.contains(模式.节点)
            || 集.正式句型对应.contains(模式.节点) || 集.原文描述模式.contains(模式.节点)
            || (!视图.角色组.empty() && 集.方向称名槽.contains(&视图.角色组.front()))
            || 读取受约束文本顺序是否嵌入(模式,集.结构组[i].信息->定义).has_value()
            || (根 != 视图.模板.内容项组.end() && (读取内联转折否定归类(视图.模板,*根).has_value()
                || 读取内联共享主体动作(视图.模板,*根).has_value()
                || 是类属主体填项模板(&*根,视图.模板,视图.角色组)
                || 读取内联类属单选(视图.模板,*根).has_value()
                || (保护普通组合陈述 && (std::holds_alternative<新篇章组合>(根->内容)
                    || 条件陈述 || (算子 && (算子->态度种类==新态度种类::假设 || 算子->种类==新内容算子种类::量化))
                    || 读取未限定状态变化(*根)))));
        检查认知停止(停止);
        const auto 已读模式 = d.语言.获取表达模式(模式.节点,d.词);
        核陈述知识(已读模式.状态);
        if (!已读模式.信息 || 已读模式.完整保护.empty() || 集.结构组[i].完整保护.empty())
            throw std::logic_error("formal statement mode protection unavailable");
        const auto& 实际 = *已读模式.信息;
        if (实际.语言节点 != 模式.语言节点 || 实际.结构概念节点 != 模式.结构概念节点
            || 实际.定义 != 模式.定义 || 实际.可执行语法 != 模式.可执行语法
            || 实际.固定词条节点组 != 模式.固定词条节点组) 漂移();
        合并(已读模式.完整保护);
        合并(集.结构组[i].完整保护);
        const auto 归类=集.正式句型对应.find(模式.节点);
        if (归类!=集.正式句型对应.end()) 合并(归类->second.句型读据);
    }
    if (需要全集保护) {
        if (集.完整模式保护.empty()) throw std::logic_error("formal statement mode catalog evidence unavailable");
        合并(集.完整模式保护);
    }
}

bool 是内联转折主体(const 正式陈述模式集& 集,const 新语言结构含义角色& 声明) {
    if (声明.参数角色 != 新语言知识参数角色::主体) return false;
    return std::ranges::any_of(集.视图,[&](const auto& 视图) {
        if (!std::ranges::any_of(视图.角色组,[&](const auto& 角色) { return &角色 == &声明; })) return false;
        const auto& 网 = 视图.模板;
        const auto 根 = std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
        return 根 != 网.内容项组.end() && 读取内联转折否定归类(网,*根).has_value();
    });
}

bool 是条件内联归类主体(const 正式陈述模式集& 集,const 新语言结构含义角色& 声明) {
    if (声明.参数角色 != 新语言知识参数角色::主体) return false;
    return std::ranges::any_of(集.视图,[&](const auto& 视图) {
        if (!std::ranges::any_of(视图.角色组,[&](const auto& 角色) { return &角色 == &声明; })) return false;
        const auto& 网 = 视图.模板;
        const auto* 根 = 读取认知内容项(网,网.根.value().内容引用);
        const auto 形状 = 根 ? 读取条件内联归类(网,*根) : std::nullopt;
        if (!形状) return false;
        const auto& 归类 = std::get<新静态含义单元>(形状->类属->内容);
        const auto* 主体 = std::get_if<新模板局部指称>(&归类.主体);
        return 主体 && 主体->局部角色 == 声明.局部编号;
    });
}

bool 是状态变化主体(const 正式陈述模式集& 集,const 新语言结构含义角色& 声明) {
    if (声明.参数角色 != 新语言知识参数角色::主体) return false;
    return std::ranges::any_of(集.结构组,[&](const auto& 结构) {
        const auto& 定义 = 结构.信息->定义;
        const auto& 模板 = 定义.句型展开;
        return 定义.种类 == 新语言结构信息种类::特征方向
            && 定义.细目 == 新语言结构目的细目::陈述
            && 模板 && 模板->内容项组.size() == 1 && 读取未限定状态变化(模板->内容项组.front())
            && std::ranges::any_of(定义.含义角色组,[&](const auto& 角色) { return &角色 == &声明; });
    });
}

bool 是因果准确值角色(const 正式陈述模式集& 集,const 新语言结构含义角色& 声明) {
    return std::ranges::any_of(集.视图,[&](const auto& 视图) {
        return 视图.仅因果父槽
            && std::ranges::any_of(视图.角色组,[&](const auto& 角色) { return &角色 == &声明; });
    });
}

bool 是共享主体动作角色(const 正式陈述模式集& 集,const 新语言结构含义角色& 声明) {
    if (声明.参数角色 != 入站角色::主体 && 声明.参数角色 != 入站角色::目标存在) return false;
    return std::ranges::any_of(集.视图,[&](const auto& 视图) {
        if (!std::ranges::any_of(视图.角色组,[&](const auto& 角色) { return &角色 == &声明; })) return false;
        const auto& 网 = 视图.模板;
        const auto* 根 = 读取认知内容项(网,网.根.value().内容引用);
        return 根 && 读取内联共享主体动作(网,*根).has_value();
    });
}

bool 是条件内联动作角色(const 正式陈述模式集& 集,const 新语言结构含义角色& 声明) {
    if (声明.参数角色 != 入站角色::主体 && 声明.参数角色 != 入站角色::目标存在) return false;
    return std::ranges::any_of(集.视图,[&](const auto& 视图) {
        if (!std::ranges::any_of(视图.角色组,[&](const auto& 角色) { return &角色 == &声明; })) return false;
        const auto& 网 = 视图.模板;
        const auto* 根 = 读取认知内容项(网,网.根.value().内容引用);
        const auto 条件 = 根 ? 读取条件内联动作(网,*根) : std::nullopt;
        if (!条件) return false;
        const auto& 动作 = *std::get<新事件含义单元>(条件->内联->内容).动作发生;
        const auto& 指称 = 声明.参数角色 == 入站角色::主体 ? *动作.主体 : 动作.对象角色组.front().指称;
        const auto* 局部 = std::get_if<新模板局部指称>(&指称);
        return 局部 && 局部->局部角色 == 声明.局部编号;
    });
}

bool 是正式动作陈述的角色(const 正式陈述模式集& 集,const 新语言结构含义角色& 声明) {
    return std::ranges::any_of(集.结构组,[&](const auto& 结构) {
        const auto& 定义 = 结构.信息->定义;
        return 定义.种类 == 新语言结构信息种类::动作陈述
            && std::ranges::any_of(定义.含义角色组,[&](const auto& 角色) { return &角色 == &声明; });
    });
}

bool 是直接组成角色(const 正式陈述模式集& 集,const 新语言结构含义角色& 声明) {
    using R = 新语言知识参数角色;
    if (声明.参数角色 != R::整体 && 声明.参数角色 != R::部分) return false;
    return std::ranges::any_of(集.视图,[&](const auto& 视图) {
        return 集.直接组成模式.contains(视图.模式.节点)
            && std::ranges::any_of(视图.角色组,[&](const auto& 角色) { return &角色 == &声明; });
    });
}

void 并入身份节点保护(std::vector<基础联合节点快照>& 保护, std::vector<稳定编码> 节点组);

新外设消息信息 完整读取文件段(const 认知依赖& d,稳定编码 M,稳定编码 来源人,稳定编码 读者,
    std::vector<基础联合节点快照>& 保护,std::stop_token stop) {
    检查认知停止(stop);
    using S=新接收指代调用状态;
    auto r=d.语言.读取正式消息角色(M,新外设消息方向::文件读取);
    if (r.状态==S::资源失败) 资源();
    if (r.状态==S::前提已变化 || r.状态==S::未找到) 漂移();
    if (r.状态!=S::已完成 || !r.信息) throw std::logic_error("file description roles unavailable");
    const auto& x=*r.信息;
    const auto& m=x.消息;
    if (x.事实!=m.读取动作 || x.说话者!=来源人 || x.受话者!=读者
        || m.文件交互者!=来源人 || m.读取主体!=读者 || m.回应消息节点
        || !有效(m.文件全文消息) || m.文件起字节>=m.文件止字节)
        throw std::logic_error("inconsistent file description source");
    const auto& 证=x.证据预期;
    if (证.节点组.empty() || 证.字段集合组.size()!=证.节点组.size() || !证.外部关系集合组.empty())
        throw std::logic_error("incomplete file description protection");
    std::vector<稳定编码> ids;
    for (const auto& n:证.节点组) ids.push_back(n.编码);
    并入身份节点保护(保护,std::move(ids));
    for (const auto& n:证.节点组) {
        const auto p=std::ranges::find_if(保护,[&](const auto& s){return s.结构.节点.编码==n.编码;});
        const auto f=std::ranges::find(证.字段集合组,n.编码,&基础只读字段集合预期::节点);
        if (f==证.字段集合组.end() || f->字段节点 || !f->排除字段键组.empty())
            throw std::logic_error("partial file description evidence");
        if (p==保护.end() || p->结构.节点!=n || p->结构.字段组!=f->字段组) 漂移();
    }
    return std::move(r.信息->消息);
}

// 文件各段共享一次读取的来源序号，取材截止于本段。先核原文及角色，再把原读据纳入方法发表保护。
std::vector<新外设消息信息> 读取文件描述前缀(认知依赖& d,const 新接收统一含义& 当前,
    std::vector<基础联合节点快照>& 保护,std::stop_token stop) {
    const auto 读段=[&](稳定编码 M) {
        return 完整读取文件段(d,M,当前.说话者,当前.受话者,保护,stop);
    };
    auto 锚=读段(当前.来源.接收消息节点);
    std::vector<新外设消息信息> 记录;
    for (const auto id:d.外设.文件段序(锚.文件全文消息)) {
        const bool 到达=id==锚.消息节点;
        auto m=到达 ? 锚 : 读段(id);
        if (m.文件全文消息!=锚.文件全文消息 || m.读取动作!=锚.读取动作 || m.文件定位材料!=锚.文件定位材料
            || m.来源!=锚.来源 || m.窗口节点!=锚.窗口节点 || m.场景节点!=锚.场景节点
            || (!记录.empty() && 记录.back().文件止字节>m.文件起字节)
            || (!到达 && m.文件止字节>锚.文件起字节)) 漂移();
        记录.push_back(std::move(m));
        if (到达) return 记录;
    }
    漂移();
}

// 7250 §3.2.2：按正式声明对齐已有描述的出现。结果只提示可能的共指，
// 不产生指代实例、关系事实或方法身份。未在本窗取得的材料不参与推断。
std::vector<接收描述对齐候选> 读取同窗描述候选(认知依赖& d,
    const 新接收统一含义& 当前,std::stop_token stop,方法说明材料* 材料=nullptr) {
    using F = 新外设事实状态;
    using U = 新语言含义采用状态;
    using R = 统一关系状态;
    const auto 是描述 = [](const 新接收统一含义& u) {
        const auto& 网 = u.网;
        return 网.根 && 网.根->表达用途 == 新表达用途::陈述 && 网.所属语言场景
            && 网.内容项组.size()==1 && 网.根->内容引用==网.内容项组.front().编号
            && 是纯名称关系陈述(网.内容项组.front());
    };
    if (!是描述(当前)) return {};
    std::vector<基础联合节点快照> 保护;
    std::vector<新外设消息信息> 记录;
    const bool 文件=d.外设.属于文件缓冲(当前.来源.接收消息节点);
    新外设消息信息 锚;
    if (文件) {
        记录=读取文件描述前缀(d,当前,保护,stop);
        锚=记录.back();
    } else {
        auto 源=d.外设.读取消息保护(当前.来源.接收消息节点);
        if (源.状态==F::资源失败) 资源();
        if (源.状态!=F::已完成 || !源.消息 || 源.完整保护.empty()) 漂移();
        锚=std::move(*源.消息);
        if (锚.来源.方向!=新外设消息方向::接收 || 锚.回应消息节点) return {};
        记录=d.外设.读取当前消息(锚.窗口节点,新外设消息方向::接收);
        保护=std::move(源.完整保护);
    }
    if (!材料 && 记录.size()<2) return {};
    if (材料) 材料->范围={当前.受话者,当前.说话者,锚.窗口节点,锚.场景节点,当前.语言};
    using 键=std::pair<std::string,std::string>;
    std::map<键,std::vector<接收描述出现>> 各项;
    std::map<稳定编码,std::vector<键>> 各句;
    for (const auto& m:记录) {
        检查认知停止(stop);
        if ((!文件 && m.消息节点!=锚.消息节点 && m.来源.来源序号>=锚.来源.来源序号)
            || m.回应消息节点 || m.UTF8正文.empty()) continue;
        if (m.窗口节点!=锚.窗口节点 || m.场景节点!=锚.场景节点
            || m.来源.公开宿主会话!=锚.来源.公开宿主会话 || m.来源.对话框标识!=锚.来源.对话框标识
            || m.来源.方向!=锚.来源.方向) throw std::logic_error("description dialogue drift");
        const 新接收认知来源键 k{m.消息节点,0,标量数(m.UTF8正文),{}};
        const auto 读=d.语言.读取正式接收统一含义(k);
        if (读.状态==U::未找到) continue;
        if (读.状态==U::资源失败) 资源();
        if (读.状态==U::前提已变化) 漂移();
        if (读.状态!=U::已采用 || !读.信息 || 读.信息->来源!=k)
            throw std::logic_error("invalid description source");
        const auto& u=*读.信息;
        if (!是描述(u) || u.说话者!=当前.说话者 || u.受话者!=当前.受话者 || u.语言!=当前.语言) continue;
        if (u.原文材料!=m.正文材料节点 || 读.完整保护.empty()) 漂移();
        if (m.消息节点==锚.消息节点 && (u.节点!=当前.节点 || u.网!=当前.网)) 漂移();
        if (!文件) {
            const auto 证=d.外设.读取消息保护(m.消息节点);
            if (证.状态==F::资源失败) 资源();
            if (证.状态!=F::已完成 || !证.消息 || !同消息(*证.消息,m) || 证.完整保护.empty()) 漂移();
            并保护(保护,证.完整保护);
        }
        const auto& 项=u.网.内容项组.front();
        const auto& 实例=std::get<新定义关系实例>(项.内容);
        const auto 定义=关系概念类{}.读取关系定义(实例.定义);
        if (定义.状态==R::资源失败) 资源();
        if (定义.状态==R::前提已变化 || 定义.状态==R::定义未登记) 漂移();
        if (定义.状态!=R::已读取 || 定义.读据.empty()) throw std::logic_error("description schema unavailable");
        const auto 根=std::ranges::find(定义.闭包,实例.定义,&统一关系定义项::身份);
        if (根==定义.闭包.end()) throw std::logic_error("description root unavailable");
        if (!std::holds_alternative<统一关系声明体>(根->定义.体)
            || 项.原文范围组.size()!=实例.参数组.size()) continue;
        并保护(保护,读.完整保护);
        并保护(保护,定义.读据);
        方法说明关系 句{m.消息节点,u.节点,实例.定义,std::get<统一关系声明体>(根->定义.体).底册编号,{},{}};
        // 原文范围按逻辑位置排列，语序和参数次序可以不同。
        std::map<std::int64_t,std::string> namesByPosition;
        std::vector<std::size_t> 字节;
        for (std::size_t i=0;i<m.UTF8正文.size();++i)
            if ((static_cast<unsigned char>(m.UTF8正文[i])&0xc0)!=0x80) 字节.push_back(i);
        字节.push_back(m.UTF8正文.size());
        for (std::size_t i=0;i<实例.参数组.size();++i) {
            const auto& p=实例.参数组[i];
            const auto& v=std::get<新名称描述指称>(p.取值);
            const auto r=std::ranges::find(根->定义.角色,p.逻辑位置,&统一关系角色规格::逻辑位置);
            if (r==根->定义.角色.end() || r->声明角色名.empty() || r->声明类型.empty()) continue;
            const auto& a=项.原文范围组[i];
            if (a.起始<0 || a.长度<=0 || a.起始>static_cast<std::int64_t>(k.原文终点)-a.长度)
                throw std::logic_error("description span outside message");
            const auto first=字节.at(static_cast<std::size_t>(a.起始));
            const auto last=字节.at(static_cast<std::size_t>(a.起始+a.长度));
            if (std::string_view(m.UTF8正文).substr(first,last-first)!=v.名称) continue;
            if(材料 && !namesByPosition.emplace(p.逻辑位置,v.名称).second) throw std::logic_error("duplicate description role");
            键 列{r->声明类型,v.名称};
            各项[列].push_back({m.消息节点,u.节点,*u.网.所属语言场景,实例.定义,
                p.逻辑位置,a.起始,a.起始+a.长度,r->声明角色名});
            各句[u.节点].push_back(std::move(列));
        }
        if (材料 && namesByPosition.size()==实例.参数组.size() && 根->定义.角色.size()==实例.参数组.size()) {
            for(std::size_t n=0;n<namesByPosition.size();++n) {
                auto role=namesByPosition.find(static_cast<std::int64_t>(n));
                if(role==namesByPosition.end()) break;
                句.名称.push_back(std::move(role->second));
            }
            if(句.名称.size()==namesByPosition.size()) 材料->各句.push_back(std::move(句));
        }
    }
    if (材料) {
        材料->保护=std::move(保护);
        return {};
    }
    // 仅沿本条出现所在的可比组向前取材。每一个原位置仍独立，多个备选不选首项。
    std::vector<接收描述对齐候选> out;
    std::set<稳定编码> 已见{当前.节点};
    std::vector<稳定编码> 待查{当前.节点};
    while (!待查.empty()) {
        检查认知停止(stop);
        const auto u=待查.back();
        待查.pop_back();
        const auto 句=各句.find(u);
        if (句==各句.end()) continue;
        for (const auto& 列:句->second) {
            auto& 出现=各项.at(列);
            if (出现.empty() || !std::ranges::any_of(出现,[&](const auto& x) {
                return x.消息!=出现.front().消息 && x.关系!=出现.front().关系;
            })) continue;
            for (const auto& x:出现) if (已见.insert(x.含义).second) 待查.push_back(x.含义);
            out.push_back({列.first,列.second,{}});
            out.back().出现组.swap(出现);
        }
    }
    if (!out.empty()) {
        const auto 校验=全局基础数据集.核验联合节点预期(保护);
        if (校验==基础节点组追加状态::资源失败) 资源();
        if (校验==基础节点组追加状态::预期不符 || 校验==基础节点组追加状态::节点不存在) 漂移();
        if (校验!=基础节点组追加状态::已完成) throw std::logic_error("description evidence check failed");
    }
    return out;
}

std::optional<正式强类型角色取材> 读取前提隐含提出者(const 正式陈述模式集& 集,
    const 新语言结构含义角色& 声明,std::optional<稳定编码> 说话者) {
    if (!声明.可选 || !说话者 || 声明.参数角色!=入站角色::主体
        || 声明.允许类别组!=std::vector{新语言知识角色类别::存在}) return {};
    for (const auto& 视图:集.视图) {
        if (!std::ranges::any_of(视图.角色组,[&](const auto& r){return &r==&声明;})) continue;
        const auto* root=读取认知内容项(视图.模板,视图.模板.根.value().内容引用);
        const auto* a=root?std::get_if<新内容算子>(&root->内容):nullptr;
        if (!a || a->态度种类!=新态度种类::假设 || a->角色组.size()!=1) return {};
        const auto* r=std::get_if<新模板局部指称>(&a->角色组.front().指称);
        if (r && r->局部角色==声明.局部编号 && a->角色组.front().名称=="提出者")
            return 正式强类型角色取材{新语言知识角色类别::存在,新绑定指称{新指称类别::存在,*说话者}};
    }
    return {};
}

bool 是同窗取材的陈述角色(const 正式陈述模式集& 集,const 新语言结构含义角色& 声明) {
    // 独立陈述与递归叶的主体沿用同一话轮。否定不切换人称，不能穿过引述或态度去猜内层主体。
    // 此处只开放指代取材，实际指称仍须由名称所有者给出唯一、受保护的指代规则。
    if (声明.种类 == 新语言知识角色种类::领域对象引用 && 声明.参数角色 == 入站角色::主体
        && 声明.允许类别组.size() == 1 && 声明.允许类别组.front() == 新语言知识角色类别::存在) {
        for (const auto& 视图 : 集.视图) {
            if (!std::ranges::any_of(视图.角色组,[&](const auto& r) { return &r == &声明; })) continue;
            const auto& 网 = 视图.模板;
            const auto* 项 = 读取认知内容项(网,网.根.value().内容引用);
            if (!项) continue;
            if (const auto* 算子 = std::get_if<新内容算子>(&项->内容)) {
                if (算子->种类 != 新内容算子种类::否定 || 算子->内容引用组.size() != 1) continue;
                项 = 读取认知内容项(网,算子->内容引用组.front());
                if (!项) continue;
            }
            const auto* 静态 = std::get_if<新静态含义单元>(&项->内容);
            if (!视图.仅子句 && (!静态 || 静态->时间 || 静态->范围
                || !std::holds_alternative<新概念归属谓项>(静态->谓项))) continue;
            const auto* 局部 = 静态 ? std::get_if<新模板局部指称>(&静态->主体) : nullptr;
            if (局部 && 局部->局部角色 == 声明.局部编号) return true;
        }
    }
    return 是内联转折主体(集,声明) || 是条件内联归类主体(集,声明) || 是状态变化主体(集,声明)
        || 是共享主体动作角色(集,声明) || 是条件内联动作角色(集,声明) || 是正式动作陈述的角色(集,声明)
        || (声明.参数角色 == 入站角色::主体 && 是因果准确值角色(集,声明));
}

bool 是有界理解主体(const 正式陈述模式集& 集,const 新语言结构含义角色& 声明) {
    if (声明.参数角色 != 新语言知识参数角色::主体) return false;
    return std::ranges::any_of(集.视图,[&](const auto& 视图) {
        return 视图.有界句组理解 && std::ranges::any_of(视图.角色组,[&](const auto& 角色) { return &角色 == &声明; });
    });
}

bool 读取陈述动作概念(认知依赖& d,稳定编码 C,std::vector<基础联合节点快照>& 保护) {
    if (!d.动作概念.是动作概念节点(C)) return false;
    const auto 动作 = d.动作概念.读取动作概念定义保护(C);
    using S = 动作概念定义保护状态;
    if (动作.状态 == S::前提已变化 || 动作.状态 == S::概念不存在) 漂移();
    if (动作.状态 != S::已读取 || !动作.信息 || 动作.信息->节点 != C
        || !动作.信息->动作定义 || 动作.完整保护组.empty())
        throw std::logic_error("statement action concept protection unavailable");
    并保护(保护,动作.完整保护组);
    const auto& 定义 = *动作.信息->动作定义;
    using K = 动作参数对象类别;
    return 定义.执行主体.对象类别 == K::普通世界 && 定义.作用目标.对象类别 == K::普通世界
        && 定义.执行主体.存在概念节点 && 定义.作用目标.存在概念节点
        && 定义.参数规格组.empty() && !定义.信息关系规格;
}

std::optional<正式强类型角色取材> 读取陈述角色(认知依赖& d,稳定编码 语言,
    接收专名读取器& 专名,std::vector<基础联合节点快照>& 保护,bool& 材料多义,
    const 新语言结构含义角色& 声明,std::optional<std::string_view> 字面,
    std::span<const 新含义原文范围> 范围,std::optional<稳定编码> 说话者 = {},
    std::optional<稳定编码> 受话者 = {},const 概念名称候选保护结果* 预读名称 = nullptr,
    std::string* 正式取材诊断 = nullptr,bool 仅引用类属身份 = false) {
    if (!字面 || 范围.empty()) return {};
    if (声明.种类==新语言知识角色种类::准确值 && 声明.允许类别组==std::vector{新语言知识角色类别::I64标量}) {
        const auto n=读取显式带单位整数(d,语言,*字面);
        if (!n || n->值<0) return {};
        const auto t=d.语言.读取离散数量类型(n->单位);
        if (!t) return {};
        并保护(保护,n->保护);
        return 正式强类型角色取材{新语言知识角色类别::I64标量,新类型化表达值{*t,n->单位,n->值}};
    }
    if (声明.种类==新语言知识角色种类::领域对象引用
        && 声明.允许类别组==std::vector{新语言知识角色类别::正式信息节点}) {
        if (字面->empty() || 范围.size()!=1) return {};
        return 正式强类型角色取材{新语言知识角色类别::正式信息节点,新名称描述指称{std::string(*字面),{}}};
    }
    const auto 名称 = 预读名称 ? *预读名称 : 读入站名称(d,语言,*字面);
    if (正式取材诊断) *正式取材诊断 += ";预读="+std::string(预读名称 ? "1" : "0")
        +";名称状态="+std::to_string(static_cast<unsigned>(名称.状态))+";名称候选="+std::to_string(名称.候选组.size());
    并保护(保护,名称.完整保护);
    using C = 新语言知识角色类别;
    using I = 新指称类别;
    if ((说话者 || 受话者) && 名称.候选组.size() == 1
        && std::ranges::find(声明.允许类别组,C::存在) != 声明.允许类别组.end()) {
        const auto* 指代 = std::get_if<指代名称关系信息>(&名称.候选组.front());
        if (指代 && 说话者 && 指代->概念.定义.规则 == 指代声明规则::作用域说话者)
            return 正式强类型角色取材{C::存在,新绑定指称{I::存在,*说话者}};
        if (指代 && 受话者 && 指代->概念.定义.规则 == 指代声明规则::作用域受话者)
            return 正式强类型角色取材{C::存在,新绑定指称{I::存在,*受话者}};
    }
    std::set<std::pair<C,稳定编码>> 集合;
    std::set<稳定编码> 待完善存在;
    for (const auto& 候选 : 名称.候选组) {
        const auto* 关系 = std::get_if<概念名称关系信息>(&候选);
        if (!关系) continue;
        if (std::ranges::find(声明.允许类别组,C::动作概念) != 声明.允许类别组.end()
            && 读取陈述动作概念(d,关系->概念节点,保护))
            集合.emplace(C::动作概念,关系->概念节点);
        if (std::ranges::find(声明.允许类别组,C::存在) != 声明.允许类别组.end()) {
            const auto& 首 = 范围.front();
            const auto 端 = 专名.读(关系->概念节点,专名标量范围(首.起始,首.起始+首.长度));
            if (正式取材诊断) *正式取材诊断 += ";专名="+std::to_string(static_cast<unsigned>(端.状态));
            if (端.状态 == 语言图专名绑定状态::资源失败) 资源();
            if (端.状态 == 语言图专名绑定状态::前提已变化) 漂移();
            并保护(保护,端.保护);
            if (端.状态 == 语言图专名绑定状态::已绑定 && 端.身份)
                集合.emplace(C::存在,端.身份->存在节点);
        }
        if (std::ranges::find(声明.允许类别组,C::存在概念) != 声明.允许类别组.end()) {
            const auto C读 = d.存在概念.读取普通存在概念定义保护(关系->概念节点);
            if (C读.状态 == 正式概念读取状态::前提已变化) 漂移();
            if (C读.状态 == 正式概念读取状态::依赖未就绪) 资源();
            if (C读.状态 == 正式概念读取状态::非本提供者概念) {
                // 词典名称证明候选身份，不能据此取得实例规格或把并存的完整概念当成唯一义项。
                using P = 待完善存在概念状态;
                const auto p = d.存在概念.读取待完善存在概念(关系->概念节点);
                if (p.状态 == P::前提已变化) 漂移();
                if (p.状态 == P::资源失败 || p.状态 == P::依赖未就绪) 资源();
                if (p.状态 == P::未找到) continue;
                if (p.状态 != P::已读取 || !p.信息 || p.完整保护组.empty())
                    throw std::logic_error("pending concept protection unavailable");
                并保护(保护,p.完整保护组);
                if (p.信息->归属父端 && p.信息->来源.词典依据 && p.信息->来源.词条 == 关系->词条节点
                    && std::ranges::find(p.信息->名称关系,关系->节点) != p.信息->名称关系.end())
                    待完善存在.insert(p.信息->节点);
                continue;
            }
            if (C读.状态 != 正式概念读取状态::已读取 || !C读.信息 || C读.完整保护组.empty())
                throw std::logic_error("statement concept protection unavailable");
            并保护(保护,C读.完整保护组);
            if (C读.信息->种类 == 存在概念种类::抽象) 集合.emplace(C::存在概念,关系->概念节点);
        }
        const bool 可用正式类型 = std::ranges::find(声明.允许类别组,C::正式特征类型) != 声明.允许类别组.end();
        const bool 可用I64类型 = std::ranges::find(声明.允许类别组,C::I64标量特征类型) != 声明.允许类别组.end();
        if (可用正式类型 || 可用I64类型) {
            const auto 类型 = d.特征.读取正式特征类型保护(关系->概念节点);
            if (正式取材诊断) *正式取材诊断 += ";FT="+std::to_string(static_cast<unsigned>(类型.状态));
            if (类型.状态 == 特征概念规则状态::资源失败) 资源();
            if (类型.状态 == 特征概念规则状态::前提已变化) 漂移();
            if (类型.信息 && !类型.保护.empty()) {
                并保护(保护,类型.保护);
                if (可用I64类型 && 类型.信息->完整域.材料类型 == 特征概念材料物理类型::I64标量)
                    集合.emplace(C::I64标量特征类型,关系->概念节点);
                else if (可用正式类型)
                    集合.emplace(C::正式特征类型,关系->概念节点);
            }
        }
    }
    if (集合.size()+待完善存在.size() > 1) 材料多义 = true;
    if (!待完善存在.empty()) {
        if (仅引用类属身份 && 集合.empty() && 待完善存在.size()==1 && 名称.候选组.size()==1)
            return 正式强类型角色取材{C::存在概念,新绑定指称{I::概念,*待完善存在.begin()}};
        if (正式取材诊断) {
            *正式取材诊断 += ";待完善存在候选="+std::to_string(待完善存在.size());
            for (const auto id : 待完善存在) *正式取材诊断 += "/"+std::to_string(id.值);
            *正式取材诊断 += 集合.size()+待完善存在.size()>1 ? ";本次词义待澄清" : ";概念定义待完善";
        }
        return {};
    }
    if (集合.size() != 1) return {};
    const auto [种类,节点] = *集合.begin();
    const auto 指称 = 种类==C::存在 ? I::存在
        : (种类==C::正式特征类型 || 种类==C::I64标量特征类型) ? I::特征类型 : I::概念;
    return 正式强类型角色取材{种类,新绑定指称{指称,节点}};
}

正式选项答语 解释正式单选答语(认知依赖& d,const 接收需求认知会话语境& context,
    const 新语言前置来源信息& 来源,const 新关系实例树& 原问,std::span<const 新正式提问单选项> 选项组,
    稳定编码 说话者,std::stop_token 停止) {
    using M = 表达模式匹配状态;
    using C = 新语言知识角色类别;
    using I = 新指称类别;
    const auto 集 = 读取正式陈述模式(d,context.语言,停止,陈述模板用途::单选答复);
    std::vector<std::int64_t> 选项;
    for (const auto& 项 : 选项组) 选项.push_back(项.绑定.内容编号);
    const auto 共同 = 读取正式选项共同角色(原问,选项,集.视图,停止);
    检查认知停止(停止);

    正式选项答语 结果;
    bool 材料多义 = false;
    接收专名读取器 专名(d,context.现实根,停止);
    const auto 读角色 = [&](const 新语言结构含义角色& 声明,std::optional<std::string_view> 字面,
        std::span<const 新含义原文范围> 位置) -> std::optional<正式强类型角色取材> {
        if (字面) return 读取陈述角色(d,context.语言,专名,结果.保护,材料多义,声明,字面,位置,说话者);
        if (!声明.可选) return {};
        const auto 来源角色 = 共同.find(声明.参数角色);
        if (来源角色 == 共同.end()) return {};
        const auto& 指称 = 来源角色->second;
        for (const auto 类别 : 声明.允许类别组) {
            if ((类别==C::存在 && 指称.类别==I::存在)
                || (类别==C::正式特征类型 && 指称.类别==I::特征类型)
                || (类别==C::存在概念 && 指称.类别==I::概念))
                return 正式强类型角色取材{类别,指称};
        }
        return {};
    };
    const 关系概念类 登记;
    const 关系处理服务 关系(登记,d.存在,d.特征);
    const auto 解释 = 解释正式关系实例树文本(来源.固定UTF8原文,集.视图,读角色,原问.所属语言场景,
        &关系,停止,static_cast<std::int64_t>(来源.来源.原文起点),true);
    if (解释.状态 == M::停止) 检查认知停止(停止);
    if (解释.状态 == M::额度不足) 资源();
    if (解释.状态 == M::前提变化) 漂移();
    if (解释.状态 != M::已完成) return {};
    if (材料多义) return {{},{},{},true};

    const 正式含义文本候选* 首项 = nullptr;
    std::set<稳定编码> 用到的模式;
    for (const auto& 候选 : 解释.候选组) {
        if (首项 && !正式含义语义等价(首项->关系实例树,候选.关系实例树)) return {{},{},{},true};
        if (!首项) 首项 = &候选;
        用到的模式.insert(候选.模式);
        for (const auto& 项 : 候选.关系实例树.内容项组)
            用到的模式.insert(项.所用知识组.begin(),项.所用知识组.end());
        并保护(结果.保护,候选.关系读据);
    }
    if (!首项) return {};
    for (const auto 编号 : 选项) {
        if (!正式选项语义等价(原问,编号,首项->关系实例树)) continue;
        if (结果.选项编号) return {{},{},{},true};
        结果.选项编号 = 编号;
    }
    if (!结果.选项编号) return {};
    结果.所用模式.assign(用到的模式.begin(),用到的模式.end());
    for (const auto& 视图 : 集.视图) 用到的模式.insert(视图.模式.节点);
    保护正式陈述模式(d,集,用到的模式,结果.保护,停止);
    return 结果;
}

std::optional<正式强类型角色取材> 读取疑问隐含角色(const 新语言结构含义角色& 声明,
    std::optional<std::string_view> 字面,std::span<const 新含义原文范围> 范围,
    const 新正式消息角色材料& 角色) {
    if (字面 || !范围.empty()) return {};
    using R = 新语言知识参数角色;
    std::optional<稳定编码> 本方;
    if (声明.参数角色 == R::询求者) 本方 = 角色.说话者;
    if (声明.参数角色 == R::受询者) 本方 = 角色.受话者;
    if (!本方) return {};
    return 正式强类型角色取材{新语言知识角色类别::存在,新绑定指称{新指称类别::存在,*本方}};
}

正式含义文本解释结果 解释类属主体填项候选组(认知依赖& d,std::string_view 正文,
    稳定编码 语言,稳定编码 场景,const 正式陈述模式集& 集,const 新正式消息角色材料& 双方,
    std::stop_token 停止,std::int64_t 原文起点) {
    using M = 表达模式匹配状态;
    using C = 新语言知识角色类别;
    using S = 新接收指代调用状态;
    正式含义文本解释结果 结果;
    for (const auto& 正式 : 集.视图) {
        const auto 问号 = 正式.模板.根.value().内容引用;
        const auto* 子项 = 读取类属主体填项内容(读取认知内容项(正式.模板,问号),正式.模板);
        const auto& 静态 = std::get<新静态含义单元>(子项->内容);
        const auto& X = std::get<新模板局部指称>(静态.主体).局部角色;
        const auto& 限制 = std::get<新模板局部指称>(std::get<新概念归属谓项>(静态.谓项).概念).局部角色;
        const auto 匹配 = 匹配正式含义模式(正文,正式,true,停止);
        if (匹配.状态 != M::已完成) return {匹配.状态};
        for (const auto& 文面 : 匹配.候选组) {
            检查认知停止(停止);
            const auto 字面 = 绑定正式模式局部角色(正式.模式.定义,文面.材料);
            if (!字面 || !字面->contains(X) || !字面->contains(限制)) continue;

            std::map<std::string,新含义原文范围,std::less<>> 出现范围;
            const auto& 定义 = 正式.模式.定义;
            for (const auto& 出现 : 文面.出现组) {
                if (!出现.字节长度) continue;
                const auto& 槽 = 定义.组成项组.at(出现.模式项).槽位字母;
                const auto 映射 = std::ranges::find(定义.映射组,槽,&新语言槽位含义映射::槽位字母);
                if (映射 == 定义.映射组.end()) throw std::logic_error("formal identity question slot mapping missing");
                出现范围.emplace(映射->含义角色局部编号,新含义原文范围{
                    原文起点+(出现.字节起点 ? static_cast<std::int64_t>(标量数(std::string(正文.substr(0,出现.字节起点)))) : 0),
                    static_cast<std::int64_t>(标量数(std::string(正文.substr(出现.字节起点,出现.字节长度))))
                });
            }
            if (文面.出现组.size() != 2 || 出现范围.size() != 2
                || !出现范围.contains(X) || !出现范围.contains(限制)) continue;
            const auto 查询词条 = 读入站词(d,语言,字面->at(X));
            if (!查询词条) continue;
            auto 材料 = d.语言.读取接收人项填问材料(语言,*查询词条,字面->at(限制));
            if (材料.状态 == S::资源失败) return {M::额度不足};
            if (材料.状态 == S::前提已变化) return {M::前提变化};
            if (材料.状态 == S::目标保护未装配)
                throw std::logic_error("formal identity question providers unavailable");
            if (材料.状态 != S::已完成) continue;
            if (!材料.信息 || 材料.信息->完整保护.empty())
                throw std::logic_error("formal identity question evidence missing");

            const auto C节点 = 材料.信息->限制概念;
            正式模板角色取材组 绑定{
                {X,{C::查询存在,新疑问代词实例{0,C节点,问号,{}},{出现范围.at(X)}}},
                {限制,{C::存在概念,新绑定指称{新指称类别::概念,C节点},{出现范围.at(限制)}}}
            };
            for (const auto& 声明 : 正式.角色组) {
                if (auto 本方 = 读取疑问隐含角色(声明,{},{},双方))
                    绑定.emplace(声明.局部编号,std::move(*本方));
            }
            auto 网 = 实例化表达关系实例树(正式.模板,{},{},{正式.角色组,std::move(绑定),场景});
            if (!网) continue;
            const auto 叶 = std::ranges::find(网->内容项组,子项->编号,&新关系出现::编号);
            if (叶 == 网->内容项组.end()) throw std::logic_error("formal identity question leaf missing");
            叶->所用知识组 = {材料.信息->指代定义};
            结果.候选组.push_back({正式.模式.节点,std::move(*网),std::move(材料.信息->完整保护)});
        }
    }
    return 结果;
}

正式含义文本解释结果 解释事实取值填项候选组(认知依赖& d,std::string_view 正文,
    const 正式陈述模式集& 集,const 正式文本角色读取& 读取,稳定编码 场景,
    std::stop_token 停止,std::int64_t 起点,
    const std::map<稳定编码,正式句式句型对应结果>* 句型候选 = nullptr) {
    using M = 表达模式匹配状态;
    const 关系概念类 登记;
    const 关系处理服务 关系(登记,d.存在,d.特征);
    正式含义文本解释结果 结果;
    for (const auto& 正式 : 集.视图) {
        if (句型候选 && !句型候选->contains(正式.模式.节点)) continue;
        auto 本式 = 解释正式特征取值填项(正文,正式,读取,d.特征,关系,场景,停止,起点,true);
        if (本式.状态 != M::已完成) return {本式.状态};
        for (auto& 候选 : 本式.候选组) 结果.候选组.push_back(std::move(候选));
    }
    return 结果;
}

std::optional<std::uint32_t> 读取明示参数位置(std::string_view 文本) {
    const auto n=新_语言类::读取无单位整数答语(文本);
    if(!n||*n<=0||*n>(std::numeric_limits<std::uint32_t>::max)()||std::to_string(*n)!=文本) return {};
    return static_cast<std::uint32_t>(*n);
}

struct 有序对象取值候选 {
    稳定编码 模式,类型;
    std::uint32_t 位置;
    std::int64_t 值;
    std::vector<基础联合节点快照> 保护;
};

正式含义文本解释结果 解释事实准确值陈述候选(认知依赖& d,std::string_view 正文,
    稳定编码 语言,稳定编码 场景,std::span<const 正式含义模式视图> 视图组,const 正式文本角色读取& 读取,
    std::stop_token 停止,std::int64_t 原文起点,std::vector<有序对象取值候选>* 取值组=nullptr) {
    using M = 表达模式匹配状态;
    using C = 新语言知识角色类别;
    using T = 特征概念规则状态;
    const 关系概念类 登记;
    const 关系处理服务 关系(登记,d.存在,d.特征);
    正式含义文本解释结果 结果;
    std::optional<稳定编码> 取值关系;
    for (const auto& 正式 : 视图组) {
        const auto* 模板关系 = std::get_if<新定义关系实例>(&正式.模板.内容项组.front().内容);
        const auto 角色 = 模板关系 ? 读取事实准确值角色(正式.模板,正式.角色组,模板关系->定义,取值组!=nullptr) : std::nullopt;
        if (!角色) throw std::logic_error("formal exact statement roles changed");
        const auto 匹配 = 匹配正式表达模式(正文,正式.模式,true,停止);
        if (匹配.状态 != M::已完成) return {匹配.状态};
        for (const auto& 文面 : 匹配.候选组) {
            检查认知停止(停止);
            const auto 字面 = 绑定正式模式局部角色(正式.模式.定义,文面.材料);
            if (!字面) continue;
            std::array<新含义原文范围,3> 范围{};
            const auto& 定义 = 正式.模式.定义;
            bool 位置完整 = true;
            for (const auto& 出现 : 文面.出现组) {
                const auto& 槽 = 定义.组成项组.at(出现.模式项).槽位字母;
                const auto 映射 = std::ranges::find(定义.映射组,槽,&新语言槽位含义映射::槽位字母);
                if (映射 == 定义.映射组.end()) throw std::logic_error("formal exact statement slot mapping missing");
                const auto 位置 = std::ranges::find_if(*角色,[&](const auto* 项) {
                    return 项->局部编号 == 映射->含义角色局部编号;
                });
                if (位置 == 角色->end()) throw std::logic_error("formal exact statement slot role missing");
                auto& 本段 = 范围[static_cast<std::size_t>(位置-角色->begin())];
                if (本段.长度 || !出现.字节长度) { 位置完整 = false; break; }
                本段 = {
                    原文起点+(出现.字节起点 ? static_cast<std::int64_t>(标量数(std::string(正文.substr(0,出现.字节起点)))) : 0),
                    static_cast<std::int64_t>(标量数(std::string(正文.substr(出现.字节起点,出现.字节长度))))
                };
            }
            if (!位置完整 || std::ranges::any_of(范围,[](const auto& R){return !R.长度;})) continue;
            const auto 字 = [&](std::size_t i) -> std::optional<std::string_view> {
                const auto 项 = 字面->find((*角色)[i]->局部编号);
                return 项 == 字面->end() ? std::nullopt : std::optional{项->second};
            };
            // 槽位不是正式带单位整数时，该候选不是准确值陈述；不先尝试领域对象取材。
            const auto 值词面 = 字(2);
            if (!值词面) continue;
            const auto 值 = 读取显式带单位整数(d,语言,*值词面);
            if (!值) continue;
            auto E = 取值组 ? std::optional<正式强类型角色取材>{} : 读取(*(*角色)[0],字(0),std::span{&范围[0],1});
            auto FT = 读取(*(*角色)[1],字(1),std::span{&范围[1],1});
            if ((!取值组 && !E) || !FT) continue;
            const auto* 类型指称 = std::get_if<新绑定指称>(&FT->材料);
            if (!类型指称 || 类型指称->类别 != 新指称类别::特征类型) continue;
            if (!取值关系) {
                取值关系 = 读取事实取值关系();
                if (!取值关系) {
                    if (正式.仅因果父槽) return 结果;
                    return {M::含义未支持};
                }
            }
            if (模板关系->定义 != *取值关系) continue;
            const auto 类型 = d.特征.读取正式特征类型保护(类型指称->节点);
            if (类型.状态 == T::资源失败) 资源();
            if (类型.状态 == T::前提已变化) 漂移();
            if (类型.状态 == T::规则不支持 || 类型.状态 == T::值不存在
                || 类型.状态 == T::材料类型不相容) continue;
            if (类型.状态 != T::已完成 || !类型.信息 || 类型.保护.empty())
                throw std::logic_error("formal exact statement feature type evidence unavailable");
            const auto& 域 = 类型.信息->完整域;
            if (域.材料类型 != 特征概念材料物理类型::I64标量 || 域.单位 != 值->单位) continue;
            const auto 类型节点 = 类型指称->节点;
            if (取值组) {
                // 主项是形式参数引用，绝不据它查找或改变现实存在。
                const auto n=字(0) ? 读取明示参数位置(*字(0)) : std::nullopt;
                if(!n) continue;
                const auto* intervals=std::get_if<std::vector<特征概念I64闭区间>>(&域.值域);
                if(!std::holds_alternative<特征概念全材料值域>(域.值域) &&
                    (!intervals || !std::ranges::any_of(*intervals,[&](const auto& x) {
                        return x.下界<=值->值 && 值->值<=x.上界;
                    }))) continue;
                auto proof=类型.保护;
                并保护(proof,值->保护);
                取值组->push_back({正式.模式.节点,类型节点,*n,值->值,std::move(proof)});
                continue;
            }
            E->原文出现组 = {范围[0]};
            FT->原文出现组 = {范围[1]};
            正式模板角色取材组 绑定;
            绑定.emplace((*角色)[0]->局部编号,std::move(*E));
            绑定.emplace((*角色)[1]->局部编号,std::move(*FT));
            绑定.emplace((*角色)[2]->局部编号,正式强类型角色取材{C::I64标量,
                新类型化表达值{类型节点,值->单位,值->值},{范围[2]}});
            auto 读据 = 类型.保护;
            并保护(读据,值->保护);
            auto 状态 = 统一关系状态::已读取;
            auto 网 = 实例化表达关系实例树(正式.模板,{},{},
                {正式.角色组,std::move(绑定),场景,&关系,&读据,&状态});
            if (状态 == 统一关系状态::前提已变化) 漂移();
            if (!网) continue;
            结果.候选组.push_back({正式.模式.节点,std::move(*网),std::move(读据)});
        }
    }
    return 结果;
}

正式含义文本解释结果 解释普通陈述候选组(认知依赖& d,std::string_view 正文,
    稳定编码 语言,稳定编码 场景,const 正式陈述模式集& 集,const 正式文本角色读取& 读取,
    std::stop_token 停止,std::int64_t 原文起点) {
    std::vector<正式含义模式视图> 因果叶模式;
    std::ranges::copy_if(集.视图,std::back_inserter(因果叶模式),&正式含义模式视图::仅因果父槽);
    正式嵌入叶候选解释 解释叶;
    if (!因果叶模式.empty()) {
        解释叶 = [&](std::string_view 子段,std::int64_t 起点) {
            return 解释事实准确值陈述候选(d,子段,语言,场景,因果叶模式,读取,停止,起点);
        };
    }
    const 关系概念类 登记;
    const 关系处理服务 关系(登记,d.存在,d.特征);
    return 解释正式关系实例树文本(正文,集.视图,读取,场景,&关系,停止,原文起点,true,解释叶);
}

// 语言知识决定槽位和结构。此入口提供正式消息角色、专名和存在概念材料。
struct 内容词待取 final {
    稳定编码 模式;
    接收语言已解释角色 角色;
    std::string 词面;
    bool 多义{};
    friend bool operator==(const 内容词待取&,const 内容词待取&)=default;
};
// 已有完整文面但无法取齐语义。只允许一个必需内容词缺口，其他明示成分仍按原解释器取材。
// 词头命中不能用于从相互竞争的切分中择一。
void 收集内容词缺口(const 新语言前置来源信息& 原,const 正式陈述模式集& 集,
    const 正式文本角色读取& 取,std::vector<内容词待取>& 结果,std::stop_token stop) {
    if (原.来源.原文起点 || 结果.size()>1) return;
    const auto 文=语言场景转换内部::解码语言场景原文(原.固定UTF8原文);
    if (!文 || 文->标量字节边界.size()!=原.来源.原文终点+1) return;
    const auto 标量=[&](std::size_t b){
        auto i=std::ranges::lower_bound(文->标量字节边界,b);
        if(i==文->标量字节边界.end() || *i!=b) throw std::logic_error("unaligned occurrence");
        return static_cast<std::uint64_t>(i-文->标量字节边界.begin());
    };
    for (const auto& v:集.视图) {
        if (v.仅子句 || v.仅因果父槽) continue;
        const auto 匹配=匹配正式含义模式(原.固定UTF8原文,v,true,stop);
        using M=表达模式匹配状态;
        if(匹配.状态==M::额度不足) 资源();
        if(匹配.状态==M::前提变化) 漂移();
        检查认知停止(stop);
        if(匹配.状态!=M::已完成) continue;
        const auto& 式=v.模式.定义;
        for (const auto& x:匹配.候选组) {
            const auto 字面=绑定正式模式局部角色(式,x.材料);
            if(!字面) continue;
            std::optional<内容词待取> 缺;
            bool 可用=true;
            for (const auto& a:v.角色组) {
                const auto i=字面->find(a.局部编号);
                if (i==字面->end()) {
                    if (!a.可选) {可用=false;break;}
                    continue;
                }
                std::vector<新含义原文范围> 位置;
                for(const auto& y:x.出现组) {
                    const auto& 项=式.组成项组.at(y.模式项);
                    const auto map=std::ranges::find(式.映射组,项.槽位字母,&新语言槽位含义映射::槽位字母);
                    if(map==式.映射组.end() || map->含义角色局部编号!=a.局部编号) continue;
                    const auto begin=标量(y.字节起点);
                    位置.push_back({static_cast<std::int64_t>(begin),
                        static_cast<std::int64_t>(标量(y.字节起点+y.字节长度)-begin)});
                }
                if (位置.empty()) {可用=false;break;}
                if (取(a,i->second,位置)) continue;
                if (缺 || 位置.size()!=1 || a.可选 || a.允许类别组.size()!=1
                    || (a.种类!=新语言知识角色种类::概念引用 && a.种类!=新语言知识角色种类::特征类型引用)
                    || 位置.front().长度<=0) {可用=false;break;}
                const auto& p=位置.front();
                const auto b=static_cast<std::uint64_t>(p.起始),e=static_cast<std::uint64_t>(p.起始+p.长度);
                if (语言场景转换内部::读取语言场景原文范围(*文,{b,e})!=i->second) {可用=false;break;}
                缺=内容词待取{v.模式.节点,{static_cast<std::int64_t>(&a-v.角色组.data()),a.参数角色,b,e,{}},std::string(i->second)};
            }
            if (可用 && 缺 && std::ranges::find(结果,*缺)==结果.end()) 结果.push_back(std::move(*缺));
            if (结果.size()>1) return;
        }
    }
}

std::optional<接收入站需求> 解释正式指称表达(认知依赖& d,const 接收需求认知会话语境& 会话,
    const 新语言前置来源信息& 来源,std::stop_token 停止,陈述模板用途 用途=陈述模板用途::正常陈述,
    std::optional<std::string>* 其它陈述可取材 = nullptr,std::optional<std::string>* 疑问待补 = nullptr,
    std::vector<内容词待取>* 词缺=nullptr) {
    using M = 表达模式匹配状态;
    const bool 事实填项 = 用途 == 陈述模板用途::事实取值填项;
    const bool 内嵌取值 = 用途 == 陈述模板用途::认知内嵌取值;
    const bool 疑问 = 用途 == 陈述模板用途::类属真值问 || 用途 == 陈述模板用途::类属单选问
        || 事实填项 || 用途 == 陈述模板用途::类属主体填项;
    const bool 事实陈述 = 用途 == 陈述模板用途::事实准确值陈述;
    const auto 集 = 读取正式陈述模式(d,会话.语言,停止,用途);
    const auto& 取值候选句型=集.正式句型对应;
    // 关系、句型和词义仍按次读取。只省略同一模板库、同一有序模式范围的纯文面匹配。
    const auto 类别=static_cast<unsigned>(用途);
    std::vector<稳定编码> 范围;
    if(d.收集) {
        for(const auto& v:集.视图)if(!v.仅子句)范围.push_back(v.模式.节点);
        if(d.未命中) {
            const auto i=d.未命中->文面范围.find(类别);
            if(i!=d.未命中->文面范围.end()&&i->second==范围) {
                d.收集->文面范围.emplace(类别,std::move(范围));
                return {};
            }
        }
    }
    bool 有全文文面 = false;
    std::size_t 命中模式数=0,命中文面数=0;
    for (const auto& 正式 : 集.视图) {
        if (正式.仅子句) continue;
        const auto 文面 = 匹配正式含义模式(来源.固定UTF8原文,正式,true,停止);
        if (事实填项 && (文面.状态==M::含义未支持 || !文面.候选组.empty())
            && !取值候选句型.contains(正式.模式.节点))
            throw 推进中断{阶段::语言解释待完善,"正式取值问缺唯一登记句型，保留原文及含义未决"};
        if (文面.状态 == M::停止) 检查认知停止(停止);
        if (文面.状态 == M::额度不足) 资源();
        if (疑问 && 文面.状态==M::前提变化) 漂移();
        if (疑问 && 文面.状态==M::输入不合法)
            throw 推进中断{阶段::语言解释待完善,"疑问文面输入不合法"};
        if(d.收集&&文面.状态!=M::已完成)d.收集->可用=false;
        if (文面.状态 == M::含义未支持) {
            有全文文面 = true;
            if (!事实填项) break;
        }
        if (文面.状态 == M::语法未支持)
            throw 推进中断{阶段::语言解释待完善,"命中表达模式的正式语法尚不支持"};
        if (!文面.候选组.empty()) {
            ++命中模式数;
            命中文面数 += 文面.候选组.size();
            有全文文面 = true;
            if (!事实填项) break;
        }
    }
    if (!有全文文面) {
        if(d.收集)d.收集->文面范围.emplace(类别,std::move(范围));
        return {};
    }
    const auto 角色 = d.语言.读取入站文本角色(来源.来源.接收消息节点);
    using R = 新接收指代调用状态;
    if (角色.状态 == R::资源失败) 资源();
    if (角色.状态 == R::前提已变化) 漂移();
    if (角色.状态 == R::结构不一致) throw std::logic_error("statement message role evidence invalid");
    if (角色.状态 != R::已完成 || !角色.信息 || !角色.信息->事实
        || !角色.信息->说话者 || 角色.信息->说话者 == 角色.信息->受话者
        || 角色.信息->受话者 != 会话.已绑定自我
        || 角色.信息->消息.来源.公开宿主会话 != 会话.公开宿主会话)
        throw 推进中断{阶段::语言解释待完善,"表达缺原消息同窗角色证据"};
    const auto 场景 = d.语言世界.建立或取得接收来源场景(来源.来源.接收消息节点);
    if (场景.状态 == 新来源子场景状态::资源失败) 资源();
    if (场景.状态 == 新来源子场景状态::前提已变化) 漂移();
    if (!场景.信息) throw std::logic_error("statement source scene unavailable");

    std::vector<基础联合节点快照> 保护;
    // 来源场景建立后再预读名称，避免与随后取得的专名身份合并跨时点读据。
    struct 预读词义项 {
        std::int64_t 起始,长度;
        std::string 词面;
        概念名称候选保护结果 名称;
    };
    std::vector<预读词义项> 预读词义;
    if (事实填项) {
        const auto 词条 = d.语言.按已登记词条最长匹配(会话.语言,来源.固定UTF8原文,d.词);
        if (词条.状态==新语言查询状态::资源失败) 资源();
        if (词条.状态==新语言查询状态::结构不一致) throw std::logic_error("query lexical evidence malformed");
        const auto 基点=static_cast<std::int64_t>(来源.来源.原文起点);
        for (const auto& 片:词条.片段组) {
            检查认知停止(停止);
            if (!片.词条节点) continue;
            预读词义.push_back({基点+static_cast<std::int64_t>(片.原文码点起点),
                static_cast<std::int64_t>(片.原文码点数量),片.原文,读入站名称(d,会话.语言,片.原文)});
        }
    }
    接收专名读取器 专名(d,会话.现实根,停止);
    bool 材料多义 = false;
    std::optional<原词取材> 本次选择;
    if (其它陈述可取材 && 用途==陈述模板用途::正常陈述)
        本次选择=核取原词选择(d,来源,会话.语言,保护);
    std::string 取材诊断;
    const auto 读取 = [&](const 新语言结构含义角色& 声明,std::optional<std::string_view> 字面,
        std::span<const 新含义原文范围> 范围) -> std::optional<正式强类型角色取材> {
        if (疑问) {
            if (auto 本方 = 读取疑问隐含角色(声明,字面,范围,*角色.信息)) return 本方;
        }
        if (本次选择) if (auto x=本次选择->解读(集,声明,字面,范围)) return x;
        if (const auto 槽 = 集.方向称名槽.find(&声明); 槽 != 集.方向称名槽.end()) {
            if (!字面 || 字面->empty() || 范围.size() != 1 || 范围.front().长度 <= 0) return {};
            const auto 读 = 读取方向称名指称(槽->second,会话.语言,std::string(*字面),
                d.词,d.存在概念,d.名称,d.特征,d.语言世界);
            using S = 方向称名取材状态;
            if (读.状态 == S::前提变化) 漂移();
            if (读.状态 == S::资源失败) 资源();
            if (读.状态 == S::多义) 材料多义 = true;
            if (读.状态 != S::已读取) return {};
            并保护(保护,读.保护);
            return 正式强类型角色取材{声明.允许类别组.front(),读.指称};
        }
        if (!字面 && 范围.empty()) {
            if (auto x=读取前提隐含提出者(集,声明,角色.信息->说话者)) return x;
        }
        const bool 使用双方 = 疑问 || 事实陈述 || 内嵌取值 || 用途 == 陈述模板用途::认知内嵌类属
            || 是同窗取材的陈述角色(集,声明);
        const 概念名称候选保护结果* 预读名称=nullptr;
        if (事实填项 && 字面 && 范围.size()==1) {
            const auto p=std::ranges::find_if(预读词义,[&](const auto& x) {
                return x.起始==范围.front().起始 && x.长度==范围.front().长度 && x.词面==*字面;
            });
            if (p!=预读词义.end()) 预读名称=&p->名称;
        }
        const bool 记诊断=(事实填项 || (其它陈述可取材 && 用途==陈述模板用途::正常陈述))
            && 字面 && 范围.size()==1 && 取材诊断.size()<768;
        if (记诊断) 取材诊断+="["+声明.局部编号+"@"+std::to_string(范围.front().起始)
            +"+"+std::to_string(范围.front().长度);
        auto 结果=读取陈述角色(d,会话.语言,专名,保护,材料多义,声明,字面,范围,
            使用双方 ? 角色.信息->说话者 : std::nullopt,使用双方 ? 角色.信息->受话者 : std::nullopt,预读名称,
            记诊断 ? &取材诊断 : nullptr,
            用途==陈述模板用途::正常陈述 && 声明.参数角色==入站角色::归类概念
            && std::ranges::any_of(集.视图,[&](const auto& v) {
                return !v.仅子句 && v.模板.内容项组.size()==1
                    && std::ranges::any_of(v.角色组,[&](const auto& a){ return &a==&声明; });
            }));
        if (记诊断) 取材诊断 += 结果 ? ";已取得]" : ";未取得]";
        // 只保留本路首个未取得的单段角色位置。它属于尝试过的分析，不代表已判定的语义。
        if (其它陈述可取材 && !结果 && 字面 && 范围.size()==1 && 取材诊断.empty()) {
            取材诊断 = "，首个单段未取角色=" + std::to_string(static_cast<unsigned>(声明.参数角色))
                + "，原文起点=" + std::to_string(范围.front().起始)
                + "，长度=" + std::to_string(范围.front().长度);
        }
        return 结果;
    };
    const auto 起点 = static_cast<std::int64_t>(来源.来源.原文起点);
    正式含义文本解释结果 解析;
    if (用途 == 陈述模板用途::类属主体填项) {
        解析 = 解释类属主体填项候选组(d,来源.固定UTF8原文,会话.语言,场景.信息->场景节点,集,*角色.信息,停止,起点);
    } else if (事实填项 || 内嵌取值) {
        解析 = 解释事实取值填项候选组(d,来源.固定UTF8原文,集,读取,场景.信息->场景节点,停止,起点,
            事实填项 ? &取值候选句型 : nullptr);
    } else if (事实陈述) {
        解析 = 解释事实准确值陈述候选(d,来源.固定UTF8原文,会话.语言,场景.信息->场景节点,集.视图,读取,停止,起点);
    } else if (用途 == 陈述模板用途::正常陈述) {
        解析 = 解释普通陈述候选组(d,来源.固定UTF8原文,会话.语言,场景.信息->场景节点,集,读取,停止,起点);
    } else {
        解析 = 解释正式关系实例树文本(来源.固定UTF8原文,集.视图,读取,场景.信息->场景节点,
            nullptr,停止,起点,true);
    }
    if (解析.状态 == M::停止) 检查认知停止(停止);
    if (解析.状态 == M::额度不足) 资源();
    if (解析.状态 == M::前提变化) 漂移();
    const bool 唯一成立 = 解析.状态 == M::已完成 && !材料多义 && 解析.候选组.size() == 1;
    if (!唯一成立 && 疑问) {
        auto 原因="疑问含义尚未唯一成立；用途="
        + std::to_string(static_cast<unsigned>(用途)) + "；状态=" + std::to_string(static_cast<unsigned>(解析.状态))
        + "；正式视图=" + std::to_string(集.视图.size()) + "；句型投影=" + std::to_string(取值候选句型.size())
        + "；匹配模式=" + std::to_string(命中模式数) + "；匹配文面=" + std::to_string(命中文面数)
        + "；含义候选=" + std::to_string(解析.候选组.size()) + "；多义=" + (材料多义 ? "1" : "0") + 取材诊断;
        if (疑问待补 && 解析.状态==M::已完成 && !材料多义 && 解析.候选组.empty()) {
            *疑问待补=std::move(原因);
            return {};
        }
        throw 推进中断{阶段::语言解释待完善,std::move(原因)};
    }
    if (!唯一成立 && 其它陈述可取材 && 解析.状态 == M::已完成 && 解析.候选组.empty()) {
        if (词缺) {
            收集内容词缺口(来源,集,读取,*词缺,停止);
            if (材料多义) {
                if (词缺->size()!=1) throw 推进中断{阶段::语言解释待完善,"内容词角色有竞争，保留原文等待消歧"};
                词缺->front().多义=true;
            }
        }
        *其它陈述可取材 = "陈述文面已匹配，未形成含义候选，解释用途="
            + std::to_string(static_cast<unsigned>(用途)) + 取材诊断;
        return {};
    }
    if (!唯一成立)
        throw 推进中断{阶段::语言解释待完善,"陈述含义尚未唯一成立；解释状态="
            + std::to_string(static_cast<unsigned>(解析.状态)) + "；正式候选数="
            + std::to_string(解析.候选组.size()) + "；指称材料多义=" + (材料多义 ? "是" : "否") + 取材诊断};
    auto& 唯一 = 解析.候选组.front();
    并保护(保护,唯一.关系读据);
    const auto 根 = std::ranges::find(唯一.关系实例树.内容项组,
        唯一.关系实例树.根.value().内容引用,&新关系出现::编号);
    根->所用知识组.push_back(唯一.模式);
    std::set<稳定编码> 所用模式;
    for (const auto& 项 : 唯一.关系实例树.内容项组)
        所用模式.insert(项.所用知识组.begin(),项.所用知识组.end());
    保护正式陈述模式(d,集,所用模式,保护,停止,用途 == 陈述模板用途::正常陈述);
    std::vector<正式句式句型对应项> 组合;
    using RS=统一关系状态;
    if (事实填项) {
        // 语种联合快照保护全部入向模式引用；首次发表的原子预期必须使用枚举时的快照。
        if (集.完整模式保护.empty()
            || std::ranges::none_of(集.完整模式保护,[&](const auto& p){return p.结构.节点.编码==会话.语言;}))
            throw std::logic_error("formal fact question mode catalog evidence unavailable");
        并保护(保护,集.完整模式保护);
        const auto i=取值候选句型.find(唯一.模式);
        if (i==取值候选句型.end()) throw std::logic_error("formal query lost its registered pattern");
    }
    if (std::ranges::any_of(唯一.关系实例树.内容项组,[](const auto& 项){
        return std::holds_alternative<新定义关系实例>(项.内容);
    })) {
        const auto 模式=std::ranges::find_if(集.视图,[&](const auto& 视图){return 视图.模式.节点==唯一.模式;});
        if (模式==集.视图.end()) throw std::logic_error("matched formal mode lost");
        const 关系概念类 登记;
        const auto 直=集.正式句型对应.find(唯一.模式);
        if (模式->有序比较例证) {
            // 业务只核验称名材料，不参与关系路径和局部槽位的生成。
            const auto 端=解码方向称名({{},会话.语言,来源.固定文本材料,*角色.信息->说话者,*角色.信息->受话者,
                来源.来源,唯一.关系实例树});
            if (!端 || !端->例证 || !std::ranges::all_of(端->例证->模式,[&](const auto id) {
                return std::ranges::any_of(集.视图,[&](const auto& v){return v.仅因果父槽 && v.模式.节点==id;});
            })) throw 推进中断{阶段::语言解释待完善,"称名原文或子句取材依据不完整"};
        }
        const bool 含子句=std::ranges::any_of(模式->模板.内容项组,[](const auto& 项){
            return std::holds_alternative<新模板子含义槽>(项.内容);
        });
        auto 对应=含子句 && 唯一.关系实例树.根.value().表达用途==新表达用途::陈述
            ? 投影当次组合关系(唯一.关系实例树,唯一.模式,集.视图,集.正式句型对应,停止)
            : 直!=集.正式句型对应.end() ? 直->second : 投影正式句式句型对应(*模式,登记,停止);
        对应=核对正式入站句型组合(唯一.关系实例树,std::move(对应),停止);
        if (对应.状态==RS::资源失败) 资源();
        if (对应.状态==RS::前提已变化) { 检查认知停止(停止); 漂移(); }
        if (对应.状态!=RS::已读取 || 对应.项组.empty() || 对应.句型读据.empty())
            throw 推进中断{阶段::语言解释待完善,"已匹配句式，但已登记句型组合或共享槽位未完整核对"};
        并保护(保护,对应.句型读据);
        // 句型、量化位置、限域和已知实参已分别由组合校验与含义绑定核验。
        // 变量只在本陈述中受约束，不是可代入领域的某个实例，不发起全实参读取。
        if (是限域关系陈述(唯一.关系实例树,*根)) {
            if (唯一.关系实例树.根.value().表达用途!=新表达用途::陈述 || 唯一.关系读据.empty()
                || 对应.项组.size()!=1 || 对应.项组.front().用途!=新表达用途::陈述
                || 对应.项组.front().限域位.empty() || !对应.项组.front().明确未知位.empty())
                throw 推进中断{阶段::语言解释待完善,"量化陈述的正式句型或参数范围不完整，保留原文"};
        } else if (内嵌取值) {
            // 已由正式句型、角色绑定和组合核对取得保护。局部待求不是对外发问，也不是已知事实实参。
            const auto& 映射=对应.项组.front();
            const auto* 项=读取认知内容项(唯一.关系实例树,映射.内容编号);
            const auto* 关系=项 ? std::get_if<新定义关系实例>(&项->内容):nullptr;
            if (唯一.关系读据.empty() || 对应.项组.size()!=1 || 映射.用途!=新表达用途::陈述
                || 映射.有序路径.size()<2 || !映射.限域位.empty() || !映射.明确未知位.empty()
                || !关系 || 映射.局部槽位.size()!=关系->参数组.size()
                || std::ranges::count_if(关系->参数组,[&](const auto& 参数) {
                    const auto* 变量=std::get_if<新疑问代词实例>(&参数.取值);
                    return 变量 && 变量->询问内容==项->编号;
                })!=1)
                throw 推进中断{阶段::语言解释待完善,"嵌入待求的句型或局部变量范围不完整，保留原文"};
        } else if (!集.原文描述模式.contains(唯一.模式)) {
            组合=std::move(对应.项组);
        } else {
            // 语词描述只交语言所有者保存并独读。
            if (对应.项组.size()!=1 || 对应.项组.front().用途!=新表达用途::陈述
                || !是纯名称关系陈述(*根)) throw 推进中断{阶段::语言解释待完善,"描述角色不完整，保留原文"};
        }
    }
    return 接收入站需求{{{},会话.语言,来源.固定文本材料,*角色.信息->说话者,*角色.信息->受话者,
        来源.来源,std::move(唯一.关系实例树)},std::move(保护),std::move(组合)};
}

std::vector<统一关系处理结果> 读取接收句型组合(认知依赖& d,接收入站需求& 表达,std::stop_token 停止) {
    using RS=统一关系状态;
    std::vector<统一关系处理结果> 回执组;
    const 关系概念类 登记;
    const 关系处理服务 关系(登记,d.存在,d.特征,&d.需求,nullptr,&d.外设,nullptr,nullptr,
        &d.现实场景,&d.名称,&d.词,nullptr,nullptr,d.本窗世界,nullptr,&d.特征值,nullptr,
        &d.二次概念,&d.语言世界,&d.语言,&d.外设);
    // 复合填问由子句型组合取得，不能为后天定义伪造先天句型。
    // 只读已发表并经语言所有者复核的原问，内部位及联接完全由关系服务处理。
    const auto& u=表达.含义;
    if(表达.句型组合.empty() && 有效(u.节点) && u.网.根.has_value()
        && u.网.根.value().表达用途==新表达用途::疑问 && u.网.内容项组.size()==2) {
        const auto* 根=读取认知内容项(u.网,u.网.根.value().内容引用);
        const auto* op=根 ? std::get_if<新内容算子>(&根->内容) : nullptr;
        const auto* 叶=op && op->确认范围==新确认范围::填项内容 && op->内容引用组.size()==1
            ? 读取认知内容项(u.网,op->内容引用组.front()) : nullptr;
        const auto* 参=叶 ? std::get_if<新定义关系实例>(&叶->内容) : nullptr;
        if(参 && 参->参数组.size()==2 && std::holds_alternative<新疑问代词实例>(参->参数组.back().取值)) {
            检查认知停止(停止);
            const auto& 入=参->参数组.front();
            const auto* 给=std::get_if<新绑定指称>(&入.取值);
            if (!给 || 给->类别!=新指称类别::存在 || !有效(给->节点)) return {};
            auto 用=关系.形成关系使用(参->定义,{{入.逻辑位置,给->节点}});
            if(用.状态==RS::资源失败)资源();
            if(用.状态==RS::前提已变化)漂移();
            if(用.状态!=RS::已读取 || !用.使用)
                throw 推进中断{阶段::语言解释待完善,"原问关系尚不能正式绑定"};
            auto 读=关系.补全关系参数(*用.使用,参->参数组.back().逻辑位置);
            if(读.状态==RS::资源失败)资源();
            if(读.状态==RS::前提已变化)漂移();
            回执组.push_back(std::move(读));
        }
    }
    for (const auto& 句型:表达.句型组合) {
        检查认知停止(停止);
        auto 回执=处理已匹配入站句型(表达.含义.网,句型,关系,停止);
        if (回执.状态==RS::资源失败) 资源();
        if (回执.状态==RS::前提已变化) { 检查认知停止(停止); 漂移(); }
        if (句型.用途==新表达用途::陈述) {
            if (回执.状态!=RS::已读取 || !回执.已核使用 || 回执.正式读据.empty())
                throw 推进中断{阶段::语言解释待完善,"陈述的正式句型或类型化角色未完整绑定，保留原文"};
            并保护(表达.保护,回执.正式读据);
        } else {
            // 询问结果分开保存，不以结果成立、缺值或未知影响语言含义的采用。
            回执组.push_back(std::move(回执));
        }
    }
    return 回执组;
}

struct 正式取材 final {
    std::optional<稳定编码> E,C;
    std::optional<新类型化表达值> 绑定值;
    std::vector<基础联合节点快照> 保护;
};
正式取材 读取需求角色材料(认知依赖& d,稳定编码 语言,稳定编码 现实根,
    std::string_view 正文,const 入站语段组& 语段,std::stop_token 停止) {
    std::vector<基础联合节点快照> 保护;
    const auto 主体=读入站名称(d,语言,语段.at(入站角色::主体));
    const auto 说话者指代=std::ranges::count_if(主体.候选组,[](const auto& 项){
        const auto* 指代=std::get_if<指代名称关系信息>(&项);
        return 指代 && 指代->概念.定义.规则==指代声明规则::作用域说话者;
    });
    if(说话者指代!=1 || 主体.候选组.size()!=1)
        throw 推进中断{阶段::对象未决,"需求持有者没有唯一同作用域说话者指代"};
    并保护(保护,主体.完整保护);
    const auto 目标=读入站名称(d,语言,语段.at(入站角色::目标存在));
    并保护(保护,目标.完整保护);
    std::set<稳定编码> 正式目标组;
    接收专名读取器 专名(d,现实根,停止);
    for(const auto& 项:目标.候选组) {
        const auto* 名称=std::get_if<概念名称关系信息>(&项);
        if(!名称) continue;
        const auto 名称段=语段.at(入站角色::目标存在);
        const auto 起点=标量数(std::string(正文.data(),名称段.data()-正文.data()));
        const auto 名称读=专名.读(名称->概念节点,专名标量范围(起点,起点+标量数(std::string(名称段))));
        if(名称读.状态==语言图专名绑定状态::资源失败) 资源();
        if(名称读.状态==语言图专名绑定状态::前提已变化) 漂移();
        并保护(保护,名称读.保护);
        if(名称读.状态==语言图专名绑定状态::已绑定 && 名称读.身份)
            正式目标组.insert(名称读.身份->存在节点);
    }
    const auto E=正式目标组.size()==1 ? std::optional{*正式目标组.begin()} : std::nullopt;
    const auto 类型名=读入站名称(d,语言,语段.at(入站角色::特征类型));
    并保护(保护,类型名.完整保护);
    std::optional<稳定编码> C,类型单位;
    bool 类型歧义=false;
    for(const auto& 项:类型名.候选组) {
        const auto* 名称=std::get_if<概念名称关系信息>(&项);
        if(!名称) continue;
        const auto 类型=d.特征.读取正式特征类型保护(名称->概念节点);
        if(类型.状态==特征概念规则状态::资源失败) 资源();
        if(类型.状态==特征概念规则状态::前提已变化) 漂移();
        if(!类型.信息 || 类型.信息->完整域.材料类型!=特征概念材料物理类型::I64标量
            || !类型.信息->完整域.单位 || 类型.保护.empty()) continue;
        if(C && *C!=名称->概念节点) 类型歧义=true;
        C=名称->概念节点;
        类型单位=类型.信息->完整域.单位;
        并保护(保护,类型.保护);
    }
    if(类型歧义) { C.reset(); 类型单位.reset(); }
    const auto 目标值段=语段.find(入站角色::特征值);
    const auto 值材料=目标值段!=语段.end() ? 目标值段->second : std::string_view{};
    std::optional<新类型化表达值> 绑定值;
    if (C && !值材料.empty()) {
        const auto 值=值材料.starts_with('+') ? std::nullopt : 读取显式带单位整数(d,语言,值材料);
        if (!值 || 值->单位!=类型单位)
            throw 推进中断{阶段::非支持输入,"目标准确值或单位不符合正式类型定义"};
        并保护(保护,值->保护);
        绑定值=新类型化表达值{*C,值->单位,值->值};
    }
    return {E,C,绑定值,std::move(保护)};
}

std::variant<接收入站需求,接收语言句段解释> 解释首批入站需求(
    认知依赖& d,const 接收需求认知会话语境& 会话,
    const 新语言前置来源信息& 来源,std::stop_token 停止) {
    if(d.未命中&&d.未命中->需求) {
        d.收集->需求=true;
        throw 推进中断{阶段::非支持输入,"完整原文未匹配首批正式需求模式"};
    }
    const auto 模式组=取来话模式(d,会话.语言,false);
    using K=新语言知识状态;
    if(模式组.状态==K::工程未完成) 资源();
    if(模式组.状态==K::读取漂移) 漂移();
    if(模式组.状态!=K::已完成) throw std::logic_error("inbound language knowledge read failed");
    struct 句式候选 final {
        const 新语言表达模式信息* 模式;
        新语言结构概念定义 定义;
        入站语段组 语段;
    };
    std::vector<句式候选> 句式组;
    std::optional<接收语言句段解释> 唯一缺项;
    bool 缺项多义=false;
    for(const auto& 模式:模式组.信息组) {
        if(模式.定义.实现知识节点) continue;
        const auto 结构=取来话结构(d,模式.结构概念节点);
        if(结构.状态==K::工程未完成) 资源();
        if(结构.状态==K::读取漂移) 漂移();
        if(结构.状态!=K::已完成 || !结构.信息) throw std::logic_error("inbound mode concept read failed");
        const auto& 定义=结构.信息->定义;
        if(定义.种类!=新语言结构信息种类::需求 || 定义.细目!=新语言结构目的细目::陈述
            || !定义.句型展开) continue;
        const auto 有角色=[&](入站角色 参数){
            return std::ranges::count(定义.含义角色组,参数,&新语言结构含义角色::参数角色)==1;
        };
        auto 匹配=匹配整句结构槽(来源.固定UTF8原文,模式,定义,停止,d.收集);
        if(匹配.empty()) {
            if (缺项多义) continue;
            const auto& 原文 = 来源.固定UTF8原文;
            const auto 观察 = 匹配正式表达缺项(原文, 模式, 定义.含义角色组, true, 停止);
            using S = 表达模式匹配状态;
            if (观察.状态 == S::停止) 检查认知停止(停止);
            if (观察.状态 == S::额度不足) 资源();
            if (观察.状态 != S::已完成) {if(d.收集)d.收集->可用=false;continue;}
            const auto 标量位置 = [&](std::size_t 字节) {
                return 来源.来源.原文起点 + (字节 ? 标量数(原文.substr(0, 字节)) : 0);
            };
            for (const auto& 候选 : 观察.候选组) {
                if (唯一缺项) { 缺项多义 = true; break; }
                接收语言静态结构 结构观察{模式.节点, 新语言知识含义操作::需求描述, {}};
                接收语言句段解释 片段{来源.来源.原文起点, 来源.来源.原文终点,
                    语言场景基础输入状态::已形成只读候选, {}, {}};
                for (const auto& 出现 : 候选.出现组) {
                    const auto& 槽名 = 模式.定义.组成项组.at(出现.模式项).槽位字母;
                    const auto 映射 = std::ranges::find(模式.定义.映射组, 槽名, &新语言槽位含义映射::槽位字母);
                    const auto 角色 = std::ranges::find(定义.含义角色组, 映射->含义角色局部编号,
                        &新语言结构含义角色::局部编号);
                    const auto 起点 = 标量位置(出现.字节起点);
                    const auto 终点 = 标量位置(出现.字节起点 + 出现.字节长度);
                    if (!出现.字节长度) {
                        const auto 槽 = std::ranges::find(模式.定义.槽位表, 槽名, &新语言表达模式槽位::字母);
                        if (角色->可选 || 槽->可选) continue;
                        片段.缺口组.push_back({新前置语言缺口种类::必需角色缺失, 起点, 终点, {模式.节点}});
                    }
                    结构观察.角色组.push_back({static_cast<std::int64_t>(角色-定义.含义角色组.begin()),
                        角色->参数角色, 起点, 终点, {}});
                }
                if (片段.缺口组.empty()) continue;
                片段.静态结构 = std::move(结构观察);
                唯一缺项 = std::move(片段);
            }
            continue;
        }
        const bool 声明目标值=有角色(入站角色::特征值);
        if(!有角色(入站角色::主体) || !有角色(入站角色::目标存在)
            || !有角色(入站角色::特征类型) || 定义.含义角色组.size()!=(声明目标值 ? 4u : 3u)) continue;
        for (auto& 候选 : 匹配) {
            if(!候选.contains(入站角色::主体) || !候选.contains(入站角色::目标存在)
                || !候选.contains(入站角色::特征类型) || (声明目标值 && !候选.contains(入站角色::特征值)))
                continue;
            句式组.push_back({&模式,定义,std::move(候选)});
        }
    }
    if(句式组.empty()) {
        if(缺项多义) throw 推进中断{阶段::对象未决,"必需目标槽存在多个句式候选"};
        if(d.收集&&!唯一缺项)d.收集->需求=true;
        if(唯一缺项) return std::move(*唯一缺项);
        throw 推进中断{阶段::非支持输入,"完整原文未匹配首批正式需求模式"};
    }
    const auto 角色=d.语言.读取正式消息角色(来源.来源.接收消息节点,新外设消息方向::接收);
    using R=新接收指代调用状态;
    if(角色.状态==R::资源失败) 资源();
    if(角色.状态==R::前提已变化) 漂移();
    if(角色.状态==R::结构不一致) throw std::logic_error("inbound message role evidence inconsistent");
    if(角色.状态!=R::已完成 || !角色.信息 || !角色.信息->事实
        || !角色.信息->说话者 || !角色.信息->受话者)
        throw 推进中断{阶段::语言解释待完善,"等待原消息的正式说话者及受话者"};
    if(角色.信息->消息.来源.公开宿主会话!=会话.公开宿主会话
        || 角色.信息->受话者!=会话.已绑定自我 || 角色.信息->受话者==角色.信息->说话者)
        throw 推进中断{阶段::非本次人类需求,"原消息角色不属于本次会话"};

    // 文面可切出多个候选时，先读各自的正式角色、对象、类型和单位，再决定采用。
    const 句式候选* 选定 = nullptr;
    std::optional<正式取材> 材料;
    std::size_t 待决数 = 0;
    std::optional<推进中断> 未通过;
    for (const auto& 句式 : 句式组) {
        检查认知停止(停止);
        std::optional<正式取材> 候选;
        try {
            候选=读取需求角色材料(d,会话.语言,会话.现实根,来源.固定UTF8原文,句式.语段,停止);
        } catch (const 推进中断& 失败) {
            if (失败.状态!=阶段::对象未决 && 失败.状态!=阶段::非支持输入) throw;
            未通过=失败;
            continue;
        }
        if (候选->E && 候选->C) {
            if (材料 && 材料->E && 材料->C)
                throw 推进中断{阶段::对象未决,"存在多个已取得正式外参的需求解释"};
        } else {
            ++待决数;
            if (材料) continue;
        }
        选定=&句式;
        材料=std::move(候选);
    }
    if (!材料 || !材料->E || !材料->C) {
        if (缺项多义) throw 推进中断{阶段::对象未决,"必需目标槽存在多个句式候选"};
        if (唯一缺项) return std::move(*唯一缺项);
        if (待决数>1) throw 推进中断{阶段::对象未决,"存在多个未取得正式外参的需求解释"};
        if (!材料) {
            if (未通过) throw *未通过;
            throw 推进中断{阶段::非支持输入,"完整原文未取得正式需求角色"};
        }
    }
    const auto& 语段=选定->语段;
    const auto* 选定模式=选定->模式;
    const auto& 选定结构=选定->定义;
    auto& [E,C,绑定值,保护]=*材料;
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
    try {
        (void)调试日志<调试切片::PARAM_BINDING>(L"自然语言",L"需求角色重取",[&] {
            return L"M="+std::to_wstring(来源.来源.接收消息节点.值)
                +L" E="+std::to_wstring(E ? E->值 : 0)+L" C="+std::to_wstring(C ? C->值 : 0);
        });
    } catch (...) {}
#endif
    const auto 场景=d.语言世界.建立或取得接收来源场景(来源.来源.接收消息节点);
    if(场景.状态==新来源子场景状态::资源失败) 资源();
    if(场景.状态==新来源子场景状态::前提已变化) 漂移();
    if(!场景.信息) throw std::logic_error("inbound source language scene unavailable");
    // 新建来源场景会更新既有节点的正式关系快照。角色识别不变才使用同一消息的重新取材，
    // 保留全部正式读据与最终原子核验；不能把新旧快照拼接或为通过而放宽保护。
    if (场景.状态==新来源子场景状态::已建立) {
        auto 同源=读取需求角色材料(d,会话.语言,会话.现实根,来源.固定UTF8原文,语段,停止);
        if (同源.E!=E || 同源.C!=C || 同源.绑定值!=绑定值) 漂移();
        保护=std::move(同源.保护);
    }
    const auto 模式复读=d.语言.获取表达模式(选定模式->节点,d.词);
    const auto 结构复读=d.语言.获取结构概念(选定模式->结构概念节点);
    for (const auto 状态 : {模式复读.状态,结构复读.状态}) {
        if (状态==K::工程未完成 || 状态==K::额度不足) 资源();
        if (状态==K::读取漂移) 漂移();
        if (状态!=K::已完成) throw std::logic_error("inbound demand knowledge readback incomplete");
    }
    if (!模式复读.信息 || !结构复读.信息
        || 模式复读.信息->结构概念节点!=选定模式->结构概念节点
        || 模式复读.信息->固定词条节点组!=选定模式->固定词条节点组
        || 模式复读.信息->可执行语法!=选定模式->可执行语法
        || 模式复读.信息->定义!=选定模式->定义 || 结构复读.信息->定义!=选定结构) 漂移();
    并保护(保护,模式复读.完整保护);
    并保护(保护,结构复读.完整保护);

    const auto H=*角色.信息->说话者;
    const auto 场景节点=场景.信息->场景节点;
    const auto& 定义=结构复读.信息->定义;
    const std::array 正式模式{正式含义模式视图{*模式复读.信息,*定义.句型展开,定义.含义角色组}};
    std::vector<接收语言已解释角色> 未绑定位置;
    bool 位置唯一=true;
    const auto 读取角色=[&](const 新语言结构含义角色& 声明,std::optional<std::string_view> 字面,
        std::span<const 新含义原文范围> 范围) -> std::optional<正式强类型角色取材> {
        const auto 原段=语段.find(声明.参数角色);
        if (原段==语段.end() || 字面!=原段->second) return {};
        using L=新语言知识角色类别;
        using X=新指称类别;
        const auto 未绑定 = [&](L 类别) -> 正式强类型角色取材 {
            if (声明.参数角色==入站角色::目标存在 || 声明.参数角色==入站角色::特征类型) {
                const auto it=std::ranges::find(定义.含义角色组,声明.局部编号,&新语言结构含义角色::局部编号);
                if (it==定义.含义角色组.end() || *it!=声明 || 范围.size()!=1 || 范围[0].起始<0
                    || 范围[0].长度<=0 || std::ranges::any_of(未绑定位置,[&](const auto& x){
                        return x.参数==声明.参数角色;
                    })) 位置唯一=false;
                else {
                    const auto 起=static_cast<std::uint64_t>(范围[0].起始);
                    未绑定位置.push_back({static_cast<std::int64_t>(it-定义.含义角色组.begin()),
                        声明.参数角色,起,起+static_cast<std::uint64_t>(范围[0].长度),{}});
                }
            }
            return {类别, 新名称描述指称{std::string(原段->second), {}}};
        };
        switch (声明.参数角色) {
        case 入站角色::主体:
            return 正式强类型角色取材{L::存在,新绑定指称{X::存在,H}};
        case 入站角色::目标存在:
            if (E) return 正式强类型角色取材{L::存在,新绑定指称{X::存在,*E}};
            return 未绑定(L::存在);
        case 入站角色::特征类型:
            if (C) return 正式强类型角色取材{L::正式特征类型,新绑定指称{X::特征类型,*C}};
            return 未绑定(L::正式特征类型);
        case 入站角色::特征值:
            if (绑定值) return 正式强类型角色取材{L::I64标量,*绑定值};
            if (!原段->second.empty() && !C) return 未绑定(L::I64标量);
            return {};
        default: return {};
        }
    };
    const 关系概念类 登记;
    const 关系处理服务 关系(登记,d.存在,d.特征);
    auto 解释=解释正式关系实例树文本(来源.固定UTF8原文,正式模式,读取角色,场景节点,&关系,
        停止,static_cast<std::int64_t>(来源.来源.原文起点),true);
    using M=表达模式匹配状态;
    if (解释.状态==M::停止) 检查认知停止(停止);
    if (解释.状态==M::额度不足) 资源();
    if (解释.状态==M::前提变化) 漂移();
    if (解释.状态!=M::已完成 || 解释.候选组.size()!=1)
        throw 推进中断{阶段::对象未决,"正式需求模板未得到唯一完整关系含义"};
    auto& 候选=解释.候选组.front();
    并保护(保护,候选.关系读据);
    for (auto& 项 : 候选.关系实例树.内容项组) 项.所用知识组.push_back(候选.模式);
    std::optional<新接收词序凭据> 词序;
    if (位置唯一 && 待决数==1 && !未通过 && !缺项多义 && (!E || !C) && d.来话) {
        std::vector<基础联合节点快照> 读据;
        const auto s=来话词出现::确认(来源,*模式复读.信息,定义,候选.关系实例树,未绑定位置,d.词,停止,词序,读据);
        using R=新前置语言读取状态;
        if (s==R::资源失败) 资源();
        if (s==R::前提已变化) 漂移();
        if (s==R::停止取消) 检查认知停止(停止);
        if (s!=R::已读取) throw std::logic_error("invalid occurrence preparation result");
        if (词序) 并保护(保护,读据);
    }
    return 接收入站需求{{{},会话.语言,来源.固定文本材料,H,*角色.信息->受话者,
        来源.来源,std::move(候选.关系实例树)},std::move(保护),{},std::move(词序)};
}


bool 是身份专名语段(std::string_view 语段) {
    constexpr std::string_view 分界组[]{"。","，","、","；","：","！","？",".",",",";","!","?","\r","\n"};
    constexpr std::string_view 问句词尾[]{"吗","么","呢","吧","嘛"};
    return !语段.empty() && std::ranges::none_of(分界组,[&](auto 字){ return 语段.find(字)!=std::string_view::npos; })
        && std::ranges::none_of(问句词尾,[&](auto 字){ return 语段.ends_with(字); });
}

std::optional<接收入站需求> 解释场景调整需求复合含义(认知依赖& d,
    const 接收需求认知会话语境& 会话, const 新语言前置来源信息& 来源, std::stop_token 停止) {
    using K = 新语言知识状态;
    using M = 表达模式匹配状态;
    using P = 新语言知识参数角色;
    using C = 新语言知识角色类别;
    using X = 新指称类别;
    using R = 新接收指代调用状态;
    using F = 新外设事实状态;
    using T = 特征概念规则状态;
    using B = 基础结构操作状态;
    constexpr std::array<std::string_view,3> 模式名{
        "篇章文本顺序.半角逗号双子句", "身份自述.无句号", "场景需求.改变容器特征"};
    constexpr std::array<std::string_view,3> 结构名{
        "SC-篇章-文本顺序", "SC-入站-第一人称同一指认", "SC-场景需求-容器缺期望值"};
    constexpr std::array 结构种类{新语言结构信息种类::复合含义,
        新语言结构信息种类::同一指认, 新语言结构信息种类::特征值};

    if(d.未命中&&d.未命中->场景){d.收集->场景=true;return {};}
    const auto 列表 = 取来话模式(d,会话.语言,true);
    if (列表.状态 == K::未找到) return {};
    核陈述知识(列表.状态);
    const auto 匹配 = [&](std::string_view 文本, const 新语言表达模式信息& 模式) {
        auto 结果 = 匹配正式表达模式(文本,模式,true,停止);
        if (结果.状态 == M::停止) 检查认知停止(停止);
        if (结果.状态 == M::额度不足) 资源();
        if (结果.状态 == M::前提变化) 漂移();
        if (结果.状态 != M::已完成) throw std::logic_error("scene adjustment formal surface unreadable");
        return 结果.候选组;
    };
    std::array<新语言表达模式结果,3> 模式组;
    std::array<新语言结构概念结果,3> 结构组;
    for (std::size_t i=0; i<模式组.size(); ++i) {
        检查认知停止(停止);
        const 新语言表达模式信息* 条目 = nullptr;
        for (const auto& 模式 : 列表.信息组) {
            if (模式.定义.模式标识 != 模式名[i]) continue;
            auto 读 = d.语言.获取结构概念(模式.结构概念节点);
            核陈述知识(读.状态);
            if (!读.信息) throw std::logic_error("scene adjustment mode structure unreadable");
            if (读.信息->定义.种子标识 != 结构名[i]) continue;
            if (条目) throw std::logic_error("scene adjustment formal mode duplicated");
            条目 = &模式;
            结构组[i] = std::move(读);
        }
        if (i == 0 && !条目) return {};
        if (!条目)
            throw std::logic_error("scene adjustment formal mode is missing or duplicated");
        模式组[i] = d.语言.获取表达模式(条目->节点,d.词);
        核陈述知识(模式组[i].状态);
        const auto& 模式 = 模式组[i];
        if (!模式.信息 || 模式.完整保护.empty() || 模式.信息->语言节点 != 会话.语言
            || 模式.信息->定义.实现知识节点)
            throw std::logic_error("scene adjustment formal mode evidence invalid");
        if (模式.信息->定义 != 条目->定义
            || 模式.信息->结构概念节点 != 条目->结构概念节点
            || 模式.信息->固定词条节点组 != 条目->固定词条节点组
            || 模式.信息->可执行语法 != 条目->可执行语法) 漂移();
        const auto& 结构 = 结构组[i];
        核陈述知识(结构.状态);
        if (!结构.信息 || 结构.完整保护.empty()
            || 结构.信息->定义.种子标识 != 结构名[i] || 结构.信息->定义.种类 != 结构种类[i]
            || 结构.信息->定义.细目 != 新语言结构目的细目::陈述 || !结构.信息->定义.句型展开)
            throw std::logic_error("scene adjustment formal structure evidence invalid");
    }
    const auto& 全文 = 来源.固定UTF8原文;
    bool 有双叶文面 = false;
    for (const auto& 分段 : 匹配(全文,*模式组[0].信息)) {
        const auto 槽 = 绑定正式模式局部角色(模式组[0].信息->定义,分段.材料);
        if (!槽 || 槽->size() != 2 || !槽->contains("P") || !槽->contains("Q"))
            throw std::logic_error("scene adjustment discourse slots invalid");
        if (!匹配(槽->at("P"),*模式组[1].信息).empty() && !匹配(槽->at("Q"),*模式组[2].信息).empty()) {
            有双叶文面 = true;
            break;
        }
    }
    if (!有双叶文面){if(d.收集)d.收集->场景=true;return {};}
    const auto M节点 = 来源.来源.接收消息节点;
    const auto 角色 = d.语言.读取正式消息角色(M节点,新外设消息方向::接收);
    if (角色.状态 == R::资源失败) 资源();
    if (角色.状态 == R::前提已变化 || 角色.状态 == R::引用失效) 漂移();
    if (角色.状态 == R::结构不一致) throw std::logic_error("scene adjustment source roles invalid");
    if (角色.状态 != R::已完成 || !角色.信息 || !角色.信息->事实 || !角色.信息->内部交互场景
        || !角色.信息->说话者 || !角色.信息->受话者 || 角色.信息->说话者 == 角色.信息->受话者
        || 角色.信息->受话者 != 会话.已绑定自我)
        throw 推进中断{阶段::语言解释待完善,"场景调整需求缺同窗角色"};
    const auto& 原消息 = 角色.信息->消息;
    if (原消息.消息节点 != M节点 || 原消息.正文材料节点 != 来源.固定文本材料
        || 原消息.UTF8正文 != 全文 || 原消息.来源.方向 != 新外设消息方向::接收
        || 原消息.来源.公开宿主会话 != 会话.公开宿主会话)
        throw 推进中断{阶段::语言解释待完善,"场景调整需求原消息来源不符"};
    const auto 窗 = d.外设.读取本次网页交互确认(原消息.来源.公开宿主会话,原消息.来源.对话框标识);
    if (窗.状态 == F::资源失败) 资源();
    if (窗.状态 == F::结构不一致 || 窗.状态 == F::未初始化)
        throw std::logic_error("scene adjustment window confirmation unreadable");
    if (窗.状态 != F::已完成 || !窗.确认 || 窗.窗口 != 原消息.窗口节点 || 窗.场景 != 原消息.场景节点
        || 原消息.正式记录时间.纳秒 < 窗.确认UTC纳秒)
        throw 推进中断{阶段::语言解释待完善,"场景调整需求缺原窗确认"};

    const auto 场景 = d.语言世界.建立或取得接收来源场景(M节点);
    if (场景.状态 == 新来源子场景状态::资源失败) 资源();
    if (场景.状态 == 新来源子场景状态::前提已变化) 漂移();
    if (!场景.信息) throw std::logic_error("scene adjustment source scene unreadable");
    const auto 生成视图 = [&](std::size_t i) -> 正式含义模式视图 {
        const auto& 定义 = 结构组[i].信息->定义;
        return {*模式组[i].信息,*定义.句型展开,定义.含义角色组,i != 0,i == 0};
    };
    const std::array 视图{生成视图(0),生成视图(1),生成视图(2)};
    std::vector<基础联合节点快照> 保护;
    bool 名称多义 = false;
    const auto 取材 = [&](const 新语言结构含义角色& 声明, std::optional<std::string_view> 字面,
        std::span<const 新含义原文范围> 范围) -> std::optional<正式强类型角色取材> {
        if (!字面 || 字面->empty() || 范围.size() != 1) return {};
        if (声明.参数角色 == P::目标存在) {
            const bool 是自述 = std::ranges::any_of(视图[1].角色组,[&](const auto& 项) { return &项 == &声明; });
            if (是自述 && !是身份专名语段(*字面)) return {};
            return 正式强类型角色取材{C::存在,新名称描述指称{std::string(*字面),{}}};
        }
        auto 名称 = 读入站名称(d,会话.语言,*字面);
        并保护(保护,名称.完整保护);
        if (声明.参数角色 == P::主体) {
            const auto* 指代 = 名称.候选组.size() == 1
                ? std::get_if<指代名称关系信息>(&名称.候选组.front()) : nullptr;
            if (!指代 || 指代->概念.定义.规则 != 指代声明规则::作用域说话者) return {};
            return 正式强类型角色取材{C::存在,新绑定指称{X::存在,*角色.信息->说话者}};
        }
        if (声明.参数角色 != P::特征类型) return {};
        std::optional<稳定编码> 概念;
        for (const auto& 候选 : 名称.候选组) {
            const auto* 关系 = std::get_if<概念名称关系信息>(&候选);
            if (!关系) continue;
            const auto C读 = d.特征概念.按节点读取待完善特征概念(关系->概念节点);
            if (C读.状态 == T::资源失败) 资源();
            if (C读.状态 == T::前提已变化) 漂移();
            if (C读.状态 == T::值不存在) continue;
            if (C读.状态 != T::已完成 || !C读.信息 || !C读.节点快照)
                throw std::logic_error("scene adjustment feature concept unreadable");
            if (C读.信息->已完善 || !C读.信息->I64声明上位) continue;
            const auto 上位 = d.特征概念.读取特征概念定义保护(*C读.信息->I64声明上位);
            if (上位.状态 == B::资源失败) 资源();
            if (上位.前提已变化) 漂移();
            if (上位.状态 != B::已完成 || !上位.信息 || 上位.预期节点组.empty())
                throw std::logic_error("scene adjustment parent feature type unreadable");
            if (上位.信息->定义.材料类型 != 特征概念材料物理类型::I64标量
                || !上位.信息->定义.单位 || !有效(*上位.信息->定义.单位)) continue;
            if (概念) {
                名称多义 = true;
                return {};
            }
            概念 = C读.信息->节点;
            并保护(保护,{*C读.节点快照});
            并保护(保护,上位.预期节点组);
        }
        if (!概念) return {};
        return 正式强类型角色取材{C::特征概念,新绑定指称{X::概念,*概念}};
    };
    auto 解释 = 解释正式关系实例树文本(全文,视图,取材,场景.信息->场景节点,nullptr,停止,0,true);
    if (解释.状态 == M::停止) 检查认知停止(停止);
    if (解释.状态 == M::额度不足) 资源();
    if (解释.状态 == M::前提变化) 漂移();
    if (解释.状态 != M::已完成 || 名称多义 || 解释.候选组.size() != 1)
        throw 推进中断{阶段::语言解释待完善,"场景调整需求的原文及正式角色尚未唯一闭合"};
    auto& 候选 = 解释.候选组.front();
    const auto 根 = std::ranges::find(候选.关系实例树.内容项组,候选.关系实例树.根.value().内容引用,
        &新关系出现::编号);
    if (根 == 候选.关系实例树.内容项组.end() || 候选.模式 != 模式组[0].信息->节点)
        throw std::logic_error("scene adjustment discourse root mismatch");
    根->所用知识组.push_back(候选.模式);
    for (std::size_t i=0; i<模式组.size(); ++i) {
        并保护(保护,模式组[i].完整保护);
        并保护(保护,结构组[i].完整保护);
    }
    并保护(保护,场景.完整保护);
    return 接收入站需求{{{},会话.语言,来源.固定文本材料,*角色.信息->说话者,*角色.信息->受话者,
        来源.来源,std::move(候选.关系实例树)},std::move(保护)};
}

void 并入身份节点保护(std::vector<基础联合节点快照>& 保护, std::vector<稳定编码> 节点组) {
    std::sort(节点组.begin(),节点组.end());
    节点组.erase(std::unique(节点组.begin(),节点组.end()),节点组.end());
    const auto 批=全局基础数据集.查询节点组完整结构(节点组);
    using S=基础结构操作状态;
    if(批.状态==S::资源失败) 资源();
    if(批.状态==S::节点不存在) 漂移();
    if(批.状态!=S::已完成 || 批.节点组.size()!=节点组.size())
        throw std::logic_error("identity evidence batch unavailable");
    for(const auto& 项:批.节点组) {
        if(!项.快照) 漂移();
        并保护(保护,{*项.快照});
    }
}

std::optional<接收入站需求> 解释首批接收身份(认知依赖& d,const 接收需求认知会话语境& 会话,
    const 新语言前置来源信息& 来源,std::stop_token 停止) {
    if((d.未命中&&d.未命中->身份)||!可读取无上下文外层共指(来源.固定UTF8原文)) {
        if(d.收集)d.收集->身份=true;
        return {};
    }
    using K=新语言知识状态;
    const auto 核知识=[](K 状态) {
        if(状态==K::工程未完成) 资源();
        if(状态==K::读取漂移) 漂移();
        if(状态!=K::已完成) throw std::logic_error("identity language knowledge read failed");
    };
    const auto 模式组=取来话模式(d,会话.语言,false);
    核知识(模式组.状态);
    const 新语言表达模式信息* 选定模式=nullptr;
    std::optional<新语言结构概念定义> 选定结构;
    入站语段组 语段;
    std::map<std::string_view,概念名称候选保护结果> 主语候选;
    for(const auto& 模式:模式组.信息组) {
        if(模式.定义.实现知识节点) continue;
        const auto 结构=取来话结构(d,模式.结构概念节点);
        核知识(结构.状态);
        if(!结构.信息) throw std::logic_error("identity language concept missing");
        const auto& 定义=结构.信息->定义;
        if(定义.种类!=新语言结构信息种类::同一指认 || 定义.细目!=新语言结构目的细目::陈述
            || !定义.句型展开) continue;
        for(auto& 匹配:匹配整句结构槽(来源.固定UTF8原文,模式,定义,停止,d.收集)) {
            if(!匹配.contains(入站角色::主体) || !匹配.contains(入站角色::目标存在)
                || !是身份专名语段(匹配.at(入站角色::目标存在))) continue;
            if(d.收集)d.收集->可用=false;
            const auto 字面=匹配.at(入站角色::主体);
            auto [位置,首次]=主语候选.try_emplace(字面);
            if(首次) 位置->second=读入站名称(d,会话.语言,字面);
            if(位置->second.候选组.size()!=1) continue;
            const auto* 指代=std::get_if<指代名称关系信息>(&位置->second.候选组.front());
            if(!指代 || 指代->概念.定义.规则!=指代声明规则::作用域说话者) continue;
            if(选定模式) throw 推进中断{阶段::对象未决,"正式身份模式存在多个匹配"};
            选定模式=&模式;
            选定结构=定义;
            语段=std::move(匹配);
        }
    }
    if(!选定模式){if(d.收集)d.收集->身份=true;return {};}

    const auto M=来源.来源.接收消息节点;
    const auto 角色=d.语言.读取正式消息角色(M,新外设消息方向::接收);
    using R=新接收指代调用状态;
    if(角色.状态==R::资源失败) 资源();
    if(角色.状态==R::前提已变化) 漂移();
    if(角色.状态==R::结构不一致) throw std::logic_error("identity message role evidence inconsistent");
    if(角色.状态!=R::已完成 || !角色.信息 || !角色.信息->事实 || !角色.信息->内部交互场景
        || !角色.信息->说话者 || !角色.信息->受话者)
        throw 推进中断{阶段::语言解释待完善,"等待原消息的正式说话者及受话者"};
    if(角色.信息->消息.来源.公开宿主会话!=会话.公开宿主会话
        || 角色.信息->受话者!=会话.已绑定自我 || 角色.信息->受话者==角色.信息->说话者)
        throw 推进中断{阶段::非本次人类需求,"原消息角色不属于本次会话"};

    const auto 取范围=[&](入站角色 参数) {
        const auto 文本=语段.at(参数);
        const auto 偏移=static_cast<std::size_t>(文本.data()-来源.固定UTF8原文.data());
        const auto 起点=偏移==0 ? 0 : 标量数(来源.固定UTF8原文.substr(0,偏移));
        const auto 长度=标量数(std::string(文本));
        return 新含义原文范围{static_cast<std::int64_t>(起点),static_cast<std::int64_t>(长度)};
    };
    const auto 主语范围=取范围(入站角色::主体);
    const auto 专名范围=取范围(入站角色::目标存在);
    using S=新来源子场景状态;
    const auto 场景=d.语言世界.建立或取得接收来源场景(M);
    if(场景.状态==S::资源失败) 资源();
    if(场景.状态==S::前提已变化) 漂移();
    if(!场景.信息) throw std::logic_error("identity source scene missing");
    bool 新建=场景.状态==S::已建立;
    const auto 建取局部端=[&](const 新含义原文范围& 范围) {
        检查认知停止(停止);
        const auto 局部=d.语言世界.建立或取得接收局部对象(来源,
            static_cast<std::uint64_t>(范围.起始),static_cast<std::uint64_t>(范围.起始+范围.长度),选定模式->节点);
        if(局部.状态==S::资源失败) 资源();
        if(局部.状态==S::前提已变化) 漂移();
        if(!局部.信息 || 局部.信息->场景!=场景.信息->场景节点)
            throw 推进中断{阶段::对象未决,"正式身份材料缺少本次语言局部端"};
        新建=新建 || 局部.状态==S::已建立;
        return 局部.信息->存在;
    };
    const auto 主语=建取局部端(主语范围);
    const auto 专名=建取局部端(专名范围);
    if(主语==专名) throw std::logic_error("identity meanings share distinct role endpoint");

    // 首次建立来源场景可改变指代保护中的概念图根。按原语段重读，核同参与唯一判定的完整候选组。
    std::vector<基础联合节点快照> 保护;
    for(auto& [字面,原]:主语候选) {
        检查认知停止(停止);
        if(新建) {
            auto 复读=读入站名称(d,会话.语言,字面);
            if(!语言场景转换内部::正式候选组相同(原.候选组,复读.候选组)) 漂移();
            原=std::move(复读);
        }
        if(!原.候选组.empty() && 原.完整保护.empty())
            throw std::logic_error("identity name evidence missing");
        并保护(保护,原.完整保护);
    }
    const auto 复核=d.语言.读取正式消息角色(M,新外设消息方向::接收);
    if(复核.状态==R::资源失败) 资源();
    if(复核.状态==R::结构不一致 || 复核.状态==R::发布未知 || 复核.状态==R::目标保护未装配
        || 复核.状态==R::输入拒绝 || (复核.状态==R::已完成 && !复核.信息))
        throw std::logic_error("identity role reread inconsistent");
    if(复核.状态!=R::已完成 || !复核.信息 || 复核.信息->事实!=角色.信息->事实
        || 复核.信息->内部交互场景!=角色.信息->内部交互场景
        || 复核.信息->说话者!=角色.信息->说话者 || 复核.信息->受话者!=角色.信息->受话者
        || !同消息(复核.信息->消息,角色.信息->消息) || 复核.信息->消息.消息节点!=M
        || 复核.信息->消息.正文材料节点!=来源.固定文本材料 || 复核.信息->消息.UTF8正文!=来源.固定UTF8原文) 漂移();
    auto 节点组=选定模式->固定词条节点组;
    for(const auto 节点:{选定模式->节点,选定模式->结构概念节点,来源.节点,
            场景.信息->场景节点,主语,专名,*角色.信息->事实})
        节点组.push_back(节点);
    并入身份节点保护(保护,std::move(节点组));
    const auto 模式复读=d.语言.获取表达模式(选定模式->节点,d.词);
    const auto 结构复读=d.语言.获取结构概念(选定模式->结构概念节点);
    核知识(模式复读.状态);
    核知识(结构复读.状态);
    if(!模式复读.信息 || !结构复读.信息 || 模式复读.信息->结构概念节点!=选定模式->结构概念节点
        || 模式复读.信息->语言节点!=会话.语言 || 模式复读.信息->语言节点!=选定模式->语言节点
        || 模式复读.信息->可执行语法!=选定模式->可执行语法
        || 模式复读.信息->定义!=选定模式->定义 || 模式复读.信息->固定词条节点组!=选定模式->固定词条节点组
        || 结构复读.信息->定义!=*选定结构) 漂移();
    并保护(保护,模式复读.完整保护);
    并保护(保护,结构复读.完整保护);

    const std::array 正式模式{正式含义模式视图{
        *模式复读.信息,*结构复读.信息->定义.句型展开,结构复读.信息->定义.含义角色组}};
    const auto 读取局部端 = [&](const 新语言结构含义角色& 声明, std::optional<std::string_view> 字面,
        std::span<const 新含义原文范围> 出现) -> std::optional<正式强类型角色取材> {
        const auto 材料 = 语段.find(声明.参数角色);
        if (材料 == 语段.end() || 字面 != 材料->second || 出现.size() != 1) return {};
        const bool 是主语 = 声明.参数角色 == 入站角色::主体;
        if (!是主语 && 声明.参数角色 != 入站角色::目标存在) return {};
        if (出现.front() != (是主语 ? 主语范围 : 专名范围)) return {};
        return 正式强类型角色取材{新语言知识角色类别::存在,
            新绑定指称{新指称类别::存在,是主语 ? 主语 : 专名}};
    };
    auto 回读 = 解释正式关系实例树文本(来源.固定UTF8原文,正式模式,读取局部端,
        场景.信息->场景节点,nullptr,停止,0,true);
    using MS = 表达模式匹配状态;
    if (回读.状态 == MS::停止) 检查认知停止(停止);
    if (回读.状态 == MS::额度不足) 资源();
    if (回读.状态 == MS::前提变化) 漂移();
    if (回读.状态 != MS::已完成 || 回读.候选组.size() != 1)
        throw 推进中断{阶段::对象未决,"正式指认模板未能唯一闭合"};
    auto& 网 = 回读.候选组.front().关系实例树;
    const auto 根 = std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
    根->所用知识组.push_back(选定模式->节点);
    return 接收入站需求{{{},会话.语言,来源.固定文本材料,*角色.信息->说话者,*角色.信息->受话者,
        来源.来源,std::move(网)},std::move(保护)};
}


struct 接收身份语言读据 final {
    稳定编码 定义, 语言节点, 原文材料, 来源场景, 主语, 专名, 说话者, 受话者;
    std::uint64_t 专名起点, 专名终点;
    std::vector<基础联合节点快照> 保护;
};

新语言分界调用结果<接收身份语言读据> 读取接收身份语言读据(
    const 认知依赖& d,const 新接收认知来源键& 键) {
    using A=新语言含义采用状态;
    using L=新语言分界工程状态;
    using S=新来源子场景状态;
    auto 读=d.语言.读取接收身份含义(键);
    if(读.状态==A::未找到) return {L::未找到};
    if(读.状态==A::资源失败) return {L::资源失败};
    if(读.状态==A::前提已变化) return {L::前提已变化};
    if((读.状态!=A::已采用 && 读.状态!=A::精确重复) || !读.信息) return {L::输入拒绝};
    const auto& 采用=*读.信息;
    const auto& 网=采用.网;
    if(采用.来源!=键 || 网.身份!=采用.节点 || !网.所属语言场景
        || 网.根.has_value()==false || 网.根.value().表达用途!=新表达用途::陈述
        || 网.内容项组.size()!=1) return {L::输入拒绝};
    const auto& 内容=网.内容项组.front();
    const auto* 静态=std::get_if<新静态含义单元>(&内容.内容);
    if(!静态 || 静态->时间 || 静态->范围 || 网.根.value().内容引用!=内容.编号
        || 内容.原文范围组.size()!=2 || 内容.所用知识组.size()!=1)
        return {L::输入拒绝};
    const auto* 同一=std::get_if<新同一指认谓项>(&静态->谓项);
    const auto* 主语=std::get_if<新绑定指称>(&静态->主体);
    const auto* 专名=同一 ? std::get_if<新绑定指称>(&同一->另一指称) : nullptr;
    if(!主语 || !专名 || 主语->节点==专名->节点
        || 主语->类别!=新指称类别::存在 || 专名->类别!=新指称类别::存在)
        return {L::输入拒绝};
    const auto& 主语范围=内容.原文范围组.front();
    const auto& 专名范围=内容.原文范围组.back();
    const auto 末=[](const 新含义原文范围& x) {
        return static_cast<std::uint64_t>(x.起始)+static_cast<std::uint64_t>(x.长度);
    };
    if(主语范围.起始<0 || 主语范围.长度<=0 || 专名范围.起始<0 || 专名范围.长度<=0
        || 末(主语范围)>static_cast<std::uint64_t>(专名范围.起始) || 末(专名范围)>键.原文终点)
        return {L::输入拒绝};

    const auto 前置=d.语言.读取前置来源(键,d.外设);
    if(前置.状态==L::资源失败) return {L::资源失败};
    if(前置.状态!=L::已完成 || !前置.信息 || 前置.信息->固定文本材料!=采用.原文材料)
        return {L::前提已变化};
    const auto 对象=d.语言世界.读取接收局部对象组(键.接收消息节点);
    if(对象.状态==S::资源失败) return {L::资源失败};
    if(对象.状态!=S::已存在) return {L::前提已变化};
    const auto 模式=内容.所用知识组.front();
    const auto 同局部端=[&](稳定编码 E,const 新含义原文范围& 范围) {
        return std::ranges::count_if(对象.对象组,[&](const auto& 项){
            return 项.场景==*网.所属语言场景 && 项.存在==E && 项.声明.前置来源==前置.信息->节点
                && 项.声明.构式==模式 && 项.声明.起始标量==static_cast<std::uint64_t>(范围.起始)
                && 项.声明.结束标量==末(范围);
        })==1;
    };
    if(!同局部端(主语->节点,主语范围) || !同局部端(专名->节点,专名范围))
        return {L::输入拒绝};

    并入身份节点保护(读.完整保护,{采用.节点,前置.信息->节点,*网.所属语言场景,模式,主语->节点,专名->节点});
    return {L::已完成,接收身份语言读据{采用.节点,采用.语言,采用.原文材料,*网.所属语言场景,
        主语->节点,专名->节点,采用.说话者,采用.受话者,static_cast<std::uint64_t>(专名范围.起始),末(专名范围),std::move(读.完整保护)}};
}

新部分服务要求目标 取入站需求目标(认知依赖& d,const 新语言需求目标投影& P) {
    using C=特征概念规则状态;
    新部分服务要求目标 目标{P.目标存在,P.目标特征类型};
    if (P.方向) {
        if (P.准确整数 || P.区间下界 || P.区间上界 || P.单位)
            throw std::logic_error("adopted demand direction carries a value payload");
        目标.目标形式 = 新需求目标形式::变化方向;
        switch (*P.方向) {
        case 新语言知识特征方向::增加: 目标.目标变化方向 = 新需求变化方向::增加; break;
        case 新语言知识特征方向::减少: 目标.目标变化方向 = 新需求变化方向::减少; break;
        default: throw std::logic_error("adopted demand direction invalid");
        }
        return 目标;
    }
    if(!P.准确整数) return 目标;
    目标.目标形式=新需求目标形式::值;
    const auto& 文本=*P.准确整数;
    std::int64_t 整数=0;
    const auto 转换=std::from_chars(文本.data(),文本.data()+文本.size(),整数);
    if(转换.ec!=std::errc{} || 转换.ptr!=文本.data()+文本.size() || !P.单位)
        throw std::logic_error("adopted inbound value is ill typed");
    const auto 读=d.特征.读取正式特征类型保护(P.目标特征类型);
    if(读.状态==C::资源失败) 资源();
    if(读.状态==C::前提已变化) 漂移();
    if(!读.信息 || 读.信息->完整域.单位!=P.单位)
        throw 推进中断{阶段::D映射受阻,"正式类型或单位保护未就绪"};
    const auto& 类型=读.信息->完整域;
    const 特征概念定义 单点{类型.材料类型,std::vector<特征概念I64闭区间>{{整数,整数}},
        类型.单位,类型.比较规则,类型.聚合规则,{}};
    if(std::holds_alternative<特征概念I64已知值集>(类型.值域)) {
        const auto 准入=读取首次需求开放单点准入(d.特征概念,P.目标特征类型,整数,P.单位);
        if(准入.状态==C::资源失败) 资源();
        if(准入.状态==C::前提已变化) 漂移();
        if(准入.状态!=C::已完成 || !准入.成员状态)
            throw 推进中断{阶段::D映射受阻,"开放值域成员读据暂不可用"};
        if(准入.成员状态!=I64已知值成员状态::已收录) return 目标;
    } else {
        const auto 包含=d.特征概念.比较值域(类型.材料类型,单点.值域,类型.值域);
        if(包含.状态==C::资源失败) 资源();
        if(包含.状态!=C::已完成 || !包含.关系)
            throw 推进中断{阶段::D映射受阻,"目标值域比较读据不足"};
        if(包含.关系!=特征概念值域关系::相等 && 包含.关系!=特征概念值域关系::右包含左)
            return 目标;
    }
    const auto 域=d.特征概念.建立或取得特征概念强类型(单点,d.特征值,P.目标特征类型);
    if(域.状态==C::资源失败) 资源();
    if(域.状态==C::前提已变化) 漂移();
    if(!域.概念节点) throw 推进中断{阶段::D映射受阻,"正式单点值域无法建立或复用"};
    using B=二次特征概念操作状态;
    const auto 比较=d.二次概念.建立或取得默认二次特征概念(二次特征算法::有向特征差值,
        {{0,二次特征输入角色::左输入,二次特征输入来源种类::特征准确值,P.目标特征类型},
         {1,二次特征输入角色::右输入,二次特征输入来源种类::特征准确值,P.目标特征类型}},*域.概念节点);
    if(比较.状态==B::资源失败) 资源();
    if(!比较.概念节点) throw 推进中断{阶段::D映射受阻,"正式目标比较暂不可用"};
    const auto 属于=d.二次概念.建立或取得参照结果域概念(*比较.概念节点,二次特征结果域种类::包含于参照值域);
    if(属于.状态==B::资源失败) 资源();
    if(!属于.概念节点) throw 推进中断{阶段::D映射受阻,"正式比较结果域暂不可用"};
    目标.目标值域概念节点=域.概念节点;
    目标.目标比较关系概念节点=属于.概念节点;
    return 目标;
}

std::optional<稳定编码> 输出接收分界询问(认知依赖& d, const 接收分界询问配置& 配置,
    const 新前置语言输入定位& p, 稳定编码 R, const 新外设消息信息& 消息,
    std::stop_token 停止, const std::function<bool()>& 会话活动, std::string& 等待原因) {
    等待原因 = "等待原文分界询问的外设窗口定位";
    检查认知停止(停止);
    if (!会话活动()) return {};
    const auto 外设 = d.外设.按场景读取交互场景(消息.场景节点);
    if (!外设 || !外设->来源.定位.输出队列特征) return {};
    const auto& 来源窗口 = 外设->来源;
    if (来源窗口.定位.窗口节点 != 消息.窗口节点
        || 来源窗口.公开宿主会话 != p.公开宿主会话
        || 来源窗口.对话框标识 != 消息.来源.对话框标识) return {};

    auto 出站 = d.语言.读取出站具体表达(R);
    if (!出站) {
        等待原因 = "等待原文分界询问的现实交互场景";
        const auto 交互场景 = 配置.世界->查找现实交互场景(消息.场景节点, 配置.外设场景标识类型);
        using C = 新场景操作状态;
        if (交互场景.状态 == C::资源失败) 资源();
        if (交互场景.状态 == C::存在不存在 || 交互场景.状态 == C::入口拒绝) return {};
        if (交互场景.状态 != C::无变化 || !交互场景.存在节点)
            throw std::logic_error("分界询问的现实交互窗口定位不一致");
        const auto 作用域 = d.现实场景.查询所属场景(*交互场景.存在节点);
        if (!作用域) return {};
        正式表达需求 表达;
        表达.表达对象 = 正式表达信息字段{{R,{配置.有效分界类型}},配置.材料范围概念};
        表达.说话者 = {新指称类别::存在, p.自我存在节点, {}};
        表达.受话者 = {新指称类别::存在, p.来源人类节点, {}};
        表达.成文参数 = {p.语言节点, *交互场景.存在节点, *作用域,
            配置.第三方指代概念, 配置.第三方别名关系, 100};
        const auto 问句 = 配置.表达->生成候选话语(表达, *配置.取材);
        if (问句.状态 == 新字段询问文字状态::转换已停用)
            throw 推进中断{阶段::转换已停用,"原文分界询问转换已停用"};
        if (问句.状态 != 新字段询问文字状态::已生成且唯一回读) {
            等待原因 = "原文分界询问尚未生成，语言状态=" + std::to_string(static_cast<int>(问句.状态));
            return {};
        }
        等待原因 = "等待原文分界询问的正式出站表达";
        检查认知停止(停止);
        if (!会话活动()) return {};
        const auto 场景 = d.语言世界.建立或取得出站来源场景(R);
        using L = 新来源子场景状态;
        if (场景.状态 == L::资源失败) 资源();
        if (场景.状态 == L::前提已变化 || 场景.状态 == L::未建立) return {};
        if ((场景.状态 != L::已建立 && 场景.状态 != L::已存在) || !场景.信息)
            throw std::logic_error("分界询问的出站来源场景不一致");
        出站 = d.语言.建立或取得出站具体表达(场景.信息->场景节点, 问句.关系实例树,
            问句.所用组织知识节点, 问句.UTF8正文, R, 新出站正式被询定位{R, 配置.有效分界类型});
        if (!出站) return {};
    }

    等待原因 = "等待原文分界询问的正式问题";
    const 新语言原文分界被询目标 目标{R, 配置.有效分界类型, 消息.场景节点, 消息.窗口节点,
        来源窗口.公开宿主会话, 来源窗口.对话框标识};
    稳定编码 Q;
    if (const auto 已有 = d.语言.按出站来源读取问题(R)) {
        if (已有->定义.被问种类 != 新问题被问种类::原文分界
            || 已有->定义.分界目标 != 目标 || 已有->定义.交互者 != p.来源人类节点)
            throw std::logic_error("同源分界问题定位冲突");
        Q = 已有->问题节点;
    } else {
        检查认知停止(停止);
        if (!会话活动()) return {};
        const auto 时间 = UTC时钟适配器{}.读取当前UTC时间证据_v1({});
        if (!时间.成功()) throw std::logic_error("无法取得正式分界提问的UTC时刻");
        新语言问题定义 定义;
        定义.出站来源场景 = 出站->场景;
        定义.出站来源 = R;
        定义.交互场景 = 消息.场景节点;
        定义.交互者 = p.来源人类节点;
        定义.被问种类 = 新问题被问种类::原文分界;
        定义.提问时刻 = 时间.证据->UTC纳秒;
        定义.分界目标 = 目标;
        const auto 建立 = d.语言.建立或取得出站问题(定义);
        using S = 新语言问题建立状态;
        if (建立.状态 == S::前提已变化) return {};
        if ((建立.状态 != S::已建立 && 建立.状态 != S::已存在) || !建立.问题节点)
            throw std::logic_error("正式分界问题建立失败");
        Q = *建立.问题节点;
    }
    检查认知停止(停止);
    if (!会话活动()) return {};
    const auto 入列 = d.外设.提交输出({来源窗口.定位, 出站->候选话语原文, {}, {}, Q});
    using S = 新外设输出队列状态;
    if (入列.状态 == S::资源失败) 资源();
    if (入列.状态 == S::目标不符) throw std::logic_error("同问题的外设输出来源冲突");
    等待原因 = "等待原文分界询问的外设入列，状态=" + std::to_string(static_cast<int>(入列.状态));
    if (入列.状态 != S::已入列 && 入列.状态 != S::已复用) return {};
    if (!入列.消息 || 入列.消息->关联问题 != Q) throw std::logic_error("正式分界询问出站回执不一致");
    try {
        std::wostringstream 记录;
        记录 << L"M=" << 消息.消息节点.值 << L" R=" << R.值 << L" Q=" << Q.值 << L" O=" << 入列.消息->消息节点.值;
        (void)记录运行日志(L"接收需求认知", L"分界问题出站", 记录.str());
    } catch (...) {}
    return 入列.消息->消息节点;
}




} // namespace

struct 接收需求认知服务::实现 final {
    认知依赖 依赖;
    using 接收来源顺序 = std::tuple<std::string,std::string,std::uint64_t,稳定编码>;
    struct 会话 final {接收需求认知会话语境 语境;bool 封存=false;};
    enum class 前置阶段 {无,待接纳,待筹办,具名等待,待正式词段解释,待重入,已停用,转换已停用};
    struct 调度 final {
        接收需求认知观察 观察;bool 终结=false;std::chrono::steady_clock::time_point 下次{};bool 行动请求已交接=false;
        std::string 公开宿主会话;
        前置阶段 前置=前置阶段::无;
        std::optional<新前置语言输入定位> 定位;
        std::optional<新任务前置语言输入结果> 已确认结果;
        bool 分界询问已收束=false;
        std::optional<稳定编码> 分界询问输出;
        std::optional<稳定编码> 场景期望问条目;
        std::optional<稳定编码> 待首次读回场景答复{};
        // 本消息首次确定的说话者（当前交互者）；重入沿用，不随交互者后续变化改写。
        std::optional<稳定编码> 说话者;
        std::optional<新来话模式段> 待收,续段;
        std::optional<稳定编码> 已核词序, 已核多义词序, 已交缺名词序;
        bool 待交缺名观察=false;
        std::size_t 已观察名称数{};
        std::shared_ptr<const 新来话模式材料> 就绪;
        std::shared_ptr<const 来话未命中见证> 见证;
        bool 依据变化续办=false;
        std::string 关系学习观察;
        // 随同一次来话材料交回原候选，不能跨模式轮次或跳过普通歧义检查。
        std::weak_ptr<const 新来话模式材料> 问义批次;
        std::optional<新接收统一含义> 组合问;
        // 原询问只定位既有学习来源，复用前仍按当次模式、角色和原消息独读。
        稳定编码 已交付结构{},首次用途{},学习需求{},学习任务{};
    };
    std::map<稳定编码,std::shared_ptr<const 来话模式库>> 来话库;
    unsigned 连续优先=0;
    bool 上次重查旧未决=false;
    std::vector<std::function<稳定编码()>> 文件调用;
    const 新_学习类* 阅读学习{};
    std::size_t 文件序{};
    稳定编码 全文{};
    bool 阅读停放{};
    // 仅管理线程持有句柄；工作只交回解释候选，文件进度、学习及语言发表仍由原入口办理。
    struct 原段解释 {
        新语言前置来源信息 来源;
        稳定编码 动作,提供者;
        std::optional<std::string> 待完善;
        std::vector<内容词待取> 词缺;
        std::optional<接收入站需求> 候选;
    };
    std::future<稳定编码> 开卷;
    std::future<原段解释> 在读;
    struct 文件缺词 { std::string 词面; 稳定编码 消息,前置,词序,词条; };
    std::optional<文件缺词> 待名称;
    接收需求认知会话语境 阅读语境{};
    std::vector<稳定编码> 待读段;
    std::size_t 段序{};
    std::vector<接收需求认知观察> 文件进度;
    mutable std::mutex 锁;
    std::map<std::string,会话,std::less<>> 会话组;
    std::map<稳定编码,调度> 进度;
    std::optional<接收需求认知观察> 最近;
    std::optional<接收来源顺序> 上次;
    std::optional<稳定编码> 交互者特征类型;
    std::optional<接收分界询问配置> 分界询问配置;
    std::shared_ptr<const 离线词典数据源> 可信词头来源;
    explicit 实现(认知依赖 d):依赖(d){}
    bool 续办正式场景期望问(const 新外设消息信息&,稳定编码,bool,std::stop_token);
    新前置语言输入读取结果 读取前置材料内部(const 新前置语言输入定位&,bool,std::stop_token);
    std::optional<新前置有效分界目标> 读取当前分界缺口(const 新前置语言输入材料&) const;
};
接收需求认知服务::接收需求认知服务(新_外设世界树类& a,新_自然语言世界树类& b,新_语言类& c,新_词类& e,
    概念_名称关系类& n,概念_存在类& ce,概念_特征类& cf,概念_二次特征类& c2,新_存在类& ex,
    新_特征值类& v,新_特征类& f,新_场景类& s,新_需求类& d,const 概念_动态类& 动作)
    :实现_(std::make_unique<实现>(认知依赖{a,b,c,e,n,ce,cf,c2,ex,v,f,s,d,动作})){}
接收需求认知服务::~接收需求认知服务()=default;
void 接收需求认知服务::装配本窗认知(新_世界树类& 世界) noexcept {
    实现_->依赖.本窗世界 = &世界;
}
bool 接收需求认知服务::装配被动分界询问(接收分界询问配置 配置) {
    if(!配置.世界||!配置.表达||!配置.取材||!有效(配置.外设场景标识类型)||!有效(配置.材料范围概念)
        ||!有效(配置.候选类型)||!有效(配置.依据类型)||!有效(配置.有效分界类型)
        ||!有效(配置.第三方指代概念)
        ||!配置.依据状态投递.自我||!配置.依据状态投递.提交)return false;
    std::lock_guard 锁(实现_->锁);
    if(实现_->分界询问配置)return *实现_->分界询问配置==配置;
    实现_->分界询问配置=std::move(配置);
    return true;
}
bool 接收需求认知服务::装配可信词头来源(std::shared_ptr<const 离线词典数据源> 来源) {
    if (!来源 || !来源->读取可信批次标识()) return false;
    std::lock_guard 锁(实现_->锁);
    if (实现_->可信词头来源) return 实现_->可信词头来源 == 来源;
    实现_->可信词头来源 = std::move(来源);
    return true;
}

接收认知语境接纳状态 接收需求认知服务::登记会话语境(const 接收需求认知会话语境& c){
    using S=接收认知语境接纳状态;
    if(c.公开宿主会话.empty()||!有效(c.现实根)||!有效(c.语言)||(c.已绑定人类&&!有效(*c.已绑定人类))
        ||(c.已绑定自我&&!有效(*c.已绑定自我)))return S::输入拒绝;
    try {std::lock_guard g(实现_->锁);const auto it=实现_->会话组.find(c.公开宿主会话);
        if(it!=实现_->会话组.end())return it->second.封存 ? S::停止接收 :
            (it->second.语境==c ? S::精确重复 : S::来源冲突);
        实现_->会话组.emplace(c.公开宿主会话,实现::会话{c,false});return S::已登记;
    }catch(const std::bad_alloc&){return S::资源失败;}catch(const std::length_error&){return S::资源失败;}
}
bool 接收需求认知服务::来话会话仍活跃(稳定编码 原消息) const {
    std::lock_guard g(实现_->锁);
    const auto 项=实现_->进度.find(原消息);
    if (项==实现_->进度.end()) return false;
    const auto 会话=实现_->会话组.find(项->second.公开宿主会话);
    return 会话!=实现_->会话组.end() && !会话->second.封存;
}

void 接收需求认知服务::收束文件解释() noexcept {
    try {
        if (实现_->开卷.valid()) (void)实现_->开卷.get();
        if (实现_->在读.valid()) (void)实现_->在读.get();
    }
    catch (const std::future_error& e) {
        if (e.code()!=std::make_error_code(std::future_errc::broken_promise))
            工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"收束文件解释",L"读取工作回执异常。",e.what());
    }
    catch (const 推进中断&) { /* 正在停止，保留原进度。 */ }
    catch (const std::exception& e) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"收束文件解释",L"原段工作异常。",e.what()); }
    catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"收束文件解释",L"原段工作发生未知异常。"); }
}
void 接收需求认知服务::封存会话(std::string_view c) noexcept {
    try {std::lock_guard g(实现_->锁);const auto it=实现_->会话组.find(c);if(it!=实现_->会话组.end())it->second.封存=true;
        for(auto& [M,项]:实现_->进度)if(项.公开宿主会话==c) {
            项.前置=实现::前置阶段::已停用;项.观察.待交接前置输入.reset();
        }}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"封存接收认知会话",L"接收认知会话封存发生工程异常。");}
}

bool 接收需求认知服务::读取本窗身份认知材料(const 新接收认知来源键& 键, 稳定编码 自我,
    const 新_世界树类& 世界, 新本窗身份认知材料& 结果, std::stop_token 停止) {
    using L = 新语言分界工程状态;
    using R = 新接收指代调用状态;
    using F = 新外设事实状态;
    using N = 概念名称关系查询状态;
    if (停止.stop_requested()) return false;
    auto& d = 实现_->依赖;
    try {
        const auto 自述 = 读取接收身份语言读据(d,键);
        if (自述.状态 == L::资源失败) throw std::bad_alloc{};
        if (自述.状态 != L::已完成 || !自述.信息) return false;
        const auto& 语言 = *自述.信息;
        const auto 角色 = d.语言.读取正式消息角色(键.接收消息节点,新外设消息方向::接收);
        if (角色.状态 == R::资源失败) throw std::bad_alloc{};
        if (角色.状态 == R::结构不一致) throw std::logic_error("cognition original role evidence is corrupt");
        if (角色.状态 != R::已完成 || !角色.信息 || !角色.信息->内部交互场景 || !角色.信息->事实
            || 角色.信息->说话者 != 语言.说话者 || 角色.信息->受话者 != 语言.受话者
            || 语言.受话者 != 自我) return false;
        const auto& 源 = *角色.信息;
        const auto 根 = 世界.获取世界树根场景();
        if (!根) return false;
        const auto 场景组 = 世界.读取正式临时交互场景();
        const auto 场景 = std::ranges::find_if(场景组,[&](const auto& 项) {
            return 项.场景 == *源.内部交互场景 && 项.本窗对端 == 语言.说话者 && 项.自我 == 自我
                && 项.来源.外设场景 == 源.消息.场景节点 && 项.来源.外设窗口 == 源.消息.窗口节点;
        });
        if (场景 == 场景组.end()) return false;

        const auto 原文 = 语言场景转换内部::解码语言场景原文(源.消息.UTF8正文);
        if (!原文) throw std::logic_error("cognition source is not UTF-8");
        const auto 专名范围 = 专名标量范围(语言.专名起点,语言.专名终点);
        const auto 词面 = 语言场景转换内部::读取语言场景原文范围(*原文,专名范围);
        if (源.消息.正文材料节点 != 语言.原文材料) return false;
        const auto W = d.词.按规范化词面查询保护(语言.语言节点,严格UTF8字节精确规范化合同节点,词面);
        if (W.状态 == 新词条保护状态::资源失败) throw std::bad_alloc{};
        if (W.状态 != 新词条保护状态::已读取 || !W.信息) return false;
        const auto 名称 = d.名称.读取词条名称候选保护(W.信息->节点);
        if (名称.状态 == N::资源失败) throw std::bad_alloc{};
        if (名称.状态 == N::结构不一致 || 名称.状态 == N::工程未完成)
            throw std::logic_error("cognition name owner could not read candidates");
        if (名称.状态 != N::已找到) return false;
        接收专名读取器 读取(d,*根,停止);
        std::optional<稳定编码> 已有, 名称证明;
        std::vector<基础联合节点快照> 名称保护;
        并保护(名称保护,W.完整保护);
        并保护(名称保护,名称.完整保护);
        for (const auto& 候选 : 名称.候选组) {
            const auto* 普通 = std::get_if<概念名称关系信息>(&候选);
            if (!普通 || !d.存在概念.是存在概念节点(普通->概念节点)) continue;
            const auto 专名 = 读取.读(普通->概念节点,专名范围);
            if (专名.状态 == 语言图专名绑定状态::资源失败) throw std::bad_alloc{};
            if (专名.状态 == 语言图专名绑定状态::前提已变化) return false;
            并保护(名称保护,专名.保护);
            if (专名.状态 != 语言图专名绑定状态::已绑定 || !专名.身份) continue;
            if (已有 && *已有 != 专名.身份->存在节点) return false;
            if (!已有) 名称证明 = 普通->节点;
            已有 = 专名.身份->存在节点;
        }
        if (!已有 || !名称证明 || 停止.stop_requested()) return false;
        if (语言.说话者 != *已有 && d.现实场景.存在属于场景范围(*根,语言.说话者)) return false;

        auto 关联保护=语言.保护;
        并入身份节点保护(关联保护,{*源.事实});
        // 外设关联入口自行取得原消息保护。
        std::erase_if(关联保护,[&](const auto& 项){return 项.结构.节点.编码==键.接收消息节点;});
        const auto 关联 = d.外设.关联源窗身份自述定义(源.消息,场景->来源.确认,语言.定义,std::move(关联保护));
        if (关联 == F::资源失败) throw std::bad_alloc{};
        if (关联 == F::结构不一致) throw std::logic_error("peripheral identity source link publication failed");
        if (关联 != F::已完成) return false;
        const auto 外设 = d.外设.读取消息保护(键.接收消息节点);
        if (外设.状态 == F::资源失败) throw std::bad_alloc{};
        if (外设.状态 != F::已完成 || !外设.消息 || !同消息(*外设.消息,源.消息)
            || 外设.消息->本窗身份自述语言定义 != 语言.定义) return false;

        // 原消息关联为定义新增入向引用，使用关联后重读的身份与来源保护。
        auto 重读 = 读取接收身份语言读据(d,键);
        if (重读.状态 == L::资源失败) throw std::bad_alloc{};
        if (重读.状态 != L::已完成 || !重读.信息 || 重读.信息->定义 != 语言.定义
            || 重读.信息->主语 != 语言.主语 || 重读.信息->专名 != 语言.专名) return false;
        auto 保护 = std::move(重读.信息->保护);
        并保护(保护,外设.完整保护);
        并保护(保护,名称保护);
        并入身份节点保护(保护,{*源.事实});
        结果 = {{ {},场景->场景,语言.说话者,*已有,键.接收消息节点,*源.事实,语言.定义,*名称证明},
            场景->来源,std::move(保护)};
        return true;
    } catch (const 推进中断& 失败) {
        if (失败.状态 == 阶段::资源延后) throw std::bad_alloc{};
        return false;
    }
}

新语言分界调用结果<本窗自述对象对应> 接收需求认知服务::读取本窗自述对象对应(
    const 新接收认知来源键& 键, 稳定编码 内部场景, const 新_世界树类& 世界) const {
    using L = 新语言分界工程状态;
    using F = 新外设事实状态;
    using R = 新接收指代调用状态;
    using B = 基础结构操作状态;
    if (!有效(键.接收消息节点) || !有效(内部场景)
        || 键.原文起点 || !键.原文终点 || !键.根出现路径.empty())
        return {L::输入拒绝};

    const auto& d = 实现_->依赖;
    try {
        const auto 认知 = 世界.读取本窗身份认知(内部场景, 键.接收消息节点);
        if (!认知) return {L::未找到};
        const auto 外设 = d.外设.读取消息保护(键.接收消息节点);
        if (外设.状态 == F::资源失败) return {L::资源失败};
        if (外设.状态 != F::已完成 || !外设.消息
            || 外设.消息->本窗身份自述语言定义 != 认知->语言定义)
            return {L::前提已变化};
        const auto 角色 = d.语言.读取正式消息角色(键.接收消息节点, 新外设消息方向::接收);
        if (角色.状态 == R::资源失败) return {L::资源失败};
        if (角色.状态 != R::已完成 || !角色.信息
            || 角色.信息->内部交互场景 != 内部场景 || 角色.信息->事实 != 认知->原角色
            || 角色.信息->说话者 != 认知->原对端 || !角色.信息->受话者
            || 角色.信息->消息.来源 != 外设.消息->来源
            || 角色.信息->消息.窗口节点 != 外设.消息->窗口节点
            || 角色.信息->消息.场景节点 != 外设.消息->场景节点)
            return {L::前提已变化};


        auto 统一 = 读取接收身份语言读据(d,键);
        if (统一.状态 != L::未找到) {
            if (统一.状态 != L::已完成) return {统一.状态};
            if (!统一.信息 || 统一.信息->定义 != 认知->语言定义
                || 统一.信息->原文材料 != 外设.消息->正文材料节点
                || 统一.信息->说话者 != 认知->原对端 || 统一.信息->受话者 != *角色.信息->受话者
                || 统一.信息->专名 == 认知->已知存在 || 统一.信息->专名 == 认知->原对端)
                return {L::输入拒绝};
            const auto 根 = 世界.获取世界树根场景();
            if (!根) return {L::前提已变化};
            const auto 范围 = 关系处理服务::读取场景成员视图(d.现实场景,
                {*根,关系视图深度::含子场景},认知->已知存在);
            if (范围.状态 == 统一关系状态::资源失败) return {L::资源失败};
            if (范围.状态 == 统一关系状态::结构不一致) throw std::logic_error("identity scene scope inconsistent");
            if (范围.状态 != 统一关系状态::已完整枚举 || 范围.成员.empty()) return {L::前提已变化};
            auto 保护=std::move(统一.信息->保护);
            并保护(保护,外设.完整保护);
            并保护(保护,范围.正式读据);
            并入身份节点保护(保护,{键.接收消息节点,内部场景,认知->采用节点,认知->原角色,
                认知->原对端,认知->已知存在,认知->名称关系});
            const auto 再读=世界.读取本窗身份认知(内部场景,键.接收消息节点);
            if (!再读 || 再读->采用节点!=认知->采用节点) return {L::前提已变化};
            return {L::已完成,本窗自述对象对应{键.接收消息节点,统一.信息->来源场景,
                认知->语言定义,统一.信息->专名,统一.信息->专名起点,统一.信息->专名终点,内部场景,
                认知->已知存在,认知->采用节点,认知->原角色,std::move(保护)}};
        }

        // 已由原外设消息及历史采用锚定的旧解释，只在独立读回时保留。
        const auto 解释 = d.语言.读取接收语言解释(键, d.语言世界, d.外设);
        if (解释.状态 != L::已完成) return {解释.状态};
        if (!解释.信息 || 解释.信息->解释定义节点 != 认知->语言定义)
            return {L::前提已变化};
        const auto& 内容 = 解释.信息->内容;
        const auto 自述 = [](const auto& 句) {
            return 句.静态结构 && 句.静态结构->操作 == 新语言知识含义操作::身份自述;
        };
        if (std::ranges::count_if(内容.句段组, 自述) != 1) return {L::输入拒绝};
        const auto& 结构 = *std::ranges::find_if(内容.句段组, 自述)->静态结构;
        constexpr auto 目标参数 = 新语言知识参数角色::目标存在;
        if (std::ranges::count(结构.角色组, 目标参数, &接收语言已解释角色::参数) != 1)
            return {L::输入拒绝};
        const auto& 目标 = *std::ranges::find(结构.角色组, 目标参数, &接收语言已解释角色::参数);
        const auto* 对象 = 目标.值 ? std::get_if<语言图引用值>(&*目标.值) : nullptr;
        if (!对象 || 对象->类别 != 新语言知识角色类别::存在 || 对象->来源概念
            || 对象->选用名称关系 || 对象->节点 == 认知->已知存在 || 对象->节点 == 认知->原对端
            || 目标.起始标量 >= 目标.结束标量 || 目标.结束标量 > 键.原文终点)
            return {L::输入拒绝};

        const auto 成员 = d.语言世界.读取接收局部对象组(键.接收消息节点);
        if (成员.状态 == 新来源子场景状态::资源失败) return {L::资源失败};
        if (成员.状态 != 新来源子场景状态::已存在) return {L::前提已变化};
        if (std::ranges::count_if(成员.对象组, [&](const auto& 项) {
            return 项.存在 == 对象->节点 && 项.场景 == 内容.来源场景
                && 项.声明.前置来源 == 内容.前置来源 && 项.声明.构式 == 结构.所用构式
                && 项.声明.起始标量 == 目标.起始标量 && 项.声明.结束标量 == 目标.结束标量;
        }) != 1) return {L::输入拒绝};
        const auto 根 = 世界.获取世界树根场景();
        if (!根 || !d.现实场景.存在属于场景范围(*根, 认知->已知存在))
            return {L::前提已变化};

        std::vector<稳定编码> 节点{键.接收消息节点, 内容.前置来源, 内容.来源场景,
            解释.信息->记录节点, 认知->语言定义, 对象->节点, 内部场景,
            认知->采用节点, 认知->原角色, 认知->原对端, 认知->已知存在, 认知->名称关系};
        std::sort(节点.begin(), 节点.end());
        节点.erase(std::unique(节点.begin(), 节点.end()), 节点.end());
        const auto 批 = 全局基础数据集.查询节点组完整结构(节点);
        if (批.状态 == B::资源失败) return {L::资源失败};
        if (批.状态 != B::已完成 || 批.节点组.size() != 节点.size())
            return {L::前提已变化};
        auto 保护 = 外设.完整保护;
        for (const auto& 项 : 批.节点组) {
            if (!项.快照) return {L::前提已变化};
            并保护(保护, {*项.快照});
        }
        const auto 再读认知 = 世界.读取本窗身份认知(内部场景, 键.接收消息节点);
        const auto 再读解释 = d.语言.读取接收语言解释(键, d.语言世界, d.外设);
        if (再读解释.状态 == L::资源失败) return {L::资源失败};
        if (!再读认知 || 再读认知->采用节点 != 认知->采用节点 || 再读解释.状态 != L::已完成
            || !再读解释.信息 || 再读解释.信息->解释定义节点 != 认知->语言定义
            || 再读解释.信息->记录节点 != 解释.信息->记录节点)
            return {L::前提已变化};
        return {L::已完成, 本窗自述对象对应{键.接收消息节点, 内容.来源场景,
            认知->语言定义, 对象->节点, 目标.起始标量, 目标.结束标量, 内部场景,
            认知->已知存在, 认知->采用节点, 认知->原角色, std::move(保护)}};
    } catch (const 推进中断& 失败) {
        return {失败.状态==阶段::资源延后 ? L::资源失败 : L::前提已变化};
    } catch (const std::bad_alloc&) {
        return {L::资源失败};
    }
}

namespace {
std::optional<std::string> 成文动作概念名称(认知依赖& d,稳定编码 C,稳定编码 语言,
    std::vector<基础联合节点快照>& 保护) {
    if (!读取陈述动作概念(d,C,保护)) return {};
    const auto 核状态 = [](概念名称关系查询状态 状态) {
        using S = 概念名称关系查询状态;
        if (状态 == S::资源失败) 资源();
        if (状态 == S::依赖已变化 || 状态 == S::读取漂移) 漂移();
        if (状态 != S::已找到 && 状态 != S::未找到)
            throw std::logic_error("action concept names could not be read");
    };
    const auto 关系组 = d.名称.查询概念名称(C);
    核状态(关系组.状态);
    if (关系组.状态 == 概念名称关系查询状态::未找到) return {};
    std::set<std::string> 词面组;
    for (const auto N : 关系组.名称关系节点组) {
        const auto 名称 = d.名称.获取名称关系(N);
        核状态(名称.状态);
        if (!名称.信息) 漂移();
        if (名称.信息->概念节点 != C) throw std::logic_error("action name concept differs");
        const auto 词 = d.词.读取词条保护(名称.信息->词条节点);
        using W = 新词条保护状态;
        if (词.状态 == W::资源失败) 资源();
        if (词.状态 == W::前提已变化 || 词.状态 == W::未找到) 漂移();
        if (词.状态 != W::已读取 || !词.信息 || 词.完整保护.empty())
            throw std::logic_error("action name word evidence invalid");
        if (词.信息->语言节点 != 语言) continue;
        const auto 当前 = 读入站名称(d,语言,词.信息->规范化词面);
        if (std::ranges::none_of(当前.候选组,[&](const auto& 候选) {
            const auto* 同名 = std::get_if<概念名称关系信息>(&候选);
            return 同名 && *同名 == *名称.信息;
        })) 漂移();
        并保护(保护,词.完整保护);
        并保护(保护,当前.完整保护);
        词面组.insert(词.信息->规范化词面);
    }
    const auto 最新组 = d.名称.查询概念名称(C);
    核状态(最新组.状态);
    if (最新组.状态 != 关系组.状态
        || !std::ranges::is_permutation(最新组.名称关系节点组,关系组.名称关系节点组)) 漂移();
    if (词面组.size() != 1) return {};
    return *词面组.begin();
}

struct 原疑问成文材料 final {
    新关系实例树 网;
    陈述模板用途 用途;
};

std::optional<原疑问成文材料> 取原疑问成文材料(const 新关系实例树& 组织网,
    const 语言图交互上下文& 交互) {
    if (组织网.内容项组.size()<3 || 组织网.根.has_value()==false) return {};
    核验关系实例树结构(组织网);
    const auto& 顶层 = 组织网.根.value();
    const auto 外层 = std::ranges::find(组织网.内容项组,顶层.内容引用,&新关系出现::编号);
    const auto* 理解 = std::get_if<新内容算子>(&外层->内容);
    if (!理解 || 理解->种类 != 新内容算子种类::态度 || 理解->态度种类 != 新态度种类::理解
        || 顶层.表达用途 != 新表达用途::陈述 || 理解->内容引用组.size() != 1) return {};
    const auto 问项 = std::ranges::find(组织网.内容项组,理解->内容引用组.front(),&新关系出现::编号);
    const auto* 疑问 = std::get_if<新内容算子>(&问项->内容);
    if (!疑问 || 疑问->种类 != 新内容算子种类::态度 || 疑问->态度种类 != 新态度种类::询问)
        return {};
    const auto 同方 = [&](std::string_view 名称,稳定编码 节点) {
        return std::ranges::any_of(疑问->角色组,[&](const auto& 角色) {
            const auto* 绑定 = std::get_if<新绑定指称>(&角色.指称);
            return 角色.名称 == 名称 && 绑定 && 绑定->类别 == 新指称类别::存在
                && 绑定->节点 == 节点 && !有效(绑定->范围概念);
        });
    };
    if (疑问->确认范围 == 新确认范围::单项选择) {
        const auto 叶 = 读取内联类属单选(组织网,*问项);
        if (!叶 || 组织网.内容项组.size() != 4
            || !同方("询问者",交互.说话者H) || !同方("受询者",交互.受话者E)) return {};
        新关系实例树 问网{{},组织网.所属语言场景,{{{},新表达用途::疑问,问项->编号}},
            {*问项,*(*叶)[0],*(*叶)[1]}};
        核验关系实例树结构(问网);
        return 原疑问成文材料{std::move(问网),陈述模板用途::类属单选问};
    }
    if (疑问->确认范围==新确认范围::真值 && 组织网.内容项组.size()>3) {
        if (!同方("询问者",交互.说话者H) || !同方("受询者",交互.受话者E)) return {};
        新关系实例树 原问{{},组织网.所属语言场景,{{{},新表达用途::疑问,问项->编号}},组织网.内容项组};
        std::erase_if(原问.内容项组,[&](const auto& 项){return 项.编号==外层->编号;});
        if (!读取真值问内知态(原问)) return {};
        核验关系实例树结构(原问);
        return 原疑问成文材料{std::move(原问),陈述模板用途::类属真值问};
    }
    if (组织网.内容项组.size() != 3 || 疑问->内容引用组.size() != 1) return {};
    const auto 子项 = std::ranges::find(组织网.内容项组,疑问->内容引用组.front(),&新关系出现::编号);
    auto 用途 = 陈述模板用途::类属真值问;
    if (疑问->确认范围 == 新确认范围::真值) {
        const auto* 命题 = std::get_if<新静态含义单元>(&子项->内容);
        if (!命题 || !std::holds_alternative<新概念归属谓项>(命题->谓项)
            || !同方("询问者",交互.说话者H) || !同方("受询者",交互.受话者E)) return {};
    } else if (疑问->确认范围 == 新确认范围::填项内容) {
        if (读取类属主体填项内容(&*问项,组织网)) {
            const auto& 命题 = std::get<新静态含义单元>(子项->内容);
            const auto* X = std::get_if<新疑问代词实例>(&命题.主体);
            const auto* C = std::get_if<新绑定指称>(&std::get<新概念归属谓项>(命题.谓项).概念);
            if (!X || !C || C->类别 != 新指称类别::概念 || X->待求类型概念 != C->节点
                || X->询问内容 != 问项->编号 || X->类型取材步骤 || 子项->所用知识组.size() != 1)
                return {};
            用途 = 陈述模板用途::类属主体填项;
        } else {
            const auto* 关系 = std::get_if<新定义关系实例>(&子项->内容);
            if (!关系 || 读取事实取值关系() != 关系->定义) return {};
            const auto 外参 = 读取特征取值外参(*关系);
            if (!外参 || !有效(外参->值->待求单位)) return {};
            const auto* 待求 = std::get_if<新疑问代词实例>(&外参->值->取值);
            if (!待求 || 待求->待求类型概念 != 外参->类型->节点 || 待求->类型取材步骤
                || 待求->询问内容 != 问项->编号 || 疑问->角色组.size() != 2) return {};
            用途 = 陈述模板用途::事实取值填项;
        }
        if (!同方("询问者",交互.说话者H) || !同方("受询者",交互.受话者E)) return {};
    } else {
        return {};
    }
    新关系实例树 网{{},组织网.所属语言场景,{{{},新表达用途::疑问,问项->编号}},{*问项,*子项}};
    核验关系实例树结构(网);
    return 原疑问成文材料{std::move(网),用途};
}

std::optional<新关系实例树> 取原准确值陈述成文网(const 新关系实例树& 组织网) {
    if (组织网.内容项组.size() != 2) return {};
    核验关系实例树结构(组织网);
    const auto& 顶层 = 组织网.根.value();
    if (顶层.表达用途 != 新表达用途::陈述) return {};
    const auto 外层 = std::ranges::find(组织网.内容项组,顶层.内容引用,&新关系出现::编号);
    const auto* 理解 = std::get_if<新内容算子>(&外层->内容);
    if (!理解 || 理解->种类 != 新内容算子种类::态度 || 理解->态度种类 != 新态度种类::理解
        || 理解->内容引用组.size() != 1) return {};
    const auto 子项 = std::ranges::find(组织网.内容项组,理解->内容引用组.front(),&新关系出现::编号);
    const auto* 关系 = std::get_if<新定义关系实例>(&子项->内容);
    if (!关系 || 读取事实取值关系() != 关系->定义) return {};
    const auto 外参 = 读取特征取值外参(*关系);
    if (!外参 || 有效(外参->值->待求单位)) return {};
    const auto* 值 = std::get_if<新类型化表达值>(&外参->值->取值);
    if (!值 || 值->类型 != 外参->类型->节点 || !有效(值->单位)
        || !std::holds_alternative<std::int64_t>(值->准确值)) return {};

    新关系实例树 网{{},组织网.所属语言场景,{{{},新表达用途::陈述,子项->编号}},{*子项}};
    核验关系实例树结构(网);
    return 网;
}

std::optional<新关系实例树> 取原知态成文网(const 新关系实例树& 组织网) {
    if (组织网.内容项组.size() < 3) return {};
    核验关系实例树结构(组织网);
    const auto& 顶层 = 组织网.根.value();
    if (顶层.表达用途 != 新表达用途::陈述) return {};
    const auto 外层 = std::ranges::find(组织网.内容项组,顶层.内容引用,&新关系出现::编号);
    const auto* 理解 = std::get_if<新内容算子>(&外层->内容);
    if (!理解 || 理解->种类 != 新内容算子种类::态度 || 理解->态度种类 != 新态度种类::理解
        || 理解->内容引用组.size() != 1) return {};

    新关系实例树 网{{},组织网.所属语言场景,
        {{{},新表达用途::陈述,理解->内容引用组.front()}},组织网.内容项组};
    std::erase_if(网.内容项组,[&](const auto& 项) { return 项.编号 == 外层->编号; });
    if (!读取认知内嵌类属(网) && !读取认知内嵌关系(网)) return {};
    核验关系实例树结构(网);
    return 网;
}

std::optional<std::string> 成文作用域首选指代(认知依赖& d,稳定编码 语言,指代声明规则 规则,
    std::vector<基础联合节点快照>& 保护) {
    const auto 定义 = d.存在概念.查询指代概念({指代目标范围::单个已登记强类型信息节点,
        {{指代参数角色::目标,指代参数类型::强类型信息节点},{指代参数角色::作用域,指代参数类型::交互作用域}},规则,{}});
    using D = 指代概念查询状态;
    if (定义.状态 == D::资源失败) 资源();
    if (定义.状态 == D::依赖已变化 || 定义.状态 == D::读取漂移) 漂移();
    if (定义.状态 == D::未找到) return {};
    if (定义.状态 != D::已找到 || !定义.信息) throw std::logic_error("scope pronoun definition unavailable");

    const auto 名称 = d.名称.查询指代概念名称(定义.信息->节点);
    using N = 指代名称读取状态;
    if (名称.状态 == N::资源失败) 资源();
    if (名称.状态 == N::依赖已变化 || 名称.状态 == N::读取漂移) 漂移();
    if (名称.状态 == N::未找到) return {};
    if (名称.状态 != N::已读取) throw std::logic_error("scope pronoun names unavailable");
    std::set<std::string> 词面组;
    for (const auto& 项 : 名称.信息组) {
        if (项.词条.语言节点 != 语言 || 项.角色 != 指代名称角色::首选名称) continue;
        const auto 当前 = 读入站名称(d,语言,项.词条.规范化词面);
        const auto 匹配 = std::ranges::find_if(当前.候选组,[&](const auto& 候选) {
            const auto* 指代 = std::get_if<指代名称关系信息>(&候选);
            return 指代 && 指代->节点 == 项.节点 && 指代->概念.节点 == 定义.信息->节点
                && 指代->概念.定义.规则 == 规则 && 指代->角色 == 指代名称角色::首选名称;
        });
        if (匹配 == 当前.候选组.end()) 漂移();
        并保护(保护,当前.完整保护);
        if (当前.候选组.size() == 1) 词面组.insert(项.词条.规范化词面);
    }
    if (词面组.size() != 1) return {};
    return *词面组.begin();
}

std::optional<稳定编码> 读取重述单位词(认知依赖& d,稳定编码 语言,稳定编码 单位) {
    using K = 新语言知识状态;
    const auto 读 = d.语言.选取计量名称(语言,单位);
    if (读.状态 == K::工程未完成 || 读.状态 == K::额度不足) 资源();
    if (读.状态 == K::读取漂移) 漂移();
    if (读.状态 == K::未找到) return {};
    if (读.状态 != K::已完成 || !读.匹配节点)
        throw std::logic_error("official unit name read failed");
    return 读.匹配节点;
}

struct 正式带单位整数词面 final {
    std::string 正文;
    稳定编码 词条;
};

std::optional<正式带单位整数词面> 成文带单位整数(认知依赖& d,稳定编码 语言,稳定编码 单位,
    std::int64_t 整数,std::vector<基础联合节点快照>& 保护) {
    const auto 单位词 = 读取重述单位词(d,语言,单位);
    if (!单位词) return {};
    const auto 词 = d.词.读取词条保护(*单位词);
    using W = 新词条保护状态;
    if (词.状态 == W::资源失败) 资源();
    if (词.状态 == W::前提已变化 || 词.状态 == W::未找到) 漂移();
    if (词.状态 != W::已读取 || !词.信息) throw std::logic_error("official unit word inconsistent");
    并保护(保护,词.完整保护);
    return 正式带单位整数词面{std::to_string(整数)+(d.语言.读取离散数量类型(单位)?"":" ")+词.信息->规范化词面,*单位词};
}

std::optional<新语言范围原文信息> 读取预览认知原引文(
    认知依赖& d,const 新接收统一含义& 原,const 新关系出现& 引文项) {
    using S = 新语言分界工程状态;
    const auto* 引文 = std::get_if<新原始语言材料引用>(&引文项.内容);
    if (!引文 || !原.网.所属语言场景 || 引文项.原文范围组.size() != 1) return {};
    const auto 正文 = d.语言.读取前置来源(原.来源,d.外设);
    const auto 材料 = d.语言.读取认知原始语言材料(
        *引文,*原.网.所属语言场景,d.语言世界,d.外设,d.特征值);
    if (正文.状态 == S::资源失败 || 材料.状态 == S::资源失败) 资源();
    if (正文.状态 == S::前提已变化 || 材料.状态 == S::前提已变化) 漂移();
    if (正文.状态 != S::已完成 || !正文.信息 || 材料.状态 != S::已完成 || !材料.信息) return {};
    const auto& 位置 = 材料.信息->范围.定位;
    const auto& 范围 = 引文项.原文范围组.front();
    if (正文.信息->来源 != 原.来源 || 正文.信息->固定文本材料 != 原.原文材料
        || 材料.信息->固定正文材料 != 原.原文材料 || 材料.信息->根UTF8原文 != 正文.信息->固定UTF8原文
        || 位置.前置来源节点 != 正文.信息->节点 || 位置.语言节点 != 原.语言
        || 位置.所属语言场景 != *原.网.所属语言场景 || 位置.起始标量 < 原.来源.原文起点
        || 位置.结束标量 > 原.来源.原文终点 || 位置.起始标量 >= 位置.结束标量
        || 范围.起始 < 0 || 范围.长度 <= 0
        || 位置.起始标量 != static_cast<std::uint64_t>(范围.起始)
        || 位置.结束标量-位置.起始标量 != static_cast<std::uint64_t>(范围.长度)) return {};
    return 材料.信息;
}

正式模板成文结果 成文认知引文理解(认知依赖& d,const 新关系实例树& 网,
    const 新接收统一含义& 原,const 新关系出现& 原引文项,稳定编码 现实范围,
    std::vector<基础联合节点快照>& 保护,std::stop_token 停止) {
    using M = 表达模式匹配状态;
    using R = 新接收指代调用状态;
    using A = 基础节点组追加状态;
    using C = 新语言知识角色类别;
    using K = 新语言知识角色种类;
    const auto 引文 = 读取预览认知原引文(d,原,原引文项);
    if (!引文) return {M::含义未支持};
    const auto 引用 = std::get<新原始语言材料引用>(原引文项.内容);
    const auto 读模式 = [&] {
        auto 集 = 读取正式陈述模式(d,原.语言,停止,陈述模板用途::认知引文理解成文);
        std::set<稳定编码> 模式组;
        for (const auto& 模式 : 集.视图) 模式组.insert(模式.模式.节点);
        保护正式陈述模式(d,集,模式组,保护,停止);
        if (!集.视图.empty() && 集.完整模式保护.empty())
            throw std::logic_error("cognition quotation mode catalog evidence unavailable");
        并保护(保护,集.完整模式保护);
        return 集;
    };
    const auto 生成集 = 读模式();
    const auto 角色成文 = [&](const 新语言结构含义角色&,const 正式成文角色材料& 材料)
        -> std::optional<std::string> {
        if (const auto* 原文 = std::get_if<新原始语言材料引用>(&材料))
            return *原文 == 引用 ? std::optional{引文->范围UTF8原文} : std::nullopt;
        const auto* 指称 = std::get_if<新表达指称>(&材料);
        const auto* 对端 = 指称 ? std::get_if<新绑定指称>(指称) : nullptr;
        if (!对端 || 对端->类别 != 新指称类别::存在 || 有效(对端->范围概念)) return {};
        if (对端->节点 == 原.受话者)
            return 成文作用域首选指代(d,原.语言,指代声明规则::作用域说话者,保护);
        if (对端->节点 == 原.说话者)
            return 成文作用域首选指代(d,原.语言,指代声明规则::作用域受话者,保护);
        return {};
    };
    auto 成文 = 按正式含义模板成文并回读(网,生成集.视图,角色成文,[&](std::string_view 正文) {
        const auto 角色 = d.语言.读取正式消息角色(原.来源.接收消息节点,新外设消息方向::接收);
        if (角色.状态 == R::资源失败) return 正式含义文本解释结果{M::额度不足};
        if (角色.状态 == R::结构不一致) throw std::logic_error("cognition quotation role evidence invalid");
        if (角色.状态 != R::已完成 || !角色.信息 || !角色.信息->事实
            || 角色.信息->说话者 != 原.说话者 || 角色.信息->受话者 != 原.受话者
            || 角色.信息->消息.正文材料节点 != 原.原文材料)
            return 正式含义文本解释结果{M::前提变化};
        const auto 本次引文 = 读取预览认知原引文(d,原,原引文项);
        if (!本次引文 || 本次引文->范围 != 引文->范围 || 本次引文->范围UTF8原文 != 引文->范围UTF8原文)
            return 正式含义文本解释结果{M::前提变化};
        const auto 读回集 = 读模式();
        bool 多义 = false;
        接收专名读取器 专名(d,现实范围,停止);
        auto 读回 = 解释正式关系实例树文本(正文,读回集.视图,
            [&](const 新语言结构含义角色& 声明,std::optional<std::string_view> 字面,
                std::span<const 新含义原文范围> 范围) -> std::optional<正式强类型角色取材> {
                if (声明.种类 == K::子含义引用) {
                    if (范围.size() == 1 && 字面 == 本次引文->范围UTF8原文)
                        return 正式强类型角色取材{C::子含义,引用};
                    return {};
                }
                return 读取陈述角色(d,原.语言,专名,保护,多义,声明,字面,范围,
                    角色.信息->受话者,角色.信息->说话者);
            },原.网.所属语言场景,nullptr,停止);
        if (读回.状态 != M::已完成) return 读回;
        if (多义 || 读回.候选组.size() != 1) return 正式含义文本解释结果{M::含义未支持};
        const auto& 实际网 = 读回.候选组.front().关系实例树;
        const auto* 根 = 找认知内容项(实际网,实际网.根.value().内容引用);
        const auto* 理解 = 取单内容认知态度(根,新态度种类::理解);
        const auto* 子 = 理解 ? 找认知内容项(实际网,理解->内容引用组.front()) : nullptr;
        const auto* 实际引文 = 取知态原文项(实际网,子,原.说话者);
        if (!实际引文 || 实际引文->原文范围组.size() != 1 || 实际引文->原文范围组.front().长度 <= 0
            || std::get<新原始语言材料引用>(实际引文->内容) != 引用 || 子->所用知识组.size() != 1)
            return 正式含义文本解释结果{M::含义未支持};
        const auto 核角色 = 全局基础数据集.核验只读预期(角色.信息->证据预期);
        if (核角色 == A::资源失败) return 正式含义文本解释结果{M::额度不足};
        if (核角色 == A::预期不符 || 核角色 == A::节点不存在)
            return 正式含义文本解释结果{M::前提变化};
        if (核角色 != A::已完成) throw std::logic_error("cognition quotation role recheck invalid");
        return 读回;
    },停止);
    if (成文.状态 != M::已完成) return 成文;
    const auto 末读 = 读取预览认知原引文(d,原,原引文项);
    if (!末读 || 末读->范围 != 引文->范围 || 末读->范围UTF8原文 != 引文->范围UTF8原文)
        return {M::前提变化};
    return 成文;
}

// 子问引用只从同窗原消息取得。用原关系和原逻辑位置换绑局部变量，不复制内部联接。
std::optional<新关系实例树> 绑定原问投影(const 新关系实例树& 模板,const 新关系实例树& 问,稳定编码 场景) {
    if (!读取投影槽(模板) || 问.根.has_value()==false || 问.根.value().表达用途!=新表达用途::疑问) return {};
    const auto* 根=读取认知内容项(问,问.根.value().内容引用);
    const auto* a=根 ? std::get_if<新内容算子>(&根->内容) : nullptr;
    if (!a || a->态度种类!=新态度种类::询问 || a->确认范围!=新确认范围::填项内容 || a->内容引用组.size()!=1) return {};
    const auto* 子=读取认知内容项(问,a->内容引用组.front());
    const auto* r=子 ? std::get_if<新定义关系实例>(&子->内容) : nullptr;
    if (!r) return {};
    auto 网=模板;
    网.所属语言场景=场景;
    auto 谓词=*r;
    auto 量=std::ranges::find_if(网.内容项组,[](const auto& c){
        const auto* op=std::get_if<新内容算子>(&c.内容);
        return op && op->种类==新内容算子种类::量化;
    });
    auto& op=std::get<新内容算子>(量->内容);
    auto& 声明=std::ranges::find(op.角色组,"变量",&新含义具名角色::名称)->指称;
    auto& v=std::get<新限域变量>(声明);
    for (auto& p:谓词.参数组) {
        if (const auto* x=std::get_if<新疑问代词实例>(&p.取值)) {
            if (有效(v.限域概念) || !有效(x->待求类型概念) || x->询问内容!=根->编号
                || x->类型取材步骤 || 有效(p.待求单位)) return {};
            v.限域概念=x->待求类型概念;
            p.取值=v;
        } else if (!std::holds_alternative<新绑定指称>(p.取值)
            && !std::holds_alternative<新类型化表达值>(p.取值)) return {};
    }
    if (!有效(v.限域概念)) return {};
    std::ranges::find(op.角色组,"限制域",&新含义具名角色::名称)->指称=
        新绑定指称{新指称类别::关系,r->定义,v.限域概念};
    std::ranges::find(网.内容项组,op.内容引用组.front(),&新关系出现::编号)->内容=std::move(谓词);
    核验关系实例树结构(网);
    return 网;
}

正式模板成文结果 成文并独读限定陈述(认知依赖& d,const 新接收统一含义& 原,稳定编码 场景,
    std::vector<基础联合节点快照>& 保护,std::stop_token 停止) {
    using M=表达模式匹配状态;
    const auto 消息=d.外设.读取消息保护(原.来源.接收消息节点);
    if (消息.状态==新外设事实状态::资源失败) 资源();
    if (消息.状态!=新外设事实状态::已完成 || !消息.消息 || 消息.完整保护.empty()) return {M::前提变化};
    const auto& 文=消息.消息->UTF8正文;
    const 新接收认知来源键 键{消息.消息->消息节点,0,标量数(文),{}};
    if (文.empty() || 键!=原.来源) return {M::含义未支持};
    并保护(保护,消息.完整保护);
    const auto 读库=[&] {
        auto 集=读取正式陈述模式(d,原.语言,停止,陈述模板用途::正常陈述,true);
        std::set<稳定编码> 模式;
        for (const auto& v:集.视图) 模式.insert(v.模式.节点);
        保护正式陈述模式(d,集,模式,保护,停止);
        if (!集.视图.empty()) {
            if (集.完整模式保护.empty()) 漂移();
            并保护(保护,集.完整模式保护);
        }
        return 集;
    };
    const auto 出=读库();
    for (const auto& v:出.视图) {
        检查认知停止(停止);
        const auto 目标=绑定原问投影(v.模板,原.网,场景);
        if (!目标) continue;
        表达槽取材 槽;
        for (const auto& k:v.模式.定义.映射组)
            if (k.含义角色局部编号==读取投影槽(v.模板)->局部角色) 槽.emplace(k.槽位字母,文);
        auto 正文=按正式表达模式成文(v.模式,槽);
        if (!正文) continue;
        // 不传生成所选模式或目标网。独立匹配成文后的全部正式投影句式和原问身份。
        const auto 入=读库();
        std::optional<正式含义文本候选> 唯一;
        for (const auto& u:入.视图) {
            const auto 匹配=匹配正式含义模式(*正文,u,false,停止);
            if (匹配.状态!=M::已完成) return {匹配.状态};
            for (const auto& c:匹配.候选组) {
                const auto 字面=绑定正式模式局部角色(u.模式.定义,c.材料);
                if (!字面 || 字面->size()!=1 || 字面->begin()->first!=读取投影槽(u.模板)->局部角色
                    || 字面->begin()->second!=文) continue;
                const auto 读=d.语言.读取正式接收统一含义(键);
                if (读.状态==新语言含义采用状态::资源失败) 资源();
                if (读.状态!=新语言含义采用状态::已采用 || !读.信息 || 读.完整保护.empty()
                    || 读.信息->节点!=原.节点 || 读.信息->来源!=键 || 读.信息->语言!=原.语言
                    || 读.信息->说话者!=原.说话者 || 读.信息->受话者!=原.受话者) return {M::前提变化};
                auto 网=绑定原问投影(u.模板,读.信息->网,场景);
                if (!网 || 唯一) return {M::含义未支持};
                唯一=正式含义文本候选{u.模式.节点,std::move(*网),读.完整保护};
            }
        }
        if (唯一 && 正式含义语义等价(*目标,唯一->关系实例树)) return {M::已完成,std::move(*正文),std::move(唯一)};
    }
    return {M::含义未支持};
}

// 仅在同一批请求、同一保护集合内共用知识快照。生成与正文解释分别独立取一次，
// 不共用原文候选、槽值、语境或解释结果。批末统一核对版本。
struct 同批成文知识 {
    using 组 = std::map<std::pair<稳定编码,陈述模板用途>,正式陈述模式集>;
    组 生成,回读;
};

正式模板成文结果 成文正式结构表达(认知依赖& d,const 新关系实例树& 网,稳定编码 语言,
    const 语言图交互上下文& 交互,陈述模板用途 用途,std::vector<基础联合节点快照>& 保护,std::stop_token 停止,
    const 新接收认知来源键* 原来源 = nullptr, 稳定编码 原采用 = {}, bool 正式答复视角 = false,
    同批成文知识* 批次=nullptr) {
    using M = 表达模式匹配状态;
    using C = 新语言知识角色类别;
    using N = 语言场景转换内部::读取状态;
    const auto 场景 = *网.所属语言场景;
    const bool 事实填项 = 用途 == 陈述模板用途::事实取值填项;
    const bool 内嵌取值 = 用途 == 陈述模板用途::认知内嵌取值;
    const bool 事实陈述 = 用途 == 陈述模板用途::事实准确值陈述;
    const bool 原认知陈述 = 用途 == 陈述模板用途::认知内嵌类属 || 内嵌取值;
    const bool 疑问 = 用途 == 陈述模板用途::类属真值问 || 用途 == 陈述模板用途::类属单选问
        || 事实填项 || 用途 == 陈述模板用途::类属主体填项;
    const bool 普通陈述 = 用途 == 陈述模板用途::正常陈述;
    const bool 有界理解 = 用途 == 陈述模板用途::有界句组理解成文;
    const auto 保护篇章 = [](陈述模板用途 实际用途) {
        return 实际用途 == 陈述模板用途::正常陈述 || 实际用途 == 陈述模板用途::理解成文
            || 实际用途 == 陈述模板用途::有界句组理解成文;
    };
    const bool 按原视角 = 疑问 || 事实陈述 || 原认知陈述 || 普通陈述 || 有界理解;
    同批成文知识 单次;
    auto& 批=批次 ? *批次 : 单次;
    const auto 取模式=[&](同批成文知识::组& 各集,陈述模板用途 类别)->const 正式陈述模式集& {
        const auto key=std::make_pair(语言,类别);
        if(const auto it=各集.find(key);it!=各集.end())return it->second;
        auto& fresh=各集.emplace(key,读取正式陈述模式(d,语言,停止,类别)).first->second;
        std::set<稳定编码> ids;
        for(const auto& x:fresh.视图)ids.insert(x.模式.节点);
        保护正式陈述模式(d,fresh,ids,保护,停止,保护篇章(类别));
        return fresh;
    };
    const auto& 集=取模式(批.生成,用途);
    auto 生成视图 = 集.视图;
    if (有界理解) {
        生成视图.clear();
        for (std::size_t i = 0; i < 集.视图.size(); ++i) {
            const auto& 视图 = 集.视图[i];
            if (视图.有界句组理解 || 集.结构组[i].信息->定义.种类 != 新语言结构信息种类::认知态度)
                生成视图.push_back(视图);
        }
    }
    std::vector<正式成文原模式> 原模式组;
    std::optional<原词取材> 取材;
    const auto 读语境=[&]() -> std::optional<原词取材> {
        if (!原来源 || !普通陈述 || !有效(原采用) || 原来源->接收消息节点!=交互.接收消息M) return {};
        const auto pre=d.语言.读取前置来源(*原来源,d.外设);
        if (pre.状态==新语言分界工程状态::资源失败) 资源();
        if (pre.状态==新语言分界工程状态::前提已变化) 漂移();
        if (!pre.信息 || pre.信息->来源!=*原来源) return {};
        return 核取原词选择(d,*pre.信息,语言,保护);
    };
    if (原来源) {
        取材=读语境();
        for (const auto& 项 : 网.内容项组) {
            if (项.所用知识组.size() != 1) continue;
            const auto 原视图 = std::ranges::find_if(集.视图,[&](const auto& 视图) {
                return 视图.模式.节点 == 项.所用知识组.front();
            });
            if (原视图 == 集.视图.end()) continue;
            const auto 有子模式约束 = std::ranges::any_of(原视图->模式.可执行语法,[](const auto& 规则) {
                return std::holds_alternative<新语法子项模式约束>(规则);
            });
            const auto& 定义 = 集.结构组[static_cast<std::size_t>(原视图 - 集.视图.begin())].信息->定义;
            // 同一含义的不同子句可以采用不同文面。仅将正式原句实际用过的模式交给通用排序，
            // 下方仍须复核接收来源，生成候选仍通过角色、语法及独立含义检查。
            if (疑问 || 原认知陈述 || 原视图->仅子句 || 定义.种类 == 新语言结构信息种类::动作陈述 || 有子模式约束
                || 集.原文描述模式.contains(原视图->模式.节点)
                || 读取内联类属单选(网,项) || 集.直接组成模式.contains(原视图->模式.节点)
                || std::holds_alternative<新篇章组合>(项.内容) || 是普通双子句条件(网,项) || 是限域关系陈述(网,项)
                || 读取条件内联归类(网,项) || 读取条件内联动作(网,项))
                原模式组.push_back({项.编号,原视图->模式.节点});
        }
        if (!原模式组.empty() || 取材) {
            using U = 新语言含义采用状态;
            const auto 原 = d.语言.读取正式接收统一含义(*原来源);
            if (原.状态 == U::资源失败) return {M::额度不足};
            if (原.状态 != U::已采用 || !原.信息 || 原.信息->节点 != 原采用
                || 原.信息->语言 != 语言 || 原.信息->说话者 != 交互.说话者H
                || 原.信息->受话者 != 交互.受话者E) return {M::前提变化};
            for (const auto& 模式 : 原模式组) {
                if (!std::ranges::any_of(原.信息->网.内容项组,[&](const auto& 项) {
                    return 项.所用知识组 == std::vector{模式.模式};
                })) return {M::前提变化};
            }
            并保护(保护,原.完整保护);
        }
    }

    // 现有认知文面按名称关系核验说话者指代。成文取同一语种的正式首选。
    std::set<std::string> 第一人称;
    if (!按原视角) {
        for (const auto& 模式 : 读取原文槽模式(d,语言,停止)) {
            并保护(保护,模式.保护);
            for (const auto& 项 : 模式.文面.定义.组成项组) {
                if (项.种类 != 新语言表达组成种类::固定词面) continue;
                auto 名称 = 读入站名称(d,语言,项.词面);
                if (名称.候选组.size() != 1) continue;
                const auto* 指代 = std::get_if<指代名称关系信息>(&名称.候选组.front());
                if (!指代 || 指代->概念.定义.规则 != 指代声明规则::作用域说话者
                    || 指代->角色 != 指代名称角色::首选名称) continue;
                并保护(保护,名称.完整保护);
                第一人称.insert(项.词面);
            }
        }
    }

    const auto 角色成文 = [&](const 新语言结构含义角色& 声明,
        const 正式成文角色材料& 材料) -> std::optional<std::string> {
        const auto* 指称 = std::get_if<新表达指称>(&材料);
        if (指称 && 声明.允许类别组==std::vector{新语言知识角色类别::正式信息节点}) {
            const auto* 描述=std::get_if<新名称描述指称>(指称);
            if (描述 && !描述->描述内容) return 描述->名称;
        }
        const bool 因果准确值 = 是因果准确值角色(集,声明);
        if (普通陈述 && 声明.允许类别组==std::vector{C::I64标量} && 指称) {
            const auto* v=std::get_if<新类型化表达值>(指称);
            const auto* n=v ? std::get_if<std::int64_t>(&v->准确值) : nullptr;
            if (n && *n>=0 && d.语言.读取离散数量类型(v->单位)==v->类型) {
                auto 文=成文带单位整数(d,语言,v->单位,*n,保护);
                if (!文) return {};
                return 文->正文;
            }
        }
        if ((事实陈述 || 因果准确值) && 声明.参数角色 == 入站角色::特征值) {
            const auto* 值 = 指称 ? std::get_if<新类型化表达值>(指称) : nullptr;
            const auto* 整数 = 值 ? std::get_if<std::int64_t>(&值->准确值) : nullptr;
            if (!整数 || !有效(值->单位)) return {};
            auto 词面 = 成文带单位整数(d,语言,值->单位,*整数,保护);
            return 词面 ? std::optional{std::move(词面->正文)} : std::nullopt;
        }
        const auto* 绑定 = 指称 ? std::get_if<新绑定指称>(指称) : nullptr;
        if (!绑定 || 有效(绑定->范围概念)) return {};
        if (std::ranges::find(声明.允许类别组,C::动作概念) != 声明.允许类别组.end()) {
            if (绑定->类别 != 新指称类别::概念) return {};
            return 成文动作概念名称(d,绑定->节点,语言,保护);
        }
        const bool 任意正式特征类型 = std::ranges::find(声明.允许类别组,C::正式特征类型) != 声明.允许类别组.end();
        const auto 类别 = 绑定->类别 == 新指称类别::存在 ? C::存在
            : 绑定->类别 == 新指称类别::特征类型 ? (任意正式特征类型 ? C::正式特征类型 : C::I64标量特征类型)
            : C::存在概念;
        if (std::ranges::find(声明.允许类别组,类别) == 声明.允许类别组.end()) return {};
        auto 概念 = 绑定->节点;
        if (绑定->类别 == 新指称类别::存在) {
            const bool 组成专名 = 是直接组成角色(集,声明);
            if (有界理解 && 是有界理解主体(集,声明)) {
                if (绑定->节点 != 交互.受话者E) return {};
                return 成文作用域首选指代(d,语言,指代声明规则::作用域说话者,保护);
            }
            if (!组成专名 && 按原视角 && (!(普通陈述 || 有界理解) || 是同窗取材的陈述角色(集,声明))) {
                if (绑定->节点 == 交互.说话者H) {
                    if (auto 词 = 成文作用域首选指代(d,语言,指代声明规则::作用域说话者,保护)) return 词;
                } else if (绑定->节点 == 交互.受话者E) {
                    if (auto 词 = 成文作用域首选指代(d,语言,指代声明规则::作用域受话者,保护)) return 词;
                }
            } else if (!组成专名 && !按原视角 && 绑定->节点 == 交互.受话者E && 第一人称.size() == 1) {
                return *第一人称.begin();
            } else if (!组成专名 && !按原视角 && 绑定->节点 == 交互.说话者H
                && (因果准确值 || 是同窗取材的陈述角色(集,声明))) {
                if (auto 词 = 成文作用域首选指代(d,语言,指代声明规则::作用域受话者,保护)) return 词;
            }
            const auto 身份 = d.存在.读取存在身份保护(绑定->节点);
            if (身份.状态 == 基础结构操作状态::资源失败) 资源();
            if (身份.前提已变化) 漂移();
            if (!身份.信息 || 身份.预期节点组.empty()) return {};
            概念 = 身份.信息->专属存在概念节点;
            并保护(保护,身份.预期节点组);
        } else if ((事实填项 || 内嵌取值 || 事实陈述 || 因果准确值 || 任意正式特征类型)
            && 绑定->类别 == 新指称类别::特征类型) {
            const auto 类型 = d.特征.读取正式特征类型保护(绑定->节点);
            using T = 特征概念规则状态;
            if (类型.状态 == T::资源失败) 资源();
            if (类型.状态 == T::前提已变化) 漂移();
            if (类型.状态 == T::规则不支持 || 类型.状态 == T::值不存在
                || 类型.状态 == T::材料类型不相容) return {};
            if (类型.状态 != T::已完成 || !类型.信息 || 类型.保护.empty())
                throw std::logic_error("formal query generation feature evidence unavailable");
            const auto& 域 = 类型.信息->完整域;
            if (!任意正式特征类型
                && (域.材料类型 != 特征概念材料物理类型::I64标量 || !域.单位 || !有效(*域.单位))) return {};
            并保护(保护,类型.保护);
        } else if (绑定->类别 != 新指称类别::概念) {
            return {};
        }
        if (取材 && 绑定->类别==新指称类别::概念 && 概念==取材->据.概念 && 取材->对应(集,声明))
            return 取材->名;
        const auto 名称组 = 语言场景转换内部::读取概念当前名称完整(概念,语言,
            d.词,d.名称,d.存在概念,d.特征概念);
        if (名称组.状态 == N::工程未完成 || 名称组.状态 == N::额度不足) 资源();
        if (名称组.状态 == N::读取漂移) 漂移();
        if (名称组.状态 == N::内部不一致) throw std::logic_error("generation name material inconsistent");
        if (名称组.状态 != N::已完成 || 名称组.完整普通名称材料组.size() != 1) return {};
        const auto& 材料名 = 名称组.完整普通名称材料组.front();
        const auto 当前 = 读入站名称(d,语言,材料名.词条.规范化词面);
        if (std::ranges::none_of(当前.候选组,[&](const auto& 候选) {
            const auto* 名 = std::get_if<概念名称关系信息>(&候选);
            return 名 && *名 == 材料名.名称关系;
        })) 漂移();
        并保护(保护,当前.完整保护);
        return 材料名.词条.规范化词面;
    };

    return 按正式含义模板成文并回读(网,生成视图,角色成文,[&](std::string_view 正文) {
        const auto 角色 = d.语言.读取正式消息角色(交互.接收消息M,新外设消息方向::接收);
        using R = 新接收指代调用状态;
        if (角色.状态 == R::资源失败) return 正式含义文本解释结果{M::额度不足};
        if (角色.状态 == R::前提已变化 || 角色.状态 == R::引用失效)
            return 正式含义文本解释结果{M::前提变化};
        if (角色.状态 == R::结构不一致) throw std::logic_error("statement round-trip role evidence invalid");
        // 独立回读仍核实际来信的正式角色。回答的语言视角与来信相反，
        // 不写入虚假接收消息来给“我/你”换位。
        if (角色.状态 != R::已完成 || !角色.信息 || !角色.信息->事实
            || 角色.信息->受话者 != (正式答复视角 ? 交互.说话者H : 交互.受话者E)
            || 角色.信息->说话者 != (正式答复视角 ? 交互.受话者E : 交互.说话者H))
            return 正式含义文本解释结果{M::含义未支持};
        接收专名读取器 专名(d,交互.现实范围根,停止);
        const auto 解释 = [&](陈述模板用途 解释用途) {
            const auto& 模式=取模式(批.回读,解释用途);
            if (原认知陈述 && 模式.视图.empty()) return 正式含义文本解释结果{};
            if (有界理解) {
                const auto 外层句号 = 读取外层句号范围(std::string(正文),0);
                if (!外层句号 || !外层句号->empty()) return 正式含义文本解释结果{M::含义未支持};
                const auto 引文模式 = 模式.目录 ? 读取原文槽模式(d,语言,停止,&模式.目录->列表.信息组) : std::vector<已读含义网模式>{};
                if (!匹配原文槽模式(正文,引文模式,停止).empty())
                    return 正式含义文本解释结果{M::含义未支持};
            }
            bool 多义 = false;
            const auto 读取 = [&](const 新语言结构含义角色& 声明,std::optional<std::string_view> 字面,
                std::span<const 新含义原文范围> 范围) {
                if (疑问) {
                    if (auto 本方 = 读取疑问隐含角色(声明,字面,范围,*角色.信息)) return 本方;
                }
                if (取材 && 字面 && 解释用途==陈述模板用途::正常陈述 && 取材->对应(模式,声明)) {
                    const auto 独读=读语境();
                    if (!独读) 漂移();
                    if (auto x=独读->解读(模式,声明,字面,范围)) return x;
                }
                if (是直接组成角色(模式,声明))
                    return 读取陈述角色(d,语言,专名,保护,多义,声明,字面,范围);
                if (!字面 && 范围.empty()) {
                    if (auto x=读取前提隐含提出者(模式,声明,角色.信息->说话者)) return x;
                }
                const bool 同窗角色 = 是同窗取材的陈述角色(模式,声明);
                if (正式答复视角)
                    return 读取陈述角色(d,语言,专名,保护,多义,声明,字面,范围,交互.说话者H,交互.受话者E);
                if (有界理解 && 是有界理解主体(模式,声明)) {
                    const auto 首选 = 成文作用域首选指代(d,语言,指代声明规则::作用域说话者,保护);
                    if (!首选 || 字面 != std::optional<std::string_view>{*首选})
                        return std::optional<正式强类型角色取材>{};
                    return 读取陈述角色(d,语言,专名,保护,多义,声明,字面,范围,角色.信息->受话者);
                }
                if (有界理解) {
                    return 读取陈述角色(d,语言,专名,保护,多义,声明,字面,范围,
                        同窗角色 ? 角色.信息->说话者 : std::nullopt,同窗角色 ? 角色.信息->受话者 : std::nullopt);
                }
                if ((原认知陈述 || 普通陈述) && 解释用途 == 陈述模板用途::正常陈述) {
                    return 读取陈述角色(d,语言,专名,保护,多义,声明,字面,范围,
                        同窗角色 ? 角色.信息->说话者 : std::nullopt,同窗角色 ? 角色.信息->受话者 : std::nullopt);
                }
                if (按原视角) {
                    return 读取陈述角色(d,语言,专名,保护,多义,声明,字面,范围,
                        角色.信息->说话者,角色.信息->受话者);
                }
                return 读取陈述角色(d,语言,专名,保护,多义,声明,字面,范围,角色.信息->受话者,
                    同窗角色 ? 角色.信息->说话者 : std::nullopt);
            };
            正式含义文本解释结果 读回;
            if (解释用途 == 陈述模板用途::类属主体填项) {
                读回 = 解释类属主体填项候选组(d,正文,语言,场景,模式,*角色.信息,停止,0);
                if (读回.状态 == M::已完成 && 读回.候选组.size() == 1) {
                    const auto* 原根 = 读取认知内容项(网,网.根.value().内容引用);
                    const auto* 原叶 = 读取类属主体填项内容(原根,网);
                    auto& 候选 = 读回.候选组.front();
                    auto& 读回网 = 候选.关系实例树;
                    const auto 读回根 = std::ranges::find(读回网.内容项组,
                        读回网.根.value().内容引用,&新关系出现::编号);
                    const auto* 读回叶 = 读取类属主体填项内容(
                        读回根 == 读回网.内容项组.end() ? nullptr : &*读回根,读回网);
                    if (!原根 || 原根->所用知识组 != std::vector{候选.模式}
                        || !原叶 || !读回叶 || 原叶->所用知识组 != 读回叶->所用知识组
                        || 读回叶->原文范围组.size() != 2) return 正式含义文本解释结果{M::含义未支持};
                    读回根->所用知识组 = {候选.模式};
                }
            } else if (解释用途 == 陈述模板用途::事实取值填项 || 解释用途 == 陈述模板用途::认知内嵌取值) {
                读回 = 解释事实取值填项候选组(d,正文,模式,读取,场景,停止,0);
            } else if (解释用途 == 陈述模板用途::事实准确值陈述) {
                读回 = 解释事实准确值陈述候选(d,正文,语言,场景,模式.视图,读取,停止,0);
            } else if (解释用途 == 陈述模板用途::正常陈述 || 解释用途 == 陈述模板用途::理解成文) {
                读回 = 解释普通陈述候选组(d,正文,语言,场景,模式,读取,停止,0);
            } else {
                读回 = 解释正式关系实例树文本(正文,模式.视图,读取,场景,nullptr,停止,0,true);
            }
            if (疑问 && 原来源 && 读回.状态 == M::已完成
                && 读回.候选组.size() == 1) {
                auto& 实际 = 读回.候选组.front();
                auto& 实际网 = 实际.关系实例树;
                const auto* 原根 = 读取认知内容项(网,网.根.value().内容引用);
                const auto 实际根 = std::ranges::find(实际网.内容项组,
                    实际网.根.value().内容引用,&新关系出现::编号);
                if (!原根 || 原根->所用知识组 != std::vector{实际.模式} || 实际根 == 实际网.内容项组.end())
                    return 正式含义文本解释结果{M::含义未支持};
                if (解释用途 == 陈述模板用途::类属单选问) {
                    const auto 叶 = 读取内联类属单选(实际网,*实际根);
                    if (!叶 || (*叶)[0]->原文范围组.size() != 2 || (*叶)[1]->原文范围组.size() != 2
                        || (*叶)[0]->原文范围组.front() != (*叶)[1]->原文范围组.front())
                        return 正式含义文本解释结果{M::含义未支持};
                }
                实际根->所用知识组 = {实际.模式};
            }
            if (有界理解 && 读回.状态 == M::已完成 && 读回.候选组.size() == 1
                && !std::ranges::any_of(模式.视图,[&](const auto& 视图) {
                    return 视图.有界句组理解 && 视图.模式.节点 == 读回.候选组.front().模式;
                })) 读回.状态 = M::含义未支持;
            if (多义 && 读回.状态 == M::已完成) 读回.状态 = M::含义未支持;
            return 读回;
        };
        if (!原认知陈述) return 解释(用途);

        正式含义文本解释结果 唯一解释;
        for (const auto 解释用途 : 普通陈述解释用途组) {
            auto 候选 = 解释(解释用途);
            if (候选.状态 != M::已完成) return 候选;
            if (候选.候选组.empty()) continue;
            if (!唯一解释.候选组.empty() || 候选.候选组.size() != 1)
                return 正式含义文本解释结果{M::含义未支持};
            唯一解释 = std::move(候选);
        }
        return 唯一解释;
    },停止,原模式组);
}

// 只在外层已成立的有序规格或配对项内部取材，不把短语送到整句候选。
void 绑定说明局部角色(认知依赖& d,方法说明材料& out,std::stop_token stop) {
    using R=新语言知识参数角色;
    using M=表达模式匹配状态;
    std::vector<基础联合节点快照> proof;
    const auto all=取来话模式(d,out.范围.语种,true,&proof);
    if(all.状态==新语言知识状态::未找到) return;
    核陈述知识(all.状态);
    bool used=false;
    std::set<稳定编码> ambiguous;
    for(const auto& mode:all.局部短语组) {
        检查认知停止(stop);
        const auto sc=取来话结构(d,mode.结构概念节点);
        核陈述知识(sc.状态);
        if(!sc.信息) throw std::logic_error("local pattern has no structure");
        const auto& def=sc.信息->定义;
        if(!def.参数限定) continue;
        if(def.含义角色组.empty() || !def.含义角色组.front().说明外参)
            throw std::logic_error("missing local relation role");
        const auto [host,slot]=*def.含义角色组.front().说明外参;
        if(!std::ranges::any_of(out.各句,[&](const auto& a){return a.定义==host;})) continue;
        const auto relation=关系概念类{}.读取关系定义(host);
        if(relation.状态==统一关系状态::资源失败) 资源();
        if(relation.状态==统一关系状态::前提已变化) 漂移();
        const auto node=std::ranges::find(relation.闭包,host,&统一关系定义项::身份);
        if(relation.状态!=统一关系状态::已读取 || node==relation.闭包.end() || relation.读据.empty())
            throw std::logic_error("unavailable local host definition");
        const auto& schema=node->定义.角色;
        const auto pos=std::ranges::find(schema,slot,&统一关系角色规格::逻辑位置);
        if(pos==schema.end() || pos->可见性!=统一关系可见性::对外 || slot<0)
            throw std::logic_error("unavailable host argument");
        const auto isRole=[](const auto& x){return x.声明类型=="角色" && x.可见性==统一关系可见性::对外;};
        const auto ordinal=std::ranges::find_if(schema,isRole);
        const bool spec=pos->声明类型=="参数规格";
        const bool result=pos->声明类型=="结果项";
        if(!spec && !result && pos->声明类型!="条件项") continue;
        if(spec && (ordinal==schema.end() || std::ranges::count_if(schema,isRole)!=1)) continue;
        for(auto& row:out.各句) {
            if(row.定义!=host || !std::cmp_less(slot,row.名称.size())) continue;
            const auto& text=row.名称.at(static_cast<std::size_t>(slot));
            const auto matches=匹配正式表达模式(text,mode,true,stop);
            if(matches.状态==M::前提变化) 漂移();
            if(matches.状态==M::额度不足) 资源();
            if(matches.状态==M::停止) 检查认知停止(stop);
            if(matches.状态!=M::已完成) continue;
            for(const auto& match:matches.候选组) {
                const auto bound=绑定正式模式局部角色(mode.定义,match.材料);
                if(!bound) continue;
                方法参数限定 x{mode.节点,*def.参数限定};
                std::map<R,std::uint32_t> positions;
                bool valid=true;
                for(const auto& role:def.含义角色组) {
                    const auto it=bound->find(role.局部编号);
                    if(it==bound->end() || it->second.empty()) {valid=false;break;}
                    if(role.参数角色==R::主体) x.步骤=it->second;
                    else if(role.参数角色==R::目标内容) x.宿主=it->second;
                    else {
                        const auto n=读取明示参数位置(it->second);
                        if(!n) {valid=false;break;}
                        positions.emplace(role.参数角色,*n);
                    }
                }
                if(!valid) continue;
                for(auto role:{R::适用对象,R::参照对象}) if(positions.contains(role)) x.位置.push_back(positions.at(role));
                if(x.位置.size()==2 && x.位置.front()==x.位置.back()) continue;
                if(spec && (x.位置.size()!=1 || 读取明示参数位置(row.名称.at(static_cast<std::size_t>(ordinal->逻辑位置)))!=x.位置.front())) continue;
                if(result && x.定义.投影==参数投影::数量) {
                    const auto type=d.语言.读取共同离散数量类型();
                    if(!type) continue;
                    const auto info=d.特征概念.读取特征概念定义保护(*type);
                    if(info.状态==基础结构操作状态::资源失败) 资源();
                    if(info.前提已变化) 漂移();
                    if(!info.信息 || info.预期节点组.empty() || info.信息->类型根!=*type)
                        throw std::logic_error("local quantity type unavailable");
                    并保护(out.保护,info.预期节点组);
                    x.结果类型=*type;
                }
                if(row.限定) { row.限定.reset(); ambiguous.insert(row.含义); continue; }
                if(ambiguous.contains(row.含义)) continue;
                row.限定=std::move(x);
                并保护(out.保护,sc.完整保护);
                并保护(out.保护,relation.读据);
                used=true;
            }
        }
    }
    if(used) 并保护(out.保护,proof);
}

// 只在同一说明来源内解释形式参数。成员归属、序号唯一性及配对绑定归方法所有者。
void 读取方法说明取值(认知依赖& d,方法说明材料& out,std::stop_token stop) {
    using M=表达模式匹配状态;
    const auto language=out.范围.语种;
    绑定说明局部角色(d,out,stop);
    接收专名读取器 names(d,{},stop);
    std::optional<正式陈述模式集> modes;
    std::set<稳定编码> used;
    for (auto& row:out.各句) {
        检查认知停止(stop);
        bool ambiguous=false;
        if(row.编号=="B069-1" && row.名称.size()==3) {
            const auto pos=读取明示参数位置(row.名称[1]);
            if(!pos) continue;
            if(row.限定) {
                const auto root=d.存在概念.读取存在根概念保护();
                if(root.状态==正式概念读取状态::前提已变化) 漂移();
                if(root.状态==正式概念读取状态::依赖未就绪) 资源();
                if(root.状态!=正式概念读取状态::已读取 || !root.信息 || root.完整保护组.empty())
                    throw std::logic_error("group parameter requires a formal existence range");
                并保护(out.保护,root.完整保护组);
                row.参数=新方法有序参数规格{*pos,新方法参数信息类型::存在,root.信息->节点,{},0};
                continue;
            }
            新语言结构含义角色 role;
            role.种类=新语言知识角色种类::概念引用;
            role.允许类别组={新语言知识角色类别::存在概念};
            const 新含义原文范围 span{0,static_cast<std::int64_t>(标量数(row.名称[2]))};
            const auto material=读取陈述角色(d,language,names,out.保护,ambiguous,role,row.名称[2],std::span{&span,1});
            const auto* ref=material ? std::get_if<新绑定指称>(&material->材料) : nullptr;
            if(!ambiguous && ref && ref->类别==新指称类别::概念)
                row.参数=新方法有序参数规格{*pos,新方法参数信息类型::存在,ref->节点,{},0};
            continue;
        }
        if(row.限定) continue;
        if((row.编号!="B070-2" && row.编号!="B070-3") || row.名称.size()!=2) continue;
        if(!modes) modes.emplace(读取正式陈述模式(d,language,stop,陈述模板用途::适用对象取值));
        const 正式文本角色读取 read=[&](const auto& role,auto text,auto span) {
            return 读取陈述角色(d,language,names,out.保护,ambiguous,role,text,span);
        };
        std::vector<有序对象取值候选> options;
        const auto parsed=解释事实准确值陈述候选(d,row.名称[1],language,out.范围.场景,modes->视图,read,stop,0,&options);
        if(parsed.状态==M::前提变化) 漂移();
        if(parsed.状态==M::额度不足) 资源();
        if(parsed.状态==M::停止) 检查认知停止(stop);
        if(parsed.状态!=M::已完成 || ambiguous || options.size()!=1) continue;
        const auto& x=options.front();
        used.insert(x.模式);
        并保护(out.保护,x.保护);
        auto fill=[&](auto& item) {
            item.参数序号=x.位置;
            item.特征类型概念节点=x.类型;
            item.精确数值域=特征概念I64闭区间{x.值,x.值};
        };
        if(row.编号=="B070-2") fill(row.条件.emplace());
        else fill(row.结果.emplace());
    }
    if(!used.empty()) 保护正式陈述模式(d,*modes,used,out.保护,stop);
}
} // namespace

方法说明材料 接收需求认知服务::读取关系说明(const 新接收认知来源键& key,
    稳定编码 U,std::stop_token stop) const {
    auto& d=实现_->依赖;
    try {
        const auto r=d.语言.读取正式接收统一含义(key);
        if (r.状态==新语言含义采用状态::资源失败) 资源();
        if (r.状态!=新语言含义采用状态::已采用 || !r.信息 || r.信息->节点!=U || r.信息->来源!=key) 漂移();
        方法说明材料 out;
        读取同窗描述候选(d,*r.信息,stop,&out);
        if (!std::ranges::any_of(out.各句,[&](const auto& x){return x.含义==U;})) return {};
        读取方法说明取值(d,out,stop);
        return out;
    } catch (const 推进中断& e) {
        if (e.状态==阶段::资源延后) throw std::bad_alloc{};
        if (e.状态==阶段::停止未完成) return {};
        throw 基础节点组追加状态::预期不符;
    }
}

namespace {
正式模板成文结果 成文并独读认知引文(认知依赖 d,const 新关系实例树& 网,稳定编码 语言,
    const 新接收认知来源键& 来源,稳定编码 场景,const std::optional<新原始语言材料引用>& 分界范围,
    std::vector<基础联合节点快照>& 保护,std::stop_token 停止,const 新当次认知依据* 所引=nullptr,
    const 来话模式库* 同语种=nullptr) {
    using S=新语言分界工程状态;
    检查认知停止(停止);
    std::optional<来话模式库> 局部;
    if (!同语种 || !同语种->可复用 || !同语种->保护 || 同语种->保护->empty()
        || !核来话保护(全局基础数据集.核验联合节点预期(*同语种->保护))) {
        局部.emplace(取本次句型(d,语言,停止,新语言结构目的细目::陈述,新语言结构信息种类::认知态度));
        同语种=&*局部;
    }
    const auto& 目录=*同语种;
    治理分段计时::记(L"认知取句型",局部 ? 1 : 0);
    d.来话=nullptr;
    d.本次语种=语言;
    d.本次句型=&目录;
    const auto 正式知识 = 读取原文槽模式(d,语言,停止);
    治理分段计时::记(L"认知原文槽模式");
    std::vector<正式含义模式视图> 模式组;
    for (const auto& 模式 : 正式知识) {
        模式组.push_back({模式.文面,模式.模板,模式.角色声明});
        并保护(保护,模式.保护);
    }
    治理分段计时::记(L"认知成文组装");
    const auto 角色成文 = [&](const 新语言结构含义角色& 声明,
        const 正式成文角色材料& 材料) -> std::optional<std::string> {
        if (声明.种类 != 新语言知识角色种类::子含义引用) return {};
        const auto* 引文 = std::get_if<新原始语言材料引用>(&材料);
        if (!引文) return {};
        const auto 原文 = d.语言.读取认知原始语言材料(*引文,场景,d.语言世界,d.外设,d.特征值);
        if (原文.状态 == S::资源失败) 资源();
        if (原文.状态 == S::前提已变化) 漂移();
        if (原文.状态 != S::已完成 || !原文.信息) return {};
        return 原文.信息->范围UTF8原文;
    };
    return 按正式含义模板成文并回读(网,模式组,角色成文,[&](std::string_view 正文) {
    治理分段计时::记(L"认知正文生成");
        // 只复用仍有效的知识。回读从实际正文重新匹配，独立核原消息、角色和引文。
        if (!目录.保护 || 目录.保护->empty()
            || !核来话保护(全局基础数据集.核验联合节点预期(*目录.保护))) 漂移();
        return 独立回读认知正文(d,语言,来源,场景,分界范围,模式组,保护,正文,停止,所引);
    },停止);
}
}

新语言分界调用结果<新当次认知依据> 接收需求认知服务::读取交往认知(稳定编码 消息,稳定编码 语言) const {
    using S=新语言分界工程状态;
    using A=新语言含义采用状态;
    接收需求认知观察 o;
    bool 完整尝试=false;
    {
        std::lock_guard 锁(实现_->锁);
        const auto i=实现_->进度.find(消息);
        if (i==实现_->进度.end()) return {S::未找到};
        o=i->second.观察;
        完整尝试=i->second.见证 && i->second.见证->完整();
    }
    if (!来话会话仍活跃(消息) || o.M!=消息 || o.文件来文 || o.D || !o.被动解释来源
        || o.待取用场景答复 || o.待交接请求 || o.分界答复) return {S::未支持};
    auto& d=实现_->依赖;
    const auto& k=*o.被动解释来源;
    const auto pre=d.语言.读取前置来源(k,d.外设);
    if (!pre.信息) return {pre.状态};
    if (k.接收消息节点!=消息 || k.原文起点 || k.原文终点!=标量数(pre.信息->固定UTF8原文)
        || pre.信息->来源!=k || !有效(语言)) return {S::前提已变化};
    const auto F=pre.信息->节点;
    if (o.U && (o.阶段==阶段::已保存场景信息 || o.阶段==阶段::已读回认知主张)) {
        const auto 是原陈述=[&](const auto& r) {
            if (r.状态==A::资源失败) 资源();
            if (r.状态==A::前提已变化) 漂移();
            return (r.状态==A::已采用 || r.状态==A::精确重复) && r.信息
                && r.信息->节点==o.U && r.信息->来源==k && r.信息->网.根
                && r.信息->网.根->表达用途==新表达用途::陈述;
        };
        try {
            if (是原陈述(d.语言.读取接收身份含义(k)) || 是原陈述(d.语言.读取接收认知主张(k))
                || 是原陈述(d.语言.读取正式接收统一含义(k)))
                return {S::已完成,新当次认知依据{F,*o.U,0,k.原文终点,新态度种类::理解,false}};
        } catch(const 推进中断& e) {
            return {e.状态==阶段::资源延后 ? S::资源失败 : S::前提已变化};
        }
    }
    if (o.阶段!=阶段::语言解释待完善 || o.U) return {S::未支持};
    if (o.已核缺名 && o.已核缺名->前置来源==F) {
        const auto seq=d.语言.读取部分词序(F,o.已核缺名->依据);
        if (!seq.信息) return {seq.状态};
        const auto& 词段=seq.信息->序.词段组;
        const auto 项=std::ranges::find_if(词段,[&](const auto& p) {
            return p.词条 && p.起始标量==o.已核缺名->起始 && p.结束标量==o.已核缺名->结束;
        });
        if (项==词段.end()) return {S::前提已变化};
        const auto 名称=d.名称.读取词条名称候选保护(*项->词条);
        if (名称.状态==概念名称关系查询状态::资源失败) return {S::资源失败};
        if (名称.状态!=概念名称关系查询状态::未找到) return {S::前提已变化};
        return {S::已完成,*o.已核缺名};
    }
    if (o.待学句式 && 完整尝试 && o.待学句式->阶段==F)
        return {S::已完成,新当次认知依据{F,F,0,k.原文终点,新态度种类::理解,true}};
    return {S::未支持};
}

新语言分界调用结果<std::string> 接收需求认知服务::成文交往认知(const 正式表达需求& e,std::stop_token 停止) const {
    using S=新语言分界工程状态;
    const auto* c=std::get_if<正式表达认知反馈>(&e.表达对象);
    if (!c || e.表达用途!=新表达用途::陈述) return {S::未支持};
    auto& d=实现_->依赖;
    const auto 语言=e.成文参数.语言节点;
    const auto& a=c->认知;
    治理分段计时::记(L"认知成文进入");
    const auto 初读=读取交往认知(c->原消息,语言);
    if (!初读.信息) return {初读.状态};
    if (*初读.信息!=a) return {S::前提已变化};
    治理分段计时::记(L"认知依据初读");
    const auto r=d.语言.读取正式消息角色(c->原消息,新外设消息方向::接收);
    if (r.状态==新接收指代调用状态::资源失败) return {S::资源失败};
    if (!r.信息 || r.信息->事实!=c->原角色 || r.信息->受话者!=e.说话者.节点
        || r.信息->说话者!=e.受话者.节点) return {S::前提已变化};
    const 新接收认知来源键 原{c->原消息,0,标量数(r.信息->消息.UTF8正文),{}};
    auto k=原;
    k.原文起点=a.起始;
    k.原文终点=a.结束;
    const auto 范围=d.语言世界.建立或取得接收原文范围(d.语言,k,a.前置来源,语言);
    if (!范围.信息) return {范围.状态};
    治理分段计时::记(L"认知原文范围");
    const auto 场景=范围.信息->定位.所属语言场景;
    const 新原始语言材料引用 引文{范围.信息->节点};
    auto 网=按正式态度取材(d.语言,场景,e.说话者.节点,a.态度,a.否定,
        {新语言知识角色类别::子含义,引文});
    if (!网.信息) return {网.状态};
    治理分段计时::记(L"认知正式态度");
    try {
        std::vector<基础联合节点快照> 保护;
        // 在交接锁内只复制不可变知识引用，锁外核对语种成员与各结构的完整保护。
        std::shared_ptr<const 来话模式库> 已读;
        {
            std::lock_guard 锁(实现_->锁);
            const auto i=实现_->来话库.find(语言);
            if(i!=实现_->来话库.end()) 已读=i->second;
        }
        治理分段计时::记(L"认知目录定位");
        auto 文=成文并独读认知引文(d,*网.信息,语言,原,场景,引文,保护,停止,&a,已读.get());
        using M=表达模式匹配状态;
    治理分段计时::记(L"认知成文回读");
        if (文.状态==M::额度不足) return {S::资源失败};
        if (文.状态==M::前提变化) return {S::前提已变化};
        if (文.状态!=M::已完成 || !文.独立回读 || 文.正文.empty()) return {S::未支持};
        并保护(保护,文.独立回读->关系读据);
        const auto 末读=读取交往认知(c->原消息,语言);
        if (!末读.信息) return {末读.状态};
        if (*末读.信息!=a || 停止.stop_requested()) return {S::前提已变化};
    治理分段计时::记(L"认知依据末读");
        const auto 核=全局基础数据集.核验联合节点预期(保护);
        if (核==基础节点组追加状态::资源失败) return {S::资源失败};
        if (核!=基础节点组追加状态::已完成) return {S::前提已变化};
        return {S::已完成,std::move(文.正文)};
    } catch(const 推进中断& x) {
        return {x.状态==阶段::资源延后 ? S::资源失败 : S::前提已变化};
    }
}

新语言分界调用结果<std::string> 接收需求认知服务::从正式接收信息成文(
    const 新接收认知来源键& 来源, const 语言图交互上下文& 交互, std::stop_token 停止,
    std::optional<新理解预览独立读回证据>* 独读证据,const 新_方法类* 方法,
    std::vector<新理解预览独立读回证据>* 逐句) const {
    if(逐句)逐句->clear();
    using S = 新语言分界工程状态;
    using A = 基础节点组追加状态;
    if (独读证据) 独读证据->reset();
    if (来源.接收消息节点 != 交互.接收消息M || !有效(交互.说话者H) || !有效(交互.受话者E))
        return {};
    auto& d = 实现_->依赖;
    try {
        检查认知停止(停止);
        std::optional<新前置语言输入定位> 定位;
        {
            std::lock_guard 锁(实现_->锁);
            const auto 进度 = 实现_->进度.find(来源.接收消息节点);
            if (进度 != 实现_->进度.end()) 定位 = 进度->second.定位;
        }
        if (定位 && 定位->来源 != 来源) return {S::输入拒绝};
        if (方法) {
            std::vector<基础联合节点快照> 依据;
            for(const auto& head:方法->读取待完善方法(交互.受话者E,&依据)) {
                if(!std::ranges::any_of(head.各句,[&](const auto& r){return r.消息==来源.接收消息节点;})) continue;
                if(head.范围.说明者!=交互.说话者H) return {S::输入拒绝};
                std::set<std::pair<稳定编码,std::vector<稳定编码>>> done;
                std::string text;
                std::vector<新理解预览独立读回证据> results;
                同批成文知识 知识;
                for(const auto& r:head.各句) {
                    检查认知停止(停止);
                    const auto src=d.外设.读取消息保护(r.消息);
                    if(src.状态==新外设事实状态::资源失败) 资源();
                    if(src.状态!=新外设事实状态::已完成||!src.消息||src.消息->窗口节点!=head.范围.窗口
                        ||src.消息->场景节点!=head.范围.场景||src.完整保护.empty()) 漂移();
                    const 新接收认知来源键 k{r.消息,0,标量数(src.消息->UTF8正文),{}};
                    if(r.消息==来源.接收消息节点&&k!=来源)return {S::输入拒绝};
                    const auto u=d.语言.读取正式接收统一含义(k);
                    if(u.状态==新语言含义采用状态::资源失败) 资源();
                    if(u.状态!=新语言含义采用状态::已采用||!u.信息||u.信息->节点!=r.含义||u.完整保护.empty()
                        ||u.信息->来源!=k||u.信息->语言!=head.范围.语种||u.信息->说话者!=交互.说话者H
                        ||u.信息->受话者!=交互.受话者E||u.信息->原文材料!=src.消息->正文材料节点) 漂移();
                    并保护(依据,src.完整保护);
                    并保护(依据,u.完整保护);
                    // 原来话仅限定作用域和来源，组装的定义及全部角色均由方法实际边独读。
                    auto tree=u.信息->网;
                    if(!tree.所属语言场景||tree.内容项组.size()!=1||!是纯名称关系陈述(tree.内容项组.front()))
                        return {S::未支持};
                    auto& item=tree.内容项组.front();
                    新定义关系实例 binding{r.定义,{}};
                    for(std::size_t i=0;i<r.名称.size();++i)
                        binding.参数组.push_back({static_cast<std::int64_t>(i),新名称描述指称{r.名称[i],{}},{}});
                    if(binding!=std::get<新定义关系实例>(item.内容)||item.所用知识组.empty()) 漂移();
                    if(!done.emplace(r.定义,r.绑定).second)continue;
                    item.内容=binding;
                    auto ctx=交互;
                    ctx.接收消息M=r.消息;
                    auto out=成文正式结构表达(d,tree,u.信息->语言,ctx,陈述模板用途::正常陈述,依据,停止,&k,r.含义,false,&知识);
                    using T=表达模式匹配状态;
                    if(out.状态==T::额度不足)资源();
                    if(out.状态==T::前提变化)漂移();
                    检查认知停止(停止);
                    if(out.状态!=T::已完成||!out.独立回读)return {S::未支持};
                    auto& actual=out.独立回读->关系实例树;
                    if(actual.内容项组.size()!=1||!是纯名称关系陈述(actual.内容项组.front())
                        ||std::get<新定义关系实例>(actual.内容项组.front().内容)!=binding)return {S::未支持};
                    并保护(依据,out.独立回读->关系读据);
                    if(!text.empty())text+='\n';
                    text+=out.正文;
                    results.push_back({k,r.含义,u.信息->原文材料,交互.说话者H,交互.受话者E,
                        item.所用知识组.front(),out.独立回读->模式,std::move(actual)});
                }
                const auto ok=全局基础数据集.核验联合节点预期(依据);
                if(ok==A::资源失败)资源();
                if(ok!=A::已完成)漂移();
                if(逐句)*逐句=std::move(results);
                return {S::已完成,std::move(text)};
            }
        }
        std::optional<新原始语言材料引用> 分界范围;
        if (定位 && 定位->正式原文范围) 分界范围 = 新原始语言材料引用{*定位->正式原文范围};
        const auto 组织 = 组织实际认知表达(交互.受话者E, 来源, 分界范围,
            d.语言, d.语言世界, d.外设, d.特征值);
        if (组织.状态 != S::已完成) return {组织.状态};
        if (!组织.信息 || !组织.信息->关系实例树.所属语言场景)
            throw std::logic_error("cognition organized meaning unavailable");
        const auto& 网 = 组织.信息->关系实例树;
        const auto 语言 = 组织.信息->语言;
        const auto 场景 = *网.所属语言场景;
        std::vector<基础联合节点快照> 保护;
        std::optional<新接收统一含义> 原可独读内容;
        const 新关系出现* 原引文项 = nullptr;
        bool 原中性句组 = false;
        稳定编码 原全文模式{};
        const auto 找组织项 = [&](std::int64_t 编号) {
            return std::ranges::find(网.内容项组,编号,&新关系出现::编号);
        };
        const auto 理解根 = 找组织项(网.根.value().内容引用);
        const auto* 态度 = 理解根 == 网.内容项组.end() ? nullptr : std::get_if<新内容算子>(&理解根->内容);
        if (态度 && 态度->态度种类 == 新态度种类::理解 && 态度->内容引用组.size() == 1) {
            const auto 子 = 找组织项(态度->内容引用组.front());
            const auto* 篇章 = 子 == 网.内容项组.end() ? nullptr : std::get_if<新篇章组合>(&子->内容);
            const auto 是单动作主张 = [&](const 新关系出现& 项) {
                if (项.所用知识组.size() != 1) return false;
                const auto* 否定 = std::get_if<新内容算子>(&项.内容);
                const auto* 动作项 = &项;
                if (否定 && 否定->种类 == 新内容算子种类::否定 && 否定->内容引用组.size() == 1)
                    动作项 = 读取认知内容项(网,否定->内容引用组.front());
                const auto* 事件 = 动作项 ? std::get_if<新事件含义单元>(&动作项->内容) : nullptr;
                return 事件 && 事件->动作发生 && !事件->状态变化 && !事件->关联主张
                    && (!否定 || 事件->动作发生->方式 == 新动作表达方式::完成);
            };
            const bool 含单动作 = 子 != 网.内容项组.end() && (是单动作主张(*子)
                || (是普通双子句篇章(网,*子) && std::ranges::any_of(网.内容项组,是单动作主张)));
            const bool 含状态变化 = 子 != 网.内容项组.end() && (读取未限定状态变化(*子)
                || (是普通双子句篇章(网,*子) && std::ranges::any_of(网.内容项组,读取未限定状态变化)));
            const bool 含共享动作 = 子 != 网.内容项组.end() && (篇章 || 是双分支条件算子(*子))
                && std::ranges::any_of(网.内容项组,[&](const auto& 项) {
                return 读取内联共享主体动作(网,项).has_value();
            });
            const bool 双子句条件 = 子 != 网.内容项组.end() && 是普通双子句条件(网,*子);
            const bool 条件内联 = 子 != 网.内容项组.end() && (读取条件内联归类(网,*子) || 读取条件内联动作(网,*子));
            const auto* 组成叶 = 子 == 网.内容项组.end() ? nullptr : 读取单叶关系陈述(网,*子);
            const bool 直接组成 = 组成叶
                && 读取二元存在关系外参(std::get<新定义关系实例>(组成叶->内容)).has_value();
            if ((篇章 || 含状态变化 || 含共享动作 || 含单动作 || 双子句条件 || 条件内联 || 直接组成
                || (子 != 网.内容项组.end() && (是限域关系陈述(网,*子) || 是纯名称关系陈述(*子))))
                && 子->所用知识组.size() == 1) {
                const auto 模式 = d.语言.获取表达模式(子->所用知识组.front(),d.词);
                核陈述知识(模式.状态);
                if (!模式.信息 || 模式.信息->语言节点 != 语言) throw std::logic_error("source sentence group mode unavailable");
                const auto 结构 = d.语言.获取结构概念(模式.信息->结构概念节点);
                核陈述知识(结构.状态);
                if (!结构.信息) throw std::logic_error("source sentence group structure unavailable");
                using W = 新句号闭合句组文面;
                原中性句组 = 篇章 && 篇章->种类 == 新篇章组合种类::文本顺序
                    && 识别正式句号闭合句组(*模式.信息,结构.信息->定义) == W::全文;
                // 同一次理解预览只核原消息、正式含义和所用模式，不按篇章内容筛选读回证据。
                using U = 新语言含义采用状态;
                auto 初读 = d.语言.读取正式接收统一含义(来源);
                if (初读.状态 == U::资源失败) return {S::资源失败};
                if (初读.状态 != U::已采用 || !初读.信息 || 初读.信息->节点 != 组织.信息->认知依据
                    || 初读.信息->来源 != 来源 || 初读.信息->语言 != 语言 || 初读.信息->说话者 != 交互.说话者H
                    || 初读.信息->受话者 != 交互.受话者E
                    || 初读.信息->网.所属语言场景 != 场景) return {S::前提已变化};
                const auto& 原网 = 初读.信息->网;
                const auto 原根 = std::ranges::find(原网.内容项组,原网.根.value().内容引用,&新关系出现::编号);
                if (原根 == 原网.内容项组.end() || 原根->所用知识组 != 子->所用知识组)
                    return {S::前提已变化};
                并保护(保护,模式.完整保护);
                并保护(保护,结构.完整保护);
                并保护(保护,初读.完整保护);
                原全文模式 = 模式.信息->节点;
                原可独读内容 = std::move(初读.信息);
            } else if (交互.说话者H != 交互.受话者E && 子 != 网.内容项组.end()
                && 取知态原文项(网,&*子,交互.说话者H)) {
                using U = 新语言含义采用状态;
                auto 初读 = d.语言.读取正式接收统一含义(来源);
                if (初读.状态 == U::资源失败) return {S::资源失败};
                if (初读.状态 != U::已采用 || !初读.信息 || 初读.信息->节点 != 组织.信息->认知依据
                    || 初读.信息->语言 != 语言 || 初读.信息->来源 != 来源
                    || 初读.信息->说话者 != 交互.说话者H || 初读.信息->受话者 != 交互.受话者E
                    || 初读.信息->网.所属语言场景 != 场景) return {S::前提已变化};
                并保护(保护,初读.完整保护);
                原可独读内容 = std::move(初读.信息);
                const auto& 原网 = 原可独读内容->网;
                const auto* 原根 = 找认知内容项(原网,原网.根.value().内容引用);
                原引文项 = 取知态原文项(原网,原根,交互.说话者H);
                if (!原引文项 || 原根->所用知识组.size() != 1) return {S::前提已变化};
                原全文模式 = 原根->所用知识组.front();
            }
        }
        const bool 有结构陈述 = std::ranges::any_of(网.内容项组,[&](const auto& 项) {
            if (是限域关系陈述(网,项)) return true;
            if (std::holds_alternative<新篇章组合>(项.内容) || 读取未限定状态变化(项)) return true;
            const auto* 关系 = std::get_if<新定义关系实例>(&项.内容);
            if (关系 && (读取二元存在关系外参(*关系) || 是纯名称关系陈述(项))) return true;
            const auto* 事件 = std::get_if<新事件含义单元>(&项.内容);
            if (事件 && 事件->动作发生) return true;
            const auto* 单元 = std::get_if<新静态含义单元>(&项.内容);
            return 单元 && std::holds_alternative<新概念归属谓项>(单元->谓项);
        });
        const auto 疑问 = 取原疑问成文材料(网,交互);
        正式模板成文结果 成文;
        if (原中性句组) {
            成文 = 成文正式结构表达(d,网,语言,交互,陈述模板用途::有界句组理解成文,保护,停止,
                &来源,组织.信息->认知依据);
        } else if (原引文项) {
            成文 = 成文认知引文理解(d,网,*原可独读内容,*原引文项,交互.现实范围根,保护,停止);
        } else if (疑问) {
            // 同源复述只取正式原问的知识身份。词面仍由匹配到的知识与当次参数生成。
            {
                using U = 新语言含义采用状态;
                auto 初读 = d.语言.读取正式接收统一含义(来源);
                if (初读.状态 == U::资源失败) return {S::资源失败};
                if (初读.状态 != U::已采用 || !初读.信息 || 初读.信息->节点 != 组织.信息->认知依据
                    || 初读.信息->来源 != 来源 || 初读.信息->网.所属语言场景 != 场景
                    || 初读.信息->语言 != 语言 || 初读.信息->说话者 != 交互.说话者H
                    || 初读.信息->受话者 != 交互.受话者E) return {S::前提已变化};
                const auto& 原网 = 初读.信息->网;
                const auto* 原根 = 读取认知内容项(原网,原网.根.value().内容引用);
                const auto* 成文根 = 读取认知内容项(疑问->网,疑问->网.根.value().内容引用);
                if (!原根 || !成文根 || 原根->所用知识组.size() != 1
                    || 原根->所用知识组 != 成文根->所用知识组 || !正式含义语义等价(原网,疑问->网))
                    return {S::前提已变化};
                if (疑问->用途 == 陈述模板用途::类属主体填项) {
                    const auto* 原叶 = 读取类属主体填项内容(原根,原网);
                    const auto* 成文叶 = 读取类属主体填项内容(成文根,疑问->网);
                    if (!原叶 || !成文叶 || 原叶->所用知识组 != 成文叶->所用知识组)
                        return {S::前提已变化};
                } else if (疑问->用途 == 陈述模板用途::类属单选问 && !读取内联类属单选(原网,*原根)) {
                    return {S::前提已变化};
                }
                并保护(保护,初读.完整保护);
                原全文模式 = 原根->所用知识组.front();
                原可独读内容 = std::move(初读.信息);
            }
            成文 = 成文正式结构表达(d,疑问->网,语言,交互,疑问->用途,保护,停止,&来源,
                组织.信息->认知依据);
        } else if (const auto 事实陈述 = 取原准确值陈述成文网(网)) {
            成文 = 成文正式结构表达(d,*事实陈述,语言,交互,陈述模板用途::事实准确值陈述,保护,停止);
        } else if (const auto 认知陈述 = 取原知态成文网(网)) {
            if (独读证据) {
                using U = 新语言含义采用状态;
                auto 初读 = d.语言.读取正式接收统一含义(来源);
                if (初读.状态 == U::资源失败) return {S::资源失败};
                if (初读.状态 != U::已采用 || !初读.信息 || 初读.信息->节点 != 组织.信息->认知依据
                    || 初读.信息->来源 != 来源 || 初读.信息->语言 != 语言
                    || 初读.信息->说话者 != 交互.说话者H || 初读.信息->受话者 != 交互.受话者E
                    || 初读.信息->网.所属语言场景 != 场景) return {S::前提已变化};
                const auto& 原网 = 初读.信息->网;
                const auto* 原根 = 读取认知内容项(原网,原网.根.value().内容引用);
                const auto* 成文根 = 读取认知内容项(*认知陈述,认知陈述->根.value().内容引用);
                if (!原根 || !成文根 || 原根->所用知识组.size() != 1 || !有效(原根->所用知识组.front())
                    || 原根->所用知识组 != 成文根->所用知识组 || !正式含义语义等价(原网,*认知陈述))
                    return {S::前提已变化};
                并保护(保护,初读.完整保护);
                原全文模式 = 原根->所用知识组.front();
                原可独读内容 = std::move(初读.信息);
            }
            const auto 用途 = 读取认知内嵌关系(*认知陈述)
                ? 陈述模板用途::认知内嵌取值 : 陈述模板用途::认知内嵌类属;
            成文 = 成文正式结构表达(d,*认知陈述,语言,交互,用途,保护,停止,
                &来源,组织.信息->认知依据);
        } else if (有结构陈述) {
            成文 = 成文正式结构表达(d,网,语言,交互,陈述模板用途::理解成文,保护,停止,
                &来源,组织.信息->认知依据);
        } else {
            成文 = 成文并独读认知引文(d,网,语言,来源,场景,分界范围,保护,停止);
        }
        using M = 表达模式匹配状态;
        if (成文.状态 == M::停止) 检查认知停止(停止);
        if (成文.状态 == M::额度不足) return {S::资源失败};
        if (成文.状态 == M::前提变化) return {S::前提已变化};
        if (成文.独立回读) 并保护(保护,成文.独立回读->关系读据);
        // 成文期间原认知结果可能变化。这是业务前提复核，独立语义证据来自实际正文。
        const auto 当前组织 = 组织实际认知表达(交互.受话者E,来源,分界范围,
            d.语言,d.语言世界,d.外设,d.特征值);
        if (当前组织.状态 != S::已完成) return {当前组织.状态};
        if (!当前组织.信息) throw std::logic_error("cognition source recheck missing");
        if (当前组织.信息->接收消息 != 组织.信息->接收消息
            || 当前组织.信息->认知依据 != 组织.信息->认知依据
            || 当前组织.信息->关系实例树 != 网) return {S::前提已变化};
        if (原可独读内容) {
            using U = 新语言含义采用状态;
            using R = 新接收指代调用状态;
            const auto 末读 = d.语言.读取正式接收统一含义(来源);
            if (末读.状态 == U::资源失败) return {S::资源失败};
            if (末读.状态 != U::已采用 || !末读.信息 || 末读.信息->节点 != 原可独读内容->节点
                || 末读.信息->语言 != 原可独读内容->语言 || 末读.信息->说话者 != 原可独读内容->说话者
                || 末读.信息->受话者 != 原可独读内容->受话者 || 末读.信息->原文材料 != 原可独读内容->原文材料
                || 末读.信息->网 != 原可独读内容->网) return {S::前提已变化};
            并保护(保护,末读.完整保护);
            const auto 角色 = d.语言.读取正式消息角色(来源.接收消息节点,新外设消息方向::接收);
            if (角色.状态 == R::资源失败) return {S::资源失败};
            if (角色.状态 != R::已完成 || !角色.信息 || !角色.信息->事实
                || 角色.信息->说话者 != 原可独读内容->说话者 || 角色.信息->受话者 != 原可独读内容->受话者
                || 角色.信息->消息.正文材料节点 != 原可独读内容->原文材料) return {S::前提已变化};
            const auto 角色核验 = 全局基础数据集.核验只读预期(角色.信息->证据预期);
            if (角色核验 == A::资源失败) return {S::资源失败};
            if (角色核验 == A::预期不符 || 角色核验 == A::节点不存在) return {S::前提已变化};
            if (角色核验 != A::已完成) throw std::logic_error("bounded understanding role evidence invalid");
        }
        const auto 核验 = 全局基础数据集.核验联合节点预期(保护);
        if (核验 == A::资源失败) return {S::资源失败};
        if (核验 == A::预期不符 || 核验 == A::节点不存在) return {S::前提已变化};
        if (核验 != A::已完成) throw std::logic_error("generation knowledge evidence invalid");
        检查认知停止(停止);
        if (成文.状态 != M::已完成 || !成文.独立回读) return {S::未支持};
        if (原可独读内容 && 独读证据) {
            独读证据->emplace(新理解预览独立读回证据{来源,原可独读内容->节点,原可独读内容->原文材料,
                原可独读内容->说话者,原可独读内容->受话者,原全文模式,
                成文.独立回读->模式,std::move(成文.独立回读->关系实例树)});
        }
        return {S::已完成,std::move(成文.正文)};
    } catch (const 推进中断& 中断) {
        if (中断.状态 == 阶段::资源延后) return {S::资源失败};
        if (中断.状态 == 阶段::前提变化) return {S::前提已变化};
        if (中断.状态 == 阶段::停止未完成) return {S::材料未就绪};
        return {S::未支持};
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (const std::length_error&) {
        return {S::资源失败};
    }
}


namespace {
using 重述状态 = 新语言分界工程状态;

[[noreturn]] void 等待重述材料() {
    throw 重述状态::材料未就绪;
}

void 核验重述预期(基础节点组追加状态 状态) {
    using S = 基础节点组追加状态;
    if (状态==S::资源失败) 资源();
    if (状态==S::预期不符 || 状态==S::节点不存在) 漂移();
    if (状态!=S::已完成) throw std::logic_error("demand expression evidence invalid");
}

新正式消息角色材料 读取重述原角色(认知依赖& d,稳定编码 M,新外设消息方向 方向) {
    using R = 新接收指代调用状态;
    auto 读=d.语言.读取正式消息角色(M,方向);
    if (读.状态==R::资源失败) 资源();
    if (读.状态==R::前提已变化 || 读.状态==R::引用失效) 漂移();
    if (读.状态==R::结构不一致) throw std::logic_error("demand expression message roles inconsistent");
    if (读.状态!=R::已完成 || !读.信息 || !读.信息->事实 || !读.信息->说话者
        || !读.信息->受话者 || !读.信息->内部交互场景) 等待重述材料();
    return std::move(*读.信息);
}

struct 准确需求文面 final {
    新语言表达模式信息 模式;
    新语言结构概念定义 结构;
};

const 新状态变化含义* 读需要方向事件(const 新关系实例树& 网) {
    if (网.根.has_value()==false || 网.根.value().表达用途!=新表达用途::陈述) return nullptr;
    const auto 根=std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
    const auto* 态度=根==网.内容项组.end() ? nullptr : std::get_if<新内容算子>(&根->内容);
    if (!态度 || 态度->种类!=新内容算子种类::态度 || 态度->态度种类!=新态度种类::需要
        || 态度->内容引用组.size()!=1) return nullptr;
    const auto 子=std::ranges::find(网.内容项组,态度->内容引用组.front(),&新关系出现::编号);
    const auto* 事件=子==网.内容项组.end() ? nullptr : std::get_if<新事件含义单元>(&子->内容);
    if (!事件 || 事件->动作发生 || 事件->关联主张 || !事件->状态变化) return nullptr;
    const auto& 变化=*事件->状态变化;
    if (变化.前值 || 变化.时间 || !变化.后值或方向
        || !std::holds_alternative<新表达方向>(*变化.后值或方向)) return nullptr;
    return &变化;
}

bool 是准确值需求模板(const 新语言结构概念定义& 定义,稳定编码 取值关系) {
    using R = 新语言知识参数角色;
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    const auto& 网 = *定义.句型展开;
    if (网.根.has_value()==false || 网.根.value().表达用途!=新表达用途::陈述 || 网.内容项组.size()!=2)
        return false;
    const auto* 需要 = 读取认知一元算子(读取认知内容项(网,网.根.value().内容引用));
    if (!需要 || 需要->种类!=新内容算子种类::态度 || 需要->态度种类!=新态度种类::需要
        || 需要->确认范围 || 需要->角色组.size()!=1 || 需要->角色组.front().名称!="持有者") return false;
    const auto* 子项 = 读取认知内容项(网,需要->内容引用组.front());
    const auto* 关系 = 子项 ? std::get_if<新定义关系实例>(&子项->内容) : nullptr;
    if (!关系 || 关系->定义!=取值关系 || 关系->参数组.size()!=3) return false;

    const auto 槽位相符 = [&](const 新表达指称& 指称,R 参数,K 种类,C 类别) {
        const auto* 局部 = std::get_if<新模板局部指称>(&指称);
        if (!局部) return false;
        const auto 声明 = std::ranges::find(定义.含义角色组,局部->局部角色,&新语言结构含义角色::局部编号);
        return 声明!=定义.含义角色组.end() && !声明->可选 && 声明->参数角色==参数 && 声明->种类==种类
            && std::ranges::find(声明->允许类别组,类别)!=声明->允许类别组.end();
    };
    const auto& 参数 = 关系->参数组;
    if (参数[0].逻辑位置!=0 || 参数[1].逻辑位置!=1 || 参数[2].逻辑位置!=2
        || std::ranges::any_of(参数,[](const auto& 项) { return 有效(项.待求单位); })) return false;
    return 槽位相符(需要->角色组.front().指称,R::主体,K::领域对象引用,C::存在)
        && 槽位相符(参数[0].取值,R::目标存在,K::领域对象引用,C::存在)
        && 槽位相符(参数[1].取值,R::特征类型,K::特征类型引用,C::正式特征类型)
        && 槽位相符(参数[2].取值,R::特征值,K::准确值,C::I64标量);
}

std::vector<准确需求文面> 读取完整需求文面(认知依赖& d,稳定编码 语言,bool 方向需求,
    std::vector<基础联合节点快照>& 保护,std::stop_token 停止) {
    using K = 新语言知识状态;
    const auto 核状态=[](K 状态) {
        if (状态==K::工程未完成 || 状态==K::额度不足) 资源();
        if (状态==K::读取漂移) 漂移();
        if (状态==K::尚未初始化) 等待重述材料();
        if (状态!=K::已完成) throw std::logic_error("formal demand expression mode read failed");
    };
    const auto 列表=d.语言.枚举全部表达模式(语言,d.词);
    if (列表.状态==K::未找到) return {};
    核状态(列表.状态);
    const auto 取值关系 = 方向需求 ? std::nullopt : 读取事实取值关系();
    if (!方向需求 && !取值关系) return {};
    std::vector<准确需求文面> 结果;
    for (const auto& 模式 : 列表.信息组) {
        检查认知停止(停止);
        if (模式.定义.实现知识节点) continue;
        const auto 结构=d.语言.获取结构概念(模式.结构概念节点);
        核状态(结构.状态);
        if (!结构.信息) throw std::logic_error("formal demand expression structure missing");
        const auto& 定义=结构.信息->定义;
        if (定义.种类!=新语言结构信息种类::需求 || 定义.细目!=新语言结构目的细目::陈述
            || !定义.句型展开 || 定义.含义角色组.size()!=(方向需求 ? 3u : 4u)) continue;
        const std::array 共用角色{入站角色::主体,入站角色::目标存在,入站角色::特征类型};
        const auto 角色唯一=[&](入站角色 参数) {
            return std::ranges::count(定义.含义角色组,参数,&新语言结构含义角色::参数角色)==1;
        };
        if (!std::ranges::all_of(共用角色,角色唯一)) continue;
        if (方向需求 ? !读需要方向事件(*定义.句型展开) : !是准确值需求模板(定义,*取值关系)) continue;
        const auto 复读=d.语言.获取表达模式(模式.节点,d.词);
        核状态(复读.状态);
        if (!复读.信息 || 复读.信息->定义!=模式.定义
            || 复读.信息->固定词条节点组!=模式.固定词条节点组
            || 复读.信息->可执行语法!=模式.可执行语法
            || 复读.信息->结构概念节点!=模式.结构概念节点) 漂移();
        并保护(保护,复读.完整保护);
        并保护(保护,结构.完整保护);
        结果.push_back({*复读.信息,定义});
    }
    return 结果;
}

正式强类型角色取材 完整需求绑定(入站角色 角色,稳定编码 H,稳定编码 E,稳定编码 类型,
    const std::optional<新类型化表达值>& 值) {
    using C = 新语言知识角色类别;
    using X = 新指称类别;
    switch (角色) {
    case 入站角色::主体: return {C::存在,新绑定指称{X::存在,H}};
    case 入站角色::目标存在: return {C::存在,新绑定指称{X::存在,E}};
    case 入站角色::特征类型: return {C::正式特征类型,新绑定指称{X::特征类型,类型}};
    case 入站角色::特征值:
        if (值) return {C::I64标量,*值};
        break;
    default: break;
    }
    throw std::logic_error("unexpected complete demand role");
}

std::optional<std::string> 读取需求成文名称(认知依赖& d,稳定编码 语言,稳定编码 概念,
    std::vector<基础联合节点快照>& 保护) {
    using N = 语言场景转换内部::读取状态;
    const auto 组=语言场景转换内部::读取概念当前名称完整(概念,语言,
        d.词,d.名称,d.存在概念,d.特征概念);
    if (组.状态==N::工程未完成 || 组.状态==N::额度不足) 资源();
    if (组.状态==N::读取漂移) 漂移();
    if (组.状态==N::内部不一致) throw std::logic_error("demand expression name inconsistent");
    if (组.状态!=N::已完成 || 组.完整普通名称材料组.size()!=1) return {};
    const auto& 材料=组.完整普通名称材料组.front();
    const auto& 词面=材料.词条.规范化词面;
    const auto 名称=读入站名称(d,语言,词面);
    if (std::ranges::none_of(名称.候选组,[&](const auto& 候选) {
        const auto* 名=std::get_if<概念名称关系信息>(&候选);
        return 名 && *名==材料.名称关系;
    })) 漂移();
    并保护(保护,名称.完整保护);
    return 词面;
}

正式模板成文结果 成文完整需求(认知依赖& d,稳定编码 语言,稳定编码 场景,
    const 语言图交互上下文& 交互,const 新完整被认知需求成文读回& D,
    std::vector<基础联合节点快照>& 保护,std::stop_token 停止) {
    using S = 表达模式匹配状态;
    const auto 组=读取完整需求文面(d,语言,D.方向.has_value(),保护,停止);
    std::vector<正式含义模式视图> 成文模式;
    for (const auto& 项 : 组) {
        if (D.方向) {
            const auto* 变化=读需要方向事件(*项.结构.句型展开);
            if (!变化 || std::get<新表达方向>(*变化->后值或方向)!=*D.方向) continue;
        }
        成文模式.push_back({项.模式,*项.结构.句型展开,项.结构.含义角色组});
    }
    if (成文模式.empty()) return {S::含义未支持};
    const auto& 首=成文模式.front();
    std::optional<新类型化表达值> 目标值;
    if (!D.方向) 目标值=新类型化表达值{D.特征类型,D.单位,D.准确值};
    正式模板角色取材组 取材;
    for (const auto& 角色 : 首.角色组)
        取材.emplace(角色.局部编号,完整需求绑定(角色.参数角色,D.说话者,D.目标存在,D.特征类型,目标值));
    const 关系概念类 登记;
    const 关系处理服务 关系(登记,d.存在,d.特征);
    std::vector<基础联合节点快照> 关系保护;
    auto 关系状态=统一关系状态::未绑定;
    const auto 网=实例化表达关系实例树(首.模板,{},{},
        {首.角色组,std::move(取材),场景,&关系,&关系保护,&关系状态});
    if (关系状态==统一关系状态::前提已变化) 漂移();
    if (!网) return {S::含义未支持};
    并保护(保护,关系保护);

    std::set<std::string> 第一人称;
    for (const auto& 模式 : 读取原文槽模式(d,语言,停止)) {
        并保护(保护,模式.保护);
        for (const auto& 项 : 模式.文面.定义.组成项组) {
            if (项.种类!=新语言表达组成种类::固定词面) continue;
            const auto 名称=读入站名称(d,语言,项.词面);
            if (名称.候选组.size()!=1) continue;
            const auto* 指代=std::get_if<指代名称关系信息>(&名称.候选组.front());
            if (指代 && 指代->概念.定义.规则==指代声明规则::作用域说话者
                && 指代->角色==指代名称角色::首选名称) {
                并保护(保护,名称.完整保护);
                第一人称.insert(项.词面);
            }
        }
    }
    const auto 单位词面 = D.方向 ? std::nullopt : 成文带单位整数(d,语言,D.单位,D.准确值,保护);
    if (!D.方向 && !单位词面) return {S::含义未支持};

    const auto 角色成文=[&](const 新语言结构含义角色& 声明,
        const 正式成文角色材料& 材料) -> std::optional<std::string> {
        const auto* 指称=std::get_if<新表达指称>(&材料);
        if (!指称) return {};
        if (声明.参数角色==入站角色::特征值) {
            const auto* 值=std::get_if<新类型化表达值>(指称);
            return 值 && *值==目标值 && 单位词面 ? std::optional{单位词面->正文} : std::nullopt;
        }
        const auto* 绑定=std::get_if<新绑定指称>(指称);
        if (!绑定 || 有效(绑定->范围概念)) return {};
        switch (声明.参数角色) {
        case 入站角色::主体:
            return 绑定->节点==D.说话者 && 第一人称.size()==1 ? std::optional{*第一人称.begin()} : std::nullopt;
        case 入站角色::目标存在: {
            const auto 身份=d.存在.读取存在身份保护(绑定->节点);
            if (身份.状态==基础结构操作状态::资源失败) 资源();
            if (身份.前提已变化) 漂移();
            if (!身份.信息 || 身份.预期节点组.empty()) return {};
            并保护(保护,身份.预期节点组);
            return 读取需求成文名称(d,语言,身份.信息->专属存在概念节点,保护);
        }
        case 入站角色::特征类型:
            return 读取需求成文名称(d,语言,绑定->节点,保护);
        default: return {};
        }
    };
    auto 成文=按正式含义模板成文并回读(*网,成文模式,角色成文,[&](std::string_view 正文) {
        const auto 原角色=读取重述原角色(d,交互.接收消息M,新外设消息方向::接收);
        if (原角色.说话者!=交互.说话者H || 原角色.受话者!=交互.受话者E) 漂移();
        const auto 回读组=读取完整需求文面(d,语言,D.方向.has_value(),保护,停止);
        if (D.方向) {
            std::vector<正式含义模式视图> 读模式;
            for (const auto& 项 : 回读组)
                读模式.push_back({项.模式,*项.结构.句型展开,项.结构.含义角色组});
            bool 多义=false;
            接收专名读取器 专名(d,交互.现实范围根,停止);
            const auto 取角色=[&](const 新语言结构含义角色& 声明,std::optional<std::string_view> 字面,
                std::span<const 新含义原文范围> 范围) {
                return 读取陈述角色(d,语言,专名,保护,多义,声明,字面,范围,原角色.说话者,原角色.受话者);
            };
            auto 结果=解释正式关系实例树文本(正文,读模式,取角色,场景,&关系,停止,0,true);
            if (多义 && 结果.状态==S::已完成) return 正式含义文本解释结果{S::含义未支持};
            for (const auto& 候选 : 结果.候选组) 并保护(保护,候选.关系读据);
            核验重述预期(全局基础数据集.核验只读预期(原角色.证据预期));
            return 结果;
        }
        正式含义文本解释结果 结果;
        for (const auto& 项 : 回读组) {
            const std::array 读模式{正式含义模式视图{项.模式,*项.结构.句型展开,项.结构.含义角色组}};
            for (const auto& 语段 : 匹配整句结构槽(正文,项.模式,项.结构,停止)) {
                if (语段.size()!=4) continue;
                正式取材 材料;
                try {
                    材料=读取需求角色材料(d,语言,交互.现实范围根,正文,语段,停止);
                } catch (const 推进中断& 失败) {
                    if (失败.状态!=阶段::对象未决 && 失败.状态!=阶段::非支持输入) throw;
                    continue;
                }
                if (!材料.E || !材料.C || !材料.绑定值) continue;
                const auto 取角色=[&](const 新语言结构含义角色& 声明,std::optional<std::string_view> 字面,
                    std::span<const 新含义原文范围>) -> std::optional<正式强类型角色取材> {
                    const auto 槽=语段.find(声明.参数角色);
                    if (槽==语段.end() || 字面!=槽->second) return {};
                    return 完整需求绑定(声明.参数角色,*原角色.说话者,*材料.E,*材料.C,材料.绑定值);
                };
                auto 读=解释正式关系实例树文本(正文,读模式,取角色,场景,&关系,停止,0,true);
                if (读.状态==S::额度不足 || 读.状态==S::前提变化 || 读.状态==S::停止) return 读;
                if (读.状态!=S::已完成 || 读.候选组.empty()) continue;
                并保护(保护,材料.保护);
                for (auto& 候选 : 读.候选组) {
                    并保护(保护,候选.关系读据);
                    结果.候选组.push_back(std::move(候选));
                }
            }
        }
        核验重述预期(全局基础数据集.核验只读预期(原角色.证据预期));
        return 结果;
    },停止);
    if (成文.状态==S::已完成 && 单位词面) {
        if (读取重述单位词(d,语言,D.单位)!=单位词面->词条) 漂移();
        const auto 反读=读取显式带单位整数(d,语言,单位词面->正文);
        if (!反读 || 反读->单位!=D.单位 || 反读->词条!=单位词面->词条 || 反读->值!=D.准确值) 漂移();
        并保护(保护,反读->保护);
    }
    return 成文;
}
} // namespace


namespace {
新被认知需求资格读取结果 读取重述资格(认知依赖& d,稳定编码 D,稳定编码 H) {
    using S = 新被认知需求资格状态;
    auto 资格=d.需求.读取被认知需求完整资格保护(D,H);
    switch (资格.状态) {
    case S::已读取:
        if (!资格.信息 || 资格.完整保护.empty())
            throw std::logic_error("complete demand eligibility evidence missing");
        return 资格;
    case S::资源失败: 资源();
    case S::前提已变化: 漂移();
    case S::内容待完善: case S::需重新确认: 等待重述材料();
    case S::依赖未就绪: throw 重述状态::未初始化;
    default: throw 重述状态::输入拒绝;
    }
}

正式信息参数投影 读取重述需求投影(认知依赖& d,稳定编码 D,稳定编码 根,
    std::vector<基础联合节点快照>& 保护) {
    auto 读=d.需求.读取正式信息参数保护(D,根);
    using S = 正式信息参数读取状态;
    switch (读.状态) {
    case S::资源失败: 资源();
    case S::前提已变化: case S::信息不存在: 漂移();
    case S::依赖未就绪: throw 重述状态::未初始化;
    case S::范围未支持: throw 重述状态::未支持;
    case S::已读取: break;
    }
    if (!读.信息 || 读.信息->信息节点!=D || 读.信息->类别概念!=根 || 读.完整保护组.empty())
        throw std::logic_error("formal demand preview projection incomplete");
    并保护(保护,读.完整保护组);
    return std::move(*读.信息);
}

稳定编码 读取重述字段根(认知依赖& d,std::uint32_t 槽,std::vector<基础联合节点快照>& 保护) {
    using S = 特征概念规则状态;
    const auto 读=d.特征概念.读取先天特征类型槽(槽);
    if (读.状态==S::资源失败) 资源();
    if (读.状态==S::前提已变化) 漂移();
    if (读.状态==S::值不存在 || 读.状态==S::读取接口未装配) throw 重述状态::未初始化;
    if (读.状态!=S::已完成 || !读.类型根 || 读.完整保护组.empty())
        throw std::logic_error("formal demand field identity missing");
    并保护(保护,读.完整保护组);
    return *读.类型根;
}

新完整被认知需求成文读回 读取重述直接内容(认知依赖& d,const 新需求治理信息& D,稳定编码 受话者,
    const 正式信息参数投影& 投影,std::vector<基础联合节点快照>& 保护) {
    const auto& 完整=*D.完整目标;
    const auto& 目标=完整.目标;
    const auto FT=目标.目标特征类型概念节点;
    const auto 核内容=[&](std::uint32_t 槽,正式内容值种类 种类,const 正式内容准确值& 值) {
        const auto 根=读取重述字段根(d,槽,保护);
        const auto 项=std::ranges::find(投影.直接内容组,根,&正式直接内容项::特征类型);
        if (项==投影.直接内容组.end() || 项->内容.种类!=种类
            || 项->内容.状态!=正式内容值状态::已知 || 项->内容.值!=值)
            throw std::logic_error("complete demand direct field does not match governance evidence");
    };
    using C = 正式内容值种类;
    using namespace 先天特征类型槽;
    核内容(需求主体,C::存在引用,D.需求主体存在节点);
    核内容(需求执行域,C::I64数值,static_cast<std::int64_t>(新需求执行域::被认知));
    const auto 对象根=读取重述字段根(d,需求目标存在,保护);
    const auto 对象项=std::ranges::find(投影.直接内容组,对象根,&正式直接内容项::特征类型);
    if (对象项==投影.直接内容组.end()) throw std::logic_error("complete demand target field missing");
    if (对象项->内容.种类!=C::存在引用) throw 重述状态::未支持;
    if (对象项->内容.状态!=正式内容值状态::已知 || 对象项->内容.值!=正式内容准确值{完整.目标存在节点})
        throw std::logic_error("complete demand target does not match governance evidence");
    核内容(需求目标FT,C::概念引用,FT);
    核内容(需求目标形式,C::I64数值,static_cast<std::int64_t>(目标.目标形式));
    if (目标.目标形式==新需求目标形式::变化方向) {
        const auto 方向=*目标.目标变化方向;
        核内容(目标方向,C::I64数值,static_cast<std::int64_t>(方向));
        新完整被认知需求成文读回 输出{D.节点,D.首次接收认知来源->键.接收消息节点,
            D.首次接收认知来源->采用含义节点,D.需求主体存在节点,受话者,完整.目标存在节点,FT};
        switch (方向) {
        case 新需求变化方向::增加: 输出.方向=新表达方向::增加; break;
        case 新需求变化方向::减少: 输出.方向=新表达方向::减少; break;
        default: throw std::logic_error("complete demand direction invalid");
        }
        return 输出;
    }
    const auto VD=*目标.目标值域概念节点;
    const auto RC=*目标.目标比较关系概念节点;
    核内容(目标域,C::概念引用,VD);
    核内容(目标比较,C::概念引用,RC);

    if (!投影.引用概念语义 || 投影.引用概念语义->状态!=正式引用概念语义状态::完整)
        throw std::logic_error("complete demand reference definitions missing");
    const auto& 语义=*投影.引用概念语义;
    const auto 查特征=[&](稳定编码 编码) -> const 特征概念定义保护信息& {
        const auto 位置=std::ranges::find_if(语义.特征概念定义组,[&](const auto& 项) {return 项.定义.节点==编码;});
        if (位置==语义.特征概念定义组.end()) throw std::logic_error("complete demand feature definition missing");
        return *位置;
    };
    const auto& 类型=查特征(FT);
    const auto& 域=查特征(VD);
    const auto* 区间=std::get_if<std::vector<特征概念I64闭区间>>(&域.定义.值域);
    const auto 比较=std::ranges::find(语义.二次特征定义组,RC,&二次特征概念信息::节点);
    if (比较==语义.二次特征定义组.end()) throw std::logic_error("complete demand comparison definition missing");
    const std::vector<二次特征概念输入定义> 输入{
        {0,二次特征输入角色::左输入,二次特征输入来源种类::特征准确值,FT},
        {1,二次特征输入角色::右输入,二次特征输入来源种类::特征准确值,FT}};
    if (类型.定义.材料类型!=特征概念材料物理类型::I64标量 || !类型.定义.单位
        || 域.定义.材料类型!=类型.定义.材料类型 || 域.定义.单位!=类型.定义.单位 || !区间 || 区间->size()!=1
        || 区间->front().下界!=区间->front().上界 || 比较->算法!=二次特征算法::有向特征差值
        || 比较->输入定义组!=输入 || 比较->参照特征概念节点!=VD
        || std::ranges::find(比较->结果域种类组,二次特征结果域种类::包含于参照值域)==比较->结果域种类组.end())
        throw 重述状态::未支持;
    if (类型.实例所属特征类型!=FT || 域.实例所属特征类型!=FT
        || 域.定义.比较规则!=类型.定义.比较规则 || 域.定义.聚合规则!=类型.定义.聚合规则)
        throw std::logic_error("complete exact demand domain inconsistent");
    return {D.节点,D.首次接收认知来源->键.接收消息节点,D.首次接收认知来源->采用含义节点,
        D.需求主体存在节点,受话者,完整.目标存在节点,FT,VD,RC,*类型.定义.单位,区间->front().下界};
}

void 核同完整需求含义(const 新关系实例树& 网,const 新完整被认知需求成文读回& D,新态度种类 预期态度) {
    const auto 找=[&](std::int64_t 编号) -> const 新关系出现& {
        const auto 项=std::ranges::find(网.内容项组,编号,&新关系出现::编号);
        if (项==网.内容项组.end()) throw std::logic_error("exact demand meaning content missing");
        return *项;
    };
    if (网.根.has_value()==false) throw std::logic_error("exact demand meaning has invalid root count");
    const auto& 根=找(网.根.value().内容引用);
    const auto* 态度=std::get_if<新内容算子>(&根.内容);
    if (!态度 || 态度->态度种类!=预期态度 || 态度->角色组.size()!=1
        || 态度->角色组.front().名称!="持有者" || 态度->内容引用组.size()!=1)
        throw std::logic_error("exact demand meaning attitude inconsistent");
    const auto* H=std::get_if<新绑定指称>(&态度->角色组.front().指称);
    if (D.方向) {
        const auto* 变化=读需要方向事件(网);
        const auto* E=变化 ? std::get_if<新绑定指称>(&变化->对象) : nullptr;
        if (!H || H->类别!=新指称类别::存在 || H->节点!=D.说话者
            || !E || E->类别!=新指称类别::存在 || E->节点!=D.目标存在 || 变化->特征类型!=D.特征类型
            || std::get<新表达方向>(*变化->后值或方向)!=*D.方向)
            throw std::logic_error("direction demand meaning differs from complete demand");
        return;
    }
    const auto* 关系=std::get_if<新定义关系实例>(&找(态度->内容引用组.front()).内容);
    const auto 取值=关系 ? 读取特征取值外参(*关系) : std::nullopt;
    const auto* 值=取值 ? std::get_if<新类型化表达值>(&取值->值->取值) : nullptr;
    const auto* 整数=值 ? std::get_if<std::int64_t>(&值->准确值) : nullptr;
    if (!H || H->类别!=新指称类别::存在 || H->节点!=D.说话者 || 有效(H->范围概念)
        || !整数 || 取值->对象->节点!=D.目标存在 || 取值->类型->节点!=D.特征类型
        || 有效(取值->值->待求单位) || 值->类型!=D.特征类型 || 值->单位!=D.单位 || *整数!=D.准确值)
        throw std::logic_error("exact demand meaning differs from complete demand");
}

新需求重述答复所据 读取重述答复(认知依赖& d,稳定编码 A,稳定编码 根,
    const 新完整被认知需求成文读回& D,const 新正式消息角色材料& 原角色,
    std::vector<基础联合节点快照>& 保护,基础只读预期& 发送保护,基础只读预期& 回复保护) {
    const auto 答案=d.语言.按答案节点读取提问回答(A);
    if (答案.状态==重述状态::资源失败) 资源();
    if (答案.状态==重述状态::未初始化) throw 答案.状态;
    if (答案.状态==重述状态::未找到 || 答案.状态==重述状态::前提已变化) 漂移();
    if (答案.状态==重述状态::未支持) throw 答案.状态;
    if (答案.状态!=重述状态::已完成 || !答案.信息 || 答案.信息->答复.完整保护.empty())
        throw std::logic_error("adopted answer source evidence missing");
    const auto& 答复=答案.信息->答复;
    const auto Q=答案.信息->补问需求;
    const auto E=答复.表达需求;
    const auto 被问栏=读取重述字段根(d,D.方向 ? 先天特征类型槽::目标方向 : 先天特征类型槽::目标域,保护);
    const 正式内容引用定位 预期{D.需求,{被问栏}};
    const auto Q投影=读取重述需求投影(d,Q,根,保护);
    const auto 问=d.需求.读取需求治理信息(Q);
    if (!问) 漂移();
    if (!Q投影.引用概念语义 || Q投影.引用概念语义->引用内容定位!=预期
        || 问->节点!=Q || 问->执行域!=新需求执行域::自我执行
        || !问->补问答案 || 问->补问答案->答案信息!=A || 问->补问答案->来源!=新补问答案来源::消息转换)
        throw std::logic_error("adopted answer does not belong to the original demand field");
    const auto 表达=d.语言.读取正式表达需求(E);
    const auto* 字段=表达 ? std::get_if<正式表达信息字段>(&表达->表达对象) : nullptr;
    if (答复.节点!=A || !字段 || 字段->定位!=预期 || 表达->表达用途!=新表达用途::疑问
        || 表达->来源关联.触发需求节点!=Q || 表达->说话者.节点!=D.受话者 || 表达->受话者.节点!=D.说话者
        || 表达->成文参数.交互窗口!=原角色.消息.窗口节点 || 表达->成文参数.交互作用域!=原角色.消息.场景节点)
        throw std::logic_error("adopted answer original expression does not match");
    const auto Send=读取重述原角色(d,答复.发送消息,新外设消息方向::发送);
    const auto Reply=读取重述原角色(d,答复.接收消息,新外设消息方向::接收);
    const auto 同窗=[&](const 新正式消息角色材料& 角色) {
        return 角色.内部交互场景==原角色.内部交互场景
            && 角色.消息.窗口节点==原角色.消息.窗口节点 && 角色.消息.场景节点==原角色.消息.场景节点
            && 角色.消息.来源.公开宿主会话==原角色.消息.来源.公开宿主会话
            && 角色.消息.来源.对话框标识==原角色.消息.来源.对话框标识;
    };
    if (!同窗(Send) || !同窗(Reply) || Send.说话者!=D.受话者 || Send.受话者!=D.说话者
        || Reply.说话者!=D.说话者 || Reply.受话者!=D.受话者
        || Send.消息.正式记录时间.纳秒<原角色.消息.正式记录时间.纳秒
        || Send.消息.正式记录时间.纳秒>=Reply.消息.正式记录时间.纳秒
        || !Send.对应待发输出 || Send.对应待发输出->表达需求!=E
        || Send.消息.对应输出消息节点!=Send.对应待发输出->消息节点
        || (Reply.消息.回应消息节点 && Reply.消息.回应消息节点!=Send.消息.对应输出消息节点))
        throw std::logic_error("adopted answer lacks the original sent window and role evidence");
    if (D.方向) {
        const auto 定义=d.存在概念.读取先天需求任务方法概念();
        if (定义.状态==正式结构操作状态::前提已变化) 漂移();
        if (定义.状态!=正式结构操作状态::已读取 || !定义.信息) 等待重述材料();
        const auto& 支持=定义.信息->子类与支持定义;
        const auto 范围=std::ranges::find_if(支持,[](const auto& 项){return 项.first==414;});
        if (范围==支持.end()) 等待重述材料();
        const auto& 内容=答复.含义.内容项组;
        const auto* 单元=内容.size()==1 ? std::get_if<新静态含义单元>(&内容.front().内容) : nullptr;
        const auto* 主体=单元 ? std::get_if<新绑定指称>(&单元->主体) : nullptr;
        const auto* 谓项=单元 ? std::get_if<新特征值谓项>(&单元->谓项) : nullptr;
        const auto* 类型=谓项 ? std::get_if<新绑定指称>(&谓项->特征类型) : nullptr;
        const auto* 值=谓项 ? std::get_if<新类型化表达值>(&谓项->值) : nullptr;
        const auto* 成员=值 ? std::get_if<std::int64_t>(&值->准确值) : nullptr;
        const auto 方向成员=*D.方向==新表达方向::增加 ? 新需求变化方向::增加 : 新需求变化方向::减少;
        if (!主体 || 主体->类别!=新指称类别::需求 || 主体->节点!=D.需求
            || !类型 || 类型->类别!=新指称类别::特征类型 || 类型->节点!=被问栏
            || !值 || 值->类型!=范围->second || 有效(值->单位) || !成员
            || *成员!=static_cast<std::int64_t>(方向成员))
            throw std::logic_error("adopted direction answer differs from the original demand");
    } else {
        核同完整需求含义(答复.含义,D,新态度种类::期望);
    }
    并保护(保护,答复.完整保护);
    发送保护=Send.证据预期;
    回复保护=Reply.证据预期;
    return {Q,E,答复.发送消息,答复.接收消息,A};
}
} // namespace

新语言分界调用结果<新完整被认知需求成文读回> 接收需求认知服务::从完整被认知需求成文(
    稳定编码 原D,const 新接收认知来源键& 来源,const 语言图交互上下文& 交互,std::stop_token 停止) const {
    using S = 重述状态;
    if (!有效(原D) || 来源.接收消息节点!=交互.接收消息M
        || !有效(交互.说话者H) || !有效(交互.受话者E) || !有效(交互.现实范围根)) return {};
    auto& d=实现_->依赖;
    try {
        检查认知停止(停止);
        auto 原资格=读取重述资格(d,原D,交互.说话者H);
        const auto& D=原资格.信息->需求;
        if (D.节点!=原D || D.执行域!=新需求执行域::被认知 || !D.首次接收认知来源
            || D.首次接收认知来源->键!=来源 || D.需求主体存在节点!=交互.说话者H) return {S::输入拒绝};
        if (D.首次主体来源 || !D.完整目标) return {S::未支持};
        const auto& 目标=D.完整目标->目标;
        if (目标.取值位置!=特征取值位置::当前值 || 目标.引用内容定位) return {S::未支持};
        if (目标.目标形式==新需求目标形式::变化方向) {
            if (!目标.目标变化方向 || 目标.目标值域概念节点
                || 目标.目标比较关系概念节点) return {S::未支持};
        } else if (目标.目标形式!=新需求目标形式::值
            || !目标.目标值域概念节点 || !目标.目标比较关系概念节点) {
            return {S::未支持};
        }

        const auto 原角色=读取重述原角色(d,来源.接收消息节点,新外设消息方向::接收);
        if (原角色.说话者!=交互.说话者H || 原角色.受话者!=交互.受话者E) return {S::输入拒绝};
        const auto 原含义=d.语言.读取正式接收统一含义(来源);
        using U = 新语言含义采用状态;
        if (原含义.状态==U::资源失败) 资源();
        if (原含义.状态==U::前提已变化) 漂移();
        if (!原含义.信息 || 原含义.信息->节点!=D.首次接收认知来源->采用含义节点
            || 原含义.信息->来源!=来源 || 原含义.信息->说话者!=交互.说话者H
            || 原含义.信息->受话者!=交互.受话者E) return {S::输入拒绝};
        const auto 原场景=d.语言世界.读取接收来源场景(来源.接收消息节点);
        if (原场景.状态==新来源子场景状态::资源失败) 资源();
        if (原场景.状态==新来源子场景状态::前提已变化) 漂移();
        if (!原场景.信息) 等待重述材料();
        if (原场景.信息->来源节点!=来源.接收消息节点
            || 原含义.信息->网.所属语言场景!=原场景.信息->场景节点)
            throw std::logic_error("original demand source language scene differs");

        const auto 先天=d.存在概念.读取先天需求任务方法概念();
        if (先天.状态==正式结构操作状态::前提已变化) 漂移();
        if (先天.状态==正式结构操作状态::依赖未就绪 || 先天.状态==正式结构操作状态::未找到) return {S::未初始化};
        if (先天.状态!=正式结构操作状态::已读取 || !先天.信息) throw std::logic_error("formal demand root unavailable");
        const auto 根=先天.信息->需求;
        auto 保护=std::move(原资格.完整保护);
        并保护(保护,原含义.完整保护);
        并保护(保护,原场景.完整保护);
        const auto 投影=读取重述需求投影(d,原D,根,保护);
        auto 输出=读取重述直接内容(d,D,交互.受话者E,投影,保护);
        基础只读预期 发送保护,回复保护;
        if (D.目标形式内容来源)
            输出.答复=读取重述答复(d,*D.目标形式内容来源,根,输出,原角色,保护,发送保护,回复保护);
        else if (输出.方向)
            核同完整需求含义(原含义.信息->网,输出,新态度种类::需要);
        auto 成文=成文完整需求(d,原含义.信息->语言,原场景.信息->场景节点,交互,输出,保护,停止);
        using M = 表达模式匹配状态;
        if (成文.状态==M::停止) 检查认知停止(停止);
        if (成文.状态==M::额度不足) 资源();
        if (成文.状态==M::前提变化) 漂移();
        if (成文.状态!=M::已完成) return {S::材料未就绪};
        if (!成文.独立回读 || 成文.正文.empty()) throw std::logic_error("complete demand preview lacks independent reading");

        核同完整需求含义(成文.独立回读->关系实例树,输出,新态度种类::需要);
        const auto 最后资格=读取重述资格(d,原D,交互.说话者H);
        if (最后资格.信息->需求!=D) 漂移();
        并保护(保护,最后资格.完整保护);
        核验重述预期(全局基础数据集.核验联合节点预期(保护));
        核验重述预期(全局基础数据集.核验只读预期(原角色.证据预期));
        if (输出.答复) {
            核验重述预期(全局基础数据集.核验只读预期(发送保护));
            核验重述预期(全局基础数据集.核验只读预期(回复保护));
        }
        检查认知停止(停止);
        输出.正文=std::move(成文.正文);
        输出.解释模式=成文.独立回读->模式;
        输出.回读=std::move(成文.独立回读->关系实例树);
        return {S::已完成,std::move(输出)};
    } catch (S 状态) {
        return {状态};
    } catch (const 推进中断& 中断) {
        if (中断.状态==阶段::资源延后) return {S::资源失败};
        if (中断.状态==阶段::前提变化) return {S::前提已变化};
        if (中断.状态==阶段::停止未完成 || 中断.状态==阶段::语言解释待完善) return {S::材料未就绪};
        return {S::未支持};
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (const std::length_error&) {
        return {S::资源失败};
    }
}

std::optional<接收需求认知观察> 接收需求认知服务::读取最近观察() const {std::lock_guard g(实现_->锁);return 实现_->最近;}

std::optional<接收语言句段解释> 接收需求认知服务::读取同源需求缺项(const 新接收认知来源键& 来源) const {
    if (!有效(来源.接收消息节点) || 来源.原文起点 != 0 || 来源.原文终点 == 0 || !来源.根出现路径.empty())
        return {};
    std::lock_guard 锁(实现_->锁);
    const auto 项 = 实现_->进度.find(来源.接收消息节点);
    if (项 == 实现_->进度.end() || !项->second.终结) return {};
    const auto& 观察 = 项->second.观察;
    if (观察.M != 来源.接收消息节点 || 观察.阶段 != 接收需求认知阶段::语言解释待完善
        || 观察.U || 观察.D || 观察.句段解释.size() != 1)
        return {};
    const auto& 句段 = 观察.句段解释.front();
    if (!句段.静态结构 || 句段.起始标量 != 来源.原文起点 || 句段.结束标量 != 来源.原文终点
        || 句段.缺口组.empty()
        || !std::ranges::all_of(句段.缺口组, [](const auto& 缺口) {
            return 缺口.种类 == 新前置语言缺口种类::必需角色缺失;
        })) return {};
    return 句段;
}
新语言分界调用结果<现实交互指代材料> 接收需求认知服务::读取现实交互场景指代(
    const 新接收认知来源键& 来源, const 新_世界树类& 世界, 稳定编码 外设场景标识类型,
    std::optional<稳定编码> 预期现实交互场景, std::optional<稳定编码> 篇章采用) const {
    using S = 新语言分界工程状态;
    using C = 新场景操作状态;
    if (!有效(来源.接收消息节点) || !有效(外设场景标识类型)
        || 来源.原文起点 != 0 || !来源.原文终点 || !来源.根出现路径.empty()
        || (预期现实交互场景 && !有效(*预期现实交互场景)) || (篇章采用 && !有效(*篇章采用)))
        return {S::输入拒绝, {}, {}};

    const auto& d = 实现_->依赖;
    try {
        const auto 消息 = d.外设.读取分界消息正文(来源.接收消息节点);
        if (消息.状态 == S::未支持) return {S::输入拒绝, {}, {}};
        if (消息.状态 != S::已完成) return {消息.状态, {}, {}};
        if (!消息.消息) throw std::logic_error("interaction reference source missing");
        const auto 副本 = 世界.查找现实交互场景(消息.消息->场景节点, 外设场景标识类型);
        if (副本.状态 == C::资源失败) return {S::资源失败, {}, {}};
        if (副本.状态 == C::存在不存在) return {S::材料未就绪, {}, {}};
        if (副本.状态 == C::入口拒绝) return {S::未初始化, {}, {}};
        if (副本.状态 != C::无变化 || !副本.存在节点)
            throw std::logic_error("interaction reference window mapping inconsistent");
        const auto 现实场景 = d.现实场景.查询所属场景(*副本.存在节点);
        if (!现实场景) return {S::材料未就绪, {}, {}};
        if (预期现实交互场景 && 预期现实交互场景 != 现实场景)
            return {S::输入拒绝, {}, {}};

        const auto 解释 = d.语言.读取接收语言解释(来源, d.语言世界, d.外设);
        if (解释.状态 == S::未找到) return {S::材料未就绪, {}, {}};
        if (解释.状态 != S::已完成) return {解释.状态, {}, {}};
        if (!解释.信息) throw std::logic_error("interaction reference explanation missing");
        const auto 现实根 = 世界.获取世界树根场景();
        if (!现实根) return {S::未初始化, {}, {}};
        const auto 属于现实世界 = [&](const 新绑定指称& 目标) {
            return 目标.类别 == 新指称类别::存在
                && d.现实场景.存在属于场景范围(*现实根, 目标.节点);
        };

        现实交互指代材料 材料{*现实场景, 来源.接收消息节点, 解释.信息->内容.来源场景, 篇章采用, {}};
        using T = 新接收指代调用状态;
        const auto 类型化 = 篇章采用
            ? d.语言.读取指定接收指代采用(来源, *篇章采用, d.语言世界, d.外设)
            : d.语言.读取当前接收指代关系组(来源, d.语言世界, d.外设);
        if (类型化.状态 != T::未找到) {
            材料.类型化读回状态 = 类型化.状态;
            if (类型化.状态 != T::已完成) return {S::未支持, std::move(材料), {}};
            if (!类型化.信息) throw std::logic_error("typed interaction reference missing");
            for (const auto& 项 : *类型化.信息) {
                现实交互指代项 指代{项.特征, {},
                    std::pair{项.出现.范围.起始标量, 项.出现.范围.结束标量},
                    项.解释定义, 项.采用内容项, false, 项.值, 项.出现.作用域, 项.原词面};
                if (项.值) {
                    if (const auto* 直接 = std::get_if<新接收指代直接目标>(&*项.值)) {
                        if (const auto* 目标 = std::get_if<新绑定指称>(直接)) {
                            指代.目标 = *目标;
                            指代.已确认现实目标 = 属于现实世界(*目标);
                        }
                    }
                }
                材料.指代组.push_back(std::move(指代));
            }
            return {S::已完成, std::move(材料), {}};
        }
        if (篇章采用) {
            const auto& 已采用 = 解释.信息->篇章采用;
            if (!已采用 || 已采用->节点 != *篇章采用) return {S::未找到, {}, {}};
            材料.指代组.reserve(已采用->指代目标组.size());
            for (const auto& 项 : 已采用->指代目标组) {
                材料.指代组.push_back({项.实例, 项.采用时目标, {}, {}, 项.内容项,
                    属于现实世界(项.采用时目标)});
            }
        } else {
            const auto 实例组 = d.语言.读取接收指代实例组(来源, d.语言世界, d.外设);
            if (实例组.状态 != S::已完成) return {实例组.状态, {}, {}};
            if (!实例组.信息) throw std::logic_error("interaction reference instances missing");
            材料.指代组.reserve(实例组.信息->size());
            for (const auto& 项 : *实例组.信息) {
                if (!项.当前适用) continue;
                现实交互指代项 指代{项.节点, {},
                    std::pair{项.出现.起始标量, 项.出现.结束标量},
                    项.当前依据.value_or(项.解释定义)};
                if (项.当前目标) {
                    指代.目标 = 新绑定指称{新指称类别::存在, *项.当前目标};
                    指代.已确认现实目标 = 属于现实世界(*指代.目标);
                }
                材料.指代组.push_back(std::move(指代));
            }
        }
        return {S::已完成, std::move(材料), {}};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}, {}}; }
      catch (const std::length_error&) { return {S::资源失败, {}, {}}; }
}

void 接收需求认知服务::设置交互者特征类型(稳定编码 t) noexcept {
    if(!有效(t))工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"设置交互者特征类型",L"装配给出的交互者特征类型无效。");
    std::lock_guard g(实现_->锁);实现_->交互者特征类型=t;
}

场景后答现实目标结果 接收需求认知服务::读取场景后答现实目标(
    稳定编码 原条目, 稳定编码 A, std::stop_token 停止) const try {
    using S = 场景后答现实目标状态;
    using D = 新正式整数补问答复状态;
    using M = 新接收指代调用状态;
    using U = 新语言含义采用状态;
    using B = 基础结构操作状态;
    using P = 新特征短语取材状态;
    检查认知停止(停止);
    auto& d = 实现_->依赖;
    std::optional<新场景期望值答复来源读据> 源;
    auto 答复 = d.语言.读取场景期望值答复来源(原条目,A,&源);
    switch (答复.状态) {
    case D::非本类: return {S::非本类};
    case D::等待: case D::正式材料暂不可用: return {S::来源未就绪};
    case D::前提已变化: 漂移();
    case D::资源失败: 资源();
    case D::结构不一致: throw std::logic_error("scene answer target source is inconsistent");
    case D::已读取: break;
    }
    if (!源 || !答复.信息 || !源->原条目.说话者调整需求 || 源->完整保护.empty())
        throw std::logic_error("scene answer target source evidence missing");
    if (源->原条目.期望值答复 != A || 源->当前有效答复 != A) 漂移();
    const auto& 出现 = 源->原需求出现;
    const auto 原消息 = 出现.全文来源.接收消息节点;
    const auto 当时 = d.语言.读取正式消息角色(原消息,新外设消息方向::接收);
    if (当时.状态 == M::资源失败) 资源();
    if (当时.状态 == M::前提已变化 || 当时.状态 == M::引用失效 || 当时.状态 == M::未找到) 漂移();
    if (当时.状态 == M::材料未就绪 || 当时.状态 == M::目标保护未装配) return {S::来源未就绪};
    if (当时.状态 != M::已完成 || !当时.信息)
        throw std::logic_error("original scene target message roles unreadable");
    const auto& 角色 = *当时.信息;
    const auto& 材料 = *答复.信息;
    if (角色.事实 != 源->原条目.说话者调整需求->原消息角色事实
        || 角色.内部交互场景 != 材料.内部交互场景 || 角色.说话者 != 材料.受询者
        || 角色.受话者 != 材料.询问者 || 角色.消息.消息节点 != 原消息) 漂移();
    const auto U读 = d.语言.读取正式接收统一含义(出现.全文来源);
    if (U读.状态 == U::资源失败) 资源();
    if (U读.状态 == U::前提已变化 || U读.状态 == U::未找到) 漂移();
    if (U读.状态 != U::已采用 || !U读.信息 || U读.完整保护.empty())
        throw std::logic_error("scene target original accepted meaning unreadable");
    const auto& 原含义 = *U读.信息;
    if (原含义.节点 != 出现.采用含义 || 原含义.原文材料 != 角色.消息.正文材料节点
        || 原含义.说话者 != 角色.说话者 || 原含义.受话者 != 角色.受话者) 漂移();
    if (!新_语言类::是场景调整需求复合含义(原含义))
        throw std::logic_error("scene target original occurrence has a different meaning shape");
    const auto& 网 = 原含义.网;
    const auto 取项 = [&](std::int64_t 编号) -> const 新关系出现& {
        const auto 项 = std::ranges::find(网.内容项组,编号,&新关系出现::编号);
        if (项 == 网.内容项组.end()) throw std::logic_error("scene target occurrence node missing");
        return *项;
    };
    const auto& 篇章 = std::get<新篇章组合>(取项(网.根.value().内容引用).内容);
    const auto& 原需求 = 取项(篇章.有序子项组.at(static_cast<std::size_t>(出现.有序子项序号)));
    if (原需求.所用知识组.size() != 1
        || std::ranges::find(原需求.原文范围组,出现.需求范围) == 原需求.原文范围组.end())
        throw std::logic_error("scene target occurrence and phrase host disagree");
    const auto 短语 = d.语言.读取正式特征短语(
        原需求.所用知识组.front(),"C",角色.消息.UTF8正文,出现.特征范围,停止);
    switch (短语.状态) {
    case P::已读取: break;
    case P::材料未决: case P::未匹配: case P::输入拒绝: return {S::短语未决};
    case P::多义: return {S::短语多义};
    case P::前提已变化: 漂移();
    case P::资源失败: 资源();
    case P::停止: return {S::停止};
    }
    if (!短语.角色.限定存在概念 || !短语.角色.中心特征类型 || 短语.完整保护.empty())
        throw std::logic_error("resolved scene target phrase has incomplete roles");
    const auto 类型 = *短语.角色.中心特征类型;
    if (类型 != 材料.规格.特征类型) return {S::类型冲突};
    const auto FT = d.特征概念.读取特征概念定义保护(类型);
    if (FT.状态 == B::资源失败) 资源();
    if (FT.前提已变化 || FT.状态 == B::节点不存在) 漂移();
    if (FT.状态 != B::已完成 || !FT.信息 || FT.预期节点组.empty())
        throw std::logic_error("scene target formal feature path is inconsistent");
    if (FT.信息->实例所属特征类型 != 类型 || FT.信息->定义.单位 != 材料.答复.单位
        || FT.信息->定义.材料类型 != 特征概念材料物理类型::I64标量)
        return {S::类型冲突};

    稳定编码 现实根;
    {
        std::lock_guard 锁(实现_->锁);
        const auto 会话 = 实现_->会话组.find(角色.消息.来源.公开宿主会话);
        if (会话 == 实现_->会话组.end()) return {S::来源未就绪};
        const auto& 语境 = 会话->second.语境;
        if (语境.语言 != 原含义.语言 || 语境.已绑定自我 != 角色.受话者) 漂移();
        现实根 = 语境.现实根;
    }
    const auto 本文 = 语言场景转换内部::解码语言场景原文(角色.消息.UTF8正文);
    if (!本文) throw std::logic_error("scene target original text could not be decoded");
    const 解释原文范围 容器范围{static_cast<std::size_t>(出现.容器范围.起始),
        static_cast<std::size_t>(出现.容器范围.起始 + 出现.容器范围.长度)};
    const auto 容器词面 = 语言场景转换内部::读取语言场景原文范围(*本文,容器范围);
    if (容器词面.empty()) throw std::logic_error("scene target container word slot is empty");
    using W = 新词条保护状态;
    const auto 词 = d.词.按规范化词面查询保护(原含义.语言,严格UTF8字节精确规范化合同节点,容器词面);
    if (词.状态 == W::未找到) return {S::容器未决};
    if (词.状态 == W::前提已变化) 漂移();
    if (词.状态 == W::资源失败) 资源();
    if (词.状态 != W::已读取 || !词.信息 || 词.完整保护.empty())
        throw std::logic_error("scene target container word evidence unreadable");
    const auto 名称 = d.名称.读取词条名称候选保护(词.信息->节点);
    using N = 概念名称关系查询状态;
    if (名称.状态 == N::未找到) return {S::容器未决};
    if (名称.状态 == N::依赖已变化 || 名称.状态 == N::读取漂移) 漂移();
    if (名称.状态 == N::资源失败 || 名称.状态 == N::读取未完成 || 名称.状态 == N::工程未完成) 资源();
    if (名称.状态 != N::已找到 || 名称.完整保护.empty())
        throw std::logic_error("scene target container name set unreadable");
    auto 保护 = std::move(源->完整保护);
    并保护(保护,U读.完整保护);
    并保护(保护,短语.完整保护);
    并保护(保护,FT.预期节点组);
    并保护(保护,词.完整保护);
    并保护(保护,名称.完整保护);
    auto 有效预期 = std::move(答复.信息->有效预期);
    并保护(有效预期,角色.证据预期);
    const auto 完成核验 = [&] {
        检查认知停止(停止);
        using V = 基础节点组追加状态;
        for (const auto 状态 : {全局基础数据集.核验联合节点预期(保护),
                 全局基础数据集.核验只读预期(有效预期)}) {
            if (状态 == V::资源失败) 资源();
            if (状态 == V::预期不符 || 状态 == V::节点不存在 || 状态 == V::引用不存在) 漂移();
            if (状态 != V::已完成) throw std::logic_error("scene target validity evidence inconsistent");
        }
    };
    接收专名读取器 专名(d,现实根,停止);
    std::set<稳定编码> 容器组;
    for (const auto& 候选 : 名称.候选组) {
        const auto* 普通名称 = std::get_if<概念名称关系信息>(&候选);
        if (!普通名称) continue;
        const auto 绑定 = 专名.读(普通名称->概念节点,容器范围);
        using J = 语言图专名绑定状态;
        if (绑定.状态 == J::前提已变化) 漂移();
        if (绑定.状态 == J::资源失败) 资源();
        并保护(保护,绑定.保护);
        if (绑定.状态 == J::已绑定 && 绑定.身份) 容器组.insert(绑定.身份->存在节点);
    }
    if (容器组.size() != 1) {
        完成核验();
        return {容器组.empty() ? S::容器未决 : S::容器多义};
    }
    const auto 容器 = *容器组.begin();
    const auto 范围 = d.现实场景.读取指定场景范围保护(现实根);
    using R = 新场景范围成员读取状态;
    if (范围.范围.状态 == R::资源失败) 资源();
    if (范围.范围.状态 == R::读取已变化 || 范围.范围.状态 == R::起点不可读) 漂移();
    if (范围.范围.状态 != R::已完成 || 范围.完整保护.empty())
        throw std::logic_error("scene target reality scope is inconsistent");
    并保护(保护,范围.完整保护);
    const auto 找直接场景 = [&](稳定编码 对象) -> std::optional<稳定编码> {
        for (const auto& 场景 : 范围.范围.场景成员组)
            if (std::ranges::find(场景.直接成员存在组,对象) != 场景.直接成员存在组.end())
                return 场景.场景节点;
        return {};
    };
    const auto 直接场景 = 找直接场景(容器);
    if (!直接场景) 漂移();
    const auto 组成 = d.存在.读取存在直接组成保护(容器);
    if (组成.状态 == B::资源失败) 资源();
    if (组成.前提已变化 || 组成.状态 == B::节点不存在) 漂移();
    if (组成.状态 != B::已完成 || 组成.预期节点组.empty())
        throw std::logic_error("scene target direct composition is inconsistent");
    并保护(保护,组成.预期节点组);
    const auto 限定概念 = *短语.角色.限定存在概念;
    const 基础外部关系* 命中 = nullptr;
    bool 有未判成员 = false;
    for (const auto& 边 : 组成.组成边组) {
        检查认知停止(停止);
        const auto 子场景 = 找直接场景(边.目标节点);
        if (!子场景) { 有未判成员 = true; continue; }
        if (子场景 != 直接场景) continue;
        const auto 归属 = d.存在.比较存在与概念信息(边.目标节点,限定概念,true);
        using C = 特征概念规则状态;
        using G = 特征成员概念归属;
        if (归属.状态 == C::资源失败) 资源();
        if (归属.状态 == C::前提已变化) 漂移();
        if (归属.状态 != C::已完成 || 归属.依据保护.empty()) {
            完成核验();
            throw std::logic_error("scene target member classification evidence unreadable");
        }
        并保护(保护,归属.依据保护);
        const bool 定义未足 = 归属.路径 == 存在概念归属路径::定义匹配 && 归属.归属 == G::属于
            && (!归属.采集 || !归属.采集->材料 || 归属.采集->材料->必需特征组.empty());
        if (归属.归属 == G::未知 || 定义未足) { 有未判成员 = true; continue; }
        if (归属.归属 == G::不属于) continue;
        if (命中) { 完成核验(); return {S::成员多义}; }
        命中 = &边;
    }
    完成核验();
    if (有未判成员) return {S::成员未决};
    if (!命中) return {S::无合格成员};
    return {S::已读取,场景后答现实目标材料{原条目,A,原消息,出现.采用含义,*直接场景,
        容器,命中->目标节点,命中->编码,限定概念,类型,std::move(保护),std::move(有效预期)}};
} catch (const 推进中断& 中断) {
    using S = 场景后答现实目标状态;
    if (中断.状态 == 阶段::前提变化) return {S::前提已变化};
    if (中断.状态 == 阶段::资源延后) return {S::资源失败};
    if (中断.状态 == 阶段::停止未完成) return {S::停止};
    throw;
} catch (const std::bad_alloc&) { return {场景后答现实目标状态::资源失败}; }
  catch (const std::length_error&) { return {场景后答现实目标状态::资源失败}; }

void 接收需求认知服务::延后场景答复取用(稳定编码 M,稳定编码 A) {
    std::lock_guard 锁(实现_->锁);
    const auto 位置 = 实现_->进度.find(M);
    if (!有效(M) || !有效(A) || 位置 == 实现_->进度.end() || !位置->second.终结
        || 位置->second.观察.M != M || 位置->second.观察.U != A
        || 位置->second.观察.待取用场景答复 != A)
        throw std::logic_error("deferred scene answer delivery does not match the pending source");
    auto& 下次 = 位置->second.下次;
    下次 = (std::max)(下次,std::chrono::steady_clock::now()+std::chrono::seconds(5));
}

接收行动请求交接确认状态 接收需求认知服务::确认场景答复已取用(
    稳定编码 M,稳定编码 A,稳定编码 原条目) {
    using S=接收行动请求交接确认状态;
    using R=新正式整数补问答复状态;
    if (!有效(M) || !有效(A) || !有效(原条目)) return S::输入拒绝;
    try {
        const auto 读回=实现_->依赖.语言.读取已补场景期望值(原条目);
        if (读回.状态==R::资源失败) return S::资源失败;
        if (读回.状态==R::等待 || 读回.状态==R::正式材料暂不可用 || 读回.状态==R::前提已变化)
            return S::输入拒绝;
        if (读回.状态==R::结构不一致)
            throw std::logic_error("adopted scene answer cannot be verified");
        if (读回.状态!=R::已读取 || !读回.信息 || 读回.信息->被问信息!=原条目
            || 读回.信息->答复.答复!=A || 读回.信息->答复.原消息!=M || !读回.信息->答复.发送)
            return S::来源冲突;

        std::lock_guard 锁(实现_->锁);
        const auto 位置=实现_->进度.find(M);
        if (位置==实现_->进度.end() || !位置->second.终结 || 位置->second.观察.M!=M
            || 位置->second.观察.U!=A) return S::来源冲突;
        auto& 待办=位置->second.观察.待取用场景答复;
        if (!待办) return S::精确重复;
        if (待办!=A) return S::来源冲突;
        待办.reset();
        return S::已确认;
    } catch (const std::bad_alloc&) { return S::资源失败; }
      catch (const std::length_error&) { return S::资源失败; }
}
接收行动请求交接确认状态 接收需求认知服务::确认行动请求已交接(
    const 新行动请求承接来源& source) noexcept {
    using S=接收行动请求交接确认状态;
    if(!有效(source.需求来源.键.接收消息节点))return S::输入拒绝;
    try {
        std::lock_guard g(实现_->锁);
        const auto it=实现_->进度.find(source.需求来源.键.接收消息节点);
        if(it==实现_->进度.end()||it->second.观察.阶段!=阶段::已读回行动请求)return S::输入拒绝;
        auto& work=it->second;const auto& out=work.观察;
        if(out.M!=source.需求来源.键.接收消息节点||out.U!=source.需求来源.采用含义节点
            ||out.D!=source.被认知需求节点||out.H!=source.来源人类节点
            ||out.受请求者!=source.受请求者节点||out.需求来源!=std::optional{source.需求来源.键})
            return S::来源冲突;
        if(work.行动请求已交接)return S::精确重复;
        work.行动请求已交接=true;work.观察.待交接请求.reset();
        if(实现_->最近&&实现_->最近->M==out.M)实现_->最近->待交接请求.reset();
        return S::已确认;
    }catch(const std::bad_alloc&){return S::资源失败;}
    catch(const std::length_error&){return S::资源失败;}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"确认行动请求交接",L"认知请求交接进度不变量异常。");}
}

接收行动请求交接确认状态 接收需求认知服务::确认前置输入已接纳(const 新前置语言输入定位& p) noexcept {
    using S=接收行动请求交接确认状态;using P=实现::前置阶段;
    try {
        std::lock_guard g(实现_->锁);
        const auto i=实现_->进度.find(p.来源.接收消息节点);
        if(i==实现_->进度.end()||!i->second.定位)return S::输入拒绝;
        auto& w=i->second;
        if(w.定位!=std::optional{p})return S::来源冲突;
        const auto c=实现_->会话组.find(p.公开宿主会话);
        if(c==实现_->会话组.end()||c->second.封存||w.前置==P::已停用)return S::输入拒绝;
        // 来源人类为该消息的说话者（当前交互者），已随定位相等核对。
        if(c->second.语境.已绑定自我!=std::optional{p.自我存在节点}
            ||c->second.语境.语言!=p.语言节点||c->second.语境.现实根!=p.现实根场景)return S::来源冲突;
        if(w.前置==P::待筹办||w.前置==P::具名等待||w.前置==P::待正式词段解释
            ||w.前置==P::待重入||w.前置==P::转换已停用)return S::精确重复;
        if(w.前置!=P::待接纳||w.观察.U||w.观察.D)return S::输入拒绝;
        w.已确认结果.reset();
        w.前置=P::待筹办;w.观察.待交接前置输入.reset();
        if(实现_->最近&&实现_->最近->M==w.观察.M)实现_->最近=w.观察;
        return S::已确认;
    }catch(const std::bad_alloc&){return S::资源失败;}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"确认前置输入接纳",L"原M输入接纳不变量异常");}
}
接收行动请求交接确认状态 接收需求认知服务::确认前置输入已筹办(const 新任务前置语言输入结果& r) noexcept {
    using S=接收行动请求交接确认状态;using P=实现::前置阶段;using R=新前置语言读取状态;
    try {
        if((r.状态==R::已读取)!=r.材料.has_value()
            ||(r.材料&&(r.材料->定位!=r.原请求.输入||(!r.材料->可重入原认知&&r.材料->缺口组.empty()))))
            throw std::logic_error("preunderstanding result payload invalid");
        std::lock_guard g(实现_->锁);const auto& p=r.原请求.输入;
        const auto i=实现_->进度.find(p.来源.接收消息节点);
        if(i==实现_->进度.end()||!i->second.定位)return S::输入拒绝;
        auto& w=i->second;if(w.定位!=std::optional{p})return S::来源冲突;
        if(w.已确认结果&&*w.已确认结果==r&&w.前置!=P::待筹办)return S::精确重复;
        if(w.已确认结果&&w.前置!=P::待筹办)return S::来源冲突;
        const auto c=实现_->会话组.find(p.公开宿主会话);
        if(c==实现_->会话组.end()||c->second.封存||w.前置==P::已停用){w.前置=P::已停用;return S::输入拒绝;}
        if(w.前置!=P::待筹办||w.观察.U||w.观察.D)return S::输入拒绝;
        w.已确认结果=r;w.观察.待交接前置输入.reset();
        switch(r.状态) {
        case R::已读取:
            w.观察.前置输入等待材料=r.材料;
            w.前置=P::具名等待;
            if(r.材料->可重入原认知)
                w.前置=r.材料->正式词条准入 ? P::待正式词段解释 : P::待重入;
            w.观察.阶段=阶段::前置输入治理等待;w.终结=false;break;
        case R::转换已停用:
            w.前置=P::转换已停用;
            w.观察.阶段=阶段::转换已停用;
            w.观察.原因="前置语言转换已停用，保留同源请求和材料";
            break;
        case R::前提已变化:case R::停止取消:
            w.前置=P::待接纳;w.观察.待交接前置输入=p;w.观察.阶段=阶段::前置输入待治理;break;
        case R::来源停用:case R::输入不适用:w.前置=P::已停用;break;
        case R::资源失败:throw std::logic_error("preunderstanding resource failure requires engineering handling");
        default:throw std::logic_error("unknown preunderstanding result state");
        }
        w.下次=std::chrono::steady_clock::now();实现_->最近=w.观察;return S::已确认;
    }catch(const std::bad_alloc&){return S::资源失败;}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"确认前置输入筹办",L"实际筹办结果或进度不变量异常");}
}
std::optional<新前置有效分界目标> 接收需求认知服务::实现::读取当前分界缺口(
    const 新前置语言输入材料& 材料) const {
    using R=新语言分界工程状态;
    using F=新特征完整读取状态;
    const auto& 定位=材料.定位;
    if(材料.可重入原认知 || !定位.正式原文范围 ||
        std::none_of(材料.缺口组.begin(),材料.缺口组.end(),[](const auto& 项){
            return 项.种类==新前置语言缺口种类::角色原文待确认;
        })) return {};
    const auto 范围=依赖.语言.读取材料范围特征(*定位.正式原文范围);
    if(范围.状态==R::资源失败)资源();
    if(范围.状态==R::前提已变化 || 范围.状态==R::材料未就绪 || 范围.状态==R::未找到)漂移();
    if(范围.状态!=R::已完成 || !范围.信息)throw std::logic_error("formal segmentation range unavailable");
    const auto& 正式=范围.信息->范围;
    if(正式.定位.前置来源节点!=定位.前置来源节点 || 正式.定位.语言节点!=定位.语言节点
        || 正式.定位.起始标量!=定位.来源.原文起点 || 正式.定位.结束标量!=定位.来源.原文终点)
        throw std::logic_error("segmentation range does not belong to the original input");
    constexpr auto 槽=static_cast<std::size_t>(新语言范围特征种类::有效分界结果);
    const auto 特征=依赖.特征.读取特征完整保护(正式.特征节点组[槽]);
    if(特征.状态==F::资源失败)资源();
    if(特征.状态==F::前提已变化 || 特征.状态==F::特征不存在)漂移();
    if(特征.状态!=F::已读取 || !特征.信息 || 特征.信息->特征类型根!=范围.信息->特征类型组[槽])
        throw std::logic_error("formal segmentation result feature unreadable");
    if(特征.信息->特征.当前值)return {};
    return 新前置有效分界目标{正式.节点,特征.信息->特征类型根,正式.特征节点组[槽]};
}

新前置语言输入读取结果 接收需求认知服务::实现::读取前置材料内部(
    const 新前置语言输入定位& p,bool 使用正式准入,std::stop_token stop) {
    using R=新前置语言读取状态;
    auto& d=依赖;检查认知停止(stop);
    const auto pre=d.语言.读取前置来源(p.来源,d.外设);
    if(pre.状态==新语言分界工程状态::资源失败)资源();
    if(pre.状态==新语言分界工程状态::前提已变化)漂移();
    if(pre.状态!=新语言分界工程状态::已完成||!pre.信息)throw std::logic_error("retained input source unreadable");
    if(pre.信息->节点!=p.前置来源节点||pre.信息->固定文本材料!=p.固定文本材料||pre.信息->来源!=p.来源)
        return {R::输入不适用,{}};
    const auto m=d.外设.读取消息保护(p.来源.接收消息节点);
    if(m.状态==新外设事实状态::资源失败)资源();
    if(m.状态!=新外设事实状态::已完成||!m.消息)漂移();
    if(m.消息->来源.公开宿主会话!=p.公开宿主会话||m.消息->正文材料节点!=p.固定文本材料
        ||m.消息->UTF8正文!=pre.信息->固定UTF8原文)return {R::输入不适用,{}};
    using S = 新接收指代调用状态;
    const auto 角色 = d.语言.读取正式消息角色(p.来源.接收消息节点,新外设消息方向::接收);
    if (角色.状态 == S::资源失败) 资源();
    if (角色.状态 == S::前提已变化) 漂移();
    if (角色.状态 != S::已完成 || !角色.信息) throw std::logic_error("retained formal role unavailable");
    if (角色.信息->说话者 != p.来源人类节点 || 角色.信息->受话者 != p.自我存在节点)
        return {R::输入不适用,{}};
    if (使用正式准入) {
        if (!p.正式原文范围) throw std::logic_error("admitted input missing formal range");
        const auto 准入读回 = d.语言.读取当前接收词条准入(*p.正式原文范围, p.前置来源节点);
        using A = 新语言分界工程状态;
        switch (准入读回.状态) {
        case A::已完成: break;
        case A::资源失败: 资源();
        case A::未找到:
        case A::未初始化:
        case A::材料未就绪:
        case A::前提已变化: 漂移();
        default: throw std::logic_error("admitted input read rejected");
        }
        if (!准入读回.信息 || !std::holds_alternative<新语言词条准入定义>(准入读回.信息->定义))
            throw std::logic_error("admitted input missing word attachment");
    }
    检查认知停止(stop);
    return {R::转换已停用,{}};
}
新前置语言输入读取结果 接收需求认知服务::读取前置语言输入材料(const 新前置语言输入定位& p,std::stop_token stop) const {
    using R=新前置语言读取状态;using P=实现::前置阶段;
    try {
        bool 使用正式准入 = false;
        const auto 核工作=[&]() -> R {
            std::lock_guard g(实现_->锁);const auto c=实现_->会话组.find(p.公开宿主会话);
            if(c==实现_->会话组.end()||c->second.封存)return R::来源停用;
            if(c->second.语境.已绑定自我!=std::optional{p.自我存在节点}
                ||c->second.语境.语言!=p.语言节点||c->second.语境.现实根!=p.现实根场景)return R::输入不适用;
            const auto i=实现_->进度.find(p.来源.接收消息节点);
            if(i==实现_->进度.end()||i->second.定位!=std::optional{p}||i->second.观察.U||i->second.观察.D)return R::输入不适用;
            if(i->second.前置==P::已停用)return R::来源停用;
            if(i->second.前置==P::转换已停用)return R::转换已停用;
            使用正式准入 = i->second.观察.词条准入.has_value();
            return i->second.前置==P::待筹办 ? R::已读取 : R::前提已变化;
        };
        if(stop.stop_requested())return {R::停止取消,{}};
        const auto before=核工作();if(before!=R::已读取)return {before,{}};
        auto out=实现_->读取前置材料内部(p,使用正式准入,stop);
        const auto after=核工作();if(after!=R::已读取)return {after,{}};
        return out;
    }catch(const 推进中断& e){return {e.状态==阶段::停止未完成 ? R::停止取消 : e.状态==阶段::资源延后 ? R::资源失败 : R::前提已变化,{}};}
    catch(const std::bad_alloc&){return {R::资源失败,{}};}
    catch(const std::length_error&){return {R::资源失败,{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取前置输入材料",L"只读材料来源或内部结构不变量异常");}
}

新前置语言输入读取结果 接收需求认知服务::复读已筹办分界缺口(
    const 新前置语言输入材料& 材料,std::stop_token stop) const {
    using R=新前置语言读取状态;
    try {
        if(stop.stop_requested())return {R::停止取消,{}};
        const auto& p=材料.定位;
        const auto 读取工作状态=[&] {
            std::lock_guard 锁(实现_->锁);
            const auto c=实现_->会话组.find(p.公开宿主会话);
            if(c==实现_->会话组.end() || c->second.封存)return R::来源停用;
            const auto w=实现_->进度.find(p.来源.接收消息节点);
            if(!材料.有效分界缺口 || w==实现_->进度.end() || !w->second.已确认结果
                || !w->second.已确认结果->材料 || *w->second.已确认结果->材料!=材料)return R::输入不适用;
            if(w->second.前置==实现::前置阶段::已停用)return R::来源停用;
            if(w->second.前置==实现::前置阶段::转换已停用)return R::转换已停用;
            if(w->second.前置!=实现::前置阶段::具名等待)return R::输入不适用;
            return R::已读取;
        };
        const auto 前=读取工作状态();
        if(前!=R::已读取)return {前,{}};
        auto 当前=实现_->读取前置材料内部(p,false,stop);
        const auto 后=读取工作状态();
        return 后==R::已读取 ? std::move(当前) : 新前置语言输入读取结果{后,{}};
    }catch(const 推进中断& e){return {e.状态==阶段::资源延后 ? R::资源失败 : R::前提已变化,{}};}
    catch(const std::bad_alloc&){return {R::资源失败,{}};}
    catch(const std::length_error&){return {R::资源失败,{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"复读已筹办分界缺口",L"已确认的原M与分界范围无法读回");}
}

namespace {
struct 场景期望问材料 final {
    稳定编码 语言, 自我, 对端;
    std::string 容器词面, 特征词面;
    新出站整数所求规格 规格;
    新特征短语取材状态 短语状态;
    新特征短语角色材料 短语角色;
};

bool 核场景补问短语读据(const 新正式特征短语结果& 短语, 稳定编码 所求类型,
    std::vector<基础联合节点快照>& 保护) {
    using S = 新特征短语取材状态;
    switch (短语.状态) {
    case S::已读取: case S::材料未决: case S::未匹配:
        if (短语.状态 != S::未匹配 && 短语.角色.中心特征类型 != 所求类型) return false;
        并保护(保护,短语.完整保护);
        return true;
    case S::多义: case S::输入拒绝: return false;
    case S::前提已变化: 漂移();
    case S::资源失败: 资源();
    case S::停止: break;
    }
    throw std::logic_error("unexpected stop in scene expectation phrase read");
}

std::optional<场景期望问材料> 读取场景期望问成文材料(认知依赖& d,const 新外设消息信息& M,
    const 新值陈述信息& 条目,std::vector<基础联合节点快照>& 保护) {
    using A = 新语言含义采用状态;
    using R = 新接收指代调用状态;
    using C = 特征概念规则状态;
    using B = 基础结构操作状态;
    const auto 当前条目 = d.语言.按来源消息读取接收场景信息(M.消息节点);
    if (!当前条目 || 当前条目->陈述节点 != 条目.陈述节点 || 当前条目->期望值答复) return {};
    if (!当前条目->说话者调整需求 || 当前条目->内容.来源消息 != M.消息节点)
        throw std::logic_error("original scene demand has no exact message source");
    const auto& 依据 = *当前条目->说话者调整需求;
    const auto 角色 = d.语言.读取正式消息角色(M.消息节点,新外设消息方向::接收);
    if (角色.状态 == R::资源失败) 资源();
    if (角色.状态 == R::前提已变化 || 角色.状态 == R::引用失效 || 角色.状态 == R::未找到
        || 角色.状态 == R::材料未就绪) 漂移();
    if (角色.状态 != R::已完成 || !角色.信息)
        throw std::logic_error("original scene demand role evidence unreadable");
    const auto& 当时 = *角色.信息;
    if (!当时.受话者 || !当时.说话者 || 当时.事实 != 依据.原消息角色事实
        || 当时.内部交互场景 != 依据.内部交互场景 || 当时.说话者 != 当前条目->内容.说话者
        || 当时.消息.来源 != M.来源 || 当时.消息.正文材料节点 != M.正文材料节点
        || 当时.消息.场景节点 != M.场景节点 || 当时.消息.窗口节点 != M.窗口节点)
        漂移();
    const auto& 本文 = 当时.消息.UTF8正文;
    if (!新_语言类::严格UTF8字节串有效(本文))
        throw std::logic_error("scene demand message is not valid UTF8");
    const auto 长度 = static_cast<std::uint64_t>(std::ranges::count_if(本文,
        [](unsigned char 字节){ return (字节 & 0xc0u) != 0x80u; }));
    const 新接收认知来源键 原键{M.消息节点,0,长度,{}};
    const auto 原含义 = d.语言.读取正式接收统一含义(原键);
    if (原含义.状态 == A::资源失败) 资源();
    if (原含义.状态 == A::前提已变化 || 原含义.状态 == A::未找到) 漂移();
    if (原含义.状态 != A::已采用 || !原含义.信息 || 原含义.信息->节点 != 依据.解释定义
        || 原含义.信息->说话者 != 当时.说话者 || 原含义.信息->受话者 != 当时.受话者
        || 原含义.信息->原文材料 != M.正文材料节点 || 原含义.信息->网.所属语言场景 != 当前条目->内容.来源场景
        || !新_语言类::是场景调整需求复合含义(*原含义.信息))
        throw std::logic_error("scene demand compound source differs from original item");
    const auto& 网 = 原含义.信息->网;
    const auto 取项 = [&](std::int64_t 编号) -> const 新关系出现& {
        return *std::ranges::find(网.内容项组,编号,&新关系出现::编号);
    };
    const auto& 根 = std::get<新篇章组合>(取项(网.根.value().内容引用).内容);
    const auto& 后段 = 取项(根.有序子项组[1]);
    const auto 段 = std::ranges::max(后段.原文范围组,{},&新含义原文范围::长度);
    const auto& 目标项 = 取项(std::get<新内容算子>(后段.内容).内容引用组.front());
    const auto& 静态 = std::get<新静态含义单元>(目标项.内容);
    const auto& 名称 = std::get<新名称描述指称>(静态.主体);
    const auto& 特征 = std::get<新特征值谓项>(静态.谓项);
    if (段.起始 != 当前条目->内容.原文起点 || 段.起始 + 段.长度 != 当前条目->内容.原文终点
        || std::get<新绑定指称>(特征.特征类型).节点 != 依据.目标特征概念
        || 目标项.原文范围组.size() != 2)
        throw std::logic_error("scene demand spans differ from original item");
    auto 槽 = 目标项.原文范围组;
    std::ranges::sort(槽,{},&新含义原文范围::起始);
    const auto 原文 = 语言场景转换内部::解码语言场景原文(本文);
    if (!原文) throw std::logic_error("scene demand original material could not be decoded");
    const auto 词面 = [&](std::int64_t 起始,std::int64_t 结束) {
        return 语言场景转换内部::读取语言场景原文范围(*原文,
            {static_cast<std::size_t>(起始),static_cast<std::size_t>(结束)});
    };
    const auto 容器 = 词面(槽[0].起始,槽[0].起始 + 槽[0].长度);
    const auto 特征词 = 词面(槽[1].起始,槽[1].起始 + 槽[1].长度);
    auto 连接词 = 词面(槽[0].起始 + 槽[0].长度,槽[1].起始);
    const auto 起字 = 连接词.find_first_not_of(" \t");
    const auto 末字 = 连接词.find_last_not_of(" \t");
    if (容器 != 名称.名称 || 特征词.empty() || 起字 == std::string::npos
        || 连接词.substr(起字,末字 - 起字 + 1) != "中")
        throw std::logic_error("scene demand container is not the original target phrase");
    auto 特征名称 = 读入站名称(d,原含义.信息->语言,特征词);
    并保护(保护,特征名称.完整保护);
    std::optional<待完善特征概念结果> 唯一概念;
    for (const auto& 候选 : 特征名称.候选组) {
        const auto* 关系 = std::get_if<概念名称关系信息>(&候选);
        if (!关系) continue;
        auto 概念 = d.特征概念.按节点读取待完善特征概念(关系->概念节点);
        if (概念.状态 == C::资源失败) 资源();
        if (概念.状态 == C::前提已变化) 漂移();
        if (概念.状态 == C::值不存在) continue;
        if (概念.状态 != C::已完成 || !概念.信息 || !概念.节点快照)
            throw std::logic_error("scene expectation feature candidate unreadable");
        并保护(保护,{*概念.节点快照});
        if (概念.信息->已完善 || !概念.信息->I64声明上位
            || std::ranges::find(概念.信息->名称关系,关系->节点) == 概念.信息->名称关系.end()) continue;
        if (唯一概念) return {};
        唯一概念 = std::move(概念);
    }
    if (!唯一概念 || 唯一概念->信息->节点 != 依据.目标特征概念) return {};
    const auto& C证 = *唯一概念->信息;
    const auto 上位 = d.特征概念.读取特征概念定义保护(*C证.I64声明上位);
    if (上位.状态 == B::资源失败) 资源();
    if (上位.前提已变化 || 上位.状态 == B::节点不存在) 漂移();
    if (上位.状态 != B::已完成 || !上位.信息 || 上位.预期节点组.empty())
        throw std::logic_error("scene expectation parent feature unavailable");
    if (上位.信息->定义.材料类型 != 特征概念材料物理类型::I64标量 || !上位.信息->定义.单位
        || !有效(*上位.信息->定义.单位)) return {};
    并保护(保护,原含义.完整保护);
    并保护(保护,上位.预期节点组);
    if (后段.所用知识组.size() != 1) throw std::logic_error("scene demand feature phrase host unavailable");
    const auto 短语 = d.语言.读取正式特征短语(后段.所用知识组.front(),"C",本文,槽[1]);
    if (!核场景补问短语读据(短语,*C证.I64声明上位,保护)) return {};
    return 场景期望问材料{原含义.信息->语言,*当时.受话者,*当时.说话者,容器,特征词,
        {{},*C证.I64声明上位,*上位.信息->定义.单位,C证.节点,C证.采用来源,0,0,{},条目.陈述节点},
        短语.状态,短语.角色};
}

using 场景期望问模式材料 = std::pair<新语言表达模式结果,新语言结构概念结果>;
场景期望问模式材料 读取场景期望问正式模式(认知依赖& d,稳定编码 语言,
    std::vector<基础联合节点快照>& 保护) {
    std::vector<基础联合节点快照> 候选保护;
    const auto 模式组 = d.语言.枚举全部表达模式(语言,d.词,true,&候选保护);
    核陈述知识(模式组.状态);
    并保护(保护,候选保护);
    新语言结构概念结果 结构;
    const 新语言表达模式信息* 项 = nullptr;
    for (const auto& 候选 : 模式组.信息组) {
        if (候选.定义.模式标识 != "场景期望询问.容器特征") continue;
        auto 读 = d.语言.获取结构概念(候选.结构概念节点);
        核陈述知识(读.状态);
        if (!读.信息) throw std::logic_error("scene expectation mode structure unreadable");
        if (读.信息->定义.种子标识 != "SC-场景期望静态取值填项") continue;
        if (项) throw std::logic_error("scene expectation formal mode duplicated");
        项 = &候选;
        结构 = std::move(读);
    }
    if (!项)
        throw std::logic_error("formal scene expectation mode is absent or ambiguous");
    auto 模式 = d.语言.获取表达模式(项->节点,d.词);
    核陈述知识(模式.状态);
    if (!模式.信息 || 模式.完整保护.empty() || 模式.信息->语言节点 != 语言)
        throw std::logic_error("scene expectation formal mode evidence unavailable");
    if (模式.信息->定义 != 项->定义
        || 模式.信息->结构概念节点 != 项->结构概念节点) 漂移();
    核陈述知识(结构.状态);
    if (!结构.信息 || 结构.完整保护.empty()
        || 结构.信息->定义.种子标识 != "SC-场景期望静态取值填项" || !结构.信息->定义.句型展开
        || 结构.信息->定义.种类 != 新语言结构信息种类::特征值
        || 结构.信息->定义.细目 != 新语言结构目的细目::填项问)
        throw std::logic_error("scene expectation formal template unavailable");
    并保护(保护,模式.完整保护);
    并保护(保护,结构.完整保护);
    return {std::move(模式),std::move(结构)};
}

正式表达需求 形成场景期望问表达(const 场景期望问材料& 材料) {
    正式表达需求 表达;
    表达.表达对象 = 正式表达场景期望值{*材料.规格.场景需求来源,{},材料.规格.待完善字段,
        材料.规格.特征类型,材料.容器词面,材料.特征词面,true};
    表达.说话者 = {新指称类别::存在,材料.自我,{}};
    表达.受话者 = {新指称类别::存在,材料.对端,{}};
    return 表达;
}

std::optional<正式强类型角色取材> 取场景期望问角色(const 新语言结构含义角色& 角色,
    const 正式表达需求& 表达, 稳定编码 单位, std::int64_t 根, std::optional<std::string_view> 实际文面,
    std::span<const 新含义原文范围> 范围, bool 独立解释) {
    using P = 新语言知识参数角色;
    using C = 新语言知识角色类别;
    using X = 新指称类别;
    const auto& 所求 = std::get<正式表达场景期望值>(表达.表达对象);
    const auto 核文面 = [&](std::string_view 词) {
        return !独立解释 || (实际文面 == 词 && 范围.size() == 1);
    };
    switch (角色.参数角色) {
    case P::询求者:
    case P::受询者:
        if (实际文面 || !范围.empty()) return {};
        return 正式强类型角色取材{C::存在,角色.参数角色 == P::询求者 ? 表达.说话者 : 表达.受话者};
    case P::主体:
        if (!核文面(所求.目标词面)) return {};
        return 正式强类型角色取材{C::存在,新名称描述指称{所求.目标词面,{}}};
    case P::特征类型:
        if (!核文面(所求.特征词面)) return {};
        return 正式强类型角色取材{C::特征概念,新绑定指称{X::概念,所求.特征概念}};
    case P::特征值:
        if (!核文面("多少")) return {};
        return 正式强类型角色取材{C::查询特征值,新疑问代词实例{0,所求.上位类型,根,{}},{},单位};
    default:
        return {};
    }
}

正式模板成文结果 组织正式场景期望问(认知依赖& d,const 新外设消息信息& 原消息,const 新值陈述信息& 原条目,
    const 场景期望问材料& 材料,稳定编码 出站场景,std::vector<基础联合节点快照>& 保护,std::stop_token 停止) {
    using M = 表达模式匹配状态;
    using P = 新语言知识参数角色;
    const auto [模式,结构] = 读取场景期望问正式模式(d,材料.语言,保护);
    const auto& 定义 = 结构.信息->定义;
    const auto& 模板 = *定义.句型展开;
    const auto 询问根 = 模板.根.value().内容引用;
    const auto 表达 = 形成场景期望问表达(材料);
    正式模板绑定 绑定{定义.含义角色组,{},出站场景};
    for (const auto& 角色 : 定义.含义角色组) {
        auto 取材 = 取场景期望问角色(角色,表达,材料.规格.单位,询问根,std::nullopt,{},false);
        if (!取材 || !绑定.取材组.emplace(角色.局部编号,std::move(*取材)).second)
            throw std::logic_error("scene expectation template has unsupported role bindings");
    }
    const auto 网 = 实例化表达关系实例树(模板,{},{},绑定);
    if (!网) throw std::logic_error("scene expectation template could not be instantiated");
    const std::array 视图{正式含义模式视图{*模式.信息,模板,定义.含义角色组,false,true}};
    const auto 成文槽 = [&](const 新语言结构含义角色& 角色,const 正式成文角色材料& 取材)
        -> std::optional<std::string> {
        const auto* 指称 = std::get_if<新表达指称>(&取材);
        if (!指称) return {};
        if (角色.参数角色 == P::主体) {
            const auto* 描述 = std::get_if<新名称描述指称>(指称);
            if (描述 && 描述->名称 == 材料.容器词面) return 材料.容器词面;
        }
        if (角色.参数角色 == P::特征类型) {
            const auto* C = std::get_if<新绑定指称>(指称);
            if (C && C->节点 == 材料.规格.待完善字段) return 材料.特征词面;
        }
        return {};
    };
    auto 成文 = 按正式含义模板成文并回读(*网,视图,成文槽,[&](std::string_view 正文) {
        const auto 新鲜材料 = 读取场景期望问成文材料(d,原消息,原条目,保护);
        if (!新鲜材料 || 新鲜材料->规格 != 材料.规格 || 新鲜材料->短语状态 != 材料.短语状态
            || 新鲜材料->短语角色 != 材料.短语角色) return 正式含义文本解释结果{M::前提变化};
        const auto [回读模式,回读结构] = 读取场景期望问正式模式(d,新鲜材料->语言,保护);
        const auto 新鲜表达 = 形成场景期望问表达(*新鲜材料);
        const auto& 回读定义 = 回读结构.信息->定义;
        const auto& 回读模板 = *回读定义.句型展开;
        const auto 回读根 = 回读模板.根.value().内容引用;
        const std::array 独读视图{正式含义模式视图{*回读模式.信息,回读模板,回读定义.含义角色组,false,true}};
        return 解释正式关系实例树文本(正文,独读视图,[&](const 新语言结构含义角色& 角色,
            std::optional<std::string_view> 文面,std::span<const 新含义原文范围> 范围) {
            auto 取材 = 取场景期望问角色(角色,新鲜表达,新鲜材料->规格.单位,回读根,文面,范围,true);
            if (!取材 || 角色.参数角色 != P::特征类型) return 取材;
            const auto 短语 = d.语言.读取正式特征短语(回读模式.信息->节点,角色.局部编号,正文,范围.front(),停止);
            if (短语.状态 == 新特征短语取材状态::停止) 检查认知停止(停止);
            if (!核场景补问短语读据(短语,新鲜材料->规格.特征类型,保护)
                || 短语.状态 != 新鲜材料->短语状态 || 短语.角色 != 新鲜材料->短语角色)
                return std::optional<正式强类型角色取材>{};
            return 取材;
        },出站场景,nullptr,停止,0,true);
    },停止);
    if (成文.状态 != M::已完成 || !成文.独立回读) return 成文;
    auto& 独读 = *成文.独立回读;
    if (独读.模式 != 模式.信息->节点 || !正式含义语义等价(*网,独读.关系实例树))
        throw std::logic_error("scene expectation production readback disagrees with its source");
    auto& 实际网 = 独读.关系实例树;
    const auto 根 = std::ranges::find(实际网.内容项组,实际网.根.value().内容引用,&新关系出现::编号);
    if (根 == 实际网.内容项组.end() || !根->所用知识组.empty())
        throw std::logic_error("scene expectation readback lacks a clean formal root");
    根->所用知识组.push_back(独读.模式);
    并保护(保护,独读.关系读据);
    return 成文;
}
}

bool 接收需求认知服务::实现::续办正式场景期望问(const 新外设消息信息& 原消息,稳定编码 原条目,
    bool 原会话已封存,std::stop_token 停止) {
    using A = 新语言含义采用状态;
    using R = 新接收指代调用状态;
    using Q = 新语言问题建立状态;
    using F = 新外设事实状态;
    using O = 新外设输出队列状态;
    using S = 新正式发送原提问状态;
    auto& d = 依赖;
    if (停止.stop_requested()) return false;
    const auto 可发布_已加锁 = [&] {
        const auto 会话 = 会话组.find(原消息.来源.公开宿主会话);
        return !原会话已封存 && !停止.stop_requested() && 会话 != 会话组.end() && !会话->second.封存;
    };
    const auto 条目 = d.语言.按来源消息读取接收场景信息(原消息.消息节点);
    if (!条目) return false;
    if (条目->陈述节点 != 原条目 || !条目->说话者调整需求)
        throw std::logic_error("scene question pending item differs from original message");
    const auto& 依据 = *条目->说话者调整需求;
    const auto 当时角色 = d.语言.读取正式消息角色(原消息.消息节点,新外设消息方向::接收);
    if (当时角色.状态 == R::资源失败) 资源();
    if (当时角色.状态 == R::前提已变化 || 当时角色.状态 == R::未找到
        || 当时角色.状态 == R::材料未就绪 || 当时角色.状态 == R::引用失效) 漂移();
    if (当时角色.状态 != R::已完成 || !当时角色.信息)
        throw std::logic_error("scene question original roles unreadable");
    const auto& 角色 = *当时角色.信息;
    if (!角色.说话者 || !角色.受话者 || 角色.事实 != 依据.原消息角色事实
        || 角色.内部交互场景 != 依据.内部交互场景 || 角色.说话者 != 条目->内容.说话者
        || 角色.消息.来源 != 原消息.来源 || 角色.消息.正文材料节点 != 原消息.正文材料节点
        || 角色.消息.窗口节点 != 原消息.窗口节点 || 角色.消息.场景节点 != 原消息.场景节点
        || 条目->内容.交互场景 != 原消息.场景节点) 漂移();

    const auto 取留档 = [&]() -> std::optional<新出站具体表达信息> {
        auto 读取 = d.语言.读取正式场景期望问留档(原条目);
        if (读取.状态 == A::资源失败) 资源();
        if (读取.状态 == A::前提已变化) 漂移();
        if (读取.状态 == A::未找到) return {};
        if (读取.状态 != A::已采用 || !读取.信息 || 读取.信息->来源 != 原条目 || !读取.信息->整数所求)
            throw std::logic_error("scene question frozen record did not read back");
        return std::move(读取.信息);
    };
    auto 留档 = 取留档();
    if (!留档) {
        if (d.语言.读取出站具体表达(原条目))
            throw std::logic_error("scene question source is occupied by legacy evidence");
        if (原会话已封存 || 条目->期望值答复) return true;
        if (!d.本窗世界) throw std::logic_error("scene question focus provider is not configured");
        const auto 同窗关注 = [&](const 新自我关注交互场景保护& 关注) {
            if (!关注.已配置) throw std::logic_error("scene question focus protection is not configured");
            if (关注.前提已变化 || !关注.场景 || 关注.场景->场景 != 依据.内部交互场景
                || 关注.场景->来源.外设场景 != 原消息.场景节点 || 关注.场景->来源.外设窗口 != 原消息.窗口节点
                || 关注.场景->自我 != *角色.受话者 || 关注.场景->本窗对端 != *角色.说话者) return false;
            if (!关注.版本 || 关注.完整保护.empty())
                throw std::logic_error("scene question focus readback lacks guard");
            return true;
        };
        const auto 原关注 = d.本窗世界->读取自我关注交互场景保护();
        if (!同窗关注(原关注)) return false;
        std::vector<基础联合节点快照> 保护;
        auto 材料 = 读取场景期望问成文材料(d,原消息,*条目,保护);
        if (!材料) return false;
        新来源子场景结果 场景;
        {
            std::lock_guard 事务锁(锁);
            if (!可发布_已加锁() || 原关注.版本->load(std::memory_order_acquire) != 原关注.读到版本) return false;
            场景 = d.语言世界.建立或取得出站来源场景(原条目);
        }
        using C = 新来源子场景状态;
        if (场景.状态 == C::资源失败) 资源();
        if (场景.状态 == C::前提已变化) 漂移();
        if (!场景.信息 || (场景.状态 != C::已建立 && 场景.状态 != C::已存在))
            throw std::logic_error("scene question source scene establishment failed");
        if (场景.状态 == C::已建立) {
            保护.clear();
            材料 = 读取场景期望问成文材料(d,原消息,*条目,保护);
            if (!材料) return false;
        }
        并保护(保护,场景.完整保护);
        auto 成文 = 组织正式场景期望问(d,原消息,*条目,*材料,场景.信息->场景节点,保护,停止);
        using M = 表达模式匹配状态;
        if (成文.状态 == M::额度不足) 资源();
        if (成文.状态 == M::前提变化) 漂移();
        if (成文.状态 != M::已完成 || !成文.独立回读 || 停止.stop_requested()) return false;

        const auto 关注 = d.本窗世界->读取自我关注交互场景保护();
        if (!同窗关注(关注)) return false;
        并保护(保护,关注.完整保护);
        {
            std::lock_guard 事务锁(锁);
            if (!可发布_已加锁() || 关注.版本->load(std::memory_order_acquire) != 关注.读到版本) return false;
            const auto 写入 = d.语言.建立或取得正式场景期望问留档(场景.信息->场景节点,原条目,
                成文.独立回读->关系实例树,成文.正文,材料->规格,保护);
            if (写入.状态 == A::资源失败) 资源();
            if (写入.状态 == A::前提已变化) 漂移();
            if ((写入.状态 != A::已采用 && 写入.状态 != A::精确重复) || !写入.信息)
                throw std::logic_error("scene question frozen publication rejected a verified result");
        }
        留档 = 取留档();
        if (!留档) 漂移();
    }

    const auto 取Q = [&] {
        auto 问题 = d.语言.按出站来源读取问题(原条目);
        if (!问题) return 问题;
        const auto& 定义 = 问题->定义;
        if (!有效(问题->问题节点) || 定义.出站来源场景 != 留档->场景 || 定义.出站来源 != 原条目
            || 定义.交互场景 != 原消息.场景节点 || 定义.交互者 != *角色.说话者 || 定义.主体 != *角色.说话者
            || 定义.被问栏 != 依据.目标特征概念 || 定义.被问种类 != 新问题被问种类::场景期望值
            || 定义.场景需求 != 原条目 || 定义.分界目标 || 定义.整数短答规格 || 有效(定义.被认知需求)
            || 定义.提问时刻 <= 0)
            throw std::logic_error("scene question original frozen Q differs from source");
        return 问题;
    };
    auto 问题 = 取Q();
    if (!问题) {
        if (原会话已封存) return true;
        {
            std::lock_guard 事务锁(锁);
            if (!可发布_已加锁()) return false;
            const auto 时间 = UTC时钟适配器{}.读取当前UTC时间证据_v1({});
            if (!时间.成功()) throw std::logic_error("scene question UTC unavailable");
            const 新语言问题定义 定义{留档->场景,原条目,原消息.场景节点,*角色.说话者,{},
                *角色.说话者,依据.目标特征概念,时间.证据->UTC纳秒,新问题被问种类::场景期望值,{},{},原条目};
            const auto 写入 = d.语言.建立或取得出站问题(定义);
            if (写入.状态 == Q::前提已变化) 漂移();
            if (写入.状态 != Q::已建立 && 写入.状态 != Q::已存在 && 写入.状态 != Q::来源冲突)
                throw std::logic_error("scene question Q could not use its frozen expression");
        }
        问题 = 取Q();
        if (!问题) 漂移();
    }

    const auto 取O = [&]() -> std::optional<新外设消息信息> {
        auto 读取 = d.外设.读取关联问题输出保护(问题->问题节点);
        if (读取.状态 == F::资源失败) 资源();
        if (读取.状态 == F::未找到) return {};
        if (读取.状态 != F::已完成 || !读取.消息 || 读取.消息->窗口节点 != 原消息.窗口节点
            || 读取.消息->场景节点 != 原消息.场景节点 || 读取.消息->关联问题 != 问题->问题节点
            || 读取.消息->来源.公开宿主会话 != 原消息.来源.公开宿主会话
            || 读取.消息->来源.对话框标识 != 原消息.来源.对话框标识
            || 读取.消息->UTF8正文 != 留档->候选话语原文)
            throw std::logic_error("scene question O differs from frozen text or original window");
        return std::move(读取.消息);
    };
    const auto 取Send = [&](const 新外设消息信息& 输出) {
        auto 来源 = 输出.来源;
        来源.方向 = 新外设消息方向::发送;
        auto Send = d.外设.查找消息(来源);
        if (Send && (Send->来源 != 来源 || Send->对应输出消息节点 != 输出.消息节点
            || Send->场景节点 != 输出.场景节点 || Send->窗口节点 != 输出.窗口节点
            || Send->UTF8正文 != 输出.UTF8正文 || Send->正式记录时间.纳秒 < 输出.正式记录时间.纳秒))
            throw std::logic_error("scene question observed Send disagrees with its registered O");
        return Send;
    };
    auto 输出 = 取O();
    auto Send = 输出 ? 取Send(*输出) : std::nullopt;
    if (!Send) {
        if (原会话已封存) return true;
        const auto 窗口 = d.外设.读取对话框来源(原消息.窗口节点);
        if (!窗口) return false;
        if (窗口->定位.场景节点 != 原消息.场景节点 || 窗口->定位.窗口节点 != 原消息.窗口节点
            || 窗口->公开宿主会话 != 原消息.来源.公开宿主会话
            || 窗口->对话框标识 != 原消息.来源.对话框标识)
            throw std::logic_error("scene question attempted to move the frozen output to another window");
        std::optional<稳定编码> 回执O;
        {
            std::lock_guard 事务锁(锁);
            if (!可发布_已加锁()) return false;
            if (输出) Send = 取Send(*输出);
            if (!Send) {
                const auto 入列 = d.外设.提交输出({窗口->定位,留档->候选话语原文,{},{},问题->问题节点});
                if (入列.状态 == O::资源失败) 资源();
                if (入列.状态 == O::来源不存在) 漂移();
                if ((入列.状态 != O::已入列 && 入列.状态 != O::已复用) || !入列.消息)
                    throw std::logic_error("scene question queue rejected frozen source");
                回执O = 入列.消息->消息节点;
            }
        }
        if (!Send) {
            auto 后读 = 取O();
            if (!后读) 漂移();
            if (后读->消息节点 != 回执O || (输出 && 输出->消息节点 != 后读->消息节点))
                throw std::logic_error("scene question O identity changed on replay");
            输出 = std::move(后读);
            Send = 取Send(*输出);
            if (!Send) return false;
        }
    }
    if (停止.stop_requested()) return false;
    std::optional<新正式发送原提问答复读据> 答复读据;
    auto 正式 = d.语言.读取正式发送原提问(Send->消息节点,&答复读据);
    if (正式.状态 == S::未找到) {
        const auto 同步 = d.语言.同步正式发送原提问(Send->消息节点);
        if (同步.状态 == S::未找到 || 同步.状态 == S::前提已变化) return false;
        if (同步.状态 == S::资源失败) 资源();
        if (同步.状态 != S::已完成)
            throw std::logic_error("actual Send cannot be associated with valid scene question");
        正式 = d.语言.读取正式发送原提问(Send->消息节点,&答复读据);
    }
    if (正式.状态 == S::资源失败) 资源();
    if (正式.状态 == S::前提已变化 || 正式.状态 == S::未找到) return false;
    if (正式.状态 != S::已完成 || !正式.信息 || !输出 || !答复读据
        || 答复读据->原问题 != 问题->问题节点 || !答复读据->所求项节点
        || 答复读据->内部交互场景 != 依据.内部交互场景
        || 正式.信息->发送M != Send->消息节点 || 正式.信息->对应O != 输出->消息节点
        || 正式.信息->外设场景 != 原消息.场景节点 || 正式.信息->外设窗口 != 原消息.窗口节点
        || 正式.信息->原提问.节点 != 留档->节点 || 正式.信息->原提问.来源 != 原条目
        || 正式.信息->原提问.候选话语原文 != 留档->候选话语原文
        || 正式.信息->原提问.整数所求 != 留档->整数所求
        || 正式.信息->所求项.所求角色 != 新正式所求项角色::场景期望值
        || 正式.信息->所求项.询问者 != *角色.受话者 || 正式.信息->所求项.受询者 != *角色.说话者
        || 正式.信息->所求项.被询特征类型 != 依据.目标特征概念
        || 正式.信息->所求项.待求类型概念 != 留档->整数所求->特征类型)
        throw std::logic_error("actual scene question Send failed independent association readback");
    return true;
}

新来话模式段结果 接收需求认知服务::读取来话模式段(const 新来话模式段& q,std::stop_token stop) const try {
    using R=新前置语言读取状态;
    using P=新来话模式工序;
    using K=新语言知识状态;
    const auto& p=q.定位;
    auto& d=实现_->依赖;
    const auto 核源=[&]() -> R {
        检查认知停止(stop);
        {
            std::lock_guard 锁(实现_->锁);
            const auto i=实现_->会话组.find(p.外设来源.公开宿主会话);
            if(i==实现_->会话组.end()||i->second.封存)return R::来源停用;
            const auto& ctx=i->second.语境;
            if(ctx.已绑定自我!=p.自我存在节点||ctx.现实根!=p.现实根||ctx.语言!=p.语言节点)return R::前提已变化;
        }
        const auto ext=d.外设.读取消息保护(p.来源.接收消息节点);
        if(ext.状态==新外设事实状态::资源失败)return R::资源失败;
        if(ext.状态==新外设事实状态::未找到)return R::来源停用;
        if(ext.状态==新外设事实状态::未就绪)return R::前提已变化;
        if(ext.状态!=新外设事实状态::已完成||!ext.消息)throw std::logic_error("inbound external source invalid");
        const auto& m=*ext.消息;
        if(m.来源!=p.外设来源||m.来源.方向!=新外设消息方向::接收||m.场景节点!=p.外设场景
            ||m.窗口节点!=p.窗口||m.正文材料节点!=p.固定文本材料||m.接纳会话绑定人!=p.接纳绑定人
            ||p.来源!=新接收认知来源键{m.消息节点,0,标量数(m.UTF8正文),{}})return R::前提已变化;
        const auto pre=d.语言.读取前置来源(p.来源,d.外设);
        using F=新语言分界工程状态;
        if(pre.状态==F::未找到)return R::来源停用;
        if(pre.状态==F::资源失败)return R::资源失败;
        if(pre.状态==F::前提已变化)return R::前提已变化;
        if(pre.状态!=F::已完成||!pre.信息)throw std::logic_error("inbound retained original invalid");
        if(pre.信息->来源!=p.来源||pre.信息->节点!=p.前置来源节点
            ||pre.信息->固定文本材料!=p.固定文本材料||pre.信息->固定UTF8原文!=m.UTF8正文)return R::前提已变化;
        return R::已读取;
    };
    if(auto s=核源();s!=R::已读取)return {s};
    if((q.工序==P::全集)==bool(q.前段)||(q.前段&&(!q.前段->库||q.前段->定位!=p)))
        throw std::logic_error("inbound segment identity mismatch");
    if(q.工序==P::词出现复核 || q.工序==P::称名复核) {
        auto r=来话词出现::复核(q,d.语言,d.词,d.存在概念,d.特征概念,d.名称,d.特征,d.特征值,stop);
        if (r.状态!=R::已读取) return r;
        if (auto s=核源();s!=R::已读取) return {s};
        return r;
    }
    if(q.工序==P::复核) {
        const auto& 库=*q.前段->库;
        if(!库.保护||!库.可复用)throw std::logic_error("incomplete inbound material for review");
        if(!核来话保护(全局基础数据集.核验联合节点预期(*库.保护)))return {R::前提已变化};
        if(auto s=核源();s!=R::已读取)return {s};
        return {R::已读取,q.前段,{}};
    }
    auto 库=q.前段 ? std::make_shared<来话模式库>(*q.前段->库) : std::make_shared<来话模式库>();
    std::optional<P> next;
    const auto 核知识=[](K s){
        if(s==K::工程未完成||s==K::额度不足)资源();
        if(s==K::读取漂移)漂移();
    };
    const auto 开始=std::chrono::steady_clock::now();
    if(q.工序==P::全集) {
        库->全集=枚举本次模式(d,p.语言节点,false);
        核知识(库->全集->列表.状态);
        std::set<稳定编码> 已见;
        for(const auto& 模式:库->全集->列表.信息组)
            if(已见.insert(模式.结构概念节点).second)库->顺序.push_back(模式.结构概念节点);
        next=库->顺序.empty()?P::模板:P::结构;
    } else if(q.工序==P::模板) {
        if(!库->全集 || 库->模板 || 库->结构.size()!=库->顺序.size())
            throw std::logic_error("inbound template cursor invalid");
        // 单关系和组合的正式结构均带展开，布局2仅带操作。局部短语独立保留。
        // 使用同一次语种全集及逐项独读，不再二次枚举。交付前仍联合核同两者的读据。
        auto 子集=std::make_shared<来话枚举结果>();
        const auto& 全=库->全集->列表;
        子集->列表.状态=全.状态;
        子集->列表.受阻节点组=全.受阻节点组;
        for(const auto& m:全.信息组) {
            检查认知停止(stop);
            const auto& s=*库->结构.at(m.结构概念节点);
            if(s.状态!=K::已完成 || !s.信息) {
                子集->列表.状态=s.状态;
                子集->列表.信息组.clear();
                break;
            }
            if(s.信息->定义.句型展开)子集->列表.信息组.push_back(m);
        }
        if(子集->列表.状态==K::已完成 && 子集->列表.信息组.size()==全.信息组.size())
            库->模板=库->全集;
        else {
            子集->列表.局部短语组=全.局部短语组;
            子集->保护=库->全集->保护;
            库->模板=std::move(子集);
        }
    } else {
        if(q.工序!=P::结构||!库->全集||库->模板||库->结构.size()>=库->顺序.size())
            throw std::logic_error("inbound structure cursor invalid");
        // 新词、陈述等也可能改变语种的入向成员。发现本批发现范围已过期就让出，
        // 局部未变仍要按原顺序读完结构、汇合全部保护，并在消费前重新核验。
        const auto& 目录=库->全集->保护;
        const auto 语种=std::ranges::find_if(目录,[&](const auto& n){
            return n.结构.节点.编码==p.语言节点;
        });
        if (语种!=目录.end() && !核来话保护(全局基础数据集.核验联合节点预期({*语种}))) {
            if (auto s=核源();s!=R::已读取) return {s};
            return {R::前提已变化};
        }
        const auto end=(std::min)(库->顺序.size(),库->结构.size()+32);
        const auto begin=库->结构.size();
        const auto 组=std::span<const 稳定编码>(库->顺序).subspan(begin,end-begin);
        auto 段=d.语言.读取结构概念段(组,stop);
        检查认知停止(stop);
        if (段.size()!=组.size()) throw std::logic_error("incomplete inbound concept segment");
        for(auto i=begin;i<end;++i) {
            检查认知停止(stop);
            const auto id=库->顺序[i];
            auto r=std::make_shared<新语言结构概念结果>(std::move(段[i-begin]));
            核知识(r->状态);
            if(r->状态==K::已完成&&(!r->信息||r->信息->节点!=id))throw std::logic_error("inbound concept identity mismatch");
            if(!库->结构.emplace(id,std::move(r)).second)throw std::logic_error("inbound duplicate structure");
        }
        next=end<库->顺序.size()?P::结构:P::模板;
    }
    if(!next) 汇合模式保护(*库,stop);
    if(auto s=核源();s!=R::已读取)return {s};
    try {
        const auto ms=std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-开始);
        (void)记录运行日志(L"接收需求认知",L"来话分段读取",
            L"M="+std::to_wstring(p.来源.接收消息节点.值)+L" phase="+std::to_wstring(int(q.工序))
            +L" cursor="+std::to_wstring(库->结构.size())+L"/"+std::to_wstring(库->顺序.size())
            +L" ms="+std::to_wstring(ms.count()));
    } catch (const std::bad_alloc&) { /* 读段本身已完成。 */ }
    return {R::已读取,std::make_shared<新来话模式材料>(新来话模式材料{p,std::move(库)}),next};
} catch(const 推进中断& e) {
    using R=新前置语言读取状态;
    if(e.状态==阶段::停止未完成)return {R::停止取消};
    if(e.状态==阶段::前提变化)return {R::前提已变化};
    if(e.状态==阶段::资源延后)return {R::资源失败};
    throw;
} catch(const std::bad_alloc&) {return {新前置语言读取状态::资源失败};}
  catch(const std::length_error&) {return {新前置语言读取状态::资源失败};}

std::string 接收需求认知服务::读取关系学习观察(稳定编码 m,const 新_任务类& 任务) const {
    std::string 观察;
    稳定编码 D{},T{};
    {
        std::lock_guard 锁(实现_->锁);
        const auto i=实现_->进度.find(m);
        if(i==实现_->进度.end())return {};
        观察=i->second.关系学习观察;
        D=i->second.学习需求;
        T=i->second.学习任务;
    }
    if(!有效(T))return 观察;
    const auto t=任务.获取任务(T);
    const auto v=任务.获取任务虚拟存在(T);
    if(!t || !v || t->需求节点!=D || t->节点!=T || v->任务节点!=T
        || t->任务虚拟存在节点!=v->节点 || t->当前状态!=v->当前状态)return 观察+" task=unconfirmed";
    return 观察+" Vt="+std::to_string(v->节点.值)+" state="+std::to_string(std::int64_t(t->当前状态))
        +" resolvedBeforeExecution="+(t->当前状态==新任务状态::未执行但目标已满足 && !t->最近执行实例节点 ? "1" : "0");
}

// 仅在自我核收完本条来话的完整模式库后调用。内层名词中心与外层所限定的
// 实参占用同一原文位置。外层的疑问槽决定投影，不把内层省去的名称当作答案。
新前置语言读取状态 接收需求认知服务::交付关系学习(const 新来话模式段& q,
    const 新来话模式段结果& r,新_学习类& 学习,新_任务类& 任务,新学习激活定位& 提示,std::stop_token stop) try {
    提示={};
    using S=统一关系状态;
    using R=新前置语言读取状态;
    using K=新语言知识状态;
    using M=表达模式匹配状态;
    using C=新语言知识角色类别;
    using F=新外设事实状态;
    const auto& p=q.定位;
    auto& d=实现_->依赖;
    if(!d.本窗世界 || !r.材料 || r.材料->定位!=p || !r.材料->库 || !r.材料->库->模板)
        return R::已读取;
    const auto& 库=*r.材料->库;
    const auto id=p.来源.接收消息节点;
    const auto msg=d.外设.读取消息保护(id);
    if(msg.状态==F::资源失败)return R::资源失败;
    if(!msg.消息 || msg.消息->来源!=p.外设来源 || msg.消息->窗口节点!=p.窗口
        || msg.消息->正文材料节点!=p.固定文本材料)return R::前提已变化;
    const auto& 原文=msg.消息->UTF8正文;
    const 关系概念类 定义;
    const 关系处理服务 关系(定义,d.存在,d.特征);
    const auto 核匹配=[](表达模式匹配结果 m){
        if(m.状态==M::额度不足)资源();
        if(m.状态==M::停止 || m.状态==M::前提变化)漂移();
        if(m.状态!=M::已完成)throw S::未支持;
        return m;
    };
    // 先筛有正式待求外参的单关系填问。普通陈述不枚举历史来源，不登记学习。
    struct 叶 {
        const 新语言表达模式信息& 文;
        const 新语言结构概念信息& 义;
        正式句式句型对应项 项;
        std::string 入,出;
        bool 定中=false;
    };
    std::vector<叶> 叶组;
    bool 含问=false;
    for(const auto& m:库.模板->列表.信息组) {
        检查认知停止(stop);
        const auto& sc=*库.结构.at(m.结构概念节点);
        if(!sc.信息 || !有效(sc.信息->基础句型))continue;
        const auto& a=*sc.信息;
        const auto& g=*a.定义.句型展开;
        const bool 问=a.定义.细目==新语言结构目的细目::填项问;
        if(问) {
            const auto* op=std::get_if<新内容算子>(&g.内容项组.front().内容);
            if(g.内容项组.size()!=2 || !op || op->态度种类!=新态度种类::询问
                || op->确认范围!=新确认范围::填项内容)continue;
        } else if(g.内容项组.size()!=1 || a.定义.细目!=新语言结构目的细目::陈述)continue;
        auto 读=读取单关系句型对应(m,sc);
        if(读.状态!=S::已读取 || 读.项组.size()!=1)continue;
        auto& 项=读.项组.front();
        if(项.局部槽位.size()!=2 || !项.明确未知位.empty() || !项.限域位.empty())continue;
        if(问) {
            if(核匹配(匹配正式表达模式(原文,m,false,stop)).候选组.empty())continue;
            含问=true;
        }
        叶组.push_back({m,a,std::move(项),{},{}});
    }
    if(!含问)return R::已读取;
    std::optional<新接收统一含义> 原问;
    const auto 记=[&](std::string s,稳定编码 sc={},稳定编码 首={},稳定编码 D={},稳定编码 T={}) {
        std::lock_guard 锁(实现_->锁);
        if(auto i=实现_->进度.find(id);i!=实现_->进度.end() && i->second.待收==q) {
            i->second.关系学习观察=std::move(s);
            i->second.问义批次=r.材料;
            i->second.组合问=std::move(原问);
            if(有效(sc)){i->second.已交付结构=sc;i->second.首次用途=首;}
            if(有效(T)){i->second.学习任务=T;i->second.学习需求=D;}
        }
    };
    if(!库.保护 || 库.保护->empty() || !库.模板->列表.受阻节点组.empty()) {
        记("模式范围不完整");return R::已读取;
    }
    const auto 语法=d.语言.枚举全部语法规则(p.语言节点);
    if(语法.状态==K::工程未完成 || 语法.状态==K::额度不足)return R::资源失败;
    if(语法.状态!=K::已完成 || 语法.完整保护.empty()){记("语法范围未完成");return R::已读取;}
    const auto 基础=定义.按底册编号读取关系定义("B001-1");
    if(基础.状态==S::资源失败)return R::资源失败;
    if(基础.状态!=S::已读取 || 基础.闭包.size()!=1){记("关系未就绪");return R::已读取;}
    const auto& 规格=基础.闭包.front();
    for(auto& x:叶组) {
        if(x.项.关系!=规格.身份)continue;
        for(const auto& [位,名]:x.项.局部槽位) {
            if(位==规格.输入位)x.入=名;
            if(位==规格.输出位)x.出=名;
        }
        if(x.入.empty() || x.出.empty() || x.入==x.出)throw S::结构不一致;
        // 限定先于中心必须明确来自定中语法。一般先后、主谓或同一对象不能充当此依据。
        for(const auto& g:语法.信息组) {
            if(!g.定义.角色先后 || !g.定义.依据语法规则 || g.定义.角色先后->前角色!=x.入
                || g.定义.角色先后->后角色!=x.出 || std::ranges::find(x.文.定义.适用语法编号组,
                    g.定义.编号)==x.文.定义.适用语法编号组.end())continue;
            const auto b=std::ranges::find(语法.信息组,*g.定义.依据语法规则,&新语言语法规则信息::节点);
            if(b!=语法.信息组.end() && b->定义.编号=="GR-O03")x.定中=true;
        }
    }
    struct 嵌套 {
        const 叶 *内,*外;
        std::string_view 首,中,末;
    };
    const auto 切分=[&](std::string_view 文,bool 问) {
        std::vector<嵌套> 组;
        for(const auto& 外:叶组) {
            if(外.入.empty() || 外.定中 || (外.项.用途==新表达用途::疑问)!=问)continue;
            if(!问 && 读取双槽陈述是否嵌入(外.文.定义).value_or(true))continue;
            const auto 外组=核匹配(匹配正式表达模式(文,外.文,false,stop));
            for(const auto& m:外组.候选组) {
                const auto 词=绑定正式模式局部角色(外.文.定义,m.材料);
                if(!词 || 词->size()!=2 || !词->contains(外.入) || !词->contains(外.出))continue;
                const auto 中心=词->at(外.入);
                for(const auto& 内:叶组) {
                    if(!内.定中 || 内.项.用途!=新表达用途::陈述)continue;
                    const auto 候=核匹配(问 ? 匹配正式表达缺项(中心,内.文,内.义.定义.含义角色组,false,stop)
                        : 匹配正式表达模式(中心,内.文,false,stop));
                    for(const auto& c:候.候选组) {
                        const auto a=绑定正式模式局部角色(内.文.定义,c.材料);
                        if(!a || !a->contains(内.入) || a->at(内.入).empty())continue;
                        const auto b=a->contains(内.出)?a->at(内.出):std::string_view{};
                        if(b.empty()!=问)continue;
                        组.push_back({&内,&外,a->at(内.入),b,词->at(外.出)});
                    }
                }
            }
        }
        return 组;
    };
    const auto 询=切分(原文,true);
    if(询.size()!=1) {
        if(!询.empty())记("询问有多种限定作用域");
        return R::已读取;
    }
    const auto& 问=询.front();
    const auto 结构=问.内->义.节点;
    const auto 给定="0/"+问.内->入,中位="0/"+问.内->出,待求="1/"+问.外->出;
    std::vector<稳定编码> 旧;
    std::set<稳定编码> 已交付;
    {
        std::lock_guard 锁(实现_->锁);
        for(const auto& [m,w]:实现_->进度) {
            if(m==id || w.公开宿主会话!=p.外设来源.公开宿主会话)continue;
            旧.push_back(m);
            if(w.已交付结构==结构)已交付.insert(w.首次用途);
        }
    }
    const auto 记录=d.外设.读取场景当前及指定接收记录(
        std::span<const std::string>(&p.外设来源.公开宿主会话,1),旧);
    if(记录.状态==F::资源失败)return R::资源失败;
    if(记录.状态!=F::已完成){记("同窗来源范围未完成");return R::已读取;}
    std::vector<std::pair<const 新外设消息信息*,嵌套>> 说明;
    for(const auto& m:记录.消息组) {
        if(m.窗口节点!=p.窗口 || m.来源.公开宿主会话!=p.外设来源.公开宿主会话
            || m.来源.对话框标识!=p.外设来源.对话框标识 || m.来源.来源序号>=p.外设来源.来源序号)continue;
        auto v=切分(m.UTF8正文,false);
        if(v.empty())continue;
        if(v.size()!=1){记("先行说明限定范围不唯一 M="+std::to_string(m.消息节点.值)
            +" count="+std::to_string(v.size()));return R::已读取;}
        if(v.front().内->义.节点==结构)说明.emplace_back(&m,v.front());
    }
    std::string 据="M="+std::to_string(id.值)+" SC="+std::to_string(结构.值)+" R="+std::to_string(规格.身份.值)
        +" given="+给定+" shared="+中位+" sought="+待求+" sources=";
    for(const auto& x:说明)据+=std::to_string(x.first->消息节点.值)+",";
    if(说明.size()<2){记(据+" 说明不足");return R::已读取;}
    const 新外设消息信息* 首问= &*msg.消息;
    auto 用途=问;
    if(!已交付.empty()){
        if(已交付.size()!=1){记(据+" 用途来源冲突");return R::已读取;}
        const auto it=std::ranges::find(记录.消息组,*已交付.begin(),&新外设消息信息::消息节点);
        if(it==记录.消息组.end() || it->窗口节点!=p.窗口 || it->来源.公开宿主会话!=p.外设来源.公开宿主会话
            || it->来源.对话框标识!=p.外设来源.对话框标识 || it->来源.来源序号>=p.外设来源.来源序号) {
            记(据+" 首问来源未取得");return R::已读取;
        }
        const auto v=切分(it->UTF8正文,true);
        if(v.size()!=1 || v.front().内!=问.内 || v.front().外!=问.外){
            记(据+" 首问角色未对齐");return R::已读取;
        }
        首问=&*it;
        用途=v.front();
    }
    据+=" purpose="+std::to_string(首问->消息节点.值);
    // 模式核收发生在普通解释保存之前。为同一接收事实取得语言来源，不制造业务对象。
    const auto 备源=[&](稳定编码 m) {
        const auto 场=d.语言世界.建立或取得接收来源场景(m);
        if(场.状态==新来源子场景状态::资源失败)资源();
        if(场.状态==新来源子场景状态::前提已变化)漂移();
        return (场.状态==新来源子场景状态::已存在 || 场.状态==新来源子场景状态::已建立)
            && 场.信息 && 场.信息->来源节点==m;
    };
    if(!备源(id) || !std::ranges::all_of(说明,[&](const auto& v){return 备源(v.first->消息节点);})) {
        记(据+" 语言来源未就绪");return R::已读取;
    }
    稳定编码 实参{},询问者{},受询者{},问场{};
    std::string 环节;
    const auto 复核=[&]() -> 多例关系对齐结果 {
        if(!核准待派来话段(q) || stop.stop_requested())throw S::前提已变化;
        多例关系对齐结果 a{S::已读取};
        a.局部角色={给定,中位,待求};
        a.保护=*库.保护;
        并保护(a.保护,语法.完整保护);
        并保护(a.保护,基础.读据);
        接收专名读取器 专名(d,p.现实根,stop);
        std::optional<稳定编码> 提问人;
        const auto 取=[&](const 新外设消息信息& 原,const 嵌套& x,bool 是问) {
            const auto m=原.消息节点;
            环节="role-"+std::to_string(m.值);
            const auto 角=d.语言.读取正式消息角色(m,新外设消息方向::接收);
            if(角.状态==新接收指代调用状态::资源失败)throw S::资源失败;
            if(角.状态!=新接收指代调用状态::已完成 || !角.信息 || !角.信息->事实
                || !角.信息->说话者 || 角.信息->受话者!=p.自我存在节点 || !同消息(角.信息->消息,原))
                throw S::未绑定;
            if(提问人 && 提问人!=角.信息->说话者)throw S::定义冲突;
            提问人=角.信息->说话者;
            环节="scene-"+std::to_string(m.值);
            auto 场=d.语言世界.读取接收来源场景(m);
            if(场.状态==新来源子场景状态::资源失败)throw S::资源失败;
            if(场.状态!=新来源子场景状态::已存在 || !场.信息 || 场.信息->来源节点!=m)throw S::依赖未就绪;
            并保护(a.保护,场.完整保护);
            auto 外=d.外设.读取消息保护(m);
            if(外.状态==F::资源失败)throw S::资源失败;
            if(!外.消息 || !同消息(*外.消息,原))throw S::前提已变化;
            并保护(a.保护,外.完整保护);
            关系组合样本 样{m,原.正文材料节点,场.信息->场景节点,x.外->文.节点};
            样.子模式.push_back(x.内->文.节点);
            const auto 读=[&](const 叶& y,const std::string& 槽,std::string_view 字) {
                环节="bind-"+std::to_string(m.值)+"/"+槽;
                const auto& 组=y.义.定义.含义角色组;
                const auto i=std::ranges::find(组,槽,&新语言结构含义角色::局部编号);
                if(i==组.end() || 字.empty())throw S::未绑定;
                const auto 偏移=字.data()-原.UTF8正文.data();
                const auto 开始=偏移 ? static_cast<std::int64_t>(标量数(原.UTF8正文.substr(0,偏移))) : 0;
                std::vector<新含义原文范围> 范围{{开始,static_cast<std::int64_t>(标量数(std::string(字)))}};
                bool 多义=false;
                const auto 参=读取陈述角色(d,p.语言节点,专名,a.保护,多义,*i,字,范围,角.信息->说话者,角.信息->受话者);
                if(多义)throw S::候选多义;
                if(!参 || 参->类别!=C::存在 || !正式模板角色材料符合(*i,*参))throw S::未绑定;
                const auto* b=std::get_if<新绑定指称>(&参->材料);
                if(!b || b->类别!=新指称类别::存在 || !有效(b->节点))throw S::类型不适用;
                样.绑定.emplace_back(*b);
                样.角色出现.push_back(std::move(范围));
                return b->节点;
            };
            const auto e=读(*x.内,x.内->入,x.首);
            const auto 验=[&](const 叶& y,std::vector<统一关系绑定> 绑定) {
                环节="type-"+std::to_string(m.值);
                for(const auto& z:绑定)环节+="/"+std::to_string(std::get<稳定编码>(z.值).值);
                const auto 用=关系.核验含义已知外参(y.项.关系,std::move(绑定));
                if(用.状态!=S::已读取)throw 用.状态;
                并保护(a.保护,用.正式读据);
            };
            if(是问) {
                验(*x.内,{{规格.输入位,e}});
                if(m==id){
                    if(有效(实参) && 实参!=e)throw S::前提已变化;
                    实参=e;
                    询问者=*角.信息->说话者;
                    受询者=*角.信息->受话者;
                    问场=场.信息->场景节点;
                }
                a.用途来源=std::move(样);
                return;
            }
            const auto b=读(*x.内,x.内->出,x.中),c=读(*x.外,x.外->出,x.末);
            验(*x.内,{{规格.输入位,e},{规格.输出位,b}});
            验(*x.外,{{规格.输入位,b},{规格.输出位,c}});
            const auto 映射=[&](const 叶& 端,const auto& 入,const auto& 出,std::size_t 顺位) {
                auto 项=端.项;
                项.有序路径={0,顺位};
                for(auto& [位,槽]:项.局部槽位) {
                    if (位==规格.输入位) 槽=入;
                    else if (位==规格.输出位) 槽=出;
                    else throw S::结构不一致;
                }
                if(a.样本.empty())a.子项.push_back(项);
                else {
                    const auto& 首=a.子项.at(顺位);
                    if(首.关系!=项.关系 || 首.句型!=项.句型 || 首.局部槽位!=项.局部槽位)throw S::定义冲突;
                }
            };
            映射(*x.内,给定,中位,0);
            映射(*x.外,中位,待求,1);
            a.样本.push_back(std::move(样));
        };
        取(*msg.消息,问,true);
        if(首问->消息节点!=id)取(*首问,用途,true);
        for(const auto& [m,x]:说明)取(*m,x,false);
        if(std::ranges::all_of(a.样本,[&](const auto& x){return x.绑定==a.样本.front().绑定;}))throw S::范围未完成;
        环节="protection";
        if(!核来话保护(全局基础数据集.核验联合节点预期(a.保护)))throw S::前提已变化;
        环节="adopt";
        return a;
    };
    auto f=d.本窗世界->获取事实服务引用();
    const auto 学=复合关系学习入口::采用对齐(p.语言节点,结构,给定,待求,f,定义,学习,任务,复核,stop);
    据+=" input="+std::to_string(实参.值)+" stage="+环节+" status="+std::to_string(unsigned(学.状态))
        +" learning="+std::to_string(学.记录号)+" D="+std::to_string(学.需求.值)+" T="+std::to_string(学.任务.值)
        +" definition="+std::to_string(学.定义.值);
    if(学.状态==S::已建立 || 学.状态==S::已复用) {
        // 来源解决只触发原管理入口。不能用登记状态代替任务终态。
        const auto 准=任务.读取学习激活资格(学.需求,学.任务,stop);
        using A=新学习激活读取状态;
        if(准.状态==A::资源失败)return R::资源失败;
        if(准.状态==A::需重读)return R::前提已变化;
        据+=" activation="+std::to_string(unsigned(准.状态));
        if(准.状态==A::已读取 && 准.信息 && 准.信息->判断==新学习激活判断::目标已满足
            && 准.信息->已核关系定义==学.定义 && 准.信息->需求.记录.号==学.记录号
            && !准.信息->已承接来源.empty()){
            const auto& a=*准.信息;
            const auto& x=a.已承接来源.front();
            提示={a.实例号,a.需求.记录,a.记录修订,x.来源序号,x.步骤,x.交接号,学.需求,学.任务,a.虚拟存在};
        }
        // 将既有询问算子投影到正式复合关系的对外位置，中间角色沿定义共享。
        // 只指定待求材料类型。枚举范围必须在原问正式读回后由关系所有者证明。
        const auto 类=d.存在概念.读取存在根概念保护();
        if(类.状态==正式概念读取状态::前提已变化)return R::前提已变化;
        if(类.状态!=正式概念读取状态::已读取 || !类.信息 || 类.完整保护组.empty()
            || !有效(实参) || !有效(问场) || !有效(询问者) || !有效(受询者)){
            记(据+" 查询类型或来源未就绪",结构,首问->消息节点,学.需求,学.任务);
            return R::已读取;
        }
        auto 网=*问.外->义.定义.句型展开;
        网.所属语言场景=问场;
        auto& 根=网.内容项组.front();
        auto& 算子=std::get<新内容算子>(根.内容);
        for(auto& x:算子.角色组) {
            const auto* 参=std::get_if<新模板局部指称>(&x.指称);
            if(!参)throw S::未支持;
            const auto& 声明=问.外->义.定义.含义角色组;
            const auto i=std::ranges::find(声明,参->局部角色,&新语言结构含义角色::局部编号);
            if(i==声明.end())throw S::未支持;
            using P=新语言知识参数角色;
            if(i->参数角色!=P::询求者 && i->参数角色!=P::受询者)throw S::未支持;
            x.指称=新绑定指称{新指称类别::存在,i->参数角色==P::询求者 ? 询问者 : 受询者};
        }
        auto& 叶项=网.内容项组.back();
        const auto 出现=[&](std::string_view 文) {
            const auto 起=文.data()-原文.data();
            return 新含义原文范围{起 ? static_cast<std::int64_t>(标量数(原文.substr(0,起))) : 0,
                static_cast<std::int64_t>(标量数(std::string(文)))};
        };
        根.所用知识组={问.外->文.节点};
        叶项.所用知识组={问.内->文.节点};
        叶项.原文范围组={出现(问.首),出现(问.末)};
        新定义关系实例 结果{学.定义,{{学.输入位,新绑定指称{新指称类别::存在,实参}},
            {学.输出位,新疑问代词实例{0,类.信息->节点,根.编号,{}}}}};
        std::ranges::sort(结果.参数组,{},&新关系实例参数::逻辑位置);
        叶项.内容=std::move(结果);
        核验关系实例树结构(网);
        原问=新接收统一含义{{},p.语言节点,p.固定文本材料,询问者,受询者,p.来源,std::move(网)};
    }
    记(std::move(据),学.记录号 ? 结构 : 稳定编码{},首问->消息节点,学.需求,学.任务);
    if(学.状态==S::资源失败)return R::资源失败;
    if(学.状态==S::前提已变化)return R::前提已变化;
    return R::已读取;
} catch(const 推进中断& e) {
    if(e.状态==阶段::停止未完成)return 新前置语言读取状态::停止取消;
    if(e.状态==阶段::资源延后)return 新前置语言读取状态::资源失败;
    if(e.状态==阶段::前提变化)return 新前置语言读取状态::前提已变化;
    throw;
} catch(统一关系状态 s) {
    if(s==统一关系状态::资源失败)return 新前置语言读取状态::资源失败;
    if(s==统一关系状态::前提已变化)return 新前置语言读取状态::前提已变化;
    if(s!=统一关系状态::未支持)throw std::logic_error("inbound relation mapping inconsistent");
    return 新前置语言读取状态::已读取;
} catch(const std::bad_alloc&) {return 新前置语言读取状态::资源失败;}
  catch(const std::length_error&) {return 新前置语言读取状态::资源失败;}
bool 接收需求认知服务::核准待派来话段(const 新来话模式段& q) const {
    std::lock_guard 锁(实现_->锁);
    const auto m=实现_->进度.find(q.定位.来源.接收消息节点);
    const auto c=实现_->会话组.find(q.定位.外设来源.公开宿主会话);
    return c!=实现_->会话组.end()&&!c->second.封存&&m!=实现_->进度.end()
        &&!m->second.终结&&!m->second.待首次读回场景答复&&m->second.待收==q;
}

void 接收需求认知服务::接收来话模式段(const 新来话模式段& q,const 新来话模式段结果& r) {
    using R=新前置语言读取状态;
    const auto& p=q.定位;
    if (r.状态!=R::已读取 || !r.后续) {
        try {
            (void)记录运行日志(L"接收需求认知",L"来话取材交回",
                L"M="+std::to_wstring(p.来源.接收消息节点.值)+L" phase="+std::to_wstring(int(q.工序))
                +L" status="+std::to_wstring(int(r.状态)));
        } catch (const std::bad_alloc&) { /* 不干预来话交接。 */ }
    }
    std::lock_guard 锁(实现_->锁);
    const auto i=实现_->进度.find(p.来源.接收消息节点);
    if(i==实现_->进度.end())return;
    auto& w=i->second;
    if(!w.待收||*w.待收!=q)throw std::logic_error("inbound work receipt mismatch");
    const auto 会话=实现_->会话组.find(p.外设来源.公开宿主会话);
    if(w.终结||w.待首次读回场景答复||会话==实现_->会话组.end()||会话->second.封存) {
        w.待收.reset();w.续段.reset();w.就绪.reset();w.见证.reset();return;
    }
    const auto now=std::chrono::steady_clock::now();
    switch(r.状态) {
    case R::已读取:
        if(!r.材料||r.材料->定位!=p||!r.材料->库)throw std::logic_error("inbound receipt identity invalid");
        if(q.工序==新来话模式工序::称名复核) {
            if (!r.名称读据 || r.后续 || r.材料!=q.前段 || w.观察.U!=q.称名含义
                || r.名称读据->待定方向.size()!=1 || !r.名称读据->首次.empty()
                || r.名称读据->待定方向.front().词条!=q.称名词条)
                throw std::logic_error("invalid acknowledged direction receipt");
            const auto& 项=r.名称读据->待定方向.front();
            auto 已收=w.观察;
            已收.原因="已独读称名并登记方向待学；W="+std::to_string(项.词条.值)
                +"；C="+std::to_string(项.概念.值)+"；无结果域名称"
                ;
            实现_->最近=已收;
            w.观察=std::move(已收);
            w.终结=true;
            w.见证.reset();w.就绪.reset();w.续段.reset();
            break;
        }
        if(q.工序==新来话模式工序::词出现复核) {
            if(!r.名称读据 || r.后续 || r.材料!=q.前段)
                throw std::logic_error("invalid word occurrence receipt");
            w.已核词序=q.词序;
            w.待交缺名观察=false;
            if (r.名称读据->多义) w.已核多义词序=q.词序;
            if (!r.名称读据->首次.empty()) {
                w.已交缺名词序=q.词序;
                // 本次词出现已按原来源和角色核实。只传范围，能否反馈仍由读取交往认知独读。
                if (!r.名称读据->多义 && r.名称读据->首次.size()==1 && !w.观察.U
                    && w.观察.被动解释来源==p.来源 && w.观察.M==p.来源.接收消息节点
                    && w.观察.阶段==阶段::语言解释待完善) {
                    const auto& x=r.名称读据->首次.front().缺口;
                    w.观察.已核缺名=新当次认知依据{p.前置来源节点,q.词序,x.起始标量,x.结束标量,新态度种类::知道,true};
                    w.待交缺名观察=true;
                }
            }
            w.续段.reset();
            w.下次=now+std::chrono::milliseconds(500);
            break;
        }
        if(r.后续)w.续段=新来话模式段{p,*r.后续,r.材料};
        else {
            if(r.材料->库->可复用)实现_->来话库.insert_or_assign(p.语言节点,r.材料->库);
            w.就绪=r.材料;w.续段.reset();
        }
        w.下次=now;
        break;
    case R::资源失败:
        w.续段=std::move(w.待收);w.下次=now+std::chrono::milliseconds(500);break;
    case R::前提已变化:case R::来源停用:case R::停止取消:
        w.依据变化续办=r.状态==R::前提已变化;
        if(q.前段&&r.状态==R::前提已变化) {
            const auto it=实现_->来话库.find(p.语言节点);
            if(it!=实现_->来话库.end()&&it->second==q.前段->库)实现_->来话库.erase(it);
        }
        w.见证.reset();w.续段.reset();w.就绪.reset();
        w.下次=now+std::chrono::milliseconds(500);break;
    default:throw std::logic_error("unexpected inbound segment result");
    }
    w.待收.reset();
}

namespace {
// 7250 §3.3.2。词头只证明词形，不在这里选择解释或建立概念。
std::optional<稳定编码> 按角色取得词头(认知依赖& d,稳定编码 语言,const std::string& 文,
    const std::shared_ptr<const 离线词典数据源>& 源,std::stop_token stop) {
    if (const auto old=读入站词(d,语言,文)) return old;
    if (!源) return {};
    const auto lang=d.语言.获取语言(语言);
    if (lang.状态==新语言查询状态::资源失败) 资源();
    if (!lang.信息) 漂移();
    if (lang.信息->登记键!="zh-CN") return {};
    const auto 批次=源->读取可信批次标识();
    const auto key=源->繁简规范化(文);
    if (!批次 || 批次->empty() || !key || *key!=文) return {};
    const auto 查=词典查询服务{源}.查询词义({"zh",文});
    using D=词典操作状态;
    if (查.状态==D::未命中 || 查.状态==D::未配置) return {};
    if (查.状态==D::资源失败) 资源();
    if (查.状态==D::读取失败) throw 推进中断{阶段::资源延后,"可信词头读取失败"};
    if (查.状态!=D::已完成 || 查.义项组.empty() || 查.包标识.empty())
        throw std::logic_error("invalid headword lookup");
    新可信词头来源定义 def{语言,严格UTF8字节精确规范化合同节点,*批次,查.包标识,"zh",文,{}};
    for (const auto& r:查.义项组) {
        if (r.词面!=文 || r.词头语种!=def.语种 || r.记录键.empty())
            throw std::logic_error("inconsistent exact dictionary row");
        def.记录键组.push_back(r.记录键);
    }
    检查认知停止(stop);
    using S=新语言分界工程状态;
    const auto h=d.语言.建立或取得可信词头来源(std::move(def));
    if (h.状态==S::资源失败) 资源();
    if (h.状态==S::前提已变化) 漂移();
    if (h.状态==S::输入拒绝) return {};
    if (!h.信息 || h.状态!=S::已完成) throw std::logic_error("missing headword source");
    const auto id=h.信息->节点;
    const auto check=d.语言.读取可信词头来源(id);
    if (check.状态==S::资源失败) 资源();
    if (check.状态==S::前提已变化) 漂移();
    if (!check.信息 || check.信息->定义!=h.信息->定义) throw std::logic_error("headword source differs");
    检查认知停止(stop);
    const auto w=d.词.建立或取得词条({语言,严格UTF8字节精确规范化合同节点,文,id});
    using B=新词条建立状态;
    if (w.状态==B::资源失败) 资源();
    if (w.状态==B::依赖已变化 || w.状态==B::依赖不存在) 漂移();
    if (!w.词条节点 || (w.状态!=B::已建立 && w.状态!=B::已复用))
        throw std::logic_error("headword admission rejected");
    if (读入站词(d,语言,文)!=w.词条节点) 漂移();
    return w.词条节点;
}

std::optional<稳定编码> 发表所缺词出现(认知依赖& d,const 新语言前置来源信息& pre,
    const 内容词待取& x,稳定编码 W,std::stop_token stop) {
    using K=新语言知识状态;
    const auto 核=[](K s) {
        if (s==K::工程未完成 || s==K::额度不足) 资源();
        if (s==K::读取漂移 || s==K::未找到) 漂移();
        if (s!=K::已完成) throw std::logic_error("occurrence knowledge unavailable");
    };
    const auto mode=d.语言.获取表达模式(x.模式,d.词);
    核(mode.状态);
    if (!mode.信息) 漂移();
    const auto sc=d.语言.获取结构概念(mode.信息->结构概念节点);
    核(sc.状态);
    if (!sc.信息) 漂移();
    const auto name=读入站名称(d,mode.信息->语言节点,x.词面);
    if (name.状态!=(x.多义 ? 概念名称关系查询状态::已找到 : 概念名称关系查询状态::未找到)) return {};
    auto 保护=mode.完整保护;
    并保护(保护,sc.完整保护);
    并保护(保护,name.完整保护);
    const auto cred=来话词出现::确认部分(pre,*mode.信息,sc.信息->定义,d.词,x.角色,W,保护,stop);
    检查认知停止(stop);
    if (!cred) return {};
    const auto r=d.语言.建立或取得部分词序(*cred,保护);
    using S=新语言分界工程状态;
    if (r.状态==S::资源失败) 资源();
    if (r.状态==S::前提已变化) 漂移();
    if (!r.信息 || r.信息->序!=cred->词序()) throw std::logic_error("partial sequence not recovered");
    return r.信息->节点;
}

std::optional<接收入站需求> 解释入站陈述(认知依赖 d,const 接收需求认知会话语境& context,
    const 新语言前置来源信息& 固定来源,std::stop_token stop,std::optional<std::string>& 陈述待完善,std::vector<内容词待取>* 词缺=nullptr) {
    来话模式库 目录;
    if (!同次知识(d,context.语言)) {
        目录=取本次句型(d,context.语言,stop);
        d.本次语种=context.语言;
        d.本次句型=&目录;
    }
    const auto 复核目录=[&] {
        if (目录.保护 && !目录.保护->empty() && !核来话保护(全局基础数据集.核验联合节点预期(*目录.保护))) 漂移();
    };
    std::optional<接收入站需求> 表达;
    try {
        for (const auto 用途 : 普通陈述解释用途组) {
            std::optional<std::string> 当前待完善;
            auto 候选 = 解释正式指称表达(d,context,固定来源,stop,用途,&当前待完善,nullptr,词缺);
            if (候选) {
                if (表达) throw 推进中断{阶段::语言解释待完善,"陈述存在多个正式含义候选"};
                表达 = std::move(候选);
            }
            if (当前待完善) {
                if (陈述待完善) *陈述待完善 += "；" + *当前待完善;
                else 陈述待完善 = std::move(当前待完善);
            }
        }
    } catch (const 推进中断& e) {
        // 过期的未决不能令原段永久停放。停止、资源不足及工程失败保持原状态。
        if (e.状态==阶段::语言解释待完善 || e.状态==阶段::对象未决 || e.状态==阶段::非支持输入)
            复核目录();
        throw;
    }
    复核目录();
    return 表达;
}
}

void 接收需求认知服务::绑定文件阅读(std::function<稳定编码()> 读取,稳定编码 self,稳定编码 root,稳定编码 lang,
    const 新_学习类& 学习) {
    auto& x=*实现_;
    if (!读取 || !有效(self) || !有效(root) || !有效(lang)) throw std::invalid_argument("invalid reading context");
    if (x.阅读学习 && x.阅读学习!=&学习) throw std::logic_error("file learning owner changed");
    x.阅读学习=&学习;
    x.阅读语境={{},std::nullopt,root,lang,self};
    x.文件调用.push_back(std::move(读取));
}

std::vector<接收需求认知观察> 接收需求认知服务::读取文件观察() const {
    std::lock_guard lock(实现_->锁);
    return 实现_->文件进度;
}

std::optional<接收需求认知观察> 接收需求认知服务::推进一次(std::stop_token stop){
    return 推进内部(stop,nullptr,nullptr);
}
std::optional<接收需求认知观察> 接收需求认知服务::分段推进一次(
    std::stop_token stop,std::optional<新来话模式段>& 待派,const 名称缺口交接& 交接,const std::function<bool(std::function<void()>)>& 派发) {
    待派.reset();
    auto& x=*实现_;
    // 空观察也可能是在途交接。只有完整扫描明确让出本轮时才碰文件游标。
    const bool 有读件=!x.阅读停放 && (x.文件序<x.文件调用.size() || x.段序<x.待读段.size());
    bool 可读文件=false;
    auto 来话=推进内部(stop,&待派,有读件 ? &可读文件 : nullptr);
    if (!可读文件 || 来话 || 待派 || stop.stop_requested()) return 来话;
    if (x.在读.valid() && x.在读.wait_for(std::chrono::seconds(0))!=std::future_status::ready) return {};
    接收需求认知观察 out;
    out.文件来文=true;
    auto d=x.依赖;
    const bool 原已交接=x.待名称.has_value();
    try {
        if (x.段序==x.待读段.size()) {
            if (!有效(x.全文)) {
                if (!x.开卷.valid()) {
                    auto 工作=std::make_shared<std::packaged_task<稳定编码()>>(x.文件调用.at(x.文件序));
                    auto 回执=工作->get_future();
                    if (派发([工作]{(*工作)();})) x.开卷=std::move(回执);
                    return {};
                }
                if (x.开卷.wait_for(std::chrono::seconds(0))!=std::future_status::ready) return {};
                try { x.全文=x.开卷.get(); }
                catch (const 新方法建立结果& r) {
                    if (r.状态!=新方法操作状态::定义前提已变化 || r.方法节点)
                        throw std::logic_error("unexpected file method receipt");
                    // 只回收已交回的异步请求。保持原序与文件，不推进游标、不重放已执行动作。
                    (void)记录运行日志(L"文件阅读",L"方法登记前提变化重取",L"order="+std::to_wstring(x.文件序+1));
                    漂移();
                }
                if (stop.stop_requested()) return {};
                if (!有效(x.全文)) throw 推进中断{阶段::未处理,"本次读取未获执行许可"};
            }
            const auto 段=d.外设.文件段序(x.全文);
            if (段.empty()) throw std::runtime_error("no readable paragraphs");
            x.待读段.insert(x.待读段.end(),段.begin(),段.end());
            ++x.文件序;
            x.全文={};
        }
        out.M=x.待读段.at(x.段序);
        const auto lang=x.阅读语境.语言;
        if (x.待名称 && 读入站名称(d,lang,x.待名称->词面).状态==概念名称关系查询状态::未找到)
            return {};
        const auto role=d.语言.读取正式消息角色(out.M,新外设消息方向::文件读取);
        using R=新接收指代调用状态;
        if (role.状态==R::资源失败) 资源();
        if (role.状态==R::前提已变化) 漂移();
        if (role.状态!=R::已完成 || !role.信息 || role.信息->受话者!=x.阅读语境.已绑定自我)
            throw std::logic_error("file source roles unavailable");
        const auto& m=role.信息->消息;
        out.H=m.文件交互者;
        const 新接收认知来源键 k{out.M,0,标量数(m.UTF8正文),{}};
        const auto saved=d.外设.读取文件段进度(out.M);
        const auto pre=有效(saved.前置) || 有效(saved.采用)
            ? d.语言.读取前置来源(k,d.外设) : d.语言.建立或取得前置来源({k},d.外设);
        using P=新语言分界工程状态;
        if (pre.状态==P::资源失败) 资源();
        if (pre.状态==P::前提已变化) 漂移();
        if (pre.状态!=P::已完成 || !pre.信息 || pre.信息->来源!=k
            || pre.信息->固定文本材料!=m.正文材料节点 || pre.信息->固定UTF8原文!=m.UTF8正文)
            throw std::logic_error("file paragraph evidence mismatch");
        out.被动解释来源=k;
        std::optional<std::string> pending;
        using A=新语言含义采用状态;
        if (!x.在读.valid() && !x.待名称) {
            // 已经采用而尚未写回进度时，只补原有采用的独读回执，不再次解释或采用。
            const auto prior=d.语言.读取正式接收统一含义(k);
            if (prior.状态==A::资源失败) 资源();
            if (prior.状态==A::前提已变化) 漂移();
            if (prior.状态==A::已采用 && prior.信息) {
                const auto& u=*prior.信息;
                if (!有效(u.节点) || (有效(saved.采用) && saved.采用!=u.节点)
                    || u.来源!=k || u.原文材料!=m.正文材料节点 || u.语言!=lang
                    || u.说话者!=m.文件交互者 || u.受话者!=m.读取主体 || !u.网.根
                    || u.网.身份!=u.节点 || !u.网.所属语言场景 || u.网.根.value().表达用途!=新表达用途::陈述)
                    throw std::logic_error("file adoption source changed");
                if (!有效(saved.采用)) d.外设.确认文件段进度(out.M,{{},{},{},u.节点});
                out.U=u.节点; out.S=u.网.所属语言场景;
                out.阶段=阶段::已保存场景信息;
                out.原因="原段已采用，独读恢复进度";
                {
                    std::lock_guard lock(x.锁);
                    if (x.文件进度.size()==x.段序) x.文件进度.push_back(out);
                    else x.文件进度.at(x.段序)=out;
                    ++x.段序;
                }
                (void)记录运行日志(L"文件阅读",L"原段进度独读",L"M="+std::to_wstring(out.M.值)
                    +L" U="+std::to_wstring(u.节点.值)+L" action="+std::to_wstring(m.读取动作.值));
                // 正文已采用不证明之后的方法学习交接已完成。只交原 U 供所有者按来源独读或补交。
                return out;
            }
            if (prior.状态!=A::未找到 || 有效(saved.采用)) throw std::logic_error("file adoption unavailable");
            if (有效(saved.前置)) {
                if (saved.前置!=pre.信息->节点 || !x.阅读学习) throw std::logic_error("file source changed");
                const auto word=d.词.读取词条保护(saved.词条);
                if (word.状态==新词条保护状态::资源失败) 资源();
                if (word.状态==新词条保护状态::前提已变化) 漂移();
                if (word.状态!=新词条保护状态::已读取 || !word.信息 || word.信息->语言节点!=lang
                    || word.信息->节点!=saved.词条) throw std::logic_error("file blocking word changed");
                const auto seq=d.语言.读取部分词序(saved.前置,saved.词序);
                if (seq.状态==P::资源失败) 资源();
                if (seq.状态==P::前提已变化) 漂移();
                if (seq.状态!=P::已完成 || !seq.信息 || seq.信息->序.前置来源!=saved.前置)
                    throw std::logic_error("file occurrence unavailable");
                using G=新学习治理状态;
                const auto found=x.阅读学习->按文件段读取首次名称(m.读取主体,out.M,saved.词条);
                if (found.状态==G::资源失败) 资源();
                if (found.状态==G::前提已变化) 漂移();
                if (found.状态==G::已读取 && found.记录) {
                    const auto& record=*found.记录;
                    const auto match=[&](const 新学习来源进度& item) {
                        const auto& s=item.来源;
                        const auto& v=s.查验依据;
                        return s.原消息==out.M && s.阶段==saved.词序 && s.原窗==m.窗口节点
                            && s.材料==m.正文材料节点 && s.受话者==m.读取主体 && s.说话者==m.文件交互者
                            && v.size()==7 && v[0]==saved.前置 && v[1]==s.材料 && v[2]==role.信息->事实
                            && v[3]==seq.信息->序.模式 && v[4]==saved.词条 && v[6]==m.场景节点
                            && std::ranges::any_of(seq.信息->序.词段组,[&](const auto& part) {
                                return part.词条==saved.词条 && part.起始标量==s.起始标量 && part.结束标量==s.结束标量;
                            });
                    };
                    if (record.所求.种类!=新学习缺口::首次名称 || record.所求.对象!=saved.词条
                        || record.所求.适用范围!=lang || std::ranges::count_if(record.来源组,match)!=1)
                        throw std::logic_error("file learning source mismatch");
                    x.待名称.emplace(word.信息->规范化词面,out.M,saved.前置,saved.词序,saved.词条);
                    (void)记录运行日志(L"文件阅读",L"阻塞段独读",L"M="+std::to_wstring(out.M.值)
                        +L" W="+std::to_wstring(saved.词条.值)+L" occurrence="+std::to_wstring(saved.词序.值)
                        +L" Q="+std::to_wstring(record.标识.队列.值)+L" record="+std::to_wstring(record.标识.号));
                    if (读入站名称(d,lang,x.待名称->词面).状态==概念名称关系查询状态::未找到)
                        throw 推进中断{阶段::语言解释待完善,"原段已交付，续等原学习记录"};
                } else if (found.状态!=G::未找到) throw std::logic_error("file learning record unavailable");
                // 未找到仅表示尚无交付回执，原词序仍须通过下方正常复核与交接。
            }
        }
        if (x.待名称) {
            const auto& w=*x.待名称;
            const auto seq=d.语言.读取部分词序(pre.信息->节点,w.词序);
            if (seq.状态==P::资源失败) 资源();
            if (seq.状态==P::前提已变化) 漂移();
            if (w.消息!=out.M || w.前置!=pre.信息->节点 || !seq.信息
                || 读入站词(d,lang,w.词面)!=w.词条
                || !std::ranges::any_of(seq.信息->序.词段组,[&](const auto& v){return v.词条==w.词条;}))
                throw std::logic_error("file word source changed");
            const auto names=读入站名称(d,lang,w.词面);
            if (names.状态!=概念名称关系查询状态::已找到) 漂移();
            auto trace=L"M="+std::to_wstring(out.M.值)+L" occurrence="+std::to_wstring(w.词序.值)
                +L" W="+std::to_wstring(w.词条.值)+L" candidates="+std::to_wstring(names.候选组.size());
            for(const auto& name:names.候选组)
                if(const auto* n=std::get_if<概念名称关系信息>(&name))
                    trace+=L" name="+std::to_wstring(n->节点.值)+L" C="+std::to_wstring(n->概念节点.值);
            (void)记录运行日志(L"文件阅读",L"原段重解名称独读",trace);
        }
        if (!x.在读.valid()) {
            auto 工作=std::make_shared<std::packaged_task<实现::原段解释()>>([d,context=x.阅读语境,stop,
                job=实现::原段解释{*pre.信息,m.读取动作,m.文件交互者,{},{},{}}]() mutable {
                (void)记录运行日志(L"文件阅读",L"原段解释开始",L"M="+std::to_wstring(job.来源.来源.接收消息节点.值)
                    +L" action="+std::to_wstring(job.动作.值));
                const auto 起=std::chrono::steady_clock::now();
                job.候选=解释入站陈述(d,context,job.来源,stop,job.待完善,&job.词缺);
                try {
                    const auto ms=std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-起);
                    (void)记录运行日志(L"文件阅读",L"原段解释交回",L"M="+std::to_wstring(job.来源.来源.接收消息节点.值)
                        +L" 解释毫秒="+std::to_wstring(ms.count()));
                } catch (const std::bad_alloc&) { /* 观察失败不改变解释结果。 */ }
                return std::move(job);
            });
            auto 回执=工作->get_future();
            if (派发([工作]{(*工作)();})) x.在读=std::move(回执);
            return {};
        }
        auto job=x.在读.get();
        if (stop.stop_requested()) return {};
        if (job.来源.节点!=pre.信息->节点 || job.来源.来源!=k || job.来源.固定文本材料!=m.正文材料节点
            || job.来源.固定UTF8原文!=m.UTF8正文 || job.动作!=m.读取动作 || job.提供者!=m.文件交互者) 漂移();
        auto& gaps=job.词缺;
        auto& expr=job.候选;
        pending=std::move(job.待完善);
        if (!expr && !x.待名称 && gaps.size()==1 && !gaps.front().多义) {
            const auto& gap=gaps.front();
            const auto w=读入站词(d,lang,gap.词面);
            if (!w) {
                std::shared_ptr<const 离线词典数据源> 源;
                { std::lock_guard lock(x.锁); 源=x.可信词头来源; }
                if (按角色取得词头(d,lang,gap.词面,源,stop)) 漂移();
            } else if (读入站名称(d,lang,gap.词面).状态==概念名称关系查询状态::未找到) {
                const auto id=发表所缺词出现(d,*pre.信息,gap,*w,stop);
                if (id) {
                    const 新来话模式定位 loc{k,m.来源,m.场景节点,m.窗口节点,pre.信息->节点,
                        m.正文材料节点,lang,m.读取主体,x.阅读语境.现实根,{}};
                    const 新来话模式段 q{loc,新来话模式工序::词出现复核,{}, {}, *id};
                    const auto r=来话词出现::复核(q,d.语言,d.词,d.存在概念,d.特征概念,d.名称,d.特征,d.特征值,stop);
                    using Z=新前置语言读取状态;
                    auto status=r.状态;
                    if (status==Z::已读取 && r.名称读据) {
                        d.外设.确认文件段进度(out.M,{pre.信息->节点,*id,*w,{}});
                        status=交接(q,*r.名称读据);
                    }
                    if (status==Z::资源失败) 资源();
                    if (status==Z::前提已变化) 漂移();
                    检查认知停止(stop);
                    if (status==Z::已读取 && r.名称读据) {
                        x.待名称.emplace(gap.词面,out.M,pre.信息->节点,*id,*w);
                        throw 推进中断{阶段::语言解释待完善,"独立学习已接收，保留原段等候名称"};
                    }
                    throw 推进中断{阶段::语言解释待完善,"词出现交付未完成，状态="+std::to_string(static_cast<int>(status))};
                }
            }
        }
        if (!expr || !expr->含义.网.根 || expr->含义.网.根.value().表达用途!=新表达用途::陈述)
            throw 推进中断{阶段::语言解释待完善,pending.value_or("文件原文尚无唯一正式陈述")};
        检查认知停止(stop);
        (void)读取接收句型组合(d,*expr,stop);
        const auto adopt=d.语言.建立或取得接收语言陈述(expr->含义,expr->保护,d.语言世界,d.存在,d.存在概念,d.词);
        if (adopt.状态==A::资源失败) 资源();
        if (adopt.状态==A::前提已变化) 漂移();
        if ((adopt.状态!=A::已采用 && adopt.状态!=A::精确重复) || !adopt.信息)
            throw 推进中断{阶段::语言解释待完善,"文件陈述尚未正式采用"};
        const auto r=d.语言.读取正式接收统一含义(k);
        if (r.状态==A::资源失败) 资源();
        if (r.状态==A::前提已变化) 漂移();
        if (r.状态!=A::已采用 || !r.信息 || r.信息->节点!=adopt.信息->节点 || r.信息->网!=adopt.信息->网
            || r.信息->说话者!=m.文件交互者 || r.信息->受话者!=m.读取主体)
            throw std::logic_error("file meaning mismatch");
        out.U=r.信息->节点;out.S=r.信息->网.所属语言场景;
        if(std::ranges::any_of(r.信息->网.内容项组,[](const auto& item){
            const auto* a=std::get_if<新内容算子>(&item.内容);
            return a && a->种类==新内容算子种类::态度 && a->态度种类==新态度种类::假设;
        })) {
            const auto basis=读取定量假设构造依据({k,*out.U});
            if(basis.前提.状态==A::资源失败) 资源();
            if(basis.前提.状态==A::前提已变化) 漂移();
            if(basis.前提.状态==A::已采用 && basis.前提.读据) {
                const auto& h=*basis.前提.读据;
                (void)记录运行日志(L"文件阅读",L"假设来源独读",L"M="+std::to_wstring(out.M.值)
                    +L" U="+std::to_wstring(out.U->值)+L" actor="+std::to_wstring(h.提出者.值)
                    +L" action="+std::to_wstring(m.读取动作.值)+L" category="+std::to_wstring(h.类别.值)
                    +L" unit="+std::to_wstring(h.数量.单位.值)+L" type="+std::to_wstring(h.数量.类型.值)
                    +L" quantity="+std::to_wstring(std::get<std::int64_t>(h.数量.准确值))
                    +L" hasCategoryRoot="+std::to_wstring(basis.零特征存在根.has_value()));
            }
        }
        d.外设.确认文件段进度(out.M,{{},{},{},*out.U});
        out.阶段=阶段::已保存场景信息;
        out.原因="已独读文件来源陈述";
        (void)记录运行日志(L"文件阅读",L"陈述独读",L"file="+std::to_wstring(x.文件序)+L" index="+std::to_wstring(x.段序)
            +L" full="+std::to_wstring(m.文件全文消息.值)+L" action="+std::to_wstring(m.读取动作.值)
            +L" bytes="+std::to_wstring(m.文件起字节)+L"-"+std::to_wstring(m.文件止字节)
            +L" M="+std::to_wstring(out.M.值)+L" H="+std::to_wstring(m.文件交互者.值)
            +L" self="+std::to_wstring(m.读取主体.值)+L" S="+std::to_wstring(out.S->值)+L" U="+std::to_wstring(out.U->值)
            +L" resume="+std::to_wstring(x.待名称.has_value()));
    } catch (const 推进中断& e) {
        out.阶段=e.状态;out.原因=e.原因;
    } catch (const std::bad_alloc&) {
        out.阶段=阶段::资源延后;out.原因="文件阅读资源不足";
    } catch (const std::exception& e) {
        out.阶段=阶段::未处理;out.原因=std::string("文件阅读失败，未交付：")+e.what();
    }
    // 只按来源顺序推进；取材尚未闭合时不越过原段推断后续指称。
    {
        std::lock_guard lock(x.锁);
        if (x.文件进度.size()==x.段序) x.文件进度.push_back(out);
        else x.文件进度.at(x.段序)=out;
    }
    if (out.阶段==阶段::已保存场景信息) {
        x.待名称.reset();
        ++x.段序;
    } else if (out.阶段!=阶段::前提变化 && out.阶段!=阶段::资源延后) {
        x.阅读停放=!(x.待名称 && out.阶段==阶段::语言解释待完善
            && x.待名称->消息==out.M && !原已交接);
        std::wstring text(out.原因.size(),L' ');
        if (!text.empty()) text.resize(::MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,out.原因.data(),
            static_cast<int>(out.原因.size()),text.data(),static_cast<int>(text.size())));
        (void)记录运行日志(L"文件阅读",L"保留原段",L"M="+std::to_wstring(out.M.值)
            +L" parked="+std::to_wstring(x.阅读停放)+L" "+text);
    }
    return out;
}
定量假设构造依据 接收需求认知服务::读取定量假设构造依据(const 新接收认知来源& 来源) const {
    using L=新语言含义采用状态;
    using B=基础结构操作状态;
    using P=待完善存在概念状态;
    using C=正式概念读取状态;
    const auto& d=实现_->依赖;
    const auto 失败=[](L s){return 定量假设构造依据{{s}};};
    try {
        定量假设构造依据 r{d.语言.读取正式定量前提(来源)};
        if (r.前提.状态!=L::已采用) return r;
        if (!r.前提.读据 || r.前提.完整保护.empty()) throw std::logic_error("missing adopted premise");
        const auto& h=*r.前提.读据;
        auto& p=r.前提.完整保护;
        if(d.外设.属于文件缓冲(来源.键.接收消息节点)) {
            const auto 段=完整读取文件段(d,来源.键.接收消息节点,h.提出者,h.受话者,p,{});
            if(段.正文材料节点!=h.原文材料 || !有效(段.读取动作)
                || 来源.键.原文起点!=0 || 来源.键.原文终点!=标量数(段.UTF8正文)) return 失败(L::输入拒绝);
        } else {
            // 用原消息的正式正文及两项参与关系筛选语言前提。只合并同一读点的来源，
            // 数量和类别仍属于假设，不作为来源世界中已发生的事实求值。
            using RS=统一关系状态;
            const 关系概念类 登记;
            const 关系处理服务 关系(登记,d.存在,d.特征,nullptr,nullptr,&d.外设);
            const auto 读定义=[&](const char* 编号) {
                const auto x=登记.按底册编号读取关系定义(编号);
                if (x.状态==RS::资源失败) 资源();
                if (x.状态==RS::前提已变化) 漂移();
                if (x.状态!=RS::已读取 || x.闭包.size()!=1 || x.读据.empty())
                    throw std::logic_error("missing message relation definition");
                并保护(p,x.读据);
                return x.闭包.front().身份;
            };
            const auto 核视图状态=[](RS s, const char* 阶段名) {
                if (s==RS::资源失败) 资源();
                if (s==RS::前提已变化 || s==RS::身份不存在) 漂移();
                if (s!=RS::已完整枚举) throw std::logic_error(
                    std::string(阶段名)+" status="+std::to_string(static_cast<int>(s)));
            };
            const auto 核来源行=[&](const 关系视图请求& 请求,const 关系视图结果& x) {
                核视图状态(x.状态,"incomplete message projection");
                if (!x.已核请求 || x.正式读据.empty() || x.行组.size()>1)
                    throw std::logic_error("incomplete bound message projection");
                if (x.行组.empty()) return false;
                if (x.行组.front().投影!=请求.使用.外参)
                    throw std::logic_error("inconsistent bound message projection");
                return true;
            };
            const auto 正文=读定义("B085-3"),参与=读定义("B088-2");
            const 统一关系外设消息 消息{来源.键.接收消息节点};
            const 关系视图请求 文面{{正文,{{0,消息},{1,统一关系外设正文{h.原文材料}}}},std::nullopt,{0,1},std::nullopt};
            const auto 文面读=关系.读取关系视图(文面);
            const bool 同文=核来源行(文面,文面读);
            并保护(p,文面读.正式读据);
            const auto 角色范围=[&](统一关系原消息角色 角色,稳定编码 对象) {
                return 关系视图请求{{参与,{{0,消息},{1,角色},{2,对象}}},std::nullopt,{0,1,2},std::nullopt};
            };
            const std::vector<关系视图请求> 范围组{
                角色范围(统一关系原消息角色::说话者,h.提出者),
                角色范围(统一关系原消息角色::受话者,h.受话者)};
            const auto 参与读=关系.统计关系视图对象(范围组,2);
            核视图状态(参与读.状态,"incomplete participant aggregate");
            if (!参与读.数量 || 参与读.分项.size()!=范围组.size() || 参与读.正式读据.empty())
                throw std::logic_error("incomplete participant aggregate");
            并保护(p,参与读.正式读据);
            // 一个对象可以担任多个角色。去重数不替代任一角色的来源核对。
            bool 同源=同文;
            for (std::size_t i=0;i<范围组.size();++i)
                if (!核来源行(范围组[i],参与读.分项[i])) 同源=false;
            r.参与对象数=参与读.数量;
            if (!同源) {
                if (!核来话保护(全局基础数据集.核验联合节点预期(p))) 漂移();
                return 失败(L::输入拒绝);
            }
        }
        // 离散口径由正式语言知识指定。类型给出数值边界，计量概念单独给出单位依据。
        const auto& q=h.数量;
        const auto n=std::get_if<std::int64_t>(&q.准确值);
        if (!n || *n<0 || d.语言.读取离散数量类型(q.单位)!=q.类型) return 失败(L::输入拒绝);
        const auto unit=d.特征概念.读取计量依据保护(q.单位,p);
        if (unit==B::资源失败) return 失败(L::资源失败);
        if (unit==B::引用不存在 || unit==B::节点不存在) return 失败(L::前提已变化);
        if (unit==B::入口拒绝) return 失败(L::输入拒绝);
        if (unit!=B::已完成) throw std::logic_error("invalid measure evidence");
        const auto type=d.特征概念.读取特征概念定义保护(q.类型);
        if (type.状态==B::资源失败) return 失败(L::资源失败);
        if (type.前提已变化 || type.状态==B::节点不存在 || type.状态==B::引用不存在)
            return 失败(L::前提已变化);
        if (type.状态!=B::已完成 || !type.信息 || type.信息->定义.节点!=q.类型 || type.预期节点组.empty())
            throw std::logic_error("missing discrete quantity definition");
        const auto& t=type.信息->定义;
        const auto* ranges=std::get_if<std::vector<特征概念I64闭区间>>(&t.值域);
        if (t.材料类型!=特征概念材料物理类型::I64标量 || !ranges || (t.单位 && *t.单位!=q.单位)
            || !std::ranges::any_of(*ranges,[&](const auto& x){return x.下界<=*n && *n<=x.上界;}))
            return 失败(L::输入拒绝);
        并保护(p,type.预期节点组);

        // 已选义的待完善概念只交付原词来源。共享类别不能成为本地对象的专属概念。
        auto pending=d.存在概念.读取待完善存在概念(h.类别);
        if (pending.状态==P::资源失败 || pending.状态==P::依赖未就绪) return 失败(L::资源失败);
        if (pending.状态==P::前提已变化) return 失败(L::前提已变化);
        if (pending.状态==P::已读取) {
            if (!pending.信息 || pending.信息->节点!=h.类别 || pending.完整保护组.empty())
                throw std::logic_error("missing pending category evidence");
            并保护(p,pending.完整保护组);
            r.类别=std::move(*pending.信息);
        } else if (pending.状态==P::未找到) {
            auto def=d.存在概念.读取普通存在概念定义保护(h.类别);
            if (def.状态==C::依赖未就绪) return 失败(L::资源失败);
            if (def.状态==C::前提已变化) return 失败(L::前提已变化);
            if (def.状态==C::已读取) {
                if (!def.信息 || def.信息->节点!=h.类别 || def.完整保护组.empty())
                    throw std::logic_error("missing premise category definition");
                并保护(p,def.完整保护组);
                if (def.信息->种类==存在概念种类::抽象) {
                    const auto root=d.存在概念.读取存在根概念保护();
                    if (root.状态==C::依赖未就绪) return 失败(L::资源失败);
                    if (root.状态==C::前提已变化) return 失败(L::前提已变化);
                    if (!root.信息 || root.状态!=C::已读取 || !有效(root.信息->节点) || root.完整保护组.empty())
                        throw std::logic_error("missing existence root");
                    并保护(p,root.完整保护组);
                    r.零特征存在根=root.信息->节点;
                    r.类别=std::move(*def.信息);
                }
            }
        } else throw std::logic_error("invalid premise category evidence");
        if (!核来话保护(全局基础数据集.核验联合节点预期(p))) return 失败(L::前提已变化);
        return r;
    } catch (const 推进中断& e) {
        if (e.状态==阶段::前提变化) return 失败(L::前提已变化);
        if (e.状态==阶段::资源延后) return 失败(L::资源失败);
        throw;
    } catch (const std::bad_alloc&) {return 失败(L::资源失败);}
    catch (const std::length_error&) {return 失败(L::资源失败);}
}

std::optional<接收需求认知观察> 接收需求认知服务::推进内部(
    std::stop_token stop,std::optional<新来话模式段>* 待派,bool* 可读文件) {
    if (可读文件) *可读文件=false;
    auto& impl=*实现_;auto d=impl.依赖;
    std::shared_ptr<const 新来话模式材料> 本次材料;
    std::shared_ptr<const 来话未命中见证> 旧见证;
    std::shared_ptr<来话未命中见证> 本次见证;
    std::optional<稳定编码> 本次消息;
    const char* 步骤="读取正式接收记录";
    const auto 保存观察=[&](const 接收需求认知观察& out){
        std::lock_guard g(impl.锁);impl.最近=out;
        try{
            std::wostringstream t;
            t<<L"M="<<out.M.值<<L"；阶段="<<static_cast<unsigned>(out.阶段)
             <<L"；U="<<(out.U?out.U->值:0)<<L"；D="<<(out.D?out.D->值:0)
             <<L"；原因字节="<<out.原因.size();
            (void)调试日志<调试切片::RECEIVED_DEMAND_SCHED>(L"接收需求认知",L"推进一次观察",t.str());
        }catch(...){}
    };
    try {
    if(stop.stop_requested()) {
        std::lock_guard g(impl.锁);
        for(auto& [M,项]:impl.进度)if(项.定位) {
            项.前置=实现::前置阶段::已停用;项.观察.待交接前置输入.reset();
        }
        return {};
    }
    const auto now=std::chrono::steady_clock::now();
    const auto 封存可续办 = [](const 实现::调度& 工作) {
        return 工作.场景期望问条目 || 工作.待首次读回场景答复 || 工作.观察.待取用场景答复;
    };
    const auto 已到处理时间 = [&](const 实现::调度& 工作) {
        if (工作.下次 > now) return false;
        if (封存可续办(工作)) return true;
        if (工作.前置 == 实现::前置阶段::待筹办 || 工作.前置 == 实现::前置阶段::已停用
            || 工作.前置 == 实现::前置阶段::转换已停用)
            return false;
        if (工作.前置 == 实现::前置阶段::具名等待)
            return impl.分界询问配置 && !工作.观察.词条准入 && 工作.观察.前置输入等待材料
                && 工作.观察.前置输入等待材料->有效分界缺口;
        return !工作.终结 || (工作.观察.阶段 == 阶段::已读回行动请求 && !工作.行动请求已交接);
    };
    const auto 会话仍活跃_已加锁 = [&](std::string_view 会话) {
        const auto it=impl.会话组.find(会话);
        return it!=impl.会话组.end()&&!it->second.封存;
    };
    std::vector<std::string> 活跃会话;
    std::vector<std::pair<稳定编码,std::string>> 封存续办;
    std::vector<稳定编码> 续办消息;
    std::optional<实现::接收来源顺序> 上次;
    bool 取材在途=false;
    bool 来话候重取=false;
    const auto 等派发位=[&](const 实现::调度& 工作){
        return 取材在途&&工作.续段&&!工作.就绪&&!封存可续办(工作);
    };
    {
        std::lock_guard 锁(impl.锁);
        取材在途=待派&&std::ranges::any_of(impl.进度,[](const auto& i){return i.second.待收.has_value();});
        for (const auto& [键, 会话] : impl.会话组)
            if (!会话.封存) 活跃会话.push_back(键);
        for (const auto& [M, 工作] : impl.进度) {
            // 前提变化会撤销待收。重取间隔仍属本次来话，不在此空隙再派文件解释。
            // 已在途的读件可照常交回，未决旧消息、终结或封存会话不占用新读件。
            if (可读文件 && !impl.在读.valid() && !impl.开卷.valid() && !impl.待名称
                && 工作.下次>now && !工作.终结
                && (工作.依据变化续办 || 工作.续段 || 工作.就绪)
                && 会话仍活跃_已加锁(工作.公开宿主会话)) 来话候重取=true;
            if (!已到处理时间(工作)||等派发位(工作)) continue;
            if (会话仍活跃_已加锁(工作.公开宿主会话)) 续办消息.push_back(M);
            else if (封存可续办(工作))
                封存续办.emplace_back(M,工作.公开宿主会话);
        }
        上次=impl.上次;
    }
    if (活跃会话.empty() && 封存续办.empty()) {
        if (可读文件) *可读文件=!取材在途;
        return {};
    }
    auto records = 活跃会话.empty() ? 新外设接收记录完整结果{新外设事实状态::已完成}
        : d.外设.读取场景当前及指定接收记录(活跃会话,续办消息);
    if(records.状态==新外设事实状态::资源失败){
        接收需求认知观察 out{{},{},{},{},{},阶段::资源延后,"接收记录完整读取资源未完成"};
        保存观察(out);return out;
    }
    if(records.状态!=新外设事实状态::已完成)throw std::logic_error("scene inbound record enumeration failed");
    if(stop.stop_requested())return {};
    const 新外设消息信息* chosen=nullptr;
    // 公平轮转，不让单条反复前提变化阻挡后续真实M。
    const auto 会话仍活跃=[&](const auto& m){
        std::lock_guard g(impl.锁);return 会话仍活跃_已加锁(m.来源.公开宿主会话);};
    const auto 来源顺序 = [](const 新外设消息信息& m) {
        return std::tie(m.来源.公开宿主会话,m.来源.对话框标识,m.来源.来源序号,m.消息节点);
    };
    for (const auto& [M,原会话] : 封存续办) {
        auto 保留 = d.外设.读取消息保护(M);
        if (保留.状态 == 新外设事实状态::资源失败) continue;
        if (保留.状态 != 新外设事实状态::已完成 || !保留.消息 || 保留.消息->消息节点 != M
            || 保留.消息->来源.方向 != 新外设消息方向::接收 || 保留.消息->来源.公开宿主会话 != 原会话)
            throw std::logic_error("sealed scene question does not resolve its original message");
        records.消息组.push_back(std::move(*保留.消息));
    }
    if (!封存续办.empty()) std::ranges::sort(records.消息组,{},来源顺序);
    std::size_t start=0;
    if (上次) {
        const auto 下一=std::upper_bound(records.消息组.begin(),records.消息组.end(),*上次,
            [&](const auto& 上次顺序,const auto& m){return 上次顺序<来源顺序(m);});
        start=static_cast<std::size_t>(下一-records.消息组.begin());
    }
    实现::调度 work;
    bool 原会话已封存 = false;
    std::optional<接收分界询问配置> 分界配置;
    {
        std::lock_guard 锁(impl.锁);
        // 新来源与在途续办优先，连续两次后给到期旧消息一次机会。
        const bool 先冷=impl.连续优先>=2;
        for(unsigned pass=0;pass<(待派 ? 2u : 1u)&&!chosen;++pass)
        for (std::size_t i=0; i<records.消息组.size(); ++i) {
            const auto& m=records.消息组[(start+i)%records.消息组.size()];
            const bool 封存 = !会话仍活跃_已加锁(m.来源.公开宿主会话);
            auto it=impl.进度.find(m.消息节点);
            if (封存 && (it==impl.进度.end() || !封存可续办(it->second))) continue;
            if(it!=impl.进度.end()&&(it->second.待收||等派发位(it->second)))continue;
            const bool 冷=it!=impl.进度.end()&&it->second.观察.阶段==阶段::语言解释待完善
                &&!it->second.依据变化续办&&!it->second.待首次读回场景答复&&!封存可续办(it->second);
            // 无新依据的旧消息不连续挤占读件。已就绪的取材与续段仍按在途交互处理。
            if (冷 && 可读文件 && impl.上次重查旧未决 && !it->second.就绪 && !it->second.续段) continue;
            if(待派&&冷!=(pass==0 ? 先冷 : !先冷))continue;
            if (it!=impl.进度.end() && !已到处理时间(it->second)) continue;
            if (it==impl.进度.end()) {
                实现::调度 初始;
                初始.公开宿主会话=m.来源.公开宿主会话;
                it=impl.进度.emplace(m.消息节点,std::move(初始)).first;
            }
            chosen=&m;
            if (可读文件) impl.上次重查旧未决=冷;
            if(待派)impl.连续优先=冷 ? 0u : (std::min)(2u,impl.连续优先+1u);
            impl.上次=实现::接收来源顺序(来源顺序(m));
            原会话已封存 = 封存;
            work=it->second;
            分界配置=impl.分界询问配置;
            break;
        }
        if (!chosen && 可读文件 && !取材在途 && !来话候重取) {
            impl.上次重查旧未决=false;
            *可读文件=true;
        }
    }
    if(!chosen){
        try{std::wostringstream t;t<<L"接收候选条数="<<records.消息组.size()<<L"；本拍无合格M";
            (void)调试日志<调试切片::RECEIVED_DEMAND_SCHED>(L"接收需求认知",L"推进一次",t.str());}catch(...){}
        return {};}
    const auto& m=*chosen;本次消息=m.消息节点;
    using 答复状态=新原所求项答复状态;
    const auto 答复观察 = [](接收需求认知观察& 观察,const 新原所求项答复信息& 答复) {
        观察.U=答复.答复;
        观察.S=答复.来源场景;
        观察.待取用场景答复=答复.答复;
        观察.阶段=阶段::已保存场景信息;
        观察.原因="正式读回同一来话、实际发送与原场景所求项的回答关联";
    };
    const auto 提升首读场景答复 = [&](稳定编码 A,const 新原所求项答复结果& 结果,
        接收需求认知观察 out) -> std::optional<接收需求认知观察> {
        const 新接收认知来源键 全文来源{m.消息节点,0,标量数(m.UTF8正文),{}};
        if (结果.状态!=答复状态::已关联 || !结果.信息 || 结果.信息->答复!=A
            || !结果.信息->发送 || !有效(*结果.信息->发送) || 结果.信息->原消息!=m.消息节点
            || 结果.信息->原文!=m.UTF8正文 || 结果.信息->UTC纳秒!=m.正式记录时间.纳秒
            || 结果.信息->结束标量!=全文来源.原文终点
            || out.M!=m.消息节点 || out.被动解释来源!=全文来源)
            throw std::logic_error("published scene answer does not match its original reception");
        答复观察(out,*结果.信息);
        auto 交接=out;
        {
            std::lock_guard 锁(impl.锁);
            auto& 当前=impl.进度.at(m.消息节点);
            if (当前.待首次读回场景答复!=A || stop.stop_requested()) return {};
            if (当前.终结) throw std::logic_error("published scene answer has conflicting terminal progress");
            if (当前.前置==实现::前置阶段::已停用) {
                out.待交接前置输入.reset();
                交接.待交接前置输入.reset();
            }
            static_assert(noexcept(当前.观察=std::move(交接)));
            当前.观察=std::move(交接);
            当前.终结=true;
            当前.待首次读回场景答复.reset();
        }
        保存观察(out);
        return out;
    };
    if (const auto A=work.待首次读回场景答复) {
        {
            std::lock_guard 锁(impl.锁);
            auto& 当前=impl.进度.at(m.消息节点);
            if (当前.待首次读回场景答复!=A || stop.stop_requested()) return {};
            当前.下次=std::chrono::steady_clock::now()+std::chrono::milliseconds(500);
        }
        const auto 结果=d.语言.按原消息读取整数答复(m.消息节点);
        if (结果.状态==答复状态::资源失败 || 结果.状态==答复状态::前提已变化) return {};
        auto out=std::move(work.观察);
        out.M=m.消息节点;
        out.被动解释来源=新接收认知来源键{m.消息节点,0,标量数(m.UTF8正文),{}};
        return 提升首读场景答复(*A,结果,std::move(out));
    }
    if (work.场景期望问条目) {
        bool 已收束 = false;
        std::optional<std::string> 原因;
        try {
            已收束 = impl.续办正式场景期望问(m,*work.场景期望问条目,原会话已封存,stop);
        } catch (const 推进中断& 中断) {
            if (中断.状态 != 阶段::资源延后 && 中断.状态 != 阶段::前提变化
                && 中断.状态 != 阶段::停止未完成) throw;
            原因 = 中断.原因;
        } catch (const std::bad_alloc&) {
            原因 = "正式场景问句资源延后";
        } catch (const std::length_error&) {
            原因 = "正式场景问句材料资源延后";
        }
        std::lock_guard 锁(impl.锁);
        auto& 当前 = impl.进度.at(m.消息节点);
        if (当前.场景期望问条目 == work.场景期望问条目 && !stop.stop_requested()) {
            const bool 仍活动 = 会话仍活跃_已加锁(m.来源.公开宿主会话);
            if (已收束 && (仍活动 || 原会话已封存)) 当前.场景期望问条目.reset();
            if (原因) 当前.观察.原因 = std::move(*原因);
            当前.下次 = std::chrono::steady_clock::now() + std::chrono::milliseconds(500);
        }
        return {};
    }
    if (const auto 待取用=work.观察.待取用场景答复) {
        {
            std::lock_guard 锁(impl.锁);
            auto& 当前=impl.进度.at(m.消息节点);
            if (当前.观察.待取用场景答复!=待取用 || stop.stop_requested()) return {};
            当前.下次=std::chrono::steady_clock::now()+std::chrono::milliseconds(500);
        }
        try {
            const auto 答复=d.语言.按原消息读取整数答复(m.消息节点);
            if (答复.状态==新原所求项答复状态::资源失败 || 答复.状态==新原所求项答复状态::前提已变化)
                return {};
            if (答复.状态!=新原所求项答复状态::已关联 || !答复.信息 || !答复.信息->发送
                || 答复.信息->答复!=待取用 || 答复.信息->原消息!=m.消息节点
                || 答复.信息->原文!=m.UTF8正文 || 答复.信息->UTC纳秒!=m.正式记录时间.纳秒)
                throw std::logic_error("pending scene answer no longer matches the formal reception");
            return work.观察;
        } catch (const std::bad_alloc&) { return {}; }
          catch (const std::length_error&) { return {}; }
    }
    const auto 原阶段=work.前置;const auto 原定位=work.定位;const auto 原交接=work.行动请求已交接;
    const auto 原待收=work.待收;
    const bool 原终结=work.终结;
    const auto 提交进度=[&]() {
        std::lock_guard g(impl.锁);auto& actual=impl.进度.at(m.消息节点);
        if (actual.待首次读回场景答复 || actual.终结!=原终结 || actual.待收!=原待收) return false;
        if(work.终结){work.组合问.reset();work.待收.reset();work.就绪.reset();work.见证.reset();work.续段.reset();}
        const auto c=impl.会话组.find(m.来源.公开宿主会话);
        const bool 封存=c!=impl.会话组.end() && c->second.封存;
        if (封存 && work.观察.待取用场景答复 && !actual.终结
            && actual.定位==原定位 && actual.行动请求已交接==原交接) {
            work.前置=实现::前置阶段::已停用;
            work.观察.待交接前置输入.reset();
            actual=实现::调度(work);
            return true;
        }
        if(actual.前置!=原阶段||actual.定位!=原定位||actual.行动请求已交接!=原交接)return false;
        if(封存) {
            actual.前置=实现::前置阶段::已停用;
            actual.观察.待交接前置输入.reset();
            return false;
        }
        // 含会话字符串的拷贝可能分配失败，不向进度表发布部分更新。
        static_assert(std::is_nothrow_move_assignable_v<实现::调度>);
        actual=实现::调度(work);return true;
    };
    auto out=work.观察;out.M=m.消息节点;out.已核缺名.reset();
    if (work.前置 == 实现::前置阶段::待接纳) {
        using S = 新语言分界工程状态;
        using P = 实现::前置阶段;
        if (!work.定位) throw std::logic_error("preunderstanding handoff lacks source");
        if (stop.stop_requested() || !会话仍活跃(m)) return {};
        if (!work.定位->正式原文范围) {
            步骤 = "建立或取得接收原文范围";
            const auto& p = *work.定位;
            const auto 范围 = d.语言世界.建立或取得接收原文范围(d.语言, p.来源, p.前置来源节点, p.语言节点);
            out.阶段 = 阶段::前置输入治理等待;
            out.原因 = "等待原文范围与实际特征就绪";
            switch (范围.状态) {
            case S::已完成:
                if (!范围.信息) throw std::logic_error("received range success without information");
                work.定位->正式原文范围 = 范围.信息->节点;
                break;
            case S::未找到:
                work.前置 = P::待重入;
                out.原因 = "原文范围来源未找到，重新读取原消息";
                break;
            case S::资源失败:
                out.阶段 = 阶段::资源延后;
                out.原因 = "原文范围建立资源未完成";
                break;
            case S::未初始化:
            case S::材料未就绪:
            case S::前提已变化:
                break;
            case S::输入拒绝:
            case S::未支持:
                (void)记录逻辑错误日志(L"接收需求认知", L"建立或取得接收原文范围", L"正式前置输入的范围定位被拒绝。");
                work.前置 = P::已停用;
                work.终结 = true;
                out.阶段 = 阶段::非支持输入;
                out.原因 = "正式前置输入的范围定位被拒绝";
                break;
            }
        }
        out.待交接前置输入.reset();
        if (out.词条准入) {
            out.阶段 = 阶段::前置输入待治理;
            out.原因 = "按同源正式词段提交当前普通内容词名称缺口";
            out.待交接前置输入 = work.定位;
        } else if (work.定位->正式原文范围) {
            步骤 = "采用接收分词候选";
            const auto& p = *work.定位;
            const auto 候选 = d.语言世界.采用接收分词候选(
                d.语言, *p.正式原文范围, p.前置来源节点, d.特征值, d.词, stop);
            out.阶段 = 阶段::前置输入治理等待;
            out.原因 = "等待同源分词候选材料";
            switch (候选.状态) {
            case S::已完成:
                if (!候选.信息) throw std::logic_error("received lexical candidate adoption missing");
                out.阶段 = 阶段::前置输入待治理;
                out.原因 = "已按原文来源采用分词候选，等待前置材料交接";
                out.待交接前置输入 = work.定位;
                break;
            case S::未找到:
                work.定位->正式原文范围.reset();
                break;
            case S::资源失败:
                out.阶段 = 阶段::资源延后;
                out.原因 = "原文分词候选资源未完成";
                break;
            case S::未初始化:
            case S::材料未就绪:
            case S::前提已变化:
                break;
            case S::输入拒绝:
            case S::未支持:
                work.前置 = P::已停用;
                work.终结 = true;
                out.阶段 = 阶段::非支持输入;
                out.原因 = "同源分词候选材料无法采用";
                break;
            }
        }
        work.观察 = out;
        work.下次 = std::chrono::steady_clock::now() + std::chrono::milliseconds(500);
        if (stop.stop_requested() || !提交进度()) return {};
        保存观察(out);
        return out;
    }
    if(work.前置==实现::前置阶段::具名等待 && 分界配置 && out.前置输入等待材料
        && out.前置输入等待材料->有效分界缺口) {
        const auto& 材料=*out.前置输入等待材料;
        using S=正式信息参数读取状态;
        try {
            if(stop.stop_requested()||!会话仍活跃(m))return {};
            using 准入状态 = 新语言分界工程状态;
            const auto& 定位 = 材料.定位;
            const auto 准入 = d.语言世界.采用接收词条准入(d.语言, 材料.有效分界缺口->范围,
                定位.前置来源节点, d.特征值, d.词, stop);
            if (准入.状态 == 准入状态::已完成) {
                if (!准入.信息) throw std::logic_error("source admission readback missing");
                work.分界询问已收束 = true;
                work.前置 = 实现::前置阶段::待正式词段解释;
                work.终结 = false;
                out.词条准入 = 接收词条准入证据{定位.来源, 定位.前置来源节点,
                    准入.信息->所属范围, 准入.信息->节点};
                out.原因 = "原消息已读回同范围的正式词条准入，待按正式词段解释";
            } else if (准入.状态 == 准入状态::资源失败) {
                资源();
            } else if (准入.状态 == 准入状态::输入拒绝 || 准入.状态 == 准入状态::未支持) {
                throw std::logic_error("formal reception admission source rejected");
            }
            if (!work.分界询问已收束 && 准入.状态 == 准入状态::未找到) {
                if(const auto 缺口=impl.读取当前分界缺口(材料)) {
                    const auto 取材=分界配置->取材->读取正式信息参数保护(缺口->范围,分界配置->材料范围概念);
                    if(取材.状态==S::资源失败)资源();
                    if(取材.状态==S::已读取&&取材.信息) {
                        const auto& 字段=取材.信息->直接内容组;
                        const auto 已知=[&](稳定编码 类型){
                            return std::any_of(字段.begin(),字段.end(),[&](const auto& 项){
                                return 项.特征类型==类型&&项.内容.状态==正式内容值状态::已知;
                            });
                        };
                        if(已知(分界配置->依据类型)||已知(分界配置->有效分界类型)) {
                            work.分界询问已收束=true;
                        } else if(已知(分界配置->候选类型)) {
                            work.分界询问输出=输出接收分界询问(d,*分界配置,材料.定位,缺口->范围,m,stop,
                                [&]{return 会话仍活跃(m);},out.原因);
                            if(work.分界询问输出){
                                work.分界询问已收束=true;
                                out.原因="正式分界问题已入列，等待明确关联回答";
                            }
                        }
                    }
                } else work.分界询问已收束=true;
            }
        } catch(const 推进中断& 中断) {
            if(stop.stop_requested())return {};
            out.原因=中断.原因;
            if (中断.状态==阶段::转换已停用) {
                work.前置=实现::前置阶段::转换已停用;
                out.阶段=阶段::转换已停用;
            }
        } catch(const std::bad_alloc&) {
            out.原因="正式分界询问资源延后";
        } catch(const std::length_error&) {
            out.原因="正式分界询问材料资源延后";
        }
        const bool 有新观察 = out.词条准入.has_value() || out.原因 != work.观察.原因;
        work.观察=out;
        work.下次=std::chrono::steady_clock::now()+std::chrono::milliseconds(500);
        if(!提交进度() || !有新观察)return {};
        保存观察(out);return out;
    }
    if(work.前置==实现::前置阶段::待重入) {
        work.前置=实现::前置阶段::无;work.观察.前置输入等待材料.reset();out.前置输入等待材料.reset();
    }
    if(work.终结&&out.阶段==阶段::已读回行动请求&&!work.行动请求已交接) {
        if(!out.U||!out.D||!out.H||!out.受请求者||!out.需求来源)
            throw std::logic_error("completed request handoff source missing");
        const 新行动请求承接来源 source{{*out.需求来源,*out.U},*out.D,*out.H,*out.受请求者};
        const auto fresh=d.需求.读取行动请求承接来源保护(source);
        if(stop.stop_requested())return {};
        out.待交接请求.reset();
        switch(fresh.状态) {
        case 新行动请求来源读取状态::已读取:
            if(!fresh.信息||fresh.信息->来源!=source||fresh.完整保护.empty())
                throw std::logic_error("request handoff readback payload missing");
            out.待交接请求=source;out.原因="正式行动请求待自我邮箱接纳";break;
        case 新行动请求来源读取状态::前提已变化:
            out.原因="请求来源前提变化，保留原认知进度等待重新读取";break;
        case 新行动请求来源读取状态::依赖未就绪:
        case 新行动请求来源读取状态::资源失败:
            out.原因="请求来源读取暂未完成，保留原认知进度等待重试";break;
        default:throw std::logic_error("completed request handoff source inconsistent");
        }
        // 认知阶段13保持已发生事实；本次未取得来源时不交付待交接值。
        work.观察=out;work.下次=std::chrono::steady_clock::now()+std::chrono::milliseconds(500);
        if(!提交进度())return {};保存观察(out);return out;
    }
    bool 本次终结=work.终结;
    const bool 正式词段重入 = work.前置 == 实现::前置阶段::待正式词段解释;
    const auto 进入步骤=[&](const char* name){
        步骤=name;
        if(stop.stop_requested())throw 推进中断{阶段::停止未完成,"停止前保留已接纳消息"};
        // 只更新工程观察，不提前改变已完成阶段或预造U/D。
        if (!正式词段重入 && work.观察.阶段 != 阶段::语言解释待完善) {
            auto current=out;current.原因=std::string("正在")+name;保存观察(current);
        }
    };
    try {
        进入步骤("读取正式会话语境");
        接收需求认知会话语境 context;
        {std::lock_guard g(impl.锁);const auto it=impl.会话组.find(m.来源.公开宿主会话);
            if(it==impl.会话组.end()||it->second.封存)throw 推进中断{阶段::非本次人类需求,"消息未接入活动正式会话语境，保留原始接收事实"};context=it->second.语境;}
        const 新接收认知来源键 请求键{m.消息节点,0,标量数(m.UTF8正文),{}};
        进入步骤("建立或取得正式原文来源");
        const auto pre = 正式词段重入 ? d.语言.读取前置来源(请求键,d.外设)
            : d.语言.建立或取得前置来源({请求键},d.外设);
        const auto 来源工程错误=[&](const char* 原因) {
            throw std::logic_error(std::string(原因)+"；M="+std::to_string(m.消息节点.值)
                +"；来源状态="+std::to_string(static_cast<unsigned>(pre.状态))
                +"；本次已发表来源="+std::to_string(pre.本次已发表身份 ? pre.本次已发表身份->值 : 0));
        };
        if(pre.状态!=新语言分界工程状态::已完成&&pre.信息)
            来源工程错误("前置来源非成功携带业务信息");
        switch(pre.状态) {
        case 新语言分界工程状态::已完成:break;
        case 新语言分界工程状态::资源失败:资源();
        case 新语言分界工程状态::前提已变化:漂移();
        case 新语言分界工程状态::未找到:
            throw 推进中断{阶段::非本次人类需求, "当前消息已无正式前置来源，结束本次交接"};
        default:来源工程错误("正式保留消息的前置来源返回不符合接线前置的状态");
        }
        if(!pre.信息)来源工程错误("前置来源成功却缺少正式载荷");
        const auto& 固定来源=*pre.信息;
        if(!有效(固定来源.节点)||固定来源.来源!=请求键
            ||固定来源.固定文本材料!=m.正文材料节点||固定来源.固定UTF8原文!=m.UTF8正文)
            来源工程错误("正式前置来源与选定消息不一致");
        const auto& k=固定来源.来源;
        if(stop.stop_requested())throw 推进中断{阶段::停止未完成,"停止前保留已接纳消息"};
        out.被动解释来源=k;
        进入步骤("读取原问并尝试绑定所求信息");
        auto 关联=关联所求信息(d,context,固定来源,m,stop);
        if (const auto& 回执=关联.新场景答复写回执) {
            if (!回执->本次已发表身份 || !有效(*回执->本次已发表身份))
                throw std::logic_error("scene answer publication receipt lacks its identity");
            const auto A=*回执->本次已发表身份;
            {
                std::lock_guard 锁(impl.锁);
                auto& 当前=impl.进度.at(m.消息节点);
                if (当前.终结) {
                    if (当前.观察.M==m.消息节点 && 当前.观察.U==A
                        && 当前.观察.阶段==阶段::已保存场景信息) return {};
                    throw std::logic_error("scene answer publication conflicts with terminal progress");
                }
                if (当前.待首次读回场景答复 && 当前.待首次读回场景答复!=A)
                    throw std::logic_error("scene answer publication conflicts with pending readback");
                当前.待首次读回场景答复=A;
                当前.下次=std::chrono::steady_clock::now()+std::chrono::milliseconds(500);
            }
            if (stop.stop_requested()) return {};
            if (回执->状态==答复状态::已关联)
                return 提升首读场景答复(A,*回执,std::move(out));
            if (回执->信息 || (回执->状态!=答复状态::资源失败 && 回执->状态!=答复状态::前提已变化))
                throw std::logic_error("scene answer publication has an invalid readback state");
            const bool 资源延后=回执->状态==答复状态::资源失败;
            out.阶段=资源延后 ? 阶段::资源延后 : 阶段::前提变化;
            out.原因=资源延后 ? "场景答复已发表，独立读回资源延后" : "场景答复已发表，独立读回前提变化";
            保存观察(out);
            return out;
        }
        if (关联.回答 || 关联.场景答复 || !关联.未决原因.empty()) {
            if (关联.场景答复) {
                答复观察(out,*关联.场景答复);
                work.下次=std::chrono::steady_clock::now()+std::chrono::milliseconds(500);
            } else if (关联.回答) {
                out.U=关联.回答->节点;
                out.S=关联.回答->含义.所属语言场景;
                out.阶段=阶段::已保存场景信息;
                out.原因="正式读回同一来话、实际发送与原问的回答关联";
                (void)记录运行日志(L"回答关联",L"语言所有者读回",
                    L"E="+std::to_wstring(关联.回答->表达需求.值)+L" M发="+std::to_wstring(关联.回答->发送消息.值)
                    +L" M答="+std::to_wstring(关联.回答->接收消息.值)+L" A="+std::to_wstring(关联.回答->节点.值));
            } else {
                out.阶段=阶段::对象未决;
                out.原因=std::move(关联.未决原因);
            }
            work.观察=out;
            work.终结=true;
            if (!提交进度()) return {};
            保存观察(out);
            return out;
        }
        // 零槽完整表达只登记来源场景信息。已关联回答和显式回复不作新的交往信号。
        if (const auto 意=d.语言.解释交往文面(m.UTF8正文);
            意 && !m.回应消息节点 && !m.关联问题 && m.来源.方向==新外设消息方向::接收) {
            const auto 场=d.语言世界.建立或取得接收来源场景(m.消息节点);
            if (场.状态==新来源子场景状态::资源失败) 资源();
            if (场.状态==新来源子场景状态::前提已变化 || !场.信息) 漂移();
            const auto 角色=d.语言.读取正式消息角色(m.消息节点,新外设消息方向::接收);
            using R=新接收指代调用状态;
            if (角色.状态==R::资源失败) 资源();
            if (角色.状态==R::结构不一致) throw std::logic_error("contact role invalid");
            if (角色.状态!=R::已完成 || !角色.信息 || !角色.信息->事实 || !角色.信息->说话者
                || !context.已绑定自我 || 角色.信息->受话者!=context.已绑定自我
                || 角色.信息->消息.UTF8正文!=m.UTF8正文 || !角色.信息->内部交互场景) 漂移();
            新接收场景信息 条;
            条.种类=新接收场景信息种类::招呼;
            条.来源消息=m.消息节点; 条.来源场景=场.信息->场景节点;
            条.交互场景=m.场景节点; 条.说话者=*角色.信息->说话者;
            条.时刻=m.正式记录时间.纳秒; 条.原文终点=static_cast<std::int64_t>(k.原文终点);
            using G=新语言知识含义操作;
            switch (*意) {
            case 新招呼种类::发起: 条.招呼操作=G::招呼发起;break;
            case 新招呼种类::维持: 条.招呼操作=G::招呼维持;break;
            case 新招呼种类::结束: 条.招呼操作=G::招呼结束;break;
            }
            const auto 保存=d.语言.建立或取得接收场景信息(条);
            using S=新接收场景信息保存状态;
            if (保存.状态==S::资源失败) 资源();
            if (保存.状态==S::前提已变化) 漂移();
            if (保存.状态==S::来源冲突) throw 推进中断{阶段::对象未决,"同源场景信息冲突"};
            const auto 读=d.语言.按来源消息读取接收场景信息(m.消息节点);
            if (!读 || 读->内容!=条 || 读->陈述节点!=保存.陈述节点) throw std::logic_error("contact readback mismatch");
            out.S=条.来源场景; out.阶段=阶段::已保存场景信息;
            out.原因="独读同源交往信息="+std::to_string(读->陈述节点.值);
            work.观察=out; work.终结=true;
            if (!提交进度()) return {};
            保存观察(out);
            return out;
        }
        // 只等本次已经交付的词出现。上面的答复关联仍优先，新消息有独立的进度。
        // 未取得变化时不占用来话读段；有变化时仍须重走目录、选择、角色及采用核验。
        if (待派 && !正式词段重入 && work.已核词序 && !work.就绪 && !work.续段
            && !work.待收 && !work.观察.U && work.观察.阶段==阶段::语言解释待完善
            && work.观察.被动解释来源==k) {
            using S=新语言分界工程状态;
            bool 等待=false;
            if (work.已核多义词序==work.已核词序) {
                const auto 选=d.语言.读取单次词义(m.消息节点,m.正文材料节点,*work.已核词序);
                if (选.状态==S::资源失败) 资源();
                if (选.状态==S::未找到) {
                    const auto 义=d.语言.读取单次词义候选(固定来源.节点,*work.已核词序,d.词,d.名称,d.存在概念);
                    if (义.状态==S::资源失败) 资源();
                    等待=义.状态==S::已完成 && 义.信息 && 义.信息->候选.size()>1;
                }
            } else if (work.已交缺名词序==work.已核词序 && work.观察.已核缺名
                && work.观察.已核缺名->依据==work.已核词序) {
                const auto 核=读取交往认知(m.消息节点,context.语言);
                if (核.状态==S::资源失败) 资源();
                等待=核.状态==S::已完成 && 核.信息 && 核.信息->依据==work.已核词序;
            }
            if (等待) {
                // 首次已核缺名仍要交给服务取得目标重读；以后仅等同一词出现的正式依据变化。
                const bool 通知=work.待交缺名观察 && work.已核多义词序!=work.已核词序 && work.观察.已核缺名;
                work.待交缺名观察=false;
                work.下次=std::chrono::steady_clock::now()+std::chrono::milliseconds(500);
                if (!stop.stop_requested() && 提交进度() && 通知) return work.观察;
                return {};
            }
            work.待交缺名观察=false;
        }
        // 回答及已发表的关联均在上方收口。只有此处允许普通来话让出。
        if(待派&&!正式词段重入) {
            if(!context.已绑定自我)throw 推进中断{阶段::前提变化,"活动会话等待自我"};
            const 新来话模式定位 p{k,m.来源,m.场景节点,m.窗口节点,固定来源.节点,
                m.正文材料节点,context.语言,*context.已绑定自我,context.现实根,m.接纳会话绑定人};
            本次材料=std::move(work.就绪);
            if(本次材料&&本次材料->定位!=p)本次材料.reset();
            if(!本次材料) {
                新来话模式段 q{p,新来话模式工序::全集,{}};
                if(work.续段&&work.续段->定位==p)q=*work.续段;
                bool 已占用=false;
                std::shared_ptr<const 来话模式库> 就绪库;
                {
                    std::lock_guard 锁(impl.锁);
                    已占用=std::ranges::any_of(impl.进度,[](const auto& i){return i.second.待收.has_value();});
                    const auto it=impl.来话库.find(p.语言节点);
                    if(it!=impl.来话库.end())就绪库=it->second;
                }
                if(已占用) {
                    work.续段=std::move(q);
                    // 等待唯一交接位置，不滚动延后到期时点或反复占用优先次数。
                    work.下次=std::chrono::steady_clock::now();
                    if(!stop.stop_requested())(void)提交进度();
                    return {};
                }
                // 让出期间另一条消息可能已完成同语种取材。只复用受保护的库，
                // 按本 M 重新核源，不能继承另一消息的角色、定位或未命中见证。
                if(q.工序!=新来话模式工序::词出现复核 && q.工序!=新来话模式工序::称名复核
                    && 就绪库&&(!q.前段||q.前段->库!=就绪库)) {
                    q.工序=新来话模式工序::复核;
                    q.前段=std::make_shared<新来话模式材料>(新来话模式材料{p,std::move(就绪库)});
                }
                work.续段.reset();
                static_assert(std::is_nothrow_move_constructible_v<新来话模式段>);
                work.待收=q;
                try {
                    if(!stop.stop_requested()&&提交进度())待派->emplace(std::move(q));
                } catch (...) {
                    // 自我尚未取得待派段，资源延后提交不得留下无主待收。
                    work.待收.reset();
                    throw;
                }
                return {};
            }
            进入步骤("核验待消费来话目录及消息角色");
            const auto& 库=本次材料->库;
            if(!库||!库->保护)throw std::logic_error("incomplete inbound knowledge delivered");
            if(!库->保护->empty()&&!核来话保护(全局基础数据集.核验联合节点预期(*库->保护))) {
                std::lock_guard 锁(impl.锁);
                const auto it=impl.来话库.find(p.语言节点);
                if(it!=impl.来话库.end()&&it->second==库)impl.来话库.erase(it);
                work.见证.reset();漂移();
            }
            d.来话=本次材料.get();
            work.依据变化续办=false;
            旧见证=std::move(work.见证);
            if(库->可复用) {
                const auto 角色=d.语言.读取正式消息角色(m.消息节点,新外设消息方向::接收);
                using RS=新接收指代调用状态;
                if(角色.状态==RS::资源失败)资源();
                if(角色.状态==RS::前提已变化)漂移();
                if(角色.状态==RS::结构不一致)throw std::logic_error("inbound witness role invalid");
                if(角色.状态==RS::已完成&&角色.信息&&角色.信息->事实&&角色.信息->说话者
                    &&角色.信息->受话者==context.已绑定自我&&角色.信息->内部交互场景) {
                    const auto& r=*角色.信息;
                    if(旧见证&&旧见证->库.lock()==库&&旧见证->定位==p&&旧见证->会话==context
                        &&旧见证->角色.消息.UTF8正文==m.UTF8正文&&旧见证->角色.事实==r.事实
                        &&旧见证->角色.说话者==r.说话者&&旧见证->角色.受话者==r.受话者
                        &&旧见证->角色.内部交互场景==r.内部交互场景
                        &&核来话保护(全局基础数据集.核验只读预期(旧见证->角色.证据预期)))d.未命中=旧见证.get();
                    本次见证=std::make_shared<来话未命中见证>();
                    本次见证->库=库;本次见证->定位=p;本次见证->角色=r;本次见证->会话=context;
                    d.收集=本次见证.get();
                }
            }
        }
        using A=新语言含义采用状态;
        进入步骤("读取或保存正式认知主张");
        auto 认知 = d.语言.读取接收认知主张(k);
        if (认知.状态 == A::资源失败) 资源();
        if (认知.状态 == A::前提已变化) 漂移();
        if (认知.状态 == A::未找到) {
            if (auto 结果 = 采用接收认知表述(d, context, 固定来源, stop)) 认知 = std::move(*结果);
        }
        if (认知.状态 == A::已采用 || 认知.状态 == A::精确重复) {
            if (!认知.信息) throw std::logic_error("formal cognition claim missing");
            out.U = 认知.信息->节点;
            out.H = 认知.信息->说话者;
            out.S = 认知.信息->网.所属语言场景;
            out.阶段 = 阶段::已读回认知主张;
            out.原因 = "正式读回同源认知主张及其引文";
            work.观察 = out;
            work.终结 = true;
            if (!提交进度()) return {};
            保存观察(out);
            try {
                (void)记录运行日志(L"接收需求认知",L"认知主张读回",
                    L"M="+std::to_wstring(out.M.值)+L" U="+std::to_wstring(out.U->值));
            } catch (const std::bad_alloc&) { /* 不改变正式认知结果。 */ }
            return out;
        }
        进入步骤("读取或保存正式身份含义");
        auto 身份=d.语言.读取接收身份含义(k);
        bool 身份材料适用=身份.状态!=A::未找到;
        if(!身份材料适用) {
            if(auto 候选=解释首批接收身份(d,context,固定来源,stop)) {
                身份材料适用=true;
                身份=d.语言.建立或取得接收身份含义(候选->含义,候选->保护,d.语言世界,d.词);
            }
        }
        if(身份材料适用) {
            if(身份.状态==A::资源失败) 资源();
            if(身份.状态==A::前提已变化) 漂移();
            if((身份.状态!=A::已采用 && 身份.状态!=A::精确重复) || !身份.信息
                || 身份.信息->来源!=k || !身份.信息->网.所属语言场景)
                throw 推进中断{阶段::对象未决,"同源身份材料未完整发表"};
            out.U=身份.信息->节点;
            out.H=身份.信息->说话者;
            out.S=身份.信息->网.所属语言场景;
            out.阶段=阶段::已保存场景信息;
            out.原因="已独立读回同源身份主张，待自我核验";
            work.观察=out;
            work.终结=true;
            if(!提交进度()) return {};
            保存观察(out);
            return out;
        }

        进入步骤("读取或保存正式语言表达");
        const auto 是疑问 = [](const 新接收统一含义& 表达) {
            return 表达.网.根.value().表达用途 == 新表达用途::疑问;
        };
        const auto 是只读信息请求 = [](const 新接收统一含义& 表达) {
            return 读取直接只读祈使取值形状(表达.网).has_value();
        };
        const auto 需公开读回 = [&](const 新接收统一含义& 表达) {
            if (解码方向称名(表达)) return true;
            if (const auto* root=读取认知内容项(表达.网,表达.网.根.value().内容引用)) {
                const auto* op=std::get_if<新内容算子>(&root->内容);
                if (op && (op->态度种类==新态度种类::假设 || op->种类==新内容算子种类::量化)) return true;
            }
            const auto& 网 = 表达.网;
            if (网.内容项组.size() == 1 && std::holds_alternative<新定义关系实例>(网.内容项组.front().内容))
                return true;
            if (读取认知内嵌类属(网) || 读取认知内嵌关系(网)) return true;
            return 是疑问(表达) || 是只读信息请求(表达) || std::ranges::any_of(网.内容项组,[&](const auto& 项) {
                const auto* 事件 = std::get_if<新事件含义单元>(&项.内容);
                const auto* 篇章 = std::get_if<新篇章组合>(&项.内容);
                return (事件 && 事件->动作发生) || 读取未限定状态变化(项)
                    || (篇章 && 篇章->种类 == 新篇章组合种类::文本顺序)
                    || 读取内联并列归类(网,项).has_value() || 读取内联共享主体动作(网,项).has_value()
                    || 读取内联转折否定归类(网,项).has_value()
                    || 是普通子句篇章(网,项)
                    || (网.根.value().表达用途 == 新表达用途::陈述 && 是双分支条件算子(项));
            });
        };
        const auto 提交正式关系回答 = [&](const 新接收统一含义& 采用,
            std::span<const 统一关系处理结果> 读取组,std::span<const 正式句式句型对应项> 组合)
            -> std::optional<稳定编码> {
            if ((!是疑问(采用) && !是只读信息请求(采用)) || !会话仍活跃(m)
                || 采用.来源.接收消息节点!=m.消息节点) return {};
            const auto 未入列 = [&](std::string_view 环节,int 状态=-1) -> std::optional<稳定编码> {
                out.原因 += "；正式回答未入列：";
                out.原因 += 环节;
                if (状态>=0) out.原因 += "（"+std::to_string(状态)+"）";
                return {};
            };
            检查认知停止(stop);
            std::vector<基础联合节点快照> 已出站读据;
            auto 回答=d.语言.读取出站具体表达(采用.节点,&已出站读据);
            if (回答 && !回答->所用回答句式) return 未入列("既有表达无正式回答句式");
            if (!回答) {
                if (读取组.size()!=1 || 组合.size()>1) return 未入列("未确定唯一待求及句型");
                using RS=统一关系状态;
                const auto& 原读取=读取组.front();
                const bool 空答=原读取.候选.empty() && 原读取.见证.empty();
                if (原读取.状态!=RS::已完整枚举 || !原读取.已核使用 || 原读取.正式读据.empty()
                    || (!空答 && (原读取.候选.size()!=1 || 组合.empty())))
                    return 未入列("当次查询未得到可确定的单项回答");
                const 关系概念类 登记;
                const 关系处理服务 关系(登记,d.存在,d.特征,&d.需求,nullptr,&d.外设,nullptr,nullptr,
                    &d.现实场景,&d.名称,&d.词,nullptr,nullptr,d.本窗世界,nullptr,&d.特征值,nullptr,
                    &d.二次概念,&d.语言世界,&d.语言,&d.外设);
                const auto 场景=d.语言世界.建立或取得出站来源场景(采用.节点);
                if (场景.状态==新来源子场景状态::资源失败) 资源();
                if (!场景.信息 || (场景.状态!=新来源子场景状态::已建立 &&
                        场景.状态!=新来源子场景状态::已存在)) return 未入列("来源场景不可用",static_cast<int>(场景.状态));
                // 新场景会新增对原含义和语言世界的引用；发表证据必须在最后一次装配写入之后取得。
                auto 同视图=原读取;
                if (空答) {
                    const auto 读=d.语言.读取正式接收统一含义(采用.来源);
                    if (读.状态==新语言含义采用状态::资源失败) 资源();
                    if (读.状态!=新语言含义采用状态::已采用 || !读.信息 || 读.完整保护.empty()
                        || 读.信息->节点!=采用.节点 || 读.信息->网!=采用.网) return 未入列("原问前提已变化");
                    接收入站需求 本次{*读.信息,读.完整保护};
                    本次.句型组合.assign(组合.begin(),组合.end());
                    auto 结果=读取接收句型组合(d,本次,stop);
                    if (结果.size()!=1) return 未入列("原问查询范围不唯一");
                    同视图=std::move(结果.front());
                } else if (场景.状态==新来源子场景状态::已建立)
                    同视图=处理已匹配入站句型(采用.网,组合.front(),关系,stop);
                if (同视图.状态==RS::资源失败) 资源();
                if (同视图.状态==RS::前提已变化) 检查认知停止(stop);
                if (同视图.状态!=RS::已完整枚举 || !同视图.已核使用 ||
                    同视图.已核使用->定义!=原读取.已核使用->定义 ||
                    同视图.已核使用->外参!=原读取.已核使用->外参 ||
                    同视图.候选!=原读取.候选 || 同视图.见证!=原读取.见证)
                    return 未入列("当次结果在准备回答场景后发生变化");
                std::vector<基础联合节点快照> 成文读据;
                std::string_view 补项未完成;
                std::optional<新关系实例树> 网;
                正式模板成文结果 成文{表达模式匹配状态::含义未支持};
                if (空答) {
                    进入步骤("按原问限定查询范围并独立回读陈述");
                    if (同视图.正式读据.empty()) return 未入列("查询缺完整保护");
                    成文读据=同视图.正式读据;
                    成文=成文并独读限定陈述(d,采用,场景.信息->场景节点,成文读据,stop);
                } else {
                    网=形成正式关系补项回答陈述(采用.网,组合.front(),同视图,关系,成文读据,&补项未完成);
                    if (!网 || 成文读据.empty()) return 未入列(补项未完成.empty() ? "回答含义或保护读据缺失" : 补项未完成);
                    网->所属语言场景=场景.信息->场景节点;
                    const 语言图交互上下文 交互{m.消息节点,采用.受话者,采用.说话者,context.现实根};
                    const auto& 候选=同视图.候选;
                    const auto 用途=候选.size()==1 && std::holds_alternative<统一关系带单位I64>(候选.front())
                        ? 陈述模板用途::事实准确值陈述 : 陈述模板用途::正常陈述;
                    成文=成文正式结构表达(d,*网,采用.语言,交互,用途,成文读据,stop,nullptr,{},true);
                }
                using P=表达模式匹配状态;
                if (空答) (void)记录运行日志(L"正式关系回答",L"查询投影独读",
                    L"M="+std::to_wstring(m.消息节点.值)+L" U="+std::to_wstring(采用.节点.值)
                    +L" R="+std::to_wstring(同视图.已核使用->定义.值)+L" 完整枚举=0项 读据="+std::to_wstring(成文读据.size())
                    +L" 成文状态="+std::to_wstring(static_cast<int>(成文.状态))
                    +L" 回读句式="+std::to_wstring(成文.独立回读 ? 成文.独立回读->模式.值 : 0));
                if (成文.状态==P::前提变化) 漂移();
                if (成文.状态==P::停止) 检查认知停止(stop);
                if (成文.状态==P::额度不足) 资源();
                if (成文.状态!=P::已完成 || !成文.独立回读 || 成文.正文.empty() ||
                    (!空答 && !正式含义语义等价(*网,成文.独立回读->关系实例树))) return 未入列("正式成文或独立语义核对未通过",static_cast<int>(成文.状态));
                auto& 回读网=成文.独立回读->关系实例树;
                const auto 根=std::ranges::find(回读网.内容项组,回读网.根.value().内容引用,&新关系出现::编号);
                const auto 模式=成文.独立回读->模式;
                if (根==回读网.内容项组.end() || !有效(模式)) return 未入列("独立读回未取得正式句式");
                if (std::ranges::find(根->所用知识组,模式)==根->所用知识组.end()) 根->所用知识组.push_back(模式);
                并保护(成文读据,成文.独立回读->关系读据);
                if (!会话仍活跃(m)) return {};
                std::string_view 未发表环节;
                const auto 写=d.语言.建立或取得正式关系回答表达(场景.信息->场景节点,采用.来源,
                    采用.节点,回读网,模式,成文.正文,成文读据,&未发表环节);
                if (!写) return 未入列(未发表环节.empty() ? "正式回答表达未发表" : 未发表环节);
                回答=d.语言.读取出站具体表达(采用.节点,&已出站读据);
                if (!回答 || 回答->节点!=写->节点 || 回答->关系实例树!=写->关系实例树 ||
                    回答->候选话语原文!=写->候选话语原文 || 回答->所用回答句式!=模式) return 未入列("正式回答表达独立读回不一致");
                if (空答) out.原因+="；限定域否定存在已核正文及表达独读：U="+std::to_string(采用.节点.值)
                    +"；关系="+std::to_string(同视图.已核使用->定义.值)+"；句式="+std::to_string(模式.值)
                    +"；正式表达="+std::to_string(回答->节点.值);
            }
            检查认知停止(stop);
            if (!回答 || 回答->来源!=采用.节点 || !回答->所用回答句式 ||
                已出站读据.empty() || !会话仍活跃(m)) return 未入列("回答保护或会话不可用");
            const auto 窗=d.外设.按场景读取交互场景(m.场景节点);
            const auto 原=d.外设.读取消息保护(m.消息节点);
            if (原.状态==新外设事实状态::资源失败) 资源();
            if (!窗 || !窗->来源.定位.输出队列特征 || 窗->来源.定位.窗口节点!=m.窗口节点 ||
                窗->来源.公开宿主会话!=m.来源.公开宿主会话 || 窗->来源.对话框标识!=m.来源.对话框标识 ||
                原.状态!=新外设事实状态::已完成 || !原.消息 || 原.消息->来源!=m.来源 ||
                原.消息->UTF8正文!=m.UTF8正文 || 原.完整保护.empty()) return 未入列("原窗或原消息保护不符");
            并保护(已出站读据,原.完整保护);
            const auto 入列=d.外设.提交输出({窗->来源.定位,回答->候选话语原文,{},{},{},{},
                m.消息节点,回答->节点,已出站读据});
            if (入列.状态==新外设输出队列状态::资源失败) 资源();
            if ((入列.状态!=新外设输出队列状态::已入列 && 入列.状态!=新外设输出队列状态::已复用)
                || !入列.消息 || 入列.消息->答复原消息!=m.消息节点 ||
                入列.消息->答复正式表达!=回答->节点) return 未入列("输出队列未接收正式回答",static_cast<int>(入列.状态));
            (void)记录运行日志(L"正式关系回答",L"原窗入列",
                L"M="+std::to_wstring(m.消息节点.值)+L" U="+std::to_wstring(采用.节点.值)
                +L" A="+std::to_wstring(回答->节点.值)+L" O="+std::to_wstring(入列.消息->消息节点.值));
            return 入列.消息->消息节点;
        };
        const auto 报告表达 = [&](const 新接收统一含义& 已采用,
            bool 已保存调整需求 = false,std::span<const 统一关系处理结果> 读取组 = {},
            std::span<const 正式句式句型对应项> 组合 = {},
            const std::optional<新接收整体绑定>& 绑定 = {}) -> std::optional<接收需求认知观察> {
            if (m.回应消息节点 && 已采用.网.根 && 已采用.网.根->表达用途==新表达用途::陈述) {
                const auto 答=关联所求信息(d,context,固定来源,m,stop,nullptr,true);
                if (!答.回答)
                    (void)记录运行日志(L"接收需求认知",L"正式陈述未绑定原问",L"M="+std::to_wstring(m.消息节点.值)
                        +L" U="+std::to_wstring(已采用.节点.值)+L" parts="+std::to_wstring(已采用.网.内容项组.size()));
                if (答.回答) {
                    (void)记录运行日志(L"接收需求认知",L"正式说明与原问绑定",L"M="+std::to_wstring(m.消息节点.值)
                        +L" U="+std::to_wstring(已采用.节点.值)+L" E="+std::to_wstring(答.回答->表达需求.值)
                        +L" A="+std::to_wstring(答.回答->节点.值));
                }
            }
            if (已采用.网.根 && 已采用.网.内容项组.size()==1) {
                const auto& 项=已采用.网.内容项组.front();
                if (项.所用知识组.size()==1) {
                    std::wstring 摘要=L"M="+std::to_wstring(m.消息节点.值)+L" U="+std::to_wstring(已采用.节点.值)
                        +L" pattern="+std::to_wstring(项.所用知识组.front().值);
                    const auto 记角色=[&](const 新表达指称& 值) {
                        if (const auto* 指称=std::get_if<新绑定指称>(&值))
                            摘要+=L" ref="+std::to_wstring(指称->节点.值);
                    };
                    if (const auto* 动=std::get_if<新定义关系实例>(&项.内容)) {
                        摘要+=L" relation="+std::to_wstring(动->定义.值);
                        for(const auto& 参:动->参数组) 记角色(参.取值);
                    } else if (const auto* 静=std::get_if<新静态含义单元>(&项.内容)) {
                        记角色(静->主体);
                        if (const auto* 类属=std::get_if<新概念归属谓项>(&静->谓项)) 记角色(类属->概念);
                    }
                    for (const auto& pos:项.原文范围组) 摘要+=L" slot="+std::to_wstring(pos.起始)+L"+"+std::to_wstring(pos.长度);
                    (void)记录运行日志(L"接收需求认知",L"单层关系采用独读",摘要);
                }
            }
            out.U = 已采用.节点;
            out.H = 已采用.说话者;
            out.S = 已采用.网.所属语言场景;
            out.阶段 = 阶段::已保存场景信息;
            out.原因 = 已保存调整需求 ? "已独立读回同源复合含义与场景调整需求"
                : 解码方向称名(已采用) ? "已独立读回同源方向称名陈述"
                : 是疑问(已采用) ? "已独立读回同源正式语言疑问"
                : 是只读信息请求(已采用) ? "已独立读回同源只读信息请求"
                : 已采用.网.根->表达用途==新表达用途::祈使 ? "已独立读回同源请求" : "已独立读回同源正式语言陈述";
            if (const auto* root=读取认知内容项(已采用.网,已采用.网.根.value().内容引用)) {
                const auto* op=std::get_if<新内容算子>(&root->内容);
                if (绑定) {
                    const auto& b=*绑定;
                    if (已采用.网.所属语言场景!=b.父场景 || !有效(b.整体))
                        throw std::logic_error("invalid received role scope");
                    out.原因+="；归属关系="+std::to_string(b.归属关系.值)+"；句型="+std::to_string(b.句型.值)
                        +"；父场景="+std::to_string(b.父场景.值)+"；整体="+std::to_string(b.整体.值)
                        +"；成员类别="+std::to_string(b.成员类别.值)+"；数量="+std::to_string(std::get<std::int64_t>(b.数量.准确值))
                        +"；单位="+std::to_string(b.数量.单位.值)+"；内部直接成员="+std::to_string(b.直接成员数)
                        +"；内部子场景="+std::to_string(b.直接子场景数);
                } else if (op && op->态度种类==新态度种类::假设) {
                    auto basis=读取定量假设构造依据({已采用.来源,已采用.节点});
                    auto& premise=basis.前提;
                    using L=新语言含义采用状态;
                    if (premise.状态==L::资源失败) 资源();
                    if (premise.状态==L::前提已变化 || premise.状态==L::未找到) 漂移();
                    if (premise.状态==L::已采用 && premise.读据) {
                        const auto& h=*premise.读据;
                        if (h.用途!=已采用.网.根->表达用途 || h.提出者!=已采用.说话者 || h.受话者!=已采用.受话者 ||
                            h.语言场景!=已采用.网.所属语言场景 || h.原文材料!=已采用.原文材料) 漂移();
                        out.原因+="；前提来源="+std::to_string(h.来源.键.接收消息节点.值)
                            +"；关系视图同源正文="+std::to_string(h.原文材料.值)
                            +"；提出者="+std::to_string(h.提出者.值)
                            +"；受话者="+std::to_string(h.受话者.值)
                +"；限域概念="+std::to_string(h.类别.值);
            if (basis.参与对象数)
                out.原因+="；原消息参与对象数（视图去重）="+std::to_string(*basis.参与对象数);
                        if (const auto* pending=std::get_if<待完善存在概念信息>(&basis.类别)) {
                            out.原因+="；类别定义待完善，未取得构造资格";
                            const auto names=d.名称.读取词条名称候选保护(pending->来源.词条);
                            using N=概念名称关系查询状态;
                            if (names.状态==N::资源失败 || names.状态==N::工程未完成 || names.状态==N::读取未完成) 资源();
                            if (names.状态==N::读取漂移 || names.状态==N::依赖已变化) 漂移();
                            if (names.状态==N::已找到) {
                                并保护(premise.完整保护,names.完整保护);
                                out.原因+="；原词名称关系数="+std::to_string(names.候选组.size());
                            }
                            if (!核来话保护(全局基础数据集.核验联合节点预期(premise.完整保护))) 漂移();
                        } else if (const auto* def=std::get_if<存在概念信息>(&basis.类别)) {
                            out.原因+="；已读正式类别定义，定义特征项数="+std::to_string(def->特征组.size())
                                +"；零特征存在根="+std::to_string(basis.零特征存在根.value().值);
                        } else out.原因+="；未取得正式类别定义";
                        out.原因+="；离散数量类型="+std::to_string(h.数量.类型.值);
                        out.原因+="；数量="+std::to_string(std::get<std::int64_t>(h.数量.准确值))
                            +"；单位="+std::to_string(h.数量.单位.值)
                            +(h.用途==新表达用途::祈使 ? "；请求受话者设想该整体，待服务治理核验"
                                                   : "；仅保留假设，构造须有独立用途");
                    } else out.原因+="；未取得定量类属前提";
                }
                if (绑定 || (op && op->态度种类==新态度种类::假设)) {
                    const 语言图交互上下文 交互{m.消息节点,已采用.说话者,已采用.受话者,context.现实根};
                    std::vector<基础联合节点快照> 证据;
                    const auto 文=成文正式结构表达(d,已采用.网,已采用.语言,交互,陈述模板用途::正常陈述,
                        证据,stop,&已采用.来源,已采用.节点);
                    if (文.状态==表达模式匹配状态::额度不足) 资源();
                    if (文.状态==表达模式匹配状态::前提变化) 漂移();
                    if (文.状态==表达模式匹配状态::已完成 && 文.独立回读 &&
                        正式含义语义等价(已采用.网,文.独立回读->关系实例树)) out.原因+="；成文独读="+文.正文;
                    else out.原因+="；成文独读未闭合="+std::to_string(static_cast<unsigned>(文.状态));
                }
            }
            out.描述对齐候选组=读取同窗描述候选(d,已采用,stop);
            if(是疑问(已采用) && !读取组.empty() && 组合.empty()) {
                for(const auto& 项:已采用.网.内容项组)if(const auto* r=std::get_if<新定义关系实例>(&项.内容)) {
                    out.原因+="；原问关系="+std::to_string(r->定义.值);
                    for(const auto& p:r->参数组) {
                        if(const auto* e=std::get_if<新绑定指称>(&p.取值))
                            out.原因+="；给定["+std::to_string(p.逻辑位置)+"]="+std::to_string(e->节点.值);
                        if(const auto* x=std::get_if<新疑问代词实例>(&p.取值))
                            out.原因+="；待求["+std::to_string(p.逻辑位置)+"]类型="+std::to_string(x->待求类型概念.值);
                    }
                }
            }
            for (const auto& 读取 : 读取组) {
                using RS=统一关系状态;
                if (!读取.已核使用 || 读取.正式读据.empty()) out.原因 += "；基础处理无完整回执";
                else if (读取.状态==RS::已完整枚举) {
                    const auto* v=读取.候选.size()==1 ? std::get_if<统一关系带单位I64>(&读取.候选.front()) : nullptr;
                    if (v) out.原因 += "；已取得受保护的待求项：I64="+std::to_string(v->数值)+"；单位="+std::to_string(v->单位.值);
                    else out.原因 += "；受保护待求项数="+std::to_string(读取.候选.size());
                }
                else if (读取.状态==RS::成立) out.原因 += "；关系成立";
                else if (读取.状态==RS::不成立) out.原因 += "；关系不成立";
                else if (读取.状态==RS::当前值未知) out.原因 += "；当前值未知";
                else if (读取.状态==RS::目标未知) out.原因 += "；待求项未知";
                else out.原因 += "；基础处理未取得待求项";
            }
            if (const auto 输出=提交正式关系回答(已采用,读取组,组合))
                out.原因 += "；同窗正式回答已入列："+std::to_string(输出->值);
            work.观察 = out;
            work.终结 = true;
            if (!提交进度()) return {};
            保存观察(out);
            return out;
        };
        const auto 接续称名 = [&](const 新接收统一含义结果& 读回)
            -> std::optional<接收需求认知观察> {
            const auto& 原=*读回.信息;
            检查认知停止(stop);
            if (!会话仍活跃(m))
                throw 推进中断{阶段::非本次人类需求,"称名陈述原会话已封存"};
        稳定编码 词条{};
        const auto 核=核方向称名来源(读回,本次材料->定位,d.名称,词条);
        using B=概念名称关系查询状态;
        switch (核) {
        case B::已找到: break;
        case B::资源失败: 资源();
        case B::依赖已变化: case B::读取漂移: case B::依赖不存在: 漂移();
        case B::未找到: return 报告表达(原);
        default: throw std::logic_error("invalid naming source");
        }
            out.U=原.节点;
            out.H=原.说话者;
            out.S=原.网.所属语言场景;
            out.阶段=阶段::已保存场景信息;
        out.原因="已核称名来源，待学习复核；W="+std::to_string(词条.值);
            work.观察=out;
            work.续段=新来话模式段{本次材料->定位,新来话模式工序::称名复核,
            本次材料,{},{},原.节点,词条};
            work.下次=std::chrono::steady_clock::now();
            if (!提交进度()) return {};
            保存观察(out);
            return out;
        };
        const auto 核场景发表前 = [&] {
            检查认知停止(stop);
            if (!会话仍活跃(m))
                throw 推进中断{阶段::非本次人类需求,"场景调整需求的原会话已封存"};
        };
        const auto 保存场景调整需求 = [&](const 新接收统一含义& 已采用)
            -> std::optional<接收需求认知观察> {
            out.U = 已采用.节点;
            out.H = 已采用.说话者;
            out.S = 已采用.网.所属语言场景;
            进入步骤("保存同源场景调整需求");
            核场景发表前();
            const auto 保存 = d.语言.建立或取得说话者调整需求(k,已采用.节点);
            using S = 新接收场景信息保存状态;
            if (保存.状态 == S::资源失败) 资源();
            if (保存.状态 == S::前提已变化) 漂移();
            if (保存.状态 == S::来源冲突)
                throw 推进中断{阶段::对象未决,"同一来话已有不同来源的场景需求"};
            if ((保存.状态 != S::已保存 && 保存.状态 != S::精确重复) || !保存.陈述节点)
                throw std::logic_error("scene adjustment publication rejected adopted meaning");

            const auto 角色 = d.语言.读取正式消息角色(k.接收消息节点,新外设消息方向::接收);
            using R = 新接收指代调用状态;
            if (角色.状态 == R::资源失败) 资源();
            if (角色.状态 == R::前提已变化 || 角色.状态 == R::引用失效
                || 角色.状态 == R::未找到 || 角色.状态 == R::材料未就绪) 漂移();
            if (角色.状态 != R::已完成 || !角色.信息 || !角色.信息->事实
                || !角色.信息->内部交互场景 || 角色.信息->说话者 != 已采用.说话者
                || 角色.信息->受话者 != 已采用.受话者)
                throw std::logic_error("scene adjustment readback source roles invalid");

            const auto 条目 = d.语言.按来源消息读取接收场景信息(k.接收消息节点);
            const auto& 网 = 已采用.网;
            const auto 取项 = [&](std::int64_t 编号) -> const 新关系出现& {
                return *std::ranges::find(网.内容项组,编号,&新关系出现::编号);
            };
            const auto& 根 = std::get<新篇章组合>(取项(网.根.value().内容引用).内容);
            const auto& Q = 取项(根.有序子项组[1]);
            const auto 范围 = std::ranges::max(Q.原文范围组,{},&新含义原文范围::长度);
            const auto& Q叶 = 取项(std::get<新内容算子>(Q.内容).内容引用组.front());
            const auto& 特征 = std::get<新特征值谓项>(std::get<新静态含义单元>(Q叶.内容).谓项);
            const auto C = std::get<新绑定指称>(特征.特征类型).节点;
            if (!条目 || 条目->陈述节点 != 保存.陈述节点 || !条目->说话者调整需求
                || 条目->说话者调整需求->解释定义 != 已采用.节点
                || 条目->说话者调整需求->内部交互场景 != 角色.信息->内部交互场景
                || 条目->说话者调整需求->原消息角色事实 != 角色.信息->事实
                || 条目->说话者调整需求->目标特征概念 != C
                || 条目->内容.来源消息 != k.接收消息节点 || 条目->内容.来源场景 != 已采用.网.所属语言场景
                || 条目->内容.交互场景 != m.场景节点 || 条目->内容.说话者 != 已采用.说话者
                || 条目->内容.主体存在 != 已采用.说话者 || 条目->内容.原文起点 != 范围.起始
                || 条目->内容.原文终点 != 范围.起始 + 范围.长度)
                throw std::logic_error("scene adjustment publication differs from owner readback");
            if (!条目->期望值答复) work.场景期望问条目 = 条目->陈述节点;
            return 报告表达(已采用,true);
        };
        const auto 已有表达 = d.语言.读取正式接收统一含义(k);
        if (已有表达.状态 == A::资源失败) 资源();
        if (已有表达.状态 == A::前提已变化) 漂移();
        if (已有表达.状态 == A::已采用 && 已有表达.信息) {
            if (新_语言类::是场景调整需求复合含义(*已有表达.信息))
                return 保存场景调整需求(*已有表达.信息);
            if (待派 && 本次材料 && 解码方向称名(*已有表达.信息)) return 接续称名(已有表达);
            // 首次采用和出站之间可能发生前提变化。只从正式独读的原问恢复组合使用，
            // 保留内部映射，不重做来话解释或重新生成原问。
            const auto& 旧=*已有表达.信息;
            if (是疑问(旧) && 旧.网.内容项组.size()==2 && std::ranges::all_of(旧.网.内容项组,
                [](const auto& c){return c.所用知识组.size()==1;})
                && 旧.网.内容项组.front().所用知识组!=旧.网.内容项组.back().所用知识组) {
                if (已有表达.完整保护.empty()) 漂移();
                接收入站需求 重入{旧,已有表达.完整保护};
                const auto 重读=读取接收句型组合(d,重入,stop);
                if (!重读.empty()) return 报告表达(旧,false,重读);
            }
            if (已有表达.整体绑定 || 需公开读回(旧)) return 报告表达(旧,false,{},{},已有表达.整体绑定);
        }
        if (auto 候选 = 解释场景调整需求复合含义(d,context,固定来源,stop)) {
            进入步骤("发表场景调整需求复合含义");
            核场景发表前();
            const auto 采用 = d.语言.建立或取得接收语言陈述(候选->含义,候选->保护,
                d.语言世界,d.存在,d.存在概念,d.词);
            if (采用.状态 == A::资源失败) 资源();
            if (采用.状态 == A::前提已变化) 漂移();
            if (采用.状态 == A::来源冲突) {
                out.阶段 = 阶段::对象未决;
                out.原因 = "场景调整需求的原消息已有正式含义";
                work.观察 = out;
                work.终结 = true;
                if (!提交进度()) return {};
                保存观察(out);
                return out;
            }
            if ((采用.状态 != A::已采用 && 采用.状态 != A::精确重复) || !采用.信息)
                throw 推进中断{阶段::语言解释待完善,"场景调整需求复合含义未发表"};
            out.U = 采用.信息->节点;
            const auto 读回 = d.语言.读取正式接收统一含义(k);
            if (读回.状态 == A::资源失败) 资源();
            if (读回.状态 == A::前提已变化 || 读回.状态 == A::未找到) 漂移();
            if (读回.状态 != A::已采用 || !读回.信息 || 读回.信息->节点 != 采用.信息->节点
                || 读回.信息->网 != 采用.信息->网 || !新_语言类::是场景调整需求复合含义(*读回.信息))
                throw std::logic_error("scene adjustment meaning differs from owner readback");
            return 保存场景调整需求(*读回.信息);
        }
        std::optional<std::string> 陈述待完善;
        if (work.已核词序) {
            const auto seq=d.语言.读取部分词序(固定来源.节点,*work.已核词序);
            if (seq.状态==新语言分界工程状态::资源失败) 资源();
            if (seq.信息) for (const auto& p:seq.信息->序.词段组) if (p.词条) {
                const auto names=d.名称.读取词条名称候选保护(*p.词条);
                if(names.状态!=概念名称关系查询状态::已找到 || names.候选组.size()==work.已观察名称数) continue;
                auto trace=L"M="+std::to_wstring(m.消息节点.值)+L" occurrence="+std::to_wstring(work.已核词序->值)
                    +L" W="+std::to_wstring(p.词条->值)+L" candidates="+std::to_wstring(names.候选组.size());
                for(const auto& name:names.候选组)
                    if(const auto* n=std::get_if<概念名称关系信息>(&name))
                        trace+=L" name="+std::to_wstring(n->节点.值)+L" C="+std::to_wstring(n->概念节点.值);
                (void)记录运行日志(L"接收需求认知",L"原消息重解名称独读",trace);
                work.已观察名称数=names.候选组.size();
            }
        }
        std::vector<内容词待取> 词缺;
        auto 表达=解释入站陈述(d,context,固定来源,stop,陈述待完善,&词缺);
        const bool 有组合问=本次材料 && work.问义批次.lock()==本次材料 && work.组合问.has_value();
        if(有组合问 && 表达)throw 推进中断{阶段::语言解释待完善,"陈述与填问存在多种解释"};
        // 完整陈述独立成立。只有正式模式省略了称名关系中的角色时才回到实际发送的提问。
        if (!表达 && 命中称名省略句式(d,context.语言,固定来源.固定UTF8原文,bool(m.回应消息节点),stop)) {
            const auto 结果=关联所求信息(d,context,固定来源,m,stop,nullptr,true);
            if (结果.回答) {
                out.U=结果.回答->节点;
                out.S=结果.回答->含义.所属语言场景;
                out.阶段=阶段::已保存场景信息;
                out.原因="已按同窗唯一原问读回称名答语";
                const auto& a=*结果.回答;
                (void)记录运行日志(L"回答关联",L"称名答语独读",L"E="+std::to_wstring(a.表达需求.值)
                    +L" sent="+std::to_wstring(a.发送消息.值)+L" received="+std::to_wstring(a.接收消息.值)
                    +L" A="+std::to_wstring(a.节点.值));
            } else {
                out.阶段=阶段::对象未决;
                out.原因=结果.未决原因;
            }
            work.观察=out;
            work.终结=true;
            if (!提交进度()) return {};
            保存观察(out);
            return out;
        }
        if (!表达) {
            if(有组合问) {
                if(work.组合问->来源!=k || work.组合问->原文材料!=固定来源.固定文本材料)漂移();
                表达=接收入站需求{*work.组合问,*本次材料->库->保护};
            }
            // 先收齐正式疑问分路；泛文面命中不等于角色已取得，更不能排斥其它合法分路。
            std::optional<std::string> 首项待补;
            for (const auto 用途 : {陈述模板用途::类属单选问,陈述模板用途::类属真值问,
                陈述模板用途::类属主体填项,陈述模板用途::事实取值填项}) {
                std::optional<std::string> 本路待补;
                auto 候选=解释正式指称表达(d,context,固定来源,stop,用途,nullptr,&本路待补);
                if (!候选) {
                    if (本路待补 && !首项待补) 首项待补=std::move(本路待补);
                    continue;
                }
                if (!表达) {
                    表达=std::move(候选);
                    continue;
                }
                const auto& 左=表达->含义;
                const auto& 右=候选->含义;
                // 问句跨分路只消去完全重复，不把语义形状相同当成采用证据相同。
                // 网精确相等包含模式知识、角色逻辑位置、原文范围及待求作用域。
                const bool 同保护=表达->保护.size()==候选->保护.size()
                    && std::ranges::all_of(表达->保护,[&](const auto& 旧) {
                        const auto 新=std::ranges::find_if(候选->保护,[&](const auto& 核) {
                            return 核.结构.节点.编码==旧.结构.节点.编码;
                        });
                        return 新!=候选->保护.end() && 语言场景转换内部::依据快照相同(旧,*新);
                    });
                if (左.语言!=右.语言 || 左.原文材料!=右.原文材料 || 左.来源!=右.来源
                    || 左.说话者!=右.说话者 || 左.受话者!=右.受话者 || 左.网!=右.网
                    || 表达->句型组合!=候选->句型组合 || !同保护)
                    throw 推进中断{阶段::语言解释待完善,"疑问存在多个不同的正式含义或采用证据，保留原文及含义未决"};
            }
            if (!表达 && 首项待补) throw 推进中断{阶段::语言解释待完善,*首项待补};
        }
        if (!表达 && 陈述待完善) {
            if (待派 && 本次材料 && 词缺.size()==1) {
                const auto& x=词缺.front();
                std::shared_ptr<const 离线词典数据源> 源;
                { std::lock_guard 锁(impl.锁); 源=impl.可信词头来源; }
                const auto 已有=读入站词(d,context.语言,x.词面);
                核场景发表前();
                const auto w=已有 || x.多义 ? 已有 : 按角色取得词头(d,context.语言,x.词面,源,stop);
                const auto 位置="；原消息="+std::to_string(m.消息节点.值)+"；模式="+std::to_string(x.模式.值)
                    +"；范围="+std::to_string(x.角色.起始标量)+"-"+std::to_string(x.角色.结束标量);
                if (w) {
                    const auto 名称=读入站名称(d,context.语言,x.词面);
                    *陈述待完善+=位置+"；词条="+std::to_string(w->值)+"；现有名称="+std::to_string(名称.候选组.size());
                    if (!已有) {
                        (void)记录运行日志(L"接收需求认知",L"可信词头独读",
                            L"M="+std::to_wstring(m.消息节点.值)+L" W="+std::to_wstring(w->值)
                            +L" begin="+std::to_wstring(x.角色.起始标量)+L" end="+std::to_wstring(x.角色.结束标量));
                        // 只淘汰登记前的本批目录，不能移除另一消息已更新的版本。
                        {
                            std::lock_guard 锁(impl.锁);
                            const auto it=impl.来话库.find(本次材料->定位.语言节点);
                            if (it!=impl.来话库.end() && it->second==本次材料->库)
                                impl.来话库.erase(it);
                        }
                        work.依据变化续办=true;
                        // 写入后让出，不能沿用登记前的空名称保护或文面见证。
                        本次见证.reset();
                        throw 推进中断{阶段::语言解释待完善,*陈述待完善+"；按原来源重读"};
                    }
                    if (名称.状态==概念名称关系查询状态::未找到 || x.多义) {
                        const auto id=发表所缺词出现(d,固定来源,x,*w,stop);
                        if (id && id!=(x.多义 ? work.已核多义词序 : work.已核词序)) {
                            work.续段=新来话模式段{本次材料->定位,新来话模式工序::词出现复核,本次材料,{},*id};
                            本次见证.reset();
                        }
                        if (id && !x.多义 && id==work.已核词序 && id!=work.已核多义词序
                            && 名称.状态==概念名称关系查询状态::未找到)
                            out.已核缺名=新当次认知依据{固定来源.节点,*id,x.角色.起始标量,x.角色.结束标量,新态度种类::知道,true};
                        if (id) *陈述待完善+="；部分词序="+std::to_string(id->值)
                            +(x.多义 ? "；同次词义待澄清" : id==work.已核词序 ? "；已核词出现，等候名称" : "；待复核词出现");
                        if (id && x.多义 && id==work.已核多义词序) {
                            const auto ds=d.语言.读取单次词义候选(固定来源.节点,*id,d.词,d.名称,d.存在概念);
                            using B=新语言分界工程状态;
                            if (ds.状态==B::资源失败) 资源();
                            if (ds.状态==B::前提已变化) 漂移();
                            if (ds.信息) {
                                const auto& 组=ds.信息->候选;
                                *陈述待完善+="；角色候选="+std::to_string(组.size())
                                    +"；有独立称名="+std::to_string(std::ranges::count_if(组,[](const auto& z){return !z.独立称名.empty();}))
                                    +"；缺区别依据="+std::to_string(std::ranges::count_if(组,[](const auto& z){return !z.有区别依据();}));
                            }
                        }
                    }
                } else *陈述待完善+=位置+"；未取得正式词条";
            }
            throw 推进中断{阶段::语言解释待完善,*陈述待完善};
        }
        if (表达) {
            const bool 是查询=是疑问(表达->含义) || 是只读信息请求(表达->含义);
            // 陈述在发表前只核绑定资格。查询的领域读据必须取自正式原句读回后的视图，
            // 不能将发表前的证据与发表后补项、成文的保护材料混用。
            auto 读取组=是查询 ? std::vector<统一关系处理结果>{} : 读取接收句型组合(d,*表达,stop);
            const auto 采用 = 是查询
                ? d.语言.建立或取得接收语言疑问(表达->含义,表达->保护,d.语言世界,d.存在,d.存在概念,d.词)
                : d.语言.建立或取得接收语言陈述(表达->含义,表达->保护,d.语言世界,d.存在,d.存在概念,d.词);
            if (采用.状态 == A::资源失败) 资源();
            if (采用.状态 == A::前提已变化) 漂移();
            if ((采用.状态 != A::已采用 && 采用.状态 != A::精确重复) || !采用.信息)
                throw 推进中断{阶段::语言解释待完善,"正式语言表达未发表，采用状态="+std::to_string(static_cast<unsigned>(采用.状态))};
            const auto& 已采用 = *采用.信息;
            if (!需公开读回(已采用)) return 报告表达(已采用,false,读取组,表达->句型组合);

            const auto 读回 = d.语言.读取正式接收统一含义(固定来源.来源);
            if (读回.状态 == A::资源失败) 资源();
            if (读回.状态 == A::前提已变化 || 读回.状态 == A::未找到) 漂移();
            if (读回.状态 != A::已采用 || !读回.信息 || 读回.信息->节点 != 已采用.节点
                || 读回.信息->网 != 已采用.网)
                throw std::logic_error("adopted formal language differs from owner readback");
            if (是查询) {
                if (读回.完整保护.empty()) 漂移();
                表达->含义=*读回.信息;
                读取组=读取接收句型组合(d,*表达,stop);
            }
            if (待派 && 本次材料 && 解码方向称名(*读回.信息)) return 接续称名(读回);
            return 报告表达(*读回.信息,false,读取组,表达->句型组合,读回.整体绑定);
        }

        进入步骤("读取或采用正式需求含义");
        auto U=d.语言.读取接收需求含义(k);
        if(U.状态==A::未找到) {
            auto 解释=解释首批入站需求(d,context,固定来源,stop);
            if(auto* 待补=std::get_if<接收语言句段解释>(&解释)) {
                检查认知停止(stop);
                out.句段解释={std::move(*待补)};
                out.阶段=阶段::语言解释待完善;
                out.原因="句式有必需角色尚未取得；已保留正式模式及原文位置";
                work.观察=out;
                work.终结=true;
                if(!提交进度()) return {};
                保存观察(out);
                return out;
            }
            auto& 候选=std::get<接收入站需求>(解释);
            U=d.语言.建立或取得接收需求含义(候选.含义,候选.保护,d.语言世界,d.存在,d.特征,
                候选.词序 ? &*候选.词序 : nullptr);
            if (待派 && 本次材料 && U.状态==A::未找到 && U.待决材料 && U.词序节点
                && U.词序节点!=work.已核词序 && 候选.词序 && U.词序==候选.词序->词序()) {
                const auto& 原=*U.待决材料;
                const auto& 新=候选.含义;
                auto 网=原.网;
                网.身份.reset();
                if (原.网.身份==原.节点 && 原.来源==k && 原.语言==新.语言 && 原.原文材料==新.原文材料
                    && 原.说话者==新.说话者 && 原.受话者==新.受话者 && 网==新.网)
                    work.续段=新来话模式段{本次材料->定位,新来话模式工序::词出现复核,本次材料,原.节点,*U.词序节点};
            }
        }
        if(U.状态==A::资源失败) 资源();
        if(U.状态==A::前提已变化) 漂移();
        if(U.待决材料) {
            out.H=U.待决材料->说话者;
            throw 推进中断{阶段::语言解释待完善,"当前目标存在或特征类型未决，已保存同源解释材料"};
        }
        if((U.状态!=A::已采用 && U.状态!=A::精确重复) || !U.信息)
            throw 推进中断{阶段::D映射拒绝,"同源含义采用未成立"};
        out.U=U.信息->节点;
        out.H=U.信息->说话者;
        out.需求来源=k;
        out.阶段=阶段::已采用U;
        auto 双栏关联=关联所求信息(d,context,固定来源,m,stop,&U);
        if (双栏关联.开放询问) {
            const auto& 答=*双栏关联.回答;
            (void)记录运行日志(L"回答关联",L"服务需求原问独读",
                L"E="+std::to_wstring(答.表达需求.值)+L" M发="+std::to_wstring(答.发送消息.值)
                +L" M答="+std::to_wstring(答.接收消息.值)+L" U="+std::to_wstring(out.U->值)
                +L" A="+std::to_wstring(答.节点.值));
        } else if (双栏关联.回答 || !双栏关联.未决原因.empty()) {
            out.阶段=双栏关联.回答 ? 阶段::已保存场景信息 : 阶段::对象未决;
            out.原因=双栏关联.回答 ? "本次需求含义已关联实际发送的双栏原问" : std::move(双栏关联.未决原因);
            work.观察=out;
            work.终结=true;
            if (!提交进度()) return {};
            保存观察(out);
            return out;
        }
        const 新接收认知来源 认知来源{k,*out.U};
        using D=新需求操作状态;
        进入步骤("需求所有者读取或建立被认知需求");
        auto 读回=d.需求.查询接收认知来源需求(认知来源,d.语言,d.特征);
        if(读回.状态==D::资源失败) 资源();
        if(读回.状态==D::前提已变化) 漂移();
        if(读回.状态==D::需求不存在) {
            const auto P=d.语言.读取采用指定需求目标(*out.U,k,d.特征);
            if(P.状态==A::资源失败) 资源();
            if(P.状态==A::前提已变化) 漂移();
            if(P.状态!=A::已采用 || !P.信息) throw 推进中断{阶段::D映射拒绝,"正式需求含义读回不一致"};
            auto 目标=取入站需求目标(d,*P.信息);
            const auto 建立=d.需求.建立或取得接收认知需求({认知来源,std::move(目标),*out.U,false},
                d.语言,d.特征,d.语言世界);
            out.D=建立.需求节点;
            if(建立.状态==D::资源失败) 资源();
            if(建立.状态==D::前提已变化) 漂移();
            if((建立.状态!=D::已建立 && 建立.状态!=D::已复用) || !out.D)
                throw 推进中断{阶段::D映射受阻,"需求所有者未完成建立，状态="+std::to_string(static_cast<unsigned>(建立.状态))};
            out.阶段=阶段::已建立D;
            读回=d.需求.查询接收认知来源需求(认知来源,d.语言,d.特征);
        }
        if(读回.状态==D::资源失败) 资源();
        if(读回.状态==D::前提已变化) 漂移();
        if(读回.状态!=D::已找到 || !读回.信息 || !需求属于被认知需求(*读回.信息)
            || !读回.信息->已知目标 || 读回.信息->需求主体存在节点!=out.H
            || (out.D && out.D!=读回.信息->节点))
            throw 推进中断{阶段::D映射受阻,"本次来源的被认知需求无法完整读回"};
        out.D=读回.信息->节点;
        out.阶段=阶段::已读回;
        out.原因=读回.信息->完整目标 ? "已读回同源被认知需求及完整目标" : "已读回同源待完善需求";
        本次终结=true;
    }catch(const 推进中断& e){out.阶段=e.状态;out.原因=std::string(步骤)+"："+e.原因;本次终结=e.状态!=阶段::资源延后&&e.状态!=阶段::前提变化&&e.状态!=阶段::停止未完成;
        if (e.状态 == 阶段::语言解释待完善
            || (!正式词段重入 && out.被动解释来源 && !out.U && !out.D
                && (e.状态 == 阶段::对象未决 || e.状态 == 阶段::非支持输入))) {
            out.阶段 = 阶段::语言解释待完善;
            本次终结 = false;
        }
        if(e.状态==阶段::停止未完成&&work.定位){work.前置=实现::前置阶段::已停用;out.待交接前置输入.reset();}
    }
    catch(const std::bad_alloc&){out.阶段=阶段::资源延后;out.待交接请求.reset();本次终结=false;out.原因="认知推进分配资源未完成";}
    catch(const std::length_error&){out.阶段=阶段::资源延后;out.待交接请求.reset();本次终结=false;out.原因="认知推进材料资源未完成";}
    // 全部类别都精确未命中，且原文各段已有独立词条。已命中但缺角色、词义多解、
    // 缺现实指称和引擎失败均不能凭“没有 U”登记句式学习。
    out.待学句式.reset();
    if (本次见证 && 本次见证->完整() && !d.未命中 && !out.文件来文 && !out.U && !out.D
        && out.被动解释来源 && out.句段解释.empty() && out.阶段==阶段::语言解释待完善) {
        const auto& p=本次见证->定位;
        const auto& h=本次见证->角色;
        const auto& 文=h.消息.UTF8正文;
        if (h.事实 && h.说话者 && h.受话者 && !h.消息.回应消息节点 && p.来源.原文起点==0 && p.来源.原文终点>0
            && h.消息.消息节点==out.M && p.固定文本材料==h.消息.正文材料节点
            && p.来源.原文终点==标量数(文)) {
            auto 词=d.语言.按已登记词条最长匹配(p.语言节点,文,d.词);
            if (词.状态==新语言查询状态::资源失败) {
                本次见证.reset();out.阶段=阶段::资源延后;
            } else if (词.状态==新语言查询状态::结构不一致) throw std::logic_error("unresolved speech lexical proof corrupt");
            else if (词.状态==新语言查询状态::已找到) {
                size_t 实词段=0,字节=0;
                bool 可学=true;
                for (const auto& t:词.片段组) {
                    const bool 句界=t.原文=="。" || t.原文=="？" || t.原文=="！" || t.原文=="?" || t.原文=="!";
                    字节+=t.原文.size();
                    if (句界 ? 字节!=文.size() : !t.词条节点) {可学=false;break;}
                    if (!句界) ++实词段;
                }
                if (可学 && 字节==文.size() && 实词段>=2) {
                    out.待学句式=新学习来源{p.固定文本材料,out.M,p.窗口,*h.说话者,*h.受话者,p.前置来源节点,
                        0,p.来源.原文终点,{*h.事实,p.固定文本材料,p.前置来源节点,p.语言节点},{},{},true};
                }
            }
        }
    }
    work.观察 = out;
    if(本次见证&&本次见证->完整()&&out.阶段==阶段::语言解释待完善&&!out.U&&!out.D)
        work.见证=std::move(本次见证);
    work.终结 = 本次终结;
    work.下次 = std::chrono::steady_clock::now() + std::chrono::milliseconds(500);
    if (!提交进度()) return {};
    保存观察(out);return out;
    }catch(const std::bad_alloc&){
        接收需求认知观察 out{本次消息.value_or(稳定编码{}),{},{},{},{},阶段::资源延后,"认知调度分配资源未完成"};
        保存观察(out);return out;
    }catch(const std::length_error&){
        接收需求认知观察 out{本次消息.value_or(稳定编码{}),{},{},{},{},阶段::资源延后,"认知调度材料资源未完成"};
        保存观察(out);return out;
    }
}
} // namespace 海中鱼巣

#include "../领域/结构.语言.h"
#include "../领域/结构.窗口消息.h"
#include "../领域/结构.场景.h"
#include "../装配.网页外设.h"
namespace 海中鱼巣 {
重构_窗口消息结果 接收需求认知服务::提交新库出站(网页外设运行模块& 模块,
    const 重构_窗口出站环境& 环, const 重构_语言类& 语言, const 重构_出站语言取材& 文,
    const 重构_入尾依据& 动) noexcept {
    return 定键内部::受理<重构_窗口消息结果>([&](重构_窗口消息结果& 回) {
        using 码 = 基础数据::稳定码;
        if (文.表达需求 != 码{}) { 回.状态 = 重构_结构结论::输入非法; return; }
        基础数据::变化组 组;
        auto 验 = 语言.核交出站(文, 环.页, 组);
        if (验.状态 != 重构_结构结论::就绪) { static_cast<重构_结构回执&>(回) = std::move(验); return; }
        重构_传输凭据 入;
        入.阶段 = 重构_传输阶段::入队;
        入.序号 = 环.序号;
        入.时间 = 环.时间;
        入.正文 = 文.候选话语原文;
        入.关联问题 = 文.关联问题;
        入.表达需求 = 文.表达需求;
        入.答复原消息 = 文.答复原消息;
        if (文.答复原消息 != 码{}) 入.答复正式表达 = 文.具体表达;
        重构_出站原据 证(*文.原库, 环.页, 入.关联问题, 入.表达需求, 入.答复原消息,
            入.答复正式表达, 入.正文, std::move(组.前提));
        证.入尾_=&动;
        入.原据 = &证;
        回 = 模块.提交新库出站(环, 入);
    });
}
}
#include "取材.词序.h"
#include "../领域/结构.任务承接.h"
#include "../启动.新库装配.h"
namespace 海中鱼巣 {
重构_同源还原 接收需求认知服务::读取已采用根(const 重构_窗口出站环境& 窗,const 重构_交往内容& 反向,
    const 重构_关系实例类& 关系,const 重构_表达模式类& 模,重构_自然句身份 句,const 重构_接收根来源& K) noexcept {
    using namespace 定键内部;
    using 码=基础数据::稳定码;
    return 受理<重构_同源还原>([&](重构_同源还原& 回){
        const auto M=K.接收消息节点;
        if(M==码{} || 反向.原角色==码{} || K.原文范围.起始<0 || K.原文范围.起始>=K.原文范围.结束){
            回.状态=判::输入非法;return;
        }
        if(!K.根出现路径.empty() || K.原文范围.起始!=0){回.状态=判::范围未开放;return;}
        基础数据::变化组 联;
        if(!重构_任务承接::核交往原窗(反向,窗,联,回,M,&关系.库()))return;
        auto 件=重构_世界树引用组合::联取来话(窗,M,联);
        if(!件.信息){static_cast<答&>(回)=std::move(件);return;}
        重构_签发服务 主{窗.存在,窗.服务.场景,窗.服务.特征,窗.服务.状态};
        auto 取=重构_词序取材::已采用陈述(关系,主,模,句,K.原文范围,反向.原角色,件.信息->正文,联);
        if(!取.信息){
            static_cast<答&>(回)=std::move(取);
            if(回.状态==判::已读)回.结果=取.结果;
            return;
        }
        回.来源.emplace(K);回.采用.emplace(std::move(*取.信息));回.结果=取.结果;
        回.步骤=步::交付;回.状态=判::已读;
    });
}
}
namespace 海中鱼巣 {
重构_解析结果 接收需求认知服务::保存双方语境解析(const 重构_窗口出站环境& 窗,const 重构_交往内容& 反向,
    const 重构_解析类& 解,const 重构_解析输入& 入,const 重构_接收根来源& K) noexcept {
    using namespace 定键内部;
    using 码=基础数据::稳定码;
    return 受理<重构_解析结果>([&](重构_解析结果& 回){
        const auto M=K.接收消息节点;
        if(!解.就绪_){回.状态=判::未初始化;return;}
        if(入.无语境依赖 || 入.入站双方==码{} || M==码{} || 入.入站双方!=反向.原角色){
            回.状态=判::输入非法;return;
        }
        if(!K.根出现路径.empty() || K.原文范围.起始!=0 || 入.子句.size()!=1){
            回.状态=判::范围未开放;return;
        }
        基础数据::变化组 联;
        if(!重构_任务承接::核交往原窗(反向,窗,联,回,M,&解.库_))return;
        auto 件=重构_世界树引用组合::联取来话(窗,M,联);
        if(!件.信息){static_cast<答&>(回)=std::move(件);return;}
        auto 句=解.句_.获取自然句(入.句);
        if(!句.信息){static_cast<答&>(回)=std::move(句);return;}
        auto 文=解.取句文(入.原文);
        if(!文.信息){static_cast<答&>(回)=std::move(文);return;}
        const auto& 字=件.信息->正文;
        if(句.信息->原文.编码!=入.原文.编码 ||
            句.信息->范围!=K.原文范围 || 文.信息->原文!=字 ||
            K.原文范围.结束!=std::count_if(字.begin(),字.end(),[](unsigned char c){return (c&0xc0)!=0x80;})){
            回.状态=判::引用冲突;return;
        }
        回=解.办解析(入,std::move(联));
    });
}
}
#include <charconv>
namespace 海中鱼巣 {
重构_需要取材结果 接收需求认知服务::读取入站需要外参(const 重构_窗口出站环境& 窗,
    const 重构_交往内容& 反向,const 重构_解析类& 解,const 重构_表达模式类& 模,const 重构_名称类& 名,
    重构_自然句身份 句,重构_材料身份 合同,const 重构_接收根来源& K,std::size_t 预算) noexcept {
    基础数据::变化组 联;
    return 联取入站需要(窗,反向,解,模,名,句,合同,K,预算,联);
}
重构_需要取材结果 接收需求认知服务::联取入站需要(const 重构_窗口出站环境& 窗,
    const 重构_交往内容& 反向,const 重构_解析类& 解,const 重构_表达模式类& 模,const 重构_名称类& 名,
    重构_自然句身份 句,重构_材料身份 合同,const 重构_接收根来源& K,std::size_t 预算,基础数据::变化组& 联,const 重构_窗口消息* 已核) noexcept {
    using namespace 定键内部;
    using 码=基础数据::稳定码;
    using 量=重构_量值分流;
    return 受理<重构_需要取材结果>([&](重构_需要取材结果& 回){
        const auto M=K.接收消息节点;
        if(M==码{} || 反向.原角色==码{} || 合同.编码==码{}){回.状态=判::输入非法;return;}
        if(!K.根出现路径.empty() || K.原文范围.起始!=0){回.状态=判::范围未开放;return;}

        重构_窗口消息结果 本次;
        if(!已核){
            if(!重构_任务承接::核交往原窗(反向,窗,联,回,M,&解.库_))return;
            本次=重构_世界树引用组合::联取来话(窗,M,联);
            if(!本次.信息){static_cast<答&>(回)=std::move(本次);return;}
            已核=&*本次.信息;
        }
        auto 读=重构_词序取材::按当前解析(解,模,句,联,预算);
        if(!读.信息){static_cast<答&>(回)=std::move(读);return;}
        auto& 材=*读.信息;
        auto 文=解.取句文(材.句.原文);
        if(!文.信息){static_cast<答&>(回)=std::move(文);return;}
        const std::string_view 正文=文.信息->原文;
        if(材.析.内容.入站双方!=反向.原角色 || 材.句.范围!=K.原文范围 ||
            已核->身份!=M || 已核->方向!=重构_消息方向::接收 || 已核->窗口!=窗.页.窗口 ||
            已核->场景!=窗.页.场景 || 正文.empty() || 正文!=已核->正文){回.状态=判::引用冲突;return;}
        std::vector<std::size_t> 字节;
        for(std::size_t i=0;i<正文.size();++i)
            if((static_cast<unsigned char>(正文[i])&0xc0)!=0x80)字节.push_back(i);
        if(K.原文范围.结束<=0 || static_cast<std::size_t>(K.原文范围.结束)!=字节.size()){
            回.状态=判::引用冲突;return;
        }
        字节.push_back(正文.size());
        // 原窗核交接受表达方向，恢复当次来话须反转。
        重构_需要取材 出{K,反向.原角色,反向.受话者,反向.说话者,std::move(材.析),{},{},!材.候选.empty(),反向.内部场景};
        using 区=std::pair<std::int64_t,std::int64_t>;
        std::map<区,码> 词;
        for(auto& 匹:材.需要){
            if(匹.逻辑.size()!=3 && 匹.逻辑.size()!=4){回.状态=判::损坏;return;}
            auto& 项=出.候选.emplace_back();
            项.原槽=std::move(匹);
            auto& 槽=项.原槽.逻辑;
            for(std::size_t i=0;i<3;++i)词.try_emplace({槽[i].界.起始,槽[i].界.结束});
            if(槽.size()==3)continue;
            项.量值=量::非法;
            const auto 左=字节.at(槽[3].界.起始),右=字节.at(槽[3].界.结束);
            if(左>=右 || 正文[左]=='+')continue;
            std::int64_t 数{};
            const auto [尾,错]=std::from_chars(正文.data()+左,正文.data()+右,数);
            if(错!=std::errc{})continue;
            auto 起=static_cast<std::size_t>(尾-正文.data()),止=右;
            while(起<止 && (正文[起]==' ' || 正文[起]=='\t'))++起;
            while(起<止 && (正文[止-1]==' ' || 正文[止-1]=='\t'))--止;
            if(起==止)continue;
            const 重构_句界 界{槽[3].界.起始+static_cast<std::int64_t>(起-左),
                槽[3].界.结束-static_cast<std::int64_t>(右-止)};
            项.原数=数;项.单位范围=界;项.量值=量::单位未决;
            词.try_emplace({界.起始,界.结束});
        }
        if(!词.empty()){
            std::vector<重构_句界> 范围;
            for(const auto& [段,点]:词)范围.push_back({段.first,段.second});
            auto 据=重构_词序取材::合查(解,句,合同,范围,&名,&联);
            if(!据.信息){static_cast<答&>(回)=std::move(据);return;}
            出.名称=std::move(据.信息);
            const auto& 证=*出.名称;
            for(auto& 项:证.命中)词.at({项.范围.起始,项.范围.结束})=项.词条.编码;
            const std::vector<重构_名称信息> 无;
            auto 取名=[&](重构_句界 界)->const auto&{
                const auto W=词.at({界.起始,界.结束});
                return W==码{} ? 无 : 证.名称.at(W);
            };
            for(auto& 项:出.候选){
                const auto& 槽=项.原槽.逻辑;
                auto& 主=取名(槽[0].界);
                if(主.size()==1){
                    auto* 代=std::get_if<重构_指代命名依据>(&主.front().裁决.目标);
                    if(代 && 证.指代目标.at(代->定义.编码).声明.规格.规则==指代声明规则::作用域说话者)
                        {项.说话者规则=代->定义;项.选名[0]=主.front().身份.编码;}
                }
                for(auto& 称:取名(槽[1].界)){
                    auto* 类=std::get_if<重构_概念身份>(&称.裁决.目标);
                    if(类 && 证.投影.专属存在.contains(类->编码))项.目标候选.insert(证.投影.专属存在.at(类->编码));
                }
                for(const auto& E:项.目标候选){
                    bool 范围内=false;
                    if(!窗.服务.场景.核现实专名范围(解.库_,E,联,回,范围内))return;
                    if(范围内)项.现实目标.insert(E);
                }
                for(auto& 称:取名(槽[2].界)){
                    auto* 类=std::get_if<重构_概念身份>(&称.裁决.目标);
                    if(!类 || !证.投影.标量.contains(类->编码))continue;
                    const auto& 型=证.投影.标量.at(类->编码);
                    if(型.材料==重构_特征材料::I64标量 && 型.单位)项.类型候选.insert(类->编码);
                }
                auto 取唯一名=[&](std::size_t i,重构_句界 界){
                    const auto& 名组=取名(界);
                    if(名组.size()==1)项.选名[i]=名组.front().身份.编码;
                };
                // 同一 W 可以兼有非专名目标。只在现实专属反指内核选名，所有原义仍在证中。
                std::size_t 现实名数{};
                for(const auto& 称:取名(槽[1].界)){
                    const auto* 类=std::get_if<重构_概念身份>(&称.裁决.目标);
                    if(!类)continue;
                    auto 实=证.投影.专属存在.find(类->编码);
                    if(实!=证.投影.专属存在.end() && 项.现实目标.contains(实->second)){
                        ++现实名数;项.选名[1]=称.身份.编码;
                    }
                }
                if(现实名数!=1)项.选名[1]={};
                取唯一名(2,槽[2].界);
                if(!项.单位范围)continue;
                取唯一名(3,*项.单位范围);
                for(auto& 称:取名(*项.单位范围)){
                    auto* 类=std::get_if<重构_概念身份>(&称.裁决.目标);
                    if(类 && 证.投影.计量.contains(类->编码))项.单位候选.insert(类->编码);
                }
                if(项.单位候选.empty())continue;
                if(项.单位候选.size()!=1){项.量值=量::单位多义;continue;}
                if(项.类型候选.size()!=1){项.量值=量::类型未决;continue;}
                const auto& 型=证.投影.标量.at(*项.类型候选.begin());
                if(型.单位->编码!=*项.单位候选.begin()){项.量值=量::单位不符;continue;}
                项.量值=(*项.原数<型.下界 || *项.原数>型.上界) ? 量::超域 : 量::同型候选;
            }
        }
        if(!同根复核(解.库_,联,回))return;
        回.信息.emplace(std::move(出));回.状态=判::已读;回.步骤=步::交付;
    });
}
}
namespace 海中鱼巣 {
重构_来话陈述结果 接收需求认知服务::办理单句需要(const 重构_窗口出站环境& 窗,const 重构_交往内容& 反向,
    const 重构_关系实例类& 关系,const 重构_表达模式类& 模,const 重构_名称类& 名,const 重构_解析输入& 入,
    重构_材料身份 合同,const 重构_接收根来源& K,std::size_t 预算,bool 发表) noexcept {
    return 联办单句需要(窗,反向,关系,模,名,入,合同,K,预算,发表,nullptr);
}

重构_直接认知结果 接收需求认知服务::办理直接认知(const 重构_需求类& 需求,const 重构_先天概念类& 图,
    const 重构_窗口出站环境& 窗,const 重构_交往内容& 反向,
    const 重构_关系实例类& 关系,const 重构_表达模式类& 模,const 重构_名称类& 名,const 重构_解析输入& 入,
    重构_材料身份 合同,const 重构_接收根来源& K,std::size_t 预算,bool 发表,基础数据::变化组* 联收) noexcept {
    using namespace 定键内部;
    return 受理<重构_直接认知结果>([&](重构_直接认知结果& 回){
        基础数据::变化组 证;
        回.语言=联办单句需要(窗,反向,关系,模,名,入,合同,K,预算,发表,&证);
        const auto& 原=回.语言;
        if(!原.陈述){
            if(原.状态==判::已读)回.状态=判::材料缺失;
            else static_cast<答&>(回)=static_cast<const 答&>(原);
            return;
        }
        if(!原.取材 || 原.取材->候选.size()!=1){回.状态=判::材料缺失;return;}
        const auto& 选=原.取材->候选.front();
        if(选.现实目标.size()!=1 || 选.类型候选.size()!=1 ||
           原.陈述->持有者指代==基础数据::稳定码{}){回.状态=判::引用冲突;return;}
        bool 建=false;
        if(发表){
            const auto 位=需求.按来源项查询(原.陈述->采用);
            if(位.状态==判::未找到){
                if(!重构_任务承接::核交往原窗(反向,窗,证,回,K.接收消息节点,&关系.库(),true)){
                    回.待原问核验=回.状态==判::范围未开放;return;
                }
                建=true;
            }else if(!位.信息){static_cast<答&>(回)=位;return;}
        }
        auto D=需求.办直接认知(窗.存在,窗.服务,图,原.取材->说话者,*选.现实目标.begin(),
            *选.类型候选.begin(),原.陈述->采用,原.陈述->场景,证,建,发表,回.缺项,联收);
        static_cast<答&>(回)=std::move(D);
        回.需求=std::move(D.信息);
        if(发表 && 回.状态==判::已读 && 回.需求)回.状态=判::复用;
    });
}

重构_来话陈述结果 接收需求认知服务::联办单句需要(const 重构_窗口出站环境& 窗,const 重构_交往内容& 反向,
    const 重构_关系实例类& 关系,const 重构_表达模式类& 模,const 重构_名称类& 名,const 重构_解析输入& 入,
    重构_材料身份 合同,const 重构_接收根来源& K,std::size_t 预算,bool 发表,基础数据::变化组* 出) noexcept {
    using namespace 定键内部;
    using 码=基础数据::稳定码;
    using 路=重构_来话分流;
    return 受理<重构_来话陈述结果>([&](重构_来话陈述结果& 回){
        const auto& 解=关系.解析_;
        auto 留=[&](路 因){回.分流=因;回.状态=判::已读;回.步骤=步::交付;};
        if(!关系.就绪_ || !解.就绪_){回.状态=判::未初始化;return;}
        if(K.接收消息节点==码{} || 反向.原角色==码{} || K.原文范围.起始!=0 || !K.根出现路径.empty()){
            回.状态=判::输入非法;return;
        }
        基础数据::变化组 联;
        if(!重构_任务承接::核交往原窗(反向,窗,联,回,K.接收消息节点,&解.库_))return;
        auto 件=重构_世界树引用组合::联取来话(窗,K.接收消息节点,联);
        if(!件.信息){static_cast<答&>(回)=std::move(件);return;}
        auto 文=解.取句文(入.原文);
        if(!文.信息){static_cast<答&>(回)=std::move(文);return;}
        const auto& 字=文.信息->原文;
        if(字!=件.信息->正文){
            回.状态=判::引用冲突;return;
        }
        std::vector<std::size_t> 边;
        for(std::size_t i=0;i<字.size();++i)if((static_cast<unsigned char>(字[i])&0xc0)!=0x80)边.push_back(i);
        if(K.原文范围.结束<=0 || static_cast<std::size_t>(K.原文范围.结束)!=边.size()){
            回.状态=判::引用冲突;return;
        }
        const auto 长=边.size();
        边.push_back(字.size());
        // 解析首次发布只带本次已核的原窗及来话。词序材料另留给后续关系核交。
        基础数据::变化组 解析据;
        if(发表)解析据.前提=联.前提;
        auto 词=重构_词序取材::联读(解,名,入.句,合同,K.原文范围,预算,&联);
        if(!词.信息){static_cast<答&>(回)=std::move(词);return;}
        回.分界=std::move(词.信息);
        auto& 证=回.分界->片段;
        if(证.句.范围!=K.原文范围 || 证.句.原文.编码!=入.原文.编码){回.状态=判::引用冲突;return;}
        // 仅检查正式词界有无竞争路径，不以最长词或候选顺序替原分界所有者决断。
        std::vector<unsigned> 路数(长+1);
        路数[0]=1;
        auto 隔=[&](std::size_t i){return 字[边[i]]==' ' || 字[边[i]]=='\t';};
        auto 片=证.命中.begin();
        for(std::size_t i=0;i<长;++i){
            auto 加=[&](std::size_t j){路数.at(j)=(std::min)(2u,路数.at(j)+路数[i]);};
            if(隔(i))加(i+1);
            while(片!=证.命中.end() && 片->范围.起始==static_cast<std::int64_t>(i)){
                加(static_cast<std::size_t>(片->范围.结束));
                ++片;
            }
        }
        if(片!=证.命中.end()){回.状态=判::内部不一致;return;}
        if(!同根复核(解.库_,联,回))return;
        if(!路数[长])return 留(路::未覆盖);
        if(路数[长]!=1)return 留(路::分界待核);
        if(发表){
            if(入.子句.size()!=1 || 入.子句.front().候选 || 入.无语境依赖 || 入.入站双方!=反向.原角色){
                回.状态=判::范围未开放;return;
            }
            if(!解.核输入(入,回))return;
            std::int64_t 数{};
            for(const auto& 段:入.分段){
                if(段.词条){++数;continue;}
                for(auto i=段.原文范围.起始;i<段.原文范围.结束;++i)
                    if(!隔(static_cast<std::size_t>(i)))return 留(路::分界待核);
            }
            if(入.子句.front().起始词!=0 || 入.子句.front().结束词!=数){回.状态=判::范围未开放;return;}
            回.解析回执.emplace(解.办解析(入,std::move(解析据)));
            auto& 交=*回.解析回执;
            if(!交.信息){回.状态=交.状态;回.步骤=交.步骤;return;}
        }
        auto 取=联取入站需要(窗,反向,解,模,名,入.句,合同,K,预算,联,&*件.信息);
        if(!取.信息){static_cast<答&>(回)=std::move(取);return;}
        回.取材=std::move(取.信息);
        const auto& 实=*回.取材;
        if(发表 && 实.解析.编码!=回.解析回执->信息->编码){回.状态=判::前提变化;return;}
        if(实.解析.内容.子句.at(0).候选){回.状态=判::范围未开放;return;}
        for(const auto& 段:实.解析.内容.分段)if(!段.词条){
            for(auto i=段.原文范围.起始;i<段.原文范围.结束;++i)
                if(!隔(static_cast<std::size_t>(i)))return 留(路::分界待核);
        }
        if(实.候选.empty())return 留(路::缺规则);
        if(实.有其他陈述 || 实.候选.size()!=1)return 留(路::多义);
        const auto& 选=实.候选.front();
        const auto& 槽=选.原槽;
        if(!选.说话者规则 || 选.现实目标.size()!=1 || 选.类型候选.size()!=1 ||
            选.选名[0]==码{} || 选.选名[1]==码{} || 选.选名[2]==码{})return 留(路::指称待核);
        const bool 准=槽.逻辑.size()==4;
        if(准 && (选.选名[3]==码{} || !选.原数 || 选.单位候选.size()!=1 ||
            选.量值!=重构_量值分流::同型候选))return 留(路::量值待核);
        重构_关系实例类::重构_陈述核签 签{实.解析,实.原角色,实.说话者,实.语境,选.说话者规则->编码,
            槽.模式,槽.句型,槽.内容定义,*选.现实目标.begin(),*选.类型候选.begin(),
            准 ? *选.单位候选.begin() : 码{},选.原数,选.选名,{}};
        for(const auto& 段:槽.逻辑)签.逻辑.push_back({段.首,段.末});
        auto 办=重构_世界树引用组合::核交需要(关系,窗.存在,窗.服务,窗.值,签,联,发表);
        static_cast<答&>(回)=std::move(办);
        if(!办.信息)return;
        if(回.状态==判::新建){
            auto 查=联办单句需要(窗,反向,关系,模,名,入,合同,K,预算,false,出);
            if(!查.陈述 || *查.陈述!=*办.信息){
                回.读回原因=查.状态==判::已读 ? 判::引用冲突 : 查.状态;
                回.状态=判::已发表读回失败;回.步骤=步::独读;return;
            }
        }
        if(出 && 回.状态!=判::新建)*出=std::move(联);
        回.陈述=办.信息;回.分流=准 ? 路::准确值陈述 : 路::仅特征陈述;
    });
}
}

namespace 海中鱼巣 {
重构_原句结果 接收需求认知服务::办理原句(const 重构_承接输入& 入,const 重构_原句环境& 境,const 重构_窗口出站环境& 窗,
    const 重构_交往内容& 反向,基础数据::稳定码 M,
    const 重构_原句结果* 工作,基础数据::变化组* 联收) noexcept {
    using namespace 定键内部;
    using 码=基础数据::稳定码;
    using 路=重构_来话分流;
    return 受理<重构_原句结果>([&](重构_原句结果& 回){
        auto 留=[&](路 分){回.分流=分;回.状态=判::已读;回.步骤=步::交付;};
        auto 错=[&](答& 事){static_cast<答&>(回)=std::move(事);};
        auto& 库=境.实例.库();
        const auto& 解=境.实例.解析_;
        if(&境.材料.库_!=&库 || &境.文章.库_!=&库 || &解.句_!=&境.句源 ||
           &境.文章.语言_!=&境.语言 || &境.文章.材料_!=&境.材料 ||
           M==码{} || 反向.原角色==码{}){回.状态=判::输入非法;return;}
        基础数据::变化组 联;
        if(!重构_任务承接::核交往原窗(反向,窗,联,回,M,&库))return;
        重构_外设窗口 本轮;
        auto 收=重构_世界树引用组合::联取来话(窗,M,联,&本轮);
        if(!收.信息)return 错(收);
        const auto& 件=*收.信息;
        回.来话=M;
        if((工作!=nullptr)!=(联收!=nullptr)){回.状态=判::输入非法;return;}
        const bool 复答=工作 && 工作->答义.has_value();
        if(复答 && (!工作->在途 || 工作->来话!=M || 工作->分流!=路::原问回答 || !联收->项.empty())){
            回.状态=判::输入非法;return;
        }
        if(工作 && !复答 && (收.回应 || 工作->待原问核验 || 工作->来话!=M || 工作->需求==码{} ||
           工作->缺项.原需求!=工作->需求 || !工作->缺项.三栏已定 ||
           工作->定位.角色!=反向.原角色 || !联收->项.empty())){回.状态=判::引用冲突;return;}
        if(收.回应){
            const auto& O=收.回应->输出;
            const auto& S=收.回应->实发;
            回.输出=O.身份;回.实发=S.身份;回.原问=O.关联问题;回.待原问核验=true;
            // 反向是未来回复方向，此处保留实际入站顺序。
            回.在途.emplace(重构_回复取材{反向.原角色,反向.内部场景,反向.窗口副本,
                反向.受话者,反向.说话者,件.场景,件.窗口,件.原文,O.原文,O.时间,S.时间,件.时间});
        }
        auto 中=境.语言.按登记键查询("zh-CN");
        if(!中.信息)return 错(中);
        auto 约=境.材料.读取规范化合同();
        if(!约.信息)return 错(约);
        const auto 语=中.信息->身份;
        const auto 合同=约.信息->字节精确.身份;
        // 输出只直接关联问题或 E 之一。角色从原问取，传输关联不能签发回答。
        std::vector<重构_原问读据> 据组;
        auto 联问=[&](码 E,码& Q,const std::string& 原正文,码 输出,std::int64_t 出站时间,码 实发,std::int64_t 实发时){
            if(输出==码{} || 实发==码{} || 输出==实发 || 出站时间<=0 || 实发时<出站时间 || 实发时>件.时间){
                回.状态=判::引用冲突;return false;
            }
            重构_表达来源 实源;
            if(!境.语言.按表达取源(E,实源,联,回))return false;
            const auto* 问=std::get_if<重构_本问>(&实源);
            if(!问)return true;
            const auto& 原=*问;
            if(原.内场!=反向.内部场景 || 原.询问者!=反向.说话者 ||
               原.受询者!=反向.受话者 || 原.语言!=语.编码)return true;
            if(原.重述){
                // 原文未显式指向此 O 时，即使只有一个问也不推断确认。
                if(!收.回应 || !回.在途 || 收.回应->输出.身份!=输出 || 收.回应->实发.身份!=实发)return true;
                auto 候=字段询问语言服务::取显式肯否(收,*回.在途);
                if(!候)return true;
                if(候->来话!=M || 候->表达!=E || 候->答方角色==原.双方 ||
                   候->内场!=原.内场 || 候->答者!=原.受询者 || 候->受答者!=原.询问者){
                    回.状态=判::引用冲突;return false;
                }
                码 唯一{};
                if(!境.语言.查本问(原,唯一,联,回))return false;
                if(唯一!=E || &入.需求!=&境.需求 || 原.双方==反向.原角色){回.状态=判::引用冲突;return false;}
                auto 原窗=反向;
                原窗.原角色=原.双方;
                if(!重构_任务承接::核交往原窗(原窗,窗,联,回,{},&库))return false;
                重构_疑问出现 现;
                if(!境.实例.本问出现(E,nullptr,现,联,回))return false;
                const auto& 历=现.材料;
                const auto& V=*原.重述;
                if(!历.命题 || 历.待求 || 历.正文!=原正文 || 历.双方!=原.双方 || 历.问方!=原.询问者 ||
                   历.答方!=原.受询者 || 历.采用!=原.采用 || 历.宿主!=原.原需求 || 历.项型!=原.字段 ||
                   历.宿主域!=原.宿主范围 || 历.值域!=原.范围 || 历.语种!=原.语言 ||
                   历.命题->主体!=V.主体 || 历.命题->目标!=V.目标 || 历.命题->类型!=V.类型 ||
                   历.命题->比较!=V.比较 || 历.命题->绑定!=V.固定算法 || 历.命题->域!=V.域 ||
                   历.命题->单位!=V.单位 || 历.命题->比较词!=境.相等词){
                    回.状态=判::引用冲突;return false;
                }
                重构_单值重述材料 D;
                重构_答前字段 栏{};
                if(!入.需求.核确认版本(入.根.组成,原,D,联,回,&栏)){
                    if(回.状态!=判::前提变化)return false;
                    // 过期原问保留传输关联，不转为当前版本回答。
                    回.状态=判::已读;return true;
                }
                if(候->求助问!=栏.求助问)return true;
                if(历.命题->准确值!=D.准确值){回.状态=判::引用冲突;return false;}
                const 重构_任务承接 接(入.任务,入.需求,入.根,入.配置);
                bool 续{};
                std::array<重构_任务现态,2> 两级{};
                if(!接.核原答承接(原.原任务,原.补问,E,栏,联,续,两级,回) ||
                   !重构_任务承接::核交往原窗(原窗,窗,联,回,栏.首件,&库) ||
                   !重构_世界树引用组合::核原入尾(窗,本轮,历.执行,原.询问者,原窗.窗口副本,输出,出站时间,联,回))return false;
                Q=原.补问;
                据组.push_back({原.原任务,Q,原.原需求,E,输出,实发,原.双方,现.表达,现.内容,
                    历.关系,历.项型,历.值域,历.执行,历.待求,实发时,栏,续,两级});
                回.待核重述答.emplace(重构_原句结果::重述回声{D,原.原任务,原.补问,原.双方,候->答方角色,候->肯定});
                return true;
            }
            if((原.字段!=境.形式类型 || 原.范围!=境.形式范围) &&
               std::none_of(境.补全载荷.begin(),境.补全载荷.end(),[&](const auto& x){
                   return (x.槽==1008 || x.槽==1009) && x.项目==原.字段 && x.范围==原.范围;}))return true;
            重构_疑问出现 现;
            if(!境.实例.本问出现(E,nullptr,现,联,回))return false;
            const auto& 历=现.材料;
            if(历.正文!=原正文 || 历.双方!=原.双方 || 历.问方!=原.询问者 || 历.答方!=原.受询者 ||
               历.采用!=原.采用 || 历.宿主!=原.原需求 || 历.项型!=原.字段 ||
               历.宿主域!=原.宿主范围 || 历.值域!=原.范围 || 历.语种!=原.语言 || 历.待求!=4){
                回.状态=判::引用冲突;return false;
            }
            重构_答前字段 栏{};
            if(!境.需求.核单栏原问结构(库,境.图,窗.服务,原,栏,联,回))return false;
            if(&入.需求!=&境.需求){回.状态=判::引用冲突;return false;}
            const 重构_任务承接 接(入.任务,入.需求,入.根,入.配置);
            bool 可续{};
            std::array<重构_任务现态,2> 两级{};
            if(!接.核原答承接(原.原任务,原.补问,E,栏,联,可续,两级,回))return false;
            const auto 首件=栏.首件;
            if(首件==码{} || 首件==M){回.状态=判::引用冲突;return false;}
            // 每次接收有独立的双方记录。沿原角色反查最初的 M，不能用答句的提交序号替代。
            auto 原窗=反向;
            原窗.原角色=原.双方;
            if(原窗.原角色==反向.原角色){回.状态=判::引用冲突;return false;}
            if(!重构_任务承接::核交往原窗(原窗,窗,联,回,首件,&库))return false;
            码 唯一{};
            if(!境.语言.查本问(原,唯一,联,回))return false;
            if(唯一!=E){回.状态=判::引用冲突;return false;}
            if(!重构_世界树引用组合::核原入尾(窗,本轮,历.执行,原.询问者,原窗.窗口副本,输出,出站时间,联,回))return false;
            据组.push_back({原.原任务,原.补问,原.原需求,E,输出,实发,原.双方,现.表达,现.内容,
                历.关系,历.项型,历.值域,历.执行,历.待求,实发时,栏,可续,两级});
            Q=原.补问;return true;
        };
        if(收.回应 && 收.回应->输出.表达需求!=码{}){
            const auto& O=收.回应->输出;
            if(回.原问!=码{}){回.状态=判::引用冲突;return;}
            码 问{};
            if(!联问(O.表达需求,问,O.正文,O.身份,O.时间,收.回应->实发.身份,收.回应->实发.时间) || !同根复核(库,联,回))return;
            回.原表达=O.表达需求;回.原问=问;
        }
        // 直接问题仍保留原传输关联，不能据其非空就套用“目标形式”的枚举域。
        if((!工作 || 复答) && (!收.回应 || (回.原表达!=码{} && 回.原问!=码{}))){
            // 只取候选。Q 的正式所求项未核同前不写答案、D、确认或求助。
            const auto 面=新_语言类::读取短答词面(件.正文);
            if(!面.empty()){
                // 数字只负责恢复准确数，单位必须经同语种词条及名称唯一回到原 FT 的正式单位。
                std::int64_t 量{};
                const auto [末,误]=std::from_chars(面.data(),面.data()+面.size(),量);
                auto 单位面=std::string_view(面);
                const bool 数答=误==std::errc{} && 末!=面.data()+面.size();
                if(数答){
                    单位面.remove_prefix(末-面.data());
                    while(!单位面.empty() && (单位面.front()==' ' || 单位面.front()=='\t'))单位面.remove_prefix(1);
                    if(单位面.empty())return 留(路::量值待核);
                }
                auto 词=境.词条.按片段查询(语,合同,单位面);
                if(!词.信息 && 词.状态!=判::未找到)return 错(词);
                if(词.信息){
                    auto 义=境.语言.办枚举义(境.词条,境.图,语,词.信息->身份.编码,412,境.形式范围,nullptr,&联);
                    if(!义.项)return 错(义);
                    for(const auto& 项:*义.项){
                        if(项.词!=词.信息->身份.编码 || 项.范围!=境.形式范围 || 项.身份==码{}){
                            回.状态=判::引用冲突;return;
                        }
                    }
                    const bool 比答=词.信息->身份.编码==境.相等词 && 境.相等词!=码{};
                    const bool 复述=回.待核重述答.has_value();
                    const bool 引答=比答 || 数答 || 复述;
                    if((引答 || !义.项->empty()) && !收.回应){
                        // 7240 未指定回复时只交同窗范围。等时、失效和多问须由原问所有者核明。
                        if(!重构_世界树引用组合::联取在先(窗,本轮,收,联,回))return;
                        for(auto& 原:收.待核原问){
                            if(原.表达需求!=码{} && !联问(原.表达需求,原.问题,原.正文,原.输出,原.出站时间,原.实发,原.实发时间))return;
                        }
                        // 直接关联问题须由原所有者排除。不能先丢弃，再把剩余的一问判作唯一。
                        std::erase_if(收.待核原问,[](const auto& 原){return 原.问题==码{};});
                        // 此处保留所有候选。只有原问所有者核当前待答和原语义后才能选定。
                        if(!收.待核原问.empty()){
                            回.在途.emplace(重构_回复取材{反向.原角色,反向.内部场景,反向.窗口副本,
                                反向.受话者,反向.说话者,件.场景,件.窗口,件.原文,{},0,0,件.时间});
                            回.在途->待核原问=std::move(收.待核原问);
                            回.待原问核验=true;
                        }
                    }
                    if((引答 || !义.项->empty()) && 回.在途){
                        if(!同根复核(库,联,回))return;
                        auto& 在=*回.在途;
                        在.起字节=static_cast<std::size_t>(单位面.data()-件.正文.data());
                        在.止字节=在.起字节+单位面.size();
                        在.候选=std::move(*义.项);
                        在.依据=std::move(据组);
                        using 待=重构_答语待核;
                        if(引答 ? !在.候选.empty() : 在.候选.size()!=1)在.待核=待::多义;
                        else if(在.依据.size()!=1 || (!收.回应 && 在.待核原问.size()!=1))在.待核=待::关联未定;
                        else {
                            const auto& 问据=在.依据.front();
                            if(复述 ? (!问据.当前.重述 || 问据.待求 || 比答 || 数答) : 比答 ? 问据.当前.槽!=1009 : 数答 ? 问据.当前.槽!=1008 : 问据.值域!=在.候选.front().范围)return 留(路::量值待核);
                            if(问据.发送时刻>=件.时间)在.待核=待::时序未定;
                            else if(问据.当前.已定 && !复答)在.待核=待::已有值;
                            else if(!问据.承接可续)在.待核=待::原链非活动;
                            else 在.待核=待::待核回答含义;
                        }
                        if(在.待核!=待::待核回答含义)return 留(在.待核==待::多义 ? 路::多义 : 路::枚举候核);
                        // 单槽省略只允许一个无疑问语气的完整词界。问号不能被短答词面剥离后当作陈述。
                        const auto 尾=std::string_view(件.正文).substr(在.止字节);
                        if(尾.find_first_of("?\r\n")!=std::string_view::npos || 尾.find("？")!=std::string_view::npos)
                            return 留(路::枚举候核);
                        auto 字长=[](std::string_view s){return static_cast<std::int64_t>(std::count_if(s.begin(),s.end(),
                            [](unsigned char b){return (b&0xc0)!=0x80;}));};
                        const 重构_句界 全{0,字长(件.正文)},词界{字长(std::string_view(件.正文).substr(0,在.起字节)),
                            字长(std::string_view(件.正文).substr(0,在.止字节))};
                        const auto& 问据=在.依据.front();
                        if(复述){
                            if(!收.回应 || 问据.当前.重述->主体!=反向.受话者 || 问据.字段!=问据.当前.原求().类型 ||
                               问据.值域!=问据.当前.原求().域)return 留(路::枚举候核);
                        }else if(问据.待求!=4)return 留(路::枚举候核);
                        if(复述){if(在.起字节 || 在.止字节+3!=件.正文.size())return 留(路::分界待核);}
                        else if(比答){
                            const auto& 栏=问据.当前;
                            if(栏.缺域 || 栏.目标域==码{} || 栏.形式!=重构_目标形式::值 ||
                               问据.字段!=境.补全载荷.at(1).项目 || 问据.值域!=境.补全载荷.at(1).范围)return 留(路::量值待核);
                        }else if(数答){
                            const auto& 栏=问据.当前;
                            if(栏.槽!=1008 || 栏.单位==码{} || 量<栏.下限 || 量>栏.上限 ||
                               栏.形式!=重构_目标形式::值)return 留(路::量值待核);
                            auto 名=境.名称.按词条(词.信息->身份);
                            if(!名.项)return 错(名);
                            if(名.项->size()!=1)return 留(路::量值待核);
                            const auto& 裁=名.项->front().裁决;
                            auto* 类=std::get_if<重构_概念身份>(&裁.目标);
                            if(!类 || 类->编码!=栏.单位 || 裁.语言.编码!=语.编码)return 留(路::量值待核);
                        }else{
                        const auto& 义项=在.候选.front();
                        if(义项.出处.empty() || 问据.字段!=境.形式类型 ||
                           (义项.成员!=static_cast<std::int64_t>(重构_目标形式::值) &&
                            义项.成员!=static_cast<std::int64_t>(重构_目标形式::变化方向)))return 留(路::枚举候核);
                        }
                        重构_解析输入 答入{};
                        if(复答)答入.句={工作->答义->原句};
                        else{
                            auto 取材=[&](const char* 名,std::string_view 文,重构_材料身份& 码位){
                                auto 材=境.材料.接收解析原件(名,文);
                                if(!材.信息){错(材);return false;}
                                if(材.信息->用途!=重构_条款::接入原文 || 材.信息->原文!=文){回.状态=判::引用冲突;return false;}
                                码位=材.信息->身份;return true;
                            };
                            重构_材料身份 子句{};
                            if(!取材("窗口入站整句",件.正文,答入.原文) ||
                               !取材("接收需求认知服务","读取短答词面及域内词序唯一覆盖/v1",答入.解析器) ||
                               !取材("回答依据",复述 ? "R131 同一原窗整命题显式肯否" : "7240 §5.5 同一关系已知参数与待求位限定的省略恢复",答入.规则) ||
                               !取材("分界依据","UTF-8 scalar ["+std::to_string(词界.起始)+","+std::to_string(词界.结束)+")",答入.分界依据) ||
                               !取材("子句结构","单词出现，所求内容从同源实际发问限定",子句))return;
                            auto 篇=境.文章.办接收(答入.原文,语,反向.原角色,联);
                            if(!篇.信息)return 错(篇);
                            if(篇.信息->段落.size()!=1 || 篇.信息->段落.front().起始!=0 || 篇.信息->段落.front().结束!=全.结束)
                                return 留(路::分界待核);
                            auto 句=境.句源.保存组成(篇.信息->段落.front().身份,答入.原文,std::array{全});
                            if(!句.组成)return 错(句);
                            if(句.组成->size()!=1 || 句.组成->front().范围!=全){回.状态=判::引用冲突;return;}
                            答入.句=句.组成->front().身份;
                            答入.入站双方=反向.原角色;
                            if(词界.起始)答入.分段.push_back({{0,词界.起始},{}});
                            答入.分段.push_back({词界,词.信息->身份});
                            if(词界.结束<全.结束)答入.分段.push_back({{词界.结束,全.结束},{}});
                            答入.子句.push_back({0,1,子句,{}});
                        }
                        auto 词证=重构_词序取材::联读(解,境.名称,答入.句,合同,全,65536,&联);
                        if(!词证.信息)return 错(词证);
                        auto& 片=词证.信息->片段;
                        auto 字据=解.取句文(片.句.原文);
                        if(!字据.信息)return 错(字据);
                        if(片.句.范围!=全 || 字据.信息->原文!=件.正文){回.状态=判::引用冲突;return;}
                        std::vector<unsigned> 路数(词界.结束+1);
                        路数.at(词界.起始)=1;
                        auto 头=片.命中.begin();
                        for(auto i=词界.起始;i<词界.结束;++i){
                            while(头!=片.命中.end() && 头->范围.起始<i)++头;
                            for(;头!=片.命中.end() && 头->范围.起始==i;++头){
                                if(头->范围.结束>词界.结束)continue;
                                auto& 末=路数.at(头->范围.结束);
                                末=(std::min)(2u,末+路数.at(i));
                            }
                        }
                        if(复述){
                            // 整句显式回应只按原问限定的完整词界核唯一词条，不用内部子串裁决。
                            if(std::count_if(片.命中.begin(),片.命中.end(),[&](const auto& x){return x.范围==词界;})!=1)return 留(路::分界待核);
                        }else if(路数.back()!=1)return 留(路::分界待核);
                        if(!复答){
                            auto 发=解.办解析(答入,联);
                            if(!发.信息)return 错(发);
                        }
                        auto 独=解.读解析(答入.句,&联);
                        if(!独.信息)return 错(独);
                        const auto& 析=*独.信息;
                        if(析.内容.入站双方!=反向.原角色 || 析.内容.原文.编码!=片.句.原文.编码 ||
                           析.词序.size()!=1 || 析.子句.size()!=1 || 析.内容.子句.size()!=1 ||
                           析.内容.子句.front().候选 || 析.内容.子句.front().起始词!=0 || 析.内容.子句.front().结束词!=1 ||
                           析.词序.front().原文范围!=词界 || 析.词序.front().词条.编码!=词.信息->身份.编码){
                            回.状态=判::引用冲突;return;
                        }
                        重构_答义 义据{反向.原角色,问据.内容项,问据.关系,引答 ? 码{} : 在.候选.front().身份,答入.句.编码,
                            析.编码,析.子句.front().编码,析.词序.front().编码};
                        if(复述)义据.肯否=回.待核重述答->肯定 ? 1 : 2;
                        if(数答){
                            const auto& 栏=问据.当前;
                            auto 点=复答 ? 窗.服务.类型.按值读取标量单点({栏.类型},量) :
                                窗.服务.类型.建立或取得标量单点({栏.类型},量);
                            if(!点.信息)return 错(点);
                            if(!点.信息->类型.单位 || 点.信息->类型.单位->编码!=栏.单位 ||
                               点.信息->值!=量){回.状态=判::引用冲突;return;}
                            义据.单点=点.信息->身份.编码;
                        }else if(比答){
                            const auto& 栏=问据.当前;
                            auto 关=入.根.关系.单点等义({栏.类型},{栏.目标域},!复答,联);
                            if(!关.信息){
                                if(关.状态==判::范围未开放 || 关.状态==判::未找到)return 留(路::量值待核);
                                return 错(关);
                            }
                            义据.比较条件=关.信息->条件.编码;
                        }
                        if(!重构_世界树引用组合::核交答义(境.实例,窗.服务,义据,联,!复答,回))return;
                        if(复答){
                            if(!境.实例.核唯一答(义据,联,回))return;
                            if(义据!=*工作->答义 || 工作->在途->候选!=在.候选 ||
                               工作->原问!=问据.补问 || 工作->原表达!=问据.原表达 ||
                               工作->输出!=问据.输出 || 工作->实发!=问据.实发){回.状态=判::前提变化;return;}
                            *联收=std::move(联);
                        }
                        回.答义=义据;回.解析=义据.解析;回.采用=义据.采用;
                        回.原问=问据.补问;回.原表达=问据.原表达;回.输出=问据.输出;回.实发=问据.实发;
                        return 留(路::原问回答);
                    }
                }
            }
        }
        if(复答){回.状态=判::前提变化;return;}
        constexpr std::size_t 预算=65536;
        if(工作){
            // 按原句、原文定位。沿原解析、角色、采用、指代独读，不走分界或材料发布。
            const auto& 位=工作->定位;
            重构_解析输入 据{};
            据.句=位.句;据.原文=位.原文;据.入站双方=位.角色;
            // 联取来话已核同窗接收集合、次数和值史。正文的特征值码不是解析材料码。
            const auto& 历=本轮.特征[3].值史.历史;
            const auto 对应=std::find_if(历.begin(),历.end(),[&](const auto& 条){
                return 条.值==重构_准确值载体{件.原文};
            });
            if(对应==历.end()){回.状态=判::引用冲突;return;}
            if(对应->次数==1 && std::none_of(对应+1,历.end(),[&](const auto& 条){
                return 条.值==重构_准确值载体{件.原文};
            }))回.唯一同窗引文=件.正文;
            auto 核=办理直接认知(境.需求,境.图,窗,反向,境.实例,境.模式,境.名称,据,合同,
                {M,位.界,{}},预算,false,&联);
            if(核.状态!=判::已读)return 错(核);
            if(!核.需求 || !核.语言.陈述 || !核.语言.取材){回.状态=判::前提变化;return;}
            const auto& 实=*核.语言.陈述;
            using 栏=重构_登记栏;
            const auto& 引=核.需求->引用;
            if(核.需求->身份!=工作->需求 || 核.缺项.原需求!=工作->需求 ||
               !核.缺项.三栏已定 || 核.缺项.形式确定值特征!=工作->缺项.形式确定值特征 ||
               核.缺项.已取形式!=工作->缺项.已取形式 || 核.缺项.形式来源!=工作->缺项.形式来源 ||
               核.缺项.域!=工作->缺项.域 || 核.缺项.域出处!=工作->缺项.域出处 ||
               核.缺项.重述!=工作->缺项.重述 || 核.缺项.比较!=工作->缺项.比较 || 核.缺项.比较出处!=工作->缺项.比较出处 ||
               核.缺项.比较确定特征!=工作->缺项.比较确定特征 || 核.缺项.域确定特征!=工作->缺项.域确定特征 || 核.缺项.内容确认!=工作->缺项.内容确认 || 核.缺项.求助!=工作->缺项.求助 ||
               核.语言.取材->解析.编码!=工作->解析 || 核.语言.分流!=工作->分流 ||
               实.采用!=工作->采用 || 实.态度!=位.态度 || 实.内容!=位.内容 || 实.持有者指代!=位.持有者指代 ||
               引.at(栏::主体)!=反向.受话者 || 引.at(栏::主体)!=位.主体 ||
               引.at(栏::目标)!=位.目标 || 引.at(栏::特征类型)!=位.特征类型){回.状态=判::前提变化;return;}
            for(auto& 条:联.前提)联收->前提.push_back(std::move(条));
            回.定位=位;回.缺项=std::move(核.缺项);回.采用=实.采用;回.解析=工作->解析;
            回.需求=核.需求->身份;回.语言场景=实.场景;
            回.原句取材=std::move(核.语言.取材);return 留(核.语言.分流);
        }
        auto 分=重构_词序取材::按知识分界(解,境.模式,语,合同,件.正文,联,预算);
        if(分.状态==判::范围未开放)return 留(路::分界待核);
        if(分.状态!=判::已读)return 错(分);
        if(!分.模式 || !分.句型 || 分.词.empty())return 留(分.竞争 ? 路::分界待核 : 路::未覆盖);
        const auto& 片=*分.模式;
        const auto& 锚=*分.句型;
        const auto 界=重构_句界{0,分.词.back().原文范围.结束};
        std::string 证="zh-CN UTF-8 [scalar) "+片.定义.标识+" "+片.版本+" "+std::to_string(片.行);
        for(const auto& 词:分.词)证+=" ["+std::to_string(词.原文范围.起始)+","+std::to_string(词.原文范围.结束)+")";
        auto 取=[&](const char* 名,std::string_view 文,重构_材料身份& 点){
            auto 材=境.材料.接收解析原件(名,文);
            if(!材.信息){错(材);return false;}
            if(材.信息->用途!=重构_条款::接入原文 || 材.信息->原文!=文){回.状态=判::引用冲突;return false;}
            点=材.信息->身份;return true;
        };
        重构_解析输入 入{};
        入.入站双方=反向.原角色;
        重构_材料身份 定义{};
        if(!取("窗口入站整句",件.正文,入.原文) ||
           !取("接收需求认知服务","重构_词序取材::按知识分界/v1 词条完整覆盖、同语句式固定词和语法约束联合核验",入.解析器) ||
           !取("入站表达模式","最小语言知识种子 "+片.版本+" "+片.定义.标识+" "+std::to_string(片.行),入.规则) ||
           !取("整句分界",证,入.分界依据) ||
           !取("子句结构","最小语言知识种子 "+锚.版本+" "+锚.定义.标识+" "+std::to_string(锚.行)+" "+
               锚.定义.种类+" "+锚.定义.目的+" "+锚.定义.基元,定义))return;
        auto 篇=境.文章.办接收(入.原文,语,反向.原角色,std::move(联));
        if(!篇.信息)return 错(篇);
        if(篇.信息->段落.size()!=1 || 篇.信息->段落.front().起始!=0 ||
            篇.信息->段落.front().结束!=界.结束){回.状态=判::引用冲突;return;}
        auto 句=境.句源.保存组成(篇.信息->段落.front().身份,入.原文,std::array{界});
        if(!句.组成)return 错(句);
        if(句.组成->size()!=1 || 句.组成->front().范围!=界){回.状态=判::引用冲突;return;}
        入.句=句.组成->front().身份;
        入.分段=std::move(分.词);
        入.子句.push_back({0,static_cast<std::int64_t>(入.分段.size()),定义,{}});
        auto 认=办理直接认知(境.需求,境.图,窗,反向,境.实例,境.模式,境.名称,入,合同,{M,界,{}},预算,true);
        回.分流=认.语言.分流;
        if(认.语言.取材)回.解析=认.语言.取材->解析.编码;
        if(认.语言.陈述)回.采用=认.语言.陈述->采用;
        回.缺项=std::move(认.缺项);
        if(认.需求){
            if(!认.语言.陈述){回.状态=判::内部不一致;return;}
            using 栏=重构_登记栏;
            const auto& 实=*认.语言.陈述;
            const auto& 引=认.需求->引用;
            回.定位={入.句,入.原文,界,反向.原角色,实.态度,实.内容,实.持有者指代,
                引.at(栏::主体),引.at(栏::目标),引.at(栏::特征类型)};
            回.需求=认.需求->身份;回.语言场景=实.场景;
            回.原句取材=std::move(认.语言.取材);
        }
        if(!认.语言.陈述 && 认.语言.状态==判::已读 && 认.语言.分流!=路::未办理)return 留(回.分流);
        if(认.语言.陈述 && 认.待原问核验 && !认.需求){
            回.待原问核验=true;return 留(回.分流);
        }
        static_cast<答&>(回)=std::move(认);
    });
}
}
