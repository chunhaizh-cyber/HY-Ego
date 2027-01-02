#pragma once
#include "语言含义网.数据.h"
#include "字段询问.数据.h"
#include "询问学习.决策.h"

#include <stop_token>
#include <atomic>
#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>
#include <variant>

#include "../核心/基础数据集.h"
#include "语言分界.数据.h"
#include "前置语言输入.数据.h"
#include "词典语言.数据.h"
#include "信息内容.数据.h"
#include "新_特征类.h"
#include "参数限定.数据.h"

namespace 海中鱼巣 {

enum class 新词典归类参数批次状态 : std::uint8_t {
    已解码 = 1, 未初始化, 信息不存在, 结构不可解码, 需补快照
};
struct 新词典归类参数批次结果 final {
    新词典归类参数批次状态 状态=新词典归类参数批次状态::未初始化;
    std::optional<正式信息参数投影> 信息;
    std::vector<基础数据::稳定码> 需补节点组;
};

class 新_词类;
class 新_特征值类;
class 概念_存在类;
class 概念_动态类;
class 概念_名称关系类;
struct 新词典归类信息概念组;
class 新_特征类;
class 新_存在类;
class 新_场景类;
class 新_自然语言世界树类;
class 新_状态类;
class 概念_特征类;

struct 新接收认知来源键;
struct 新语言含义采用请求;
struct 新语言含义采用结果;
enum class 新语言含义采用状态 : std::uint8_t;
struct 新语言需求目标投影结果;
struct 新语言行动请求投影结果;
class 新语言采用来源读取接口;

enum class 语言解释读取模式 : std::uint8_t {
    显式额度=1, 本次正式有限集完整读取=2
};

// 自然语言材料只在全局基础数据集中组织，不进入世界树。
extern 基础数据::稳定码 自然语言组织根节点;
extern 基础数据::稳定码 语言组织根节点;

struct 新可信词头来源定义 final {
    基础数据::稳定码 语言节点, 规范化合同;
    std::string 批次, 原包, 语种, 词面;
    std::vector<std::string> 记录键组;
    friend bool operator==(const 新可信词头来源定义&, const 新可信词头来源定义&) = default;
};
struct 新可信词头来源信息 final {
    基础数据::稳定码 节点;
    新可信词头来源定义 定义;
};

struct 新接收语言解释定义来源信息 final {
    基础数据::稳定码 记录节点, 解释定义节点;
    新语言前置来源信息 前置来源;
    新外设消息信息 接收消息;
    新接收语言解释内容 内容;
};

struct 新接收语言解释句段来源信息 final {
    基础数据::稳定码 记录节点, 解释定义节点, 来源场景;
    新语言前置来源信息 前置来源;
    新外设消息信息 接收消息;
    接收语言句段解释 句段;
    std::string 固定UTF8句段;
};

struct 新语言建立请求 final {
    std::string 登记键;
    std::optional<基础数据::稳定码> 创建来源节点;
};

struct 新语言信息 final {
    基础数据::稳定码 节点;
    std::string 登记键;
    std::optional<基础数据::稳定码> 创建来源节点;
    friend bool operator==(const 新语言信息&, const 新语言信息&) = default;
};

enum class 新语言建立状态 : std::uint8_t {
    已建立 = 1,
    已复用 = 2,
    输入不合法 = 3,
    依赖不存在 = 4,
    结构不一致 = 5,
    资源失败 = 6
};

enum class 新语言查询状态 : std::uint8_t {
    已找到 = 1,
    未找到 = 2,
    输入不合法 = 3,
    结构不一致 = 4,
    资源失败 = 5
};

struct 新语言建立结果 final {
    新语言建立状态 状态 = 新语言建立状态::输入不合法;
    std::optional<基础数据::稳定码> 语言节点;
};

struct 新语言查询结果 final {
    新语言查询状态 状态 = 新语言查询状态::输入不合法;
    std::optional<新语言信息> 信息;
};

struct 新语言词条匹配片段 final {
    std::optional<基础数据::稳定码> 词条节点;
    std::size_t 原文字节起点 = 0;
    std::size_t 原文字节长度 = 0;
    std::size_t 原文码点起点 = 0;
    std::size_t 原文码点数量 = 0;
    std::string 原文;
    friend bool operator==(const 新语言词条匹配片段&,
        const 新语言词条匹配片段&) = default;
};

struct 新语言词条匹配结果 final {
    新语言查询状态 状态 = 新语言查询状态::输入不合法;
    std::vector<新语言词条匹配片段> 片段组;
};

enum class 新语言知识表达目的 : std::uint8_t { 陈述 = 1, 提问 = 2, 提出需求 = 3, 招呼 = 4 };
enum class 新语言知识作用域 : std::uint8_t { 普通陈述 = 1, 提问范围 = 2, 请求范围 = 3, 需求目标范围 = 4 };
enum class 新语言知识角色种类 : std::uint8_t {
    领域对象引用 = 1, 概念引用, 特征类型引用, 准确值, 查询变量, 子含义引用
};
enum class 新语言知识角色类别 : std::uint8_t {
    存在 = 1, 存在概念, 特征概念, 正式特征类型,
    I64标量特征类型, I64标量, 查询特征值, 子含义, 十进制整数, 正式信息节点,
    // 目标栏问题（R120“Y需要什么？”）中的待求目标存在。
    查询存在, 特征实例, 动作概念 = 13
};
enum class 新语言知识角色数量 : std::uint8_t { 单项 = 1 };
// 这是7240的角色类别匹配约束；首叶不实现任意条件表达式。
struct 新语言知识角色类别约束 final {
    std::int64_t 被约束角色 = 0;
    std::vector<新语言知识角色类别> 允许类别组;
    friend bool operator==(const 新语言知识角色类别约束&,
        const 新语言知识角色类别约束&) = default;
};
struct 新语言知识角色定义 final {
    std::int64_t 局部编号 = 0;
    新语言知识角色种类 种类;
    新语言知识角色数量 数量 = 新语言知识角色数量::单项;
    std::vector<新语言知识角色类别约束> 必要约束组;
    friend bool operator==(const 新语言知识角色定义&,
        const 新语言知识角色定义&) = default;
};
enum class 新语言知识含义操作 : std::uint8_t {
    概念归类 = 1, 特征描述, 组成描述, 信息请求, 需求描述, 缺口登记, 特征区间描述, 特征方向描述, 行动请求,
    // 招呼（CONV-EXPR-TEXT §3.5）：零角色、零参数、无子含义，种类由操作区分。
    招呼发起, 招呼维持, 招呼结束,
    // 组织隶属（预置）：需求树父子等组织关系陈述；与组成描述（存在部分整体）分立，末项追加不改既有码。
    组织隶属, 特征子类型定义, 特征有序大于, 特征新增请求, 近期完成上升描述, 任务用途描述, 任务当前等待描述, 未分解具名特征声明, 身份自述
};
enum class 新语言知识确认范围 : std::uint8_t { 主张成立与否 = 1, 填项内容 = 2 };
enum class 新语言知识参数角色 : std::uint8_t {
    主体 = 1, 归类概念, 特征类型, 特征值, 整体, 部分, 受询者, 询求者, 下界, 上界, 目标内容, 被询内容, 受请求者,
    // 最小需求句式“Y要X”（需求描述直接带目标存在，不带目标子含义）与目标栏问题的待求目标存在。
    目标存在,
    // 组织隶属：上级/下级（如父需求/子需求目标存在投影）；末项追加不改既有码。
    上级, 下级, 适用对象, 参照对象, 前值, 后值,
    需求主体, // 任务用途摘要的静态接收投影，区别于任务主体和受请求者。
    动作概念 = 22, 授课定义, 对应示范
};
enum class 新语言知识特征值分支 : std::uint8_t { 准确值 = 1, 概念条件 };
struct 新语言知识角色参数 final {
    新语言知识参数角色 参数;
    std::int64_t 规则角色 = 0;
    friend bool operator==(const 新语言知识角色参数&,
        const 新语言知识角色参数&) = default;
};
struct 新语言知识被询含义 final {
    std::int64_t 局部编号 = 1;
    新语言知识含义操作 操作 = 新语言知识含义操作::概念归类;
    新语言知识作用域 作用域 = 新语言知识作用域::提问范围;
    std::vector<新语言知识角色参数> 参数组;
    std::optional<新语言知识特征值分支> 特征值分支;
    friend bool operator==(const 新语言知识被询含义&,
        const 新语言知识被询含义&) = default;
};
struct 新语言知识含义项 final {
    std::int64_t 局部编号 = 0;
    新语言知识含义操作 操作;
    新语言知识作用域 作用域 = 新语言知识作用域::普通陈述;
    std::vector<新语言知识角色参数> 参数组;
    std::optional<新语言知识特征值分支> 特征值分支;
    std::optional<新语言知识被询含义> 被询含义;
    std::optional<新语言知识确认范围> 确认范围;
    friend bool operator==(const 新语言知识含义项&,
        const 新语言知识含义项&) = default;
};
enum class 新语言知识特征方向 : std::uint8_t { 增加=1, 减少=2 };
enum class 新语言子含义用途 : std::uint8_t { 需求目标=1, 被询内容=2, 期望目标=3, 服务需求=4 };
struct 新语言局部角色引用 final {
    std::int64_t 含义编号=0, 角色编号=0;
    friend bool operator==(const 新语言局部角色引用&,const 新语言局部角色引用&)=default;
};
struct 新语言子含义映射 final {
    新语言局部角色引用 来源,目标;
    friend bool operator==(const 新语言子含义映射&,const 新语言子含义映射&)=default;
};
struct 新语言子含义边 final {
    std::int64_t 本节点角色编号=0,子含义编号=0;
    新语言子含义用途 用途=新语言子含义用途::需求目标;
    std::vector<新语言子含义映射> 显式映射组;
    friend bool operator==(const 新语言子含义边&,const 新语言子含义边&)=default;
};
struct 新语言图含义节点 final {
    std::int64_t 局部编号=0;
    新语言知识含义操作 操作=新语言知识含义操作::概念归类;
    新语言知识作用域 作用域=新语言知识作用域::普通陈述;
    std::vector<新语言知识角色定义> 角色组;
    std::vector<新语言知识角色参数> 参数组;
    std::optional<新语言知识特征值分支> 特征值分支;
    std::optional<新语言知识确认范围> 确认范围;
    std::optional<新语言知识特征方向> 方向;
    std::vector<新语言子含义边> 子含义组;
    friend bool operator==(const 新语言图含义节点&,const 新语言图含义节点&)=default;
};
struct 新语言知识含义图 final {
    std::int64_t 根含义编号=0;
    std::vector<新语言图含义节点> 节点组;
    friend bool operator==(const 新语言知识含义图&,const 新语言知识含义图&)=default;
};
struct 新语言知识目标描述 final {
    新语言知识表达目的 目的 = 新语言知识表达目的::陈述;
    std::vector<新语言知识角色定义> 角色组;
    std::vector<新语言知识含义项> 含义组;
    std::vector<新语言知识角色类别约束> 适用条件组;
    std::optional<新语言知识含义图> 含义图;
    friend bool operator==(const 新语言知识目标描述&,
        const 新语言知识目标描述&) = default;
};
enum class 新语言知识表达方式 : std::uint8_t {
    名称表达 = 1, 明确对象描述, 类型化字面值, 已消解指代, 带概念指代, 查询变量词面
};
struct 新语言知识固定词项 final {
    基础数据::稳定码 词条节点;
    friend bool operator==(const 新语言知识固定词项&,
        const 新语言知识固定词项&) = default;
};
struct 新语言知识角色表达项 final {
    std::int64_t 规则角色 = 0;
    新语言知识表达方式 方式;
    std::optional<基础数据::稳定码> 指代概念节点;
    friend bool operator==(const 新语言知识角色表达项&,
        const 新语言知识角色表达项&) = default;
};
struct 新语言知识子规则映射 final {
    std::int64_t 外层角色编号 = 0;
    std::int64_t 子规则角色编号 = 0;
    friend bool operator==(const 新语言知识子规则映射&,
        const 新语言知识子规则映射&) = default;
};
struct 新语言知识子规则项 final {
    基础数据::稳定码 子知识节点;
    std::vector<新语言知识子规则映射> 映射组;
    friend bool operator==(const 新语言知识子规则项&,
        const 新语言知识子规则项&) = default;
};
struct 新语言知识图角色表达项 final {
    新语言局部角色引用 角色;
    新语言知识表达方式 方式=新语言知识表达方式::名称表达;
    std::optional<基础数据::稳定码> 指代概念节点, 指代名称关系节点;
    std::optional<基础数据::稳定码> 概念前词条节点, 概念后词条节点, 查询词条节点;
    friend bool operator==(const 新语言知识图角色表达项&,const 新语言知识图角色表达项&)=default;
};
struct 新语言知识图子规则项 final {
    新语言局部角色引用 子角色;
    std::vector<基础数据::稳定码> 允许子知识组;
    std::vector<新语言子含义映射> 映射组;
    friend bool operator==(const 新语言知识图子规则项&,const 新语言知识图子规则项&)=default;
};
using 新语言知识结构项载荷 = std::variant<新语言知识固定词项,
    新语言知识角色表达项, 新语言知识子规则项,新语言知识图角色表达项,新语言知识图子规则项>;
struct 新语言知识结构项 final {
    std::int64_t 局部编号 = 0;
    新语言知识结构项载荷 载荷;
    friend bool operator==(const 新语言知识结构项&,
        const 新语言知识结构项&) = default;
};
enum class 新语言知识结构类别 : std::uint8_t { 基础表达 = 1, 缺口声明 = 2 };
struct 新语言知识描述结构 final {
    新语言知识结构类别 类别 = 新语言知识结构类别::基础表达;
    基础数据::稳定码 语言节点;
    std::vector<新语言知识结构项> 有序项组;
    friend bool operator==(const 新语言知识描述结构&,
        const 新语言知识描述结构&) = default;
};
struct 新语言知识定义 final {
    新语言知识目标描述 目标;
    新语言知识描述结构 结构;
    friend bool operator==(const 新语言知识定义&, const 新语言知识定义&) = default;
};

enum class 新语言知识来源种类 : std::uint8_t { 经确认先天定义 = 1 };
struct 新语言知识来源请求 final {
    新语言知识来源种类 种类 = 新语言知识来源种类::经确认先天定义;
    基础数据::稳定码 语言节点;
    std::string 固定原文;
};
struct 新语言知识来源信息 final {
    基础数据::稳定码 节点;
    新语言知识来源种类 种类;
    基础数据::稳定码 语言节点;
    std::string 固定原文;
};
enum class 新语言知识来源保护状态 : std::uint8_t {
    已读取=1, 来源不存在, 尚未初始化, 输入拒绝, 前提已变化, 资源失败
};
struct 新语言知识来源保护结果 final {
    新语言知识来源保护状态 状态 = 新语言知识来源保护状态::输入拒绝;
    std::optional<新语言知识来源信息> 信息;
    std::optional<新语言信息> 语言信息;
    std::vector<基础联合节点快照> 完整保护;
};
struct 新语言知识来源绑定 final {
    基础数据::稳定码 来源节点;
    std::int64_t 起始标量 = 0, 结束标量 = 0;
    friend bool operator==(const 新语言知识来源绑定&,
        const 新语言知识来源绑定&) = default;
};
struct 新语言知识信息 final {
    基础数据::稳定码 节点, 目标节点, 结构节点;
    新语言知识定义 定义;
    std::vector<新语言知识来源绑定> 来源组;
};
enum class 新语言知识状态 : std::uint8_t {
    已完成 = 1, 未找到, 输入拒绝, 尚未初始化, 未支持,
    引用不可读, 读取漂移, 内部不一致, 工程未完成, 额度不足
};
struct 新语言计量单位名称结果 final {
    新语言知识状态 状态 = 新语言知识状态::输入拒绝;
    std::optional<基础数据::稳定码> 匹配节点;
    std::vector<基础数据::稳定码> 候选;
};
struct 新语言显式带单位I64 final {
    std::int64_t 值;
    基础数据::稳定码 单位;
    基础数据::稳定码 词条;
    std::vector<基础联合节点快照> 保护;
};
enum class 新语言知识发布种类 : std::uint8_t { 已建立 = 1, 已复用 };
enum class 新语言知识发布阶段 : std::uint8_t { 前置, 定义发布, 来源补充, 完整读回, 完成 };
struct 新语言知识来源结果 final {
    新语言知识状态 状态 = 新语言知识状态::输入拒绝;
    std::optional<新语言知识发布种类> 发布种类;
    std::optional<新语言知识来源信息> 信息;
};
struct 新语言知识结果 final {
    新语言知识状态 状态 = 新语言知识状态::输入拒绝;
    新语言知识发布阶段 阶段 = 新语言知识发布阶段::前置;
    std::optional<新语言知识发布种类> 发布种类;
    std::optional<基础数据::稳定码> 已发生定义身份;
    std::optional<新语言知识信息> 信息;
    std::string 诊断说明;
};
struct 新语言知识候选列表结果 final {
    新语言知识状态 状态 = 新语言知识状态::输入拒绝;
    std::vector<新语言知识信息> 信息组;
};

enum class 新语言知识缺口编号 : std::uint8_t {
    G01析取与选择 = 1, G02认识模态, G03规范模态, G04通用时间与体,
    G05一般事件参与和语态, G06一般目的与意图, G07焦点排他与预设,
    G08程度结果趋向补语, G09独立感叹与语气, G10一般关系从句与名词化,
    G11模糊数量与程度, G12让步与同步, G13话题与证据来源, G14反问与省略续问
};
struct 新语言知识缺口定义 final {
    新语言知识缺口编号 编号 = 新语言知识缺口编号::G01析取与选择;
    std::string 标签;
    std::vector<std::string> 提示词面组;
    friend bool operator==(const 新语言知识缺口定义&,
        const 新语言知识缺口定义&) = default;
};
struct 新语言知识缺口信息 final {
    基础数据::稳定码 节点;
    基础数据::稳定码 语言节点;
    新语言知识缺口定义 定义;
    std::string 种子版本;
};
struct 新语言知识缺口结果 final {
    新语言知识状态 状态 = 新语言知识状态::输入拒绝;
    std::optional<新语言知识发布种类> 发布种类;
    std::optional<新语言知识缺口信息> 信息;
};
struct 新语言知识缺口列表结果 final {
    新语言知识状态 状态 = 新语言知识状态::输入拒绝;
    std::vector<新语言知识缺口信息> 信息组;
};


// —— 结构概念 / 表达模式 / 语法 / 语言结构对应表 DTO（按现有 新语言知识* 风格提案）——
enum class 新语言结构目的细目 : std::uint8_t {
    无语句目的 = 0, 陈述 = 1, 填项问, 是非问, 指令, 选择问
};
namespace 语言结构内部 {
inline std::optional<新表达用途> 单关系用途(新语言结构目的细目 目的) {
    using D=新语言结构目的细目;
    switch (目的) {
    case D::陈述: return 新表达用途::陈述;
    case D::填项问: case D::是非问: return 新表达用途::疑问;
    case D::指令: return 新表达用途::祈使;
    default: return {};
    }
}
}
enum class 新语言结构信息种类 : std::uint8_t {
    特征值 = 1, 需求, 任务, 方法, 归类, 上下位, 拥有,
    否定归类, 否定特征有无, 否定特征值, 请求执行方法, 特征区间, 特征方向, 行动请求,
    同一指认, 认知态度, 复合含义, 动作陈述 = 18, 局部特征短语 = 19, 局部参数短语 = 20
};
enum class 新语言语法种类 : std::uint8_t { 语序 = 1, 形态, 一致 };
enum class 新语言结构对应状态 : std::uint8_t { 已登记 = 1, 缺口, 已替代 };
enum class 新语言结构来源种类 : std::uint8_t { 种子 = 1, 规则派生, 交互纠正 };
enum class 新语言表达组成种类 : std::uint8_t { 固定词面 = 1, 模式槽位, 词条约束槽位 = 3 };

struct 新语言结构含义角色 final {
    std::string 局部编号; // E1 / FT1 / H1 / M1 …；本结构概念内固定
    新语言知识角色种类 种类 = 新语言知识角色种类::领域对象引用;
    新语言知识参数角色 参数角色 = 新语言知识参数角色::主体;
    std::vector<新语言知识角色类别> 允许类别组;
    bool 可选 = false;
    // 子句所说明的正式外参。内容位置不充当该外参的领域身份。
    std::optional<std::pair<基础数据::稳定码,std::int64_t>> 说明外参{};
    friend bool operator==(const 新语言结构含义角色&,
        const 新语言结构含义角色&) = default;
};
// 一个子项占一个语义位置。局部角色可跨项重复使用；关系参数按正式外参逻辑位置排列。
struct 新句型子项 final {
    std::string 基元;
    std::vector<std::string> 局部组;
    基础数据::稳定码 关系{};
    std::optional<新内容算子种类> 外层;
    std::optional<新表达方向> 方向;
    friend bool operator==(const 新句型子项&,const 新句型子项&)=default;
};

struct 新语言结构概念定义 final {
    std::string 种子标识; // 如 SC-特征值-陈述；非词条
    新语言结构信息种类 种类 = 新语言结构信息种类::特征值;
    新语言结构目的细目 细目 = 新语言结构目的细目::陈述;
    std::optional<新语言知识含义操作> 操作;
    std::vector<新语言结构含义角色> 含义角色组;
    新语言结构来源种类 来源 = 新语言结构来源种类::种子;
    // 关系与组合只在调用期展开。定义中的工作网须与正式依据一致，不独立保存。
    std::optional<新关系实例树> 句型展开;
    // 句型节点直接拥有子项、作用域和位置。无子项的直接关系使用正式外参。
    新内容算子种类 算子{};
    std::optional<新量化方式> 量化;
    std::optional<新篇章组合种类> 篇章;
    std::vector<std::string> 根角色;
    std::vector<新句型子项> 子项组;
    // 单个基元的外到内作用域。内容引用仅在展开时按次序生成。
    std::vector<新内容算子> 作用域;
    // 固定类型和带类型的常量分别指向正式概念；有序选项共享同一组参数。
    基础数据::稳定码 固定特征类型{}, 常量类型{};
    std::vector<std::int64_t> 常量组;
    std::string 常量角色;
    std::map<std::string,std::string> 角色映射名; // 局部编号 → 语义角色，按声明次序展开
    bool 选项展开() const noexcept { return 算子==新内容算子种类::态度 && (!常量组.empty() || 固定特征类型 != 基础数据::稳定码{}); }
    bool 一元() const noexcept { return !篇章 && 算子==新内容算子种类{}; }
    bool 有句型子项() const noexcept { return !子项组.empty() || !一元(); }
    std::optional<参数限定定义> 参数限定{};
    bool 为局部短语() const noexcept {
        return 种类==新语言结构信息种类::局部特征短语 || 种类==新语言结构信息种类::局部参数短语;
    }
    bool 展开句型();
    friend bool operator==(const 新语言结构概念定义&,
        const 新语言结构概念定义&) = default;
};
struct 新语言结构概念信息 final {
    基础数据::稳定码 节点;
    新语言结构概念定义 定义;
    std::string 种子版本;
    // 来自本次正式关系读取，随完整保护使用，不另写一份句型定义。
    基础数据::稳定码 基础句型{};
    std::vector<基础数据::稳定码> 子句型组; // 按组合语义位置，非关系项无句型。
};
struct 新语言结构概念结果 final {
    新语言知识状态 状态 = 新语言知识状态::输入拒绝;
    std::optional<新语言知识发布种类> 发布种类;
    std::optional<新语言结构概念信息> 信息;
    std::vector<基础数据::稳定码> 受阻节点组;
    std::vector<基础联合节点快照> 完整保护;
};
struct 新语言结构概念列表结果 final {
    新语言知识状态 状态 = 新语言知识状态::输入拒绝;
    std::vector<新语言结构概念信息> 信息组;
    std::vector<基础数据::稳定码> 受阻节点组;
};

struct 新表达槽配对边界 final {
    std::string 左, 右;
    friend bool operator==(const 新表达槽配对边界&, const 新表达槽配对边界&) = default;
};
struct 新语言表达模式槽位 final {
    std::string 字母; // 本模式局部；登记后本模式内固定
    bool 可选 = false;
    std::optional<新表达槽配对边界> 配对边界;
    friend bool operator==(const 新语言表达模式槽位&,
        const 新语言表达模式槽位&) = default;
};
struct 新语言表达组成项 final {
    新语言表达组成种类 种类 = 新语言表达组成种类::固定词面;
    std::string 词面; // 固定虚词词面；发布时解析为词条引用
    std::string 槽位字母;
    friend bool operator==(const 新语言表达组成项&,
        const 新语言表达组成项&) = default;
};
struct 新语言槽位含义映射 final {
    std::string 槽位字母;
    std::string 含义角色局部编号;
    friend bool operator==(const 新语言槽位含义映射&,
        const 新语言槽位含义映射&) = default;
};
struct 新语言模式知识角色映射 final {
    std::string 含义角色局部编号;
    std::int64_t 知识图根角色编号=0;
    std::optional<std::int64_t> 知识图含义编号;
    friend bool operator==(const 新语言模式知识角色映射&,const 新语言模式知识角色映射&)=default;
};
struct 新特征短语槽约束 final {
    std::string 局部角色;
    基础数据::稳定码 描述模式;
    friend bool operator==(const 新特征短语槽约束&, const 新特征短语槽约束&) = default;
};
struct 新语言表达模式定义 final {
    std::string 模式标识; // 如 SC-特征值-陈述.整数 / 请用M
    std::vector<新语言表达模式槽位> 槽位表;
    std::vector<新语言表达组成项> 组成项组;
    std::vector<新语言槽位含义映射> 映射组;
    std::vector<std::string> 适用语法编号组; // H-ORD-02 等；重建对应表时解析
    // 待审：修饰槽首批 = 紧急度(尽快/马上) + 期限(在T之前)；无值则省略。
    std::vector<std::string> 修饰槽标识组;
    std::optional<基础数据::稳定码> 实现知识节点;
    std::vector<新语言模式知识角色映射> 知识角色映射组;
    std::vector<新特征短语槽约束> 短语约束组;
    friend bool operator==(const 新语言表达模式定义&,
        const 新语言表达模式定义&) = default;
};
struct 新语法角色出现数约束 final {
    std::string 局部角色;
    std::int64_t 最少{}, 最多{};
    friend bool operator==(const 新语法角色出现数约束&, const 新语法角色出现数约束&) = default;
};
struct 新语法子项根算子约束 final {
    std::string 子项角色;
    新内容算子种类 根算子;
    friend bool operator==(const 新语法子项根算子约束&, const 新语法子项根算子约束&) = default;
};
enum class 新语法条件分支 : std::uint8_t { 前件 = 1, 后件 = 2 };
enum class 新语法端点角色 : std::uint8_t { 静态主体 = 1 };
struct 新语法子项角色端点 final {
    std::string 子项角色;
    新语法条件分支 分支;
    新语法端点角色 角色;
    friend bool operator==(const 新语法子项角色端点&, const 新语法子项角色端点&) = default;
};
struct 新语法子项角色引用相同约束 final {
    新语法子项角色端点 左, 右;
    friend bool operator==(const 新语法子项角色引用相同约束&, const 新语法子项角色引用相同约束&) = default;
};
struct 新语法子项模式约束 final {
    std::string 子项角色;
    基础数据::稳定码 子句模式;
    friend bool operator==(const 新语法子项模式约束&, const 新语法子项模式约束&) = default;
};
struct 新语法角色先后约束 final {
    std::string 前角色, 后角色;
    friend bool operator==(const 新语法角色先后约束&, const 新语法角色先后约束&) = default;
};
using 新语言可执行语法约束 = std::variant<新语法角色出现数约束,
    新语法子项根算子约束, 新语法子项角色引用相同约束, 新语法子项模式约束, 新语法角色先后约束>;

enum class 新语法子项条件判定 { 成立, 不成立, 未知, 技术失败 };
struct 新语法子项绑定 final {
    std::string_view 子项角色;
    const 新关系实例树& 关系实例树;
    std::int64_t 根编号;
    std::optional<基础数据::稳定码> 实际子模式{};
};
新语法子项条件判定 判定正式语法子项条件(
    std::span<const 新语言可执行语法约束>, std::span<const 新语法子项绑定>);

struct 新语言表达模式信息 final {
    基础数据::稳定码 节点;
    基础数据::稳定码 语言节点;
    基础数据::稳定码 结构概念节点;
    新语言表达模式定义 定义;
    std::string 种子版本;
    std::vector<基础数据::稳定码> 固定词条节点组; // 按固定词面和词条约束槽位的出现顺序
    std::vector<新语言可执行语法约束> 可执行语法;
};
using 表达槽取材 = std::map<std::string,std::string_view,std::less<>>;
enum class 表达模式匹配状态 { 已完成, 停止, 额度不足, 输入不合法, 语法未支持, 含义未支持, 前提变化 };
struct 表达槽出现 final {
    std::size_t 模式项;
    std::size_t 字节起点, 字节长度;
};
struct 表达模式候选 final {
    表达槽取材 材料;
    std::vector<表达槽出现> 出现组;
};
struct 表达模式匹配结果 final {
    表达模式匹配状态 状态 = 表达模式匹配状态::已完成;
    std::vector<表达模式候选> 候选组;
};
// 只加载已核验的正式模式。槽值引用本次输入，其生命周期由调用者持有。
表达模式匹配结果 匹配正式表达模式(std::string_view, const 新语言表达模式信息&,
    bool 忽略横向间隔 = false, std::stop_token = {});
// 只读观察：同一正式文面中一个必需局部角色空缺，空出现保留定位。
表达模式匹配结果 匹配正式表达缺项(std::string_view, const 新语言表达模式信息&,
    std::span<const 新语言结构含义角色>, bool 忽略横向间隔, std::stop_token);
std::optional<std::string> 按正式表达模式成文(const 新语言表达模式信息&, const 表达槽取材&);
std::optional<表达槽取材> 绑定正式模式局部角色(const 新语言表达模式定义&, const 表达槽取材&);

std::string_view 去横向间隔(std::string_view);
bool 有子项语法条件(const 新语言表达模式信息&);
// 含义成文调用方先核验子项语法条件，此处只成文并交槽位字节范围。
std::optional<std::string> 成文正式模式文面(const 新语言表达模式信息&, const 表达槽取材&,
    std::vector<表达槽出现>* 实际出现 = nullptr);

enum class 新句号闭合句组文面 : std::uint8_t { 非本类, 全文, 子项 };
新句号闭合句组文面 识别正式句号闭合句组(
    const 新语言表达模式信息&, const 新语言结构概念定义&);
// 借用原网或根中的关系项，纯形状读取。
const 新关系出现* 读取单叶关系陈述(const 新关系实例树&, const 新关系出现&);
// 外参只描述名称，不赋予任何领域引用或求值资格。
bool 是纯名称关系陈述(const 新关系出现&);
std::optional<bool> 读取双槽陈述是否嵌入(const 新语言表达模式定义&);
std::optional<bool> 读取受约束文本顺序是否嵌入(
    const 新语言表达模式信息&, const 新语言结构概念定义&);
std::optional<std::vector<bool>> 读取原文引号外侧(std::span<const std::uint32_t> 标量);
std::optional<std::vector<新含义原文范围>> 读取外层句号范围(
    const std::string& 正文, std::int64_t 原文起点);
struct 新语言表达模式结果 final {
    新语言知识状态 状态 = 新语言知识状态::输入拒绝;
    std::optional<新语言知识发布种类> 发布种类;
    std::optional<新语言表达模式信息> 信息;
    std::vector<基础数据::稳定码> 受阻节点组;
    std::vector<基础联合节点快照> 完整保护;
};
struct 新语言表达模式列表结果 final {
    新语言知识状态 状态 = 新语言知识状态::输入拒绝;
    std::vector<新语言表达模式信息> 信息组;
    std::vector<基础数据::稳定码> 受阻节点组;
    std::vector<新语言表达模式信息> 局部短语组;
};

struct 新语言语法规则定义 final {
    std::string 编号; // H-ORD-01
    新语言语法种类 种类 = 新语言语法种类::语序;
    std::string 条件;
    std::string 结果文本;
    std::optional<新语法角色出现数约束> 角色出现数;
    std::optional<新语法子项根算子约束> 子项根算子;
    std::optional<新语法子项角色引用相同约束> 子项角色引用相同;
    std::optional<基础数据::稳定码> 依据语法规则;
    std::optional<新语法子项模式约束> 子项模式{};
    std::optional<新语法角色先后约束> 角色先后{};
    friend bool operator==(const 新语言语法规则定义&,
        const 新语言语法规则定义&) = default;
};
struct 新语言语法规则信息 final {
    基础数据::稳定码 节点;
    基础数据::稳定码 语言节点;
    新语言语法规则定义 定义;
    std::string 种子版本;
    新语言结构来源种类 来源 = 新语言结构来源种类::种子;
};
struct 新语言语法规则结果 final {
    新语言知识状态 状态 = 新语言知识状态::输入拒绝;
    std::optional<新语言知识发布种类> 发布种类;
    std::optional<新语言语法规则信息> 信息;
};
struct 新语言语法规则列表结果 final {
    新语言知识状态 状态 = 新语言知识状态::输入拒绝;
    std::vector<新语言语法规则信息> 信息组;
    std::vector<基础联合节点快照> 完整保护;
};

struct 新语言量词搭配信息 final {
    基础数据::稳定码 节点;
    基础数据::稳定码 语言节点;
    std::string 量词词面;
    bool 是回退默认 = false;
    std::string 种子版本;
};
struct 新语言量词搭配结果 final {
    新语言知识状态 状态 = 新语言知识状态::输入拒绝;
    std::optional<新语言知识发布种类> 发布种类;
    std::optional<新语言量词搭配信息> 信息;
};
struct 新语言量词搭配列表结果 final {
    新语言知识状态 状态 = 新语言知识状态::输入拒绝;
    std::vector<新语言量词搭配信息> 信息组;
};
struct 新语言量词缺口信息 final {
    基础数据::稳定码 节点;
    基础数据::稳定码 语言节点;
    std::string 量词词面;
    std::string 样例原文;
    std::string 种子版本;
};
struct 新语言量词缺口结果 final {
    新语言知识状态 状态 = 新语言知识状态::输入拒绝;
    std::optional<新语言知识发布种类> 发布种类;
    std::optional<新语言量词缺口信息> 信息;
};
struct 新语言量词缺口列表结果 final {
    新语言知识状态 状态 = 新语言知识状态::输入拒绝;
    std::vector<新语言量词缺口信息> 信息组;
};

struct 新语言结构对应行 final {
    基础数据::稳定码 节点;
    基础数据::稳定码 语言节点;
    std::optional<基础数据::稳定码> 结构概念节点;
    std::optional<基础数据::稳定码> 表达模式节点;
    新语言结构信息种类 种类 = 新语言结构信息种类::特征值;
    新语言结构目的细目 细目 = 新语言结构目的细目::陈述;
    std::vector<基础数据::稳定码> 语法规则节点组;
    新语言结构对应状态 状态 = 新语言结构对应状态::已登记;
    新语言结构来源种类 来源 = 新语言结构来源种类::种子;
    std::string 种子版本;
    std::string 结构概念种子标识;
    std::string 模式标识;
    std::optional<基础数据::稳定码> 实现知识节点;
};
struct 新语言结构对应列表结果 final {
    新语言知识状态 状态 = 新语言知识状态::输入拒绝;
    std::vector<新语言结构对应行> 信息组;
    std::vector<基础数据::稳定码> 受阻节点组;
};
struct 新语言结构模式声明 final {
    std::string 结构概念种子标识;
    新语言表达模式定义 定义;
    std::optional<std::string> 实现知识来源标签;
    friend bool operator==(const 新语言结构模式声明&, const 新语言结构模式声明&) = default;
};
struct 新语言结构量词声明 final {
    std::string 词面;
    bool 是回退默认 = false;
    friend bool operator==(const 新语言结构量词声明&, const 新语言结构量词声明&) = default;
};
struct 新语言结构缺口声明 final {
    新语言结构信息种类 种类;
    新语言结构目的细目 细目;
    friend bool operator==(const 新语言结构缺口声明&, const 新语言结构缺口声明&) = default;
};
struct 新语言结构定义集声明 final {
    std::string 种子版本;
    std::vector<新语言结构概念定义> 概念组;
    std::vector<新语言结构模式声明> 模式组;
    std::vector<新语言语法规则定义> 语法组;
    std::vector<新语言结构量词声明> 量词组;
    std::vector<新语言结构缺口声明> 缺口组;
    friend bool operator==(const 新语言结构定义集声明&, const 新语言结构定义集声明&) = default;
};
struct 新语言结构定义集信息 final {
    基础数据::稳定码 节点, 语言节点, 原种子来源节点;
    新语言结构定义集声明 声明;
    std::vector<新语言结构概念信息> 概念组;
    std::vector<新语言表达模式信息> 模式组;
    std::vector<新语言语法规则信息> 语法组;
    std::vector<新语言量词搭配信息> 量词组;
};
struct 新语言结构采用引用 final {
    基础数据::稳定码 定义集节点, 对应视图节点;
    friend bool operator==(const 新语言结构采用引用&, const 新语言结构采用引用&) = default;
};
struct 新语言结构覆盖查询 final {
    基础数据::稳定码 语言节点; // 明确的本语言采用范围
    std::optional<新语言结构信息种类> 种类过滤;
    std::optional<新语言结构目的细目> 细目过滤;
};

// ASK-READ-SCENE v0.4 §3.3：接收来源场景中保存的场景信息（值陈述或招呼）。
// 只记录对方说了什么；不判断它回答了哪个问题（不做问答匹配），也不建立需求。
// R121（7240 §5.4“需求信息节点”）：需求陈述/请求达成形成的需求信息——说话者、需求主体（主体存在）、
// 目标存在、目标特征类型（特征类型），话中带出的值或方向（值种类及载荷，可无），出现时刻；同一来源消息只一个节点。
enum class 新接收场景信息种类 : std::uint8_t { 值陈述=1, 招呼, 需求信息, 明确整数短答 };
struct 新明确回复传输定位 final {
    基础数据::稳定码 关联问题, 输出消息, 实际发送;
    friend bool operator==(const 新明确回复传输定位&,const 新明确回复传输定位&)=default;
};
enum class 新值陈述值种类 : std::uint8_t { 准确整数=1, 整数闭区间, 变化方向, 特征概念条件, 待求 };
struct 新接收场景信息 final {
    新接收场景信息种类 种类=新接收场景信息种类::值陈述;
    // 来源场景＝接收来源场景（语言世界）；交互场景＝消息所在外设对话场景。
    基础数据::稳定码 来源消息{}, 来源场景{}, 交互场景{}, 说话者{};
    // 主体：已绑定存在，或待定（只有指称概念，或两者皆空）。
    std::optional<基础数据::稳定码> 主体存在, 主体概念, 特征类型;
    std::optional<新值陈述值种类> 值种类;
    std::optional<std::string> 准确整数, 区间下界, 区间上界;
    std::optional<基础数据::稳定码> 单位, 特征概念;
    std::optional<新语言知识特征方向> 方向;
    std::optional<新语言知识含义操作> 招呼操作;
    // 仅需求信息：目标存在（已绑定存在）。需求信息的需求主体（主体存在）、目标存在、目标特征类型（特征类型）
    // 能确定的记、不能确定的记未知（空），R121。
    std::optional<基础数据::稳定码> 目标存在;
    // 原文范围为码点区间；时刻为来源消息正式记录时间（UTC纳秒）。
    std::int64_t 原文起点=0, 原文终点=0, 时刻=0;
    std::optional<新明确回复传输定位> 回复传输{};
    friend bool operator==(const 新接收场景信息&,const 新接收场景信息&)=default;
};
enum class 新接收场景信息保存状态 : std::uint8_t { 已保存=1, 精确重复, 来源冲突, 前提已变化, 输入拒绝, 资源失败 };
struct 新接收场景信息保存结果 final {
    新接收场景信息保存状态 状态=新接收场景信息保存状态::前提已变化;
    std::optional<基础数据::稳定码> 陈述节点;
};
struct 新说话者调整需求依据 final {
    基础数据::稳定码 内部交互场景, 原消息角色事实, 解释定义, 目标特征概念;
    friend bool operator==(const 新说话者调整需求依据&, const 新说话者调整需求依据&) = default;
};
struct 新值陈述信息 final {
    基础数据::稳定码 陈述节点{};
    新接收场景信息 内容;
    std::optional<新说话者调整需求依据> 说话者调整需求{};
    std::optional<基础数据::稳定码> 期望值答复{};
};

// ASK-READ-SCENE v0.5 §3.2：自我写入的语言信息——自我把找到的值写入自然语言世界，来源标明为自我。
// 写入来源是本次写入的唯一身份（每个写入来源至多一条）；来源场景由自然语言世界按写入来源建立。
struct 新自我写入语言信息 final {
    基础数据::稳定码 写入来源{}, 来源场景{}, 自我{}, 主体存在{}, 特征类型{};
    新值陈述值种类 值种类=新值陈述值种类::准确整数;
    std::optional<std::string> 准确整数, 区间下界, 区间上界;
    std::optional<基础数据::稳定码> 单位, 特征概念;
    std::optional<新语言知识特征方向> 方向;
    std::int64_t 时刻=0; // UTC纳秒
    friend bool operator==(const 新自我写入语言信息&,const 新自我写入语言信息&)=default;
};
struct 新自我写入信息保存结果 final {
    新接收场景信息保存状态 状态=新接收场景信息保存状态::前提已变化;
    std::optional<基础数据::稳定码> 信息节点;
};

// ASK-READ-SCENE v0.5 §3.2：出站问句在出站来源语言场景中建立的“问题”，带被问结构；“答案”初无值。
// 每个出站来源至多一个问题；问题须对应该场景已留档的出站具体表达。
// R120/R121（7240 §5.5第1、3项）：载荷栏问题按值陈述比对；目标栏问题（被问栏＝需求本身）按需求信息比对。
enum class 新问题被问种类 : std::uint8_t { 载荷栏=1, 目标栏, 原文分界=3, 场景期望值, 整条需求确认 };
struct 新语言原文分界被询目标 final {
    基础数据::稳定码 范围{}, 特征类型{}, 外设场景{}, 外设窗口{};
    std::string 公开会话, 对话框;
    friend bool operator==(const 新语言原文分界被询目标&,const 新语言原文分界被询目标&)=default;
};
struct 新问题整数短答规格 final {
    基础数据::稳定码 被问字段, 单位;
    friend bool operator==(const 新问题整数短答规格&,const 新问题整数短答规格&)=default;
};
struct 新语言问题定义 final {
    // 交互者：提问时该交互中的交互者（受话者）；主体待定的值陈述按说话者是否为该交互者比对。
    基础数据::稳定码 出站来源场景{}, 出站来源{}, 交互场景{}, 交互者{}, 被认知需求{}, 主体{}, 被问栏{};
    std::int64_t 提问时刻=0; // UTC纳秒；答案须严格晚于此时刻
    新问题被问种类 被问种类=新问题被问种类::载荷栏;
    std::optional<新语言原文分界被询目标> 分界目标;
    std::optional<新问题整数短答规格> 整数短答规格{};
    std::optional<基础数据::稳定码> 场景需求{};
    friend bool operator==(const 新语言问题定义&,const 新语言问题定义&)=default;
};
enum class 新正式所求项角色 : std::uint8_t { 特征载荷 = 1, 目标存在, 场景期望值, 整条需求确认 };
struct 新正式提问所求项 final {
    std::int64_t 询问内容编号, 被询内容编号, 待求编号;
    基础数据::稳定码 待求类型概念, 询问者, 受询者;
    新正式所求项角色 所求角色;
    std::optional<基础数据::稳定码> 被询特征类型;
    std::optional<基础数据::稳定码> 整条需求主体{};
};
struct 新正式发送原提问信息 final {
    基础数据::稳定码 发送M, 外设场景, 外设窗口, 对应O;
    std::int64_t 发送UTC;
    新接收指代作用域段 原句范围;
    新出站具体表达信息 原提问;
    新正式提问所求项 所求项;
};
enum class 新正式发送原提问状态 : std::uint8_t {
    已完成 = 1, 未找到, 范围未支持, 输入拒绝, 前提已变化, 资源失败, 结构不一致
};
struct 新正式发送原提问结果 final {
    新正式发送原提问状态 状态;
    std::optional<新正式发送原提问信息> 信息{};
};
struct 新正式发送原提问答复读据 final {
    基础数据::稳定码 原问题;
    std::optional<基础数据::稳定码> 所求项节点, 内部交互场景, 发送角色事实, 当前整数答复;
    std::vector<基础联合节点快照> 完整保护;
};
enum class 新原所求项答复状态 : std::uint8_t {
    已关联=1, 待确认, 未找到, 输入拒绝, 前提已变化, 结构不一致, 资源失败,
    值域未覆盖, 父域明确排除, 答复单位不符, 问题值域版本过期, 正式材料暂不可用
};
struct 新原所求项答复信息 final {
    基础数据::稳定码 答复, 原消息, 来源场景, 单位;
    std::optional<基础数据::稳定码> 所求项, 关系概念, 前版答复;
    std::int64_t UTC纳秒=0, 准确整数=0;
    std::uint64_t 结束标量=0;
    std::string 原文;
    std::optional<std::int64_t> 指明原整数;
    新原所求项答复状态 保存状态 = 新原所求项答复状态::待确认;
    std::optional<基础数据::稳定码> 发送;
};
struct 新原所求项答复结果 final {
    新原所求项答复状态 状态=新原所求项答复状态::输入拒绝;
    std::optional<新原所求项答复信息> 信息;
    std::optional<基础数据::稳定码> 本次已发表身份{};
};

enum class 新正式整数补问答复状态 : std::uint8_t {
    非本类=1, 等待, 已读取, 结构不一致, 资源失败, 正式材料暂不可用, 前提已变化
};
struct 新正式整数补问答复材料 final {
    基础数据::稳定码 原提问, 发送, 所求项, 被问信息, 内部交互场景, 询问者, 受询者;
    新出站整数所求规格 规格;
    新原所求项答复信息 答复;
    基础只读预期 有效预期;
};
struct 新正式整数补问答复结果 final {
    新正式整数补问答复状态 状态=新正式整数补问答复状态::非本类;
    std::optional<新正式整数补问答复材料> 信息;
};

struct 新场景期望需求出现 final {
    新接收认知来源键 全文来源;
    基础数据::稳定码 采用含义;
    新含义原文范围 需求范围;
    // 仅表示该统一含义根文本顺序篇章的子项位置。
    std::uint64_t 有序子项序号;
    // 原消息的标量词位，按已核定的目标存在槽和特征槽定位。
    新含义原文范围 容器范围, 特征范围;
};

struct 新场景期望值答复来源读据 final {
    新值陈述信息 原条目;
    新场景期望需求出现 原需求出现;
    基础数据::稳定码 原问题;
    std::optional<基础数据::稳定码> 当前有效答复;
    std::vector<基础联合节点快照> 完整保护;
};

struct 新整条需求确认答复 final {
    基础数据::稳定码 关系节点, 原问题, 原提问, 发送, 输出, 回复, 内容版本, 被认知需求;
    基础数据::稳定码 内部交互场景, 询问者, 受询者;
    bool 确认;
    基础只读预期 有效预期;
    std::vector<基础联合节点快照> 完整保护;
};

enum class 新问题答案来源 : std::uint8_t { 消息转换=1, 自我写入, 原文分界回答, 整条需求确认 };
struct 新问题答案引用 final {
    基础数据::稳定码 答案信息{};
    新问题答案来源 来源=新问题答案来源::消息转换;
    friend bool operator==(const 新问题答案引用&,const 新问题答案引用&)=default;
};
struct 新语言问题信息 final {
    基础数据::稳定码 问题节点{};
    新语言问题定义 定义;
    std::optional<新问题答案引用> 答案;
};
enum class 新语言问题建立状态 : std::uint8_t { 已建立=1, 已存在, 来源冲突, 出站留档不符, 前提已变化 };
struct 新语言问题建立结果 final {
    新语言问题建立状态 状态=新语言问题建立状态::前提已变化;
    std::optional<基础数据::稳定码> 问题节点;
};
// 按结构比对得到的全部答案（主体、被问栏一致且晚于提问），按登记顺序；多条值不同也全部如实返回。
struct 新问题答案查询结果 final {
    std::vector<新问题答案引用> 答案组;
};
enum class 新问题答案登记状态 : std::uint8_t { 已登记=1, 精确重复, 已有其它答案, 不是该问题的答案, 前提已变化 };
struct 新问题答案登记结果 final {
    新问题答案登记状态 状态=新问题答案登记状态::前提已变化;
    std::optional<新问题答案引用> 当前答案;
};
// ASK-READ-SCENE v0.5 §3.4：答案信息（值陈述或自我写入记录）的值内容只读投影，供父任务写入被认知需求。
struct 新问题答案信息 final {
    基础数据::稳定码 信息节点{};
    新问题答案来源 来源=新问题答案来源::消息转换;
    std::optional<基础数据::稳定码> 主体存在;
    基础数据::稳定码 特征类型{};
    新值陈述值种类 值种类=新值陈述值种类::准确整数;
    std::optional<std::string> 准确整数, 区间下界, 区间上界;
    std::optional<基础数据::稳定码> 单位, 特征概念;
    std::optional<新语言知识特征方向> 方向;
    // R121：答案为需求信息时为真；主体存在＝需求主体，特征类型＝目标特征类型（未知时为无效编码），目标存在可为未知，
    // 值种类及载荷不用于目标栏写入。
    bool 需求信息=false;
    std::optional<基础数据::稳定码> 目标存在;
};

// 模板和实例均沿问根、需要、静态目标逐项取位。调用期间借用网内指称。
struct 服务需求问位置 final {
    std::int64_t 问;
    const 新表达指称 *询问者,*受询者,*主体,*内容;
};
std::optional<服务需求问位置> 读服务需求问位置(const 新关系实例树&);
bool 服务需求原问核同(const 新关系实例树&,const 正式表达需求&);

struct 双栏位置 final {
    std::int64_t 问,需要,目标;
    const 新表达指称 *询问者,*受询者,*主体,*对象,*类型;
};
std::optional<双栏位置> 读双栏位置(const 新关系实例树& 网);


// 按关系实例树中的引用读取，不取当前关注或需求字段补齐原问。
struct 双栏原问所求 final {
    基础数据::稳定码 询问者, 受询者, 需求主体;
    std::int64_t 询问项, 需要项, 目标项;
    新疑问代词实例 目标存在, 目标特征类型;
};
std::optional<双栏原问所求> 读取双栏原问所求(const 新关系实例树& 网);

struct 新接收统一含义 final {
    基础数据::稳定码 节点, 语言, 原文材料, 说话者, 受话者;
    新接收认知来源键 来源;
    新关系实例树 网;
};
// 同源来话的部分解析，可以先于完整含义成立。无词条的段明确保留为未解析，位置按固定原文的标量计。
struct 新接收词序 final {
    基础数据::稳定码 前置来源, 模式;
    std::vector<新语言分界词段> 词段组;
    std::vector<接收语言已解释角色> 角色组;
    friend bool operator==(const 新接收词序&,const 新接收词序&)=default;
};
// 只有完成本次角色分界核对的解释入口可交付。独读出的词序本身没有发表权。
class 新接收词序凭据 final {
    friend class 来话词出现;
    新接收词序凭据()=default;
    新接收词序 序_;
public:
    const 新接收词序& 词序() const noexcept { return 序_; }
};
struct 新语境义项 final {
    基础数据::稳定码 概念,名称;
    std::optional<基础数据::稳定码> 依据,上位,中心词条;
    // 本次读据，不写回名称。上位是归类依据，不能混入同义称名。
    std::vector<基础数据::稳定码> 独立称名;
    新释义称名角色 描述角色{};
    std::vector<基础数据::稳定码> 描述词;
    bool 有区别依据() const noexcept { return !独立称名.empty() || (上位 && 中心词条) || !描述词.empty(); }
    std::vector<基础数据::稳定码> 提示词组() const {
        if (!独立称名.empty()) return {独立称名.front()};
        if (!描述词.empty()) return 描述词;
        if (上位 && 中心词条) return {*中心词条};
        return {};
    }
    friend bool operator==(const 新语境义项&,const 新语境义项&)=default;
};
struct 新语境义项读据 final {
    基础数据::稳定码 词序,词条,模式;
    接收语言已解释角色 位置;
    std::vector<新语境义项> 候选;
    std::vector<基础联合节点快照> 保护;
};
struct 新句式学习读据 final {
    基础数据::稳定码 前置{},模式{},原问表达{},回答{};
    std::vector<基础联合节点快照> 保护;
};
struct 新语境选择读据 final {
    基础数据::稳定码 词序,模式,词条,概念,表达,回答;
    接收语言已解释角色 位置;
    std::vector<基础联合节点快照> 保护;
};
struct 新接收词序读据 final {
    基础数据::稳定码 节点;
    新接收词序 序;
    std::vector<基础联合节点快照> 保护;
};
// R149 由原关系实例临时投影。三个出现号只在来源的同一次采用中有效。
// 数量属于前提，不是计数结果。返回材料不授予构造、传递执行权限或写入事实的资格。
struct 新定量前提读据 final {
    新接收认知来源 来源;
    基础数据::稳定码 原文材料,语言场景,提出者,受话者;
    std::int64_t 假设出现,量化出现,归类出现;
    新含义原文范围 类别位置,数量位置;
    新表达用途 用途;
    基础数据::稳定码 类别;
    新类型化表达值 数量;
};
struct 新定量前提读取结果 final {
    新语言含义采用状态 状态{};
    std::optional<新定量前提读据> 读据;
    std::vector<基础联合节点快照> 完整保护;
};

// 只读投影。来源和约束沿本次已采用的关系出现读取，不另存对象清单或数量副本。
struct 新接收整体绑定 final {
    基础数据::稳定码 归属关系,句型,父场景,整体,成员类别;
    新类型化表达值 数量;
    std::size_t 直接成员数{},直接子场景数{};
};

struct 新接收统一含义结果 final {
    新语言含义采用状态 状态{};
    std::optional<新接收统一含义> 信息;
    std::vector<基础联合节点快照> 完整保护;
    // 仅供明确请求读取材料的调用者使用。候选不具备采用身份。
    std::optional<新接收统一含义> 待决材料;
    std::optional<基础数据::稳定码> 词序节点{};
    std::optional<新接收词序> 词序{};
    std::optional<新接收整体绑定> 整体绑定{};
};
struct 新场景期望问留档结果 final {
    新语言含义采用状态 状态{};
    std::optional<新出站具体表达信息> 信息;
    std::optional<基础数据::稳定码> 本次已发表节点;
    std::vector<基础联合节点快照> 完整保护;
    基础只读预期 只读预期;
    std::optional<新场景期望需求出现> 需求出现;
};
// 语言节点登记语言身份；词面匹配只组合公开读取，不解释词义或绑定概念。
// 关联记录引用同一次实际发送与实际接收；原问及其约束始终从表达需求读取。
struct 新提问回答 final {
    基础数据::稳定码 节点, 表达需求, 发送消息, 接收消息;
    新关系实例树 含义;
    std::vector<基础联合节点快照> 完整保护;
};
struct 新提问回答所据 final {
    基础数据::稳定码 补问需求;
    新提问回答 答复;
};
struct 新正式提问单选项 final {
    基础数据::稳定码 节点;
    新提问单选绑定 绑定;
};
enum class 新特征短语取材状态 : std::uint8_t {
    已读取 = 1, 未匹配, 材料未决, 多义, 停止, 输入拒绝, 前提已变化, 资源失败
};
struct 新特征短语词义声明 final {
    基础数据::稳定码 词条, 定义来源, 描述模式;
    新含义原文范围 被释词范围, 定义短语范围;
    friend bool operator==(const 新特征短语词义声明&, const 新特征短语词义声明&) = default;
};
struct 新特征短语词义信息 final {
    基础数据::稳定码 节点;
    新特征短语词义声明 声明;
    std::string 定义原文;
};
struct 新特征短语词义结果 final {
    新语言知识状态 状态 = 新语言知识状态::输入拒绝;
    std::vector<新特征短语词义信息> 信息组;
    std::vector<基础联合节点快照> 完整保护;
};
struct 新特征短语角色材料 final {
    基础数据::稳定码 描述模式;
    std::optional<基础数据::稳定码> 限定存在概念, 中心特征类型, 词义定义;
    friend bool operator==(const 新特征短语角色材料&, const 新特征短语角色材料&) = default;
};
struct 新正式特征短语结果 final {
    新特征短语取材状态 状态 = 新特征短语取材状态::输入拒绝;
    新特征短语角色材料 角色;
    std::optional<std::array<新含义原文范围,3>> 原文范围组;
    std::optional<新含义原文范围> 整词原文范围;
    std::optional<基础数据::稳定码> 定义来源;
    std::optional<std::array<新含义原文范围,3>> 定义范围组;
    std::vector<基础联合节点快照> 完整保护;
};

struct 新接收人项填问材料 final {
    基础数据::稳定码 限制概念, 指代定义;
    std::vector<基础联合节点快照> 完整保护;
};

class 新_语言类 final {
public:
    // 非权威唤醒提示。只有实际新建模式才变化，不能代替模式及来源保护。
    std::uint64_t 表达模式新增代次() const noexcept { return 模式新增_.load(std::memory_order_relaxed); }
    // 初始化期绑定已独读的数量类型及其计量口径，推理期仅读。
    bool 装配离散数量(基础数据::稳定码 单位,基础数据::稳定码 类型);
    std::optional<基础数据::稳定码> 读取离散数量类型(基础数据::稳定码 单位) const;
    std::optional<基础数据::稳定码> 读取共同离散数量类型() const noexcept;
    bool 装配计量取名(const 概念_名称关系类&,const 概念_特征类&,const 新_词类&) noexcept;
    新语言计量单位名称结果 读取量词候选保护(基础数据::稳定码,基础数据::稳定码,std::vector<基础联合节点快照>&,
        std::string_view 对象={}) const noexcept;
    新语言计量单位名称结果 选取计量名称(基础数据::稳定码,基础数据::稳定码,std::string_view 对象={}) const;
    新语言分界调用结果<新语言显式带单位I64> 读取显式带单位I64(
        基础数据::稳定码 语言, std::string_view 词面, const 新_词类&) const;
    // 来源行稳定复用，更新时共同替换定义并回收旧私有子树。
    // 正式来源已经退出时返回空，由调用者读取当前请求后继续。
    新语言分界调用结果<新接收词序读据> 建立或取得部分词序(const 新接收词序凭据&,
        std::span<const 基础联合节点快照>);
    新语言分界调用结果<新接收词序读据> 读取部分词序(基础数据::稳定码 前置,基础数据::稳定码 节点) const;
    新语言分界调用结果<新句式学习读据> 读取句式原话(基础数据::稳定码 前置,const 新正式消息角色材料&) const;
    新语言分界调用结果<新句式学习读据> 读取所学句式(基础数据::稳定码 消息,基础数据::稳定码 前置,基础数据::稳定码 语言) const;
    基础节点组追加状态 采用句式解释(基础数据::稳定码 D,基础数据::稳定码 T,基础数据::稳定码 前置,
        const 新提问回答&,std::span<const 基础联合节点快照>,const 基础只读预期&) const;
    新语言分界调用结果<新语境选择读据> 读取单次词义(基础数据::稳定码 消息,基础数据::稳定码 材料,基础数据::稳定码 词序={}) const;
    基础节点组追加状态 采用单次词义(基础数据::稳定码 需求,基础数据::稳定码 任务,基础数据::稳定码 词序,基础数据::稳定码 词条,
        基础数据::稳定码 概念,const 新提问回答&,std::span<const 基础联合节点快照>,const 基础只读预期&) const;
    新语言分界调用结果<新语境义项读据> 读取单次词义候选(基础数据::稳定码 前置,基础数据::稳定码 词序,
        const 新_词类&,const 概念_名称关系类&,const 概念_存在类&) const;
    新语言分界调用结果<新可信词头来源信息> 建立或取得可信词头来源(新可信词头来源定义);
    新语言分界调用结果<新可信词头来源信息> 按定义读取可信词头来源(新可信词头来源定义) const;
    新语言分界调用结果<新可信词头来源信息> 读取可信词头来源(基础数据::稳定码) const;
    struct 词典解释依赖 final {
        新_自然语言世界树类& 世界;
        概念_名称关系类& 名称;
        const 概念_存在类& 存在概念;
        const 概念_特征类& 特征概念;
    };
    std::optional<词典解释依赖> 取得词典解释依赖(const 新_词类&) const;
    基础数据::稳定码 登记词典概念依据(const 新词典概念依据&);
    新词典概念依据读回 读词典概念依据(基础数据::稳定码) const;
    std::vector<基础数据::稳定码> 按词条读取词典概念依据组(基础数据::稳定码) const;
    基础数据::稳定码 登记词典递归来源(const 新词典递归来源&);
    新词典递归来源 读取词典递归来源(基础数据::稳定码) const;
    void 记录词典递归取材(基础数据::稳定码, const 新词典递归取材&);
    std::optional<新词典递归取材> 读取词典递归取材(基础数据::稳定码) const;
    基础数据::稳定码 发表词典语言行组(基础数据::稳定码 材料, 基础数据::稳定码 场景, const std::vector<新词典归类材料信息>&);
    std::optional<新词典归类材料信息> 读取词典归类材料(基础数据::稳定码 行节点) const;
    新词典归类参数批次结果 解码词典归类参数批次(
        基础数据::稳定码, const 新词典归类信息概念组&, std::span<const 基础联合节点读取项>) const;
    正式信息参数读取结果 读取词典归类参数保护(基础数据::稳定码 行节点, 基础数据::稳定码 请求范围,
        const 新词典归类信息概念组&) const noexcept;
    std::vector<新词典归类材料信息> 查询词典归类材料(基础数据::稳定码 材料Q) const;
    std::optional<新词典语言材料组信息> 读取词典语言材料组(基础数据::稳定码 材料Q) const;
    新接收指代调用结果<bool> 判断词典材料正式归类行保护(基础数据::稳定码 材料Q, 基础数据::稳定码 行,
        std::vector<基础联合节点快照>&) const;
    新接收统一含义结果 建立或取得接收需求含义(
        const 新接收统一含义&, std::span<const 基础联合节点快照>,
        const 新_自然语言世界树类&, const 新_存在类&, const 新_特征类&, const 新接收词序凭据* = nullptr);
    新接收统一含义结果 读取接收需求含义(const 新接收认知来源键&, bool 包含待决材料=false) const;
    新接收统一含义结果 读取名称学习词序(const 新接收认知来源键&,const 新正式消息角色材料&,
        基础数据::稳定码 词序节点,基础数据::稳定码 语种={}) const;
    新接收统一含义结果 建立或取得接收身份含义(
        const 新接收统一含义&, std::span<const 基础联合节点快照>, const 新_自然语言世界树类&, const 新_词类&);
    新接收统一含义结果 读取接收身份含义(const 新接收认知来源键&) const;
    新接收统一含义结果 建立或取得接收语言陈述(
        const 新接收统一含义&, std::span<const 基础联合节点快照>, const 新_自然语言世界树类&,
        const 新_存在类&, const 概念_存在类&, const 新_词类&);
    // 只返回同源已采用的统一含义，供不依赖业务形状的正式消费者读取。
    新接收统一含义结果 建立或取得接收语言疑问(
        const 新接收统一含义&, std::span<const 基础联合节点快照>, const 新_自然语言世界树类&,
        const 新_存在类&, const 概念_存在类&, const 新_词类&);
    新接收统一含义结果 读取正式接收统一含义(const 新接收认知来源键&) const;
    新定量前提读取结果 读取正式定量前提(const 新接收认知来源&) const;
    新接收统一含义结果 读取接收认知主张(const 新接收认知来源键&) const;
    新接收统一含义结果 建立或取得接收认知主张(
        const 新接收统一含义&, std::span<const 基础联合节点快照>, const 新_自然语言世界树类&);
    新语言含义采用结果 读取接收采用含义(
        const 新接收认知来源键&, const 新_特征类&) const;
    新语言含义采用结果 读取采用含义(基础数据::稳定码, const 新_特征类&) const;
    新语言需求目标投影结果 读取采用指定需求目标(
        基础数据::稳定码, const 新接收认知来源键&, const 新_特征类&) const;
    新语言行动请求投影结果 读取采用行动请求保护(
        基础数据::稳定码, 基础数据::稳定码 预期受请求者, const 新_特征类&, const 新_存在类&) const;
    // 只做第一阶段 UTF-8 合法性校验，不改变输入字节。
    static bool 严格UTF8字节串有效(const std::string& 文本) noexcept;

