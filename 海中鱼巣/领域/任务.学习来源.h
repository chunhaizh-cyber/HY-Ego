#pragma once

#include "概念_特征类.h"
#include "学习.正式需求.h"
#include "学习.需求治理.h"

namespace 海中鱼巣 {
class 新_学习类;
class 新_存在类;
class 新_需求类;
class 新_任务类;
struct 新任务治理承接结果;
struct 新任务建立结果;
struct 新词典材料信息;

// 仅为任务所属反查提供物理身份，不能用作执行资格或服务贡献判断。
特征需求引用读取结果 读取任务来源需求身份(
    const 新_学习类*, const 新_存在类&, const 新_需求类&, 稳定编码) noexcept;

// 管理线程在邮箱锁外取得任务关联，不激活任务。
// 已在本次原承接中首建的 T/Vt 只能再作独立核读。
新任务治理承接结果 承接独立学习需求(新_任务类&, 稳定编码 D,
    const 新任务建立结果* 待核首建=nullptr) noexcept;

enum class 新任务状态 : std::int64_t;
enum class 新学习激活读取状态 : std::uint8_t {
    已读取 = 1, 输入不合法, 节点不存在, 来源不适用, 关联不符, 尚未承接, 材料未齐,
    依赖未就绪, 需重读, 结构不一致, 资源失败, 已停止
};
enum class 新学习激活判断 : std::uint8_t {
    需求未活动 = 1, 非首次状态, 目标已满足, 首次目标未满足
};

struct 新学习承接定位 final {
    std::uint64_t 来源序号, 步骤, 交接号;
    新学习来源 来源;
    friend bool operator==(const 新学习承接定位&, const 新学习承接定位&) = default;
};

// 仅反映一次取材。没有跨时租约，不授予激活、派发或结算许可。
struct 新学习激活读据 final {
    新正式学习需求 需求;
    std::optional<新正式学习需求> 父需求;
    std::optional<稳定编码> 材料特征;
    std::shared_ptr<const 新词典材料信息> 词典材料;
    新学习所求 所求;
    std::uint64_t 实例号 = 0, 记录修订 = 0;
    std::vector<新学习承接定位> 已承接来源;
    稳定编码 任务, 虚拟存在, 状态特征;
    新任务状态 当前状态{};
    新学习激活判断 判断{};
    std::optional<稳定编码> 名称特征, 当前材料;
    std::vector<std::pair<稳定编码, 稳定编码>> 命中关系与概念;
    std::vector<基础联合节点快照> 保护;
    std::optional<正式信息参数投影> 方向参数;
    稳定编码 已核关系定义{},已选词义{};

    // 这次出现的词义由原文和正式回答确定，词条的全局名称特征不能代替它。
    稳定编码 已学模式{};
    bool 有句式依据() const noexcept {
        return 需求.句段.值 && !父需求 && !需求.子项 && !需求.方向 && !需求.词条.值
            && 所求.种类==新学习缺口::句式 && 所求.对象==需求.句段 && 所求.适用范围.值
            && 所求.特征类型==需求.目标.目标特征类型概念节点 && !已承接来源.empty()
            && 已承接来源.front().来源.整句 && 已承接来源.front().来源.阶段==需求.句段;
    }
    bool 有原文依据() const noexcept {return 有词出现依据() || 有句式依据();}
    bool 有词出现依据() const noexcept {
        return 需求.词出现.值 && !父需求 && !需求.子项 && !需求.方向
            && 所求.种类==新学习缺口::本次词义 && 所求.对象==需求.词出现
            && 所求.适用范围==需求.词条 && 需求.词条.值
            && 所求.特征类型==需求.目标.目标特征类型概念节点 && !已承接来源.empty()
            && 已承接来源.front().来源.阶段==需求.词出现;
    }
};
struct 新学习激活读取结果 final {
    新学习激活读取状态 状态 = 新学习激活读取状态::依赖未就绪;
    std::optional<新学习激活读据> 信息;
};

struct 新学习激活定位 final {
    std::uint64_t 实例号 = 0;
    新学习记录标识 记录;
    std::uint64_t 修订 = 0, 来源序号 = 0, 步骤 = 0, 交接号 = 0;
    稳定编码 D, T, Vt;
    std::optional<新学习子项来源> 子项;
    friend bool operator==(const 新学习激活定位&, const 新学习激活定位&) = default;
};

class 新学习激活回执 final {
    friend class 新_任务类;
    新学习激活回执() = default;
    新学习激活回执(const 新学习激活回执&) = delete;
    新学习激活回执& operator=(const 新学习激活回执&) = delete;
    std::uint64_t 签发实例_ = 0;
    std::optional<新学习承接核对> 核对_;
public:
    std::uint64_t 工作号 = 0;
    新学习激活定位 原定位;
    std::optional<新学习激活定位> 新定位;
    新学习激活读取结果 资格;
};
enum class 新学习迁移状态 : std::uint8_t {
    已激活, 未执行已满足, 无需迁移, 需重读, 资源失败, 已停止, 拒绝, 待核, 已执行已满足
};
enum class 新任务操作状态 : std::uint8_t;
struct 新学习迁移结果 final {
    新学习迁移状态 状态 = 新学习迁移状态::拒绝;
    std::optional<新任务操作状态> 操作;
    std::optional<稳定编码> 任务, 虚拟存在;
};
} // namespace 海中鱼巣
