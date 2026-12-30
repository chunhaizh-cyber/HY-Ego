#pragma once

#include <map>
#include <cstdint>
#include <string_view>
#include <optional>
#include <memory>
#include <stop_token>
#include <chrono>

#include <span>
#include "参数限定.数据.h"
#include "新_本能函数集.h"
#include "进入场景.本能合同.h"
#include "本能字段询问.运行接口.h"
#include "本能词典.运行接口.h"
#include "本能词条归类.运行接口.h"

namespace 海中鱼巣 {
struct 新任务治理本能执行请求;
inline constexpr std::string_view 新本能函数登记名_计数="builtin.count.objects.v1";
class 接收需求认知服务;
class 新_方法类;
// 只借用普通应用的同一组所有者。没有当前题、来源材料、答案或调用位置。
struct 新本能计数环境 final {
    新_世界树类& 世界;
    新_方法类& 方法;
    新_任务类& 任务;
    const 接收需求认知服务& 认知;
    稳定编码 自我;
};
inline constexpr std::string_view 新本能函数登记名_读取文件="builtin.file.read.v1";
inline constexpr std::string_view 新本能函数登记名_按归类材料挂接词条 = "builtin.word.classification.apply.v1";
inline constexpr std::string_view 新本能函数登记名_语言片段分词 = "builtin.language.segment.v1";
inline constexpr std::string_view 新本能函数登记名_未登记片段建立或取得词条 = "builtin.language.word.admit.v1";
inline constexpr std::string_view 新本能函数登记名_查词典 = "builtin.dictionary.lookup.v1";
inline constexpr std::string_view 新本能函数登记名_通用询问 = "builtin.ask.v1";
inline constexpr std::string_view 新本能函数登记名_向交互窗口表达 = "builtin.expression.window.send.v1";
// 独立候选：关系概念+表达知识驱动的需求信息询问（t234u）；与 field.ask.v1 并存，非别名。
inline constexpr std::string_view 新本能函数登记名_获取交互者 =
    "builtin.interactor.acquire.v1";
// v5（5380 §3.4）：6参数，在当前交互场景中确认交互者为服务对象；v4 已删除（AGENTS §5）。
inline constexpr std::string_view 新本能函数登记名_获取服务对象 =
    "builtin.service_object.acquire.v5";
// v4内置监听、不以交互者为条件（INTERACT-SCENE-INSTINCT）；v3停用。
inline constexpr std::string_view 新本能函数登记名_旧五参数获取服务对象 =
    "builtin.service_object.acquire.v3";
// v3以自我的服务对象特征为结果，不改写交互者（R93）；v2停用。
inline constexpr std::string_view 新本能函数登记名_旧四参数获取服务对象 =
    "builtin.service_object.acquire.v2";
inline constexpr std::string_view 新本能函数登记名_获取服务对象新需求 =
    "builtin.service_object.demand.acquire_new.v1";
inline constexpr std::string_view 新本能函数登记名_补全指定需求 =
    "builtin.demand.complete.v1";
inline constexpr std::string_view 新本能函数登记名_获取服务对象需求节点 =
    "builtin.service_object.demand.acquire_node.v1";
inline constexpr std::string_view 新本能函数登记名_旧两参数获取服务对象 =
    "builtin.service_object.acquire.v1";
// 通用本能“进入场景”（6220 §2，R94/R95）。
inline constexpr std::string_view 新本能函数登记名_进入场景 =
    "builtin.self.enter_scene.v1";

enum class 新本能函数端口装配状态 : std::uint8_t {
    已装配 = 1,
    精确重复,
    入口拒绝,
    所有者冲突,
    内部错误,
    已关闭,
    已卸载,
    存在活动调用
};

enum class 新本能函数登记状态 : std::uint8_t {
    已登记 = 1,
    精确重复,
    未登记,
    入口拒绝,
    登记名冲突,
    资源失败,
    内部错误
};

enum class 新本能函数解析状态 : std::uint8_t {
    已解析 = 1,
    入口拒绝,
    未登记,
    内部错误
};

enum class 新本能函数可用状态 : std::uint8_t {
    可调用 = 1,
    入口拒绝,
    未登记,
    依赖未装配,
    内部错误
};

struct 新本能函数解析结果 final {
    新本能函数解析状态 状态 = 新本能函数解析状态::入口拒绝;
    新本能函数 函数 = nullptr;
};

// 有序角色取自本能自身声明，0 表示不要求此来源。只读提示不代替正式方法、配对及执行许可。
class 新_任务类;
struct 新任务执行信息;
struct 新学习激活读据;
class 新学习查找回执;
enum class 新信息引用范围形状 : std::uint8_t;
class 概念_特征类;
class 新_需求类;
struct 新需求信息;
struct 新词典学习发现结果;
struct 新任务本能正常处置;
struct 新任务本能续接定位;
struct 新任务本能推进结果;

enum class 新任务方法选择状态 : std::uint8_t;
struct 新本能交付事实 final {
    std::optional<稳定编码> 动作,状态,动态,采用;
    std::vector<稳定编码> 变化节点;
};
enum class 新语言范围特征种类 : std::uint8_t;
struct 新词典归类信息概念组;
class 概念_存在类;
// 仅在本次核验批中使用。声明限定的位置不得用任意候选填补。
struct 新本能限定材料 final {
    std::optional<稳定编码> 执行者;
    std::map<std::uint32_t,稳定编码> 位置;
    bool 限定全部存在{};
};
struct 新本能取材环境 final {
    const 新_任务类& 任务;
    const 新_需求类& 需求;
    const 新本能词典任务参数工厂* 查阅;
};
struct 新本能执行环境 final {
    新_任务类& 任务;
    新_需求类& 需求;
    新本能词典任务参数工厂* 查阅;
    新本能词条归类任务参数工厂* 归类;
};
// 借用同一个工作生命周期内的领域接口。任务与队列只传 T、X 和原方法编码。
struct 新本能续接合同 final {
    bool (*准备)(const 新本能执行环境&,const 新任务治理本能执行请求&,稳定编码,
        std::shared_ptr<const 方法参数场景>&,新任务本能正常处置&) = nullptr;
    新任务本能正常处置 (*返回)(const 新本能函数本次结果&) = nullptr;
    bool (*已收束)(const 新本能执行环境&,const 新任务执行信息&,bool,新任务本能正常处置&) = nullptr;
    新任务本能推进结果 (*推进)(const 新本能执行环境&,const 新任务本能续接定位&,const 新任务执行信息&) = nullptr;
    新本能交付事实 (*读回)(const 新_任务类&,稳定编码,稳定编码) = nullptr;
    friend bool operator==(const 新本能续接合同&,const 新本能续接合同&) = default;
};
// 本能处理一份有来源的范围，向所指定的无值工作特征交付首值。
// 位置只由被调实现声明，调用方不从相同的存在类型推断主体或范围。
struct 新范围作用角色 final {
    std::uint32_t 工作对象{},交付特征{},来源范围{},执行者{};
    // 只声明本能正式要求的适用边界，不证明本次实参已经满足。
    std::span<const 参数限定定义> (*必要约束)(std::size_t) = nullptr;
    friend bool operator==(const 新范围作用角色&,const 新范围作用角色&)=default;
};
struct 新本能筹办声明 final {
    bool 监听发现{},监听来话{};
    // 定向材料须从实际目标取得，不得提交无来源的默认模拟。
    std::optional<std::uint32_t> (*分界分支)(新语言范围特征种类) = nullptr;
    bool (*核归类参数)(const 新方法信息&,稳定编码,const 新词典归类信息概念组&) = nullptr;
    bool (*核读取参数)(const 新方法信息&,稳定编码) = nullptr;
    std::uint32_t 原需求{},发起者{},受询者{};
    std::uint32_t 场景{},参与特征{},对端{},交互特征{};
    std::optional<bool> (*核信息声明)(const 新方法信息&) = nullptr;
    bool (*核来源条件)(const 新方法条件结果信息&,const 概念_存在类&) = nullptr;
    bool (*核完善声明)(const 新方法信息&,const 新方法知识建立请求&) = nullptr;
    bool (*取限定材料)(const 新方法信息&,const 新需求信息&,const 新本能取材环境&,
        bool,新本能限定材料&) = nullptr;
    新任务方法选择状态 (*核间接结果)(const 新需求信息&,const 新_需求类&,const 概念_存在类&,
        const 概念_特征类&) = nullptr;
    std::optional<新信息引用范围形状> 正式输出范围;
    新词典学习发现结果 (*定向发现)(const 新_任务类&,稳定编码,稳定编码,const 新学习查找回执*,const 新方法信息*) = nullptr;
    新本能续接合同 续接;
    std::optional<新范围作用角色> 范围作用;
    bool 需定向输入() const noexcept { return 分界分支 || 核归类参数 || 核读取参数; }
    friend bool operator==(const 新本能筹办声明&,const 新本能筹办声明&) = default;
};

// 统一持有“稳定登记名 -> C++函数入口”注册表和不可替换的外设端口。
// 方法节点只保存登记名；函数地址和端口不写入基础数据集。
class 新_本能函数管理类 final {
public:
    static constexpr auto 计数入口=&新_本能函数集::计数;
    static constexpr auto 按归类材料挂接词条入口=&新_本能函数集::按归类材料挂接词条;
    static constexpr auto 查词典入口=&新_本能函数集::查词典;
    static constexpr auto 语言片段分词入口=&新_本能函数集::语言片段分词;
    static constexpr auto 未登记片段建立或取得词条入口=&新_本能函数集::未登记片段建立或取得词条;
    static constexpr auto 进入场景入口=&新_本能函数集::进入场景;
    static constexpr auto 服务对象入口=&新_本能函数集::获取服务对象;
    static constexpr auto 交互者入口=&新_本能函数集::获取交互者;
    static constexpr auto 窗口表达入口=&新_本能函数集::向交互窗口表达;
    static constexpr auto 询问入口=&新_本能函数集::通用询问;
    static constexpr auto 对象需求入口=&新_本能函数集::获取服务对象新需求;
    static constexpr auto 补全入口=&新_本能函数集::补全指定需求;
    static std::string_view 核补全绑定() noexcept;
    // 登记新_本能函数集提供的首批普通本能函数。重复调用不重复登记。
    static 新本能函数登记状态 初始化() noexcept;

