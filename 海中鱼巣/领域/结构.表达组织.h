#pragma once
#include "结构.句型.h"
#include "结构.先天概念.h"

namespace 海中鱼巣 {
struct 重构_组织定义 {
    struct 步骤 { std::string 算子,参数,主体,字段; bool operator==(const 步骤&) const = default; };
    std::string 标识,用途,对象,条件,缺材,招呼;
    std::array<步骤,3> 取材;
    // 局部名由目标句型的逻辑位置唯一给出。
    std::array<std::string,5> 对应;
    std::array<std::string,14> 零槽文面;
    基础数据::稳定码 来源{},句型{},目标域{},取值关系{};
    std::int64_t 行{};
    bool operator==(const 重构_组织定义&) const = default;
};
struct 重构_组织结果 : 重构_结构回执 {
    基础数据::稳定码 身份{};
    std::optional<重构_组织定义> 信息;
};
struct 重构_组织批 : 重构_结构回执 {
    std::array<基础数据::稳定码,8> 身份{};
    std::size_t 完成数{};
};
class 重构_表达组织类 final {
    friend class 重构_表达初始化;
    friend class 重构_语法初始化;
    const 重构_句型类& 句_;
    const 重构_先天概念类& 图_;
    std::array<基础数据::稳定码,44> 键_{};
    bool 就绪_{},首建_{};
    重构_组织结果 办(std::string_view,基础数据::稳定码,const 重构_组织定义*) const noexcept;
public:
    重构_表达组织类(const 重构_句型类& 句,const 重构_先天概念类& 图) noexcept :句_(句),图_(图){}
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_组织结果 按码读取(基础数据::稳定码 码) const noexcept {return 办({},码,nullptr);}
    重构_组织结果 按标识读取(std::string_view 名) const noexcept {return 办(名,{},nullptr);}
};
}