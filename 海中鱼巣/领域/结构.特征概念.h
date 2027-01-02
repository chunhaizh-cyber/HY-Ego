#pragma once

#include "结构.定键取证.h"
#include "结构.二次特征概念.h"
#include "结构.存在集合.h"
#include "结构.消息快照.h"

namespace 海中鱼巣 {
class 重构_概念类;
struct 重构_先天图结果;

struct 重构_概念身份 {
    基础数据::稳定码 编码;
    bool operator==(const 重构_概念身份&) const = default;
};

enum class 重构_概念结论 {
    就绪, 已读取, 已建立, 已复用, 未初始化, 输入非法, 未找到, 非本类,
    材料缺失, 重复身份, 结构损坏, 前提变化, 并发冲突, 引用冲突,
    资源失败, 已停门, 发布未定, 保存故障, 内部不一致, 已发表读回失败
};
enum class 重构_概念步骤 { 输入, 定位, 复核, 建立, 独读, 交付 };

struct 重构_概念回执 {
    重构_概念结论 状态 = 重构_概念结论::内部不一致;
    重构_概念步骤 步骤 = 重构_概念步骤::输入;
    std::optional<基础数据::回执> 底座;
    std::optional<基础数据::发布结果> 发表;
    std::optional<重构_概念结论> 读回失败原因;
};

enum class 重构_治理类型来源 { 安全值, 服务值, 方法启用, 条件结果配对数, 已知结果配对数,
    任务状态, 任务服务值, 任务承接依据, 任务候选结论, 任务条件结论, 任务执行进入结论, 任务影响评估结论, 任务后继决议, 方法运行次数, 方法成功次数, 方法可靠度,
    温度, 安全值目标差异, 服务值目标差异, 离散个体数量, 名称对应方向, 外设接收数量, 外设发送数量, 服务新增数目标差异,
    // 算法 9 已有二次类型，限比较输入投影，无独立标量表项。
    服务任务来源新增数,
    需求主体已定, 需求目标信息已定, 需求特征类型已定, 需求目标形式已定, 需求目标值域已定, 需求比较关系已定, 需求变化方向已定, 需求内容确认, 需求求助, 温度目标差异, 反馈成员命中 };
inline constexpr std::array 被认知字段类型{
    重构_治理类型来源::需求主体已定,
    重构_治理类型来源::需求目标信息已定,
    重构_治理类型来源::需求特征类型已定,
    重构_治理类型来源::需求目标形式已定,
    重构_治理类型来源::需求目标值域已定,
    重构_治理类型来源::需求比较关系已定,
    重构_治理类型来源::需求变化方向已定,
    重构_治理类型来源::需求内容确认,
    重构_治理类型来源::需求求助 };
enum class 重构_计量出处 { 摄氏整数量值, 场景毫米, 时间差纳秒 };
struct 重构_计量信息 {
    重构_概念身份 概念;
    std::array<基础数据::稳定码,2> 材料{}, 属性{};
    std::string 对象,口径;
    bool operator==(const 重构_计量信息&) const = default;
};
struct 重构_计量结果 : 重构_结构回执 { std::optional<重构_计量信息> 信息; };
struct 重构_待完善声明 {
    重构_概念身份 身份, 声明上位;
    基础数据::稳定码 来源, 词条;
    bool operator==(const 重构_待完善声明&) const = default;
};
struct 重构_待完善结果 : 重构_结构回执 { std::optional<重构_待完善声明> 信息; };
enum class 重构_特征材料 { I64标量 = 1, 信息节点引用, I64数组, 存在节点引用, UTF8字符串, 二维二值格, 三维二值格, 需求节点引用 = 8, 存在引用集合 = 9, 消息引用序列, 消息引用集合, 任务引用集合, U64单值 };
enum class 重构_特征比较 { I64数值 = 1, 信息引用身份精确, 完整材料精确, 存在身份精确, 需求身份精确 = 8, 存在集合判等 = 9, 消息顺序判等, 消息集合判等, 任务集合判等 };
enum class 重构_特征聚合 { I64连续值归组 = 1, 不自动聚合, 完整材料精确集合 };
enum class 重构_概念生命周期 { 活跃 = 1 };

struct 重构_先天类型信息 {
    重构_概念身份 身份, 直接上位;
    重构_治理类型来源 来源;
    重构_特征材料 材料;
    std::int64_t 下界, 上界;
    重构_特征比较 比较;
    重构_特征聚合 聚合;
    std::int64_t 引用实例数;
    重构_概念生命周期 生命周期;
    std::optional<重构_概念身份> 单位;
    std::optional<重构_概念身份> 离散计量{};
};

struct 重构_先天类型结果 : 重构_概念回执 {
    std::optional<重构_先天类型信息> 信息;
};

struct 重构_标量单点信息 {
    重构_概念身份 身份, 直接上位;
    重构_先天类型信息 类型;
    std::int64_t 值{}, 引用实例数{};
};
struct 重构_标量单点结果 : 重构_结构回执 {
    std::optional<重构_标量单点信息> 信息;
};

enum class 重构_非标量来源 { 概念名称挂接, RGB颜色, 所属整体, 交互者, 所在场景, 参与交互者,
    登录名, 姓名, 权限角色, 性别, 三维空间坐标, 三维空间尺寸, 二维轮廓, 三维体素,
    词典材料, 词典来源批次, 分词候选材料, 分界依据, 有效分界结果, 词条准入结果,
    待学习方法信息引用, 复合关系定义引用, 本次句式, 外设场景标识, 外设存在标识, 归类目标词条, 归类采用概念, 本次词义, 交互对象, 接收消息, 发送消息, 输出队列, 服务任务集合, 身份类别, 服务对象, 外设公开会话, 外设窗口键, 外设接收内容, 外设发送内容, 关注交互场景, 对象需求, 指代关系, 服务权限 };
struct 重构_全材料域 {};
struct 重构_外设定位域 { 基础数据::稳定码 外设世界类型; };
struct 重构_引用组域 { 基础数据::稳定码 成员类型; };
struct 重构_存在集合域 { 基础数据::稳定码 存在根; };
enum class 重构_先天存在类目 { 人类, 临时交互场景 };
struct 重构_先天类别信息 { 重构_概念身份 概念,条件; };
struct 重构_先天类别结果 : 重构_结构回执 { std::optional<重构_先天类别信息> 信息; };
struct 重构_受限存在域 { 基础数据::稳定码 上位; };
struct 重构_存在引用域 { 基础数据::稳定码 存在根; };
struct 重构_概念定义引用域 { 基础数据::稳定码 语义; std::optional<基础数据::稳定码> 范围{}; };
struct 重构_信息对象引用域 { 基础数据::稳定码 范围; };
struct 重构_有序分量 {
    基础数据::稳定码 节点, 角色;
    std::int64_t 下界, 上界;
    std::optional<重构_概念身份> 单位{};
    bool operator==(const 重构_有序分量&) const = default;
};
using 重构_三分量域 = std::array<重构_有序分量, 3>;
// 仅随双样本的受保护读取交付，单点按完整材料身份对齐。
struct 重构_二值域据 {
    using 码 = 基础数据::稳定码;
    重构_概念身份 类型{}, 父{};
    码 类型键{}, 成员键{};
    std::array<码,2> 值{}, 单点{};
    std::array<std::size_t,2> 上位数{};
    bool operator==(const 重构_二值域据&) const = default;
};

struct 重构_非标量类型信息 {
    重构_概念身份 身份, 直接上位;
    重构_非标量来源 来源;
    重构_特征材料 材料;
    std::variant<重构_概念定义引用域, 重构_三分量域, 重构_存在引用域, 重构_全材料域, 重构_信息对象引用域, 重构_外设定位域, 重构_存在集合域, 重构_引用组域, 重构_受限存在域> 值域;
    重构_特征比较 比较;
    重构_特征聚合 聚合;
    std::int64_t 引用实例数;
    重构_概念生命周期 生命周期;
    std::optional<重构_概念身份> 单位;
};
struct 重构_非标量类型结果 : 重构_概念回执 {
    std::optional<重构_非标量类型信息> 信息;
    // 首建时独立成立的范围与本 FT 分开交付。
    std::optional<重构_结构回执> 范围回执;
};

struct 重构_分量区间 {
    std::int64_t 下界{},上界{};
    bool operator==(const 重构_分量区间&) const = default;
};
using 重构_三分量区间=std::array<重构_分量区间,3>;
struct 重构_结构子域结果 : 重构_结构回执 { std::optional<重构_非标量类型信息> 信息; };

struct 重构_文本单点信息 {
    重构_概念身份 身份;
    重构_非标量类型信息 类型;
    基础数据::稳定码 成员{};
    std::int64_t 引用实例数{};
};
struct 重构_文本单点结果 : 重构_结构回执 {
    std::optional<重构_文本单点信息> 信息;
};

struct 重构_颜色成员域 {
    重构_概念身份 身份,类型,直接上位;
    基础数据::稳定码 成员;
    std::int64_t 引用实例数{};
    std::string 依据;
    bool operator==(const 重构_颜色成员域&) const = default;
};
struct 重构_颜色成员结果 : 重构_结构回执 { std::optional<重构_颜色成员域> 信息; };
struct 重构_颜色材料身份 {
    基础数据::稳定码 编码;
    auto operator<=>(const 重构_颜色材料身份&) const = default;
};
using 重构_颜色准确值 = std::array<std::int64_t,3>;
enum class 重构_颜色问题 { 无, 跨库, 空码, 类型定义, 取材, 物理类型, 分量数, 越域, 同值异码 };
struct 重构_颜色回执 : 重构_概念回执 {
    重构_颜色问题 问题 = 重构_颜色问题::无;
    std::optional<重构_特征值结论> 取材结论;
    std::optional<std::size_t> 失败项;
};
struct 重构_颜色结果 : 重构_颜色回执 { std::optional<重构_颜色准确值> 值; };
struct 重构_颜色比较结果 : 重构_颜色回执 { std::optional<bool> 相等; };
struct 重构_颜色聚合结果 : 重构_颜色回执 { std::optional<std::vector<重构_颜色材料身份>> 有序域; };

struct 重构_名称投影 {
    std::map<基础数据::稳定码,基础数据::稳定码> 专属存在;
    std::map<基础数据::稳定码,重构_先天类型信息> 标量;
    std::map<基础数据::稳定码,重构_计量信息> 计量;
};
class 重构_特征概念类 final {
    friend class 重构_世界树引用组合;
    friend class 重构_世界树词典组合;
    friend class 重构_世界树变化组合;

