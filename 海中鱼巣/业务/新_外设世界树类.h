#pragma once

#include "新_世界树类.h"
#include "../核心/基础数据集.持久运行包.h"
#include "../领域/消息交互.数据.h"
#include "../领域/语言分界.数据.h"
#include <array>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace 海中鱼巣 {
class 新词典接收场景提供接口;
class 新_外设世界树类;
class 基础持久视图;
class 基础持久运行包;

struct 新外设对话框定位 final {
    稳定编码 场景节点, 窗口节点;
    稳定编码 接收数量特征, 接收内容特征;
    std::optional<稳定编码> 发送数量特征, 发送内容特征;
    std::optional<稳定编码> 接收消息特征, 发送消息特征;
    std::optional<稳定编码> 输出队列特征;
    friend bool operator==(const 新外设对话框定位&, const 新外设对话框定位&) = default;
};
struct 新外设对话框来源 final {
    新外设对话框定位 定位;
    std::string 公开宿主会话, 对话框标识;
};
enum class 新外设输出队列状态 : std::uint8_t {
    已入列=1, 已复用, 已领取, 已移除, 已清空, 已读取,
    队列为空, 不在队列, 来源不存在, 目标不符, 未初始化, 资源失败
};
struct 新外设输出入列请求 final {
    新外设对话框定位 定位;
    std::uint64_t 提交序号 = 0;
    std::string UTF8正文;
};
struct 新外设输出提交请求 final {
    新外设对话框定位 定位;
    std::string UTF8正文;
    std::optional<稳定编码> 来源动作;
    // 三场景分工（7240 §1）：内部说话动作作用于对应本外设窗口的交互窗口副本（调用方已按外设场景标识核对对应）；
    // 给出时来源动作目标可为该副本及其自身特征，外设只记录执行事实。
    std::optional<稳定编码> 来源动作窗口副本;
    std::optional<稳定编码> 关联问题;
};
struct 新外设输出队列结果 final {
    新外设输出队列状态 状态;
    std::optional<新外设消息信息> 消息;
    std::optional<稳定编码> 入列状态, 入列动态;
};
struct 新外设输出队列读取结果 final {
    新外设输出队列状态 状态;
    std::optional<稳定编码> 特征节点;
    std::vector<新外设消息信息> 消息组;
};
enum class 新外设事实状态 : std::uint8_t {
    已完成, 无变化, 入口拒绝, 未初始化, 结构不一致, 资源失败, 未找到, 未就绪,
    发布结果未知, 发布后内部不一致
};
struct 新外设词典来源定位 final {
    稳定编码 场景节点, 词典说话者, 接收消息特征, 批次特征;
    std::string 可信批次标识;
};
struct 新外设词典来源结果 final {
    新外设事实状态 状态 = 新外设事实状态::未初始化;
    std::optional<新外设词典来源定位> 定位;
};
struct 新外设接收记录完整结果 final {
    新外设事实状态 状态 = 新外设事实状态::未初始化;
    std::vector<新外设消息信息> 消息组;
};
struct 新外设接收数量状态 final {
    稳定编码 节点;
    std::int64_t 数量, UTC纳秒;
};
struct 新外设接收数量变化 final {
    稳定编码 场景, 窗口, 特征, 动态;
    新外设接收数量状态 前, 后;
};
struct 新外设接收数量变化读取结果 final {
    新外设事实状态 状态;
    std::optional<新外设接收数量变化> 变化{};
};
struct 新外设消息保护结果 final {
    新外设事实状态 状态 = 新外设事实状态::未初始化;
    std::optional<新外设消息信息> 消息;
    std::vector<基础联合节点快照> 完整保护;
};
// 外设交互场景读取：交互者是与窗口并列的成员存在（6120 §11.1），不进入定位相等比较。
struct 新外设交互场景读取 final {
    新外设对话框来源 来源;
    std::optional<稳定编码> 交互者节点;
};
struct 新外设网页交互确认结果 final {
    新外设事实状态 状态 = 新外设事实状态::入口拒绝;
    std::optional<稳定编码> 确认, 场景, 窗口;
    std::int64_t 确认UTC纳秒 = 0;
};

