#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <variant>
#include <vector>
#include "信息内容.数据.h"
#include "语言含义网.数据.h"

namespace 海中鱼巣 {

// 调用期表达目标，不是需求树中的新需求或字段已明确的事实。
struct 新正式字段询问目标 final {
    正式内容引用定位 被询内容;
    基础数据::稳定码 需求范围概念{}, 语言节点{};
    基础数据::稳定码 说话者{}, 受询者{}, 交互窗口{}, 交互作用域{};
    基础数据::稳定码 第三方指代概念{}, 选用指代名称关系{};
    // 被问结构（7240 §5.5第1项，R120）：被问栏为“需求”本身（目标栏问题）时为真，问题主体为D的需求主体。
    bool 目标栏问题=false; 基础数据::稳定码 问题主体{};
    std::optional<基础数据::稳定码> 触发需求,触发方法,调用来源;
};

enum class 正式表达字段角色 : std::uint8_t { 载荷栏, 目标栏, 普通字段 };
struct 正式表达信息字段 final {
    正式内容引用定位 定位;
    基础数据::稳定码 范围概念{};
    正式表达字段角色 角色 = 正式表达字段角色::普通字段;
    friend bool operator==(const 正式表达信息字段&,const 正式表达信息字段&)=default;
};
struct 正式表达场景期望值 final {
    基础数据::稳定码 场景需求, 目标存在, 特征概念, 上位类型;
    std::string 目标词面, 特征词面;
    bool 保留容器限定 = false;
    friend bool operator==(const 正式表达场景期望值&,const 正式表达场景期望值&)=default;
};
struct 新当次认知依据 final {
    基础数据::稳定码 前置来源{},依据{}; // 已采用含义、完整未命中的前置来源或已复核的词序
    std::uint64_t 起始{},结束{};
    新态度种类 态度=新态度种类::理解;
    bool 否定=false;
    friend bool operator==(const 新当次认知依据&,const 新当次认知依据&)=default;
};
struct 正式表达认知反馈 final {
    基础数据::稳定码 原任务{},原消息{},内部场景{},原角色{};
    std::vector<std::string> 促进依据;
    新当次认知依据 认知;
    friend bool operator==(const 正式表达认知反馈&,const 正式表达认知反馈&)=default;
};
struct 正式表达招呼 final {
    新招呼种类 种类=新招呼种类::发起;
    基础数据::稳定码 原任务{},原消息{},内部场景{},原角色{};
    std::vector<std::string> 促进依据;
    friend bool operator==(const 正式表达招呼&,const 正式表达招呼&)=default;
};
struct 正式表达成文参数 final {
    基础数据::稳定码 语言节点{},交互窗口{},交互作用域{},第三方指代概念{},选用指代名称关系{};
    std::uint8_t 槽完备度=100;
    friend bool operator==(const 正式表达成文参数&,const 正式表达成文参数&)=default;
};
struct 正式表达来源关联 final {
    std::optional<基础数据::稳定码> 触发需求节点,触发方法节点,动作来源;
    friend bool operator==(const 正式表达来源关联&,const 正式表达来源关联&)=default;
};
struct 正式表达服务需求内容 final {
    基础数据::稳定码 原任务{}, 服务对象{}, 内部场景{}, 登记来源{}, 需求范围概念{};
    friend bool operator==(const 正式表达服务需求内容&,const 正式表达服务需求内容&)=default;
};
struct 正式表达外部服务结果 final {
    基础数据::稳定码 原需求, 服务任务, 候选材料, 原消息, 采用含义, 内部场景, 需求范围概念;
    std::uint64_t 原工作号{};
    基础数据::稳定码 缺失方法头{};
    friend bool operator==(const 正式表达外部服务结果&,const 正式表达外部服务结果&)=default;
};
// 同一学习询问材料。比较义须有全套比较参数；首次名称只带原词序、W 和所求名称挂接类型。
 // 既存字段顺序不变。采用含义在首次名称中定位原词序，方向类型为所求特征类型。
struct 正式表达名称方向 final {
    基础数据::稳定码 原任务{}, 词条{}, 比较概念{};
    基础数据::稳定码 原消息{}, 采用含义{}, 内部场景{}, 左方{}, 参照{}, 比较类型{}, 单位{}, 方向类型{};
    bool 限本次{};
    bool 用词序() const noexcept { return 比较概念==基础数据::稳定码{}; }
    bool 首次名称() const noexcept { return 用词序() && !限本次; }
    // 整句只指向已核原材料。词条、比较概念都不允许伪填。
    bool 求句义() const noexcept { return 用词序() && 限本次 && 词条 == 基础数据::稳定码{}; }
    bool 开放询问() const noexcept {return 首次名称() || 求句义();}

    friend bool operator==(const 正式表达名称方向&,const 正式表达名称方向&)=default;
};
struct 正式表达需求 final {
    新表达用途 表达用途=新表达用途::疑问;
    // 组织知识的既有对象种类由语义角色映射，独立于内存变体顺序。
    std::variant<正式表达信息字段,正式表达招呼,正式表达场景期望值,正式表达服务需求内容,正式表达外部服务结果,正式表达名称方向,正式表达认知反馈> 表达对象;
    新绑定指称 说话者,受话者;
    正式表达来源关联 来源关联;
    正式表达成文参数 成文参数;
    friend bool operator==(const 正式表达需求&,const 正式表达需求&)=default;
};

// 只在原动作的调用栈内借用。语言所有者不自行选择写入哪个 X 或字段。
class 新方向询问关联 final {
    friend class 新_任务类;
    新方向询问关联(基础数据::稳定码 x,基础数据::稳定码 k) : 执行(x),结果字段(k) {}
public:
    新方向询问关联(const 新方向询问关联&)=delete;
    const 基础数据::稳定码 执行,结果字段;
};

enum class 新字段表达需求发布状态 : std::uint8_t {
    已建立=1, 已复用, 输入不适用, 来源冲突, 前提已变化, 资源失败
};
struct 新字段表达需求发布结果 final {
    新字段表达需求发布状态 状态=新字段表达需求发布状态::输入不适用;
    std::optional<基础数据::稳定码> 表达需求;
};

// 仅调用期。两条单栏需求仍有独立身份，表达只登记实际触发者。
struct 新主动双栏定位 final {
    基础数据::稳定码 内容父任务{}, 内容父需求{}, 被问需求{}, 需求主体{};
    基础数据::稳定码 存在补问{}, 存在字段{}, 类型补问{}, 类型字段{};
    friend bool operator==(const 新主动双栏定位&,const 新主动双栏定位&)=default;
};

struct 新正式表达提交回执 final {
    基础数据::稳定码 表达需求, 窗口, 输出消息;
    std::uint64_t 提交序号=0;
    friend bool operator==(const 新正式表达提交回执&,const 新正式表达提交回执&)=default;
};

enum class 新字段询问文字状态 : std::uint8_t {
    已生成且唯一回读=1, 缺知识, 缺名称, 缺指称,
    多义, 范围未支持, 前提已变化, 转换已停用
};
struct 新字段询问文字结果 final {
    新字段询问文字状态 状态=新字段询问文字状态::缺知识;
    std::string UTF8正文;
    std::vector<基础数据::稳定码> 所用知识节点组;
    新关系实例树 关系实例树;
    基础数据::稳定码 所用组织知识节点{};
    std::vector<基础数据::必要前提> 完整保护;
    std::vector<新提问单选绑定> 单选绑定组;
};

} // namespace 海中鱼巣
