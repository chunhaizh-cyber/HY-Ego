#pragma once
#include "../领域/结构.名称.h"
#include "../领域/结构.解析.h"
#include "../领域/结构.表达模式.h"
#include "../领域/结构.关系实例.h"

namespace 海中鱼巣 {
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
struct 重构_词序证据 {
    重构_句界 范围;
    重构_片段证据 片段;
    std::vector<重构_句界> 未覆盖;
};
struct 重构_词序取材结果 : 重构_结构回执 { std::optional<重构_词序证据> 信息; };

struct 重构_匹配片 {
    重构_模式记录 模式;
    重构_句型记录 句型;
    std::array<重构_词出现,2> 逻辑;
    std::optional<重构_基础定义> 陈述;
};
struct 重构_槽段 {
    std::size_t 首{},末{}; // 当前解析词序，左闭右开
    重构_句界 界{};
};
struct 重构_需要匹配 {
    基础数据::稳定码 模式{},句型{},内容定义{};
    std::vector<重构_槽段> 逻辑; // 持有者、目标、类型、可选准确值
};
struct 重构_当前词序 {
    重构_自然句信息 句;
    重构_解析信息 析;
    std::vector<重构_匹配片> 候选;
    std::vector<重构_需要匹配> 需要;
};
struct 重构_单句匹配 : 重构_结构回执 { std::optional<重构_当前词序> 信息; };
struct 重构_句界签发 : 重构_结构回执 {
    std::vector<重构_分段> 词;
    std::optional<重构_模式记录> 模式;
    std::optional<重构_句型记录> 句型;
    bool 竞争{};
};
class 重构_词序取材 final {
    friend class 接收需求认知服务;
    static 重构_采用读回 已采用陈述(const 重构_关系实例类&,const 重构_签发服务&,
        const 重构_表达模式类&,重构_自然句身份,重构_句界,基础数据::稳定码,
        std::string_view,基础数据::变化组&) noexcept;
    static 重构_片段组结果 合查(const 重构_解析类& 解析,重构_自然句身份,重构_材料身份,std::span<const 重构_句界>,const 重构_名称类*,基础数据::变化组* =nullptr) noexcept;
    static 重构_句界签发 按知识分界(const 重构_解析类&,const 重构_表达模式类&,重构_语言身份,
        重构_材料身份,std::string_view,基础数据::变化组&,std::size_t) noexcept;
    static 重构_结构回执 核句式(const 重构_解析类&,const 重构_表达模式类&,重构_语言身份,
        std::span<const 基础数据::稳定码>,const std::vector<重构_句界>&,基础数据::变化组&,std::size_t,
        const std::vector<重构_词出现>*,std::vector<重构_匹配片>&,std::vector<重构_需要匹配>&,bool&) noexcept;
public:
    // 按请求位置保留重复与重叠命中，名称按完整词条身份交付。合法无命中交空组。
    static 重构_片段组结果 查询片段组(const 重构_解析类& 解析,重构_自然句身份 句,重构_材料身份 合同,
        std::span<const 重构_句界> 范围,const 重构_名称类& 名称) noexcept {
        return 合查(解析,句,合同,范围,&名称);
    }
    static 重构_片段结果 查询片段(const 重构_解析类& 解析,重构_自然句身份,重构_材料身份 合同,重构_句界) noexcept;
    static 重构_单句匹配 按当前解析(const 重构_解析类&,const 重构_表达模式类&,
        重构_自然句身份,基础数据::变化组&,std::size_t 匹配预算=65536) noexcept;
    // 只给指定原文内可供解释的词面及名称，不裁决词界、词义或有效分界。
    static 重构_词序取材结果 联读(const 重构_解析类&,const 重构_名称类&,重构_自然句身份,
        重构_材料身份,重构_句界,std::size_t,基础数据::变化组*) noexcept;
    static 重构_词序取材结果 读取(const 重构_解析类&,const 重构_名称类&,
        重构_自然句身份,重构_材料身份 合同,重构_句界 范围,std::size_t 区间预算) noexcept;
};
} // namespace 海中鱼巣
