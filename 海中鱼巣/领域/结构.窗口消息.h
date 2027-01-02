#pragma once
#include "结构.存在.h"

namespace 海中鱼巣 {
enum class 重构_传输阶段 { 来话, 入队, 领取, 完整写出, 窗口确认 };
enum class 重构_消息方向 : std::int64_t { 接收=1, 发送=2, 输出=3 };
// 原服务在已核业务依据后封装本次读据。生命周期限于本次同步提交，不持有数据库或写请求。
class 重构_出站原据 final {
    friend class 字段询问本能运行服务;
    friend class 接收需求认知服务;
    friend class 重构_窗口消息类;
    using 码=基础数据::稳定码;
    friend class 重构_世界树引用组合;
    friend class 网页外设运行模块;
    const struct 重构_入尾依据* 入尾_{};
    const 新_基础数据集* 库_;
    码 场_,窗_,问题_,需求_,来话_,回答_;
    std::array<std::string,2> 来源_;
    std::string 正文_;
    std::vector<基础数据::必要前提> 保护_;
    重构_出站原据(const 新_基础数据集& 库,const 重构_外设窗口& 页,码 问题,码 需求,
        码 来话,码 回答,std::string 原文,std::vector<基础数据::必要前提> 证)
        : 库_(&库),场_(页.场景),窗_(页.窗口),问题_(问题),需求_(需求),来话_(来话),回答_(回答),
          来源_(页.来源),正文_(std::move(原文)),保护_(std::move(证)) {}
public:
    重构_出站原据(const 重构_出站原据&)=delete;
    重构_出站原据& operator=(const 重构_出站原据&)=delete;
};
struct 重构_传输凭据 {
    重构_传输阶段 阶段{};
    std::uint64_t 序号{};
    std::string 正文;
    基础数据::稳定码 输出{}, 回应输出{}, 绑定人{}, 表达需求{}, 答复原消息{}, 答复正式表达{};
    std::int64_t 时间{};
    基础数据::稳定码 关联问题{};
    const 重构_出站原据* 原据{};
    private:
    friend class 重构_世界树引用组合;
    friend class 重构_窗口消息类;
    friend class 网页外设运行模块;
    基础数据::稳定码 许可原件{},许可字段{};
    std::optional<重构_内窗参与> 来话参与{};
};
struct 重构_窗口消息 {
    基础数据::稳定码 身份{},场景{},窗口{},原文{},关联输出{},绑定人{},表达需求{},答复原消息{},答复正式表达{};
    基础数据::稳定码 关联问题{};
    重构_消息方向 方向{};
    std::uint64_t 序号{};
    std::int64_t 时间{},收件时间{};
    std::string 正文;
    基础数据::稳定码 自述{};
};
enum class 重构_消息待办 { 无, 上层关联核交 };
struct 重构_窗口消息结果 : 重构_结构回执 {
    // 仅输出按码独读时交同根已核的实发身份。无实发记录不说明仍在排队。
    std::optional<基础数据::稳定码> 实发身份;
    std::optional<重构_窗口消息> 信息;
    // 当轮按 O 核 S、按 S 核 O 的另一端。待发不推定实发，接收的显式回复另走回应。
    std::optional<重构_窗口消息> 出站对件;
    // 仅同窗接收联读交付两件原据，不作为原问语义或答案。
    struct 关联原据 { 重构_窗口消息 输出,实发; };
    std::optional<关联原据> 回应;
    struct 在先原据 {
        基础数据::稳定码 问题{},输出{},实发{},原文{};
        std::int64_t 出站时间{},实发时间{};
        基础数据::稳定码 表达需求{};
        std::string 正文;
    };
    std::vector<在先原据> 待核原问;
    std::optional<重构_传输阶段> 已核阶段;
    重构_消息待办 待办{};
    std::optional<重构_保存结果> 保存;
    基础数据::稳定码 后态{},动态{},数量态{},数量动态{},内容态{},内容动态{},原角色{};
};
// 本次网页明确确认独立于实发消息收件回执，不承诺内部双方角色就绪。
struct 重构_交互确认 {
    基础数据::稳定码 确认{},场景{},窗口{},外设对端{};
    std::int64_t 确认UTC纳秒{};
    bool operator==(const 重构_交互确认&) const = default;
};
struct 重构_交互确认结果 : 重构_结构回执 {
    std::optional<重构_交互确认> 信息;
};
class 重构_窗口消息类 final {
    friend class 重构_世界树引用组合;
    using 码=基础数据::稳定码;
    新_基础数据集* 库_{};