    static 新本能函数端口装配状态 装配服务对象新需求端口(
        std::shared_ptr<新服务对象新需求本能端口>) noexcept;
    static 新本能函数端口装配状态 关闭服务对象新需求端口(
        新服务对象新需求本能端口&) noexcept;
    static 新本能函数端口装配状态 装配服务对象获取端口(
        std::shared_ptr<新服务对象获取本能端口>) noexcept;
    static 新本能函数端口装配状态 关闭服务对象获取端口(
        新服务对象获取本能端口&) noexcept;
    static 新本能函数端口装配状态 装配进入场景端口(
        std::shared_ptr<新进入场景本能端口>) noexcept;
    static 新本能函数端口装配状态 关闭进入场景端口(
        新进入场景本能端口&) noexcept;
    static 新本能函数端口装配状态 装配字段询问端口(std::shared_ptr<新字段询问登记端口>) noexcept;
    static 新本能函数端口装配状态 关闭字段询问端口(新字段询问登记端口&) noexcept;
    static 新本能函数端口装配状态 装配词条归类登记端口(std::shared_ptr<新词条归类登记端口>) noexcept;
    static 新本能函数端口装配状态 关闭词条归类登记端口(新词条归类登记端口&) noexcept;
    static 新本能函数端口装配状态 装配词典登记端口(std::shared_ptr<新词典登记端口>) noexcept;
    static 新本能函数端口装配状态 关闭词典登记端口(新词典登记端口&) noexcept;

