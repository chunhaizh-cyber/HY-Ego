#pragma once

#include "新_世界树类.h"
#include "../领域/消息交互.数据.h"
#include "../领域/关系处理服务.h"
#include "../领域/语言分界.数据.h"
#include <array>
#include <map>
#include <filesystem>
#include <functional>
#include <mutex>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace 海中鱼巣 {
class 新词典接收场景提供接口;
class 新_外设世界树类;
class 重构_存在类;
class 重构_窗口消息类;
struct 重构_传输凭据;
struct 重构_窗口消息结果;
struct 重构_加工服务;
struct 重构_外设窗口;
class 重构_特征值类;
struct 重构_组成服务;
struct 重构_外设窗口结果;
struct 重构_交互确认结果;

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
    std::optional<稳定编码> 表达需求{};
    std::optional<稳定编码> 答复原消息{}, 答复正式表达{};
    std::span<const 基础联合节点快照> 答复读据{};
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
struct 新外设先发候选 final {
    新外设消息信息 实际发送;
    新外设消息信息 对应输出;
};
struct 新外设回复前先发候选结果 final {
    新外设事实状态 状态 = 新外设事实状态::未初始化;
    std::optional<新外设消息信息> 接收;
    std::vector<新外设先发候选> 候选组;
    基础只读预期 证据预期;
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

struct 新外设网页临时场景来源结果 final {
    新外设网页交互确认结果 确认;
    std::optional<稳定编码> 本窗外设对端;
    bool 本窗角色就绪 = false;
};

struct 新外设对话框建立结果 final {
    新外设事实状态 状态 = 新外设事实状态::入口拒绝;
    std::optional<新外设对话框定位> 定位;
};

// 借用共享事实服务，只拥有独立外设根及其对话框组织；不解释对方身份。
class 新_外设世界树类 final : public 新语言分界消息读取接口, public 外设消息关系读取接口 {
public:
    friend class 新_本能函数集;
    新外设消息信息 调用读取文件(class 新_方法类&,稳定编码 自我,稳定编码 现实,
        const std::filesystem::path& 文件,std::uint64_t 顺序);
    explicit 新_外设世界树类(新_世界树类&) noexcept;
    void 绑定交互变化通知(std::function<void(const 新外设变化通知&)>) noexcept;
    新世界初始化结果 初始化() noexcept;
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
    新外设网页交互确认结果 读取本次网页交互确认(
        std::string_view 公开宿主会话, std::string_view 对话框标识) const noexcept;
    新外设网页临时场景来源结果 读取已确认临时场景来源(
        std::string_view 公开宿主会话, std::string_view 对话框标识,
        bool 读取本窗角色就绪 = false) const noexcept;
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
    // 只由已核同实际网页提交号的收件回调调用；第一次保留真实收件时间。
    新外设事实状态 确认输出窗口收件(const 新外设对话框定位&, 稳定编码 输出节点,
        std::uint64_t 提交序号, std::string_view 正文, const 新状态强时间&) noexcept;
    // 从正式表达需求的单一关联读回原输出。只有本窗显示反馈后才有窗口收件时间。
    std::optional<新外设消息信息> 读取表达输出(稳定编码 表达需求) const noexcept;
    新外设消息保护结果 读取关联问题输出保护(稳定编码 Q) const noexcept override;
    std::optional<新外设消息信息> 读取消息(稳定编码 消息节点) const noexcept;
    新外设接收记录完整结果 读取场景当前及指定接收记录(
        std::span<const std::string> 活跃会话, std::span<const 稳定编码> 续办消息) const noexcept;
    // 已核验消息来源的窗口接收数量变化。时间只描述实际接收，不描述正文。
    新外设接收数量变化读取结果 读取接收数量变化(
        const 新外设消息来源键&, 稳定编码 消息节点) const noexcept;
    新外设事实状态 关联源窗身份自述定义(const 新外设消息信息& 预期消息,
        稳定编码 确认, 稳定编码 语言定义, std::vector<基础联合节点快照> 定义保护);
    新外设消息保护结果 读取消息保护(稳定编码 消息节点) const noexcept override;
    外设消息关系投影 读取正式消息关系字段(稳定编码,外设消息关系字段) const noexcept override;
    外设消息关系投影 核消息字段角色材料(外设消息关系字段,稳定编码) const noexcept override;
    外设正式窗口关系投影 读取正式网页确认原窗保护(稳定编码) const noexcept override;
    外设正式临时场景关系投影 读取确认临时场景关系保护(
        稳定编码, std::optional<稳定编码>) const noexcept override;
    外设正式窗口关系投影 读取正式接收数量变化窗口保护(稳定编码,稳定编码) const noexcept override;
    外设正式窗口关系投影 读取正式窗口关系保护(稳定编码,bool 按场景) const noexcept override;
    外设消息关系投影 判断正式窗口接收数量状态(稳定编码,稳定编码) const noexcept override;
    外设消息关系投影 判断正式窗口当前消息(稳定编码,统一关系当前消息方向,稳定编码,
        std::optional<稳定编码> 指定集合材料 = std::nullopt) const noexcept override;
    新外设回复前先发候选结果 读取回复前同窗实发候选(稳定编码 接收消息节点) const noexcept;
    std::vector<稳定编码> 文件段序(稳定编码 全文) const;
    // 只保存原段的交付位置，名称、学习结果和采用资格由各原所有者独读。
    struct 文件段进度 final { 稳定编码 前置{}, 词序{}, 词条{}, 采用{}; };
    文件段进度 读取文件段进度(稳定编码 消息) const;
    void 确认文件段进度(稳定编码 消息, 文件段进度 进度);
    bool 属于文件缓冲(稳定编码 消息) const;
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
    friend class 网页外设运行模块;
    static 重构_交互确认结果 核交本窗确认(const 重构_窗口消息类&,const 重构_存在类&,
        const 重构_组成服务&,const 重构_特征值类&,const 重构_外设窗口&,bool 提交) noexcept;
    static 重构_窗口消息结果 核交窗口传输(const 重构_窗口消息类&,const 重构_存在类&,
        const 重构_组成服务&,重构_特征值类&,const 重构_加工服务&,const 重构_外设窗口&,const 重构_传输凭据&) noexcept;
    static 重构_外设窗口结果 核交网页窗口(const 重构_存在类&, const 重构_组成服务&,
        重构_特征值类&, const std::string&, const std::string&, const 重构_外设窗口结果*) noexcept;
    std::mutex 交互通知互斥;
    std::function<void(const 新外设变化通知&)> 交互通知端口;
    void 投递交互变化(新外设通知类型, const 新外设对话框定位&) noexcept;
    struct 场景来源身份;
    场景来源身份 读取场景来源身份(稳定编码) const;
    新外设词典来源结果 读取词典来源已加锁(稳定编码) const;
    struct 特征变化读回 final {
        新外设事实状态 状态;
        std::optional<稳定编码> 状态节点, 动态节点;
        operator 新外设事实状态() const noexcept { return 状态; }
    };
    新外设输出队列结果 输出入列_已加锁(const 新外设输出入列请求&, std::optional<稳定编码> 来源动作={},
        std::optional<稳定编码> 关联问题={}, std::optional<稳定编码> 表达需求={},
        const 新外设输出提交请求* 答复=nullptr);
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
        const 新外设消息来源键&, std::string_view, std::optional<稳定编码> 关联问题,
        std::optional<稳定编码> 表达需求, const 新外设输出提交请求* 答复);
    void 完成消息集合变化(const 新外设对话框定位&, 稳定编码 特征节点,
        稳定编码 新材料, const 新特征值添加结果&,
        const std::optional<新状态信息>& 前, const 新状态强时间&);
    std::optional<新状态信息> 读取最近特征状态(稳定编码 场景节点, 稳定编码 存在节点, 稳定编码 特征节点) const;
    特征变化读回 更新窗口特征并形成动态(const 新外设对话框定位&, 稳定编码 特征节点,
        const 新特征准确值&, const 新状态强时间&, std::optional<稳定编码> 来源动作={});
    void 核验并处理已发布动态(稳定编码 场景节点, 稳定编码 动态节点);
    新外设对话框定位 读取窗口定位(稳定编码 场景节点) const;
    // 按角色区分成员：窗口是唯一持有接收数量特征的成员；其余至多一个成员为交互者。
    std::pair<稳定编码, std::optional<稳定编码>> 区分窗口与交互者(
        const 新场景信息& 场景材料, 新外设对话框定位* 同次定位 = nullptr) const;
    std::optional<新外设对话框定位> 查找正式窗口(
        std::string_view 公开宿主会话, std::string_view 对话框标识) const;
    新外设网页交互确认结果 读取本次网页交互确认已加锁(
        std::string_view 公开宿主会话, std::string_view 对话框标识) const;
    稳定编码 读取类型特征(const std::vector<稳定编码>& 特征组, 稳定编码 类型根) const;
    std::string 读取文本特征(稳定编码 特征) const;
    std::map<稳定编码,新外设消息信息> 文件缓冲_;
    std::map<稳定编码,稳定编码> 文件记录_;
    std::map<稳定编码,std::array<std::uint64_t,2>> 文件标识_;
    void 恢复文件来源();
    新_世界树类& 世界_;
    新世界事实服务引用 服务_;
    新_场景类 场景_;
};

} // namespace 海中鱼巣
