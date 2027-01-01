#pragma once
#include "结构.定键取证.h"
#include <string_view>

namespace 海中鱼巣 {
enum class 重构_条款 { 语言登记, 字节精确, 词面限制, 种子十四, 种子十五, 加法原文, 种子标准,
    组成词面, 交互词面, 场景词面, 参与词面, 接入原文, 固定词面 };
constexpr bool 可作词面(重构_条款 项) noexcept {
    using 款=重构_条款;
    return 项==款::固定词面 || 项==款::种子十四 || 项==款::种子十五 ||
        (项>=款::种子标准 && 项<=款::参与词面);
}
struct 重构_原文交付 {
    std::string 文档, 版本, 摘要;
    std::int64_t 字节数;
    std::string_view 原始字节;
};
struct 重构_材料身份 { 基础数据::稳定码 编码; };
struct 重构_条文来源 {
    基础数据::稳定码 节点;
    std::string 文档, 条款, 版本;
    std::int64_t 行;
};
struct 重构_条文 {
    重构_材料身份 身份;
    基础数据::稳定码 格式, 归属边, 来源边;
    重构_条款 用途;
    重构_条文来源 来源;
    std::int64_t 字节数, 创建UTC纳秒;
    std::string 摘要, 原文;
};
struct 重构_材料结果 : 重构_结构回执 { std::optional<重构_条文> 信息; };
struct 重构_规范化合同 {
    重构_条文 字节精确, 词面限制, 登记出处;
};
struct 重构_合同结果 : 重构_结构回执 { std::optional<重构_规范化合同> 信息; };

class 重构_不可变材料类 final {
    bool 同类型标记(基础数据::稳定码 键) const noexcept { return 键_[0]==键; }
    基础数据::读取项 摘要范围(基础数据::稳定码) const;
    bool 核材料类型(const std::vector<基础数据::命中>&,基础数据::稳定码,基础数据::稳定码,重构_结构回执&) const;
    bool 核摘要(const std::vector<基础数据::命中>&,基础数据::稳定码,std::string_view,重构_结构结论,重构_结构回执&) const;
    bool 核原文出处(基础数据::稳定码,基础数据::稳定码,std::string_view,基础数据::变化组&,重构_结构回执&) const;
    friend class 重构_语言类;
    friend class 重构_词条类;
    friend class 重构_权限人初始化;
    friend class 重构_名称初始化;
    重构_材料结果 取声明原文(std::string_view, std::string_view, bool, 基础数据::变化组*) noexcept;
    重构_材料结果 取声明词面(std::string_view, std::string_view, std::int64_t, std::string_view, bool) noexcept;
    friend class 重构_指代类;
    重构_材料结果 查词面(std::string_view,基础数据::变化组*) const noexcept;
    friend class 重构_语法类;
    friend class 重构_句型类;
    friend class 重构_表达组织类;
    friend class 重构_文章类;
    friend class 接收需求认知服务;
    重构_材料结果 接收解析原件(std::string_view,std::string_view) noexcept;
    friend class 重构_语法初始化;
    friend class 重构_表达模式类;
    重构_材料结果 取得词面(const 重构_条文&,std::int64_t,std::string_view) noexcept;
    重构_材料结果 取得接入(const 重构_原文交付&,std::int64_t) noexcept;
    新_基础数据集& 库_;
    std::array<基础数据::稳定码, 14> 键_{};
    bool 就绪_ = false, 首建_ = false;
    bool 收取(std::span<重构_条文>, 重构_结构回执&, 基础数据::变化组* = nullptr, std::int64_t 接入角色 = 0) const;
    bool 发表原文(const 基础数据::读取项&, std::int64_t, const 重构_条文&, 重构_结构回执&);
public:
    explicit 重构_不可变材料类(新_基础数据集& 库) noexcept : 库_(库) {}
    重构_不可变材料类(const 重构_不可变材料类&) = delete;
    重构_不可变材料类& operator=(const 重构_不可变材料类&) = delete;
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_材料结果 登记接入原文(const 重构_原文交付&) noexcept;
    重构_材料结果 登记原文(重构_条款, std::string_view 文档) noexcept;
    重构_材料结果 读取原文(重构_条款) const noexcept;
    重构_材料结果 获取材料(重构_材料身份) const noexcept;
    重构_合同结果 读取规范化合同() const noexcept;
};

namespace 条文内部 {
using namespace 基础数据;
const 外部关系* 取边(const std::vector<命中>&, 重构_结构回执&);
const 直接值* 取值(const std::vector<命中>&, const 稳定码&, const 稳定码&, 重构_结构回执&);
std::int64_t 创建时间() noexcept;
}
} // namespace 海中鱼巣
