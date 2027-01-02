#pragma once
#include <set>
#include "结构.关系合同.h"
#include "结构.动态.h"
#include "结构.动态概念.h"
#include "结构.存在.h"

namespace 海中鱼巣 {
struct 重构_世界类型身份 {
    基础数据::稳定码 编码;
    bool operator==(const 重构_世界类型身份&) const = default;
};
struct 重构_场景身份 { 基础数据::稳定码 编码; };
struct 重构_世界登记 {
    重构_世界类型身份 现实, 自然语言, 内部治理, 模拟, 抽象, 外设;
};
struct 重构_世界根信息 {
    重构_场景身份 场景, 全局根;
    重构_世界类型身份 类型;
    重构_世界存在身份 身份;
    基础数据::稳定码 挂接;
};
struct 重构_世界结果 : 重构_结构回执 {
    std::optional<重构_世界根信息> 信息;
};
struct 重构_世界组结果 : 重构_结构回执 {
    std::optional<std::vector<重构_世界根信息>> 信息;
};
// 入口角色按本库已登记世界类型交付，读回顺序不代表身份。
struct 重构_入口世界 {
    重构_世界根信息 现实, 自然语言, 内部治理;
    std::optional<重构_世界根信息> 外设;
};
struct 重构_入口世界结果 : 重构_结构回执 {
    std::optional<重构_入口世界> 信息;
};
struct 重构_场景引导结果 : 重构_结构回执 {
    std::optional<重构_场景身份> 全局根;
    std::optional<重构_世界登记> 登记;
    std::array<重构_结构回执, 3> 首三世界;
};

struct 重构_尝试绑定 { 重构_场景身份 抽象根, 已绑定, 目标; };
struct 重构_加工服务 {
    const 重构_特征值类& 材料;
    const 重构_特征概念类& 类型;
    const 重构_特征类& 特征;
    const 重构_动态类& 动态;
    const 重构_动态概念类& 分类;
};
struct 重构_颜色命中 { 重构_颜色材料身份 值; std::int64_t 次数; };
struct 重构_变化段 {
    重构_动态身份 动态;
    重构_概念身份 实例概念;
};
struct 重构_颜色变化 {
    重构_特征身份 特征;
    重构_概念身份 专属, 准确;
    重构_颜色材料身份 当前, 标准;
    std::vector<重构_颜色命中> 历史;
    std::vector<重构_颜色材料身份> 聚合;
    std::vector<重构_固定投影> 状态组;
    std::optional<基础数据::稳定码> 动态;
    std::optional<重构_概念身份> 实例概念;
    std::optional<重构_基础条件> 条件;
    // 第i项连接状态i与i+1。单项投影仅指最近一次变化。
    std::vector<重构_变化段> 变化序列;
};
struct 重构_加工结果 : 重构_结构回执 {
    std::optional<重构_颜色变化> 信息;
    bool 当前改变{};
};
struct 重构_子场景存在 {
    重构_存在身份 存在;
    基础数据::稳定码 概念;
};
struct 重构_子场景信息 {
    重构_场景身份 场景, 直接父, 世界根;
    基础数据::稳定码 层级边;
    重构_子场景存在 身份;
};
struct 重构_子场景结果 : 重构_结构回执 {
    std::optional<重构_子场景信息> 信息;
};

enum class 重构_成员范围 { 直接, 含子树 };
struct 重构_本地成员 {
    重构_场景身份 所属;
    重构_存在身份 存在;
    基础数据::稳定码 概念, 归属;
};
struct 重构_成员投影 {
    重构_场景身份 世界根, 起点;
    std::vector<重构_本地成员> 成员;
};
struct 重构_成员结果 : 重构_结构回执 {
    std::optional<重构_成员投影> 信息;
};

struct 重构_外设标识信息 {
    重构_概念身份 类型;
    std::optional<基础数据::稳定码> 引用; // 已核合法无当前值时为空。
};
struct 重构_外设标识结果 : 重构_结构回执 { std::optional<重构_外设标识信息> 信息; };

class 重构_场景类 final {
    friend class 重构_世界树引用组合;
    friend class 重构_世界树词典组合;
    bool 核内窗归属(const struct 重构_内窗参与&,const std::set<基础数据::稳定码>&,基础数据::变化组&,重构_结构回执&,基础数据::稳定码&) const;
    friend class 重构_世界树变化组合;

