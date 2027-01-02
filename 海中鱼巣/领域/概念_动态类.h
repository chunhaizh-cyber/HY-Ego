#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include "新_状态类.h"
#include "新_特征值类.h"
#include "概念_特征类.h"
#include "概念_二次特征类.h"
#include "动作概念.只读投影合同.h"

namespace 海中鱼巣 {

class 概念_存在类;
class 新_方法类;
struct 新事实追加保护增量;

enum class 动态概念种类 : std::uint8_t {
    实例 = 1,
    聚合 = 2
};

// 定义类别与实例/共享抽象程度是不同维度。
enum class 动态概念定义类别 : std::int64_t { 变化 = 1, 动作 = 2 };

// 已采用的前、后值域由特征概念承载。缺少某一侧表示该侧没有值域约束。
struct 动态概念状态项 final {
    稳定编码 特征类型概念节点;
    std::optional<稳定编码> 前值域概念节点;
    std::optional<稳定编码> 后值域概念节点;
    // 实例概念保留准确时长；上位概念为空表示不限定具体时长。
    std::optional<std::int64_t> 相对纳秒;
    friend bool operator==(const 动态概念状态项&,
        const 动态概念状态项&) = default;
};

// 动态概念自身保存的可复用变化特征。实例概念保留来源状态；后续由
// 多个实例抽象出的概念可以省略具体来源，但类型、结果和值域仍须完整。
struct 动态概念特征项 final {
    std::int64_t 状态间位置 = 0;
    稳定编码 二次特征类型概念节点;
    // 实例概念保留准确结果；聚合概念只保存结果值域。
    std::optional<std::int64_t> 准确结果;
    稳定编码 结果值域概念节点;
    std::optional<稳定编码> 前来源状态节点;
    std::optional<稳定编码> 后来源状态节点;
    friend bool operator==(const 动态概念特征项&,
        const 动态概念特征项&) = default;
};

struct 动态概念信息 final {
    稳定编码 节点;
    动态概念种类 种类 = 动态概念种类::实例;
    std::optional<稳定编码> 对应动态节点;
    std::vector<动态概念状态项> 状态变化组;
    std::vector<动态概念特征项> 动态特征组;
    std::vector<稳定编码> 上位概念组;
    std::vector<稳定编码> 下位概念组;
    动态概念定义类别 定义类别 = 动态概念定义类别::变化;
    std::optional<动作概念定义> 动作定义;
    std::vector<稳定编码> 名称关系;
    // 显式模式的同一主体角色范围；实例的主体仍由原动态提供。
    std::optional<稳定编码> 主体范围;
    friend bool operator==(const 动态概念信息&,
        const 动态概念信息&) = default;
};
enum class 动作概念定义保护状态 : std::uint8_t { 已读取=1,概念不存在,前提已变化,待完善 };
struct 动作概念定义保护结果 final {
    动作概念定义保护状态 状态=动作概念定义保护状态::概念不存在;
    std::optional<动态概念信息> 信息;
    std::vector<基础联合节点快照> 完整保护组;
    // 7190 §1.2、5350 §2.4。精确声明链接不含经验、配对或本次执行资格。
    std::vector<稳定编码> 本能声明方法组;
};

enum class 动态概念操作状态 : std::uint8_t {
    已建立 = 1,
    已复用 = 2,
    已更新 = 3,
    无变化 = 4,
    无共同点 = 5,
    入口拒绝 = 6,
    状态不足 = 7,
    状态不一致 = 8,
    来源不足 = 9,
    特征概念不存在 = 10,
    值域概念不存在 = 11,
    概念不存在 = 12,
    层级不成立 = 13,
    会形成环 = 14,
    结构不一致 = 15,
    资源失败 = 16,
    状态数量不合法 = 17,
    已判断 = 18,
    前提变化 = 19
};

struct 动态概念建立结果 final {
    动态概念操作状态 状态 = 动态概念操作状态::入口拒绝;
    std::optional<稳定编码> 概念节点;
};

struct 动态概念聚合结果 final {
    动态概念操作状态 状态 = 动态概念操作状态::入口拒绝;
    std::optional<稳定编码> 聚合概念节点;
    std::vector<动态概念状态项> 共同状态变化组;
    std::vector<动态概念特征项> 共同动态特征组;
};

struct 动态概念包含结果 final {
    动态概念操作状态 状态 = 动态概念操作状态::入口拒绝;
    std::optional<bool> 包含;
};

// 全局基础数据集中的物理组织根。它不是动态概念。
extern 稳定编码 动态概念图根节点;

struct 待完善动态概念信息 final {
    稳定编码 节点,来源,词条;
    std::vector<稳定编码> 名称关系;
    基础联合节点快照 快照;
    bool 已明示动作 = false;
};
// 关联的物理读据只有概念对正式配对的引用。参数及适用限制沿同一配对和 M 读回。
enum class 动态实现状态 { 已读取, 尚无关联, 全部暂不可用, 待完善, 已关联, 已解除,
    无变化, 依据不符, 读取失败, 前提变化, 资源失败 };
struct 动态实现投影 final {
    稳定编码 概念, 方法;
    新方法有序参数规格 主体;
    新方法条件结果信息 分支;
    bool 实现已装配 = false;
    std::optional<新方法有序参数规格> 取材特征;
};
struct 动态实现读取结果 final {
    动态实现状态 状态 = 动态实现状态::读取失败;
    std::vector<动态实现投影> 关联组;
};

class 概念_动态类;

} // namespace 海中鱼巣
