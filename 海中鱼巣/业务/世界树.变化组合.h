#pragma once
#include "../领域/结构.因果.h"

namespace 海中鱼巣 {
// 仅限授权覆盖整个直接组成的来源。空列表与未取得分开，保留每一条归属证据。
struct 重构_直接组成全集 {
    重构_尝试绑定 绑定;
    重构_存在身份 整体;
    std::vector<重构_组成信息> 成员;
};
struct 重构_组成全集结果 : 重构_结构回执 { std::optional<重构_直接组成全集> 信息; };
// 无状态。每次调用只使用本轮借用的所有者、前提和本片映射。
class 重构_世界树变化组合 final {
    friend class 重构_世界树引用组合;
    friend class 重构_世界树词典组合;
    friend class 重构_任务承接;
    friend class 重构_方法登记;
    friend class 新_学习类;
    static bool 核信息历史(const 重构_特征类&,const 重构_特征概念类&,基础数据::稳定码,
        基础数据::稳定码,std::vector<基础数据::稳定码>&,基础数据::变化组&,重构_结构回执&);
    重构_世界树变化组合() = delete;
    static 重构_加工结果 加工(const 重构_场景类&, const 重构_尝试绑定&, const 重构_加工服务&,
        std::optional<重构_颜色材料身份>, 基础数据::变化组* = nullptr, std::optional<重构_存在身份> = {},
        struct 重构_二值域据* 域据 = nullptr) noexcept;
    static bool 追加引用变化(const 重构_场景类&,const 重构_加工服务&,const 重构_状态类&,
        基础数据::稳定码,基础数据::稳定码,const 重构_固定投影&,基础数据::本片位置,std::int64_t,
        基础数据::本片位置&,基础数据::变化组&,重构_结构回执&,bool 数量=false);
    static bool 引用变化段(const 重构_场景类&,重构_变化参与&,const 重构_状态类&,bool,bool 暂持=false);
    static bool 组成动态(const 重构_场景类&, 重构_变化参与&, const 重构_组成服务&, bool);
    static bool 核写变化段(const 重构_场景类&, 重构_变化参与&, 重构_基础条件,bool 暂持=false);
    static 重构_经验结果 读定义(const 重构_因果类&, const 重构_场景类&, const 重构_加工服务&, 重构_因果身份,
        基础数据::变化组*) noexcept;
    static bool 核普通符合(const 重构_因果类&, const 重构_场景类&, const 重构_加工服务&,
        const 重构_单角色因果&, 基础数据::稳定码, 基础数据::变化组&, 重构_结构回执&);
    static bool 核来源(const 重构_因果类&, const 重构_场景类&, const 重构_加工服务&, const std::array<重构_形成输入,2>&,
        bool, 基础数据::变化组&, 重构_单角色因果&, std::array<基础数据::端点,2>&, 重构_结构回执&);
    static bool 核父链(const 重构_存在类&, const 重构_尝试绑定&, const 重构_组成服务&, 基础数据::稳定码, 基础数据::稳定码,
        基础数据::变化组&, 重构_结构回执&);
    static 重构_组成结果 组成(const 重构_存在类&, const 重构_尝试绑定&, const 重构_组成服务&, 重构_存在身份,
        std::optional<重构_存在身份>, 基础数据::变化组* = nullptr) noexcept;
    static 重构_解除结果 解除投影(const 重构_存在类&, const 重构_尝试绑定&, const 重构_组成服务&, 重构_存在身份, 基础数据::变化组*) noexcept;
    static 重构_复合结果 复合(const 重构_动态类&, 重构_特征值类*,const 重构_加工服务&,基础数据::稳定码,基础数据::稳定码,
        std::span<const 重构_动态身份>,基础数据::稳定码) noexcept;
public:
    static 重构_组成全集结果 读取直接组成全集(const 重构_存在类&,const 重构_尝试绑定&,
        const 重构_组成服务&,重构_存在身份,基础数据::变化组&) noexcept;
    static 重构_标量当前组结果 读取抽象工作量(const 新_基础数据集&,const 重构_存在类&,const 重构_尝试绑定&,
        const 重构_组成服务&,重构_存在身份,重构_特征身份,基础数据::变化组&) noexcept;
    static 重构_组成结果 建立首次组成(const 重构_存在类&, const 重构_尝试绑定&, const 重构_组成服务&,
        重构_存在身份 父, 重构_存在身份 子) noexcept;
    static 重构_组成结果 读取直接组成(const 重构_存在类&, const 重构_尝试绑定&, const 重构_组成服务&, 重构_存在身份 子) noexcept;
    static 重构_解除结果 读取解除结果(const 重构_存在类&, const 重构_尝试绑定&, const 重构_组成服务&, 重构_存在身份 子) noexcept;
    static 重构_解除结果 解除首次组成(const 重构_存在类&, const 重构_尝试绑定&, const 重构_组成服务&, 重构_存在身份 原父,
        重构_存在身份 子, 基础数据::稳定码 原关系) noexcept;
    static 重构_复合结果 建立复合动态(const 重构_动态类&, 重构_特征值类&,const 重构_加工服务& 服务,基础数据::稳定码 主题,基础数据::稳定码 场景,
        std::span<const 重构_动态身份> 成员) noexcept;
    static 重构_复合结果 按码读取复合动态(const 重构_动态类&, const 重构_加工服务&,重构_动态身份) noexcept;
    static 重构_发生结果 核发生输入(const 重构_因果类&, const 重构_场景类&, const 重构_尝试绑定&, const 重构_加工服务&,
        基础数据::稳定码 动态, std::span<const 重构_状态身份> 窗口) noexcept;
    static 重构_加工结果 写入抽象颜色(const 重构_场景类&, const 重构_尝试绑定&, const 重构_加工服务&, 重构_颜色材料身份) noexcept;
    static 重构_加工结果 读取抽象颜色(const 重构_场景类&, const 重构_尝试绑定&, const 重构_加工服务&) noexcept;
    static 重构_加工结果 写入成员颜色(const 重构_场景类&, const 重构_尝试绑定&, const 重构_加工服务&, 重构_存在身份, 重构_颜色材料身份) noexcept;
    static 重构_加工结果 读取成员颜色(const 重构_场景类&, const 重构_尝试绑定&, const 重构_加工服务&, 重构_存在身份) noexcept;
    static 重构_组成结果 读取组成变化(const 重构_存在类&, const 重构_尝试绑定&, const 重构_组成服务&, const 重构_加工服务&, 重构_存在身份) noexcept;
    static 重构_组成结果 变更组成(const 重构_存在类&, const 重构_尝试绑定&, const 重构_组成服务&, const 重构_加工服务&, 重构_存在身份,
        基础数据::稳定码, 重构_存在身份) noexcept;
    static 重构_经验结果 发布或复用经验因果(const 重构_因果类&, const 重构_场景类&, const 重构_加工服务&,
        const std::array<重构_形成输入,2>&) noexcept;
    static 重构_经验结果 登记普通符合(const 重构_因果类&, const 重构_场景类&, const 重构_加工服务&, 重构_因果身份,
        重构_形成输入) noexcept;
    // 只交付有同根计入证据的实际发生。是否为形成来源由返回定义中的原身份判定。
    static 重构_经验结果 读取已计入发生(const 重构_因果类&, const 重构_场景类&, const 重构_加工服务&,
        重构_因果身份, 基础数据::稳定码 动态) noexcept;
    static 重构_结构回执 反查经验结果(const 重构_因果类&,const 重构_场景类&,const 重构_加工服务&,
        基础数据::稳定码,std::vector<重构_单角色因果>&) noexcept;
    static 重构_经验结果 读取经验因果(const 重构_因果类&, const 重构_场景类&, const 重构_加工服务&, 重构_因果身份) noexcept;
};
} // namespace 海中鱼巣
