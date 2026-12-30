#pragma once
#include <string>
#include "../领域/新_语言类.h"
namespace 海中鱼巣 {
// 整批预检后发布并逐条读回；只读重载不初始化、不修补。工程异常向装配上送。
void 初始化表达组织知识(const std::string&,新_语言类&,稳定编码 目标域,稳定编码 取值关系);
void 读取表达组织知识种子(const std::string&,const 新_语言类&,稳定编码 目标域,稳定编码 取值关系);
} // namespace 海中鱼巣
#include "../领域/结构.表达组织.h"
namespace 海中鱼巣 {
class 重构_表达初始化 final {
public:
    static 重构_组织批 首建(重构_表达组织类&,重构_不可变材料类&,重构_材料身份,std::string_view) noexcept;
    static 重构_组织批 恢复(const 重构_表达组织类&) noexcept;
};
}