    bool 初始化() noexcept;

    // 独立来源结构；不依赖完整含义、词条或被认知需求，不隐式初始化。
    新语言分界工程状态 初始化分界结构();
    新语言分界调用结果<新语言前置来源信息> 建立或取得前置来源(
        const 新语言前置来源请求&, const 新语言分界消息读取接口&);
    新语言分界调用结果<新语言前置来源信息> 读取前置来源(
        const 新接收认知来源键&, const 新语言分界消息读取接口&) const;
    新语言分界工程状态 配置分界范围特征(
        const 新语言分界特征配置&, 新_特征类&);
    新语言分界调用结果<新语言材料范围信息> 建立或取得材料范围(
        const 新语言材料范围请求&, const 新_场景类&);
    新语言分界调用结果<新语言材料范围信息> 读取材料范围(基础数据::稳定码) const;
    新语言分界调用结果<新语言范围特征信息> 读取材料范围特征(基础数据::稳定码) const;
    正式信息参数读取结果 读取分界参数保护(基础数据::稳定码 信息, 基础数据::稳定码 范围) const noexcept;
    static const 新信息对象身份读取接口& 取得分界稳定身份读取接口() noexcept;
    新语言分界调用结果<新语言分界材料信息> 保存分界候选(
        基础数据::稳定码, const 新语言分界候选定义&);
    新语言分界调用结果<新语言分界依据采用回执> 确认当前分界依据(
        基础数据::稳定码,基础数据::稳定码,const 新_特征值类&,const 新_词类&,新_场景类&,新_状态类&,std::stop_token);
    新语言分界调用结果<std::vector<新语言分界材料信息>> 读取当前分界来路(
        基础数据::稳定码,基础数据::稳定码,const 新_特征值类&,const 新_词类&,std::vector<基础联合节点快照>&) const;
    新语言分界调用结果<新语言分界材料信息> 形成分界依据(
        基础数据::稳定码, 基础数据::稳定码, const 新语言正式分界取材接口&);
    新语言分界调用结果<新语言分界材料信息> 保存有效分界结果(基础数据::稳定码, 基础数据::稳定码);
    新语言分界调用结果<新语言分界材料信息> 保存词条准入回执(基础数据::稳定码, const 新语言词条准入定义&);
    新语言分界调用结果<新语言分界材料信息> 读取分界材料(基础数据::稳定码) const;
    新接收指代调用结果<bool> 判断范围正式分界材料保护(基础数据::稳定码 范围, 基础数据::稳定码 材料,
        std::vector<基础联合节点快照>&) const;
    新语言分界调用结果<新语言范围原文信息> 读取材料范围原文(
        基础数据::稳定码, const 新_特征值类&) const;
    新语言分界调用结果<新语言分界材料信息> 保存已确认词条准入(
        基础数据::稳定码 R, 基础数据::稳定码 有效结果, const 新语言词条准入取材&, 新_词类&,
        const std::function<bool()>& 停止已请求);
    新语言分界调用结果<新语言分界材料信息> 读取当前接收词条准入(
        基础数据::稳定码 R, 基础数据::稳定码 前置来源) const;
    新语言分界调用结果<新语言分界材料信息> 采用接收词条准入(
        基础数据::稳定码 R, 基础数据::稳定码 前置来源, const 新_特征值类&, 新_词类&,
        新_场景类&, 新_状态类&, std::stop_token);
    // 从原接收语言场景回读固定材料。未完成语言理解的原文也适用。
    新语言分界调用结果<新语言范围原文信息> 读取认知原始语言材料(
        const 新原始语言材料引用&, 基础数据::稳定码 所属语言场景,
        const 新_自然语言世界树类&, const 新语言分界消息读取接口&, const 新_特征值类&,
        新语言原文范围关系证据* = nullptr) const;
    新语言分界调用结果<新语言词条准入取材> 读取词条准入取材(
        基础数据::稳定码 范围, 基础数据::稳定码 有效结果, const 新_特征值类&) const;
    新语言分界调用结果<新语言分界候选定义> 生成分词候选(
        基础数据::稳定码 R, const 新_特征值类&, const 新_词类&, std::stop_token = {}) const;
    新语言分界调用结果<基础数据::稳定码> 采用接收分词候选(
        基础数据::稳定码 R, 基础数据::稳定码 前置来源, const 新_特征值类&, const 新_词类&,
        新_场景类&, 新_状态类&, std::stop_token);
    新语言分界调用结果<新语言分界采用回执> 读取执行分界采用(
        基础数据::稳定码 范围, 新语言范围特征种类 种类, 基础数据::稳定码 执行) const;
    新语言分界调用结果<新语言分界采用回执> 读取执行分界采用(
        基础数据::稳定码 范围, 基础数据::稳定码 特征类型, 基础数据::稳定码 执行) const;
    新语言分界调用结果<新语言分界采用回执> 采用分界材料(
        const 新语言分界采用请求&, 新_场景类&, 新_状态类&);
    新语言分界调用结果<新语言分界依据采用回执> 采用已形成分界依据(
        const 新语言分界依据采用请求&, 新_场景类&, 新_状态类&, std::stop_token);
    新语言分界调用结果<新语言分界依据采用回执> 读取分界依据采用(
        基础数据::稳定码 范围, 基础数据::稳定码 依据) const;

