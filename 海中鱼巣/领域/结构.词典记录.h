#pragma once
#include "结构.定键取证.h"
#include "词典.义项.h"
#include <array>

namespace 海中鱼巣 {
enum class 重构_词典接收阶段 : std::int64_t { 接收已发表=1, 动态已建立, 场景已挂接, 无需动态 };
enum class 重构_词典无变化原因 : std::int64_t { 无值变化, 无前态, 时间不递增 };
enum class 重构_查询时基 : std::int64_t { 实例绝对UTC=1, 抽象相对 };
struct 重构_词典续接 {
    基础数据::稳定码 身份, 前状态, 后状态, 动态;
    重构_词典接收阶段 阶段{};
    std::optional<重构_词典无变化原因> 原因;
};
struct 重构_查询来源 {
    基础数据::稳定码 场景, 调用来源;
    bool operator==(const 重构_查询来源&) const = default;
};
struct 重构_词典义项消息 {
    基础数据::稳定码 消息, 正文;
    词典义项材料 内容;
};
struct 重构_查询记录 {
    基础数据::稳定码 身份, 说话者;
    重构_查询来源 来源;
    std::string 语种, 词面, 批次, 原包;
    重构_查询时基 时基{};
    std::int64_t 纳秒{};
    新词典查阅结局 结局{};
    std::vector<重构_词典义项消息> 义项;
    std::optional<重构_词典续接> 续接;
};
struct 重构_查询结果 : 重构_结构回执 {
    std::optional<重构_查询记录> 信息;
    std::optional<std::size_t> 义项序;
    std::optional<重构_特征值回执> 正文回执;
};
class 重构_词典记录类 final {
    friend class 重构_世界树词典组合;
    using 码=基础数据::稳定码;
    using 组=基础数据::变化组;
    using 端=基础数据::端点;
    using 答=重构_结构回执;
    新_基础数据集* 库_{};
    std::array<码,32> 键_{};
    struct 原件 {
        重构_查询记录 查询;
        std::vector<基础数据::按码项> 退出;
        std::array<码,5> 续接字段{};
    };
    bool 核键(组&,答&) const;
    bool 定位(const 重构_查询来源&,码&,组&,答&) const;
    bool 读(码,码,原件&,组&,答&) const;
    // 只向同组的接收所有者提供局部槽。正文已经由V所有者核实。
    bool 准备(const 重构_查询记录&,组&,std::vector<基础数据::本片位置>&,答&) const;
    bool 初接(基础数据::本片位置,std::optional<码>,端,组&,答&) const;
    bool 续办(const 原件&,重构_词典接收阶段,std::optional<端>,
        std::optional<重构_词典无变化原因>,组&,答&) const;
    bool 准备退出(const 原件&,组&,答&) const;
public:
    bool 同库(const 新_基础数据集& 库) const noexcept { return &库==库_; }
    重构_结构回执 初始化(新_基础数据集&,重构_引导方式) noexcept;
};
}