    static 新本能函数端口装配状态 装配计数端口(const std::shared_ptr<新本能计数环境>&);
    static 新本能函数端口装配状态 装配语言分界端口(
        std::shared_ptr<新本能语言分界运行接口>) noexcept;
    static 新本能函数端口装配状态 关闭语言分界端口(新本能语言分界运行接口&) noexcept;

    // 线程池调用期的工程停止能力；不进入业务参数或条件结果知识。
    class 本能停止守卫 final {
    public:
        explicit 本能停止守卫(std::stop_token) noexcept;
        ~本能停止守卫();
        本能停止守卫(const 本能停止守卫&) = delete;
        本能停止守卫& operator=(const 本能停止守卫&) = delete;
    private:
        std::stop_token 原停止_;
    };
    static bool 本次停止可用() noexcept;
    static bool 本次停止已请求() noexcept;
    static void 等待本次停止(std::chrono::milliseconds);

    // X属于外层执行器；调用期绑定精确容器地址，不成为函数参数或世界事实。
    class 本能执行守卫 final {
    public:
        本能执行守卫(const 方法参数场景&, 稳定编码 执行实例节点,
            const 新任务治理本能执行请求* 方向请求=nullptr) noexcept;
        ~本能执行守卫();
        本能执行守卫(const 本能执行守卫&) = delete;
        本能执行守卫& operator=(const 本能执行守卫&) = delete;
    private:
        const 方法参数场景* 场景_;
    };
    static const 新任务治理本能执行请求* 读取方向询问请求(const 方法参数场景&,稳定编码 X) noexcept;
    static std::optional<稳定编码> 读取本次执行实例(const 方法参数场景&) noexcept;
    class 本能直接调用守卫 final {
    public:
        本能直接调用守卫(const 方法参数场景&, 稳定编码 调用身份) noexcept;
        ~本能直接调用守卫();
        本能直接调用守卫(const 本能直接调用守卫&) = delete;
        本能直接调用守卫& operator=(const 本能直接调用守卫&) = delete;
    private:
        const 方法参数场景* 场景_ = nullptr;
    };
    static std::optional<稳定编码> 读取本次直接调用(const 方法参数场景&) noexcept;
    // 仅为本次调用的一次入口工程守卫，不构成业务授权或动作完成事实。
    static void 标记本次动作入口(const 方法参数场景&) noexcept;

