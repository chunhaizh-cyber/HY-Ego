#pragma once
#include "装配.普通应用.h"
#include "核心/基础数据集.持久存储.h"
#include "业务/取材.入口根.h"
#include "领域/结构.窗口消息.h"
#include "领域/结构.状态.h"
#include "领域/结构.特征.h"
#include "核心/新_基础数据集.服务.h"

namespace 海中鱼巣 {
bool 重构_核首轮配置(const 普通应用配置&) noexcept;
enum class 重构_装配结论 { 未开始, 重复调用, 配置拒绝, 定位失败, 路径无效, 打开失败, 库不符,
    结构失败, 入口失败, 资源不足, 内部错误, 停门已绑定 };
struct 重构_装配回执 {
    重构_装配结论 状态{};
    const wchar_t* 阶段 = L"配置";
    int 系统错误{};
    std::optional<基础数据::打开结果> 打开;
    std::variant<std::monostate, 重构_特征值回执, 重构_概念回执, 重构_结构回执> 结构;
    std::optional<重构_入口根结果> 入口;
};
struct 重构_停门关闭 {
    std::optional<基础数据::关闭结果> 关库;
    bool 已释放定位{};
};
// 一个实例只允许一次定位。只绑定隔离库，不核收引导、不放行业务。
class 重构_停门装配 final {
    std::optional<持久存储::目录租约> 租约_;
    新_基础数据集 库_;
    重构_四根引用 引用_;
    重构_概念类 概念_{库_,引用_};
    重构_特征值类 值_{库_};
    重构_存在类 存在_{库_,概念_.存在引用()};
    重构_场景类 场景_{库_,存在_};
    重构_特征类 特征_{库_};
    重构_状态类 状态_{库_,场景_};
    重构_窗口消息类 消息_;
    std::optional<普通应用配置> 配置_;
    bool 已用_{}, 已开_{}, 已关_{};
    重构_停门关闭 关闭结果_;
public:
    重构_停门装配() = default;
    重构_停门装配(const 重构_停门装配&) = delete;
    重构_停门装配& operator=(const 重构_停门装配&) = delete;
    ~重构_停门装配() noexcept { 关闭(); }
    重构_装配回执 定位并绑定(const 普通应用配置&) noexcept;
    const 重构_停门关闭& 关闭() noexcept;
};
}