    新语言建立结果 建立或取得语言(
        const 新语言建立请求& 请求) noexcept;
    新语言查询结果 获取语言(基础数据::稳定码 语言节点) const noexcept;
    新语言查询状态 判断语言登记键保护(基础数据::稳定码, const std::string&, bool&,
        std::vector<基础联合节点快照>&) const noexcept;
    新语言查询结果 按登记键查询(
        const std::string& 登记键) const noexcept;
    bool 是语言节点(基础数据::稳定码 节点) const noexcept;

    // UTF-8 字节精确：不折叠大小写/空白，不做 NFC/NFKC 或编码修复；
    // 非空输入沿用严格校验（包括拒绝 U+FEFF、U+FFFD，允许 NUL）。
    // 原文区间为零基起点+长度；未知连续码点合并，引用为空。
    // 已找到表示完整处理（含空文本/全未知），失败总是返回空片段组。
    // 词库以本次枚举到的 ID 为界，不含随后新登记词；不持语言锁调用词服务。
    新语言词条匹配结果 按已登记词条最长匹配(
        基础数据::稳定码 语言节点,
        const std::string& 文本,
        const 新_词类& 词服务) const noexcept;

    // 结构发布与三段完整读回；工程异常向上送出，锁内不回调词服务。
    新语言知识状态 初始化语言知识结构();
    void 初始化表达组织知识结构();
    新表达组织知识信息 建立或取得表达组织知识(const 新表达组织知识定义&, 基础数据::稳定码 来源结构 = {});
    新表达组织知识候选 查询适用表达组织知识(const 新表达需求类型&) const;
    新表达组织知识信息 读取表达组织知识(基础数据::稳定码) const;
    // 本次字段询问的表达材料直接取得正式身份；同一补问只复用完全一致的表达需求。
    static bool 核名称方向表达定义(const 正式表达需求&) noexcept;
    新字段表达需求发布结果 建立或取得交往表达(const 正式表达需求&,
        std::span<const 基础联合节点快照>,const 基础只读预期&);
    std::optional<新招呼种类> 解释交往文面(const std::string&) const;
    新询问学习决策 读取学习询问(const 正式表达需求&) const;
    新字段表达需求发布结果 建立或取得名称方向询问(const 新方向询问关联&,const 正式表达需求&,
        std::span<const 基础联合节点快照>,const 基础只读预期&);
    std::optional<基础数据::稳定码> 查询服务反馈(基础数据::稳定码 T,基础数据::稳定码 P,基础数据::稳定码 D) const;
    新字段表达需求发布结果 建立或取得服务反馈(const 正式表达需求&,
        std::span<const 基础联合节点快照>,const 基础只读预期&);
    新字段表达需求发布结果 建立或取得服务需求表达(const 正式表达需求&,
        std::span<const 基础联合节点快照>,const 基础只读预期&);
    std::optional<基础数据::稳定码> 查询服务需求表达(基础数据::稳定码 原任务,基础数据::稳定码 触发需求,基础数据::稳定码 服务对象) const;
    std::optional<新提问回答> 读取服务需求表达回答(基础数据::稳定码 E) const;
    std::optional<新提问回答> 读取名称方向回答(基础数据::稳定码 E) const;
    // 候选按同窗实发全集取出，每项为表达需求和发送消息。只有成功才返回唯一上下文。
    基础节点组追加状态 关联名称方向回答(std::span<const std::pair<基础数据::稳定码,基础数据::稳定码>> 候选,
        基础数据::稳定码 接收,const 基础只读预期& 来源保护,std::stop_token 停止,基础数据::稳定码& 命中);
    新字段表达需求发布结果 建立或取得字段表达需求(const 正式表达需求&);
    新字段表达需求发布结果 建立或取得字段表达需求(const 正式表达需求&,
        std::span<const 基础联合节点快照>,const 基础只读预期&,const 新方向询问关联* =nullptr);
    std::optional<基础数据::稳定码> 读取双栏表达登记(const 新主动双栏定位&) const;
    新字段表达需求发布结果 建立或取得双栏表达需求(const 正式表达需求&, const 新主动双栏定位&,
        std::span<const 基础联合节点快照>,const 基础只读预期&,const 新方向询问关联* =nullptr);
    std::optional<正式表达需求> 读取正式表达需求(基础数据::稳定码) const;
    基础节点组追加状态 保存提问原含义(基础数据::稳定码 表达需求, const 新关系实例树&,
        std::span<const 基础联合节点快照> 取材保护, std::span<const 新提问单选绑定> 单选 = {});
    std::optional<新关系实例树> 读取提问原含义(基础数据::稳定码 表达需求,
        std::vector<基础联合节点快照>& 完整保护, std::vector<新正式提问单选项>* 单选 = nullptr) const;
    void 登记类型化词义(基础数据::稳定码 词, const 新类型化表达值&);
    std::vector<新类型化表达值> 读取类型化词义(基础数据::稳定码 词,
        std::vector<基础联合节点快照>& 完整保护) const;
    std::optional<新提问回答> 读取提问回答(基础数据::稳定码 补问需求) const;
    新语言分界调用结果<新提问回答所据> 按答案节点读取提问回答(基础数据::稳定码 答案节点) const;
    基础节点组追加状态 保存提问回答(基础数据::稳定码 表达需求, 基础数据::稳定码 发送消息, 基础数据::稳定码 接收消息,
        const 新关系实例树&, std::span<const 基础联合节点快照>, const 基础只读预期&,
        std::optional<基础数据::稳定码> 选中项 = {});
    std::optional<新出站具体表达信息> 建立或取得出站具体表达(基础数据::稳定码 场景,
        const 新关系实例树&,基础数据::稳定码 所用组织知识,const std::string& 原文,基础数据::稳定码 来源,
        std::optional<新出站正式被询定位> 正式被询定位={},
        std::optional<新出站整数所求规格> 整数所求={},
        std::span<const 基础联合节点快照> 取材保护={});
    std::optional<新出站具体表达信息> 建立或取得正式关系回答表达(基础数据::稳定码 场景,
        const 新接收认知来源键&,基础数据::稳定码 采用含义,const 新关系实例树& 独立读回网,
        基础数据::稳定码 正式句式,const std::string& 正文,std::span<const 基础联合节点快照> 取材保护,
        std::string_view* 未完成环节=nullptr);
    新场景期望问留档结果 建立或取得正式场景期望问留档(基础数据::稳定码 出站来源场景, 基础数据::稳定码 原场景条目,
        const 新关系实例树& 独立读回网, const std::string& 正文, const 新出站整数所求规格& 所求,
        std::span<const 基础联合节点快照> 成文读据);
    新场景期望问留档结果 读取正式场景期望问留档(基础数据::稳定码 场景或原条目) const;
    static std::string_view 读取短答词面(std::string_view 正文) noexcept;
    static std::optional<std::int64_t> 读取无单位整数答语(std::string_view 词面);
    新原所求项答复结果 保存正式整数所求答复(基础数据::稳定码 发送, 基础数据::稳定码 回复, 基础数据::稳定码 语言,
        const std::vector<基础联合节点快照>& 候选保护, const 基础只读预期& 传输保护);
    新原所求项答复结果 按原消息读取整数答复(基础数据::稳定码 M) const;
    新接收指代调用结果<bool> 判断原答复前版保护(
        基础数据::稳定码 新回复,基础数据::稳定码 旧回复,
        std::vector<基础联合节点快照>& 保护) const;
    // 成功时可同时交付实际采用答复的原场景条目。
    新正式整数补问答复结果 补全说话者场景期望值(基础数据::稳定码 M,基础数据::稳定码 自我,
        std::optional<新值陈述信息>* 已采用原条目 = nullptr);
    新正式整数补问答复结果 读取已补场景期望值(基础数据::稳定码 场景需求) const;
    // 指定答复按原问历史读取。当前有效性由原条目和所求项分别给出。
    新正式整数补问答复结果 读取场景期望值答复来源(基础数据::稳定码 原条目, 基础数据::稳定码 指定答复,
        std::optional<新场景期望值答复来源读据>* 来源读据 = nullptr) const;
    新正式整数补问答复结果 按出站来源读取正式整数补问答复(基础数据::稳定码 出站来源) const;
    新正式整数补问答复结果 按历史答复读取正式整数补问答复(基础数据::稳定码 历史答复) const;
    新原所求项答复结果 读取原所求项答复(基础数据::稳定码 Send,
        std::optional<基础数据::稳定码> 指定历史答复={}) const;
    std::optional<新出站具体表达信息> 读取出站具体表达(基础数据::稳定码 场景或来源,
        std::vector<基础联合节点快照>* 保护=nullptr) const;
    // ASK-READ-SCENE v0.4 §3.3：每条来源消息至多一条场景信息；同内容重复为精确重复，不同内容为来源冲突。
    新接收场景信息保存结果 建立或取得接收场景信息(const 新接收场景信息&);
    新接收场景信息保存结果 建立或取得说话者调整需求(const 新接收认知来源键&, 基础数据::稳定码 U);
    static bool 是场景调整需求复合含义(const 新接收统一含义&);
    bool 是正式接收统一含义节点(基础数据::稳定码 U) const;
    新语言分界调用结果<新接收语言解释信息> 读取接收语言解释(
        const 新接收认知来源键&, const 新_自然语言世界树类&,
        const 新语言分界消息读取接口&) const;
    新语言分界调用结果<新接收语言解释定义来源信息> 读取接收语言解释定义来源(
        基础数据::稳定码 解释定义节点, const 新_自然语言世界树类&, const 新语言分界消息读取接口&,
        std::vector<基础联合节点快照>* 完整保护 = nullptr,
        std::optional<基础数据::稳定码>* 正式采用含义 = nullptr) const;
    // 起止为原消息的 Unicode 标量索引，必须恰好对应指定定义的一个已保存句段。
    新语言分界调用结果<新接收语言解释句段来源信息> 读取接收语言解释句段来源(
        基础数据::稳定码 解释定义节点, std::uint64_t 起始标量, std::uint64_t 结束标量,
        const 新_自然语言世界树类&, const 新语言分界消息读取接口&) const;
    using 正式消息角色读取 = std::function<新接收指代调用结果<新正式消息角色材料>(基础数据::稳定码, 新外设消息方向)>;
    新接收指代调用状态 配置正式消息角色读取(正式消息角色读取);
    bool 配置接收正式语言读取(新_自然语言世界树类&, const 新_存在类&, const 概念_存在类&,
        const 概念_动态类&, const 新_词类&, 概念_名称关系类&, const 新_特征类&, const 概念_特征类&,
        基础数据::稳定码 人类存在概念 = {}) noexcept;
    新特征短语词义结果 读取特征短语词义(基础数据::稳定码 词条, const 新_词类&) const;
    新特征短语词义结果 建立或取得特征短语词义(const 新特征短语词义声明&, const 新_词类&);
    新正式特征短语结果 读取正式特征短语(基础数据::稳定码 宿主模式, std::string_view 局部角色,
        std::string_view 正文, 新含义原文范围 特征槽, std::stop_token = {}) const;
    新接收指代调用结果<新接收人项填问材料> 读取接收人项填问材料(
        基础数据::稳定码 语言, 基础数据::稳定码 查询词条, std::string_view 类属词面) const;
    新接收指代调用结果<新正式消息角色材料> 读取正式消息角色(基础数据::稳定码, 新外设消息方向) const;
    新接收指代调用结果<新正式消息角色材料> 读取入站文本角色(基础数据::稳定码) const;
    新接收指代调用结果<std::pair<基础数据::稳定码,基础数据::稳定码>> 读取正式指代实例原概念保护(
        基础数据::稳定码, const 新_自然语言世界树类&, const 新语言分界消息读取接口&,
        std::vector<基础联合节点快照>&) const;
    新接收指代调用结果<bool> 判断正式指代实例所指保护(
        基础数据::稳定码 实例,const 新接收指代关系值& 候选,const 新_自然语言世界树类&,
        const 新语言分界消息读取接口&,std::vector<基础联合节点快照>& 保护) const;
    新接收指代调用结果<std::vector<新接收指代读回项>> 读取当前正式发送指代关系组(
        基础数据::稳定码 M, const 新_自然语言世界树类&) const;
    新接收指代调用状态 配置指代关系(
        基础数据::稳定码 特征概念, 新_特征类&, 新_特征值类&, 新_状态类&,
        std::function<新接收指代调用结果<新指代目标保护>(const 新接收指代关系值&)>);
    新接收指代调用结果<std::vector<新接收指代读回项>> 读取当前接收指代关系组(
        const 新接收认知来源键&, const 新_自然语言世界树类&, const 新语言分界消息读取接口&) const;
    新接收指代调用结果<std::vector<新接收指代读回项>> 读取指定接收指代采用(
        const 新接收认知来源键&, 基础数据::稳定码 采用, const 新_自然语言世界树类&,
        const 新语言分界消息读取接口&) const;
    新语言分界工程状态 配置指代消解结果(基础数据::稳定码 特征类型, 新_特征类&);
    新语言分界调用结果<基础数据::稳定码> 同步接收指代实例(
        const 新接收认知来源键&, const 新_自然语言世界树类&, const 新语言分界消息读取接口&,
        新_场景类&, 新_状态类&);
    新语言分界调用结果<std::vector<新接收指代实例信息>> 读取接收指代实例组(
        const 新接收认知来源键&, const 新_自然语言世界树类&, const 新语言分界消息读取接口&) const;
    // 只读：按来源消息读取该消息已保存的场景信息（每条来源消息至多一条）；没有则返回空。
    std::optional<新值陈述信息> 按来源消息读取接收场景信息(基础数据::稳定码 来源消息) const;
    // ASK-READ-SCENE v0.5 §3.2 自我写入：每个写入来源至多一条；同内容重复为精确重复，不同内容为来源冲突。
    新自我写入信息保存结果 建立或取得自我写入信息(const 新自我写入语言信息&);
    // ASK-READ-SCENE v0.5 §3.2 运行1：出站问句留档后建立“问题”；返回问题节点。
    新语言问题建立结果 建立或取得出站问题(const 新语言问题定义&);
    std::optional<新语言问题信息> 读取问题(基础数据::稳定码 问题节点) const;
    新正式发送原提问结果 同步正式发送原提问(基础数据::稳定码 发送M);
    新正式发送原提问状态 读取问题实际答复保护(基础数据::稳定码 问题,
        新正式发送原提问信息& 原问, std::optional<基础数据::稳定码>& 回复,
        std::vector<基础联合节点快照>&) const;
    新正式发送原提问状态 读取原提问所求项保护(基础数据::稳定码 问题,
        基础数据::稳定码 待核所求, 新正式发送原提问信息& 发送, 基础数据::稳定码& 所求, std::vector<基础联合节点快照>&) const;
    std::optional<新整条需求确认答复> 保存正式整条需求确认答复(基础数据::稳定码 回复M,基础数据::稳定码 接收来源场景);
    std::optional<新整条需求确认答复> 读取正式整条需求确认答复(基础数据::稳定码 回复M) const;
    新正式发送原提问结果 读取正式发送原提问(基础数据::稳定码 发送M,
        std::optional<新正式发送原提问答复读据>* 答复读据 = nullptr) const;
    // 只读：按出站来源（询问执行实例或直接调用身份）读取问题；每个出站来源至多一个问题。
    std::optional<新语言问题信息> 按出站来源读取问题(基础数据::稳定码 出站来源) const;
    新语言分界调用结果<新语言分界回答信息> 接纳原文分界回答(
        const 新语言明确回复事实&, const 新_特征值类&);
    std::optional<新语言分界回答信息> 读取原文分界回答(基础数据::稳定码 问题) const;
    // 只读：同一被认知需求、主体与被问栏的全部问题，按登记顺序（供“该问题已有答案则不问”核对）。
    std::vector<新语言问题信息> 查询同结构问题(基础数据::稳定码 被认知需求, 基础数据::稳定码 主体, 基础数据::稳定码 被问栏) const;
    // 只读运行2：按结构比对找答案——值陈述与自我写入信息中主体存在＝问题主体、特征类型＝被问栏、时刻晚于提问；
    // 值陈述主体待定时，说话者是该问题所在交互的交互者（同交互场景）、特征类型＝被问栏、时刻晚于提问也算。
    // 问题节点不在登记内属工程故障（抛出）。
    新问题答案查询结果 查找问题答案(基础数据::稳定码 问题节点) const;
    // 写入运行3：把问题“答案”写为引用该答案信息并记录来源；答案须在查找问题答案的结果内。
    新问题答案登记结果 登记问题答案(基础数据::稳定码 问题节点, 基础数据::稳定码 答案信息节点, 新问题答案来源 来源种类);
    // 只读：按信息节点读取值陈述或自我写入信息的值内容；不是这两种信息（或为招呼、待求）返回空。
    std::optional<新问题答案信息> 读取问题答案信息(基础数据::稳定码 信息节点) const;
    // 运行4就绪通知端口（键：问题节点）：值陈述或自我写入信息新保存后，对每个结构一致、晚于提问且尚无答案的问题
    // 在语言锁外各通知一次。只提示重读，不携带结论。一个所有者；解除时等待在途投递结束。
    bool 绑定问题答案就绪通知(const void* 所有者, std::function<void(基础数据::稳定码 问题节点)> 通知) noexcept;
    void 解除问题答案就绪通知(const void* 所有者) noexcept;
    新语言知识来源结果 建立或取得知识先天来源(const 新语言知识来源请求& 请求);
    新语言知识来源结果 获取知识先天来源(基础数据::稳定码 来源节点) const;
    新语言知识来源保护结果 读取知识先天来源保护(基础数据::稳定码 来源节点) const;
    新语言知识来源结果 查询知识先天来源(const 新语言知识来源请求& 请求) const;
    新语言知识结果 获取语言知识(基础数据::稳定码 知识节点,
        const 新_词类& 词服务, const 概念_存在类& 存在概念服务) const;
    新语言知识结果 查询语言知识(
        const 新语言知识定义& 定义, const 新_词类& 词服务,
        const 概念_存在类& 存在概念服务) const;
    新语言知识候选列表结果 枚举语言知识候选(
        基础数据::稳定码 语言节点, std::size_t 最大条目数,
        const 新_词类& 词服务, const 概念_存在类& 存在概念服务) const;

