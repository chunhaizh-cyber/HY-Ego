#pragma once
#include "结构.子句.h"
#include "结构.名称.h"

namespace 海中鱼巣 {
struct 重构_解析输入 {
    重构_自然句身份 句;
    重构_材料身份 原文, 解析器, 规则, 分界依据;
    bool 无语境依赖 = false;
    std::vector<重构_分段> 分段;
    std::vector<重构_子句输入> 子句;
    // 只在明确使用入站双方、无其他语境依赖时，由接收认知所有者核交。
    基础数据::稳定码 入站双方{};
};
struct 重构_解析信息 {
    基础数据::稳定码 编码;
    重构_解析输入 内容;
    std::vector<重构_词出现> 词序;
    std::vector<重构_子句信息> 子句;
};
struct 重构_解析结果 : 重构_结构回执 { std::optional<重构_解析信息> 信息; };
struct 重构_片段候选 {
    重构_自然句身份 句;
    重构_材料身份 原文;
    重构_句界 范围;
    重构_词条身份 词条;
};
struct 重构_片段结果 : 重构_结构回执 { std::optional<重构_片段候选> 候选; };
struct 重构_片段证据 {
    重构_自然句信息 句;
    重构_材料身份 合同;
    std::vector<重构_片段候选> 命中;
    std::map<基础数据::稳定码,std::vector<重构_名称信息>> 名称;
    // 只按正式名称目标核取。类型属于目标概念，不能据此给词条定类或选义。
    std::map<基础数据::稳定码,重构_非标量类型信息> 非标量目标;
    std::map<基础数据::稳定码,重构_指代定义> 指代目标;
    重构_名称投影 投影;
};
struct 重构_片段组结果 : 重构_结构回执 { std::optional<重构_片段证据> 信息; };
class 重构_解析类 final {
    重构_片段组结果 合查(重构_自然句身份,重构_材料身份,std::span<const 重构_句界>,const 重构_名称类*,基础数据::变化组* =nullptr) const noexcept;
    friend class 重构_关系实例类;
    重构_材料结果 取句文(重构_材料身份 原) const noexcept { return 词_.材料_.获取材料(原); }
    friend class 重构_词序取材;
    重构_解析结果 读解析(重构_自然句身份,基础数据::变化组*) const noexcept;
    const 重构_自然句类& 句_;
    const 重构_词条类& 词_;
    新_基础数据集& 库_;
    friend class 接收需求认知服务;
    重构_解析结果 办解析(const 重构_解析输入&,基础数据::变化组) const noexcept;
    bool 核原角色(基础数据::稳定码,基础数据::变化组&,重构_结构回执&) const;
    std::array<基础数据::稳定码,18> 键_{};
    bool 就绪_ = false;
    bool 核输入(const 重构_解析输入&, 重构_结构回执&) const;
public:
    重构_解析类(const 重构_自然句类& 句, const 重构_词条类& 词) noexcept
        : 句_(句), 词_(词), 库_(句.库_) {}
    重构_解析类(const 重构_解析类&) = delete;
    重构_结构回执 初始化(重构_引导方式) noexcept;
    // 按请求位置保留重复与重叠命中，名称按完整词条身份交付。合法无命中交空组。
    重构_片段组结果 查询片段组(重构_自然句身份 句,重构_材料身份 合同,
        std::span<const 重构_句界> 范围,const 重构_名称类& 名称) const noexcept {
        return 合查(句,合同,范围,&名称);
    }
    重构_片段结果 查询片段(重构_自然句身份,重构_材料身份 合同,重构_句界) const noexcept;
    重构_解析结果 保存首次完整解析(const 重构_解析输入&) const noexcept;
    重构_解析结果 读取当前解析(重构_自然句身份) const noexcept;
};
} // namespace 海中鱼巣