    friend class 服务对象本能运行服务;
    std::array<码,37> 键_{};
    bool 核单次(码,码&,std::string_view,std::int64_t,基础数据::变化组&,重构_结构回执&) const;
    bool 核同次出站(码,码,码,std::int64_t,基础数据::变化组&,重构_结构回执&) const;
    bool 消费单次(const 重构_传输凭据&,基础数据::端点,基础数据::变化组&,重构_结构回执&) const;
    bool 同库(const 新_基础数据集& 库) const noexcept {return 库_==&库;}
    码 临时自我字段() const noexcept {return 键_[33];}
    bool 核来话角色(const 重构_外设窗口&,const 重构_内窗参与&,
        std::uint64_t&,码&,bool,基础数据::变化组&,重构_结构回执&) const;
    void 核办确认(const 重构_外设窗口& 页,const 重构_外设窗口& 原页,std::optional<std::int64_t> 提交时刻,基础数据::变化组* 联,std::optional<基础数据::本片位置>& 新,基础数据::变化组& 组,重构_交互确认结果& 回) const;
    bool 核键(基础数据::变化组&,重构_结构回执&) const;
    bool 定位(const 重构_外设窗口&,重构_消息方向,std::uint64_t,码&,基础数据::变化组&,重构_结构回执&) const;
    bool 查出站(int,码,码&,基础数据::变化组&,重构_结构回执&) const;
    bool 核自述来源(const 重构_窗口消息&,基础数据::端点,基础数据::变化组&,重构_结构回执&) const;
    bool 核消息(const 重构_外设窗口&,码,const 重构_特征值类&,重构_窗口消息&,
        基础数据::变化组&,重构_结构回执&,bool 允许输出=true,重构_窗口消息* 答复来话=nullptr) const;
    friend class 重构_任务承接;
    friend class 新_任务工作线程类;
    friend class 网页外设运行模块;
    friend class 接收需求认知服务;
    void 核读队首(const 重构_外设窗口& 页,const 重构_组成服务& 服务,const 重构_特征值类& 值,const 重构_外设窗口& 原,基础数据::变化组& 组,重构_窗口消息结果& 回) const;
    bool 核在先(const 重构_外设窗口&,const 重构_组成服务&,const 重构_特征值类&,const 重构_窗口消息&,
        基础数据::变化组&,重构_结构回执&,std::vector<重构_窗口消息结果::在先原据>&) const;
    void 核读消息(const 重构_外设窗口& 页,const 重构_组成服务& 服务,const 重构_特征值类& 值,码 消息,const 重构_外设窗口* 本窗,std::uint64_t 实发序号,基础数据::变化组* 来话联收,bool 按输出,基础数据::变化组& 组,重构_窗口消息结果& 回) const;
    bool 定位原据(const 重构_传输凭据&,码&,基础数据::变化组&,重构_结构回执&) const;
    bool 核出站凭据(const 重构_外设窗口&,const 重构_传输凭据&,基础数据::变化组&,重构_结构回执&) const;
    bool 保存正文(重构_特征值类&,const 重构_传输凭据&,码&,重构_窗口消息结果&) const;
    void 准备消息(const 重构_外设窗口&,const 重构_传输凭据&,重构_消息方向,码,码,基础数据::端点&,基础数据::变化组&) const;
    void 准备确认(码,std::int64_t,基础数据::变化组&) const;
public:
    重构_结构回执 初始化(新_基础数据集&,重构_引导方式) noexcept;
};
}

namespace 海中鱼巣 {
struct 重构_窗口出站环境 {
    const 重构_窗口消息类& 消息;
    const 重构_存在类& 存在;
    const 重构_组成服务& 服务;
    重构_特征值类& 值;
    const 重构_加工服务& 动服;
    const 重构_外设窗口& 页;
    std::uint64_t 序号;
    std::int64_t 时间;
};
}
