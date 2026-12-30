#pragma once
#include "结构.存在.h"

namespace 海中鱼巣 {
enum class 重构_传输阶段 { 来话, 入队, 领取, 完整写出, 窗口确认 };
enum class 重构_消息方向 : std::int64_t { 接收=1, 发送=2, 输出=3 };
struct 重构_传输凭据 {
    重构_传输阶段 阶段{};
    std::uint64_t 序号{};
    std::string 正文;
    基础数据::稳定码 输出{}, 回应输出{}, 绑定人{}, 表达需求{}, 答复原消息{}, 答复正式表达{};
    std::int64_t 时间{};
};
struct 重构_窗口消息 {
    基础数据::稳定码 身份{},场景{},窗口{},原文{},关联输出{},绑定人{},表达需求{},答复原消息{},答复正式表达{};
    重构_消息方向 方向{};
    std::uint64_t 序号{};
    std::int64_t 时间{},收件时间{};
    std::string 正文;
};
enum class 重构_消息待办 { 无, 上层关联核交, 收发数量内容同步 };
struct 重构_窗口消息结果 : 重构_结构回执 {
    std::optional<重构_窗口消息> 信息;
    std::optional<重构_传输阶段> 已核阶段;
    重构_消息待办 待办{};
    std::optional<重构_保存结果> 保存;
    基础数据::稳定码 后态{},动态{};
};
class 重构_窗口消息类 final {
    friend class 新_外设世界树类;
    using 码=基础数据::稳定码;
    新_基础数据集* 库_{};
    std::array<码,22> 键_{};
    bool 核键(基础数据::变化组&,重构_结构回执&) const;
    bool 定位(const 重构_外设窗口&,重构_消息方向,std::uint64_t,码&,基础数据::变化组&,重构_结构回执&) const;
    bool 核消息(const 重构_外设窗口&,码,const 重构_特征值类&,重构_窗口消息&,
        基础数据::变化组&,重构_结构回执&) const;
    重构_窗口消息结果 签发(const 重构_存在类&,const 重构_组成服务&,重构_特征值类&,
        const 重构_加工服务&,const 重构_外设窗口&,const 重构_传输凭据&) const noexcept;
public:
    重构_结构回执 初始化(新_基础数据集&,重构_引导方式) noexcept;
    重构_窗口消息结果 按码读取(const 重构_存在类&,const 重构_组成服务&,
        const 重构_特征值类&,码 场,码 消息) const noexcept;
};
}