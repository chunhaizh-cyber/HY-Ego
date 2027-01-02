#pragma once
#include "结构.定键取证.h"

namespace 海中鱼巣 {
namespace 学习治理内部 {
inline constexpr std::int64_t 所属角色 = 0x4C510001;
}
struct 重构_学习恢复据 {
    基础数据::稳定码 自我{},队列{},登记{};
    std::int64_t 权重{};
    std::uint64_t 号界{};
    std::vector<基础数据::稳定码> 记录,需求;
    struct 方法据 {
        基础数据::稳定码 登记{},直属{},头{},作用{},原需{},原任{};
        std::vector<基础数据::稳定码> 来源;
        bool operator==(const 方法据&) const = default;
    };
    std::vector<方法据> 方法;
    bool operator==(const 重构_学习恢复据&) const = default;
};
class 新_学习类 final {
    friend class 重构_停门装配;
    friend class 新_自我线程类;
    friend class 新_任务管理线程类;
    friend class 重构_任务承接;
    static 重构_结构回执 核交方法学习(class 重构_需求类&,const struct 重构_双根服务&,
        const struct 普通应用配置&,struct 重构_服务查找回执&,基础数据::变化组&,bool) noexcept;
    static 重构_结构回执 核交学习全集(新_基础数据集&,class 重构_需求类&,const struct 重构_双根服务&,
        const struct 普通应用配置&,bool,重构_学习恢复据&,struct 重构_双根&,基础数据::变化组* = nullptr) noexcept;
    struct 方法取材 {
        重构_学习恢复据::方法据 项;
        基础数据::稳定码 类型{},条件{};
        std::vector<基础数据::稳定码> 方案历史;
        bool operator==(const 方法取材&) const = default;
    };
    static 重构_结构回执 核学习范围(新_基础数据集&,重构_需求类&,const 重构_双根服务&,
        const 普通应用配置&,bool,重构_学习恢复据&,重构_双根&,基础数据::变化组*,
        基础数据::稳定码,方法取材*) noexcept;
    新_学习类() = delete;
};
} // namespace 海中鱼巣
