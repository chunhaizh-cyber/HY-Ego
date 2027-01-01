#pragma once
#include "结构.特征概念.h"

namespace 海中鱼巣 {
enum class 重构_基础条件 : std::int64_t { 不同 = 1, 相同, 不同且维度无方向 };
enum class 重构_比较位置 : std::int64_t { 同主体同一特征前早于后且按绑定类型等价规则 = 1 };
struct 重构_基础动态定义 {
    重构_概念身份 身份, 直接上位, 主体角色上界;
    重构_比较位置 位置;
    重构_基础条件 结果;
    基础数据::稳定码 上位边;
};
struct 重构_基础分类项 : 重构_结构回执 {
    std::optional<重构_基础动态定义> 定义;
};
struct 重构_基础分类结果 : 重构_结构回执 {
    std::optional<重构_概念身份> 变化根;
    std::array<重构_基础分类项,3> 分类;
    std::size_t 完成数{};
};
class 重构_动态概念类 final {
    friend class 重构_世界树变化组合;

    friend class 重构_方法登记;
    friend class 服务值结算本能运行服务;
    friend class 动作方法投影服务;
    friend class 重构_任务承接;
    重构_结构回执 核治理投影(新_基础数据集&,基础数据::稳定码 定义,基础数据::稳定码 主体,
        基础数据::稳定码 目标,基础数据::稳定码 类型,bool 虚拟任务,bool 建,基础数据::稳定码&,基础数据::变化组* = nullptr,bool 虚拟方法=false) const noexcept;
    friend class 重构_因果类;
    重构_结构回执 来源动作键(新_基础数据集&,std::array<基础数据::稳定码,10>&,基础数据::变化组&) const noexcept;
    重构_结构回执 核治理动作(新_基础数据集&,const struct 重构_服务治理定义&,bool,基础数据::稳定码&) const noexcept;
    bool 定位作用结果(新_基础数据集&,基础数据::稳定码,基础数据::稳定码,
        std::vector<基础数据::稳定码>&,基础数据::变化组&,重构_结构回执&) const;
    bool 声明动作(struct 重构_原声明&,bool,基础数据::变化组&,重构_结构回执&) const;
    friend class 重构_动态类;
    bool 参加复合(struct 重构_复合参与&) const;
    friend class 重构_场景类;
    bool 准备引用分类(struct 重构_变化参与&, bool) const;
    bool 参加原子变化(struct 重构_变化参与&,重构_基础条件=重构_基础条件::不同且维度无方向) const;
    friend class 重构_概念类;
    重构_概念类& 所属_;
    std::array<基础数据::稳定码,6> 键_{};
    bool 就绪_ = false, 首建_ = false;
    explicit 重构_动态概念类(重构_概念类& 所属) noexcept : 所属_(所属) {}
    重构_基础分类项 分类项(std::size_t, 基础数据::稳定码, bool, 基础数据::变化组* = nullptr) const noexcept;
    重构_基础分类结果 分类组(bool) const noexcept;
public:
    重构_动态概念类(const 重构_动态概念类&) = delete;
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_基础分类结果 建立或取得基础分类() noexcept { return 分类组(true); }
    重构_基础分类结果 读取基础分类() const noexcept { return 分类组(false); }
};
} // namespace 海中鱼巣
