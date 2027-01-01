#pragma once
#include "结构.语法.h"
#include "结构.句型.h"
#include "结构.词条.h"

namespace 海中鱼巣 {
struct 重构_模式身份 { 基础数据::稳定码 编码; };
struct 重构_模式项 {
    基础数据::稳定码 词条{};
    std::string 槽,角色;
    bool operator==(const 重构_模式项&) const = default;
};
struct 重构_模式定义 {
    std::string 标识;
    基础数据::稳定码 语种{},句型{};
    std::vector<重构_模式项> 组成;
    std::vector<基础数据::稳定码> 规则;
    bool operator==(const 重构_模式定义&) const = default;
};
struct 重构_模式记录 {
    重构_模式身份 身份;
    重构_模式定义 定义;
    重构_材料身份 原文;
    std::string 版本;
    std::int64_t 行{};
};
class 重构_模式组 final {
    friend class 重构_语法初始化;
    friend class 重构_表达模式类;
    const 重构_语言类* 归属_{};
    std::vector<重构_模式记录> 项_;
public:
    std::span<const 重构_模式记录> 声明() const noexcept { return 项_; }
};
struct 重构_模式结果 : 重构_结构回执 { std::optional<重构_模式记录> 信息; };
// 查固定词时保留同一轮已经核过的句型和陈述，不再按码重装。
struct 重构_模式候选 {
    重构_模式记录 模式;
    重构_句型结果 句型;
    std::optional<重构_基础定义> 陈述;
};
struct 重构_模式范围 : 重构_结构回执 { std::optional<std::vector<重构_模式候选>> 候选; };
class 重构_表达模式类 final {
    friend class 重构_词序取材;
    重构_模式范围 查固定词(新_基础数据集&,重构_语言身份,std::span<const 基础数据::稳定码>,基础数据::变化组&,bool 限首词=false) const noexcept;
    friend class 重构_语法初始化;
    const 重构_语言类& 语言_;
    const 重构_句型类& 句型_;
    const 重构_语法类& 语法_;
    const 重构_词条类& 词条_;
    std::array<基础数据::稳定码,15> 键_{};
    bool 就绪_{},首建_{};
    重构_模式结果 处理(重构_模式身份,重构_语言身份,重构_句型身份,std::string_view,const 重构_模式记录*,基础数据::变化组* 保护=nullptr,bool 作为子项=true,
        重构_模式候选* 候选=nullptr) const noexcept;
public:
    重构_表达模式类(const 重构_语言类& 语,const 重构_句型类& 句,const 重构_语法类& 法,const 重构_词条类& 词) noexcept
        : 语言_(语),句型_(句),语法_(法),词条_(词) {}
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_模式结果 登记(const 重构_模式组&,std::size_t) const noexcept;
    // 仅按正式首词反查，不带待验证模式或预分配的槽位。
    重构_模式范围 按首词(新_基础数据集& 库,重构_语言身份 语,
        std::span<const 基础数据::稳定码> 词,基础数据::变化组& 联) const noexcept {
        return 查固定词(库,语,词,联,true);
    }
    重构_模式结果 按码读取(重构_模式身份 点) const noexcept { return 处理(点,{},{},{},nullptr); }
    重构_模式结果 按键读取(重构_语言身份 语,重构_句型身份 句,std::string_view 名) const noexcept {
        return 处理({},语,句,名,nullptr);
    }
};
} // namespace 海中鱼巣
