#pragma once
#include "../领域/结构.关系实例.h"
#include "../领域/结构.需求.h"
#include "../领域/结构.任务承接.h"
#include "取材.词序.h"
#include "../领域/结构.窗口消息.h"
#include <set>
#include <memory>
#include <functional>
#include <optional>
#include <stop_token>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace 海中鱼巣 {
struct 重构_接收根来源 {
    基础数据::稳定码 接收消息节点{};
    重构_句界 原文范围{};
    std::vector<std::int64_t> 根出现路径;
};
enum class 重构_量值分流 { 未声明, 非法, 单位未决, 单位多义, 类型未决, 单位不符, 超域, 同型候选 };
struct 重构_需要外参 {
    重构_需要匹配 原槽;
    std::optional<重构_指代身份> 说话者规则;
    std::array<基础数据::稳定码,4> 选名{};
    std::set<基础数据::稳定码> 目标候选,类型候选,单位候选;
    std::set<基础数据::稳定码> 现实目标;
    std::optional<std::int64_t> 原数;
    std::optional<重构_句界> 单位范围;
    重构_量值分流 量值=重构_量值分流::未声明;
};
struct 重构_需要取材 {
    重构_接收根来源 来源;
    基础数据::稳定码 原角色{},说话者{},受话者{};
    重构_解析信息 解析;
    std::optional<重构_片段证据> 名称;
    std::vector<重构_需要外参> 候选;
    bool 有其他陈述{};
    基础数据::稳定码 语境{};
};
enum class 重构_来话分流 { 未办理, 未覆盖, 分界待核, 缺规则, 指称待核, 量值待核, 多义, 仅特征陈述, 准确值陈述, 枚举候核, 原问回答, 身份自述 };
struct 重构_来话陈述结果 : 重构_结构回执 {
    重构_来话分流 分流=重构_来话分流::未办理;
    std::optional<重构_词序证据> 分界;
    std::optional<重构_解析结果> 解析回执;
    std::optional<重构_需要取材> 取材;
    std::optional<重构_需要陈述> 陈述;
};
struct 重构_需要取材结果 : 重构_结构回执 {std::optional<重构_需要取材> 信息;};
struct 重构_同源还原 : 重构_结构回执 {
    std::optional<重构_采用分流> 结果;
    std::optional<重构_直接采用> 采用;
    std::optional<重构_接收根来源> 来源;
};
struct 重构_原句环境 {
    重构_不可变材料类& 材料;
    const 重构_语言类& 语言;
    const 重构_文章类& 文章;
    const 重构_自然句类& 句源;
    const 重构_关系实例类& 实例;
    const 重构_表达模式类& 模式;
    const 重构_名称类& 名称;
    const 重构_需求类& 需求;
    const 重构_先天概念类& 图;
    const class 重构_表达组织类& 组织;
    const 重构_句型类& 句型;
    const 重构_词条类& 词条;
    const 重构_名称类& 字段名称;
    基础数据::稳定码 询问组织{},引述模式{},形式类型{},形式范围{},相等词{};
    struct 载荷栏 {
        std::uint32_t 槽{};
        基础数据::稳定码 项目{},范围{};
    };
    std::array<载荷栏,3> 补全载荷{};
    const 重构_指代类* 指代{};
    const 重构_根目标类* 比较服务{};
    struct 配置核验服务 {
        重构_特征概念类& 类型;
        重构_词条类& 词;
        重构_名称类& 名;
    };
    std::optional<配置核验服务> 配置核验;
};
struct 重构_原句定位 {
    重构_自然句身份 句{};
    重构_材料身份 原文{};
    重构_句界 界{};
    基础数据::稳定码 角色{},态度{},内容{},持有者指代{},主体{},目标{},特征类型{};
};
// 原问题及待求位置的独读材料。既不是回答实例，也不能作为字段写入授权。
struct 重构_原问读据 {
    基础数据::稳定码 原任务{},补问{},需求{},原表达{},输出{},实发{},原角色{};
    基础数据::稳定码 问出现{},内容项{},关系{},字段{},值域{},执行{};
    std::int64_t 待求{},发送时刻{};
    重构_答前字段 当前{};
    bool 承接可续{};
    std::array<重构_任务现态,2> 两级{};
};
enum class 重构_答语待核 { 未定位, 多义, 关联未定, 时序未定, 已有值, 原链非活动, 待核回答含义 };
struct 重构_回复取材 {
    基础数据::稳定码 原角色{},内场{},窗口副本{},发话人{},受话人{},外场{},窗口{},来文{},出文{};
    std::int64_t 出站时间{},实发时间{},来话时间{};
    std::size_t 起字节{},止字节{};
    std::vector<重构_枚举词义> 候选;
    std::vector<重构_窗口消息结果::在先原据> 待核原问;
    std::vector<重构_原问读据> 依据;
    重构_答语待核 待核{};
};
struct 重构_原句结果 : 重构_结构回执 {
    // 仅管理/工作联合重读时交付。同文多次收件不能凭原文选中其中一次。
    std::string 唯一同窗引文;
    // 来话原有词序取材仅在本轮使用。语言场景与内部交互作用域各有原据。
    基础数据::稳定码 语言场景{};
    std::optional<重构_需要取材> 原句取材;
    // 显式传输关联、原 E 及当前 D 同版仅供原问复核，不是正式采用。
    struct 重述回声 {
        重构_单值重述材料 内容;
        基础数据::稳定码 原任务{},确认需求{},原角色{},答方角色{};
        bool 肯定{};
    };
    std::optional<重述回声> 待核重述答;
    std::optional<重构_回复取材> 在途;
    std::optional<重构_答义> 答义;
    std::optional<重构_身份主张> 自述;
    // 当次同根核对的材料，不能单独作为认知采用、权限或人类归属。
    struct 对应候选 {
        基础数据::稳定码 内场{},对端{},原消息{},原角色{},名称{},现实存在{};
        bool operator==(const 对应候选&) const = default;
    };
    std::optional<对应候选> 自述候选;
    重构_原句定位 定位;
    重构_原需求缺项 缺项;
    基础数据::稳定码 来话{},输出{},实发{},原问{},解析{},采用{},需求{},原表达{};
    重构_来话分流 分流{};
    bool 待原问核验{};
};
struct 重构_直接认知结果 : 重构_结构回执 {
    重构_原需求缺项 缺项;
    bool 待原问核验{};
    重构_来话陈述结果 语言;
    std::optional<重构_登记节点> 需求;
};
class 接收需求认知服务 final {
    接收需求认知服务() = delete;
    friend class 新_自我线程类;
    static bool 核两端(const 重构_解析类&,const struct 重构_窗口出站环境&,重构_自然句身份,
        重构_材料身份,const 重构_名称类&,const 重构_词出现&,const 重构_词出现&,基础数据::变化组&,
        基础数据::稳定码&,基础数据::稳定码&,基础数据::稳定码&,基础数据::稳定码&,重构_结构回执&);
    static 重构_结构回执 核自述专名(const 重构_原句环境&,const struct 重构_窗口出站环境&,
        const struct 重构_交往内容&,重构_原句结果&,基础数据::变化组&);
    static 重构_来话陈述结果 联办单句需要(const struct 重构_窗口出站环境&,const struct 重构_交往内容&,
        const 重构_关系实例类&,const 重构_表达模式类&,const 重构_名称类&,const 重构_解析输入&,
        重构_材料身份,const 重构_接收根来源&,std::size_t,bool,基础数据::变化组*) noexcept;
public:
    static 重构_原句结果 办理原句(const struct 重构_承接输入&,const 重构_原句环境&,const struct 重构_窗口出站环境&,
        const struct 重构_交往内容&,基础数据::稳定码,
        const 重构_原句结果* 工作=nullptr,基础数据::变化组* 联收=nullptr) noexcept;
    static 重构_直接认知结果 办理直接认知(const 重构_需求类&,const 重构_先天概念类&,
        const struct 重构_窗口出站环境&,const struct 重构_交往内容&,const 重构_关系实例类&,
        const 重构_表达模式类&,const 重构_名称类&,const 重构_解析输入&,重构_材料身份,
        const 重构_接收根来源&,std::size_t,bool 发表,基础数据::变化组* 联收=nullptr) noexcept;
    static 重构_来话陈述结果 办理单句需要(const struct 重构_窗口出站环境&,const struct 重构_交往内容&,
        const 重构_关系实例类&,const 重构_表达模式类&,const 重构_名称类&,const 重构_解析输入&,
        重构_材料身份 合同,const 重构_接收根来源&,std::size_t 预算,bool 发表) noexcept;
private:
    static 重构_需要取材结果 联取入站需要(const struct 重构_窗口出站环境&,const struct 重构_交往内容&,
        const 重构_解析类&,const 重构_表达模式类&,const 重构_名称类&,重构_自然句身份,重构_材料身份,
        const 重构_接收根来源&,std::size_t,基础数据::变化组&,const 重构_窗口消息* 已核=nullptr) noexcept;
public:
    // 仅接收已完成分界且实际只使用双方角色的整句。外设 M 不写入内部解析。
    static 重构_解析结果 保存双方语境解析(const struct 重构_窗口出站环境&,const struct 重构_交往内容&,
        const 重构_解析类&,const 重构_解析输入&,const 重构_接收根来源&) noexcept;
    static 重构_需要取材结果 读取入站需要外参(const struct 重构_窗口出站环境&,const struct 重构_交往内容&,
        const 重构_解析类&,const 重构_表达模式类&,const 重构_名称类&,重构_自然句身份,重构_材料身份,
        const 重构_接收根来源&,std::size_t 匹配预算) noexcept;
    static 重构_同源还原 读取已采用根(const struct 重构_窗口出站环境&,const struct 重构_交往内容&,
        const 重构_关系实例类&,const class 重构_表达模式类&,重构_自然句身份,const 重构_接收根来源&) noexcept;
private:
    static struct 重构_窗口消息结果 提交新库出站(class 网页外设运行模块&,
        const struct 重构_窗口出站环境&, const class 重构_语言类&, const class 重构_出站语言取材&,
        const struct 重构_入尾依据&) noexcept;
};
} // namespace 海中鱼巣
