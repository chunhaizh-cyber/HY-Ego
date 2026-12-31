#pragma once
#include "结构.场景.h"
#include "结构.不可变材料.h"
#include <algorithm>

namespace 海中鱼巣 {
// 单个调用期的所有者协作材料。只有写入端点能引用本片位置。
struct 重构_变化参与 {
    using 码 = 基础数据::稳定码;
    using 端 = 基础数据::端点;
    using 位 = 基础数据::本片位置;
    using 结 = 重构_结构结论;
    新_基础数据集& 库;
    const 重构_加工服务& 服务;
    const std::array<码,16>& 键;
    重构_结构回执& 回;
    码 场, 类型, 上位;
    码 类型键{键[13]};
    基础数据::变化组 组{};
    // 借用当轮已核固定态，发起下一次改变前由持有者保证容器稳定。
    struct {
        std::span<const 重构_固定投影> 状态组{};
        std::optional<码> 动态{};
        std::optional<重构_概念身份> 实例概念{};
        std::optional<重构_基础条件> 条件{};
    } 原段{};
    std::size_t 后序{1};
    端 后态{}, 动态{}, 定义{};
    bool 新建{}, 改变{};
    std::int64_t 时间{};
    码 主体{场};
    bool 拒(结 状态 = 结::损坏);
    bool 读(const 基础数据::读取请求& 求, 基础数据::读取结果& 结果);
    bool 取字段(码 本, std::initializer_list<码> 列, 基础数据::读取结果& 结果);
    const 基础数据::字段关系* 字(const 基础数据::读取结果& 读回, std::size_t i, 码 本, 码 名);
    bool 引(const 基础数据::读取结果& 读回, std::size_t i, 码 本, 码 名, 码& 目标, 码* 字号 = nullptr);
    bool 核(const 基础数据::读取结果& 读回, std::size_t i, 码 本, 码 名, 码 目标);
    bool 数(const 基础数据::读取结果& 读回, std::size_t i, 码 本, 码 名, std::int64_t& 目标);
    bool 等(const 基础数据::读取结果& 读回, std::size_t i, 码 本, 码 名, std::int64_t 值);
    bool 父(码 本, 码 上, std::int64_t 角色);
    位 建(端 父点, std::int64_t 角色);
    void 加(端 本, 码 名, 端 值);
    void 记(端 本, 码 名, std::int64_t 值);
    void 改(码 字号, 基础数据::写入内容 值);
};
} // namespace 海中鱼巣