    friend class 重构_任务承接;
    friend class 重构_窗口消息类;
    friend class 重构_方法登记;
    bool 参加方法(struct 重构_治理参与&) const;
    friend class 重构_关系概念类;
    friend class 重构_关系实例类;
    bool 参加来话场景(const 新_基础数据集&,基础数据::稳定码,基础数据::变化组&,重构_结构回执&) const;
    friend class 重构_动态类;
    bool 签发连接(重构_规范连接, 重构_连接签名&, 基础数据::变化组&, 重构_结构回执&) const;
    friend class 重构_存在类;
    friend class 重构_特征概念类;
    static bool 核外设类型(新_基础数据集&, 基础数据::稳定码&, 基础数据::变化组&, 重构_结构回执&);
    bool 参加内窗组织(基础数据::稳定码,基础数据::稳定码,基础数据::稳定码,基础数据::端点,
        基础数据::变化组&,重构_结构回执&) const;
    bool 核外设路径(基础数据::稳定码, 基础数据::稳定码, 基础数据::稳定码,
        基础数据::变化组&, 重构_结构回执&) const;
    bool 参加现实成员(基础数据::稳定码, 基础数据::端点, 基础数据::稳定码&,
        基础数据::变化组&, 重构_结构回执&) const;
    friend class 接收需求认知服务;
    bool 核现实专名范围(const 新_基础数据集&, 基础数据::稳定码, 基础数据::变化组&, 重构_结构回执&, bool&) const;
    bool 核直接工作成员(基础数据::稳定码, 基础数据::稳定码, 基础数据::变化组&, 重构_结构回执&) const;
    bool 复核组成(const 基础数据::变化组&, 重构_结构回执&) const;
    std::array<基础数据::稳定码,1> 成员键_{};
    bool 成员就绪_ = false;
    friend class 重构_世界树成员组合;
    bool 核成员组合(const 重构_存在类&, 重构_结构回执&) const noexcept;
    bool 准备成员挂接(const 重构_尝试绑定&, 基础数据::本片位置,
        基础数据::变化组&, 重构_结构回执&) const;
    bool 核成员路径(const 重构_尝试绑定&, std::span<const 重构_场景身份>,
        基础数据::变化组&, 重构_结构回执&) const;
    重构_成员结果 查成员关系(const 重构_尝试绑定&, std::span<const 重构_场景身份>,
        std::optional<重构_存在身份>, 重构_成员范围, 基础数据::变化组&) const noexcept;
    friend class 重构_因果类;
    // 前三项为存在投影和材料域，其余为动态。沿用既有键位，两组独立绑定。
    std::array<基础数据::稳定码,16> 加工键_{};
    bool 动态就绪_ = false, 投影就绪_ = false;
    bool 核发生范围(const 重构_尝试绑定&, const 重构_加工服务&, 基础数据::变化组&, 重构_结构回执&) const;
    bool 核暂持变化(重构_变化参与&,基础数据::稳定码,基础数据::稳定码) const;
    bool 核动态挂接(重构_变化参与&, 基础数据::稳定码) const;
    bool 同类型标记(基础数据::稳定码 类) const noexcept { return 类==键_[0]; }
    重构_世界结果 核语言归属(const 重构_场景身份&,基础数据::变化组&) const;
    重构_世界组结果 核现实治理范围(基础数据::变化组&) const;
    重构_世界结果 查询外设根() const noexcept { return 查询世界根({键_[12]}); }
    基础数据::读取项 场景类型项(基础数据::稳定码 本) const;
    基础数据::读取项 直属成员项(基础数据::稳定码 本) const;
    基础数据::读取项 反查成员项(基础数据::稳定码 人) const;
    bool 核场景类型(const std::vector<基础数据::命中>&,基础数据::稳定码,重构_结构回执&) const;
    bool 核成员反向(const std::vector<基础数据::命中>&,基础数据::稳定码,基础数据::稳定码,重构_结构回执&) const;
    bool 取单成员(const std::vector<基础数据::命中>&,基础数据::稳定码,基础数据::稳定码&,重构_结构回执&) const;
    bool 核成员行(const 基础数据::命中&,基础数据::稳定码,基础数据::稳定码&) const;
    基础数据::本片位置 准备直属场景(基础数据::稳定码,基础数据::变化组&) const;
    重构_世界结果 查询语言根() const noexcept { return 查询世界根({键_[8]}); }
    void 挂接新成员(基础数据::端点 场,基础数据::本片位置 本,基础数据::变化组& 组) const {
        组.项.emplace_back(基础数据::变化项{基础数据::新字段{场,成员键_[0],基础数据::端点{本}}});
    }
    重构_世界结果 查询抽象根() const noexcept;
    struct 动态字段 {
        基础数据::稳定码 挂接,动态类型,类型,时间,类别,实例类型,分类;
        std::array<基础数据::稳定码,4> 引用; // 主题、前态、后态、实例
    };
    动态字段 取动态字段() const noexcept {
        const auto& k=加工键_;
        return {k[3],k[4],k[13],k[9],k[15],k[11],k[12],{k[5],k[6],k[7],k[8]}};
    }
    基础数据::稳定码 动态前态键() const noexcept { return 加工键_[6]; }
    bool 投影域匹配(基础数据::稳定码 域) const noexcept { return 加工键_[2] == 域; }
    bool 引用动态可用() const noexcept { return 动态就绪_; }
    bool 变化可用() const noexcept { return 投影就绪_ && 动态就绪_ && 就绪_; }
    重构_变化参与 变化材料(const 重构_加工服务&, 重构_结构回执&, 基础数据::稳定码,
        基础数据::稳定码 = {}, 基础数据::稳定码 = {}) const;
    struct 重构_复合参与 复合材料(const 重构_加工服务&, 重构_复合结果&, 重构_特征值类*) const;
    bool 核写复合挂接(重构_复合参与&, 基础数据::稳定码, 基础数据::稳定码) const;
    void 挂接变化(重构_变化参与&) const;
    struct 核路径 {
        std::span<const 重构_场景身份> 路;
        基础数据::变化组* 保护;
        std::optional<重构_子场景信息> 末;
    };
    新_基础数据集& 库_;
    const 重构_存在类& 存在_;
    std::array<基础数据::稳定码, 14> 键_{};
    friend class 重构_状态类;
    const 基础数据::稳定码& 状态列表键() const noexcept { return 键_.back(); }
    bool 就绪_ = false;
    struct 全局核查 {
        基础数据::变化组 保护;
        std::map<基础数据::稳定码, 基础数据::外部关系> 挂接组;
    };
    重构_世界登记 世界登记() const noexcept { return 重构_世界登记{{键_[7]}, {键_[8]}, {键_[9]}, {键_[10]}, {键_[11]}, {键_[12]}}; }
    重构_世界组结果 取世界根组(std::span<const 重构_世界类型身份>, 基础数据::变化组*) const noexcept;
    bool 参加单例场景(基础数据::稳定码, 基础数据::稳定码, 基础数据::端点,
        基础数据::稳定码&, 基础数据::稳定码&, 基础数据::稳定码&,
        基础数据::变化组&, 重构_结构回执&) const;
    bool 核全局(重构_结构回执&, 全局核查* = nullptr) const;
    重构_世界结果 世界(const 重构_世界类型身份&, bool 建立, 核路径* 路径 = nullptr,
        const 基础数据::外部关系* 已定位 = nullptr) const noexcept;
    bool 同源组合(const 新_基础数据集&, const 重构_组成服务&, const 重构_存在类&) const noexcept;
    bool 参加治理子场景(基础数据::稳定码, 基础数据::变化组&, 重构_结构回执&) const;
    void 参加状态(基础数据::端点, 基础数据::本片位置, 基础数据::变化组&) const;
    friend class 重构_词条类;
    friend class 重构_指代类;
    重构_子场景结果 核子场景(std::size_t, std::span<const 重构_场景身份>) const noexcept;
    重构_子场景结果 建立子场景(std::size_t, std::span<const 重构_场景身份>) noexcept;
public:
    重构_场景类(新_基础数据集& 库, const 重构_存在类& 存在) noexcept : 库_(库), 存在_(存在) {}
    重构_场景类(const 重构_场景类&) = delete;
    重构_场景类& operator=(const 重构_场景类&) = delete;
    重构_外设标识结果 核外设标识(const 重构_特征概念类&, const 重构_外设目标&,
        重构_概念身份, const std::optional<重构_准确值载体>&) const noexcept;
    重构_结构回执 初始化成员结构(重构_引导方式) noexcept;
    重构_子场景结果 建立本地分支(const 重构_尝试绑定&) noexcept;

