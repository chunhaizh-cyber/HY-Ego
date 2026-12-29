#pragma once
#include "结构.定键.h"

namespace 海中鱼巣 {
// 具名选择由正式所有者解释。编号只在所有者内唯一。
enum class 重构_关系所有者 : std::int64_t { 存在 = 1, 场景, 特征, 状态, 动态, 底册, 信息级 };
struct 重构_规范连接 {
    重构_关系所有者 所有者;
    std::int64_t 选择器;
    bool operator==(const 重构_规范连接&) const = default;
};
enum class 重构_关系参数类 : std::int64_t { 存在 = 1, 实例特征, 场景, 特征概念, 状态, 存在概念, 动态, 动态概念, 任务, 方法, 词条 };
enum class 重构_关系参数位 : std::int64_t {
    整体 = 1, 部分, 持有者, 所持特征, 父场景, 子场景, 直接场景, 成员, 特征, 所属概念, 固定态, 原特征, 实例存在, 所属存在概念, 发生场景, 挂接状态,
    挂接动态, 原子动态, 前状态, 后状态, 动态记录, 主题存在, 实例类别, 声明角色
};
enum class 重构_关系方向 : std::int64_t { 源 = 1, 目标 };
enum class 重构_连接约束 : std::int64_t {
    同场不同体且唯一父 = 1, 唯一持有且同类型唯一, 同世界直接层级, 同世界直接成员, 唯一所属概念, 固定态唯一特征, 唯一存在概念, 唯一发生场景,
    同特征有序前态, 同特征有序后态, 唯一主题, 已绑定实例归类, 按底册限定, 宿主共享分项独立
};
struct 重构_连接参数 {
    重构_关系参数位 角色;
    重构_关系参数类 类型;
    重构_关系方向 方向;
    基础数据::稳定码 范围;
    std::int64_t 最少 = 1, 最多 = 1;
    std::string 局部名;
    bool 对外=true;
    基础数据::稳定码 子定义{};
    bool operator==(const 重构_连接参数&) const = default;
};
struct 重构_边连接 {
    基础数据::边类 边;
    std::int64_t 角色;
    bool operator==(const 重构_边连接&) const = default;
};
enum class 重构_定义层 { 声明, 信息级 };
enum class 重构_关系判断 { 存在归类 };
struct 重构_连接签名 {
    重构_规范连接 选择;
    std::string 来源;
    std::variant<重构_边连接, 基础数据::稳定码, 重构_关系判断, 重构_定义层> 连接;
    重构_连接约束 约束;
    std::vector<重构_连接参数> 参数;
    std::string 正式编号;
    bool operator==(const 重构_连接签名&) const = default;
};

namespace 连接内部 {
inline bool 核范围(新_基础数据集& 库, const char* 名, const char* 类名, 基础数据::稳定码 类型键,
    基础数据::稳定码& 根, 基础数据::变化组& 组, 重构_结构回执& 回) {
    using namespace 基础数据;
    using namespace 定键内部;
    std::array<稳定码,2> 键{};
    const std::array<const char*,2> 名组{名, 类名};
    if (!初始化键(库, 重构_引导方式::原库重开, 名组, 键, 回)) return false;
    读取请求 求;
    求.项 = {标记项(名), 标记项(类名), 读取项{宿主字段项{键[0], 类型键}},
        读取项{邻接项{键[0], 方向::入向, 边类::父子}}};
    读取结果 读;
    if (!取保护(库, 求, 读, 组, 回) || !正确标记(读.逐项[0], 名, 键[0], 回)
        || !正确标记(读.逐项[1], 类名, 键[1], 回)
        || !核引用(读.逐项[2], 键[0], 类型键, 键[1], 回)) return false;
    if (!读.逐项[3].empty()) { 回.状态 = 判::损坏; return false; }
    根 = 键[0];
    return true;
}
}
} // namespace 海中鱼巣
