#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <optional>
#include <variant>
#include <vector>

#include "新_特征类.h"

#include "引用保持.数据.h"

namespace 海中鱼巣 {

class 新_场景类;
class 新_存在类;
class 新_动态类;
class 新_任务类;
class 新_状态类;
class 新状态结果引用参与接口;

struct 新事实字段保护变化 final {
    基础字段关系 修改前;
    基础字段关系 修改后;
};
struct 新事实追加保护增量 final {
    std::vector<基础数据::稳定码> 新建节点组;
    std::vector<基础字段关系> 新增字段组;
    std::vector<基础外部关系> 新增外部关系组;
    std::vector<新事实字段保护变化> 字段变化组;
};
enum class 新状态时间语义 : std::int64_t {
    实例绝对UTC = 1,
    抽象相对 = 2
};

struct 新状态强时间 final {
    新状态时间语义 语义 = 新状态时间语义::实例绝对UTC;
    std::int64_t 纳秒 = 0;
    friend bool operator==(const 新状态强时间&, const 新状态强时间&) = default;
};

struct 新状态信息 final {
    基础数据::稳定码 节点;
    基础数据::稳定码 被描述存在节点;
    // 建立状态时使用的实例特征身份。特征概念只说明类型/值域，不能替代
    // 同一存在下具体实例特征的来源身份。
    基础数据::稳定码 来源实例特征节点;
    基础数据::稳定码 特征类型概念节点;
    std::optional<新特征准确值> 固定准确值; // 无值表示变为未知（R98）。
    新状态强时间 强时间;
    std::int64_t 被引用次数 = 0;
    friend bool operator==(const 新状态信息&, const 新状态信息&) = default;
};

enum class 新状态操作状态 : std::uint8_t {
    已完成 = 1,
    入口拒绝 = 2,
    存在不存在 = 3,
    特征不存在 = 4,
    特征当前值不存在 = 5,
    时间不合法 = 6,
    状态不存在 = 7,
    状态仍被引用 = 8,
    结构不一致 = 9,
    资源失败 = 10,
    引用计数溢出 = 11
};

struct 新状态建立结果 final {
    新状态操作状态 状态 = 新状态操作状态::入口拒绝;
    std::optional<基础数据::稳定码> 状态节点;
    std::optional<新状态信息> 状态信息;
};

class 新特征状态构造绑定 final {
private:
    新特征状态构造绑定() = default;
    std::array<基础数据::稳定码, 8> 字段_{};
    const 新_状态类* owner_ = nullptr;
    friend class 新_状态类;
    friend class 新_词类;
    friend class 新_自然语言世界树类;
};

// 只有状态、场景与隔离owner可构造各自未发布材料；其它调用者仅传递。
class 新特征状态参与材料 final {
public:
    新特征状态参与材料(新特征状态参与材料&&) noexcept = default;
    新特征状态参与材料& operator=(新特征状态参与材料&&) noexcept = default;
    新特征状态参与材料(const 新特征状态参与材料&) = delete;
    新特征状态参与材料& operator=(const 新特征状态参与材料&) = delete;
private:
    新特征状态参与材料() = default;
    基础节点组追加请求 请求_;
    std::size_t 状态槽_ = 0;
    const 新_状态类* owner_ = nullptr;
    新状态信息 本轮状态_;
    bool 结果引用已合并_ = false;
    friend class 新_状态类;
    friend class 新_场景类;
};

// 同线程一次性共同发表准备；持有原owner锁直到完成或取消。
class 新_状态类;
class 新状态计数准备 final {
public:
    ~新状态计数准备();
    新状态计数准备(新状态计数准备&&) noexcept;
    新状态计数准备& operator=(新状态计数准备&&) noexcept;
    新状态计数准备(const 新状态计数准备&) = delete;
    新状态计数准备& operator=(const 新状态计数准备&) = delete;
private:
    struct 实现;
    explicit 新状态计数准备(std::unique_ptr<实现>) noexcept;
    std::unique_ptr<实现> 实现_;
    friend class 新_状态类;
};
struct 新状态计数准备结果 final {
    新状态操作状态 状态 = 新状态操作状态::入口拒绝;
    std::optional<新状态计数准备> 准备;
};

struct 新状态关系完整读取 final {
    基础结构操作状态 状态 = 基础结构操作状态::入口拒绝;
    std::optional<新状态信息> 信息;
    std::vector<基础联合节点快照> 保护;
};
class 新_状态类;

} // namespace 海中鱼巣
