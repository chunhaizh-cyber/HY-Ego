#pragma once
#include "结构.关系概念.h"

namespace 海中鱼巣 {
struct 重构_句型角色 {
    std::string 局部,种类,用途,基数,类别;
    bool operator==(const 重构_句型角色&) const = default;
};
struct 重构_句型定义 {
    std::string 标识,种类,目的,基元;
    // 下标就是正式外参逻辑位置，不能按词序排序。
    std::array<重构_句型角色,2> 位置;
    bool 否定{};
    std::vector<重构_句型角色> 后续;
    bool 入站需要() const noexcept { return 基元=="需要" && 种类=="需求" && 目的=="陈述"; }
    bool 是非问() const noexcept {return 目的=="是非问" && 基元=="信息请求";}
    bool 取材() const noexcept { return 是非问() || 基元=="特征值" || (基元=="需要" && !入站需要()) ||
        基元=="统一期望取值问" || 基元=="当前无法履行服务"; }
    bool operator==(const 重构_句型定义&) const = default;
    bool 双子句() const noexcept { return 种类=="复合含义"; }
    bool 合法() const noexcept;
};
struct 重构_句型身份 { 基础数据::稳定码 编码; };
struct 重构_句型记录 {
    重构_句型身份 身份;
    重构_句型定义 定义;
    基础数据::稳定码 基础陈述{};
    重构_材料身份 原文;
    std::string 版本;
    std::int64_t 行{};
    基础数据::稳定码 内容定义{};
    基础数据::稳定码 基础疑问{},取值关系{}; // 后者按疑问父边核得，非重复写入
};
class 重构_句型组 final {
    friend class 重构_语法初始化;
    friend class 重构_句型类;
    friend class 重构_表达初始化;
    const 重构_语言类* 归属_{};
    std::vector<重构_句型记录> 项_;
public:
    std::span<const 重构_句型记录> 声明() const noexcept { return 项_; }
};
struct 重构_句型结果 : 重构_结构回执 { std::optional<重构_句型记录> 信息; };
class 重构_句型类 final {
    friend class 重构_表达模式类;
    friend class 字段询问语言服务;
    friend class 重构_词序取材;
    friend class 重构_表达组织类;
    friend class 重构_表达初始化;
    friend class 重构_语法初始化;
    const 重构_语言类& 语言_;
    const 重构_关系概念类& 关系_;
    重构_签发服务 主_;
    std::array<基础数据::稳定码,38> 键_{};
    bool 就绪_{},首建_{};
    重构_句型结果 处理(std::string_view,重构_句型身份,const 重构_句型记录*,基础数据::变化组* 保护=nullptr,
        std::optional<重构_基础定义>* 陈述=nullptr) const noexcept;
public:
    重构_句型类(const 重构_语言类& 语,const 重构_关系概念类& 关系,重构_签发服务 主) noexcept
        : 语言_(语),关系_(关系),主_(主) {}
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_句型结果 登记(const 重构_句型组&,std::size_t) const noexcept;
    重构_句型结果 按标识读取(std::string_view 名) const noexcept { return 处理(名,{},nullptr); }
    重构_句型结果 按码读取(重构_句型身份 点) const noexcept { return 处理({},点,nullptr); }
};
} // namespace 海中鱼巣
