#pragma once
#include "结构.关系合同.h"
#include "结构.特征.h"

namespace 海中鱼巣 {
struct 重构_状态身份 { 基础数据::稳定码 编码; };
struct 重构_场景状态结果 : 重构_结构回执 {
    std::optional<std::vector<重构_状态身份>> 身份组;
};
struct 重构_固定投影 {
    重构_状态身份 状态;
    重构_特征身份 特征;
    std::optional<重构_准确值载体> 固定值;
    std::int64_t 实例绝对UTC纳秒, 首次形成UTC纳秒, 引用计数;
    基础数据::稳定码 发生场景, 挂接;
};
struct 重构_固定结果 : 重构_结构回执 {
    std::optional<重构_固定投影> 信息;
};
struct 重构_值史状态 {
    重构_值史投影 值史;
    std::vector<重构_固定投影> 状态组;
};
struct 重构_值史状态组结果 : 重构_结构回执 {
    std::optional<std::vector<重构_值史状态>> 信息;
};
class 重构_场景类;
class 重构_状态类 final {
    friend class 重构_世界树引用组合;
    friend class 重构_世界树词典组合;
    friend class 重构_世界树变化组合;

    friend class 重构_任务承接;
    friend class 重构_窗口消息类;
    friend class 重构_任务类;
    bool 追加队列态(const 重构_固定投影&,基础数据::写入内容,std::int64_t,基础数据::本片位置&,
        基础数据::变化组&,重构_结构回执&) const;
    bool 调整续接计数(const 重构_固定投影&,std::int64_t,基础数据::变化组&,重构_结构回执&) const;
    bool 准备队列态(const 重构_固定投影&,基础数据::写入内容,std::int64_t,基础数据::本片位置&,
        基础数据::变化组&,重构_结构回执&) const;
    friend class 重构_方法登记;
    bool 参加方法(struct 重构_治理参与&) const;
    friend class 重构_关系概念类;
    bool 签发连接(重构_规范连接, 重构_连接签名&, 基础数据::变化组&, 重构_结构回执&) const;
    bool 参加颜色(struct 重构_颜色参与&) const;
    新_基础数据集& 库_;
    const 重构_场景类& 场景_;
    std::array<基础数据::稳定码, 7> 键_{};
    bool 就绪_ = false;
    friend class 重构_词条类;
    friend class 重构_场景类;
    friend class 重构_存在类;
    基础数据::读取项 状态类型范围() const;
    bool 核状态类型(const std::vector<基础数据::命中>&,基础数据::稳定码&,重构_结构回执&) const;
    friend class 重构_动态类;
    bool 取直属状态(基础数据::稳定码, std::vector<重构_固定投影>&, 基础数据::变化组&, 重构_结构回执&) const;
    bool 读取固定组(std::span<const 重构_状态身份>, std::span<重构_固定投影>, 重构_结构回执&, 基础数据::变化组* = nullptr) const;
    bool 追加引用状态(基础数据::稳定码, 基础数据::稳定码, 基础数据::稳定码, 基础数据::稳定码,
        std::int64_t, 重构_固定投影&, std::size_t&, 基础数据::变化组&, 重构_结构回执&) const;
    void 参加数值首态(基础数据::端点, 基础数据::端点, std::int64_t,
        std::int64_t, 基础数据::变化组&) const;
    void 参加首次(基础数据::端点, 基础数据::端点, 基础数据::端点,
        std::int64_t, 基础数据::变化组&) const;
    void 参加固定态(基础数据::端点, 基础数据::端点, std::optional<基础数据::端点>,
        std::int64_t, 基础数据::变化组&, std::int64_t = 1) const;
    基础数据::本片位置 准备固定态(基础数据::端点, std::optional<基础数据::端点>,
        std::int64_t, 基础数据::变化组&, std::int64_t) const;
    bool 增引原态(struct 重构_变化参与&, 基础数据::稳定码, std::int64_t) const;
public:
    重构_状态类(新_基础数据集& 库, const 重构_场景类& 场景) noexcept : 库_(库), 场景_(场景) {}
    重构_状态类(const 重构_状态类&) = delete;
    重构_状态类& operator=(const 重构_状态类&) = delete;
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_值史状态组结果 读取值史状态组(const 重构_特征类&, const 重构_特征概念类&,
        const 重构_特征值类&, std::span<const 重构_特征身份>) const noexcept;
    重构_固定结果 读取固定投影(重构_状态身份) const noexcept;
};
} // namespace 海中鱼巣