    friend class 重构_任务承接;
    friend class 重构_根目标类;
    friend class 重构_需求类;
    重构_标量单点结果 核单点(重构_概念身份,重构_概念身份,基础数据::变化组*) const noexcept;
    friend class 重构_比较绑定类;
    friend class 重构_方法登记;
    friend class 服务对象本能运行服务;
    friend class 服务对象新需求本能运行服务;
    friend class 内部治理先天因果初始化服务;
    friend class 新_本能函数集;
    friend class 字段询问本能运行服务;
    friend class 进入场景本能运行服务;
    bool 参加方法(struct 重构_治理参与&) const;
    friend class 重构_动态类;
    bool 参加复合(struct 重构_复合参与&) const;
    friend class 重构_世界树特征组合;
    bool 核单上位类型(const 重构_非标量类型信息&,基础数据::稳定码,bool&,
        基础数据::变化组&,重构_结构回执&) const;
    friend class 重构_存在类;
    bool 同库(const 新_基础数据集&) const noexcept;
    bool 扩整体(struct 重构_变化参与&, 基础数据::稳定码, 基础数据::稳定码, 基础数据::稳定码, 基础数据::稳定码) const;
    bool 整体单点(新_基础数据集&, 基础数据::稳定码, 基础数据::稳定码, 基础数据::稳定码, 基础数据::稳定码&, bool,
        基础数据::变化组&, 基础数据::端点&, 重构_结构回执&) const;
    friend class 重构_因果类;
    bool 参加单点约束(const struct 重构_二值域据&,
        const std::array<基础数据::稳定码,2>&, bool, 基础数据::变化组&,
        std::array<基础数据::端点,2>&, 重构_结构回执&) const;
    friend class 重构_场景类;
    friend class 重构_特征类;
    bool 取反馈域(const 重构_先天类型信息&,重构_概念身份&,bool,基础数据::变化组&,重构_结构回执&) const;
    struct 标量层 {
        基础数据::稳定码 点{}, 父{}, 父边{};
        std::int64_t 下界{}, 上界{}, 引用实例数{};
    };
    重构_先天类型结果 按码取标量(重构_概念身份, 基础数据::变化组*) const noexcept;
    重构_文本单点结果 取文本单点(const 重构_特征值类&, 重构_概念身份, 基础数据::稳定码,
        bool 按码, bool 建立, 基础数据::变化组* = nullptr, std::string* 单项原文=nullptr, bool 当次窗口=false) const noexcept;
    bool 增实例引用(新_基础数据集&, 基础数据::稳定码, std::int64_t,
        基础数据::变化组&, 重构_结构回执&) const;
    bool 核标量层(const 重构_先天类型信息&, std::span<标量层>, 基础数据::变化组&, 重构_结构回执&) const;
    重构_标量单点结果 取单点(重构_概念身份, std::int64_t, bool) const noexcept;
    bool 追溯所属(基础数据::稳定码, 基础数据::稳定码&, 基础数据::变化组&, 重构_结构回执&) const;
    bool 核值史服务(新_基础数据集&, const 重构_特征值类&, 重构_结构回执&) const;
    bool 核值史类型(新_基础数据集&, const 重构_特征值类&, struct 重构_值史投影&,
        基础数据::变化组&, 重构_结构回执&, std::string* 单项原文=nullptr) const;
    bool 参加颜色(struct 重构_颜色参与&) const;
    friend class 重构_概念类;
    bool 核颜色规则(const 重构_特征值类&, 重构_三分量域&, 重构_颜色回执&) const;
    explicit 重构_特征概念类(重构_概念类& 所属) noexcept : 所属_(所属) {}
    重构_概念类& 所属_;
    std::array<基础数据::稳定码, 17> 键_{};
    bool 就绪_ = false;
    bool 允许建立_ = false;
    重构_非标量类型结果 取非标量(重构_非标量来源, bool, 基础数据::变化组* = nullptr,
        const 重构_先天图结果* 同组范围 = nullptr) const noexcept;
    friend class 重构_方法类;
    friend class 重构_先天概念类;
    重构_先天类型结果 取类型(重构_治理类型来源 来源, bool 新建, 基础数据::变化组* = nullptr,
        const 重构_概念身份* 离散 = nullptr) const noexcept;
    bool 核方法规格(新_基础数据集&, 重构_治理类型来源, 基础数据::变化组&,
        基础数据::稳定码&, 重构_结构回执&) const;
    friend class 重构_词条类;
    friend class 重构_名称类;
    friend class 重构_名称初始化;
    std::array<基础数据::稳定码,8> 二次键_{};
    std::array<基础数据::稳定码,10> 集合键_{};
    bool 同一成员服务(const 重构_存在类& 本体) const noexcept {return 成员服务_==&本体;}
    bool 是信息域(基础数据::稳定码 本) const noexcept {return 本==键_[11];}
    bool 是实例计数(基础数据::稳定码 名) const noexcept {return 名==键_[6];}
    基础数据::稳定码 引用域字段() const noexcept {return 键_[10];}
    // 闭包所有者交付形状与参数。字段、缺省及允许反向名称的位置由 FT 决定。
    template<class 交项,class 排除>
    void 签发结构类型(基础数据::稳定码 类型字段,const std::vector<std::int64_t>& 参数,
        bool 需求,bool 命名,交项&& 写,排除&& 缺) const {
        using namespace 基础数据;
        using 数=std::int64_t;
        写(类型字段,端点{键_[0]});
        const bool 引=参数.empty();
        auto 标量=[&](int j,数 x){写(键_[j],直接值{x});};
        标量(1,static_cast<数>(需求 ? 重构_特征材料::需求节点引用 : 引 ? 重构_特征材料::信息节点引用 : 重构_特征材料::I64标量));
        if(!引){标量(2,参数.at(0));标量(3,参数.at(1));}
        标量(4,static_cast<数>(需求 ? 重构_特征比较::需求身份精确 : 引 ? 重构_特征比较::信息引用身份精确 : 重构_特征比较::I64数值));
        标量(5,static_cast<数>(重构_特征聚合::不自动聚合));
        标量(6,0);
        for(int j:{2,3,8,9,10}){
            if((j<=3 && !引) || (j==10 && 引 && !需求) || (j==9 && 命名))continue;
            缺(键_[j]);
        }
        标量(7,static_cast<数>(重构_概念生命周期::活跃));
    }
    void 签发目标差值字段(std::array<std::vector<std::pair<基础数据::稳定码,基础数据::字段内容>>,2>& 表,
        基础数据::稳定码 类,基础数据::稳定码 规则,基础数据::稳定码 条件) const {
        using namespace 基础数据;
        using 数=std::int64_t;
        for(auto& 行:表){
            行.emplace_back(类,二次键_[0]);
            行.emplace_back(键_[6],直接值{数{0}});
            行.emplace_back(键_[7],直接值{static_cast<数>(重构_概念生命周期::活跃)});
        }
        表[0].emplace_back(二次键_[1],规则);
        表[0].emplace_back(二次键_[2],直接值{std::vector<数>{0,1,1,1,2,1}});
        表[1].emplace_back(二次键_[3],条件);
    }
    bool 取窗口类型(std::array<基础数据::稳定码,9>&,std::array<std::int64_t,9>*,
        std::array<基础数据::稳定码,9>*,基础数据::变化组&,重构_结构回执&) const;
    const 重构_存在类* 成员服务_{};
    重构_集合结果 取集合(基础数据::稳定码, const 重构_集合内容*, 基础数据::变化组*) const noexcept;
    bool 核集合史(重构_值史投影&, 基础数据::变化组&, 重构_结构回执&) const;
    friend class 重构_窗口消息类;
    friend class 重构_任务类;
    std::array<基础数据::稳定码,7> 消息键_{};
    重构_消息组结果 组合批(重构_消息变更,基础数据::稳定码,基础数据::端点,std::span<const 基础数据::本片位置>,基础数据::变化组&,bool) const noexcept;
    bool 核消息域(const 重构_值史投影&,基础数据::变化组&,重构_结构回执&) const;
    bool 收发准确域(基础数据::稳定码,基础数据::端点,基础数据::稳定码,基础数据::稳定码,
        基础数据::端点,std::int64_t,std::int64_t,std::span<const 基础数据::稳定码>,
        基础数据::端点&,基础数据::变化组&,重构_结构回执&) const;
    bool 扩消息域(const 重构_值史投影&,基础数据::稳定码,基础数据::端点,基础数据::变化组&,重构_结构回执&) const;
    bool 消息就绪_{};
    重构_消息快照结果 办消息快照(重构_非标量来源, 基础数据::稳定码, bool, bool, 基础数据::变化组*) const noexcept;
    // 仅外设在核完原 F 及同窗消息证据后使用。失败须放弃本组，禁止单独发表。
    重构_消息组结果 组合消息变更(重构_消息变更, 基础数据::稳定码 原值,
        基础数据::端点 消息, 基础数据::变化组&) const noexcept;
    bool 二次就绪_{};
    重构_二次结果 取二次定义(std::optional<重构_二次算法>,基础数据::稳定码,bool,
        基础数据::变化组* = nullptr) const noexcept;
    std::array<基础数据::稳定码,10> 声明键_{};
    std::array<基础数据::稳定码,6> 空间键_{};
    重构_结构子域结果 取结构子域(重构_概念身份,重构_概念身份,const 重构_三分量区间*,bool,
        基础数据::变化组* = nullptr,const 重构_非标量类型信息* = nullptr) const noexcept;
    重构_特征值类* 声明值_{};
    基础数据::稳定码 离散键_{};
    重构_计量结果 取计量(重构_计量出处, bool, 基础数据::变化组* = nullptr) const noexcept;
    重构_先天类别结果 取先天类别(重构_先天存在类目,bool,基础数据::变化组*) const noexcept;
    重构_计量结果 取计量定义(std::string_view,std::string_view,const char*,bool,基础数据::变化组*) const noexcept;
    重构_计量结果 取用名计量(std::string_view,std::string_view) const noexcept;
    重构_计量结果 取计量点(重构_概念身份,基础数据::变化组*) const noexcept;
    重构_颜色成员结果 取颜色成员域(重构_概念身份,重构_概念身份,const 重构_颜色准确值*,std::string_view,
        基础数据::变化组* = nullptr) const noexcept;
    重构_待完善结果 取待完善(基础数据::稳定码 来源, 基础数据::稳定码 点,
        const 重构_待完善声明*, 基础数据::变化组* 证 = nullptr) const noexcept;
    bool 核普通目标(基础数据::稳定码, bool&, 基础数据::变化组&, 重构_结构回执&,
        std::map<基础数据::稳定码,重构_非标量类型信息>* = nullptr,重构_名称投影* = nullptr) const;
    重构_非标量类型结果 按码取非标量(const 重构_概念身份&, 基础数据::变化组*) const noexcept;
    bool 参加计数(新_基础数据集&, const 重构_非标量类型信息&, 基础数据::变化组&, 重构_结构回执&) const;
    bool 参加解除反向(基础数据::稳定码,基础数据::稳定码,基础数据::稳定码&,
        基础数据::变化组&,重构_结构回执&) const;
    基础数据::读取项 名称范围(基础数据::稳定码 点) const {
        return 基础数据::读取项{基础数据::宿主字段项{点,键_[9]}};
    }
    bool 核名称反向(基础数据::稳定码,基础数据::稳定码,基础数据::变化组&,重构_结构回执&) const;
    void 参加反向(基础数据::稳定码, 基础数据::本片位置, 基础数据::变化组&) const;
public:
    重构_特征概念类(const 重构_特征概念类&) = delete;
    // 调用方持有同库值服务至全部声明读取结束。
    重构_结构回执 初始化声明(重构_特征值类&,重构_引导方式) noexcept;
    重构_结构回执 初始化消息快照(重构_引导方式) noexcept;
    重构_消息快照结果 建立或取得空消息快照(重构_非标量来源 类) const noexcept {
        return 办消息快照(类,{},true,true,nullptr);
    }
    重构_消息快照结果 定位空消息快照(重构_非标量来源 类) const noexcept {
        return 办消息快照(类,{},true,false,nullptr);
    }
    重构_消息快照结果 读取消息快照(重构_非标量来源 类, 基础数据::稳定码 点) const noexcept {
        return 办消息快照(类,点,false,false,nullptr);
    }
    重构_结构回执 初始化存在集合(const 重构_存在类&, 重构_引导方式) noexcept;
    重构_集合结果 保存存在集合(const 重构_集合内容& 内容) const noexcept {
        return 取集合({}, &内容, nullptr);
    }
    重构_集合结果 读取存在集合(基础数据::稳定码 点) const noexcept { return 取集合(点, nullptr, nullptr); }
    重构_集合比较结果 比较存在集合(基础数据::稳定码 快照, 基础数据::稳定码 参照) const noexcept;
    重构_二次结果 建立或取得存在集合判等() const noexcept {
        return 取二次定义(重构_二次算法::存在集合判等, {}, true);
    }
    重构_结构回执 初始化二次定义(重构_引导方式) noexcept;
    重构_二次结果 按码读取二次定义(重构_概念身份 点) const noexcept {
        return 取二次定义({},点.编码,false);
    }
    重构_二次结果 按算法读取二次定义(重构_二次算法 算法) const noexcept {
        return 取二次定义(算法,{},false);
    }
    重构_结构子域结果 建立或取得结构子域(重构_概念身份 父,const 重构_三分量区间& 域) noexcept {
        return 取结构子域(父,{},&域,true);
    }
    重构_结构子域结果 按域读取结构子域(重构_概念身份 父,const 重构_三分量区间& 域) const noexcept {
        return 取结构子域(父,{},&域,false);
    }
    重构_结构子域结果 按码读取结构子域(重构_概念身份 父,重构_概念身份 子) const noexcept {
        return 取结构子域(父,子,nullptr,false);
    }
    重构_颜色成员结果 按码读取颜色成员域(重构_概念身份 点) const noexcept {
        return 取颜色成员域(点,{},{},{});
    }
    重构_先天类别结果 建立或取得先天类别(重构_先天存在类目 类) noexcept { return 取先天类别(类,true,nullptr); }
    重构_先天类别结果 读取先天类别(重构_先天存在类目 类) const noexcept { return 取先天类别(类,false,nullptr); }
    重构_计量结果 按码读取计量(重构_概念身份 点) const noexcept { return 取计量点(点,nullptr); }
    重构_计量结果 建立或取得计量(重构_计量出处 据) noexcept { return 取计量(据,true); }
    重构_计量结果 读取计量(重构_计量出处 据) const noexcept { return 取计量(据,false); }
    重构_待完善结果 按来源读取待完善(基础数据::稳定码 据) const noexcept { return 取待完善(据,{},nullptr); }
    重构_待完善结果 按码读取待完善(重构_概念身份 点) const noexcept { return 取待完善({},点.编码,nullptr); }
    重构_特征概念类& operator=(const 重构_特征概念类&) = delete;
    重构_概念回执 初始化(重构_引导方式 方式) noexcept;
    重构_非标量类型结果 读取非标量类型(重构_非标量来源) const noexcept;
    重构_非标量类型结果 建立或取得非标量类型(重构_非标量来源) noexcept;
    重构_非标量类型结果 获取非标量类型(const 重构_概念身份&) const noexcept;
    重构_颜色结果 核颜色材料(const 重构_特征值类&, 重构_颜色材料身份) const noexcept;
    重构_颜色比较结果 比较颜色材料(const 重构_特征值类&, 重构_颜色材料身份, 重构_颜色材料身份) const noexcept;
    重构_颜色聚合结果 聚合颜色材料(const 重构_特征值类&, std::span<const 重构_颜色材料身份>) const noexcept;
    重构_文本单点结果 建立或取得文本单点(const 重构_特征值类&, 重构_概念身份 类型根,
        基础数据::稳定码 成员) const noexcept;
    重构_文本单点结果 按值读取文本单点(const 重构_特征值类&, 重构_概念身份 类型根,
        基础数据::稳定码 成员) const noexcept;
    重构_文本单点结果 按码读取文本单点(const 重构_特征值类&, 重构_概念身份 类型根,
        重构_概念身份 子域) const noexcept;
    重构_标量单点结果 建立或取得标量单点(重构_概念身份 类型根, std::int64_t 值) const noexcept;
    重构_标量单点结果 按值读取标量单点(重构_概念身份 类型根, std::int64_t 值) const noexcept;
    重构_标量单点结果 按码读取标量单点(重构_概念身份 类型根, 重构_概念身份 子域) const noexcept;
    重构_先天类型结果 读取先天类型(重构_治理类型来源 来源) const noexcept;
    重构_先天类型结果 获取先天类型(const 重构_概念身份& 身份) const noexcept;
    重构_先天类型结果 建立或取得先天类型(重构_治理类型来源 来源) noexcept;
};
} // namespace 海中鱼巣