enum class 新外设候选接收状态 : std::uint8_t {
    已封存 = 1, 复用原消息, 已读取, 入口拒绝, 未绑定, 窗口未找到,
    未确认, 前提已变化, 来源冲突, 结构不一致, 资源失败, 发布结果未知, 保持未安装, 首收集合待闭合
};

struct 新外设候选接收请求 final {
    新外设对话框定位 定位;
    新外设消息来源键 来源;
    std::string UTF8正文;
    新状态强时间 接收时间;
    std::variant<稳定编码, 基础候选节点凭据> 正文引用;
    std::optional<稳定编码> 回应输出, 接纳会话绑定人;
};

class 新外设候选接收票据 final {
public:
    新外设候选接收票据(新外设候选接收票据&&) noexcept = default;
    新外设候选接收票据& operator=(新外设候选接收票据&&) noexcept = default;
    const 基础候选封存片段& 片段() const noexcept { return 片段_; }

private:
    friend class 新_外设世界树类;
    新外设候选接收票据(const 新_外设世界树类*, std::shared_ptr<const 基础持久视图>,
        基础候选封存片段, 新外设对话框定位, 新外设网页交互确认结果, 新外设消息信息);
    const 新_外设世界树类* 所有者_;
    std::shared_ptr<const 基础持久视图> 预期_;
    基础候选封存片段 片段_;
    新外设对话框定位 定位_;
    新外设网页交互确认结果 确认_;
    新外设消息信息 预期消息_;
};

struct 新外设候选接收准备结果 final {
    新外设候选接收状态 状态 = 新外设候选接收状态::入口拒绝;
    std::optional<新外设候选接收票据> 票据;
    std::optional<新外设消息信息> 原消息;
};

struct 新外设候选接收读回材料 final {
    新外设消息信息 消息;
    新外设对话框定位 定位;
    新外设网页交互确认结果 确认;
    基础候选节点凭据 凭据;
};

struct 新外设候选接收读回结果 final {
    新外设候选接收状态 状态 = 新外设候选接收状态::入口拒绝;
    std::optional<新外设候选接收读回材料> 材料;
};

struct 新外设候选入站请求 final {
    新外设对话框定位 定位;
    新外设消息来源键 来源;
    std::string UTF8正文;
    新状态强时间 接收时间;
    std::optional<稳定编码> 回应输出, 接纳会话绑定人;
};

struct 新候选首次数量EC项待同步 final {
    新候选首次数量EC项保护 原项;
    稳定编码 原具体概念, 最终具体概念;
};

struct 新外设候选入站材料 final {
    std::shared_ptr<const 基础持久视图> 原视图;
    std::unique_ptr<基础持久追加候选> 候选;
    新外设候选接收读回材料 原消息;
    稳定编码 接收集合特征, 集合特征概念, 集合类型根, 旧集合值;
    std::vector<稳定编码> 完整成员;
    std::variant<稳定编码, 基础候选节点凭据> 候选集合值;
    std::variant<稳定编码, 基础候选节点凭据> 成员保持记录;
    新候选接收值引用 正文值;
    新候选接收顶层特征材料 顶层特征;
    新候选接收归组材料 归组;
    std::optional<新候选首次正文具体概念材料> 首次正文概念绑定;
    bool 首次数量布局待接续 = false;
    std::optional<新候选首次数量概念材料> 首次数量概念;
    std::optional<新候选首次数量子特征材料> 首次数量子特征;
    std::optional<新候选首次数量EC项待同步> 首次数量EC项待同步;
    std::optional<新候选窗EC映射材料> 首收窗EC映射;
    std::optional<新候选首次正文状态材料> 首次正文状态;
    std::optional<新候选正文已核未知前态> 正文已核未知前态;
    基础持久状态 数量动态状态 = 基础持久状态::无变化;
    std::optional<新候选首次数量动态材料> 数量动态;
};

struct 新外设候选入站准备结果 final {
    新外设候选接收状态 状态 = 新外设候选接收状态::入口拒绝;
    std::optional<新外设候选入站材料> 材料;
    std::optional<新外设消息信息> 复用消息;
    新候选首收集合未闭合原因 首收集合未闭合 = 新候选首收集合未闭合原因::无;
};

