#pragma once

#include <functional>
#include <memory>
#include <optional>
#include <vector>

#include "新_方法公共类型.h"
#include "概念_动态类.h"
#include "存在概念.定义材料.h"
#include "新_方法参数场景.h"
#include "新_本能函数集.h"
#include "新_内部治理对象引用.h"
#include "特征概念.定义材料.h"
#include "特征值.材料.h"
#include "参数限定.数据.h"

namespace 海中鱼巣 {


class 新_场景类;
class 新_任务类;
class 新_状态类;
struct 新存在信息;
struct 新存在概念匹配结果;
struct 新存在概念匹配材料;
enum class 新方法执行分支读取状态 : std::uint8_t {
    已读取=1,方法不存在,分支未指定,分支不属于方法,前提已变化
};
struct 新方法执行分支读取结果 final {
    新方法执行分支读取状态 状态=新方法执行分支读取状态::方法不存在;
    std::optional<新方法执行分支信息> 分支;
    新方法初始必要条件定义 有效必要条件;
};
struct 新方法参数特征声明读取结果 final {
    新方法参数特征读取状态 状态=新方法参数特征读取状态::未声明;
    std::optional<新特征匹配定义快照> 特征定义;
    bool 正式信息参数 = false;
};

// 方法拥有自己的独立根；该根不挂入世界树、需求树或任务集合根。
extern 基础数据::稳定码 新方法组织根节点;

struct 新方法参数场景结果 final {
    新方法操作状态 状态 = 新方法操作状态::入口拒绝;
    std::shared_ptr<const 方法参数场景> 参数场景;
};

enum class 新方法本能调用状态 : std::uint8_t {
    已调用 = 1,
    入口拒绝,
    方法不存在,
    方法停用,
    不是本能方法,
    参数场景不匹配,
    函数未登记,
    资源失败,
    内部错误,
    定义前提已变化
};

struct 新方法本能调用结果 final {
    新方法本能调用状态 状态 = 新方法本能调用状态::入口拒绝;
    std::optional<新本能函数本次条件结果对> 本次条件结果对;
};

// 直接本能调用的正式来源，不挂方法召回树，也不承担任务执行实例语义。
struct 新方法直接调用身份 final {
    基础数据::稳定码 节点, 方法节点, 现实场景, 外设场景;
    std::vector<新方法有序参数引用> 参数引用组;
    std::optional<基础数据::稳定码> 动作节点;
    bool 已收束 = false;
};

struct 方法统计特征类型 final { 基础数据::稳定码 运行次数, 成功次数, 可靠度; };

enum class 新方法目录读取状态 : std::uint8_t {
    已读取, 尚未初始化, 结构不一致, 资源失败, 内部错误
};
struct 新方法目录项 final {
    基础数据::稳定码 节点, 方法头节点, 方法虚拟存在节点;
    新方法头定义 方法头;
    新方法作用域 作用域 = 新方法作用域::普通世界;
    新方法实现方式 实现方式 = 新方法实现方式::本能;
    新方法启用状态 启用状态 = 新方法启用状态::停用;
    std::optional<新方法行为> 行为;
    std::optional<std::string> 本能函数登记名;
    std::optional<基础数据::稳定码> 来源方法节点, 实例根节点, 父代方法节点;
    std::vector<新方法参数规格> 参数规格组;
    std::uint64_t 条件结果配对数量 = 0;
};
struct 新方法目录读取结果 final {
    新方法目录读取状态 状态 = 新方法目录读取状态::内部错误;
    std::optional<基础数据::稳定码> 方法组织根;
    std::vector<新方法目录项> 项组;
};

// 来自同一说明内的局部模式。只描述要求，不是实参或条件成立证据。
struct 方法参数限定 final {
    基础数据::稳定码 模式{};
    参数限定定义 定义;
    std::vector<std::uint32_t> 位置;
    std::string 步骤, 宿主;
    基础数据::稳定码 所属步骤{}, 结果类型{};
};
// 5350 §2.2。语义来自正式接收网的引用，不含执行分支、Vm 或调用资格。
struct 方法说明关系 final {
    基础数据::稳定码 消息{},含义{},定义{};
    std::string 编号;
    std::vector<std::string> 名称;
    std::vector<基础数据::稳定码> 绑定;
    // 同一正式关系的类型化投影。未取得位置、范围或计量依据时仅保留原说明。
    std::optional<新方法有序参数规格> 参数{};
    std::optional<新方法条件项定义> 条件{};
    std::optional<新方法结果项定义> 结果{};
    std::optional<方法参数限定> 限定{};
    基础数据::稳定码 出处{};
};
struct 方法说明范围 final {
    基础数据::稳定码 自我{},说明者{},窗口{},场景{},语种{};
    friend bool operator==(const 方法说明范围&,const 方法说明范围&)=default;
};
struct 方法说明材料 final {
    方法说明范围 范围;
    std::vector<方法说明关系> 各句;
    std::vector<基础数据::必要前提> 保护;
};
struct 待完善方法读回 final {
    基础数据::稳定码 头{};
    std::string 名称;
    方法说明范围 范围;
    std::vector<方法说明关系> 各句;
};

struct 新语言方法出处 final {
    基础数据::稳定码 自我, 原消息, 含义, 所求操作, 主体, 作用目标;
    std::int64_t 起点{}, 终点{};
    friend bool operator==(const 新语言方法出处&,const 新语言方法出处&)=default;
};
struct 新待学习方法索引项 final {
    基础数据::稳定码 节点;
    新语言方法出处 出处;
};
} // namespace 海中鱼巣