    // 明确登记尚未具备可执行合同的功能词/构式缺口；幂等按(语言,编号,版本)复用。
    新语言知识缺口结果 建立或取得语言知识缺口(
        基础数据::稳定码 语言节点, const 新语言知识缺口定义& 定义,
        const std::string& 种子版本, const 新_词类& 词服务);
    新语言知识缺口结果 获取语言知识缺口(基础数据::稳定码 缺口节点) const;
    新语言知识缺口列表结果 枚举语言知识缺口(
        基础数据::稳定码 语言节点, std::size_t 最大条目数) const;

    // —— LANGUAGE-STRUCTURE-CONCEPT（7270 / nl-seed-v0.4）——
    // 结构概念挂语言知识；含义角色登记后不可改签名；表达模式自有槽位+映射。
    // 语言结构对应表为索引视图：仅经本类维护/查询，内部只用全局基础数据集。

    新语言结构概念结果 建立或取得结构概念(
        const 新语言结构概念定义& 定义, const std::string& 种子版本);
    新语言结构概念结果 获取结构概念(基础数据::稳定码 节点) const;
    // 仅同一段共享模式状态。每项独立核闭包，停止时调用方丢弃整段。
    std::vector<新语言结构概念结果> 读取结构概念段(
        std::span<const 基础数据::稳定码>, std::stop_token) const;
    新语言结构概念列表结果 枚举结构概念(std::size_t 最大条目数) const;
    新语言结构概念列表结果 枚举全部结构概念(std::optional<新态度种类> 所含态度 = {}) const;

