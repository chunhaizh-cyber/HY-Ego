#pragma once

#include "../核心/基础数据集.h"
#include <map>
#include <mutex>
#include <optional>
#include <set>
#include <stop_token>

namespace 海中鱼巣 {

class 新_学习类;

enum class 新学习治理状态 : std::uint8_t {
    已建立, 已读取, 已复用, 已补充, 已更新, 未找到, 未就绪, 输入不合法,
    前提已变化, 结构不一致, 结果待核, 资源失败, 已停止, 编号耗尽
};

struct 新学习队列结果 final {
    新学习治理状态 状态 = 新学习治理状态::未就绪;
    稳定编码 自我, 队列;
    std::int64_t 基础权重 = 0;
    std::uint64_t 实例号 = 0;
};

struct 新学习记录标识 final {
    稳定编码 队列;
    std::uint64_t 号 = 0;
    friend bool operator==(const 新学习记录标识&, const 新学习记录标识&) = default;
};

enum class 新学习缺口 : std::uint8_t { 首次名称, 词条, 句型, 句式, 方法, 其他, 名称方向, 复合关系, 本次词义 };
struct 新学习所求 final {
    新学习缺口 种类 = 新学习缺口::其他;
    稳定编码 对象, 特征类型, 适用范围;
    std::string 给定角色{}, 待求角色{};
    friend bool operator==(const 新学习所求&, const 新学习所求&) = default;
};

// 来源引用由自我在原工作核收后交付。这里不解析正文，也不从查找失败推断未知。
struct 新学习方向定位 final {
    稳定编码 比较概念, 词条, 语言;
    friend bool operator==(const 新学习方向定位&, const 新学习方向定位&) = default;
};

// 同一来源组的示范使用原有消息定位，定义另保留其原出现。两者均回到既有方法出处。
struct 新学习教学定位 final {
    稳定编码 定义说明, 定义消息, 定义含义;
    std::uint64_t 起点, 终点;
    // 明示教授过程时指向原方法入口步骤。来源只含定义，不占用示范身份。
    稳定编码 入口步骤{};
    friend bool operator==(const 新学习教学定位&,const 新学习教学定位&)=default;
};
struct 新学习来源 final {
    稳定编码 材料, 原消息, 原窗, 说话者, 受话者, 阶段;
    std::uint64_t 起始标量 = 0, 结束标量 = 0;
    std::vector<稳定编码> 查验依据;
    std::optional<新学习方向定位> 方向;
    std::optional<新学习教学定位> 教学{};
    bool 整句{};
    friend bool operator==(const 新学习来源&, const 新学习来源&) = default;
};

// 无原消息的正式来源。材料=语言结构概念，阶段=表达模式，依据依次对应语种、词条、挂接特征及可信词头来源。
inline bool 是知识巡查来源(const 新学习来源& s,const 新学习所求& q) noexcept {
    return q.种类==新学习缺口::首次名称 && !s.原消息.值 && !s.原窗.值 && !s.说话者.值
        && !s.受话者.值 && !s.起始标量 && !s.结束标量 && !s.教学 && !s.方向 && !s.整句
        && s.材料.值 && s.阶段.值 && s.材料!=s.阶段 && s.查验依据.size()==4
        && s.查验依据[0]==q.适用范围 && s.查验依据[1]==q.对象
        && s.查验依据[2].值 && s.查验依据[3].值;
}

struct 新学习提交 final {
    稳定编码 自我, 队列;
    新学习所求 所求;
    新学习来源 来源;
    std::vector<稳定编码> 压力依据;
    bool 已查全且确实未知 = false;
    std::uint64_t 实例号 = 0;
};

enum class 新学习进度 : std::uint8_t { 未决, 已认领, 已承接, 已归档, 已解决 };
enum class 新学习操作 : std::uint8_t { 认领, 明确拒收, 承接, 归档, 解决, 反证重开 };
struct 新学习来源进度 final {
    新学习来源 来源;
    新学习进度 进度 = 新学习进度::未决;
    std::uint64_t 步骤 = 1, 交接号 = 0, 交接步骤 = 0;
    稳定编码 需求, 任务, 解决依据;
    std::vector<稳定编码> 压力依据, 反证组, 历次解决依据;
};
struct 新学习记录 final {
    新学习记录标识 标识;
    新学习所求 所求;
    std::uint64_t 修订 = 1;
    std::vector<新学习来源进度> 来源组;
};

struct 新学习变更 final {
    新学习记录标识 记录;
    std::uint64_t 来源序号 = 0, 预期修订 = 0, 交接号 = 0;
    新学习操作 操作{};
    std::uint64_t 步骤 = 0;
    稳定编码 需求, 任务, 依据;
};
struct 新学习登记结果 final {
    新学习治理状态 状态;
    新学习记录标识 记录;
    std::uint64_t 来源序号 = 0, 修订 = 0;
};
struct 新学习读取结果 final {
    新学习治理状态 状态;
    std::optional<新学习记录> 记录;
};
struct 新学习续读位置 final {
    稳定编码 队列;
    std::uint64_t 修订 = 0, 记录号 = 0, 来源序号 = 0;
    std::uint64_t 实例号 = 0;
};
struct 新学习待推进项 final {
    新学习记录标识 记录;
    std::uint64_t 来源序号, 步骤, 记录修订;
};
struct 新学习投影结果 final {
    新学习治理状态 状态;
    std::vector<新学习待推进项> 项组;
    新学习续读位置 续读;
    bool 还有 = false;
};
struct 新学习更新结果 final {
    新学习治理状态 状态;
    std::uint64_t 修订 = 0;
};
using 新学习队列重建结果 = 新学习更新结果;

class 新学习未决记录集 final {
    friend class 新_学习类;
    static std::uint64_t 分配实例号() noexcept;
    static bool 准备记录结构();
    static void 编入编号登记(基础节点组追加请求&, std::int64_t 权重);
    新学习治理状态 恢复记录(const 新学习队列结果&);
    新学习治理状态 保存记录(const 新学习记录&, const 新学习记录* 原);
    std::uint64_t 分配记录号();
    稳定编码 编号登记_{};
    std::uint64_t 末号_ = 0;
    std::map<std::uint64_t, 稳定编码> 记录节点_;

    新学习登记结果 登记或补充(const 新学习提交&) noexcept;
    新学习读取结果 读取(新学习记录标识) const noexcept;
    新学习投影结果 读取待推进项(新学习续读位置, std::size_t) const noexcept;
    新学习更新结果 核对并更新(const 新学习变更&) noexcept;
    新学习队列重建结果 重建待推进项(std::stop_token) noexcept;

    using 推进键 = std::pair<std::uint64_t, std::uint64_t>;
    mutable std::mutex 记录锁_;
    新学习队列结果 绑定_;
    bool 停止_ = false;
    std::uint64_t 修订_ = 1;
    std::map<std::uint64_t, 新学习记录> 记录组_;
    std::set<推进键> 待推进_;
};

} // namespace 海中鱼巣
