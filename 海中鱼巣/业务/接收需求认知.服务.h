#pragma once
#include "../领域/字段询问.数据.h"
#include "../领域/结构.关系实例.h"
#include "../领域/结构.需求.h"
#include "../领域/结构.任务承接.h"
#include "取材.词序.h"
#include "../领域/结构.窗口消息.h"
#include <set>
#include "../领域/接收认知来源.数据.h"
#include "../领域/新_语言类.h"
#include "../领域/概念_存在类.h"
#include "../领域/前置语言输入.数据.h"
#include "../领域/学习.未决记录.h"
#include "../领域/语言分界.数据.h"
#include <memory>
#include <functional>
#include <optional>
#include <stop_token>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace 海中鱼巣 {
struct 方法说明材料;
class 新_方法类;
struct 新本窗身份认知材料;
struct 语言图交互上下文;
class 新_外设世界树类; class 新_自然语言世界树类;
class 新_语言类; class 新_词类; class 概念_名称关系类;
class 概念_存在类; class 概念_特征类; class 概念_二次特征类; class 概念_动态类;
class 新_存在类; class 新_特征值类; class 新_特征类;
class 新_场景类; class 新_需求类; class 新_学习类; class 新_任务类;
struct 新学习激活定位;
struct 新值陈述信息;
struct 新任务前置语言输入结果;
class 字段询问语言服务; class 新_世界树类; class 正式信息参数读取接口; class 新_自我线程类;
struct 接收分界依据状态投递 final {
    新_自我线程类* 自我{};
    bool (*提交)(新_自我线程类&,稳定编码){};
    friend bool operator==(const 接收分界依据状态投递&,const 接收分界依据状态投递&)=default;
};
struct 接收分界询问配置 final {
    const 新_世界树类* 世界;
    std::shared_ptr<const 字段询问语言服务> 表达;
    const 正式信息参数读取接口* 取材;
    稳定编码 外设场景标识类型, 材料范围概念, 候选类型, 依据类型, 有效分界类型;
    稳定编码 第三方指代概念, 第三方别名关系;
    接收分界依据状态投递 依据状态投递;
    friend bool operator==(const 接收分界询问配置&,const 接收分界询问配置&)=default;
};
struct 接收需求认知会话语境 final {
    std::string 公开宿主会话;
    std::optional<稳定编码> 已绑定人类;
    稳定编码 现实根,语言;
    std::optional<稳定编码> 已绑定自我{};
    friend bool operator==(const 接收需求认知会话语境&,const 接收需求认知会话语境&)=default;
};
enum class 接收认知语境接纳状态 : std::uint8_t {
    已登记=1,精确重复,来源冲突,输入拒绝,资源失败,停止接收
};
enum class 接收需求认知阶段 : std::uint8_t {
    未处理=1,已采用U,已建立D,已读回,非支持输入,对象未决,
    非本次人类需求,D映射拒绝,D映射受阻,前提变化,资源延后,停止未完成,已读回行动请求=13,
    前置输入待治理,前置输入治理等待,
    // 已退役（ASK-READ-SCENE v0.4 §3.3 第5项不做问答匹配写回）；保留编号，不再产生。
    已回答写回,
    // ASK-READ-SCENE v0.4 §3.3：值类构式或招呼已在接收来源场景中保存为场景信息；不建立需求，消息到此结束。
    已保存场景信息, 已采用分界答复, 分界答复不适用, 语言解释待完善, 转换已停用, 已读回认知主张
};
enum class 接收行动请求交接确认状态 : std::uint8_t {
    已确认=1,精确重复,来源冲突,输入拒绝,资源失败
};
enum class 场景后答现实目标状态 : std::uint8_t {
    非本类=1, 已读取, 来源未就绪, 前提已变化, 资源失败, 停止,
    短语未决, 短语多义, 类型冲突, 容器未决, 容器多义, 成员未决, 无合格成员, 成员多义
};
struct 场景后答现实目标材料 final {
    稳定编码 原条目, 答复, 原消息, 原含义, 现实场景;
    稳定编码 容器, 成员, 组成关系, 限定存在概念, 正式特征类型;
    std::vector<基础联合节点快照> 完整保护;
    基础只读预期 有效预期;
};
struct 场景后答现实目标结果 final {
    场景后答现实目标状态 状态 = 场景后答现实目标状态::非本类;
    std::optional<场景后答现实目标材料> 信息;
};
struct 接收分界答复证据 final {
    稳定编码 问题, 范围, 依据;
};
struct 接收词条准入证据 final {
    新接收认知来源键 来源;
    稳定编码 前置来源, 范围, 准入材料;
};
enum class 接收篇章成文状态 : std::uint8_t {
    形状未支持=1, 成文受阻, 回读句界不一致, 回读未唯一, 回读含义不一致, 已成文且独立回读, 待成文
};
enum class 基础表达状态 : std::uint8_t;
struct 接收篇章成文观察 final {
    稳定编码 采用;
    接收篇章成文状态 状态=接收篇章成文状态::形状未支持;
    std::optional<基础表达状态> 成文状态{};
    std::string UTF8正文;
    std::vector<接收语言句段解释> 独立回读句段;
};
struct 接收部分成文句段 final {
    std::uint64_t 原文起点, 原文终点;
    接收篇章成文状态 状态=接收篇章成文状态::形状未支持;
    std::optional<基础表达状态> 成文状态{};
    std::string UTF8正文;
    std::vector<接收语言句段解释> 独立回读;
    friend bool operator==(const 接收部分成文句段&, const 接收部分成文句段&) = default;
};
struct 接收部分成文观察 final {
    稳定编码 解释记录;
    std::vector<接收部分成文句段> 句段组;
    friend bool operator==(const 接收部分成文观察&, const 接收部分成文观察&) = default;
};
// 本次只读候选。保留每个来源和原文出现，不合并身份。
struct 接收描述出现 final {
    稳定编码 消息,含义,语言场景,关系;
    std::int64_t 位置,起始,终点;
    std::string 角色;
};
struct 接收描述对齐候选 final {
    std::string 声明类型,名称;
    std::vector<接收描述出现> 出现组;
};