    新语言表达模式结果 建立或取得表达模式(
        基础数据::稳定码 语言节点, 基础数据::稳定码 结构概念节点,
        const 新语言表达模式定义& 定义, const std::string& 种子版本,
        const 新_词类& 词服务);
    新语言表达模式结果 获取表达模式(基础数据::稳定码 节点, const 新_词类& 词服务) const;
    新语言表达模式列表结果 枚举表达模式(
        基础数据::稳定码 语言节点, std::size_t 最大条目数, const 新_词类& 词服务) const;
    新语言表达模式列表结果 枚举全部表达模式(
        基础数据::稳定码 语言节点, const 新_词类& 词服务, bool 仅句型展开 = false,
        std::vector<基础联合节点快照>* 完整保护 = nullptr,
        std::optional<新语言结构目的细目> 目的 = {}, std::optional<新语言结构信息种类> 类别 = {}) const;

    新语言语法规则结果 建立或取得语法规则(
        基础数据::稳定码 语言节点, const 新语言语法规则定义& 定义,
        const std::string& 种子版本);
    新语言语法规则结果 获取语法规则(基础数据::稳定码 节点) const;
    新语言语法规则列表结果 枚举语法规则(
        基础数据::稳定码 语言节点, std::size_t 最大条目数) const;
    新语言语法规则列表结果 枚举全部语法规则(基础数据::稳定码 语言节点) const;

