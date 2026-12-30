#pragma once
#include <cstdint>
#include <span>

namespace 海中鱼巣 {
enum class 指代目标范围 : std::uint8_t { 单个已登记强类型信息节点 = 1 };
enum class 指代参数角色 : std::uint8_t {
    目标 = 1, 作用域 = 2, 参照中心 = 3, 参照维度规则 = 4, 主体类型限制 = 5
};
enum class 指代参数类型 : std::uint8_t {
    强类型信息节点 = 1, 身份变量 = 2, 交互作用域 = 3,
    参照信息节点 = 4, 正式参照规则 = 5, 正式主体类型限制 = 6
};
struct 指代参数定义 final {
    指代参数角色 角色;
    指代参数类型 类型;
    friend bool operator==(const 指代参数定义&, const 指代参数定义&) = default;
};
enum class 指代声明规则 : std::uint8_t {
    作用域说话者 = 1, 作用域受话者 = 2, 作用域第三方 = 3,
    相对近指 = 4, 相对远指 = 5, 受限身份变量 = 6
};

inline bool 空约束参数相容(指代目标范围 范围,指代声明规则 规则,
    std::span<const 指代参数定义> p) noexcept {
    if (范围 != 指代目标范围::单个已登记强类型信息节点) return false;
    if (p.size() < 2 || p.size() > 4
        || p[0] != 指代参数定义{指代参数角色::目标,
            规则 == 指代声明规则::受限身份变量
                ? 指代参数类型::身份变量 : 指代参数类型::强类型信息节点}
        || p[1] != 指代参数定义{指代参数角色::作用域, 指代参数类型::交互作用域}) return false;
    switch (规则) {
    case 指代声明规则::作用域说话者:
    case 指代声明规则::作用域受话者:
    case 指代声明规则::作用域第三方: return p.size() == 2;
    case 指代声明规则::相对近指:
    case 指代声明规则::相对远指:
        return p.size() == 4
            && p[2] == 指代参数定义{指代参数角色::参照中心, 指代参数类型::参照信息节点}
            && p[3] == 指代参数定义{指代参数角色::参照维度规则, 指代参数类型::正式参照规则};
    case 指代声明规则::受限身份变量:
        return p.size() == 3
            && p[2] == 指代参数定义{指代参数角色::主体类型限制,
                指代参数类型::正式主体类型限制};
    default: return false;
    }
}
} // namespace 海中鱼巣