struct 接收需求认知观察 final {
    稳定编码 M;
    std::optional<稳定编码> H,S,U,D;
    接收需求认知阶段 阶段=接收需求认知阶段::未处理;
    std::string 原因;
    std::optional<稳定编码> 受请求者{};
    std::optional<新接收认知来源键> 需求来源{};
    std::optional<新行动请求承接来源> 待交接请求{};
    std::optional<新前置语言输入定位> 待交接前置输入{};
    std::optional<新前置语言输入材料> 前置输入等待材料{};
    std::optional<接收分界答复证据> 分界答复{};
    std::optional<接收词条准入证据> 词条准入{};
    std::vector<接收语言句段解释> 句段解释{};
    std::optional<新接收认知来源键> 被动解释来源{};
    bool 文件来文=false;
    std::optional<接收篇章成文观察> 篇章成文{};
    std::optional<接收部分成文观察> 部分成文{};
    std::optional<稳定编码> 局部具名特征对象{};
    std::optional<稳定编码> 局部组成子{};
    std::optional<稳定编码> 待取用场景答复{};
    std::vector<接收描述对齐候选> 描述对齐候选组{};
    std::optional<新当次认知依据> 已核缺名{};
    std::optional<新学习来源> 待学句式{};
};
struct 现实交互指代项 final {
    稳定编码 实例;
    std::optional<新绑定指称> 目标;
    std::optional<std::pair<std::uint64_t, std::uint64_t>> 原文范围{};
    std::optional<稳定编码> 解释依据{};
    std::optional<std::int64_t> 采用内容项{};
    bool 已确认现实目标 = false;
    std::optional<新接收指代关系值> 类型化值{};
    std::vector<新接收指代作用域段> 作用域{};
    std::string 原词面{};
};
struct 现实交互指代材料 final {
    稳定编码 现实交互场景, 接收消息, 语言场景;
    std::optional<稳定编码> 篇章采用;
    std::vector<现实交互指代项> 指代组;
    std::optional<新接收指代调用状态> 类型化读回状态{};
};
struct 新需求重述答复所据 final {
    稳定编码 补问需求, 表达需求, 发送消息, 答复消息, 采用答复;
};
struct 新完整被认知需求成文读回 final {
    稳定编码 需求, 原消息, 原含义, 说话者, 受话者;
    稳定编码 目标存在, 特征类型, 值域, 比较, 单位;
    std::int64_t 准确值;
    std::optional<新需求重述答复所据> 答复;
    std::string 正文;
    稳定编码 解释模式;
    新关系实例树 回读;
    std::optional<新表达方向> 方向;
};
struct 本窗自述对象对应 final {
    稳定编码 原消息, 语言场景, 解释定义, 语言存在;
    std::uint64_t 原文起点, 原文终点;
    稳定编码 内部场景, 内部存在, 认知采用, 原角色;
    std::vector<基础联合节点快照> 完整保护;
};
// 普通应用持有；推进/ACK仍由self唯一消费者串行调用，worker可并发只读。
// 服务与依赖必须存活到全部相关self/manager/worker最终join。
class 离线词典数据源;

