#pragma once
#include "结构.特征概念.h"

namespace 海中鱼巣 {
struct 重构_比较身份 {
    基础数据::稳定码 编码{};
    bool operator==(const 重构_比较身份&) const = default;
};
enum class 重构_比较用途 : std::int64_t { 目标判断=4182001 };
enum class 重构_比较算法 { 同域I64右减左饱和=1, 同域枚举等于集合=2 };
enum class 重构_比较侧位 { 实际B=1,目标A=2 };

// 定义投影。输入和输出均取正式 FT，不复制到 K，不携带调用期的目标或实例值。
struct 重构_比较事实 {
    重构_比较身份 身份;
    重构_比较用途 用途;
    重构_比较算法 算法;
    基础数据::稳定码 算法标识;
    重构_先天类型信息 输入,输出;
    static constexpr auto 左=重构_比较侧位::实际B;
    static constexpr auto 右=重构_比较侧位::目标A;
    static constexpr std::int64_t 缩放分子=1,缩放分母=1;
};
struct 重构_比较绑定结果 : 重构_结构回执 { std::optional<重构_比较事实> 事实; };

class 重构_比较绑定类 final {
    friend class 重构_目标比较初始化;
    friend class 重构_根目标类;
    基础数据::稳定码 类型字段() const noexcept {return 键_[0];}
    新_基础数据集& 库_;
    const 重构_特征概念类& 类型_;
    std::array<基础数据::稳定码,7> 键_{};
    bool 就绪_{},首建_{};
    struct 声明 {
        重构_概念身份 输出;
        重构_比较算法 算法;
    };
    重构_比较绑定结果 取绑定(重构_比较身份,重构_概念身份,重构_比较用途,const 声明*,基础数据::变化组* = nullptr) const noexcept;
public:
    重构_比较绑定类(新_基础数据集& 库,const 重构_特征概念类& 类型) noexcept : 库_(库),类型_(类型) {}
    重构_比较绑定类(const 重构_比较绑定类&)=delete;
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_比较绑定结果 按码读取(重构_比较身份) const noexcept;
    重构_比较绑定结果 读取当前(重构_概念身份,重构_比较用途) const noexcept;
};
} // namespace 海中鱼巣
