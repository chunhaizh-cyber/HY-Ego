#pragma once
#include "结构.不可变材料.h"

namespace 海中鱼巣 {
struct 重构_语言身份 { 基础数据::稳定码 编码; };
struct 重构_语言信息 {
    重构_语言身份 身份;
    基础数据::稳定码 归属边, 组织根;
    std::string 登记键;
    重构_材料身份 登记出处;
    std::int64_t 创建UTC纳秒;
};
struct 重构_语言结果 : 重构_结构回执 { std::optional<重构_语言信息> 信息; };

struct 重构_先天来源身份 {
    基础数据::稳定码 编码;
    bool operator==(const 重构_先天来源身份&) const = default;
};
struct 重构_先天来源结果 : 重构_结构回执 { std::optional<重构_先天来源身份> 身份; };

class 重构_语言类 final {
    friend class 重构_指代初始化;
    friend class 重构_名称初始化;
    friend class 重构_名称类;
    重构_先天来源结果 收取先天来源(重构_语言身份,const 重构_条文&,bool,
        基础数据::变化组* = nullptr) const noexcept;
    friend class 重构_表达模式类;
    friend class 重构_文章类;
    friend class 重构_语法类;
    friend class 重构_句型类;
    friend class 重构_语法初始化;
    friend class 重构_关系概念类;
    新_基础数据集& 库_;
    const 重构_不可变材料类& 材料_;
    std::array<基础数据::稳定码, 9> 键_{};
    bool 就绪_ = false, 首建_ = false;
    重构_语言结果 登记(std::string_view, bool) const noexcept;
public:
    重构_语言类(新_基础数据集& 库, const 重构_不可变材料类& 材料) noexcept : 库_(库), 材料_(材料) {}
    重构_语言类(const 重构_语言类&) = delete;
    重构_语言类& operator=(const 重构_语言类&) = delete;
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_语言结果 建立或取得语言(std::string_view 登记键) noexcept;
    重构_语言结果 按登记键查询(std::string_view 登记键) const noexcept;
    重构_语言结果 获取语言(重构_语言身份) const noexcept;
};
} // namespace 海中鱼巣