    重构_结构回执 初始化动态结构(重构_引导方式) noexcept;
    重构_结构回执 初始化投影结构(重构_引导方式) noexcept;
    重构_场景状态结果 读取状态身份(重构_场景身份) const noexcept;
    重构_场景引导结果 系统引导(重构_引导方式) noexcept;
    重构_世界结果 按需引导(const 重构_世界类型身份&) noexcept;
    重构_世界组结果 读取世界根组(std::span<const 重构_世界类型身份>) const noexcept;
    重构_入口世界结果 参加世界根核验(重构_根读证&, bool 含外设) const noexcept;
    重构_世界结果 查询世界根(const 重构_世界类型身份&) const noexcept;
    重构_世界结果 读取世界根(const 重构_场景身份&) const noexcept;
    重构_子场景结果 开始抽象尝试(重构_场景身份 抽象根) noexcept;
    重构_子场景结果 核抽象尝试(重构_场景身份 抽象根, 重构_场景身份 已绑定, 重构_场景身份 目标) const noexcept;
    重构_子场景结果 建立现实子场景(std::span<const 重构_场景身份> 父路径) noexcept;
    重构_子场景结果 核现实子场景(std::span<const 重构_场景身份> 路径) const noexcept;
    std::optional<重构_场景身份> 全局根引用() const noexcept;
};
} // namespace 海中鱼巣
