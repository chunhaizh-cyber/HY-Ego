#include "本能字段询问.运行接口.h"
#include "新_方法参数场景.h"
#include "新_本能函数集.h"
#include <algorithm>
#include <stdexcept>
#include <utility>

namespace 海中鱼巣 {
thread_local int 字段询问材料诊断行=0;
namespace {
void 要求(bool ok,const char* text) { if (!ok) throw std::logic_error(text); }
bool 正式读取成功(const 正式信息参数读取结果& r) {
    if (r.状态==正式信息参数读取状态::前提已变化 || r.状态==正式信息参数读取状态::信息不存在) return false;
    要求(r.状态==正式信息参数读取状态::已读取 && r.信息 && r.信息->信息节点!=基础数据::稳定码{},
        "formal field question reader unavailable");
    // 裸按码项不能证明投影来源。各字段及邻接范围仍按原读取方的完整前提复核。
    const auto 同源 = [&](const 基础数据::必要前提& 项) {
        const auto* 记录 = std::get_if<基础数据::记录>(&项);
        const auto* 节点 = 记录 ? std::get_if<基础数据::节点>(记录) : nullptr;
        return 节点 && 节点->编码==r.信息->信息节点;
    };
    要求(std::any_of(r.完整保护组.begin(),r.完整保护组.end(),同源),"formal field question owner evidence missing");
    return true;
}
}
新本能函数本次条件结果对 新本能字段询问运行接口::执行通用询问(const 方法参数场景&) {
    新本能函数本次条件结果对 r;
    r.结果.状态=新本能函数执行状态::依赖未装配;
    return r;
}
新本能函数本次条件结果对 新本能字段询问运行接口::执行窗口表达(const 方法参数场景&) {
    return {};
}
新字段询问问题建立读回 新本能字段询问运行接口::建立出站问题(
    const 方法参数场景&,const 新字段询问材料&,基础数据::稳定码) {
    throw std::logic_error("field question runtime does not establish outbound questions");
}
新字段询问材料读回 读取通用询问材料(const 方法参数场景& scene,
    const 新字段询问登记配置& c,const 正式信息参数读取接口& reader) {
    using R=新字段询问材料状态;
    字段询问材料诊断行=0;
    // 结构类“定位未支持”（5380 §3.6）：真实执行中参数形状、Q引用D与单个受支持字段由补问叶子召回和参数1正式指定保证，
    // 运行依赖由装配保证，不满足即工程错误；模拟学习按采样实参运行、无外设窗口对应，没有这一保证，仍按定位未支持返回（不进入动作）。
    // ASK-READ-SCENE v0.4 §3.1 起询问本能在模拟用途直接按仅条件样例返回，不再调用本读取；模拟分支仅为其它模拟运行接口保留。
    要求((c.需求目标存在类型 != 基础数据::稳定码{})&&(c.需求目标特征类型 != 基础数据::稳定码{}),"field question subject mapping slots missing");
    const auto 未支持=[&](const char* text)->新字段询问材料读回 {
        要求(scene.用途()==新方法参数场景用途::模拟,text);return {R::定位未支持,{}};
    };
    if (scene.全部角色绑定().size()!=3) return 未支持("ask requires three roles");
    for (std::uint32_t i=1;i<=3;++i) {
        const auto p=scene.查询参数(i);
        if (!p || p->信息类型!=新方法参数信息类型::存在) return 未支持("invalid ask role");
    }
    const auto q=reader.读取正式信息参数保护(scene.查询参数(1)->信息节点,c.补问需求概念);
    if (!正式读取成功(q)) { 字段询问材料诊断行=__LINE__; return {R::前提已变化,{}}; }
    if (!q.信息->引用概念语义 || !q.信息->引用概念语义->引用内容定位) return 未支持("question demand has no reference content locator");
    要求(q.信息->信息节点==scene.查询参数(1)->信息节点 && q.信息->类别概念==c.补问需求概念,"formal locator projection identity mismatch");
    const auto loc=*q.信息->引用概念语义->引用内容定位;
    if (loc.正式内容路径.size()!=1 || std::find(c.支持字段类型组.begin(),c.支持字段类型组.end(),loc.正式内容路径.front())==c.支持字段类型组.end()) return 未支持("question demand locator path is not a single supported field");
    const auto d=reader.读取正式信息参数保护(loc.信息节点,c.需求根概念);
    if (!正式读取成功(d)) { 字段询问材料诊断行=__LINE__; return {R::前提已变化,{}}; }
    要求(d.信息->信息节点==loc.信息节点 && d.信息->类别概念==c.需求根概念,"formal target projection identity mismatch");
    新字段询问材料 m;m.定位=loc;m.定位需求=q;m.待完善需求=d;
    m.自我=scene.查询参数(2)->信息节点;
    m.交互者=scene.查询参数(3)->信息节点;
    const auto& roles=scene.全部角色绑定();
    if (!roles[1].世界场景节点 || !roles[2].世界场景节点) return 未支持("ask roles missing source");
    m.执行场景=*roles[1].世界场景节点;
    const 正式内容值* value=nullptr;
    for (const auto& item:d.信息->直接内容组)
        if (item.特征类型==loc.正式内容路径.front()) { 要求(!value,"formal slot repeated");value=&item.内容; }
    要求(value,"formal field question projection missing required slot");
    // §6.6：不再核对“D需求主体＝受询者”；D主体是否为交互者只影响成文（“你”或第三方指代）。
    m.字段内容=*value;
    m.表达上下文={loc,c.需求根概念,c.语言节点,m.自我,m.交互者,m.窗口,m.外设场景,c.第三方指代概念,c.第三方别名关系};
    if (value->状态==正式内容值状态::不适用) return {R::字段不适用,std::move(m)};
    if (value->状态==正式内容值状态::已知 && value->值) return {R::字段已有值,std::move(m)};
    要求(value->状态==正式内容值状态::当前未知 && !value->值,"formal unknown slot has contradictory payload");
    // 被问结构（7240 §5.5 第1项，R120）：载荷栏（目标形式、值域、比较关系、变化方向）问题
    // 主体＝D的目标存在、被问栏＝D的目标特征类型；目标栏（目标存在、目标特征类型）问题主体＝D的需求主体、
    // 被问栏＝“需求”本身（以需求根概念节点标记）。
    // 被问结构可确定是初始必要条件（5380 §3.6，R120）：所依赖的D栏尚无确定值时入口复核不通过，
    // 不进入动作、不记录动作，按前提已变化零动作返回；不属工程故障。
    const auto 字段=loc.正式内容路径.front();
    const auto 读引用=[&](基础数据::稳定码 类型)->std::optional<基础数据::稳定码> {
        for (const auto& item:d.信息->直接内容组) if (item.特征类型==类型) {
            if (item.内容.状态!=正式内容值状态::已知 || !item.内容.值) return std::nullopt;
            const auto* v=std::get_if<基础数据::稳定码>(&*item.内容.值);
            return v && (*v != 基础数据::稳定码{}) ? std::optional{*v} : std::nullopt;
        }
        return std::nullopt;
    };
    const bool 目标栏=字段==c.需求目标存在类型 || 字段==c.需求目标特征类型;
    const auto 主体=目标栏 ? 读引用(c.需求主体类型) : 读引用(c.需求目标存在类型);
    const auto 被问栏=目标栏 ? std::optional{c.需求根概念} : 读引用(c.需求目标特征类型);
    if (!主体 || !被问栏) { 字段询问材料诊断行=__LINE__; return {R::前提已变化,{}}; }
    m.问题主体=*主体;m.被问栏=*被问栏;
    // 成文按被问结构选模板（R120）：目标栏问题用“Y需要什么？”，载荷栏问题用已有字段填项模板。
    m.表达上下文.目标栏问题=目标栏;m.表达上下文.问题主体=*主体;
    return {R::已取得,std::move(m)};
}
} // namespace 海中鱼巣
