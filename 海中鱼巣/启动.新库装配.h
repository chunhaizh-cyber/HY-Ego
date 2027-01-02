#pragma once
#include "装配.应用配置.h"
#include <csignal>
#include <memory>
#include <string_view>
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
    std::shared_ptr<const struct 重构_调度终结> 调度;
    std::optional<基础数据::保存屏障结果> 调度保存;
    bool 调度收尾失败{};
    std::optional<基础数据::关闭结果> 关库;
    bool 已释放定位{};
};
enum class 重构_首轮阶段 { 定位, 绑定, 语种, 权限人, 定义, 语言, 自我, 双根, 完成服务, 本能, 关系,
    待原装配核收, 引导前保存, 引导核收, 管理承接, 承接保存, 根复核, 待结算与渠道 };
struct 重构_首轮结果 {
    重构_首轮阶段 阶段{};
    重构_装配回执 定位;
    重构_结构回执 结构;
    std::optional<重构_概念回执> 概念失败;
    std::optional<基础数据::核收引导结果> 核收;
    std::optional<基础数据::保存屏障结果> 引导前, 承接后;
    基础数据::稳定码 学习队列{},学习登记{};
    std::size_t 学习记录数{},学习需求数{};
    std::optional<std::array<std::uint64_t,2>> 根差幅;
    std::size_t 拒绝行{},句型数{},零槽组数{},任务成员数{};
    std::size_t 种子文件数{}, 规则数{}, 组织数{}, 声明数{}, 发表声明数{}, 关系定义数{};
};
// 一个实例一次定位。先完成同库停门装配，禁止以局部登记开放治理。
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
    bool 已用_{}, 已开_{}, 已关_{}, 受理隔离规则发布_{};
    重构_停门关闭 关闭结果_;
    struct 首轮现场;
    std::shared_ptr<首轮现场> 首轮_;
    void (*结算工程报告_)(std::string_view) noexcept = nullptr;
    void 准备同库(重构_首轮结果&);
    重构_结构结论 准备管理段() noexcept;
    重构_结构结论 治理门内通知取得() noexcept;
    void 停止管理段() noexcept;
    void 核收并承接(重构_首轮结果&) noexcept;
public:
    重构_停门装配() = default;
    重构_停门装配(const 重构_停门装配&) = delete;
    重构_停门装配& operator=(const 重构_停门装配&) = delete;
    ~重构_停门装配() noexcept { 关闭(); }
    bool 运行隔离网页(const volatile std::sig_atomic_t& 停止) noexcept;
    重构_首轮结果 准备隔离首轮(const 普通应用配置&) noexcept;
    重构_装配回执 定位并绑定(const 普通应用配置&) noexcept;
    const 重构_停门关闭& 关闭() noexcept;
};
}

namespace 海中鱼巣 {
struct 重构_承接输入 {
    const class 重构_任务类& 任务;
    class 重构_需求类& 需求;
    const struct 重构_双根服务& 根;
    const 普通应用配置& 配置;
    const 基础数据::打开结果& 开;
    const 基础数据::核收引导结果& 收;
    基础数据::稳定码 完成服务;
    const 重构_窗口消息类& 消息;
    const 重构_加工服务& 加工;
    重构_特征值类& 可读值;
    const struct 重构_原句环境& 句境;
    const class 重构_因果类& 因果;
};
namespace 普通应用装配内部 {
    std::string 读取初始化标准文本(const wchar_t*);
}
}
