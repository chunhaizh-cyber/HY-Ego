#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <variant>
#include <vector>

#include "../领域/新_语言类.h"
#include "../领域/新_词类.h"
#include "../领域/概念_名称关系类.h"
#include "../领域/概念_存在类.h"
#include "../领域/概念_特征类.h"
#include "../领域/新_存在类.h"
#include "../领域/前置语言输入.数据.h"
#include "表达.基础语言.h"

namespace 海中鱼巣 {

class 新_世界树类;
class 新_场景类;
class 新_存在类;

// 世界根只限定解释的检索范围，不是词条或概念名称。
struct 解释目标世界根 final { 稳定编码 场景根; };
struct 解释原文范围 final { std::size_t 起始标量, 结束标量; };
struct 接收篇章句段候选 final {
    解释原文范围 全文范围;
    std::string 句面原文;
};
std::vector<接收篇章句段候选> 投影接收篇章句界(const std::string& 固定原文);
bool 可读取无上下文外层共指(const std::string& 固定原文);
std::vector<解释原文范围> 核对接收篇章句间分隔(const std::string& 固定原文,
    const std::vector<接收篇章句段候选>& 句段组, const 新语言词条准入定义&);
enum class 语言图专名绑定状态 : std::uint8_t {
    已绑定=1, 非实例专名, 不在范围, 前提已变化, 资源失败
};
struct 语言图专名绑定结果 final {
    语言图专名绑定状态 状态 = 语言图专名绑定状态::非实例专名;
    std::optional<稳定编码> 存在节点;
    std::vector<基础联合节点快照> 完整保护;
};
class 语言图专名绑定读取接口 {
public:
    virtual ~语言图专名绑定读取接口()=default;
    virtual 语言图专名绑定结果 读取实例专名(
        稳定编码 候选存在概念, const 解释原文范围&) const=0;
};
struct 待完善特征名称目标 final {
    稳定编码 节点;
    friend bool operator==(const 待完善特征名称目标&, const 待完善特征名称目标&) = default;
};
struct 待完善存在名称目标 final {
    稳定编码 节点;
    friend bool operator==(const 待完善存在名称目标&, const 待完善存在名称目标&) = default;
};
struct 普通名称候选读回 final {
    概念名称关系信息 名称关系;
    std::variant<存在概念信息, 特征概念信息, 正式结构概念信息, 待完善特征名称目标, 待完善存在名称目标> 目标概念;
};
using 语言名称候选读回 = std::variant<普通名称候选读回, 指代名称关系信息>;

// 普通单词条类名只提供现实本树的完整匹配证据，不裁决本次对象指向。
struct 基础现实对象短语候选请求 final {
    std::string 固定原文;
    稳定编码 语言节点;
    std::optional<稳定编码> 未核验来源语言记录节点;
    std::optional<解释目标世界根> 显式所述世界根;
    解释原文范围 短语范围;
};
enum class 基础现实对象短语候选状态 : std::uint8_t {
    已形成完整评估, 未知词, 缺名称, 无抽象存在概念名称,
    短语结构未支持, 世界能力未支持, 世界根不可读,
    输入拒绝, 格式失败, 引用不可读, 资源失败,
    读取漂移, 内部不一致, 工程未完成
};
struct 基础现实对象短语评估项 final {
    稳定编码 词条节点, 名称关系节点, 存在概念节点, 存在节点;
    新存在概念匹配结果 匹配;
    新存在概念匹配材料 匹配材料;
    std::vector<稳定编码> 尚缺固定比较依据特征组;
};
struct 基础现实对象短语候选结果 final {
    基础现实对象短语候选状态 状态;
    std::string 固定原文;
    稳定编码 语言节点;
    std::optional<稳定编码> 未核验来源语言记录节点;
    std::optional<解释目标世界根> 实际所述世界根;
    解释原文范围 短语范围;
    std::optional<新语言信息> 语言信息;
    std::optional<新词条信息> 词条信息;
    std::vector<语言名称候选读回> 未过滤名称候选组;
    std::vector<基础现实对象短语评估项> 评估组;
};
基础现实对象短语候选结果 枚举现实对象短语概念候选(
    const 基础现实对象短语候选请求&, const 新_世界树类&,
    const 新_场景类&, const 新_存在类&, const 新_语言类&,
    const 新_词类&, const 概念_名称关系类&,
    const 概念_存在类&, const 概念_特征类&);

enum class 基础对象角色 : std::uint8_t {
    S01主体 = 1, S03主体 = 2, S05部分 = 3, S05整体 = 4
};
struct 基础对象角色类名证据 final {
    基础对象角色 角色;
    解释原文范围 完整对象范围;
    基础现实对象短语候选结果 类名候选;
};
enum class 基础语言输入状态 : std::uint8_t {
    已形成唯一含义, 主体待绑定, 概念多义待解, 多规则待解, 未知词,
    缺名称, 缺规则, 角色不相容, 结构未支持, 世界能力未支持,
    世界根不可读, 主体不属于世界, 输入拒绝, 格式失败,
    引用不可读, 额度不足, 内部不一致, 工程未完成,
    对象短语未解, 资源失败, 读取漂移, 静态角色待取材, 正式词段句界冲突
};
struct 语言图对象绑定 final {
    解释原文范围 原文范围{0,0};
    稳定编码 存在节点{};
};
struct 语言图正式信息绑定 final {
    解释原文范围 原文范围;
    稳定编码 信息节点{}, 类别概念{}, 交互作用域{}, 指代概念{};
};
struct 语言图交互上下文 final {
    稳定编码 接收消息M, 说话者H, 受话者E, 现实范围根;
    // 只供经正式本窗认知保护的行动请求目标，不替换原说话者。
    std::optional<稳定编码> 本窗自述语言目标{};
    friend bool operator==(const 语言图交互上下文&,
        const 语言图交互上下文&) = default;
};
struct 语言图正式词段视图 final {
    // 仅在持有同次准入读回的同步解释调用内借用。
    const 新语言词条准入定义* 准入定义;
    解释原文范围 原文句段;
};
struct 语言图原消息人称 final {
    std::optional<稳定编码> 说话者, 受话者;
};
struct 语言图原消息人称出现 final {
    解释原文范围 范围;
    bool 是说话者;
    std::vector<新接收指代作用域段> 作用域;
};

struct 语言图解释请求 final {
    稳定编码 语言节点{};
    std::string 固定原文;
    std::optional<稳定编码> 未核验来源语言记录节点;
    std::vector<语言图对象绑定> 对象绑定组;
    std::vector<语言图正式信息绑定> 正式信息绑定组;
    const 语言图专名绑定读取接口* 专名绑定读取=nullptr;
    语言解释读取模式 读取模式=语言解释读取模式::显式额度;
    std::optional<语言图交互上下文> 交互上下文{};
    bool 读取静态角色缺口=false;
    std::optional<语言图正式词段视图> 正式词段{};
    std::span<const 语言场景局部称名> 局部称名组{};
    std::span<const 语言场景待完善概念词用> 待完善概念词用组{};
    std::optional<语言图原消息人称> 正式人称{};
};
struct 语言图静态角色缺口 final {
    稳定编码 知识节点;
    新语言局部角色引用 角色;
    新语言知识参数角色 参数;
    新语言知识角色种类 种类;
    新语言知识角色类别 类别;
    std::size_t 起始标量, 结束标量;
    std::optional<稳定编码> 词条;
    bool 正式普通名称未登记 = false;
    新语言知识含义操作 操作{};
    friend bool operator==(const 语言图静态角色缺口&,const 语言图静态角色缺口&)=default;
};
struct 语言图限定主体绑定 final {
    std::int64_t 出现编号, 主体角色编号;
    稳定编码 原称名存在, 特征类型, 适用存在概念, 实际存在;
    friend bool operator==(const 语言图限定主体绑定&, const 语言图限定主体绑定&) = default;
};
struct 语言图限定主体定位结果 final {
    基础语言输入状态 状态 = 基础语言输入状态::输入拒绝;
    std::optional<稳定编码> 适用概念;
    std::optional<稳定编码> 实际主体;
    std::vector<基础联合节点快照> 保护;
};
语言图限定主体定位结果 定位语言图限定主体(稳定编码 原称名存在, 稳定编码 目标存在概念,
    const 新_存在类&, bool 需要保护);
// 只有每条可行解释支持的同范围同词条类别才保留。
void 合并词条类别共识(std::optional<std::vector<新语言词条类型依据>>&,
    std::vector<新语言词条类型依据>);

struct 带原文定位的语言图候选 final {
    语言图含义材料 含义;
    std::vector<语言图角色原文定位> 角色定位组;
};
struct 基础概念上下位候选 final {
    新语言知识角色类别 类别;
    稳定编码 主体概念节点, 归类概念节点;
    稳定编码 主体名称关系节点, 归类名称关系节点, 所用知识节点;
    解释原文范围 主体范围, 归类范围;
};
struct 基础概念归类确认候选 final {
    稳定编码 外层知识节点, 子知识节点;
    基础概念上下位候选 被询归类;
    std::optional<稳定编码> 受询者存在节点;
    解释原文范围 子句范围, 确认词范围;
};
struct 语言图解释结果 final {
    std::vector<基础概念归类确认候选> 基础确认候选组;
    基础语言输入状态 状态=基础语言输入状态::输入拒绝;
    std::vector<语言图含义材料> 完整候选组;
    std::vector<解释原文范围> 未覆盖范围组;
    std::vector<稳定编码> 受阻节点组;
    std::vector<语言图角色原文定位> 图角色原文定位组;
    std::vector<基础联合节点快照> 对象绑定保护;
    std::vector<语言特征概念读取依据> 特征概念依据组;
    std::vector<语言词面查询依据> 词面查询依据组;
    std::vector<语言名称候选读取依据> 名称候选依据组;
    std::vector<语言图静态角色缺口> 静态角色缺口组;
    std::vector<语言图限定主体绑定> 限定主体绑定组;
    std::vector<新语言词条类型依据> 词条类型依据组;
    std::optional<接收语言静态结构> 静态结构;
    // 按本次合法解释收集，保留语义归并前的实际构式与角色位置。
    std::vector<带原文定位的语言图候选> 陈述候选原文组{};
    std::vector<语言图原消息人称出现> 原消息人称组{};
};
// S02 只形成有名称来源的概念上下位陈述提议，不发表概念关系。
struct 基础概念上下位输入请求 final {
    std::string 固定原文;
    稳定编码 语言节点;
    std::optional<稳定编码> 未核验来源语言记录节点;
    std::size_t 最大原文标量数, 最大知识条目数, 最大名称候选数;
    std::size_t 最大组合候选数;
    语言解释读取模式 读取模式=语言解释读取模式::显式额度;
};
enum class 基础概念上下位输入状态 : std::uint8_t {
    已形成唯一含义, 概念多义待解, 多规则待解, 未知词, 缺名称,
    缺规则, 角色不相容, 结构未支持, 能力未支持, 输入拒绝, 格式失败,
    引用不可读, 额度不足, 内部不一致, 工程未完成
};
struct 基础概念上下位输入结果 final {
    基础概念上下位输入状态 状态;
    std::string 固定原文;
    std::optional<稳定编码> 未核验来源语言记录节点;
    std::vector<基础概念上下位候选> 候选组;
    std::vector<解释原文范围> 未覆盖范围组;
    std::vector<语言特征概念读取依据> 特征概念依据组;
    std::vector<语言词面查询依据> 词面查询依据组;
    std::vector<语言名称候选读取依据> 名称候选依据组;
};

struct 基础概念上下位可逆表达请求 final {
    基础表达请求 表达;
    std::size_t 最大回读原文标量数, 最大回读知识条目数;
    std::size_t 最大回读名称候选数, 最大回读组合候选数;
};
enum class 基础概念上下位可逆表达状态 : std::uint8_t {
    已生成且可唯一回读, 输入拒绝, 表达未生成,
    回读语义未闭合, 回读技术未完成, 含义不一致
};
struct 基础概念上下位可逆表达结果 final {
    基础概念上下位可逆表达状态 状态;
    std::optional<基础表达状态> 原始表达状态;
    std::optional<基础概念上下位输入状态> 回读状态;
    std::optional<基础表达结果> 可用表达;
};

// S09：外层确认询问与 S02 被询归类分别保留知识身份和范围。
struct 基础概念归类确认输入请求 final {
    std::string 固定原文;
    稳定编码 语言节点;
    std::optional<稳定编码> 未核验来源语言记录节点;
    std::optional<稳定编码> 受询者存在节点;
    std::size_t 最大原文标量数, 最大知识条目数;
    std::size_t 最大名称候选数, 最大组合候选数, 最大确认候选数;
    语言解释读取模式 读取模式=语言解释读取模式::显式额度;
};
enum class 基础概念归类确认输入状态 : std::uint8_t {
    已形成唯一信息请求, 受询者待绑定, 受询者不可读,
    概念多义待解, 多规则待解, 未知词, 缺名称, 缺规则,
    角色不相容, 结构未支持, 能力未支持, 输入拒绝, 格式失败,
    引用不可读, 额度不足, 内部不一致, 工程未完成
};
struct 基础概念归类确认输入结果 final {
    基础概念归类确认输入状态 状态;
    std::string 固定原文;
    std::optional<稳定编码> 未核验来源语言记录节点;
    std::vector<基础概念归类确认候选> 候选组;
    std::vector<解释原文范围> 未覆盖范围组;
    std::vector<语言特征概念读取依据> 特征概念依据组;
    std::vector<语言词面查询依据> 词面查询依据组;
    std::vector<语言名称候选读取依据> 名称候选依据组;
};

struct 基础概念归类确认可逆表达请求 final {
    基础表达请求 表达;
    std::size_t 最大回读原文标量数, 最大回读知识条目数;
    std::size_t 最大回读名称候选数, 最大回读组合候选数;
    std::size_t 最大回读确认候选数;
};
enum class 基础概念归类确认可逆表达状态 : std::uint8_t {
    已生成且可唯一回读, 输入拒绝, 表达未生成,
    回读语义未闭合, 回读技术未完成, 含义不一致
};
struct 基础概念归类确认可逆表达结果 final {
    基础概念归类确认可逆表达状态 状态;
    std::optional<基础表达状态> 原始表达状态;
    std::optional<基础概念归类确认输入状态> 回读状态;
    std::optional<基础表达结果> 可用表达;
};

} // namespace 海中鱼巣
