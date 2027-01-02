#pragma once
#include "../核心/新_基础数据集.数据.h"
#include <cstdint>

namespace 海中鱼巣 {
enum class 新任务工作种类 : std::uint8_t {
    查找方法 = 1,
    检查条件 = 2,
    执行本能动作 = 3,
    获取本能结果 = 4,
    读取任务调度材料 = 5,
    检测本能结果 = 6,
    执行最终服务消费 = 7,
    执行任务贡献治理 = 8,
    筹办前置语言输入 = 9,
    续接本能执行 = 10,
    筹办来话模式段 = 11,
    办理服务反馈 = 12, 因果只读计算 = 13
};

struct 重构_结构回执;
struct 重构_承接输入;
struct 重构_任务现态;
struct 重构_调度读取;
struct 重构_调度工作域;
struct 重构_表达条件结果;
struct 重构_方法登记环境;
struct 重构_表达配对;
struct 重构_窗口出站环境;
struct 重构_窗口消息结果;
struct 重构_取得工作结果;
struct 重构_前驱环境;
struct 重构_引述成文;
struct 重构_询问筹办据;
class 新_任务工作线程类 final {
    static 重构_结构回执 运行查词(const 重构_承接输入&,struct 重构_执行事实&,
        struct 重构_查词调用&,std::int64_t,struct 重构_查阅回执&) noexcept;
    static 重构_结构回执 运行询问(struct 重构_询问调用&);
    static 重构_结构回执 交付询问筹办(const 重构_承接输入&,重构_调度工作域&,const 重构_调度读取&,
        const 重构_方法登记环境&,const 重构_引述成文&,重构_询问筹办据&) noexcept;
    static 重构_取得工作结果 读取取得候选(const 重构_前驱环境&,const 重构_方法登记环境&,
        重构_调度工作域&,const 重构_调度读取&,const 重构_任务现态&,基础数据::稳定码 涉及={}) noexcept;
    static 重构_表达条件结果 核表达直接条件(const 重构_方法登记环境&,const struct 重构_候选方法材料&,
        const 重构_窗口出站环境&,const struct 重构_内窗参与&,基础数据::变化组&) noexcept;
    static 重构_窗口消息结果 独读表达设备结果(const 重构_窗口出站环境&,
        基础数据::稳定码 表达需求,基础数据::稳定码 输出) noexcept;
    static 重构_结构回执 核调度现态(const 重构_承接输入&,const 重构_任务现态&,重构_任务现态&) noexcept;
    static 重构_结构回执 读取调度工作(const 重构_承接输入&,重构_调度工作域&,const 重构_调度读取&,重构_任务现态&) noexcept;
    friend class 新_任务管理线程类;
    新_任务工作线程类() = delete;
};
} // namespace 海中鱼巣