    static bool 核同目标提示(const 新任务执行信息&,const 新学习激活读据&,bool 父目标);
    static std::optional<bool> 本次来源无材料(const 新任务执行信息&) noexcept;
    static std::optional<新本能筹办声明> 按登记名读取筹办声明(std::string_view 登记名);
    static 新本能筹办声明 筹办声明(const 新方法信息&);

    // 同名同入口返回精确重复；同名不同入口拒绝，已登记入口不允许替换。
    static 新本能函数登记状态 登记(
        std::string_view 登记名,
        新本能函数 函数, 新本能筹办声明 声明 = {}) noexcept;

    static 新本能函数解析结果 解析(
        std::string_view 登记名) noexcept;

    // 只检查登记入口及其不可变宿主依赖，不执行现实动作。
    static 新本能函数可用状态 检查可用(
        std::string_view 登记名) noexcept;

    // 每次只调用一次已解析入口；不自动重试现实动作。
    static 新本能函数本次条件结果对 执行(
        std::string_view 登记名,
        const 方法参数场景& 参数场景) noexcept;

private:
    static std::shared_ptr<新本能计数环境> 租用计数端口();
    static std::shared_ptr<新本能语言分界运行接口> 租用语言分界端口() noexcept;
    static std::shared_ptr<新词典登记端口> 租用词典登记端口() noexcept;
    static std::shared_ptr<新词条归类登记端口> 租用词条归类登记端口() noexcept;
    static std::shared_ptr<新字段询问登记端口> 租用字段询问端口() noexcept;
    static std::shared_ptr<新服务对象获取本能端口> 租用服务对象获取端口() noexcept;
    static std::shared_ptr<新进入场景本能端口> 租用进入场景端口() noexcept;
    static std::shared_ptr<新服务对象新需求本能端口> 租用服务对象新需求端口() noexcept;

    friend class 新_本能函数集;
    friend class 新_方法类;
    friend class 新_任务类;
};

} // namespace 海中鱼巣
