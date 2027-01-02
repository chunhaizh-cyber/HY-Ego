#pragma once
#include <memory>
#include "世界树.引用组合.h"
#include "../领域/结构.词典记录.h"
#include "../领域/结构.词典材料.h"

namespace 海中鱼巣 {
struct 重构_词典读口 {
    const 重构_词典记录类& 记录;
    const 重构_存在类& 存在;
    const 重构_组成服务& 服务;
    const 重构_特征值类& 值;
};
struct 重构_词典入口 {
    基础数据::稳定码 所在场景,资源,批次特征,定位特征,外设场景;
    std::string 批次;
};
struct 重构_词典入口结果 : 重构_结构回执 {
    std::optional<重构_词典入口> 信息;
    基础数据::变化组 保护;
};
// 原调用的检索与新回执复核分开，前者不打开词典，不以现包重算历史。
class 重构_世界树词典组合 final {
    using 码=基础数据::稳定码;
    friend class 词典本能运行服务;
    friend class 重构_任务承接;
    // 仅由原本能运行服务在取得实际调用来源、原批次及提供者后提交。
    class 批据 final {
        friend class 重构_世界树词典组合;
        std::optional<重构_查询记录> 已查;
        std::shared_ptr<const class 离线词典数据源> 所用;
    public:
        批据()=default;
        bool 有副本() const noexcept {return 已查.has_value();}
        批据(const 批据&)=delete;
        批据& operator=(const 批据&)=delete;
    };
    static 重构_查询结果 接收(批据&,const 重构_词典读口&,重构_特征值类&,const 重构_查询来源&,
        const std::string&,const std::string&,const std::string&,const std::string&,
        const std::shared_ptr<const class 离线词典数据源>&) noexcept;
    static 重构_查询结果 续接(const 重构_词典读口&,const 重构_加工服务&,码) noexcept;
    static 重构_内部词典结果 读材料(const 重构_词典读口&,const 重构_词典材料类&,码,基础数据::变化组*) noexcept;
    struct 采用片 {
        std::optional<码> 前;
        std::optional<基础数据::端点> 后,动态;
        std::optional<std::int64_t> 原因;
    };
    static bool 准备采用(const 重构_词典读口&,const 重构_词典材料类&,码,码,码,码,码,
        采用片&,基础数据::变化组&,重构_结构回执&);
    static bool 续接采用(const 重构_词典读口&,const 重构_加工服务&,码,码,码,码,码,码,码,
        采用片&,基础数据::变化组&,重构_结构回执&);
    static bool 核接收(const 重构_词典读口&,const 重构_外设来源信息&,const 重构_查询记录&,
        重构_值史投影&,std::optional<重构_固定投影>&,基础数据::变化组&,重构_结构回执&);
    static 重构_查询结果 取(const 重构_词典读口&,码,码,const 重构_查询来源*,
        const 重构_查询记录*,基础数据::变化组* = nullptr) noexcept;
    // 仅随原执行所有者的首次结果持有参与。返回空端点只允许正式未命中。
    static bool 准备材料(const 重构_词典读口&,const 重构_词典材料类&,码 语言场景,码 资源,码 释义语言,
        const struct 重构_词条键&,const 重构_查询记录&,基础数据::变化组&,
        std::optional<基础数据::端点>&,重构_结构回执&);
public:
    // 在场资源与外设说话者分属两棵树，仅沿既有定位特征核对。
    static 重构_词典入口结果 定位入口(const 重构_词典读口&,码 所在场景,码 执行者,码 外设场景) noexcept;
    static 重构_内部词典结果 按材料读取(const 重构_词典读口&,const 重构_词典材料类&,码) noexcept;
    // 核同内部根材料和实际外设首查的每个义项；仅在递归取材需要原查询时使用。
    static 重构_内部词典结果 核查阅出处(const 重构_词典读口&,const 重构_词典材料类&,码,码 主动作) noexcept;
    static 重构_查询结果 按调用读取(const 重构_词典读口&,const 重构_查询来源&) noexcept;
    static 重构_查询结果 按记录读取(const 重构_词典读口&,码) noexcept;
    static 重构_查询结果 按义项读取(const 重构_词典读口&,码) noexcept;
    static 重构_查询结果 核原回执(const 重构_词典读口&,const 重构_查询记录&) noexcept;
};
}