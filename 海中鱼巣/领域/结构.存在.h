#pragma once
#include "结构.关系合同.h"
#include "结构.状态.h"
#include "结构.特征概念.h"
#include "结构.存在概念引用.h"

namespace 海中鱼巣 {

struct 重构_零特征身份 {
    重构_存在身份 存在;
    基础数据::稳定码 存在根;
};
struct 重构_零特征结果 : 重构_结构回执 {
    std::optional<重构_零特征身份> 信息;
};

struct 重构_尝试绑定;
struct 重构_加工服务;
struct 重构_组成服务 {
    const 重构_场景类& 场景;
    const 重构_特征概念类& 类型;
    const 重构_特征类& 特征;
    const 重构_状态类& 状态;
};
struct 重构_单例初项 {
    std::variant<重构_非标量来源, 重构_治理类型来源> 来源;
    std::variant<std::int64_t, 基础数据::稳定码, 重构_首次空集> 初值;
};
struct 重构_单例信息 {
    重构_存在身份 身份;
    重构_概念身份 专属;
    基础数据::稳定码 角色, 原场景, 所属, 层级边;
    std::vector<重构_值史状态> 各项;
};
struct 重构_单例结果 : 重构_结构回执 { std::optional<重构_单例信息> 信息; };

struct 重构_组成信息 {
    重构_存在身份 父, 子;
    基础数据::稳定码 关系;
    重构_特征身份 所属整体;
    重构_概念身份 准确, 专属;
    重构_固定投影 首态;
    std::optional<重构_固定投影> 末态{};
    std::optional<基础数据::稳定码> 动态{};
};
struct 重构_组成结果 : 重构_结构回执 { std::optional<重构_组成信息> 信息; };

struct 重构_解除信息 {
    重构_存在身份 原父, 子;
    重构_特征身份 所属整体;
    重构_概念身份 准确, 专属;
    重构_固定投影 首态, 未知态;
};
struct 重构_解除结果 : 重构_结构回执 {
    std::optional<重构_解除信息> 信息;
    bool 已解除{};
};
struct 重构_类型组结果 : 重构_当前组结果 { bool 多候选=false; };
struct 重构_文本初项 {
    重构_概念身份 类型, 所属;
    std::variant<基础数据::稳定码, 重构_全材料域> 值;
};
struct 重构_文本成员 {
    重构_存在身份 存在;
    重构_概念身份 专属;
    基础数据::稳定码 场景, 成员关系;
    std::vector<重构_值史状态> 特征组;
};
struct 重构_文本成员结果 : 重构_结构回执 { std::optional<重构_文本成员> 信息; };

// 调用期凭据只由同库的外设来源所有者产生。端点不在库外再编号。
class 重构_外设目标 final {
    friend class 重构_存在类;
    friend class 重构_场景类;
    const 重构_场景类* 所属_;
    基础数据::稳定码 根_,场_,点_;
    重构_外设目标(const 重构_场景类& 属, 基础数据::稳定码 根,
        基础数据::稳定码 场, 基础数据::稳定码 点) : 所属_(&属),根_(根),场_(场),点_(点) {}
public:
    基础数据::稳定码 场景() const noexcept { return 场_; }
    重构_存在身份 成员() const noexcept { return {点_}; }
};
struct 重构_外设来源信息 {
    重构_外设目标 目标;
    重构_概念身份 场景专属;
    重构_值史状态 批次;
    std::string 批次原文; // 本次按 V 读出的完整内容，不另存身份。
};
struct 重构_外设来源结果 : 重构_结构回执 {
    std::optional<重构_外设来源信息> 信息;
    std::optional<重构_保存结果> 保存;
    std::optional<重构_文本单点结果> 准确;
};

struct 重构_内窗参与 {
    基础数据::稳定码 场景{},窗口副本{},自我{},本窗对端{};
};
struct 重构_内窗结果 : 重构_结构回执 {
    std::optional<重构_内窗参与> 信息;
};
struct 重构_外设窗口 {
    基础数据::稳定码 场景{},窗口{},本窗对端{};
    std::array<std::string,2> 来源;
    // 会话、窗口键、收数、收文、发数、发文、收史、发史、待发。
    std::array<重构_值史状态,9> 特征;
};
struct 重构_外设窗口结果 : 重构_结构回执 {
    std::optional<重构_外设窗口> 信息;
    std::array<重构_保存结果,2> 原值;
    std::array<重构_文本单点结果,2> 单点;
};

class 重构_存在类 final {
    friend class 重构_任务承接;
    friend class 新_外设世界树类;
    friend class 新_世界树类;
    重构_内窗结果 办理内窗(const struct 重构_窗口出站环境&,const struct 重构_交互确认&,
        基础数据::稳定码,bool,基础数据::变化组) const noexcept;
    bool 核内窗参与(const 重构_组成服务&,const 重构_外设窗口&,const 重构_内窗参与&,bool,
        基础数据::变化组&,重构_结构回执&) const;
    friend class 重构_窗口消息类;
    重构_外设窗口结果 办理外设窗口(const 重构_组成服务&,const 重构_特征值类&,
        基础数据::稳定码,const std::array<std::string,2>*,重构_特征值类*,基础数据::变化组* 联=nullptr) const noexcept;
    friend class 重构_需求类;
    friend class 重构_外设来源;
    重构_外设来源结果 办理来源(const 重构_组成服务&, const 重构_特征值类&,
        const std::string*, 重构_特征值类*, std::optional<基础数据::稳定码>) const noexcept;
    friend class 重构_特征概念类;
    bool 核集合目标(基础数据::稳定码, bool, 基础数据::稳定码&, 基础数据::变化组&, 重构_结构回执&) const;
    friend class 重构_自我初始化;
    重构_单例结果 单例场景(const 重构_组成服务&, const 重构_特征值类&, 基础数据::稳定码,
        const char*, const char*, std::span<const 重构_单例初项>, bool, 基础数据::变化组* = nullptr) const noexcept;
    friend class 重构_权限人初始化;
    bool 核文本服务(const 重构_组成服务&, const 重构_特征值类&, bool, 重构_结构回执&) const;
    struct 身份凭据 {
        基础数据::稳定码 键{},来源{};
        基础数据::变化组* 联{};
    };
    重构_文本成员结果 现实文本成员(const 重构_组成服务&, const 重构_特征值类&,
        基础数据::稳定码, const char*, std::span<const 重构_文本初项>,
        bool, std::optional<重构_存在身份>,const 身份凭据* =nullptr) const noexcept;
    friend class 重构_关系概念类;
    friend class 重构_关系实例类;
    bool 参加说话者指代(const 重构_组成服务&,const 重构_特征值类&,基础数据::端点,
        基础数据::端点&,基础数据::稳定码,基础数据::稳定码,基础数据::稳定码,
        基础数据::变化组&,重构_结构回执&) const;
    bool 签发连接(重构_规范连接, 重构_连接签名&, 基础数据::变化组&, 重构_结构回执&) const;
    std::array<基础数据::稳定码,4> 组成键_{};
    bool 组成就绪_ = false;
    std::array<基础数据::稳定码,1> 域键_{};
    重构_解除结果 解除投影(const 重构_尝试绑定&, const 重构_组成服务&, 重构_存在身份, 基础数据::变化组*) const noexcept;
    bool 核父链(const 重构_尝试绑定&, const 重构_组成服务&, 基础数据::稳定码, 基础数据::稳定码,
        基础数据::变化组&, 重构_结构回执&) const;
    重构_组成结果 组成(const 重构_尝试绑定&, const 重构_组成服务&, 重构_存在身份,
        std::optional<重构_存在身份>, 基础数据::变化组* = nullptr) const noexcept;
    bool 参加颜色(struct 重构_颜色参与&) const;
    friend class 重构_因果类;
    friend class 重构_场景类;
    新_基础数据集& 库_;
    const 重构_存在概念引用类& 概念_;
    std::array<基础数据::稳定码, 2> 键_{};
    bool 就绪_ = false;
    bool 核子身份(const 基础数据::读取结果&, std::size_t, 基础数据::稳定码,
        基础数据::稳定码&, 重构_结构回执&) const;
    bool 可用() const noexcept;
    重构_直接特征结果 直接范围(重构_存在身份,基础数据::变化组*) const noexcept;
    void 参加专属投影(基础数据::稳定码, 基础数据::本片位置, 基础数据::变化组&) const;
    friend class 重构_世界树成员组合;
    bool 准备空存在(基础数据::变化组&, 基础数据::本片位置&, 重构_结构回执&) const;
    bool 核成员身份组(std::span<const 重构_存在身份>, std::vector<基础数据::稳定码>&,
        基础数据::变化组&, 重构_结构回执&) const;
    bool 同组建立(基础数据::变化组&, 基础数据::本片位置, 重构_结构回执&) const;
    void 取证(基础数据::读取请求&, const 基础数据::稳定码&, bool 已取根 = false) const;
    bool 核验(const 基础数据::读取结果&, std::size_t, const 基础数据::稳定码&,
        重构_零特征身份&, 重构_结构回执&, bool 已核根 = false) const;
public:
    重构_存在类(新_基础数据集& 库, const 重构_存在概念引用类& 概念) noexcept : 库_(库), 概念_(概念) {}
    重构_存在类(const 重构_存在类&) = delete;
    重构_存在类& operator=(const 重构_存在类&) = delete;
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_外设窗口结果 按场景读取外设窗口(const 重构_组成服务& 服务,const 重构_特征值类& 值,
        基础数据::稳定码 场) const noexcept {return 办理外设窗口(服务,值,场,nullptr,nullptr);}
    // 只核库内事实。提供者可用性及本次批次匹配由外设所有者另核。
    重构_外设来源结果 按场景读取词典来源(const 重构_组成服务& 服务,
        const 重构_特征值类& 值, 基础数据::稳定码 场) const noexcept {
        return 办理来源(服务,值,nullptr,nullptr,场);
    }
    重构_类型组结果 读取直接类型组(重构_存在身份,const 重构_特征类&,const 重构_特征概念类&,
        重构_非标量来源,bool 仅单项,std::optional<重构_存在身份> 对比={}) const noexcept;
    重构_直接特征结果 读取直接特征身份(重构_存在身份) const noexcept;
    重构_组成结果 变更组成(const 重构_尝试绑定&, const 重构_组成服务&, const 重构_加工服务&, 重构_存在身份,
        基础数据::稳定码, 重构_存在身份) noexcept;
    重构_组成结果 读取组成变化(const 重构_尝试绑定&, const 重构_组成服务&, const 重构_加工服务&, 重构_存在身份) const noexcept;
    重构_解除结果 解除首次组成(const 重构_尝试绑定&, const 重构_组成服务&, 重构_存在身份 原父,
        重构_存在身份 子, 基础数据::稳定码 原关系) noexcept;
    重构_解除结果 读取解除结果(const 重构_尝试绑定&, const 重构_组成服务&, 重构_存在身份 子) const noexcept;
    重构_结构回执 初始化组成(重构_引导方式) noexcept;
    重构_组成结果 建立首次组成(const 重构_尝试绑定&, const 重构_组成服务&,
        重构_存在身份 父, 重构_存在身份 子) noexcept;
    重构_组成结果 读取直接组成(const 重构_尝试绑定&, const 重构_组成服务&, 重构_存在身份 子) const noexcept;
    重构_零特征结果 核零特征身份(const 重构_存在身份&) const noexcept;
};
} // namespace 海中鱼巣
