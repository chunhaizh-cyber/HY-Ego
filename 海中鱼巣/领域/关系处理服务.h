
#pragma once

#include "关系处理.数据.h"
#include "消息交互.数据.h"

namespace 海中鱼巣 {
class 关系概念类;
class 新_存在类;
class 新_特征类;
class 新_需求类;
class 新_任务类;
class 新_方法类;
class 新_因果类;
class 新_特征值类;
class 新_状态类;
class 新_动态类;
class 新_场景类;
class 概念_名称关系类;
class 概念_二次特征类;
class 新_词类;
class 正式信息参数读取接口;
class 新_自然语言世界树类;
class 新_语言类;
class 新语言分界消息读取接口;

enum class 外设消息关系字段 : std::uint8_t { 窗口, 来源, 正文, 场景, 回应输出, 发送对应输出, 同窗说话者, 同窗受话者 };
struct 外设消息关系投影 final {
    统一关系状态 状态 = 统一关系状态::依赖未就绪;
    std::optional<统一关系参数值> 材料;
    std::vector<基础联合节点快照> 保护;
};
struct 外设正式窗口关系投影 final {
    统一关系状态 状态 = 统一关系状态::依赖未就绪;
    稳定编码 窗口, 场景;
    统一关系宿主窗口键 键;
    std::vector<基础联合节点快照> 保护;
    std::optional<稳定编码> 接收数量特征, 外设对端;
};
struct 外设正式临时场景关系投影 final {
    统一关系状态 状态 = 统一关系状态::依赖未就绪;
    稳定编码 临时场景, 自我, 本窗对端;
    std::vector<基础联合节点快照> 保护;
};
// 领域服务由外设实施方注入只读读口，不反向依赖业务实现。
class 外设消息关系读取接口 {
public:
    virtual ~外设消息关系读取接口() = default;
    virtual 新外设消息保护结果 读取消息保护(稳定编码) const noexcept = 0;
    virtual 新外设消息保护结果 读取关联问题输出保护(稳定编码) const noexcept = 0;
    virtual 外设消息关系投影 读取正式消息关系字段(稳定编码,外设消息关系字段) const noexcept = 0;
    virtual 外设消息关系投影 核消息字段角色材料(外设消息关系字段,稳定编码) const noexcept = 0;
    virtual 外设正式窗口关系投影 读取正式网页确认原窗保护(稳定编码) const noexcept = 0;
    virtual 外设正式临时场景关系投影 读取确认临时场景关系保护(
        稳定编码, std::optional<稳定编码>) const noexcept = 0;
    virtual 外设正式窗口关系投影 读取正式接收数量变化窗口保护(稳定编码 原消息,稳定编码 指定变化) const noexcept = 0;
    virtual 外设正式窗口关系投影 读取正式窗口关系保护(稳定编码,bool 按场景) const noexcept = 0;
    virtual 外设消息关系投影 判断正式窗口接收数量状态(稳定编码 窗口,稳定编码 状态) const noexcept = 0;
    virtual 外设消息关系投影 判断正式窗口当前消息(稳定编码 窗口,统一关系当前消息方向,稳定编码 消息,
        std::optional<稳定编码> 指定集合材料 = std::nullopt) const noexcept = 0;
};

class 自我场景关系读取接口 {
public:
    virtual ~自我场景关系读取接口() = default;
    virtual 统一关系状态 判断正式自我场景(稳定编码,稳定编码,bool 原场景,
        std::vector<基础联合节点快照>&) const noexcept = 0;
};

class 新_模拟世界类;
class 词典材料类;
class 关系处理服务 final {
public:
    关系处理服务(const 关系概念类& 登记, const 新_存在类& 存在, const 新_特征类& 特征,
        const 新_需求类* 需求 = nullptr, const 新_任务类* 任务 = nullptr,
        const 外设消息关系读取接口* 外设 = nullptr, const 新_状态类* 状态 = nullptr, const 新_动态类* 动态 = nullptr, const 新_场景类* 场景 = nullptr, const 概念_名称关系类* 名称 = nullptr, const 新_词类* 词 = nullptr, const 新_方法类* 方法 = nullptr, const 新_场景类* 治理场景 = nullptr, const 自我场景关系读取接口* 自我场景 = nullptr, const 新_因果类* 因果 = nullptr, const 新_特征值类* 特征值 = nullptr, const 正式信息参数读取接口* 正式信息 = nullptr,
        const 概念_二次特征类* 二次定义 = nullptr, const 新_自然语言世界树类* 语言世界 = nullptr, const 新_语言类* 语言 = nullptr, const 新语言分界消息读取接口* 分界消息 = nullptr) noexcept
        : 登记_(登记), 存在_(存在), 特征_(特征), 需求_(需求), 任务_(任务), 外设_(外设), 状态_(状态), 动态_(动态), 场景_(场景), 名称_(名称), 词_(词), 方法_(方法), 治理场景_(治理场景), 自我场景_(自我场景), 因果_(因果), 特征值_(特征值), 正式信息_(正式信息), 二次定义_(二次定义), 语言世界_(语言世界), 语言_(语言), 分界消息_(分界消息) {}


