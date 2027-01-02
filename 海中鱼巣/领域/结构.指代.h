#pragma once
#include "定义.指代参数.h"
#include "结构.不可变材料.h"
#include "结构.场景.h"

namespace 海中鱼巣 {
struct 重构_指代身份 {
    基础数据::稳定码 编码;
    bool operator==(const 重构_指代身份&) const = default;
};
// 仅承载已登记规则、单目标范围和有序角色，首批无附加特征约束。
struct 重构_指代规格 {
    指代目标范围 目标范围{};
    指代声明规则 规则{};
    std::vector<指代参数定义> 参数组;
    bool operator==(const 重构_指代规格&) const = default;
};
struct 重构_指代声明 {
    重构_指代规格 规格;
    重构_材料身份 原文;
    std::int64_t 起始{},结束{};
};
struct 重构_指代定义 {
    重构_指代身份 身份;
    重构_场景身份 场景;
    重构_指代声明 声明;
};
struct 重构_指代结果 : 重构_结构回执 { std::optional<重构_指代定义> 信息; };

class 重构_指代类 final {
    friend class 重构_指代初始化;
    friend class 重构_名称类;
    重构_材料结果 取得词面(const 重构_条文&,std::int64_t,std::string_view) const noexcept;
    重构_不可变材料类& 材料_;
    const 重构_场景类& 场景_;
    std::array<基础数据::稳定码,5> 键_{};
    重构_场景身份 根_{};
    bool 就绪_=false, 首建_=false;
    bool 核归属(基础数据::变化组&,重构_结构回执&) const;
    重构_指代结果 收取(const 重构_指代声明&,const 重构_条文&,bool) const noexcept;
    重构_指代结果 读定义(重构_指代身份,const 重构_条文*,基础数据::变化组* = nullptr,
        bool 写前=false,重构_条文* 原件=nullptr) const noexcept;
public:
    重构_指代类(重构_不可变材料类& 材料,const 重构_场景类& 场景) noexcept
        : 材料_(材料),场景_(场景) {}
    重构_指代类(const 重构_指代类&)=delete;
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_指代结果 获取定义(重构_指代身份) const noexcept;
    重构_指代结果 按规格读取(const 重构_指代规格&) const noexcept;
};
} // namespace 海中鱼巣
