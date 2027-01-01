#pragma once
#include "结构.状态.h"

namespace 海中鱼巣 {
enum class 重构_端态结论 {
    未核, 状态不足, 状态重复, 状态读取失败, 特征不一致, 场景不一致,
    时间不合法, 未知状态, 准确值未变化, 载体不一致, 端态符合
};
struct 重构_端态结果 : 重构_结构回执 {
    重构_端态结论 核验 = 重构_端态结论::未核;
    std::optional<std::array<重构_固定投影,2>> 两态;
};
struct 重构_动态身份 { 基础数据::稳定码 编码; };
struct 重构_原子动态投影 {
    重构_动态身份 动态;
    基础数据::稳定码 主题, 实例概念;
    std::array<重构_固定投影,2> 两态;
};
struct 重构_原子动态结果 : 重构_结构回执 { std::optional<重构_原子动态投影> 信息; };
enum class 重构_期间核验 { 未核, 成员不足, 成员重复, 跨场景, 跨主体, 通道断裂, 类型不足, 符合 };
struct 重构_串行通道 {
    基础数据::稳定码 特征, 特征类型;
    std::vector<重构_原子动态投影> 成员;
};
struct 重构_时点 {
    基础数据::稳定码 状态, 特征类型;
};
struct 重构_强时间组 {
    std::int64_t 实例绝对UTC纳秒;
    std::vector<重构_时点> 同刻;
};
struct 重构_跨类型时间对 {
    重构_时点 前, 后;
    std::int64_t 时间差纳秒;
    bool 已饱和;
};
struct 重构_复合期间 {
    基础数据::稳定码 主题, 场景;
    std::vector<重构_串行通道> 通道;
    std::vector<重构_强时间组> 时间组;
    std::vector<重构_跨类型时间对> 时间对;
};
struct 重构_期间结果 : 重构_结构回执 {
    重构_期间核验 核验=重构_期间核验::未核;
    std::optional<重构_复合期间> 信息;
};
struct 重构_时间结果 {
    基础数据::稳定码 特征,比较类型,准确域;
};
struct 重构_复合投影 {
    重构_动态身份 身份;
    基础数据::稳定码 实例概念,计量;
    重构_复合期间 期间;
    std::vector<重构_时间结果> 结果;
};
struct 重构_复合结果 : 重构_结构回执 {
    std::optional<重构_复合投影> 信息;
    std::optional<重构_动态身份> 已发表身份;
};
class 重构_动态类 final {
    friend class 重构_世界树变化组合;

    重构_期间结果 期间(基础数据::稳定码,基础数据::稳定码,std::span<const 重构_动态身份>,基础数据::变化组*) const noexcept;
    重构_复合结果 复合(重构_特征值类*,const struct 重构_加工服务&,基础数据::稳定码,基础数据::稳定码,
        std::span<const 重构_动态身份>,基础数据::稳定码) const noexcept;
    重构_原子动态结果 读原子(重构_动态身份,基础数据::变化组*,基础数据::稳定码*) const noexcept;
    friend class 重构_关系概念类;
    bool 签发连接(重构_规范连接, 重构_连接签名&, 基础数据::变化组&, 重构_结构回执&) const;
    friend class 重构_因果类;
    static 基础数据::读取项 发生边项(基础数据::稳定码);
    static bool 核发生边(const std::vector<基础数据::命中>&, 基础数据::稳定码, 基础数据::稳定码&, 重构_结构回执&);
    基础数据::读取项 前态项(基础数据::稳定码) const;
    bool 核前态(const std::vector<基础数据::命中>&, 基础数据::稳定码, 重构_状态身份, 重构_结构回执&) const;
    void 参加计入(基础数据::稳定码, 基础数据::稳定码, 基础数据::端点, 基础数据::变化组&) const;
    friend class 重构_场景类;
    bool 参加原子变化(struct 重构_变化参与&) const;
    void 登记概念(重构_变化参与&) const;
    const 重构_状态类& 状态_;
public:
    explicit 重构_动态类(const 重构_状态类& 状态) noexcept : 状态_(状态) {}
    重构_原子动态结果 按码读取原子动态(重构_动态身份) const noexcept;
    重构_期间结果 读取复合期间(基础数据::稳定码 主题,基础数据::稳定码 场景,
        std::span<const 重构_动态身份> 成员) const noexcept;
    重构_复合结果 建立复合动态(重构_特征值类&,const 重构_加工服务& 服务,基础数据::稳定码 主题,基础数据::稳定码 场景,
        std::span<const 重构_动态身份> 成员) const noexcept;
    重构_复合结果 按码读取复合动态(const 重构_加工服务&,重构_动态身份) const noexcept;
    重构_端态结果 核原子端态(重构_状态身份 前, 重构_状态身份 后) const noexcept;
};
} // namespace 海中鱼巣