    新语言量词搭配结果 建立或取得量词搭配(
        基础数据::稳定码 语言节点, const std::string& 量词词面,
        const std::string& 种子版本, bool 是回退默认);
    新语言量词搭配列表结果 枚举量词搭配(
        基础数据::稳定码 语言节点, std::size_t 最大条目数) const;
    新语言量词搭配列表结果 枚举全部量词搭配(基础数据::稳定码 语言节点) const;
    // 理解侧：数+未知量词+名 → 缺口+样例；生成未知搭配回退「个」并回显。
    新语言量词缺口结果 建立或取得量词缺口(
        基础数据::稳定码 语言节点, const std::string& 量词词面,
        const std::string& 样例原文, const std::string& 种子版本);
    新语言量词缺口列表结果 枚举量词缺口(
        基础数据::稳定码 语言节点, std::size_t 最大条目数) const;
    新语言量词缺口列表结果 枚举全部量词缺口(基础数据::稳定码 语言节点) const;

    新语言结构对应列表结果 查询结构对应_覆盖缺口(
        const 新语言结构覆盖查询& 查询, const 新_词类& 词服务) const;
    新语言结构对应列表结果 查询结构对应_跨语言(
        基础数据::稳定码 结构概念节点, const 新_词类& 词服务) const;
    新语言结构对应列表结果 枚举结构对应行(
        基础数据::稳定码 语言节点, std::size_t 最大条目数, const 新_词类& 词服务) const;

private:
    mutable std::atomic<std::uint64_t> 模式新增_{};
    std::vector<std::pair<基础数据::稳定码,基础数据::稳定码>> 离散数量类型_;
    const 概念_名称关系类* 计量名称_=nullptr;
    const 概念_特征类* 计量定义_=nullptr;
    const 新_词类* 计量词条_=nullptr;
    // 仅由语言所有者在同一次登记事务中绑定已核原话与答复。
    新语言语法规则结果 登记规则(基础数据::稳定码,const 新语言语法规则定义&,const std::string&,新语言结构来源种类) const;
    新语言表达模式结果 登记表达模式(基础数据::稳定码,基础数据::稳定码,const 新语言表达模式定义&,
        const std::string&,const 新_词类&,const std::function<bool(基础节点组追加请求&,基础数据::稳定码)>&) const;
    struct 接收正式语言读取依赖 final {
        新_自然语言世界树类* 世界;
        const 新_存在类* 存在;
        const 概念_存在类* 存在概念;
        const 概念_动态类* 动作概念;
        const 新_词类* 词;
        概念_名称关系类* 名称;
        const 新_特征类* 特征;
        const 概念_特征类* 特征概念;
        基础数据::稳定码 人类存在概念;
        friend bool operator==(const 接收正式语言读取依赖&, const 接收正式语言读取依赖&) = default;
    };
    std::optional<接收正式语言读取依赖> 接收正式语言依赖_;
    基础节点组追加状态 保存已核提问回答(基础数据::稳定码 E,基础数据::稳定码 发送,基础数据::稳定码 接收,
        const 新关系实例树&,std::span<const 基础联合节点快照>,const 基础只读预期&,
        std::optional<基础数据::稳定码> 选中项,const 正式表达需求* 方向定义,std::stop_token,
        std::initializer_list<const 基础只读预期*> 依据);
    struct 方向省略匹配 final {
        新关系实例树 网;
        std::optional<基础数据::稳定码> 选中;
        std::vector<基础联合节点快照> 保护;
        基础只读预期 原消息,回话,出站;
        bool 歧义=false;
    };
    基础节点组追加状态 核取方向回答(const 接收正式语言读取依赖&,const 正式表达需求&,
        基础数据::稳定码 E,基础数据::稳定码 发送,基础数据::稳定码 接收,方向省略匹配&,std::stop_token);
    新语言含义采用状态 核验正式场景期望问留档(const 新出站具体表达信息&, bool 首次发表,
        std::vector<基础联合节点快照>& 完整保护, 基础只读预期& 只读预期,
        std::optional<新场景期望需求出现>* 需求出现 = nullptr) const;
    新语言含义采用状态 核验接收场景调整复合含义(const 新接收统一含义&, const 新正式消息角色材料&,
        std::vector<基础联合节点快照>&, bool 首次采用) const;
    新语言含义采用状态 读回接收角色绑定(新接收统一含义结果&, const 新_自然语言世界树类&) const;
    新语言含义采用状态 核验接收结构化陈述(const 新接收统一含义&, const 新正式消息角色材料&,
        std::vector<基础联合节点快照>&,bool 首次登记句型 = false) const;
    新语言含义采用状态 核验接收事实准确值陈述(const 新接收统一含义&, const 新正式消息角色材料&,
        std::vector<基础联合节点快照>&) const;
    新语言含义采用状态 核验接收认知内嵌类属(const 新接收统一含义&, const 新正式消息角色材料&,
        std::vector<基础联合节点快照>&) const;
    新语言含义采用状态 核验接收语言疑问(const 新接收统一含义&, const 新正式消息角色材料&,
        std::vector<基础联合节点快照>&, bool 内嵌取值 = false) const;
    新接收统一含义结果 建立或取得接收统一含义(
        const 新接收统一含义&, std::span<const 基础联合节点快照>, const 新_自然语言世界树类&,
        const 新_存在类*, const 新_特征类*, const 新_词类*, bool 认知主张 = false,
        const 概念_存在类* 陈述概念 = nullptr, bool 疑问 = false, const 新接收词序* = nullptr);
    std::optional<新整条需求确认答复> 处理正式整条需求确认答复(
        基础数据::稳定码 回复M,std::optional<基础数据::稳定码> 接收来源场景) const;
    新接收场景信息保存结果 保存接收场景信息(const 新接收场景信息&,
        std::span<const 基础联合节点快照>, const 新说话者调整需求依据* = nullptr,
        const 基础只读预期* = nullptr, bool 现代来源 = false);
    enum class 分界采用来路 { 执行, 接收候选, 正式依据, 接收准入 };
    auto 提交分界材料采用(基础数据::稳定码 范围, 新语言范围特征种类, 基础数据::稳定码 材料, 基础数据::稳定码 来源,
        分界采用来路, 新_场景类&, 新_状态类&, std::optional<基础数据::稳定码>&, std::stop_token,
        std::optional<基础数据::稳定码> 预期当前依据 = {});

