#pragma once
#include "结构.语言.h"
#include "结构.存在.h"

namespace 海中鱼巣 {
struct 重构_关系登记根 {
    基础数据::稳定码 组织根, 登记根, 归属边;
};
struct 重构_关系登记结果 : 重构_结构回执 {
    std::optional<重构_关系登记根> 信息;
};
struct 重构_关系定义身份 { 基础数据::稳定码 编码; };
struct 重构_基础定义 {
    重构_关系定义身份 身份;
    基础数据::稳定码 登记根, 登记边;
    重构_连接签名 签名;
};
struct 重构_签发服务 {
    const 重构_存在类& 存在;
    const 重构_场景类& 场景;
    const 重构_特征类& 特征;
    const 重构_状态类& 状态;
};
struct 重构_定义结果 : 重构_结构回执 { std::optional<重构_基础定义> 信息; };
struct 重构_定义批结果 : 重构_结构回执 {
    std::vector<重构_定义结果> 逐项;
    std::size_t 完成数{};
};
struct 重构_陈述依据 {
    基础数据::稳定码 句型;
    重构_基础定义 定义;
};
struct 重构_陈述结果 : 重构_结构回执 { std::optional<重构_陈述依据> 信息; };
class 重构_关系概念类 final {
    friend class 重构_句型类;
    friend class 重构_表达组织类;
    重构_陈述结果 陈述(const 重构_签发服务&,重构_规范连接,bool,基础数据::稳定码,
        基础数据::变化组*) const noexcept;
    friend class 重构_关系实例类;
    重构_定义结果 基础(const 重构_签发服务&, 重构_规范连接, bool,
        std::optional<重构_关系定义身份> = {}, 基础数据::变化组* = nullptr) const noexcept;
    const 重构_语言类& 语言_;
    新_基础数据集& 签发库() const noexcept { return 语言_.库_; }
    重构_关系登记结果 登记(bool) const noexcept;
public:
    explicit 重构_关系概念类(const 重构_语言类& 语言) noexcept : 语言_(语言) {}
    重构_陈述结果 建立或取得基础陈述(const 重构_签发服务& 主,重构_规范连接 选) const noexcept {
        return 陈述(主,选,true,{},nullptr);
    }
    重构_陈述结果 按码读取基础陈述(const 重构_签发服务&,基础数据::稳定码) const noexcept;
    重构_关系登记结果 建立或取得登记根() noexcept;
    重构_关系登记结果 读取登记根() const noexcept;
    重构_定义批结果 登记定义组(const 重构_签发服务&, std::span<const 重构_规范连接>) noexcept;
    static std::span<const 重构_规范连接> 当前取值组() noexcept;
    static std::span<const 重构_规范连接> 已签发目录() noexcept;
    重构_定义批结果 登记先天定义(const 重构_签发服务&) noexcept;
    重构_定义结果 建立或取得基础定义(const 重构_签发服务&, 重构_规范连接) noexcept;
    重构_定义结果 按编号读取定义(const 重构_签发服务&,std::string_view) const noexcept;
    重构_定义结果 读取基础定义(const 重构_签发服务&, 重构_规范连接) const noexcept;
    重构_定义结果 按码获取基础定义(const 重构_签发服务&, 重构_关系定义身份) const noexcept;
};
} // namespace 海中鱼巣