    // 仅读取来源所有者已开放的当次范围。调用方在正式采用前须重核返回读据。
    static 场景成员视图结果 读取场景成员视图(const 新_场景类&, 关系视图范围,
        std::optional<稳定编码> 指定存在 = std::nullopt) noexcept;
    关系视图结果 读取关系视图(const 关系视图请求&) const noexcept;
    // 同一正式关系的多个筛选范围。只从所选存在角色收集身份。
    关系视图计数结果 统计关系视图对象(const std::vector<关系视图请求>&,
        std::int64_t 计数位) const noexcept;

    统一关系使用结果 形成关系使用(稳定编码, std::vector<统一关系绑定>) const noexcept;
    // 含义绑定只校验已知材料和正式读据，保留未定外参。实际求值仍须通过使用入口的前提。
    // 本体读口类型判定；用于正式表达模板准入，不查询任何领域事实。
    static bool 是存在实例归类定义(const 统一关系定义项&);
    统一关系使用结果 核验含义已知外参(稳定编码, std::vector<统一关系绑定>) const noexcept;

    统一关系处理结果 补全关系参数(const 统一关系使用&, std::int64_t 角色位) const noexcept;
    统一关系处理结果 读取关系候选(const 统一关系使用&) const noexcept;
    统一关系处理结果 判断关系(const 统一关系使用&) const noexcept;

    // 内部只读衔接：给定关系与已登记句型身份，以正式槽位选择既有判断或补全。
    // 陈述只核对句型和正式角色，不判断或采用事实。
    统一关系使用结果 核验已登记陈述外参(稳定编码 关系,稳定编码 句型,
        std::vector<统一关系绑定> 实参) const noexcept;
    统一关系处理结果 按已登记句型读取(稳定编码 关系, 稳定编码 句型,
        std::vector<统一关系绑定> 输入, const 新_模拟世界类* 本次模拟 = nullptr,
        const 词典材料类* 正式词典材料 = nullptr) const noexcept;

private:
    friend class 抽象材料加工;
    static 统一关系状态 统计整体成员(const class 抽象材料加工&,
        std::optional<std::int64_t>& 数量, bool& 跨范围重叠) noexcept;
    统一关系使用结果 核验外参(稳定编码, std::vector<统一关系绑定>, bool 要求使用前提) const noexcept;
    统一关系处理结果 执行(const 统一关系使用&,
        bool 判断, std::optional<std::int64_t> 待补位, const 新_模拟世界类* 本次模拟 = nullptr,
        const 词典材料类* 正式词典材料 = nullptr) const noexcept;

    const 关系概念类& 登记_;
    const 新_存在类& 存在_;
    const 新_特征类& 特征_;
    const 新_需求类* 需求_;
    const 新_任务类* 任务_;
    const 外设消息关系读取接口* 外设_;
    const 新_状态类* 状态_;
    const 新_动态类* 动态_;
    const 新_场景类* 场景_;
    const 概念_名称关系类* 名称_;
    const 新_词类* 词_;
    const 新_方法类* 方法_;
    const 新_场景类* 治理场景_;
    const 自我场景关系读取接口* 自我场景_;
    const 新_因果类* 因果_;
    const 新_特征值类* 特征值_;
    const 正式信息参数读取接口* 正式信息_;
    const 概念_二次特征类* 二次定义_;
    const 新_自然语言世界树类* 语言世界_;
    const 新_语言类* 语言_;
    const 新语言分界消息读取接口* 分界消息_;
};
} // namespace 海中鱼巣
