#pragma once

#include "结构.定键取证.h"
#include "学习.未决记录.h"
#include <atomic>
#include <stop_token>
#include <functional>
#include <memory>

namespace 海中鱼巣 {
namespace 学习治理内部 {
inline constexpr std::int64_t 所属角色 = 0x4C510001;
}
class 新_存在类;
class 概念_名称关系类;
class 概念_二次特征类;
struct 新学习激活读据;
class 新学习查找回执;
enum class 新学习激活读取状态 : std::uint8_t;
struct 新正式学习结果;
struct 新学习提交凭据;
struct 新学习读据服务;
struct 新学习出生请求;
struct 特征需求引用读取结果;

struct 新学习承接核对 final {
    std::uint64_t 实例号;
    稳定编码 自我;
    新学习记录标识 记录;
    std::uint64_t 修订;
    新学习所求 所求;
    std::uint64_t 序号, 步骤, 交接号;
    新学习来源 来源;
    稳定编码 D, T;
    稳定编码 已核关系定义{};
};

// 仅供原任务复核。单一来源的解决不证明整个所求已解决。
稳定编码 读取全组已解决关系(const 新学习记录&,稳定编码 D,稳定编码 T) noexcept;

// 许可不随工作回执传递，只在任务发表的栈帧内持有。
class 新学习迁移许可 final {
    friend class 新_学习类;
    friend class 新_任务类;
    新学习迁移许可() = default;
    新学习迁移许可(const 新学习迁移许可&) = delete;
    新学习迁移许可& operator=(const 新学习迁移许可&) = delete;
    std::unique_lock<std::mutex> 门_;
};

class 关系概念类;
struct 统一关系登记结果;
struct 统一关系定义;
struct 重构_学习恢复据 {
    基础数据::稳定码 自我{},队列{},登记{};
    std::int64_t 权重{};
    std::uint64_t 号界{};
    std::vector<基础数据::稳定码> 记录,需求;
    bool operator==(const 重构_学习恢复据&) const = default;
};
class 新_学习类 final {
    friend class 重构_停门装配;
    static 重构_结构回执 核交学习全集(新_基础数据集&,class 重构_需求类&,const struct 重构_双根服务&,
        const struct 普通应用配置&,bool,重构_学习恢复据&,struct 重构_双根&) noexcept;
    friend class 自主巡查交接;
    friend class 复合关系学习入口;
    friend class 方法问题学习服务;
    friend struct 新学习查找反馈;
    新学习登记结果 提交并提醒(const 新学习提交&,const 新学习承接核对* = nullptr,
        const std::vector<基础联合节点快照>* = nullptr) noexcept;
    新学习登记结果 补齐关系来源(const 新学习队列结果&,const 新学习所求&,
        const std::vector<新学习来源>&,std::stop_token);
    统一关系登记结果 采用复合关系(const 新学习激活读据&, const 统一关系定义&, const 关系概念类&,
        const std::vector<基础联合节点快照>&,std::stop_token);
    friend class 新_任务类;
    新学习治理状态 采用交谈称名(const 新学习承接核对&,const 新学习激活读据&,
        概念_名称关系类&,稳定编码,const std::vector<基础联合节点快照>&,const 基础只读预期&,std::stop_token) const;
    新学习治理状态 采用结果域称名(const 新学习承接核对&,const 新学习激活读据&,
        概念_名称关系类&,std::int64_t,
        const std::vector<基础联合节点快照>&,const 基础只读预期&,std::stop_token) const;
    新学习治理状态 核准学习迁移(const 新学习承接核对&, 新学习迁移许可&) const noexcept;
public:
    // 由同一装配在启动前注入，回执和停止令牌只在本次 TL 工作中借用。
    using 内部推演端口=std::function<新学习激活读取状态(const 新学习查找回执&,std::stop_token)>;
    新_学习类()=default;
    explicit 新_学习类(内部推演端口 port):内部推演_(std::move(port)) {}
    新学习队列结果 建立或取得自我学习队列(const 新_存在类&, 稳定编码, std::int64_t) noexcept;
    新学习队列结果 读取自我学习队列(const 新_存在类&, 稳定编码) const noexcept;
    新学习登记结果 登记或补充(const 新学习提交&) noexcept;
    新学习读取结果 读取(新学习记录标识) const noexcept;
    新学习读取结果 按教学出处读取(稳定编码 自我,稳定编码 说明) const;
    新学习读取结果 按文件段读取首次名称(稳定编码 自我, 稳定编码 消息, 稳定编码 词条) const;
    新学习投影结果 读取待推进项(新学习续读位置, std::size_t) const noexcept;
    新学习更新结果 核对并更新(const 新学习变更&) noexcept;
    新学习队列重建结果 重建待推进项(std::stop_token) noexcept;
    // 提醒不带事实。解绑等待已进入的回调，回调只试投原邮箱。
    using 提醒端口 = std::function<bool(新学习记录标识)>;
    bool 绑定学习提醒(提醒端口);
    void 补投学习提醒() noexcept;
    bool 尚需补投() const noexcept { return 待补投_.load(); }
    bool 允许交接(std::uint64_t 实例) const noexcept;
    // 仅跨一次邮箱接收。停接与接收串行，期间没有记录锁、写门或装配锁。
    std::unique_lock<std::mutex> 取得交接许可(std::uint64_t 实例) const;
    void 停止接单() noexcept;
    新学习治理状态 备齐学习需求类型(const 新_存在类&) noexcept;
    新正式学习结果 按记录读取直属学习需求(const 新学习读据服务&, 新学习记录标识) const noexcept;
    新正式学习结果 按记录读取学习子项(const 新学习读据服务&, 新学习记录标识, 稳定编码 父D, 稳定编码 父T) const noexcept;
    新正式学习结果 准备正式学习需求(const 新学习读据服务&, const 新学习出生请求&,
        std::shared_ptr<新学习提交凭据>&) noexcept;
    新学习治理状态 提交正式学习需求(const std::shared_ptr<新学习提交凭据>&, 稳定编码&) noexcept;
    新学习治理状态 恢复接单(const 新_存在类&, 稳定编码) noexcept;
    新正式学习结果 建立或取得正式学习需求(const 新学习读据服务&, const 新学习出生请求&) noexcept;
    新正式学习结果 读取正式学习需求(const 新学习读据服务&, 稳定编码) const noexcept;
    std::optional<特征需求引用读取结果> 读取学习来源身份(const 新_存在类&, 稳定编码) const noexcept;

private:
    mutable std::mutex 交接门_, 提醒锁_;
    const 内部推演端口 内部推演_;
    提醒端口 提醒_;
    std::atomic<bool> 待补投_{false};
    新学习续读位置 补投位置_;
    std::uint64_t 已复核提醒号_ = 0, 原进度末号_ = 0;
    稳定编码 核出生认领(const 新学习出生请求&,
        std::optional<新学习方向定位>* 方向 = nullptr) const;
    新正式学习结果 办理正式学习需求(const 新学习读据服务&, const 新学习出生请求&,
        std::shared_ptr<新学习提交凭据>*) noexcept;
    新学习队列结果 读取所属保护(const 新_存在类&, 稳定编码& 类型键,
        std::vector<基础联合节点快照>&) const;
    mutable std::mutex 写门_;
    稳定编码 类型键_, 队列类型_; // 同绑定在记录锁内发表，反查不取装配锁。
    新学习未决记录集 记录_;
};

} // namespace 海中鱼巣