struct 新外设网页临时场景来源结果 final {
    新外设网页交互确认结果 确认;
    std::optional<稳定编码> 本窗外设对端;
};

struct 新外设对话框建立结果 final {
    新外设事实状态 状态 = 新外设事实状态::入口拒绝;
    std::optional<新外设对话框定位> 定位;
};

struct 新开窗特征组准备材料 final {
    新开窗值准备材料 值;
    新开窗特征概念准备材料 概念;
    std::array<基础组内节点引用, 9> 特征{};
};

struct 新开窗特征组准备结果 final {
    新开窗特征概念准备状态 状态 = 新开窗特征概念准备状态::输入拒绝;
    std::optional<新开窗特征组准备材料> 材料;
};

// 借用共享事实服务，只拥有独立外设根及其对话框组织；不解释对方身份。
class 新_外设世界树类 final : public 新语言分界消息读取接口 {
public:
    explicit 新_外设世界树类(新_世界树类&) noexcept;
    新世界初始化结果 初始化() noexcept;
    static 基础结构操作状态 发表已初始化外设消息持久自键();
    static 基础结构操作状态 核验外设消息持久自键(
        const 基础持久视图& 视图, bool 与当前初始化登记核同);
    基础持久状态 恢复当前权威只读(const 基础持久视图&, 稳定编码 原外设根,
        稳定编码 词典批次类型根, 稳定编码 正式中文) noexcept;
    基础持久状态 装入已提交首份外设只读结构(const 基础持久视图&, 稳定编码 原外设根,
        稳定编码 词典批次类型根, 稳定编码 正式中文) noexcept;
    std::optional<稳定编码> 获取输出队列特征类型() const noexcept;
    std::optional<稳定编码> 获取接收消息特征类型() const noexcept;
    // 提供者借用本对象及事实服务；所有查询/在途回调结束后才可销毁本对象。
    std::shared_ptr<新词典接收场景提供接口> 创建词典接收场景提供者();
    新外设词典来源结果 建立或取得词典来源场景(std::string_view 可信批次标识) noexcept;
    新外设词典来源结果 按场景读取词典来源(稳定编码 场景节点) const noexcept;
    新外设对话框建立结果 建立或取得对话框场景(
        std::string_view 公开宿主会话, std::string_view 对话框标识) noexcept;
    新外设对话框建立结果 查找对话框场景(
        std::string_view 公开宿主会话, std::string_view 对话框标识) const noexcept;
    std::optional<新外设对话框来源> 读取对话框来源(稳定编码 窗口节点) const noexcept;
    新外设网页交互确认结果 明确确认本次网页交互(
        std::string_view 公开宿主会话, std::string_view 对话框标识) noexcept;
    bool 已绑定持久开窗确认() const noexcept;
    新外设网页交互确认结果 读取本次网页交互确认(
        std::string_view 公开宿主会话, std::string_view 对话框标识) const noexcept;
    新外设网页临时场景来源结果 读取已确认临时场景来源(
        std::string_view 公开宿主会话, std::string_view 对话框标识) const noexcept;
    // 外设根下全部外设交互场景；只读，供自我线程补建现实交互场景。
    std::vector<稳定编码> 列出交互场景() const noexcept;
    // 按外设场景稳定编码读取；不是外设根下的外设交互场景时为空（编码可能已不存在）。
    std::optional<新外设交互场景读取> 按场景读取交互场景(稳定编码 场景节点) const noexcept;
    const 新_场景类& 获取场景只读视图() const noexcept { return 场景_; }
    新外设事实状态 更新发送(
        const 新外设对话框定位&, std::uint64_t 来源序号, std::string_view 实际UTF8正文,
        const 新状态强时间& 发布时间, std::optional<稳定编码> 对应输出 = {}) noexcept;
    新外设事实状态 更新接收(
        const 新外设对话框定位&, std::uint64_t 来源序号, std::string_view 实际UTF8正文,
        const 新状态强时间& 接收时间, std::optional<稳定编码> 回应输出 = {},
        std::optional<稳定编码> 接纳会话绑定人 = {}) noexcept;
    新外设候选接收准备结果 准备候选接收消息(
        const std::shared_ptr<const 基础持久视图>& 预期, const 基础持久追加候选& 候选,
        const 新外设候选接收请求& 请求) const noexcept;
    新外设候选接收读回结果 读取候选接收消息(
        const std::shared_ptr<const 基础持久视图>& 预期, const 基础持久追加候选& 候选,
        const 新外设候选接收票据& 票据) const noexcept;
    新外设候选入站准备结果 准备候选入站材料(
        const std::shared_ptr<const 基础持久视图>& 原视图, const 新外设候选入站请求& 请求) const noexcept;
    std::optional<新外设消息信息> 读取消息(稳定编码 消息节点) const noexcept;
    特征消息成员读取结果 读取当前权威网页消息成员(
        const 基础持久视图& 视图, 稳定编码 消息节点) const noexcept;
    // 绑定消息成员提供者，调用方须释放领域锁。
    特征概念值域比较结果 比较当前权威消息集合值域(const 基础持久视图&,
        const 特征概念值域& 左, const 特征概念值域& 右) const noexcept;
    新开窗特征概念准备结果 准备开窗首值所属概念(const 基础持久视图&,
        const 新开窗值准备材料&, 基础节点组追加请求&) const noexcept;
    新开窗特征组准备结果 准备开窗特征组(const std::shared_ptr<const 基础持久视图>&,
        const std::array<std::string_view, 2>&, 基础组内节点引用 场景,
        基础组内节点引用 窗口, 基础节点组追加请求&) const noexcept;
    新外设接收记录完整结果 读取场景当前及指定接收记录(
        std::span<const std::string> 活跃会话, std::span<const 稳定编码> 续办消息) const noexcept;
    // 已核验消息来源的窗口接收数量变化。时间只描述实际接收，不描述正文。
    新外设接收数量变化读取结果 读取接收数量变化(
        const 新外设消息来源键&, 稳定编码 消息节点) const noexcept;
    新外设事实状态 关联源窗身份自述定义(const 新外设消息信息& 预期消息,
        稳定编码 确认, 稳定编码 语言定义, std::vector<基础联合节点快照> 定义保护);
    新外设消息保护结果 读取消息保护(稳定编码 消息节点) const noexcept;
    新分界消息读取结果 读取分界消息正文(稳定编码 消息节点) const override;
    std::optional<新外设消息信息> 查找消息(const 新外设消息来源键&) const noexcept;
    std::vector<新外设消息信息> 读取当前消息(
        稳定编码 窗口节点, 新外设消息方向) const noexcept;
    新外设事实状态 移除当前消息引用(
        稳定编码 窗口节点, 新外设消息方向, 稳定编码 消息节点,
        const 新状态强时间&) noexcept;
    新外设输出队列结果 输出入列(const 新外设输出入列请求&) noexcept;
    新外设输出队列结果 提交输出(const 新外设输出提交请求&) noexcept;
    新外设输出队列结果 领取输出队首(const 新外设对话框定位&) noexcept;
    新外设输出队列结果 移除待发输出(
        const 新外设对话框定位&, std::uint64_t 提交序号) noexcept;
    新外设输出队列结果 清空待发输出(const 新外设对话框定位&) noexcept;
    新外设输出队列读取结果 读取输出队列(
        const 新外设对话框定位&) const noexcept;
private:
    struct 外设持久只读结构 final {
        const 基础持久运行包* 会话 = nullptr;
        稳定编码 根, 词典分类根;
        std::array<稳定编码, 24> 键{};
        std::array<稳定编码, 6> 类型{};
        std::array<稳定编码, 2> 消息类型{};
        稳定编码 输出队列类型;
        friend bool operator==(const 外设持久只读结构&, const 外设持久只读结构&) = default;
    };
    基础持久状态 核验并装入持久只读结构(const 基础持久视图&, 稳定编码 原外设根,
        稳定编码 词典批次类型根, 稳定编码 正式中文, bool 核同冷建实例) noexcept;
    std::optional<新外设候选接收状态> 核验候选接收上下文已加锁(
        const std::shared_ptr<基础持久运行包>&, const std::shared_ptr<const 基础持久视图>&,
        const 基础持久追加候选&, const 外设持久只读结构* 已读结构 = nullptr) const;
    std::pair<基础持久状态, std::vector<新外设交互场景读取>> 读取当前权威外设窗口组已加锁(
        const 基础持久视图&, const 外设持久只读结构&, std::optional<稳定编码> 指定场景) const;
    std::pair<基础持久状态, std::vector<新外设交互场景读取>> 读取持久窗口组已加锁(
        std::optional<稳定编码> 指定场景 = {}) const;
    新外设对话框建立结果 建立或取得持久对话框场景(std::string_view, std::string_view) noexcept;
    新外设网页交互确认结果 明确确认持久本次网页交互(std::string_view, std::string_view) noexcept;
    新外设网页临时场景来源结果 读取持久确认已加锁(
        std::string_view 会话, std::string_view 对话框) const;
    struct 场景来源身份;
    场景来源身份 读取场景来源身份(稳定编码) const;
    新外设词典来源结果 读取词典来源已加锁(稳定编码) const;
    struct 特征变化读回 final {
        新外设事实状态 状态;
        std::optional<稳定编码> 状态节点, 动态节点;
        operator 新外设事实状态() const noexcept { return 状态; }
    };
    新外设输出队列结果 输出入列_已加锁(const 新外设输出入列请求&, std::optional<稳定编码> 来源动作={},
        std::optional<稳定编码> 关联问题={});
    新外设对话框定位 补齐消息集合(const 新外设对话框定位&);
    新外设事实状态 记录消息(const 新外设对话框定位&, 新外设消息方向,
        std::uint64_t, std::string_view, const 新状态强时间&, std::optional<稳定编码> 关联输出,
        std::optional<稳定编码> 接纳会话绑定人 = {});
    std::vector<稳定编码> 读取消息成员(稳定编码 特征节点) const;
    std::vector<新外设消息信息> 读取窗口消息_已加锁(
        const 新外设对话框来源&, 新外设消息方向) const;
    std::vector<新外设消息信息> 读取输出队列材料成员(
        const 新外设对话框定位&, 稳定编码 材料节点) const;
    std::vector<新外设消息信息> 读取输出队列成员(const 新外设对话框定位&) const;
    特征变化读回 更新输出队列(const 新外设对话框定位&,
        const std::vector<新外设消息信息>&, std::optional<稳定编码> 来源动作={});
    新外设消息信息 建立输出消息(const 新外设对话框定位&,
        const 新外设消息来源键&, std::string_view, std::optional<稳定编码> 关联问题);
    void 完成消息集合变化(const 新外设对话框定位&, 稳定编码 特征节点,
        稳定编码 新材料, const 新特征值添加结果&,
        const std::optional<新状态信息>& 前, const 新状态强时间&);
    std::optional<新状态信息> 读取最近特征状态(稳定编码 场景节点, 稳定编码 存在节点, 稳定编码 特征节点) const;
    特征变化读回 更新窗口特征并形成动态(const 新外设对话框定位&, 稳定编码 特征节点,
        const 新特征准确值&, const 新状态强时间&, std::optional<稳定编码> 来源动作={});
    void 核验并处理已发布动态(稳定编码 场景节点, 稳定编码 动态节点);
    新外设对话框定位 读取窗口定位(稳定编码 场景节点) const;
    // 按角色区分成员：窗口是唯一持有接收数量特征的成员；其余至多一个成员为交互者。
    std::pair<稳定编码, std::optional<稳定编码>> 区分窗口与交互者(const 新场景信息& 场景材料) const;
    std::optional<新外设对话框定位> 查找正式窗口(
        std::string_view 公开宿主会话, std::string_view 对话框标识) const;
    新外设网页交互确认结果 读取本次网页交互确认已加锁(
        std::string_view 公开宿主会话, std::string_view 对话框标识) const;
    稳定编码 读取类型特征(const std::vector<稳定编码>& 特征组, 稳定编码 类型根) const;
    std::string 读取文本特征(稳定编码 特征) const;
    新_世界树类& 世界_;
    新世界事实服务引用 服务_;
    新_场景类 场景_;
    std::optional<外设持久只读结构> 持久只读_;
    bool 持久开窗发布未决_ = false; // 随本次恢复绑定，使用外设互斥保护。
};

} // namespace 海中鱼巣
