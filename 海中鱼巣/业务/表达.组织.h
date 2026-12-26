#pragma once
#include "正式表达需求.h"
#include <functional>
#include <stop_token>
#include <string_view>
#include "../领域/新_语言类.h"
namespace 海中鱼巣 {
class 概念_存在类; class 概念_特征类; class 新_存在类; class 新_特征类;

using 组织角色绑定 = std::map<新组织绑定角色,新绑定指称>;
using 组织步骤绑定 = std::map<std::int64_t,新绑定指称>;
// 仅执行正式知识中已取齐的角色绑定。来源核验与领域采用仍由调用方负责。
新表达结构组织结果 按已取角色组织含义(const 新表达组织知识信息&,const 组织角色绑定&);
struct 正式强类型角色取材 final {
    新语言知识角色类别 类别;
    std::variant<新绑定指称,新类型化表达值,新原始语言材料引用,
        std::reference_wrapper<const 新关系实例树>,新疑问代词实例,新明确未知,新限域变量,新名称描述指称> 材料;
    std::vector<新含义原文范围> 原文出现组;
    稳定编码 待求单位{};
};
using 正式模板角色取材组 = std::map<std::string,正式强类型角色取材,std::less<>>;
bool 正式模板角色材料符合(const 新语言结构含义角色&, const 正式强类型角色取材&);
// 仅投影正式组合声明；不从槽字母、文面或当次内容编号推断持有者。
const 新模板局部指称* 读取单内容态度持有者(const 新语言结构概念定义&,新态度种类,bool 否定);
新语言分界调用结果<新关系实例树> 按正式态度取材(const 新_语言类&,稳定编码 场景,稳定编码 持有者,
    新态度种类,bool 否定,const 正式强类型角色取材& 内容);
class 关系处理服务;
struct 统一关系使用结果;
统一关系使用结果 绑定正式关系含义(const 新定义关系实例&,const 关系处理服务&);
enum class 统一关系状态 : std::uint8_t;
struct 正式模板绑定 final {
    std::span<const 新语言结构含义角色> 角色声明组;
    正式模板角色取材组 取材组;
    std::optional<稳定编码> 所属语言场景;
    const 关系处理服务* 关系服务 = nullptr;
    std::vector<基础联合节点快照>* 关系读据 = nullptr;
    统一关系状态* 关系结果 = nullptr;
};
std::optional<新关系实例树> 实例化表达关系实例树(const 新关系实例树&,
    const 组织角色绑定&, const 组织步骤绑定&,
    const 正式模板绑定& = {});

struct 正式含义模式视图 final {
    const 新语言表达模式信息& 模式;
    const 新关系实例树& 模板;
    std::span<const 新语言结构含义角色> 角色组;
    bool 仅子句 = false;
    bool 仅全文 = false;
    新句号闭合句组文面 句组文面 = 新句号闭合句组文面::非本类;
    bool 有界句组理解 = false;
    bool 仅因果父槽 = false;
    bool 有序比较例证 = false;
};
// 临时投影，正式归属由现有模板和先天登记读据决定。
class 关系概念类;
// 引用原网内的子句。外参类型取自所指关系，绝不以子句编号填充领域身份。
struct 正式子句说明 final {
    稳定编码 关系;
    std::int64_t 逻辑位置;
    std::string 声明类型,主体类型,角色名;
    std::optional<std::int64_t> 前件;
    std::vector<std::int64_t> 有序内容;
};
std::vector<正式子句说明> 读取正式子句说明(const 新语言结构概念定义&,const 新关系实例树&,
    const 关系概念类&,std::vector<基础联合节点快照>&);

struct 正式句式句型对应项 final {
    稳定编码 模式,关系,句型;
    std::vector<std::size_t> 有序路径;
    std::int64_t 内容编号;
    新表达用途 用途;
    std::vector<std::pair<std::int64_t,std::string>> 局部槽位;
    std::vector<std::int64_t> 限域位{};
    std::vector<std::int64_t> 明确未知位{}; // 无值且不是待求变量，不制造局部角色。
    friend bool operator==(const 正式句式句型对应项&,const 正式句式句型对应项&)=default;
};
namespace 语言取材内部 {
// 仅解释正式声明模板中一个有类型的待求位，不分配指代目标。
std::pair<统一关系状态,稳定编码> 读取声明待求类型(const 正式句式句型对应项&,
    std::string_view 局部角色,const 概念_存在类&,std::vector<基础联合节点快照>&);
}
struct 统一关系处理结果;
std::optional<新关系实例树> 形成正式关系补项回答陈述(const 新关系实例树&,const 正式句式句型对应项&,
    const 统一关系处理结果&,const 关系处理服务&,std::vector<基础联合节点快照>& 陈述读据,
    std::string_view* 未完成环节=nullptr);
struct 正式句式句型对应结果 final {
    统一关系状态 状态;
    std::vector<正式句式句型对应项> 项组;
    std::vector<基础联合节点快照> 句型读据;
};
// 组合当次陈述的子句读据，须继续经核对正式入站句型组合独立校验。
正式句式句型对应结果 投影当次组合关系(const 新关系实例树&,稳定编码 根模式,
    std::span<const 正式含义模式视图>,const std::map<稳定编码,正式句式句型对应结果>&,std::stop_token);
// 使用语言所有者随结构独读的基础句型身份和有序作用域，不从文面反推用途。
正式句式句型对应结果 读取组合句型对应(const 新语言表达模式信息&,const 新语言结构概念结果&);
正式句式句型对应结果 读取单关系句型对应(const 新语言表达模式信息&,const 新语言结构概念结果&);
正式句式句型对应结果 投影正式句式句型对应(const 正式含义模式视图&,const 关系概念类&,
    std::stop_token = {});
表达模式匹配结果 匹配正式含义模式(std::string_view, const 正式含义模式视图&,
    bool 忽略横向间隔, std::stop_token);
struct 正式含义文本候选 final {
    稳定编码 模式;
    新关系实例树 关系实例树;
    std::vector<基础联合节点快照> 关系读据;
};
struct 正式含义文本解释结果 final {
    表达模式匹配状态 状态 = 表达模式匹配状态::已完成;
    std::vector<正式含义文本候选> 候选组;
};
using 正式文本角色读取 = std::function<std::optional<正式强类型角色取材>(
    const 新语言结构含义角色&, std::optional<std::string_view>, std::span<const 新含义原文范围>)>;
class 外设消息关系读取接口;
struct 关系组合样本 final {
    稳定编码 消息,原文材料,场景,模式;
    std::vector<新表达指称> 绑定; // 下标为本候选内的局部位置，不是外参或求解方向。
    std::vector<std::vector<新含义原文范围>> 角色出现;
    std::vector<稳定编码> 子模式{};
};
struct 多例关系对齐结果 final {
    统一关系状态 状态;
    std::vector<正式句式句型对应项> 子项; // 同结构，模式、内容编号仅指首例。
    std::vector<std::string> 局部角色;
    std::vector<bool> 观察到变化;
    std::vector<关系组合样本> 样本;
    std::optional<关系组合样本> 用途来源{};
    std::vector<基础联合节点快照> 保护;
};
// 仅比较同一结构内的候选。角色提供者须按来源解析并交付保护，不能由同值推出同角色。
using 组合样本取材 = std::function<正式文本角色读取(稳定编码,std::vector<基础联合节点快照>&)>;
多例关系对齐结果 对齐接收关系组合(std::span<const 稳定编码> 消息组,稳定编码 语种,稳定编码 结构,
    const 新_语言类&,const 新_词类&,const 新_自然语言世界树类&,const 外设消息关系读取接口&,
    const 关系处理服务&,const 组合样本取材&,std::stop_token = {});

class 新_学习类;
class 新_任务类;
class 关系概念类;
struct 新世界事实服务引用;
struct 关系学习结果 final {
    统一关系状态 状态;
    稳定编码 需求{},任务{},定义{};
    std::uint64_t 记录号=0;
    std::size_t 来源数=0;
    std::int64_t 输入位=-1,输出位=-1;
};
class 复合关系学习入口 final {
public:
    // 给定与待求为本次独立读取用途指定的正式结构角色。不可由样本值推定。
    static 关系学习结果 取得可复用定义(std::span<const 稳定编码> 消息组,稳定编码 语种,稳定编码 结构,
        std::string_view 给定,std::string_view 待求,新世界事实服务引用&,const 新_自然语言世界树类&,
        const 外设消息关系读取接口&,const 关系处理服务&,const 关系概念类&,新_学习类&,新_任务类&,
        std::stop_token = {});
private:
    friend class 接收需求认知服务;
    // 两类真实来源共享复核与采用。只有接收所有者可交付本次嵌套角色的重读。
    static 关系学习结果 采用对齐(稳定编码,稳定编码,std::string_view,std::string_view,
        新世界事实服务引用&,const 关系概念类&,新_学习类&,新_任务类&,
        const std::function<多例关系对齐结果()>&,std::stop_token);
};
组合样本取材 组合专名取材(新世界事实服务引用&,稳定编码 语种);

using 正式嵌入叶候选解释 = std::function<正式含义文本解释结果(std::string_view, std::int64_t)>;
正式含义文本解释结果 解释正式关系实例树文本(std::string_view, std::span<const 正式含义模式视图>,
    const 正式文本角色读取&, std::optional<稳定编码> 语言场景,
    const 关系处理服务*, std::stop_token = {}, std::int64_t 原文起点 = 0, bool 忽略横向间隔 = false,
    const 正式嵌入叶候选解释& 解释嵌入叶 = {});

// 调用方持有已核验的全文模式及角色读据。待求类型、单位和作用域由每个实际匹配候选决定。
正式含义文本解释结果 解释正式特征取值填项(std::string_view, const 正式含义模式视图&,
    const 正式文本角色读取&, const 新_特征类&, const 关系处理服务&, std::optional<稳定编码> 语言场景,
    std::stop_token = {}, std::int64_t 原文起点 = 0, bool 忽略横向间隔 = false);

using 正式成文角色材料 = std::variant<新表达指称,新原始语言材料引用>;
using 正式文本角色成文 = std::function<std::optional<std::string>(
    const 新语言结构含义角色&, const 正式成文角色材料&)>;
struct 正式模板成文结果 final {
    表达模式匹配状态 状态;
    std::string 正文;
    std::optional<正式含义文本候选> 独立回读;
};
bool 正式含义语义等价(const 新关系实例树&, const 新关系实例树&);
using 正式共同角色绑定 = std::map<新语言知识参数角色,新绑定指称>;
正式共同角色绑定 读取正式选项共同角色(const 新关系实例树&, std::span<const std::int64_t> 选项,
    std::span<const 正式含义模式视图>, std::stop_token);
bool 正式选项语义等价(const 新关系实例树& 原问, std::int64_t 选项, const 新关系实例树& 答语);
正式模板成文结果 按正式含义模板成文并回读(const 新关系实例树&, std::span<const 正式含义模式视图>,
    const 正式文本角色成文&, const std::function<正式含义文本解释结果(std::string_view)>& 独立解释,
    std::stop_token = {});
struct 正式成文原模式 final {
    std::int64_t 内容项编号;
    稳定编码 模式;
};
正式模板成文结果 按正式含义模板成文并回读(const 新关系实例树&, std::span<const 正式含义模式视图>,
    const 正式文本角色成文&, const std::function<正式含义文本解释结果(std::string_view)>& 独立解释,
    std::stop_token, std::span<const 正式成文原模式>);

// 只读；成文参数完全不参与组织条件、取材和模板绑定。工程故障向调用者上送。
新表达结构组织结果 组织具体表达结构(const 正式表达需求&,const 新_语言类&,
    const 正式信息参数读取接口&,const 概念_存在类&,const 概念_特征类&);
struct 新认知表达组织信息 final {
    新关系实例树 关系实例树;
    稳定编码 接收消息, 认知依据, 语言;
    std::string 固定原文;
};

// 显式组织自我对同一已理解来话的表述；无正式结果时保持未决。
新语言分界调用结果<新认知表达组织信息> 组织实际认知表达(
    稳定编码 自我, const 新接收认知来源键&, const std::optional<新原始语言材料引用>&,
    const 新_语言类&, const 新_自然语言世界树类&, const 新语言分界消息读取接口&,
    const 新_特征值类&);
void 登记关系补问组织知识(新_语言类&,稳定编码 字段,稳定编码 关系);
新表达结构组织结果 组织具体表达结构(const 正式表达需求&,const 新_语言类&,
    const 正式信息参数读取结果&,const 正式信息参数读取结果&,
    const 概念_特征类&,const 新_存在类&,const 新_特征类&);
新表达结构组织结果 组织交往结构(const 正式表达需求&,const 新_语言类&);
} // namespace 海中鱼巣