struct 新理解预览独立读回证据 final {
    新接收认知来源键 来源;
    稳定编码 原含义, 原正文材料, 原说话者, 原受话者, 原全文模式, 理解模式;
    新关系实例树 关系实例树;
};

// R149 只读投影。完整保护随前提交付，类别仅限定成员，未授予构造或展开资格。
struct 定量假设构造依据 final {
    新定量前提读取结果 前提;
    std::variant<std::monostate,待完善存在概念信息,存在概念信息> 类别{};
    std::optional<稳定编码> 零特征存在根{};
    std::optional<std::int64_t> 参与对象数{}; // 同一原消息的参与视图，与前提中的数量无关。
};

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
enum class 重构_来话分流 { 未办理, 未覆盖, 分界待核, 缺规则, 指称待核, 量值待核, 多义, 仅特征陈述, 准确值陈述, 枚举候核, 原问回答 };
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
class 接收需求认知服务 final : public 新前置语言输入读取接口 {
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
    接收需求认知服务(新_外设世界树类&,新_自然语言世界树类&,
        新_语言类&,新_词类&,概念_名称关系类&,概念_存在类&,
        概念_特征类&,概念_二次特征类&,新_存在类&,
        新_特征值类&,新_特征类&,新_场景类&,新_需求类&,const 概念_动态类&);
    ~接收需求认知服务();
    定量假设构造依据 读取定量假设构造依据(const 新接收认知来源&) const;
    void 装配本窗认知(新_世界树类&) noexcept;
    bool 装配被动分界询问(接收分界询问配置);
    bool 装配可信词头来源(std::shared_ptr<const 离线词典数据源>);
    接收认知语境接纳状态 登记会话语境(const 接收需求认知会话语境&);
    void 封存会话(std::string_view) noexcept;
    bool 来话会话仍活跃(稳定编码 原消息) const;
    新语言分界调用结果<新当次认知依据> 读取交往认知(稳定编码 消息,稳定编码 语言) const;
    新语言分界调用结果<std::string> 成文交往认知(const 正式表达需求&,std::stop_token) const;
    void 收束文件解释() noexcept;
    新来话模式段结果 读取来话模式段(const 新来话模式段&,std::stop_token) const override;
    // 仅启动装配交付指定的只读调用，沿管理线程派发的工作逐段消费。
    void 绑定文件阅读(std::function<稳定编码()> 读取,稳定编码 自我,稳定编码 现实,稳定编码 语言,
        const 新_学习类& 学习);
    std::vector<接收需求认知观察> 读取文件观察() const;
    using 名称缺口交接 = std::function<新前置语言读取状态(const 新来话模式段&,const 新来话名称读据&)>;
    std::optional<接收需求认知观察> 分段推进一次(std::stop_token,std::optional<新来话模式段>& 待派,
        const 名称缺口交接& 交接,const std::function<bool(std::function<void()>)>& 派发);
    void 接收来话模式段(const 新来话模式段&, const 新来话模式段结果&);
    bool 核准待派来话段(const 新来话模式段&) const;
    新前置语言读取状态 交付关系学习(const 新来话模式段&,const 新来话模式段结果&,
        新_学习类&,新_任务类&,新学习激活定位&,std::stop_token);
    std::string 读取关系学习观察(稳定编码,const 新_任务类&) const;
    std::optional<接收需求认知观察> 推进一次(std::stop_token);
    场景后答现实目标结果 读取场景后答现实目标(
        稳定编码 原条目, 稳定编码 答复, std::stop_token) const;
    接收行动请求交接确认状态 确认场景答复已取用(稳定编码 M,稳定编码 A,稳定编码 原条目);
    void 延后场景答复取用(稳定编码 M,稳定编码 A);
    // 与推进一次相同，由self唯一消费者串行调用；只确认邮箱接纳。
    接收行动请求交接确认状态 确认行动请求已交接(
        const 新行动请求承接来源&) noexcept;
    接收行动请求交接确认状态 确认前置输入已接纳(const 新前置语言输入定位&) noexcept;
    接收行动请求交接确认状态 确认前置输入已筹办(const 新任务前置语言输入结果&) noexcept;
    新前置语言输入读取结果 读取前置语言输入材料(
        const 新前置语言输入定位&,std::stop_token) const override;
    新前置语言输入读取结果 复读已筹办分界缺口(
        const 新前置语言输入材料&,std::stop_token) const override;
    bool 读取本窗身份认知材料(const 新接收认知来源键&, 稳定编码 自我, const 新_世界树类&,
        新本窗身份认知材料&, std::stop_token);
    方法说明材料 读取关系说明(const 新接收认知来源键&,稳定编码,std::stop_token) const;
    新语言分界调用结果<std::string> 从正式接收信息成文(
        const 新接收认知来源键&, const 语言图交互上下文&, std::stop_token,
        std::optional<新理解预览独立读回证据>* 独读证据 = nullptr,
        const 新_方法类* 方法=nullptr,std::vector<新理解预览独立读回证据>* 逐句=nullptr) const;
    新语言分界调用结果<本窗自述对象对应> 读取本窗自述对象对应(
        const 新接收认知来源键&, 稳定编码 内部场景, const 新_世界树类&) const;
    新语言分界调用结果<新完整被认知需求成文读回> 从完整被认知需求成文(
        稳定编码 原需求, const 新接收认知来源键&, const 语言图交互上下文&, std::stop_token) const;
    std::optional<接收需求认知观察> 读取最近观察() const;
    std::optional<接收语言句段解释> 读取同源需求缺项(const 新接收认知来源键&) const;
    // 留空的篇章采用表示读取当前解释；指定后只读该采用固定的目标。
    新语言分界调用结果<现实交互指代材料> 读取现实交互场景指代(
        const 新接收认知来源键&, const 新_世界树类&, 稳定编码 外设场景标识类型,
        std::optional<稳定编码> 预期现实交互场景, std::optional<稳定编码> 篇章采用) const;
    // ASK-READ-SCENE v0.4 §3.3 第4项：说话者取自我的交互者特征当前值；须在首次推进前由装配设置一次。
    void 设置交互者特征类型(稳定编码) noexcept;
private:
    static struct 重构_窗口消息结果 提交新库出站(class 网页外设运行模块&,
        const struct 重构_窗口出站环境&, const class 重构_语言类&, const class 重构_出站语言取材&,
        const struct 重构_入尾依据&) noexcept;
    std::optional<接收需求认知观察> 推进内部(std::stop_token,std::optional<新来话模式段>* 待派,bool* 可读文件);
    struct 实现;
    std::unique_ptr<实现> 实现_;
};
} // namespace 海中鱼巣
