#pragma once
#include "结构.任务.h"
#include "结构.需求.h"
#include "任务.状态.h"

namespace 海中鱼巣 {
struct 普通应用配置;
class 重构_语言类;
struct 重构_窗口出站环境;
struct 重构_交往内容;
struct 重构_任务现态 {
    基础数据::稳定码 任务{},需求{},虚拟存在{},状态特征{},固定态{},场景{};
    std::int64_t 状态值{};
    基础数据::稳定码 表达需求{};
    bool operator==(const 重构_任务现态&) const = default;
};
// 调用期回执。位置只指向本方法 Vm 的规格，不能充当 Vt 的实参。
struct 重构_服务筹办目标 {
    using 码=基础数据::稳定码;
    重构_任务现态 原;
    码 来源{},发生{},对象{},类型{},域{},比较{},固定绑定{};
    std::optional<std::int64_t> 等值参照;
    std::int64_t 总权{},取得权{},执行权{};
    bool operator==(const 重构_服务筹办目标&) const = default;
};
// 仅交付受保护的候选依据。条件待验、未知动作经验均不能构成执行许可。
struct 重构_服务路径 {
    using 码=基础数据::稳定码;
    struct 末步 {
        码 方法{},条件{},结果{},项{},所属{},判定{},域{};
        bool operator==(const 末步&) const = default;
    };
    struct 前驱 {
        码 定义{},角色{},条件{},结果{};
        bool operator==(const 前驱&) const = default;
    };
    std::vector<末步> 待联核;
    std::vector<前驱> 未定经验;
    std::vector<码> 启用未知,缺配对,停用,仅涉及;
    // 每条候选边仍带本方法的条件组、原条件项和位置。不同位置不按 FT 合并成同一对象。
    struct 来源边 {
        码 所求{},方法{},条件{},结果{},结果项{},必要项{},规格{},定义{},类型{},值域{};
        bool operator==(const 来源边&) const = default;
    };
    struct 反查域 {
        std::vector<来源边> 分支;
        std::vector<前驱> 未定经验;
        std::vector<码> 启用未知,缺配对,停用;
        bool operator==(const 反查域&) const = default;
    };
    std::vector<来源边> 直接条件;
    std::map<码,反查域> 条件来源;
    新需求当前满足状态 实况{新需求当前满足状态::入口拒绝};
    std::optional<std::int64_t> 差;
    bool 饱和{};
    enum class 待办 { 核已满足,核必要条件,核启用,核配对,核前驱,无已知路径 };
    待办 下一步() const noexcept {
        // 未形成 F 或现值未知只限制目标求值。方法与因果的来源查询并不以有观测为前提。
        if(实况==新需求当前满足状态::已满足)return 待办::核已满足;
        if(!待联核.empty())return 待办::核必要条件;
        if(!启用未知.empty())return 待办::核启用;
        if(!缺配对.empty())return 待办::核配对;
        if(待核加法 || !未定经验.empty())return 待办::核前驱;
        return 待办::无已知路径;
    }
    // 现值缺据不作否定，不将尚未观察到目标解释成能力缺失。
    码 实际特征{},所属概念{};
    std::optional<重构_准确值载体> 当前;
    bool 待核加法{};
    bool operator==(const 重构_服务路径&) const = default;
};
struct 重构_取得分支 {
    基础数据::稳定码 条件{},结果{};
    std::vector<基础数据::稳定码> 条件规格;
    std::vector<std::optional<基础数据::稳定码>> 结果规格;
    bool operator==(const 重构_取得分支&) const = default;
};
struct 重构_取得方法 {
    重构_登记节点 实树;
    std::array<基础数据::稳定码,3> 治理状态{};
    std::array<std::optional<重构_准确值载体>,3> 当前{};
    std::vector<std::optional<基础数据::稳定码>> 所属规格;
    std::vector<重构_取得分支> 分支;
    std::vector<基础数据::稳定码> 可能结果,登记改变;
    bool 索引命中{};
    bool operator==(const 重构_取得方法&) const = default;
};
struct 重构_取得工作材料 {
    std::uint64_t 工作编号{};
    重构_任务现态 原任务{};
    基础数据::稳定码 涉及类型{};
    std::vector<重构_取得方法> 全部;
    std::optional<重构_服务筹办目标> 查找目标;
    bool operator==(const 重构_取得工作材料&) const = default;
};
// 3200/5260 本工作临时材料。保存整个目标和排除依据，工作号不作业务节点身份。
struct 重构_服务查找回执 {
    重构_服务筹办目标 目标;
    重构_取得工作材料 工作;
    重构_服务路径 路径;
    std::vector<基础数据::稳定码> 结果候选;
    enum class 核收 { 待核,已有路径,当前满足,查无结果来源 } 结论{};
};
// 5380 §3.5 的本轮实参来源，规格、实例位置和实际身份不互换。
struct 重构_主体方法据 {
    using 码=基础数据::稳定码;
    码 方法{},虚拟方法{},动作{},启用态{},对象需求类型{},完整范围{};
    std::array<码,3> 规格{},实际{};
    码 先前需求{},先前状态{},首次动作{},首次发生{},条件{},结果{};
    bool operator==(const 重构_主体方法据&) const = default;
};
// 仅供本轮管理复核，不保存为第二份满足事实。
struct 重构_答后复核 {
    std::array<重构_任务现态,2> 两级{};
    基础数据::稳定码 原需求{},回答{};
    重构_目标形式 形式{};
    bool 缺域{},缺比较{},缺方向{};
    std::uint64_t 父工作{};
    基础数据::稳定码 方法{},启用态{};
    // 仅原父任务当前筹办所需的项目及其值域。没有成立的单栏子需求或执行许可。
    基础数据::稳定码 必要项目{},内容范围{};
    std::optional<重构_单值重述材料> 重述;
};
// 仅当次管理核验，不能用下一状态反推原因或代替迁移。
struct 重构_迁移前据 {
    重构_任务现态 原;
    重构_迁移定义 定义;
    基础数据::稳定码 因素特征{},因素状态{};
    std::optional<std::int64_t> 原值;
    bool operator==(const 重构_迁移前据&) const = default;
};
struct 重构_实例交接 : 重构_结构回执 {
    基础数据::稳定码 实例{},虚拟{},要求{},分支{},配对{};
    std::vector<基础数据::稳定码> 位置;
};
// 5260 §5.1 只固定各规格位置的实际引用，不复制外部事实，不写入 Vt。
struct 重构_询问绑定 {
    using 码=基础数据::稳定码;
    struct 对位 {
        码 位置{},实际{};
        bool operator==(const 对位&) const = default;
    };
    码 任务{},原态{},要求{},实例{},虚拟{},分支{},配对{},动作{},交付{},原消息{},双方{},采用{},字段{},域{};
    std::array<对位,3> 参数{};
    bool operator==(const 重构_询问绑定&) const = default;
};
// 表达的实际参数容器仅有内部副本。对应外设由其所有者每次另取。
struct 重构_窗口绑定 {
    基础数据::稳定码 任务{},原态{},要求{},实例{},分支{},配对{},表达{},双方{};
    重构_询问绑定::对位 窗口{};
    基础数据::稳定码 动作{},登记结果{};
    // R185 仅内部两标识的固定状态和队列类型可写入 X。外设身份由设备所有者保护、核验。
    std::array<基础数据::稳定码,2> 标识态{};
    基础数据::稳定码 队列类型{};
    bool operator==(const 重构_窗口绑定&) const = default;
};
struct 重构_查词绑定 {
    using 码=基础数据::稳定码;
    码 任务{},实例{},分支{},配对{},要求{},动作{},交付{};
    std::array<重构_询问绑定::对位,6> 参数{};
    码 声明{},语言{},合同{},外设场景{};
    std::string 原词面,语种,查询词面,批次,原包;
    bool operator==(const 重构_查词绑定&) const = default;
};
struct 重构_关联绑定 {
    using 码=基础数据::稳定码;
    码 任务{},原态{},实例{},要求{},配对{},动作{},结果{},采用{},双方{},场景{},类型{},范围{};
    std::array<重构_询问绑定::对位,3> 参数{};
    bool operator==(const 重构_关联绑定&) const = default;
};
struct 重构_执行冻结 {
    重构_询问绑定 绑定;
    重构_任务现态 待执;
    基础数据::稳定码 执行者{},所在{},安全态{},服务态{};
    std::uint64_t 工作号{};
    std::optional<重构_窗口绑定> 窗口{};
    基础数据::稳定码 窗口交付方案{}; // 正式设备结果取得途径，不能用登记结果替代
    std::optional<重构_查词绑定> 查词{};
    std::optional<重构_关联绑定> 关联{};
    bool operator==(const 重构_执行冻结&) const = default;
};
struct 重构_执行事实 {
    重构_执行冻结 原;
    基础数据::稳定码 X{},执行态{},动作{},表达{},结束态{},评估{},评估态{},完成态{},等待态{};
    std::int64_t 开始{},动作时间{},结束{};
};
struct 重构_候选交接 : 重构_结构回执 {
    基础数据::稳定码 材料{};
};
struct 重构_迁移交接 : 重构_结构回执 {
    基础数据::稳定码 记录{},治理动作{},变化{};
    std::optional<重构_结构回执> 记录发表,动作发表,状态发表;
    std::optional<重构_任务现态> 后;
    std::vector<重构_固定投影> 条件;
    std::vector<基础数据::稳定码> 既往变化,既往记录,既往动作;
};
// 只交当前筹办证据。基准的正式冻结属于首次采用发布。
struct 重构_取得提议 {
    重构_任务现态 父;
    基础数据::稳定码 自我{},场景{},服务特征{},服务目标{},规则{},版本{},任务范围{},成员条件{};
    基础数据::稳定码 集合类型{},集合特征{},快照{},固定态{},数量根{},正域{},比较关系{},绑定{};
    std::int64_t 当前{},目标{},需要下界{},需要上界{};
    bool operator==(const 重构_取得提议&) const = default;
};
// 原来话及父链同根复核的当次材料。保护只用于本次发布。
struct 重构_完善来源 {
    重构_取得提议 原链;
    重构_任务现态 取得任务;
    重构_根需求 取得需求;
    // 子任务以实际完善 T 为来源。位置、确定值 F 和查询域各自独立。
    重构_任务现态 完善任务;
    基础数据::稳定码 补问需求{},字段{},确定特征{},查询域{},原消息{},双方{},补问类别{};
    基础数据::稳定码 持有者{},原需求{},采用{},完善需求{},对象需求类型{},完整范围{};
    // 5170 §2.2。整条内容的确定回应，不带单栏路径和补问类别。
    std::optional<重构_单值重述材料> 回应;
    std::optional<重构_单值重述材料> 主体关联;
    基础数据::稳定码 来源关系{},内场{},本次发生{};
    bool 同源准入{};
    基础数据::稳定码 执行需求{};
    // 目标用途来自正式需求来源。只在原父链及目标组已由需求所有者核同后用于迁移。
    bool 对应关联来源(const 重构_任务现态& T) const noexcept {
        using 码=基础数据::稳定码;
        return T.表达需求==码{} && T.需求!=码{} && 原需求!=码{} && 持有者!=码{} && 采用!=码{} &&
            主体关联 && !回应 && 字段==码{} && 补问需求==码{} && 来源关系!=码{} &&
            T.需求==完善需求 && 取得任务.任务!=码{} && 取得任务.需求==取得需求.需求 &&
            主体关联->需求==原需求 && 主体关联->主体==持有者 && 主体关联->原采用==采用;
    }
    bool 对应条件(const 重构_任务现态& T) const noexcept {
        using 码=基础数据::稳定码;
        if(T.表达需求!=码{} || T.需求==码{} || 原需求==码{} || 持有者==码{} || 采用==码{})return false;
        if(同源准入)return 主体关联 && !回应 && 字段==码{} && 本次发生!=码{} &&
            执行需求==T.需求 && T.需求!=原需求 && T.需求!=完善需求 && 主体关联->需求==原需求 &&
            主体关联->确认==1 && 主体关联->求助==1 && 主体关联->原采用==采用;
        if(主体关联)return 对应关联来源(T);
        return T.需求==补问需求 && 字段!=码{} && 完善任务.需求==完善需求;
    }
    bool 对应实参(const 重构_关联绑定& b) const noexcept {
        using 码=基础数据::稳定码;
        return 主体关联 && b.参数[0].实际==持有者 && b.参数[1].实际==确定特征 &&
            b.参数[2].实际==原需求 && b.采用==采用 && b.双方==双方 && b.类型==对象需求类型 &&
            b.范围==完整范围 && b.场景==内场 && b.动作!=码{} && b.结果!=码{} &&
            b.实例!=码{} && b.要求!=码{} && b.配对!=码{};
    }
    基础数据::变化组 保护;
};
struct 重构_取得承接结果 : 重构_结构回执 {
    基础数据::稳定码 需求{},基准{};
    std::optional<重构_结构回执> 需求发表;
    std::optional<重构_任务现态> 任务;
};
struct 重构_表达承接结果 : 重构_结构回执 {
    基础数据::稳定码 表达需求{};
    std::optional<重构_结构回执> 表达发表;
    std::optional<重构_任务现态> 任务;
};
struct 重构_管理承接结果 : 重构_结构回执 {
    bool 已续答{};
    std::vector<重构_任务现态> 调度范围;
    std::optional<重构_承接链> 承接;
    基础数据::稳定码 治理场景{}, 服务集合特征{},集合类型{},集合持有者{},当前快照{},固定状态{};
    std::vector<基础数据::稳定码> 当前成员;
};

// 仅原管理线程在关闭治理门时签发。无外部状态、成员或初值输入。
class 重构_任务承接 final : public 重构_登记所有者 {
    friend class 新_任务管理线程类;
    friend class 字段询问本能运行服务;
    friend class 接收需求认知服务;
    friend class 新_自我线程类;
    const 重构_取得提议* 取得_{};
    const 重构_完善来源* 完善_{};
    重构_取得承接结果 办同源(const 重构_完成服务&,重构_完善来源&,const 重构_加工服务&,
        const 重构_任务现态&,const 重构_执行事实&,基础数据::稳定码) noexcept;
    重构_取得承接结果 办完善(const 重构_完成服务&,重构_完善来源&,const 重构_加工服务&) noexcept;
    const 重构_加工服务* 加工_{};
    基础数据::稳定码 子需求_{};
    bool 核父与基准(const 重构_完成服务&,const 重构_取得提议&,bool,基础数据::变化组&,重构_结构回执&) const;
    重构_取得承接结果 读来话父链(重构_取得提议,bool&,基础数据::变化组,
        重构_完成服务*,重构_完善来源* 完善=nullptr,
        std::vector<重构_服务筹办目标>* 待查=nullptr) const noexcept;
    重构_取得承接结果 采用取得(const 重构_取得提议&) const noexcept;
    重构_取得承接结果 承接取得(const 重构_取得提议&,基础数据::稳定码,const 重构_加工服务&) noexcept;
    bool 增取得成员(const 重构_取得提议&,基础数据::端点,基础数据::变化组&,重构_结构回执&) const;
    // 仅管理当次承接期间借用，按原 X、原角色与 E 重读，交往表达不接受本问来源。
    struct 本问来源 {
        const 重构_执行事实& 执行;
        const 重构_交往内容& 角色;
        const 基础数据::变化组& 联;
    };
    const 本问来源* 本问_{};
    // 原外设所有者取得的冻结前投影，按本次工作保活，不落入 T/Vt/X。
    const struct 重构_表达条件结果* 外证_{};
    const 重构_窗口绑定* 冻窗_{};
    bool 核本次授权(const 重构_执行事实&,std::int64_t&,基础数据::变化组&,重构_结构回执&,bool) const;
    重构_结构回执 交付查词实参(const struct 重构_查词工作环境&,const struct 重构_定向查词输入&,
        const 重构_实例交接&,基础数据::稳定码,基础数据::稳定码,重构_执行冻结&,基础数据::变化组&) const noexcept;
    bool 核查词冻结(const 重构_执行冻结&,基础数据::端点,基础数据::变化组&,重构_结构回执&) const;
    bool 核查词动作(const 重构_执行事实&,const 重构_加工服务&,基础数据::变化组&,重构_结构回执&) const;
    重构_结构回执 执行查阅(重构_执行事实&,struct 重构_查词调用&,
        std::int64_t,重构_查阅回执&) const noexcept;
    bool 登记入尾动作(重构_执行事实&,std::int64_t,基础数据::变化组&,struct 重构_入尾依据&,重构_结构回执&) const;
    bool 核窗口预计(const 重构_窗口绑定&,基础数据::变化组&,重构_结构回执&) const;
    const class 重构_语言类* 语言_{};
    const struct 重构_窗口出站环境* 窗_{};
    static bool 核交往原窗(const struct 重构_交往内容&,const struct 重构_窗口出站环境&,
        基础数据::变化组&,重构_结构回执&,基础数据::稳定码 原消息,const 新_基础数据集*,bool 须无原问=false);
    bool 核表达原据(基础数据::稳定码,struct 重构_交往内容&,基础数据::变化组&,重构_结构回执&) const;
    bool 核同问(const 重构_语言类&,const 重构_任务现态&,重构_完善来源&,
        const struct 重构_引述成文&,基础数据::稳定码&,重构_结构回执&) const;
    bool 核交往(const struct 重构_交往内容&,const struct 重构_窗口出站环境&,
        基础数据::变化组&,重构_结构回执&,基础数据::稳定码 原消息={}) const;
    重构_表达承接结果 办表达(基础数据::稳定码) const noexcept;
    static 重构_管理承接结果 首次承接(const 重构_任务类& 任,重构_需求类& 需,const 重构_双根服务& 服,
        const 普通应用配置& 配置,const 基础数据::打开结果& 开,const 基础数据::核收引导结果& 收) noexcept {
        return 重构_任务承接(任,需,服,配置).办(开,&收);
    }
    using 码 = 基础数据::稳定码;
    const 重构_任务类& 任务_;
    重构_需求类& 需求_;
    const 重构_双根服务& 服务_;
    const 普通应用配置& 配置_;
    mutable 码 场_{}, 集合_{},类型_{},持有者_{},当前_{},固定_{};
    mutable std::vector<码> 成员_;
    mutable std::vector<重构_任务现态> 调度_;
    friend class 新_任务工作线程类;
    重构_结构回执 取筹办迁移前据(const 重构_任务现态&,重构_迁移前据&,基础数据::变化组* = nullptr,bool 复核首次=false) const noexcept;
    重构_实例交接 办方法实例(const 重构_迁移前据&,基础数据::变化组&,码,const 重构_登记节点&,码,码,码,
        const class 重构_方法登记&,bool,码) const noexcept;
    重构_实例交接 交付实例(const 重构_迁移前据&,重构_完善来源&,码,
        const struct 重构_询问筹办据&,const class 重构_方法登记&,bool,码 初态={}) const noexcept;
    重构_候选交接 写筹办因素(const 重构_迁移前据&,const 重构_完善来源&,码,const 重构_询问绑定* = nullptr,const 重构_执行冻结* = nullptr,const 重构_窗口绑定* = nullptr,const 重构_关联绑定* = nullptr) const noexcept;
    bool 读写候选(const 重构_任务现态&,基础数据::变化组&,const std::map<int,码>&,
        bool,重构_候选交接&) const;
    重构_候选交接 核交表达候选(const 重构_任务现态&,基础数据::变化组&,
        const struct 重构_表达条件结果&,const struct 重构_引述成文&,码,bool) const noexcept;
    重构_候选交接 核交信息候选(const 重构_任务现态&,重构_完善来源&,
        const struct 重构_询问筹办据&,bool) const noexcept;
    bool 办发问(const 重构_加工服务&,const 重构_语言类&,重构_执行事实&,const struct 重构_本问&,
        基础数据::变化组&,重构_结构回执&,bool) const;
    const struct 重构_窗口消息结果* 原输出_{};
    bool 核设备交付(const 重构_执行事实&,基础数据::变化组&,重构_结构回执&,std::int64_t&) const;
    bool 评关联交付(const 重构_完成服务&,重构_完善来源&,const 重构_加工服务&,重构_执行事实&,const 重构_任务现态&,基础数据::变化组&,重构_结构回执&,bool) const;
    bool 评表达交付(重构_执行事实&,const 重构_任务现态&,基础数据::变化组&,重构_结构回执&,bool) const;
    bool 核评估原件(码,码,bool,const 重构_迁移前据*,基础数据::变化组&,重构_结构回执&,
        const std::array<码,5>&,const std::array<std::int64_t,8>&) const;
    bool 办评估(重构_执行事实&,const 重构_任务现态&,基础数据::变化组&,重构_结构回执&,bool,
        const std::array<码,5>&,const std::array<std::int64_t,8>&) const;
    bool 写后继因素(const 重构_任务现态&,std::int64_t,基础数据::变化组&,重构_结构回执&,const 重构_执行事实* 关联=nullptr) const;
    bool 核本问等待(const 重构_任务现态&,码,基础数据::变化组&,重构_结构回执&) const;
    bool 写表达决议(重构_执行事实&,const 重构_任务现态&,基础数据::变化组&,重构_结构回执&) const;
    bool 评内部交付(const 重构_完成服务&,重构_完善来源&,const 重构_加工服务&,重构_执行事实&,
        const 重构_任务现态&,基础数据::变化组&,重构_结构回执&,bool) const;
    struct 重构_窗口消息结果 读取设备结果(const 重构_执行事实&,码,基础数据::变化组&) const noexcept;
    bool 核表达动作(const 重构_执行事实&,const struct 重构_入尾依据&,基础数据::变化组&,重构_结构回执&) const;
    friend class 服务对象新需求本能运行服务;
    bool 登记引用动作(const 重构_加工服务&,const struct 重构_治理动作据&,重构_执行事实&,基础数据::变化组&,重构_结构回执&) const;
    bool 核执行(const 重构_执行事实&,基础数据::变化组&,重构_结构回执&) const;
    bool 核条件承接(const 重构_完成服务&,const 重构_任务现态&,重构_完善来源&,
        重构_迁移前据&,重构_结构回执&,bool 复核首次=false) const;
    重构_迁移交接 办理筹办迁移(const 重构_任务现态&,重构_完善来源&,const 重构_加工服务&,
        const class 重构_因果类&,const 重构_迁移交接* 前次=nullptr,码 材料={},重构_执行事实* 执行=nullptr) const noexcept;
    bool 核原答承接(码,码,码,const 重构_答前字段&,基础数据::变化组&,bool&,std::array<重构_任务现态,2>&,重构_结构回执&) const;
    bool 复核答后目标(const struct 重构_原句结果&,const 重构_任务现态&,基础数据::变化组&,重构_答后复核&,重构_结构回执&) const;
    bool 核交原答(const struct 重构_原句结果&,const 重构_任务现态&,bool,基础数据::变化组&,重构_结构回执&) const;
    bool 取现态(const 重构_登记定位&,码,基础数据::变化组&,重构_任务现态&,重构_结构回执&) const;
    重构_结构回执 核停门续办(const 重构_任务现态&,const struct 重构_承接输入&,基础数据::变化组* = nullptr,重构_答后复核* = nullptr) const noexcept;
    // R189 仅承载本次领域采用后独读和同一执行链。不要求存在父任务或字段槽位。
    struct 询问收尾据 {
        重构_任务现态 等待;
        码 执行{},表达{},表达执行{},回答{};
    };
    const 询问收尾据* 收问_{};
    bool 核已采原问(const 重构_任务现态&,const 重构_承接输入&,码,询问收尾据&,bool,
        重构_答后复核&,基础数据::变化组&,重构_结构回执&) const;
    重构_迁移交接 办已答等待(const 重构_任务现态&,const 重构_承接输入&,码,重构_答后复核* 续筹=nullptr) const noexcept;
    重构_结构回执 复查现态(const 重构_任务现态&,重构_任务现态&) const noexcept;
    重构_任务承接(const 重构_任务类& 任, 重构_需求类& 需, const 重构_双根服务& 服,
        const 普通应用配置& 配置) noexcept : 任务_(任),需求_(需),服务_(服),配置_(配置) {}
    重构_结构结论 核交(新_基础数据集&,const 重构_登记节点&,std::span<const 基础数据::本片位置>,
        std::size_t,基础数据::变化组&,std::optional<基础数据::端点>&) const override;
    bool 投影(const 重构_完成服务&,基础数据::端点,基础数据::变化组&,重构_结构回执&) const;
    bool 核组(基础数据::端点,基础数据::端点,基础数据::变化组&,
        std::optional<基础数据::端点>&,重构_结构回执&) const;
    重构_管理承接结果 办(const 基础数据::打开结果&,const 基础数据::核收引导结果*,
        const 基础数据::核收引导结果* 运行=nullptr) const noexcept;
public:
    static 重构_管理承接结果 恢复(const 重构_任务类&,重构_需求类&,const 重构_双根服务&,
        const 普通应用配置&,const 基础数据::打开结果&) noexcept;
};
}
namespace 海中鱼巣 {
// 仅执行期借用的本次 X 与正式 owner。三个实际参数只经方法参数场景传给原函数。
struct 重构_本问;
struct 重构_询问调用 final {
    const 重构_任务承接& 任;
    const 重构_加工服务& 加工;
    const 重构_语言类& 语言;
    重构_执行事实& 执行;
    const 重构_本问& 本问;
    基础数据::变化组& 保护;
    重构_结构回执& 回;
};
}
