#pragma once

#include "../领域/语言分界.数据.h"
#include "../领域/新_语言类.h"
#include "../领域/新_方法类.h"
#include <memory>

namespace 海中鱼巣 {
class 新_语言类;

// 只读教学推演。候选不具备方法身份，不能直接进入任务召回。
enum class 教学核验状态 {
    材料不足, 来源读取失败, 来源不符, 次序未定, 结构未定, 证据冲突,
    同一成员重复, 超出所教范围, 未取得操作, 候选成立, 已推演, 资源失败
};
struct 教学出现 final {
    std::string 内容;
    std::size_t 起字节{}, 止字节{}; // 相对本次固定原文的 UTF-8 半开区间
    friend bool operator==(const 教学出现&,const 教学出现&)=default;
};
struct 教学联合例 final {
    std::vector<教学出现> 输入;
    教学出现 输出;
    std::vector<教学出现> 固定片段;
    std::vector<std::vector<教学出现>> 组;
    std::vector<教学出现> 中间材料;
    教学出现 示范结果;
};
struct 教学归纳证据 final {
    新接收认知来源键 来源;
    稳定编码 固定材料;
    教学出现 基层名称,上层名称;
    std::vector<教学出现> 顺序;
    std::vector<教学联合例> 基层示范,联合示范;
    std::vector<std::size_t> 相邻支持例,相邻反例;
    std::vector<std::size_t> 输入角色对应组;
    std::vector<std::string> 公共组成;
};
struct 教学候选内容;
struct 教学候选 final {
    教学核验状态 状态=教学核验状态::材料不足;
    std::shared_ptr<const 教学候选内容> 内容;
    const 教学归纳证据* 读取证据() const noexcept;
};
struct 教学对应 final {
    教学出现 输入; // 题中实际物品，或用于形成内部标记的数词
    std::size_t 角色{},组内出现{};
    教学出现 所配记号; // 教学原文
};
struct 教学推演回执 final {
    教学核验状态 状态=教学核验状态::材料不足;
    新接收认知来源键 题源;
    std::vector<教学对应> 对应;
    教学出现 结果;
};
struct 新世界事实服务引用;
class 新_方法类;
class 新_自然语言世界树类;
struct 教学概念定位 final {
    稳定编码 来源,范围,符号,量,操作,方法,输出;
    std::vector<稳定编码> 输入;
    friend bool operator==(const 教学概念定位&,const 教学概念定位&)=default;
};
enum class 教学文本作用 { 其它, 定义, 演示, 组合演示, 明确求解, 计量定义 };
std::vector<稳定编码> 形成教学计量概念(新世界事实服务引用&,const 新语言分界消息读取接口&,
    const 新接收认知来源键&,稳定编码);
教学文本作用 识别教学文本(新世界事实服务引用&,const std::string&,const 教学概念定位*);
std::optional<新语言显式带单位I64> 读取教学数量短语(新世界事实服务引用&,const 新语言分界消息读取接口&,
    const 新接收认知来源键&,稳定编码,std::string_view,std::string_view);
教学概念定位 形成教学概念(新世界事实服务引用&,const 新语言分界消息读取接口&,
    const 新接收认知来源键&,稳定编码);
class 新_世界树类;
// 按原消息分别定位，位置始终相对各自的正文。这里只交付学习证据，不取得执行资格。
struct 分课教学材料 final {
    新接收认知来源键 来源;
    稳定编码 范围;
};
struct 抽象示范组 final {
    稳定编码 场景;
    std::vector<稳定编码> 单位出现;
};
// 一条见证只定位两课的原始出现。成员在组合课中，所配记号在基层课中。
struct 示范对应见证 final {
    稳定编码 成员;
    std::size_t 输入角色{},组内位置{},记号位置{};
};
struct 抽象教学实证 final {
    教学概念定位 概念;
    分课教学材料 基层;
    std::optional<分课教学材料> 组合;
    教学归纳证据 归纳;
    稳定编码 加工场景;
    教学出现 空项;
    std::vector<std::vector<抽象示范组>> 示例;
    std::vector<std::size_t> 组次序;
    std::vector<std::vector<示范对应见证>> 对应见证;
};
struct 教学操作见证 final {
    稳定编码 方法,配对,结果节点,调用,动作;
    稳定编码 输入组,交付组;
    std::optional<稳定编码> 另一组;
    std::size_t 成员{},处理前{},处理后{};
    friend bool operator==(const 教学操作见证&,const 教学操作见证&)=default;
};
struct 教学操作归纳 final {
    抽象教学实证 教学;
    std::vector<std::vector<教学操作见证>> 投影轨迹,组合轨迹;
};
// 仅是本次观察归纳。没有正式方法头、步骤节点或执行资格。
struct 教学转移证据 final {
    稳定编码 方法,配对,结果节点;
    std::optional<稳定编码> 后继;
    std::size_t 支持次数{};
    friend bool operator==(const 教学转移证据&,const 教学转移证据&)=default;
};
struct 教学步骤归纳 final {
    教学操作归纳 来源;
    稳定编码 基层入口;
    std::vector<教学转移证据> 基层,前置;
    std::vector<新方法组合步骤信息> 基层步骤;
    std::vector<新_方法类::组合结果去向> 基层去向;
    std::vector<std::size_t> 实参顺序;
};
struct 教学调用观察 final {
    稳定编码 题源,场景,方法,结果来源,需求,任务,执行,交付特征;
    std::string 结果;
    std::size_t 结果起{},结果止{};
    std::vector<稳定编码> 路径,配对,调用;
};
struct 教学学习回执 final {
    稳定编码 任务,需求,目标,原消息,正式方法,操作;
    std::uint64_t 工作号=0;
    教学步骤归纳 归纳;
};
教学候选 归纳教学(const 新_语言类&, const 新语言分界消息读取接口&, const 新接收认知来源键&);
教学推演回执 核验推演(const 新_语言类&, const 新语言分界消息读取接口&, const 教学候选&,
    const 新接收认知来源键&);
}
