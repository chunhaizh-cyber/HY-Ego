#pragma once
#include "结构.比较绑定.h"

namespace 海中鱼巣 {
struct 重构_目标参照 {
    重构_概念身份 身份;
    重构_先天类型信息 类型;
    std::optional<std::int64_t> 值;
    std::optional<重构_二次域> 区间;
    std::optional<std::array<std::int64_t,2>> 枚举集合;
};
struct 重构_根目标 {
    重构_概念身份 差值类型, 条件;
    bool 精确相等{};
    重构_目标参照 参照;
    重构_比较事实 固定;
};
struct 重构_根目标结果 : 重构_结构回执 { std::optional<重构_根目标> 信息; };
class 重构_根目标类 final {
    friend class 重构_目标比较初始化;
    friend class 重构_需求类;
    const 重构_比较绑定类& 绑定_;
    新_基础数据集& 库_;
    const 重构_特征概念类& 型_;
    std::array<基础数据::稳定码,9> 键_{};
    bool 就绪_{};
    重构_根目标结果 取(重构_概念身份 关系, 重构_概念身份 目标,
        重构_比较身份 K, 基础数据::变化组* 联 = nullptr,bool 相等=false,bool 只定位=false) const noexcept;
    friend class 新_学习类;
    bool 引用目标(bool,基础数据::变化组&,基础数据::稳定码&,基础数据::稳定码&,重构_结构回执&) const;
    bool 办目标结构(基础数据::变化组&,重构_结构回执&,bool,bool,基础数据::稳定码,基础数据::稳定码,基础数据::稳定码,
        基础数据::稳定码,基础数据::稳定码,基础数据::稳定码&,重构_概念身份&,bool&) const;
public:
    重构_根目标结果 反馈目标(重构_概念身份,bool,基础数据::变化组* = nullptr) const noexcept;
    // 5170 §2.2。取得原 FT 的当前枚举目标绑定，调用者保留同一组前提。
    重构_比较绑定结果 反馈绑定(重构_概念身份,基础数据::变化组&) const noexcept;
    // 由显式相等关系、FT、准确值和单位定向反解，不接收原目标或其条件。
    重构_根目标结果 按值核单点等义(重构_概念身份,std::int64_t,基础数据::稳定码) const noexcept;
    // 原问答义已唯一时才取得与真实参照 FC 一致的精确相等条件。重读不补建。
    重构_根目标结果 单点等义(重构_概念身份,重构_概念身份,bool,基础数据::变化组&) const noexcept;
    explicit 重构_根目标类(const 重构_比较绑定类& 原) noexcept :
        绑定_(原), 库_(原.库_), 型_(原.类型_) {}
    重构_结构回执 初始化(重构_引导方式) noexcept;
};
}