    // 配置的特征服务与同一普通应用上下文同生存期；只在初始化阶段设置。
    新语言分界特征配置 分界特征配置_{};
    新_特征类* 分界特征服务_ = nullptr;
    std::atomic<bool> 分界配置就绪_{false};
    基础数据::稳定码 指代消解结果特征类型_{};
    新_特征类* 指代特征服务_ = nullptr;
    struct 指代关系参与者 final {
        基础数据::稳定码 概念;
        新_特征类* 特征;
        新_特征值类* 特征值;
        新_状态类* 状态;
        std::function<新接收指代调用结果<新指代目标保护>(const 新接收指代关系值&)> 取保护;
    };
    std::optional<指代关系参与者> 指代关系参与者_;
    正式消息角色读取 正式消息角色读取_;
    基础数据::稳定码 原所求项答复关系_{};
    新接收指代调用结果<新语言前置来源信息> 取得正式发送原文(
        基础数据::稳定码 M, const 新正式消息角色材料* 建立材料) const;
    新接收指代调用结果<std::vector<新接收指代读回项>> 读取已核消息指代关系(
        const 新语言前置来源信息&, std::optional<基础数据::稳定码>, 新外设消息方向,
        const 新_自然语言世界树类&, 基础只读预期* 输出预期 = nullptr) const;
    新接收指代调用结果<std::vector<新接收指代读回项>> 读取接收指代关系(
        const 新接收认知来源键&, std::optional<基础数据::稳定码>, const 新_自然语言世界树类&,
        const 新语言分界消息读取接口&) const;
};



} // namespace 海中鱼巣
