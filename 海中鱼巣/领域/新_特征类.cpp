#include "新_特征类.h"
#include "新_特征值.恢复.h"
#include "恢复.服务对象所有者.h"
#include "../核心/基础数据集.持久运行包.h"
#include "概念_存在类.h"
#include "新_存在类.h"
#include "新_内部治理对象引用.h"
#include "../核心/容错检查.h"
#include "../核心/日志系统.h"

#include <algorithm>
#include <string_view>
#include <array>
#include <bit>
#include <limits>
#include <mutex>
#include <new>
#include <stdexcept>
#include <map>
#include <set>
#include <thread>
#include <tuple>

#ifdef HY_EGO_DEBUG_LOG_TASK_STATE_PREMISE
#include <sstream>
#endif

namespace 海中鱼巣 {

namespace {
bool 是具名信息对象范围(新信息引用范围形状 形状) noexcept {
    return 形状 == 新信息引用范围形状::词典材料身份
        || 形状 == 新信息引用范围形状::语言分界材料身份;
}
}

namespace 调试内部 {
namespace {
// 固定大小的本线程失败材料，不读取事实、不记录日志、不影响写入结果。
thread_local std::array<std::uint64_t, 3> 最近I64写入诊断{};
}
std::array<std::uint64_t, 3> 取回最近I64写入诊断() noexcept {
    return 最近I64写入诊断;
}
}

#ifdef HY_EGO_DEBUG_LOG_TASK_STATE_PREMISE
namespace 调试内部 {
namespace {
struct 特征附加预期差异值 final {
    稳定编码 F, 冲突节点;
    int 最后检查位置 = 0, 差异位置 = 0;
    bool 本次快照缺失 = false;
    std::array<bool, 4> 相等{};
    std::array<std::size_t, 8> 数量{};
    std::array<稳定编码, 6> 首异入向字段{};
    std::array<稳定编码, 6> 首异结构字段{};
};
thread_local 特征附加预期差异值 附加预期差异;
thread_local 稳定编码 当前准备诊断特征;
}
// 仅诊断构建的当前线程固定大小样本，不读owner、不写日志或业务状态。
void 清空特征附加预期诊断() noexcept { 附加预期差异 = {}; }
void 采样特征附加预期差异(const 基础联合节点快照& 今,
    const 基础联合节点快照& 外部, int 位置) noexcept {
    auto& 样本 = 附加预期差异;
    if (!有效(当前准备诊断特征) || 有效(样本.冲突节点)) return;
    样本.F = 当前准备诊断特征;
    样本.冲突节点 = 今.结构.节点.编码;
    样本.差异位置 = 位置;
    样本.相等 = {今.结构.节点 == 外部.结构.节点 && 今.结构.字段组 == 外部.结构.字段组,
        今.入向字段组 == 外部.入向字段组, 今.入向外部关系组 == 外部.入向外部关系组,
        今.出向外部关系组 == 外部.出向外部关系组};
    样本.数量 = {今.结构.字段组.size(), 外部.结构.字段组.size(),
        今.入向字段组.size(), 外部.入向字段组.size(),
        今.入向外部关系组.size(), 外部.入向外部关系组.size(),
        今.出向外部关系组.size(), 外部.出向外部关系组.size()};
    const auto 异 = std::mismatch(今.入向字段组.begin(), 今.入向字段组.end(),
        外部.入向字段组.begin(), 外部.入向字段组.end());
    if (异.first != 今.入向字段组.end()) {
        样本.首异入向字段[0] = 异.first->编码;
        样本.首异入向字段[1] = 异.first->所属节点;
        样本.首异入向字段[2] = 异.first->字段节点;
    }
    if (异.second != 外部.入向字段组.end()) {
        样本.首异入向字段[3] = 异.second->编码;
        样本.首异入向字段[4] = 异.second->所属节点;
        样本.首异入向字段[5] = 异.second->字段节点;
    }
    const auto 字段异 = std::mismatch(今.结构.字段组.begin(), 今.结构.字段组.end(),
        外部.结构.字段组.begin(), 外部.结构.字段组.end());
    if (字段异.first != 今.结构.字段组.end()) {
        样本.首异结构字段[0] = 字段异.first->编码;
        样本.首异结构字段[1] = 字段异.first->所属节点;
        样本.首异结构字段[2] = 字段异.first->字段节点;
    }
    if (字段异.second != 外部.结构.字段组.end()) {
        样本.首异结构字段[3] = 字段异.second->编码;
        样本.首异结构字段[4] = 字段异.second->所属节点;
        样本.首异结构字段[5] = 字段异.second->字段节点;
    }
}
std::wstring 取回特征附加预期诊断() {
    const auto 样本 = 附加预期差异;
    附加预期差异 = {};
    if (!有效(样本.冲突节点) && 样本.最后检查位置 == 0) return {};
    std::wostringstream 文本;
    文本 << L"；目标特征=" << 样本.F.值 << L"；冲突节点=" << 样本.冲突节点.值
        << L"；准备检查位置=" << 样本.最后检查位置 << L"；差异位置=" << 样本.差异位置
        << L"；本次快照缺失=" << 样本.本次快照缺失
        << L"；相等位(结构/入向字段/入向关系/出向关系)=";
    for (const auto 值 : 样本.相等) 文本 << 值 << L',';
    文本 << L"；数量(内部/外部)=";
    for (const auto 值 : 样本.数量) 文本 << 值 << L',';
    文本 << L"；首异入向字段(内部关系/宿主/键,外部关系/宿主/键)=";
    for (const auto 值 : 样本.首异入向字段) 文本 << 值.值 << L',';
    文本 << L"；首异结构字段(内部关系/宿主/键,外部关系/宿主/键)=";
    for (const auto 值 : 样本.首异结构字段) 文本 << 值.值 << L',';
    return 文本.str();
}
}
#endif

namespace 领域同步内部 {
// E/F/EC/FC互相核验：EC读取FC，FC的存在引用又读取EC及E。
// 同一结构调用闭包共用递归锁，避免分立锁产生EC→FC→EC或E/F→FC→E/F互等。
// 仅调整内部串行粒度，不向调用者泄露锁，也不取消原有一致性检查。
std::recursive_mutex 存在特征互斥;
}

namespace {

std::recursive_mutex& 新特征互斥 = 领域同步内部::存在特征互斥;
struct 普通存在引用完整读取前提变化 final {};
稳定编码 比较类型根(const 概念_特征类& 服务, 稳定编码 概念) noexcept {
    const auto 定位 = 服务.比较单特征概念(概念, 概念);
    return 定位.状态 == 特征概念规则状态::已完成 && 定位.特征类型根
        ? *定位.特征类型根 : 稳定编码{};
}
// 仅feature owner使用；凭据生命周期不跨线程、不向上层泄露锁。
std::map<稳定编码, const void*> 联合更新占用表;

[[noreturn]] void 特征联合更新故障(const wchar_t* 原因) noexcept {
    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__,
        L"顶层I64特征原子更新", 原因);
}

稳定编码 节点类型字段{};
稳定编码 特征节点类型{};
稳定编码 特征概念字段{};
稳定编码 值域节点类型{};
稳定编码 实例区间值字段{};
稳定编码 实例历史聚合值域字段{};
稳定编码 I64值域字段{};
稳定编码 全材料值域字段{};
稳定编码 非I64值域字段{};
稳定编码 结构化分量字段{};
稳定编码 结构化分量节点类型{};
稳定编码 分量顺序字段{};
稳定编码 分量角色字段{};
稳定编码 分量单位字段{};
稳定编码 分量I64值域字段{};
稳定编码 实例单位字段{};
稳定编码 当前值字段{};
稳定编码 历史值字段{};
稳定编码 标准值字段{};
稳定编码 历史值命中记录字段{};
稳定编码 历史值命中记录节点类型{};
稳定编码 历史值记录准确值字段{};
稳定编码 历史值记录命中次数字段{};
稳定编码 历史值记录所属特征字段{};
稳定编码 归组子特征标记字段{};
稳定编码 正式I64类型登记{}, 温度规格登记字段{}, 正式I64类型节点类型{};
稳定编码 正式I64规格节点类型{}, 规范来源引用字段{}, 规范条款字段{}, 规范比较字段{};
稳定编码 正式指代类型登记{}, 指代类型登记字段{}, 正式指代类型节点类型{}, 指代内容范围字段{};
稳定编码 场景方向持有字段{}, 方向主体字段{}, 方向参照字段{}, 方向当前采用字段{};
稳定编码 方向采用节点类型{}, 方向采用特征字段{}, 方向原消息字段{};
稳定编码 方向原解释字段{}, 方向构式字段{}, 方向句范围字段{};
struct 特征结构自键位置 final {
    std::string_view 标记;
    稳定编码* 节点;
};

// 字面结构身份不随代码标识符改名而改变。
constexpr std::array<特征结构自键位置, 46> 特征结构自键组{{
    {"HY-Ego/1130/节点类型字段/v1", &节点类型字段},
    {"HY-Ego/1130/特征节点类型/v1", &特征节点类型},
    {"HY-Ego/1130/特征概念字段/v1", &特征概念字段},
    {"HY-Ego/1130/值域节点类型/v1", &值域节点类型},
    {"HY-Ego/1130/实例区间值字段/v1", &实例区间值字段},
    {"HY-Ego/1130/实例历史聚合值域字段/v1", &实例历史聚合值域字段},
    {"HY-Ego/1130/I64值域字段/v1", &I64值域字段},
    {"HY-Ego/1130/全材料值域字段/v1", &全材料值域字段},
    {"HY-Ego/1130/非I64值域字段/v1", &非I64值域字段},
    {"HY-Ego/1130/结构化分量字段/v1", &结构化分量字段},
    {"HY-Ego/1130/结构化分量节点类型/v1", &结构化分量节点类型},
    {"HY-Ego/1130/分量顺序字段/v1", &分量顺序字段},
    {"HY-Ego/1130/分量角色字段/v1", &分量角色字段},
    {"HY-Ego/1130/分量单位字段/v1", &分量单位字段},
    {"HY-Ego/1130/分量I64值域字段/v1", &分量I64值域字段},
    {"HY-Ego/1130/实例单位字段/v1", &实例单位字段},
    {"HY-Ego/1130/当前值字段/v1", &当前值字段},
    {"HY-Ego/1130/历史值字段/v1", &历史值字段},
    {"HY-Ego/1130/标准值字段/v1", &标准值字段},
    {"HY-Ego/1130/历史值命中记录字段/v1", &历史值命中记录字段},
    {"HY-Ego/1130/历史值命中记录节点类型/v1", &历史值命中记录节点类型},
    {"HY-Ego/1130/历史值记录准确值字段/v1", &历史值记录准确值字段},
    {"HY-Ego/1130/历史值记录命中次数字段/v1", &历史值记录命中次数字段},
    {"HY-Ego/1130/历史值记录所属特征字段/v1", &历史值记录所属特征字段},
    {"HY-Ego/1130/归组子特征标记字段/v1", &归组子特征标记字段},
    {"HY-Ego/1130/正式I64类型登记/v1", &正式I64类型登记},
    {"HY-Ego/1130/温度规格登记字段/v1", &温度规格登记字段},
    {"HY-Ego/1130/正式I64类型节点类型/v1", &正式I64类型节点类型},
    {"HY-Ego/1130/正式I64规格节点类型/v1", &正式I64规格节点类型},
    {"HY-Ego/1130/规范来源引用字段/v1", &规范来源引用字段},
    {"HY-Ego/1130/规范条款字段/v1", &规范条款字段},
    {"HY-Ego/1130/规范比较字段/v1", &规范比较字段},
    {"HY-Ego/1130/正式指代类型登记/v1", &正式指代类型登记},
    {"HY-Ego/1130/指代类型登记字段/v1", &指代类型登记字段},
    {"HY-Ego/1130/正式指代类型节点类型/v1", &正式指代类型节点类型},
    {"HY-Ego/1130/指代内容范围字段/v1", &指代内容范围字段},
    {"HY-Ego/1130/场景方向持有字段/v1", &场景方向持有字段},
    {"HY-Ego/1130/方向主体字段/v1", &方向主体字段},
    {"HY-Ego/1130/方向参照字段/v1", &方向参照字段},
    {"HY-Ego/1130/方向当前采用字段/v1", &方向当前采用字段},
    {"HY-Ego/1130/方向采用节点类型/v1", &方向采用节点类型},
    {"HY-Ego/1130/方向采用特征字段/v1", &方向采用特征字段},
    {"HY-Ego/1130/方向原消息字段/v1", &方向原消息字段},
    {"HY-Ego/1130/方向原解释字段/v1", &方向原解释字段},
    {"HY-Ego/1130/方向构式字段/v1", &方向构式字段},
    {"HY-Ego/1130/方向句范围字段/v1", &方向句范围字段},
}};
bool 特征结构已发表 = false;
const 新_特征类* 特征恢复所有者 = nullptr;

void 清除特征恢复绑定() noexcept {
    for (const auto& 项 : 特征结构自键组) *项.节点 = {};
    特征结构已发表 = false;
    特征恢复所有者 = nullptr;
}

基础结构操作状态 发表特征结构自键() {
    std::array<基础自键定义, 特征结构自键组.size()> 定义{};
    for (std::size_t i = 0; i < 定义.size(); ++i)
        定义[i] = {特征结构自键组[i].标记, *特征结构自键组[i].节点};
    return 发表基础结构自键(全局基础数据集, 定义);
}

稳定编码 查找恢复特征结构键(const 基础结构自键读回& 读回, const 稳定编码* 位置) {
    const auto 项 = std::ranges::find(特征结构自键组, 位置, &特征结构自键位置::节点);
    return 项 == 特征结构自键组.end()
        ? 稳定编码{} : 读回.节点组[static_cast<std::size_t>(项 - 特征结构自键组.begin())];
}


constexpr char 指代关系规范条款[] = "7233 §4 / 7160 §5.6";
constexpr char 首版温度规范条款[] = "用户裁决：首版温度定义";

bool 节点仍存在(稳定编码 节点) noexcept {
    return 有效(节点) && 全局基础数据集.查询节点(节点).has_value();
}

bool 结构已初始化() noexcept {
    return 特征结构已发表
        && std::ranges::all_of(特征结构自键组, [](const auto& 项) { return 有效(*项.节点); });
}

bool 结构仍存在() noexcept {
    return 结构已初始化()
        && std::ranges::all_of(特征结构自键组, [](const auto& 项) { return 节点仍存在(*项.节点); });
}

std::optional<稳定编码> 读取唯一节点字段(
    稳定编码 节点, 稳定编码 字段, const 基础数据集& 数据 = 全局基础数据集) {
    const auto 字段组 = 数据.查询字段(节点, 字段);
    if (字段组.size() != 1) return std::nullopt;
    const auto* 目标 = std::get_if<稳定编码>(&字段组.front().内容);
    return 目标 ? std::optional<稳定编码>{*目标} : std::nullopt;
}

std::optional<新特征准确值> 解码准确值(const 基础字段关系& 字段) {
    if (const auto* 目标 = std::get_if<稳定编码>(&字段.内容)) {
        return 新特征准确值{*目标};
    }
    const auto* 值 = std::get_if<基础值>(&字段.内容);
    if (!值) return std::nullopt;
    const auto* I64 = std::get_if<std::int64_t>(&值->材料);
    return I64 ? std::optional<新特征准确值>{新特征准确值{*I64}}
        : std::nullopt;
}

稳定编码 写入准确值字段(
    稳定编码 节点, 稳定编码 字段, const 新特征准确值& 值) noexcept {
    if (const auto* I64 = std::get_if<std::int64_t>(&值)) {
        return 全局基础数据集.添加字段值(
            节点, 字段, 基础值{基础原始值{*I64}});
    }
    const auto* 值节点 = std::get_if<稳定编码>(&值);
    return 值节点
        ? 全局基础数据集.添加字段节点(节点, 字段, *值节点)
        : 稳定编码{};
}

bool 修改准确值字段(
    稳定编码 字段关系, const 新特征准确值& 值) noexcept {
    if (const auto* I64 = std::get_if<std::int64_t>(&值)) {
        return 全局基础数据集.修改字段值(
            字段关系, 基础值{基础原始值{*I64}});
    }
    const auto* 值节点 = std::get_if<稳定编码>(&值);
    return 值节点 && 全局基础数据集.修改字段节点(字段关系, *值节点);
}

std::optional<std::int64_t> 读取唯一I64字段(
    稳定编码 节点, 稳定编码 字段) {
    const auto 字段组 = 全局基础数据集.查询字段(节点, 字段);
    if (字段组.size() != 1) return std::nullopt;
    const auto* 值 = std::get_if<基础值>(&字段组.front().内容);
    const auto* I64 = 值 ? std::get_if<std::int64_t>(&值->材料) : nullptr;
    return I64 ? std::optional<std::int64_t>{*I64} : std::nullopt;
}

struct 历史值命中物理记录 final {
    稳定编码 记录节点;
    稳定编码 所属特征;
    稳定编码 持有字段关系;
    稳定编码 命中次数字段关系;
    新特征准确值 值;
    std::int64_t 命中次数 = 0;
};

std::optional<历史值命中物理记录> 解码历史值命中记录(
    const 基础字段关系& 持有, const 基础节点结构& 记录) {
    const 基础字段关系* 类型 = nullptr;
    const 基础字段关系* 所属 = nullptr;
    const 基础字段关系* 值字段 = nullptr;
    const 基础字段关系* 次数字段 = nullptr;
    for (const auto& 字段 : 记录.字段组) {
        const 基础字段关系** 位置 = nullptr;
        if (字段.字段节点 == 节点类型字段) 位置 = &类型;
        else if (字段.字段节点 == 历史值记录所属特征字段) 位置 = &所属;
        else if (字段.字段节点 == 历史值记录准确值字段) 位置 = &值字段;
        else if (字段.字段节点 == 历史值记录命中次数字段) 位置 = &次数字段;
        if (!位置) continue;
        if (*位置) return {};
        *位置 = &字段;
    }
    if (!类型 || 类型->内容 != 基础字段内容{历史值命中记录节点类型}
        || !所属 || !值字段 || !次数字段
        || 持有.内容 != 基础字段内容{记录.节点.编码}) return {};
    const auto* 所属特征 = std::get_if<稳定编码>(&所属->内容);
    const auto 值 = 解码准确值(*值字段);
    const auto 次数值 = 解码准确值(*次数字段);
    const auto* 次数 = 次数值 ? std::get_if<std::int64_t>(&*次数值) : nullptr;
    if (!所属特征 || !值 || !次数 || *次数 <= 0) return {};
    return 历史值命中物理记录{记录.节点.编码, *所属特征, 持有.编码, 次数字段->编码, *值, *次数};
}

std::optional<std::vector<历史值命中物理记录>> 读取历史值命中记录(
    稳定编码 特征节点) {
    std::vector<历史值命中物理记录> 结果;
    for (const auto& 持有关系 : 全局基础数据集.查询字段(
        特征节点, 历史值命中记录字段)) {
        const auto* 记录节点 = std::get_if<稳定编码>(&持有关系.内容);
        if (!记录节点) return std::nullopt;
        const auto 读取 = 全局基础数据集.查询完整节点结构(*记录节点);
        if (读取.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
        if (读取.状态 != 基础结构操作状态::已完成 || !读取.结构) return std::nullopt;
        const auto 记录 = 解码历史值命中记录(持有关系, *读取.结构);
        if (!记录) return std::nullopt;
        if (记录->所属特征 != 特征节点) {
            const auto 父关系 = 全局基础数据集.查询目标关系(
                特征节点, 基础外部关系类型::父子);
            const auto 标记 = 读取唯一I64字段(
                特征节点, 归组子特征标记字段);
            if (父关系.size() != 1
                || 父关系.front().源节点 != 记录->所属特征
                || !标记 || *标记 != 1) {
                return std::nullopt;
            }
        }
        结果.push_back(*记录);
    }
    return 结果;
}

std::optional<历史值命中物理记录> 建立历史值命中记录(
    稳定编码 特征节点, const 新特征准确值& 值,
    std::int64_t 初始命中次数 = 1) noexcept {
    if (初始命中次数 <= 0) return std::nullopt;
    const auto 记录节点 = 全局基础数据集.新建节点();
    if (!有效(记录节点)) return std::nullopt;
    std::vector<稳定编码> 已写字段;
    const auto 类型关系 = 全局基础数据集.添加字段节点(
        记录节点, 节点类型字段, 历史值命中记录节点类型);
    if (有效(类型关系)) 已写字段.push_back(类型关系);
    const auto 值关系 = 有效(类型关系)
        ? 写入准确值字段(记录节点, 历史值记录准确值字段, 值)
        : 稳定编码{};
    if (有效(值关系)) 已写字段.push_back(值关系);
    const auto 所属关系 = 有效(值关系)
        ? 全局基础数据集.添加字段节点(
            记录节点, 历史值记录所属特征字段, 特征节点)
        : 稳定编码{};
    if (有效(所属关系)) 已写字段.push_back(所属关系);
    const auto 次数关系 = 有效(所属关系)
        ? 全局基础数据集.添加字段值(
            记录节点, 历史值记录命中次数字段,
            基础值{基础原始值{初始命中次数}})
        : 稳定编码{};
    if (有效(次数关系)) 已写字段.push_back(次数关系);
    const auto 持有关系 = 有效(次数关系)
        ? 全局基础数据集.添加字段节点(
            特征节点, 历史值命中记录字段, 记录节点)
        : 稳定编码{};
    if (有效(持有关系)) {
        return 历史值命中物理记录{
            记录节点, 特征节点, 持有关系, 次数关系,
            值, 初始命中次数};
    }
    for (auto 位置 = 已写字段.rbegin(); 位置 != 已写字段.rend(); ++位置) {
        (void)全局基础数据集.删除字段(*位置);
    }
    (void)全局基础数据集.删除节点(记录节点);
    return std::nullopt;
}

void 删除历史值命中记录(const 历史值命中物理记录& 记录) noexcept {
    (void)全局基础数据集.删除字段(记录.持有字段关系);
    for (const auto 字段 : std::array{
        节点类型字段, 历史值记录准确值字段,
        历史值记录命中次数字段, 历史值记录所属特征字段}) {
        for (const auto& 关系 : 全局基础数据集.查询字段(记录.记录节点, 字段)) {
            (void)全局基础数据集.删除字段(关系.编码);
        }
    }
    (void)全局基础数据集.删除节点(记录.记录节点);
}

bool 是服务权限普通写入(const 概念_特征类& 服务, const 特征概念信息& 定义) noexcept {
    if (定义.材料类型 != 特征概念材料物理类型::U64数组) return false;
    const auto 槽 = 服务.读取当前先天特征类型槽(先天特征类型槽::服务权限);
    if (槽.状态 == 特征概念规则状态::前提已变化 || 槽.状态 == 特征概念规则状态::资源失败)
        return true;
    if (!槽.类型根) return false;
    const auto 根 = 服务.比较单特征概念(定义.节点, 定义.节点);
    return !根.特征类型根 || 根.特征类型根 == 槽.类型根;
}

bool 是本叶禁止实例写入的引用类型(const 特征概念信息& 定义) noexcept {
    return 定义.材料类型 == 特征概念材料物理类型::信息节点引用;
}

bool 是正式概念引用形状(const 特征概念信息& 定义) noexcept {
    const auto* 域 = std::get_if<特征概念信息引用值域>(&定义.值域);
    return 定义.材料类型 == 特征概念材料物理类型::信息节点引用
        && 域 && 域->语义 == 信息引用语义::概念定义
        && 定义.比较规则 == 特征概念比较规则::信息引用身份精确
        && 定义.聚合规则 == 特征概念聚合规则::不自动聚合 && !定义.单位;
}

bool 是信息存在引用形状(const 特征概念信息& 定义) noexcept {
    const auto* 域 = std::get_if<特征概念信息引用值域>(&定义.值域);
    return 定义.材料类型 == 特征概念材料物理类型::信息节点引用
        && 域 && 域->语义 == 信息引用语义::信息对象
        && 定义.比较规则 == 特征概念比较规则::信息引用身份精确
        && 定义.聚合规则 == 特征概念聚合规则::不自动聚合 && !定义.单位;
}

// 本叶仅建立未知值的信息引用实例；不得把尚未支持的值材料读成合法空值。
void 核验空信息引用实例(稳定编码 特征节点, const 特征概念信息& 定义) {
    if (定义.材料类型 != 特征概念材料物理类型::信息节点引用) return;
    const auto 完整 = 全局基础数据集.查询节点组完整结构({特征节点});
    if (完整.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (完整.状态 != 基础结构操作状态::已完成 || 完整.节点组.size() != 1
        || !完整.节点组.front().快照)
        特征联合更新故障(L"空信息引用实例不能完整读回");
    const auto& 快照 = *完整.节点组.front().快照;
    if (完整.节点组.front().查询节点 != 特征节点 || 快照.结构.节点.编码 != 特征节点)
        特征联合更新故障(L"空信息引用实例读回身份不符");
    std::size_t 类型数 = 0, 概念数 = 0, 单位数 = 0;
    for (const auto& 字段 : 快照.结构.字段组) {
        const auto* 引用 = std::get_if<稳定编码>(&字段.内容);
        if (字段.字段节点 == 节点类型字段) {
            ++类型数;
            if (!引用 || *引用 != 特征节点类型) 特征联合更新故障(L"空信息引用实例类型声明损坏");
        } else if (字段.字段节点 == 特征概念字段) {
            ++概念数;
            if (!引用 || *引用 != 定义.节点) 特征联合更新故障(L"空信息引用实例概念声明损坏");
        } else if (字段.字段节点 == 实例单位字段) {
            ++单位数;
            if (!引用 || !定义.单位 || *引用 != *定义.单位)
                特征联合更新故障(L"空信息引用实例单位与模板不符");
        }
        for (const auto 值字段 : {当前值字段, 标准值字段, 历史值字段,
                历史值命中记录字段, 实例区间值字段, 实例历史聚合值域字段,
                归组子特征标记字段})
            if (字段.字段节点 == 值字段)
                特征联合更新故障(L"信息引用实例含尚未支持的非空值材料");
    }
    if (类型数 != 1 || 概念数 != 1 || 单位数 != (定义.单位 ? 1u : 0u))
        特征联合更新故障(L"空信息引用实例声明基数与模板不符");
    for (const auto& 关系 : 快照.入向外部关系组)
        if (关系.类型 == 基础外部关系类型::父子)
            特征联合更新故障(L"空信息引用实例不能是归组子特征");
    for (const auto& 关系 : 快照.出向外部关系组)
        if (关系.类型 == 基础外部关系类型::父子)
            特征联合更新故障(L"空信息引用实例不能含归组子特征");
}

std::optional<材料物理类型> 转换特征值材料类型(
    特征概念材料物理类型 类型) noexcept {
    switch (类型) {
    case 特征概念材料物理类型::U64数组:
        return 材料物理类型::U64数组;
    case 特征概念材料物理类型::I64数组:
        return 材料物理类型::I64数组;
    case 特征概念材料物理类型::UTF8字符串:
        return 材料物理类型::UTF8字符串;
    case 特征概念材料物理类型::二维二值格:
        return 材料物理类型::二维二值格;
    case 特征概念材料物理类型::三维二值格:
        return 材料物理类型::三维二值格;
    case 特征概念材料物理类型::I64标量:
    case 特征概念材料物理类型::存在节点引用:
    case 特征概念材料物理类型::需求节点引用:
    case 特征概念材料物理类型::信息节点引用:
        return std::nullopt;
    }
    return std::nullopt;
}

bool 准确值命中值域(
    特征概念材料物理类型 材料类型,
    const 特征概念值域& 值域,
    const 新特征准确值& 值,
    const 新_特征值类& 特征值服务) noexcept {
    const auto I64命中值域 = [](const std::vector<特征概念I64闭区间>& 值域,
                                std::int64_t I64) {
        return std::any_of(值域.begin(), 值域.end(),
            [I64](const auto& 区间) {
                return 区间.下界 <= I64 && I64 <= 区间.上界;
            });
    };
    if (材料类型 == 特征概念材料物理类型::I64标量) {
        const auto* I64 = std::get_if<std::int64_t>(&值);
        const auto* I64域 =
            std::get_if<std::vector<特征概念I64闭区间>>(&值域);
        return I64 && I64域 && I64命中值域(*I64域, *I64);
    }
    const auto 期望类型 = 转换特征值材料类型(材料类型);
    const auto* 值节点 = std::get_if<稳定编码>(&值);
    if (!期望类型 || !值节点 || !有效(*值节点)) return false;
    const auto 信息 = 特征值服务.获取特征值(*值节点);
    if (!信息 || 信息->物理类型 != *期望类型) return false;
    if (std::holds_alternative<特征概念全材料值域>(值域)) return true;
    if (const auto* 节点组 = std::get_if<std::vector<稳定编码>>(&值域)) {
        return std::binary_search(节点组->begin(), 节点组->end(), *值节点);
    }
    const auto* 结构化 = std::get_if<特征概念结构化I64值域>(&值域);
    const auto* I64组 = std::get_if<std::vector<std::int64_t>>(&信息->材料);
    if (!结构化 || !I64组 || I64组->size() != 结构化->分量.size()) {
        return false;
    }
    for (std::size_t i = 0; i < I64组->size(); ++i) {
        if (!I64命中值域(结构化->分量[i].值域, (*I64组)[i])) return false;
    }
    return true;
}

bool 准确值材料类型相容(
    特征概念材料物理类型 材料类型,
    const 新特征准确值& 值,
    const 新_特征值类& 特征值服务) noexcept {
    if (材料类型 == 特征概念材料物理类型::I64标量) {
        return std::holds_alternative<std::int64_t>(值);
    }
    const auto 期望类型 = 转换特征值材料类型(材料类型);
    const auto* 值节点 = std::get_if<稳定编码>(&值);
    if (!期望类型 || !值节点 || !有效(*值节点)) return false;
    const auto 信息 = 特征值服务.获取特征值(*值节点);
    return 信息 && 信息->物理类型 == *期望类型;
}

bool 准确值与概念相容(
    const 特征概念信息& 概念,
    const 新特征准确值& 值,
    const 新_特征值类& 特征值服务,
    const 特征存在引用读取接口* 存在读取接口,
    const 特征需求成员读取接口* 需求读取接口,
    特征概念规则状态* 需求状态 = nullptr) noexcept {
    if (是本叶禁止实例写入的引用类型(概念)) {
        if (需求状态) *需求状态 = 特征概念规则状态::材料类型不相容;
        return false;
    }
    if (概念.材料类型 == 特征概念材料物理类型::需求节点引用) {
        const auto* d = std::get_if<稳定编码>(&值);
        if (需求状态) *需求状态 = !需求读取接口 ? 特征概念规则状态::读取接口未装配
            : 特征概念规则状态::材料类型不相容;
        if (!d || !需求读取接口) return false;
        const auto r = 需求读取接口->读取需求节点引用身份(*d);
        if (需求状态) *需求状态 = r.状态;
        if (r.状态 == 特征概念规则状态::内部不一致
            || (!需求状态 && (r.状态 == 特征概念规则状态::资源失败
                || r.状态 == 特征概念规则状态::前提已变化)))
            特征联合更新故障(L"需求引用身份读取发生工程故障，不能折叠为类型不相容");
        if (r.状态 == 特征概念规则状态::已完成
            && (!r.身份 || r.身份->需求节点 != *d || r.身份保护.empty()))
            特征联合更新故障(L"需求引用身份读取成功回执结构损坏");
        return r.状态 == 特征概念规则状态::已完成;
    }
    if (概念.材料类型 != 特征概念材料物理类型::存在节点引用) {
        return 准确值材料类型相容(概念.材料类型, 值, 特征值服务);
    }
    const auto* 存在节点 = std::get_if<稳定编码>(&值);
    const auto* 引用域 =
        std::get_if<特征概念存在引用值域>(&概念.值域);
    return 存在读取接口 && 存在节点 && 引用域
        && 存在读取接口->存在节点属于概念(
            *存在节点, 引用域->存在概念节点);
}

std::vector<std::int64_t> 展平I64值域(
    const std::vector<特征概念I64闭区间>& 区间组) {
    std::vector<std::int64_t> 结果;
    结果.reserve(区间组.size() * 2);
    for (const auto& 区间 : 区间组) {
        结果.push_back(区间.下界);
        结果.push_back(区间.上界);
    }
    return 结果;
}

bool 写入值域内容(
    稳定编码 值域节点,
    const 特征概念值域& 值域,
    std::vector<稳定编码>& 已写字段,
    std::vector<稳定编码>& 已建分量节点) {
    if (const auto* I64域 =
        std::get_if<std::vector<特征概念I64闭区间>>(&值域)) {
        const auto 关系 = 全局基础数据集.添加字段值(
            值域节点, I64值域字段,
            基础值{基础原始值{展平I64值域(*I64域)}});
        if (有效(关系)) 已写字段.push_back(关系);
        return 有效(关系);
    }
    if (std::holds_alternative<特征概念全材料值域>(值域)) {
        const auto 关系 = 全局基础数据集.添加字段值(
            值域节点, 全材料值域字段,
            基础值{基础原始值{std::int64_t{1}}});
        if (有效(关系)) 已写字段.push_back(关系);
        return 有效(关系);
    }
    if (const auto* 节点组 = std::get_if<std::vector<稳定编码>>(&值域)) {
        for (const auto 值节点 : *节点组) {
            const auto 关系 = 全局基础数据集.添加字段节点(
                值域节点, 非I64值域字段, 值节点);
            if (!有效(关系)) return false;
            已写字段.push_back(关系);
        }
        return true;
    }
    // 本地实例区间存储尚不承载存在引用域/任务集合约束域，不能当作结构化I64写入。
    const auto* 结构化指针 = std::get_if<特征概念结构化I64值域>(&值域);
    if (!结构化指针) return false;
    const auto& 结构化 = *结构化指针;
    for (std::size_t 顺序 = 0; 顺序 < 结构化.分量.size(); ++顺序) {
        const auto& 分量 = 结构化.分量[顺序];
        if (!节点仍存在(分量.角色)
            || (分量.单位 && !节点仍存在(*分量.单位))
            || 顺序 > static_cast<std::size_t>(
                (std::numeric_limits<std::int64_t>::max)())) {
            return false;
        }
        const auto 分量节点 = 全局基础数据集.新建节点();
        if (!有效(分量节点)) return false;
        已建分量节点.push_back(分量节点);
        const auto 写分量节点字段 = [&](稳定编码 字段, 稳定编码 目标) {
            const auto 关系 = 全局基础数据集.添加字段节点(
                分量节点, 字段, 目标);
            if (有效(关系)) 已写字段.push_back(关系);
            return 有效(关系);
        };
        const auto 类型关系 = 全局基础数据集.添加字段节点(
            分量节点, 节点类型字段, 结构化分量节点类型);
        if (有效(类型关系)) 已写字段.push_back(类型关系);
        const auto 顺序关系 = 有效(类型关系)
            ? 全局基础数据集.添加字段值(
                分量节点, 分量顺序字段,
                基础值{基础原始值{static_cast<std::int64_t>(顺序)}})
            : 稳定编码{};
        if (有效(顺序关系)) 已写字段.push_back(顺序关系);
        const auto 角色关系 = 有效(顺序关系)
            ? 写分量节点字段(分量角色字段, 分量.角色)
            : false;
        const auto 值域关系 = 角色关系
            ? 全局基础数据集.添加字段值(
                分量节点, 分量I64值域字段,
                基础值{基础原始值{展平I64值域(分量.值域)}})
            : 稳定编码{};
        if (有效(值域关系)) 已写字段.push_back(值域关系);
        bool 完成 = 有效(值域关系);
        if (完成 && 分量.单位) {
            完成 = 写分量节点字段(分量单位字段, *分量.单位);
        }
        if (完成) {
            const auto 分量关系 = 全局基础数据集.添加字段节点(
                值域节点, 结构化分量字段, 分量节点);
            if (有效(分量关系)) 已写字段.push_back(分量关系);
            完成 = 有效(分量关系);
        }
        if (!完成) return false;
    }
    return !结构化.分量.empty();
}

std::optional<特征概念值域> 读取值域节点(
    稳定编码 值域节点,
    特征概念材料物理类型 材料类型, const 基础数据集& 数据 = 全局基础数据集) {
    const auto 类型 = 读取唯一节点字段(值域节点, 节点类型字段, 数据);
    if (!类型 || *类型 != 值域节点类型) return std::nullopt;
    const auto I64字段组 = 数据.查询字段(
        值域节点, I64值域字段);
    const auto 全材料字段组 = 数据.查询字段(
        值域节点, 全材料值域字段);
    const auto 非I64字段组 = 数据.查询字段(
        值域节点, 非I64值域字段);
    const auto 结构分量组 = 数据.查询字段(
        值域节点, 结构化分量字段);
    const auto 表示数量 = static_cast<int>(!I64字段组.empty())
        + static_cast<int>(!全材料字段组.empty())
        + static_cast<int>(!非I64字段组.empty())
        + static_cast<int>(!结构分量组.empty());
    if (表示数量 != 1) return std::nullopt;

    if (!I64字段组.empty()) {
        if (材料类型 != 特征概念材料物理类型::I64标量
            || I64字段组.size() != 1) return std::nullopt;
        const auto* 值 = std::get_if<基础值>(&I64字段组.front().内容);
        if (!值) return std::nullopt;
        const auto* 展平 = std::get_if<std::vector<std::int64_t>>(&值->材料);
        if (!展平 || 展平->empty() || 展平->size() % 2 != 0) return std::nullopt;
        std::vector<特征概念I64闭区间> 区间组;
        for (std::size_t i = 0; i < 展平->size(); i += 2) {
            if ((*展平)[i] > (*展平)[i + 1]) return std::nullopt;
            区间组.push_back({(*展平)[i], (*展平)[i + 1]});
        }
        return 特征概念值域{std::move(区间组)};
    }
    if (!全材料字段组.empty()) {
        if (材料类型 == 特征概念材料物理类型::I64标量
            || 全材料字段组.size() != 1) return std::nullopt;
        const auto* 值 = std::get_if<基础值>(&全材料字段组.front().内容);
        const auto* 标记 = 值 ? std::get_if<std::int64_t>(&值->材料) : nullptr;
        return 标记 && *标记 == 1
            ? std::optional<特征概念值域>{特征概念全材料值域{}}
            : std::nullopt;
    }
    if (!非I64字段组.empty()) {
        if (材料类型 == 特征概念材料物理类型::I64标量) return std::nullopt;
        std::vector<稳定编码> 节点组;
        for (const auto& 字段 : 非I64字段组) {
            const auto* 目标 = std::get_if<稳定编码>(&字段.内容);
            if (!目标) return std::nullopt;
            节点组.push_back(*目标);
        }
        std::sort(节点组.begin(), 节点组.end());
        const auto 去重末尾 = std::unique(节点组.begin(), 节点组.end());
        if (去重末尾 != 节点组.end()) return std::nullopt;
        return 特征概念值域{std::move(节点组)};
    }

    if (材料类型 != 特征概念材料物理类型::I64数组) return std::nullopt;
    std::vector<std::pair<std::size_t, 特征概念I64分量定义>> 有序分量;
    有序分量.reserve(结构分量组.size());
    for (const auto& 分量字段 : 结构分量组) {
        const auto* 分量节点 = std::get_if<稳定编码>(&分量字段.内容);
        if (!分量节点 || !数据.查询节点(*分量节点)) return std::nullopt;
        const auto 分量类型 = 读取唯一节点字段(*分量节点, 节点类型字段, 数据);
        const auto 顺序字段组 = 数据.查询字段(
            *分量节点, 分量顺序字段);
        const auto 角色 = 读取唯一节点字段(*分量节点, 分量角色字段, 数据);
        const auto 分量域字段组 = 数据.查询字段(
            *分量节点, 分量I64值域字段);
        if (!分量类型 || *分量类型 != 结构化分量节点类型
            || 顺序字段组.size() != 1 || !角色
            || 分量域字段组.size() != 1) return std::nullopt;
        const auto* 顺序值 = std::get_if<基础值>(&顺序字段组.front().内容);
        const auto* 顺序 = 顺序值
            ? std::get_if<std::int64_t>(&顺序值->材料) : nullptr;
        const auto* 域值 = std::get_if<基础值>(&分量域字段组.front().内容);
        const auto* 展平 = 域值
            ? std::get_if<std::vector<std::int64_t>>(&域值->材料) : nullptr;
        if (!顺序 || *顺序 < 0 || !展平 || 展平->empty()
            || 展平->size() % 2 != 0) return std::nullopt;
        特征概念I64分量定义 分量;
        分量.角色 = *角色;
        for (std::size_t i = 0; i < 展平->size(); i += 2) {
            if ((*展平)[i] > (*展平)[i + 1]) return std::nullopt;
            分量.值域.push_back({(*展平)[i], (*展平)[i + 1]});
        }
        const auto 单位字段组 = 数据.查询字段(
            *分量节点, 分量单位字段);
        if (单位字段组.size() > 1) return std::nullopt;
        if (!单位字段组.empty()) {
            const auto* 单位 = std::get_if<稳定编码>(&单位字段组.front().内容);
            if (!单位 || !数据.查询节点(*单位)) return std::nullopt;
            分量.单位 = *单位;
        }
        有序分量.emplace_back(static_cast<std::size_t>(*顺序), std::move(分量));
    }
    std::sort(有序分量.begin(), 有序分量.end(),
        [](const auto& 左, const auto& 右) { return 左.first < 右.first; });
    特征概念结构化I64值域 结构化;
    for (std::size_t i = 0; i < 有序分量.size(); ++i) {
        if (有序分量[i].first != i) return std::nullopt;
        结构化.分量.push_back(std::move(有序分量[i].second));
    }
    return 特征概念值域{std::move(结构化)};
}

// 本类建立的值域节点是实例私有实现节点，身份不向公开DTO暴露，也不共享。
// 因而引用切换后旧节点已脱离活动特征；回收失败最多留下不可达孤儿。
void 删除值域节点(稳定编码 值域节点) noexcept {
    std::vector<稳定编码> 分量节点组;
    for (const auto& 字段 : 全局基础数据集.查询字段(
        值域节点, 结构化分量字段)) {
        if (const auto* 分量 = std::get_if<稳定编码>(&字段.内容)) {
            分量节点组.push_back(*分量);
        }
    }
    const std::array 值域字段组{
        节点类型字段, I64值域字段, 全材料值域字段,
        非I64值域字段, 结构化分量字段};
    for (const auto 字段 : 值域字段组) {
        for (const auto& 关系 : 全局基础数据集.查询字段(值域节点, 字段)) {
            (void)全局基础数据集.删除字段(关系.编码);
        }
    }
    for (const auto 分量节点 : 分量节点组) {
        const std::array 分量字段组{
            节点类型字段, 分量顺序字段, 分量角色字段,
            分量单位字段, 分量I64值域字段};
        for (const auto 字段 : 分量字段组) {
            for (const auto& 关系 : 全局基础数据集.查询字段(分量节点, 字段)) {
                (void)全局基础数据集.删除字段(关系.编码);
            }
        }
        (void)全局基础数据集.删除节点(分量节点);
    }
    (void)全局基础数据集.删除节点(值域节点);
}

稳定编码 建立值域节点(const 特征概念值域& 值域) noexcept {
    const auto 节点 = 全局基础数据集.新建节点();
    if (!有效(节点)) return {};
    std::vector<稳定编码> 已写字段;
    std::vector<稳定编码> 已建分量节点;
    const auto 类型关系 = 全局基础数据集.添加字段节点(
        节点, 节点类型字段, 值域节点类型);
    if (有效(类型关系)) 已写字段.push_back(类型关系);
    if (有效(类型关系)
        && 写入值域内容(节点, 值域, 已写字段, 已建分量节点)) {
        return 节点;
    }
    for (auto 位置 = 已写字段.rbegin(); 位置 != 已写字段.rend(); ++位置) {
        (void)全局基础数据集.删除字段(*位置);
    }
    for (auto 位置 = 已建分量节点.rbegin();
        位置 != 已建分量节点.rend(); ++位置) {
        (void)全局基础数据集.删除节点(*位置);
    }
    (void)全局基础数据集.删除节点(节点);
    return {};
}

bool 发布历史聚合值域(
    稳定编码 特征节点,
    特征概念材料物理类型 材料类型,
    const 特征概念值域& 新值域) noexcept {
    const auto 新值域节点 = 建立值域节点(新值域);
    if (!有效(新值域节点)) return false;
    const auto 新值域读回 = 读取值域节点(新值域节点, 材料类型);
    if (!新值域读回 || *新值域读回 != 新值域) {
        删除值域节点(新值域节点);
        return false;
    }
    const auto 原引用组 = 全局基础数据集.查询字段(
        特征节点, 实例历史聚合值域字段);
    if (原引用组.size() > 1) {
        删除值域节点(新值域节点);
        return false;
    }
    if (原引用组.empty()) {
        const auto 新引用 = 全局基础数据集.添加字段节点(
            特征节点, 实例历史聚合值域字段, 新值域节点);
        if (!有效(新引用)) {
            删除值域节点(新值域节点);
            return false;
        }
        return true;
    }
    const auto* 原值域节点 = std::get_if<稳定编码>(&原引用组.front().内容);
    if (!原值域节点 || !全局基础数据集.修改字段节点(
        原引用组.front().编码, 新值域节点)) {
        删除值域节点(新值域节点);
        return false;
    }
    删除值域节点(*原值域节点);
    return true;
}

std::optional<特征概念值域> 历史记录形成有限值域(
    特征概念材料物理类型 材料类型,
    const std::vector<历史值命中物理记录>& 记录组) {
    if (记录组.empty()) return std::nullopt;
    if (材料类型 == 特征概念材料物理类型::I64标量) {
        std::vector<特征概念I64闭区间> 区间组;
        for (const auto& 记录 : 记录组) {
            const auto* I64 = std::get_if<std::int64_t>(&记录.值);
            if (!I64) return std::nullopt;
            区间组.push_back({*I64, *I64});
        }
        std::sort(区间组.begin(), 区间组.end(), [](const auto& 左, const auto& 右) {
            return 左.下界 < 右.下界;
        });
        std::vector<特征概念I64闭区间> 归并;
        for (const auto& 区间 : 区间组) {
            const bool 相邻 = !归并.empty()
                && 归并.back().上界 != (std::numeric_limits<std::int64_t>::max)()
                && 区间.下界 == 归并.back().上界 + 1;
            if (归并.empty() || (!相邻 && 区间.下界 > 归并.back().上界)) {
                归并.push_back(区间);
            } else if (区间.上界 > 归并.back().上界) {
                归并.back().上界 = 区间.上界;
            }
        }
        return 特征概念值域{std::move(归并)};
    }
    std::vector<稳定编码> 节点组;
    for (const auto& 记录 : 记录组) {
        const auto* 节点 = std::get_if<稳定编码>(&记录.值);
        if (!节点) return std::nullopt;
        节点组.push_back(*节点);
    }
    std::sort(节点组.begin(), 节点组.end());
    节点组.erase(std::unique(节点组.begin(), 节点组.end()), 节点组.end());
    return 特征概念值域{std::move(节点组)};
}

bool 概念包含全部历史值(
    const 特征概念信息& 概念,
    const std::vector<历史值命中物理记录>& 记录组,
    const 新_特征值类& 特征值服务, const 概念_特征类& 特征概念服务) noexcept {
    return !记录组.empty()
        && std::all_of(记录组.begin(), 记录组.end(), [&](const auto& 记录) {
            if ((概念.比较规则 == 特征概念比较规则::需求集合身份判等 || 概念.比较规则 == 特征概念比较规则::存在集合身份判等 || 概念.比较规则 == 特征概念比较规则::消息集合身份判等 || 概念.比较规则 == 特征概念比较规则::概念集合身份判等)) {
                const auto* n = std::get_if<稳定编码>(&记录.值);
                if (!n) 特征联合更新故障(L"需求集合历史材料不是引用");
                const auto r = 特征概念服务.比较值域(比较类型根(特征概念服务, 概念.节点),
                    概念.值域, std::vector<稳定编码>{*n});
                if (r.状态 != 特征概念规则状态::已完成) 特征联合更新故障(L"需求集合历史语义比较失败");
                return r.关系 == 特征概念值域关系::相等 || r.关系 == 特征概念值域关系::左包含右;
            }
            return 准确值命中值域(
                概念.材料类型, 概念.值域, 记录.值, 特征值服务);
        });
}

struct 历史I64准确域查找 final {
    稳定编码 类型根;
    const 特征概念值域& 值域;
    const 特征概念信息& 当前定义;
};

std::optional<稳定编码> 查找最具体的历史包含概念(
    稳定编码 起点,
    const std::vector<历史值命中物理记录>& 记录组,
    const 新_特征值类& 特征值服务,
    const 概念_特征类& 特征概念服务,
    std::optional<历史I64准确域查找> 准确查找 = std::nullopt, bool 严格读取 = false) {
    struct 待查项 final {
        稳定编码 节点;
        std::size_t 深度 = 0;
        bool 在起点子树 = false;
    };
    const auto 搜索根 = 准确查找 ? 准确查找->类型根 : 起点;
    std::vector<待查项> 待查{{搜索根, 0, 搜索根 == 起点}};
    std::vector<稳定编码> 已查;
    std::optional<待查项> 最佳;
    std::optional<稳定编码> 准确;
    while (!待查.empty()) {
        const auto 当前 = 待查.back();
        待查.pop_back();
        if (std::find(已查.begin(), 已查.end(), 当前.节点) != 已查.end()) {
            return std::nullopt;
        }
        已查.push_back(当前.节点);
        std::optional<特征概念信息> 信息;
        if (严格读取) {
            auto 定义 = 特征概念服务.读取特征概念定义保护(当前.节点);
            if (定义.前提已变化) throw 基础持久状态::前提已变化;
            if (定义.状态 == 基础结构操作状态::资源失败) throw 基础持久状态::资源失败;
            if (!准确查找 || 定义.状态 != 基础结构操作状态::已完成 || !定义.信息
                || 定义.信息->定义.节点 != 当前.节点 || 定义.信息->类型根 != 准确查找->类型根
                || 定义.信息->实例所属特征类型 != 准确查找->类型根)
                throw 基础持久状态::结构冲突;
            const auto& 期望 = 准确查找->当前定义;
            const auto& 实际 = 定义.信息->定义;
            const auto* 区间 = std::get_if<std::vector<特征概念I64闭区间>>(&实际.值域);
            if (实际.材料类型 != 期望.材料类型 || 实际.单位 != 期望.单位
                || 实际.比较规则 != 期望.比较规则 || 实际.聚合规则 != 期望.聚合规则
                || !区间 || 区间->empty())
                throw 基础持久状态::结构冲突;
            信息 = std::move(定义.信息->定义);
        } else {
            信息 = 特征概念服务.获取特征概念(当前.节点);
        }
        if (!信息 || !概念包含全部历史值(*信息, 记录组, 特征值服务, 特征概念服务)) {
            continue;
        }
        if (准确查找 && 信息->值域 == 准确查找->值域) {
            const auto& 定义 = 准确查找->当前定义;
            if (准确 || 信息->材料类型 != 定义.材料类型 || 信息->单位 != 定义.单位
                || 信息->比较规则 != 定义.比较规则 || 信息->聚合规则 != 定义.聚合规则)
                return std::nullopt;
            准确 = 当前.节点;
        }
        if (当前.在起点子树 && (!最佳 || 当前.深度 > 最佳->深度
            || (当前.深度 == 最佳->深度 && 当前.节点 < 最佳->节点))) {
            最佳 = 当前;
        }
        for (const auto& 关系 : 全局基础数据集.查询源关系(
            当前.节点, 基础外部关系类型::父子)) {
            if (!特征概念服务.是限定I64子类型(关系.目标节点))
                待查.push_back({关系.目标节点, 当前.深度 + 1,
                    当前.在起点子树 || 关系.目标节点 == 起点});
        }
    }
    if (准确) return 准确;
    return 最佳 ? std::optional<稳定编码>{最佳->节点} : std::nullopt;
}

bool 切换实例所属概念(
    稳定编码 特征节点,
    稳定编码 新概念节点,
    概念_特征类& 特征概念服务) noexcept {
    const auto 字段组 = 全局基础数据集.查询字段(特征节点, 特征概念字段);
    if (字段组.size() != 1) return false;
    const auto* 原概念 = std::get_if<稳定编码>(&字段组.front().内容);
    if (!原概念) return false;
    if (*原概念 == 新概念节点) return true;
    if (!特征概念服务.增加当前实例引用(新概念节点)) {
        return false;
    }
    if (!全局基础数据集.修改字段节点(
        字段组.front().编码, 新概念节点)) {
        (void)特征概念服务.减少当前实例引用(新概念节点);
        return false;
    }
    if (特征概念服务.减少当前实例引用(*原概念)) return true;
    if (!全局基础数据集.修改字段节点(
        字段组.front().编码, *原概念)) {
        return false;
    }
    (void)特征概念服务.减少当前实例引用(新概念节点);
    return false;
}

std::optional<特征概念值域> 合并同表示值域(
    const 特征概念值域& 左,
    const 特征概念值域& 右) {
    if (std::holds_alternative<特征概念全材料值域>(左)
        || std::holds_alternative<特征概念全材料值域>(右)) {
        return 特征概念值域{特征概念全材料值域{}};
    }
    if (const auto* 左I64 =
        std::get_if<std::vector<特征概念I64闭区间>>(&左)) {
        const auto* 右I64 =
            std::get_if<std::vector<特征概念I64闭区间>>(&右);
        if (!右I64) return std::nullopt;
        auto 合并 = *左I64;
        合并.insert(合并.end(), 右I64->begin(), 右I64->end());
        std::sort(合并.begin(), 合并.end(), [](const auto& a, const auto& b) {
            return a.下界 < b.下界 || (a.下界 == b.下界 && a.上界 < b.上界);
        });
        std::vector<特征概念I64闭区间> 规范;
        for (const auto& 区间 : 合并) {
            const bool 相邻 = !规范.empty()
                && 规范.back().上界 != (std::numeric_limits<std::int64_t>::max)()
                && 区间.下界 == 规范.back().上界 + 1;
            if (规范.empty() || (!相邻 && 区间.下界 > 规范.back().上界)) {
                规范.push_back(区间);
            } else {
                规范.back().上界 = (std::max)(规范.back().上界, 区间.上界);
            }
        }
        return 特征概念值域{std::move(规范)};
    }
    if (const auto* 左节点 = std::get_if<std::vector<稳定编码>>(&左)) {
        const auto* 右节点 = std::get_if<std::vector<稳定编码>>(&右);
        if (!右节点) return std::nullopt;
        auto 合并 = *左节点;
        合并.insert(合并.end(), 右节点->begin(), 右节点->end());
        std::sort(合并.begin(), 合并.end());
        合并.erase(std::unique(合并.begin(), 合并.end()), 合并.end());
        return 特征概念值域{std::move(合并)};
    }
    return std::nullopt;
}

bool 整理变化概念的兄弟层级(
    稳定编码 特征节点,
    稳定编码 当前概念,
    概念_特征类& 特征概念服务) noexcept {
    const auto 当前信息 = 特征概念服务.获取特征概念(当前概念);
    const auto 父关系 = 全局基础数据集.查询目标关系(
        当前概念, 基础外部关系类型::父子);
    if (!当前信息 || 父关系.size() != 1) return false;
    if (特征概念服务.是限定I64子类型(当前概念)) return true;
    const auto 父节点 = 父关系.front().源节点;
    std::vector<稳定编码> 包含当前的兄弟;
    std::vector<基础外部关系> 当前包含的兄弟;
    for (const auto& 关系 : 全局基础数据集.查询源关系(
        父节点, 基础外部关系类型::父子)) {
        if (关系.目标节点 == 当前概念 || 特征概念服务.是限定I64子类型(关系.目标节点)) continue;
        const auto 兄弟 = 特征概念服务.获取特征概念(关系.目标节点);
        if (!兄弟 || 兄弟->材料类型 != 当前信息->材料类型
            || 兄弟->单位 != 当前信息->单位) {
            continue;
        }
        const auto 比较 = 特征概念服务.比较值域(
            比较类型根(特征概念服务, 当前概念), 当前信息->值域, 兄弟->值域);
        if (比较.状态 != 特征概念规则状态::已完成 || !比较.关系) {
            continue;
        }
        if (*比较.关系 == 特征概念值域关系::相等) {
            return 切换实例所属概念(
                特征节点, 关系.目标节点, 特征概念服务);
        }
        if (*比较.关系 == 特征概念值域关系::左包含右) {
            当前包含的兄弟.push_back(关系);
        } else if (*比较.关系 == 特征概念值域关系::右包含左) {
            包含当前的兄弟.push_back(关系.目标节点);
        }
    }
    for (const auto& 关系 : 当前包含的兄弟) {
        if (!全局基础数据集.修改关系(
            关系.编码, 当前概念, 关系.目标节点,
            基础外部关系类型::父子, 关系.角色或顺序)) {
            return false;
        }
    }
    if (!包含当前的兄弟.empty()) {
        std::sort(包含当前的兄弟.begin(), 包含当前的兄弟.end());
        const auto 新父 = 包含当前的兄弟.front();
        if (!全局基础数据集.修改关系(
            父关系.front().编码, 新父, 当前概念,
            基础外部关系类型::父子, 父关系.front().角色或顺序)) {
            return false;
        }
    }
    return true;
}

bool 同步实例所属概念(
    稳定编码 特征节点,
    稳定编码 当前概念,
    const 特征概念值域& 历史值域,
    const std::vector<历史值命中物理记录>& 记录组,
    新_特征值类& 特征值服务,
    概念_特征类& 特征概念服务) noexcept {
    const auto 当前信息 = 特征概念服务.获取特征概念(当前概念);
    const auto 定位 = 特征概念服务.比较单特征概念(当前概念, 当前概念);
    const auto 记录同步失败 = [&](int 行,
        std::optional<特征概念规则状态> 建立状态 = std::nullopt,
        std::optional<稳定编码> 拟用上位 = std::nullopt) noexcept {
        try {
            auto 明细 = L"特征=" + std::to_wstring(特征节点.值)
                + L"；当前概念=" + std::to_wstring(当前概念.值)
                + L"；类型根=" + std::to_wstring(定位.特征类型根.value_or(稳定编码{}).值)
                + L"；失败行=" + std::to_wstring(行);
            if (const auto* 区间组 = std::get_if<std::vector<特征概念I64闭区间>>(&历史值域);
                区间组 && !区间组->empty()) {
                明细 += L"；历史域区间数=" + std::to_wstring(区间组->size())
                    + L"；首区间=[" + std::to_wstring(区间组->front().下界)
                    + L"," + std::to_wstring(区间组->front().上界)
                    + L"]；末区间=[" + std::to_wstring(区间组->back().下界)
                    + L"," + std::to_wstring(区间组->back().上界) + L"]";
            }
            if (建立状态 && 拟用上位) {
                明细 += L"；拟用上位=" + std::to_wstring(拟用上位->值)
                    + L"；概念建立状态=" + std::to_wstring(static_cast<unsigned>(*建立状态));
            }
            (void)记录逻辑错误日志(L"特征归组", L"同步实例所属概念", 明细);
        } catch (...) {}
        return false;
    };
    if (!当前信息 || 定位.状态 != 特征概念规则状态::已完成
        || !定位.特征类型根) {
        return 记录同步失败(__LINE__);
    }
    const auto 实例类型 = 特征概念服务.读取实例所属特征类型(当前概念);
    if (!实例类型) return 记录同步失败(__LINE__);
    if (*实例类型 != *定位.特征类型根) {
        // 适用范围由正式定义决定。准确历史变化不改写限定类型或适用范围。
        const auto 最具体 = 查找最具体的历史包含概念(
            *实例类型, 记录组, 特征值服务, 特征概念服务).value_or(*实例类型);
        return 切换实例所属概念(特征节点, 最具体, 特征概念服务) || 记录同步失败(__LINE__);
    }
    const auto 当前对历史 = 特征概念服务.比较值域(
        *定位.特征类型根, 当前信息->值域, 历史值域);
    if (当前对历史.状态 != 特征概念规则状态::已完成) return 记录同步失败(__LINE__);
    // 分类比较的是取值集合；离散单点与相邻整数区间可能表达同一值域。
    if (当前对历史.关系 == 特征概念值域关系::相等) {
        const auto 父关系 = 全局基础数据集.查询目标关系(
            当前概念, 基础外部关系类型::父子);
        if (父关系.size() != 1) return 记录同步失败(__LINE__);
        if (父关系.front().源节点 == 特征概念树) return true;

        auto 新父 = 父关系.front().源节点;
        const auto 直接上位 = 特征概念服务.获取特征概念(新父);
        if (!直接上位) return 记录同步失败(__LINE__);
        const auto 上位对当前 = 特征概念服务.比较值域(
            *定位.特征类型根, 直接上位->值域, 当前信息->值域);
        if (上位对当前.状态 == 特征概念规则状态::已完成
            && 上位对当前.关系 == 特征概念值域关系::相等) {
            return 切换实例所属概念(
                特征节点, 新父, 特征概念服务) || 记录同步失败(__LINE__);
        }
        if (概念包含全部历史值(*直接上位, 记录组, 特征值服务, 特征概念服务)) {
            return true;
        }

        for (;;) {
            const auto 上级关系 = 全局基础数据集.查询目标关系(
                新父, 基础外部关系类型::父子);
            if (上级关系.size() != 1) return 记录同步失败(__LINE__);
            新父 = 上级关系.front().源节点;
            if (新父 == 特征概念树) break;
            const auto 上级信息 = 特征概念服务.获取特征概念(新父);
            if (!上级信息) return 记录同步失败(__LINE__);
            if (概念包含全部历史值(*上级信息, 记录组, 特征值服务, 特征概念服务)) {
                if (上级信息->值域 == 当前信息->值域) {
                    return 切换实例所属概念(
                        特征节点, 新父, 特征概念服务) || 记录同步失败(__LINE__);
                }
                break;
            }
        }
        if (新父 == 特征概念树) {
            const auto 根信息 = 特征概念服务.获取特征概念(*定位.特征类型根);
            if (!根信息) return 记录同步失败(__LINE__);
            if (!概念包含全部历史值(*根信息, 记录组, 特征值服务, 特征概念服务)) {
                const auto 根新值域 = 合并同表示值域(
                    根信息->值域, 当前信息->值域);
                if (!根新值域 || !特征概念服务.更新特征概念值域(
                        *定位.特征类型根, *根新值域, 特征值服务)) {
                    return 记录同步失败(__LINE__);
                }
            }
            新父 = *定位.特征类型根;
        }
        if (新父 == 当前概念) return true;
        const auto 新父信息 = 特征概念服务.获取特征概念(新父);
        if (!新父信息) return 记录同步失败(__LINE__);
        if (新父信息->值域 == 当前信息->值域) {
            return 切换实例所属概念(
                特征节点, 新父, 特征概念服务) || 记录同步失败(__LINE__);
        }
        if (!全局基础数据集.修改关系(
            父关系.front().编码, 新父, 当前概念,
            基础外部关系类型::父子, 父关系.front().角色或顺序)) {
            return 记录同步失败(__LINE__);
        }
        return 整理变化概念的兄弟层级(
            特征节点, 当前概念, 特征概念服务) || 记录同步失败(__LINE__);
    }

    if (概念包含全部历史值(*当前信息, 记录组, 特征值服务, 特征概念服务)) {
        const auto 准确查找 = std::holds_alternative<std::vector<特征概念I64闭区间>>(历史值域)
            ? std::optional{历史I64准确域查找{*实例类型, 历史值域, *当前信息}}
            : std::nullopt;
        const auto 最具体 = 查找最具体的历史包含概念(
            当前概念, 记录组, 特征值服务, 特征概念服务, 准确查找);
        if (!最具体) return 记录同步失败(__LINE__);
        const auto 最具体信息 = 特征概念服务.获取特征概念(*最具体);
        if (!最具体信息) return 记录同步失败(__LINE__);
        const auto 最具体对历史 = 特征概念服务.比较值域(
            *定位.特征类型根, 最具体信息->值域, 历史值域);
        if (最具体对历史.状态 != 特征概念规则状态::已完成) return 记录同步失败(__LINE__);
        if (最具体对历史.关系 == 特征概念值域关系::相等) {
            return 切换实例所属概念(
                特征节点, *最具体, 特征概念服务) || 记录同步失败(__LINE__);
        }
        特征概念定义 定义;
        定义.材料类型 = 最具体信息->材料类型;
        定义.值域 = 历史值域;
        定义.单位 = 最具体信息->单位;
        定义.比较规则 = 最具体信息->比较规则;
        定义.聚合规则 = 最具体信息->聚合规则;
        稳定编码 子概念;
        if (准确查找) {
            const auto 建立 = 特征概念服务.建立或取得特征概念强类型(定义, 特征值服务, *最具体);
            if (!建立.概念节点 || !有效(*建立.概念节点))
                return 记录同步失败(__LINE__, 建立.状态, *最具体);
            子概念 = *建立.概念节点;
        } else {
            子概念 = 特征概念服务.建立或取得特征概念(定义, 特征值服务, *最具体);
            if (!有效(子概念)) return 记录同步失败(__LINE__);
        }
        return 切换实例所属概念(
            特征节点, 子概念, 特征概念服务) || 记录同步失败(__LINE__);
    }

    const bool 历史扩展当前 =
        当前对历史.关系 == 特征概念值域关系::右包含左;
    if (!历史扩展当前) {
        auto 最具体 = 查找最具体的历史包含概念(
            *定位.特征类型根, 记录组, 特征值服务, 特征概念服务);
        if (!最具体) {
            const auto 根信息 = 特征概念服务.获取特征概念(*定位.特征类型根);
            const auto 根新值域 = 根信息
                ? 合并同表示值域(根信息->值域, 历史值域) : std::nullopt;
            if (!根新值域 || !特征概念服务.更新特征概念值域(
                    *定位.特征类型根, *根新值域, 特征值服务)) {
                return 记录同步失败(__LINE__);
            }
            最具体 = *定位.特征类型根;
        }
        const auto 上位 = 特征概念服务.获取特征概念(*最具体);
        if (!上位) return 记录同步失败(__LINE__);
        const auto 上位对历史 = 特征概念服务.比较值域(
            *定位.特征类型根, 上位->值域, 历史值域);
        if (上位对历史.状态 != 特征概念规则状态::已完成) return 记录同步失败(__LINE__);
        if (上位对历史.关系 == 特征概念值域关系::相等) {
            return 切换实例所属概念(
                特征节点, *最具体, 特征概念服务) || 记录同步失败(__LINE__);
        }
        特征概念定义 定义;
        定义.材料类型 = 上位->材料类型;
        定义.值域 = 历史值域;
        定义.单位 = 上位->单位;
        定义.比较规则 = 上位->比较规则;
        定义.聚合规则 = 上位->聚合规则;
        const auto 新概念 = 特征概念服务.建立或取得特征概念(
            定义, 特征值服务, *最具体);
        if (!有效(新概念)) return 记录同步失败(__LINE__);
        return 切换实例所属概念(
            特征节点, 新概念, 特征概念服务) || 记录同步失败(__LINE__);
    }

    auto 父关系 = 全局基础数据集.查询目标关系(
        当前概念, 基础外部关系类型::父子);
    if (父关系.size() != 1) return 记录同步失败(__LINE__);
    const auto 原父关系 = 父关系.front();
    稳定编码 新父 = 原父关系.源节点;
    while (新父 != 特征概念树) {
        const auto 父信息 = 特征概念服务.获取特征概念(新父);
        if (!父信息) return 记录同步失败(__LINE__);
        if (概念包含全部历史值(*父信息, 记录组, 特征值服务, 特征概念服务)) break;
        const auto 上级 = 全局基础数据集.查询目标关系(
            新父, 基础外部关系类型::父子);
        if (上级.size() != 1) return 记录同步失败(__LINE__);
        新父 = 上级.front().源节点;
    }
    if (新父 == 特征概念树 && 当前概念 != *定位.特征类型根) {
        const auto 根信息 = 特征概念服务.获取特征概念(*定位.特征类型根);
        if (!根信息) return 记录同步失败(__LINE__);
        if (!概念包含全部历史值(*根信息, 记录组, 特征值服务, 特征概念服务)) {
            const auto 根新值域 = 合并同表示值域(根信息->值域, 历史值域);
            if (!根新值域 || !特征概念服务.更新特征概念值域(
                    *定位.特征类型根, *根新值域, 特征值服务)) {
                return 记录同步失败(__LINE__);
            }
        }
        新父 = *定位.特征类型根;
    }
    if (新父 != 特征概念树) {
        const auto 新父信息 = 特征概念服务.获取特征概念(新父);
        if (!新父信息) return 记录同步失败(__LINE__);
        const auto 新父对历史 = 特征概念服务.比较值域(
            *定位.特征类型根, 新父信息->值域, 历史值域);
        if (新父对历史.状态 != 特征概念规则状态::已完成) return 记录同步失败(__LINE__);
        if (新父对历史.关系 == 特征概念值域关系::相等) {
            return 切换实例所属概念(
                特征节点, 新父, 特征概念服务) || 记录同步失败(__LINE__);
        }
    }
    bool 已改父 = false;
    if (当前概念 != *定位.特征类型根 && 新父 != 原父关系.源节点) {
        if (!全局基础数据集.修改关系(
            原父关系.编码, 新父, 当前概念,
            基础外部关系类型::父子, 原父关系.角色或顺序)) {
            return 记录同步失败(__LINE__);
        }
        已改父 = true;
    }
    if (!特征概念服务.更新特征概念值域(
        当前概念, 历史值域, 特征值服务)) {
        if (已改父) {
            (void)全局基础数据集.修改关系(
                原父关系.编码, 原父关系.源节点, 当前概念,
                基础外部关系类型::父子, 原父关系.角色或顺序);
        }
        return 记录同步失败(__LINE__);
    }
    return 整理变化概念的兄弟层级(
        特征节点, 当前概念, 特征概念服务) || 记录同步失败(__LINE__);
}

bool 完成所属概念兄弟整理(稳定编码 特征节点,
    概念_特征类& 特征概念服务) noexcept {
    const auto 概念 = 读取唯一节点字段(特征节点, 特征概念字段);
    if (!概念) return false;
    const auto 父组 = 全局基础数据集.查询目标关系(*概念, 基础外部关系类型::父子);
    if (父组.size() != 1) return false;
    // 类型根互为树根下的兄弟，不代表同类型值域关系，禁止跨类型重组。
    return 父组.front().源节点 == 特征概念树
        || 整理变化概念的兄弟层级(特征节点, *概念, 特征概念服务);
}

std::vector<稳定编码> 查询归组子特征(稳定编码 父特征节点) {
    std::vector<稳定编码> 结果;
    for (const auto& 关系 : 全局基础数据集.查询源关系(
        父特征节点, 基础外部关系类型::父子)) {
        const auto 标记 = 读取唯一I64字段(
            关系.目标节点, 归组子特征标记字段);
        if (标记 && *标记 == 1) 结果.push_back(关系.目标节点);
    }
    std::sort(结果.begin(), 结果.end());
    return 结果;
}

std::vector<稳定编码> 枚举特征保护子树(稳定编码 根) {
    std::vector<稳定编码> 结果{根};
    std::set<稳定编码> 已见{根};
    for (std::size_t i = 0; i < 结果.size(); ++i) {
        for (const auto& 关系 : 全局基础数据集.查询源关系(
                结果[i], 基础外部关系类型::父子)) {
            if (读取唯一节点字段(关系.目标节点, 节点类型字段) != 特征节点类型
                || !已见.insert(关系.目标节点).second)
                特征联合更新故障(L"特征子树含非特征、重复或循环关系");
            结果.push_back(关系.目标节点);
        }
    }
    return 结果;
}

bool 联合快照相等(const 基础联合节点快照& 左, const 基础联合节点快照& 右) {
    return 左.结构.节点 == 右.结构.节点 && 左.结构.字段组 == 右.结构.字段组
        && 左.入向外部关系组 == 右.入向外部关系组
        && 左.出向外部关系组 == 右.出向外部关系组
        && 左.入向字段组 == 右.入向字段组;
}

bool 复核联合快照(const std::vector<基础联合节点快照>& 预期) {
    std::vector<稳定编码> 节点组;
    节点组.reserve(预期.size());
    for (const auto& 项 : 预期) 节点组.push_back(项.结构.节点.编码);
    const auto 读取 = 全局基础数据集.查询节点组完整结构(节点组);
    if (读取.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (读取.状态 != 基础结构操作状态::已完成 || 读取.节点组.size() != 预期.size())
        特征联合更新故障(L"联合快照读取结果不完整");
    // 外部完整预期可尾加在内部批后；联合读取不承诺保留输入数组的位置。
    // 始终核同同一节点的完整快照，不能把查询排序当作业务前提变化。
    for (const auto& 原 : 预期) {
        const auto 节点 = 原.结构.节点.编码;
        const auto 今 = std::find_if(读取.节点组.begin(), 读取.节点组.end(),
            [&](const auto& 项) { return 项.查询节点 == 节点; });
        if (今 == 读取.节点组.end() || !今->快照
            || 今->快照->结构.节点.编码 != 节点 || !联合快照相等(原, *今->快照)) {
#ifdef HY_EGO_DEBUG_LOG_TASK_STATE_PREMISE
            if (今 != 读取.节点组.end() && 今->快照)
                调试内部::采样特征附加预期差异(*今->快照, 原, __LINE__);
            else if (有效(调试内部::当前准备诊断特征)) {
                auto& 样本 = 调试内部::附加预期差异;
                样本.冲突节点 = 节点;
                样本.本次快照缺失 = true;
                样本.差异位置 = __LINE__;
            }
#endif
            return false;
        }
    }
    return true;
}

std::int64_t 计算饱和有向差值(
    std::int64_t 左值, std::int64_t 右值) noexcept {
    const auto 最小 = (std::numeric_limits<std::int64_t>::min)();
    const auto 最大 = (std::numeric_limits<std::int64_t>::max)();
    if (右值 > 0 && 左值 < 最小 + 右值) return 最小;
    if (右值 < 0 && 左值 > 最大 + 右值) return 最大;
    return 左值 - 右值;
}

std::uint64_t I64绝对量(std::int64_t 值) noexcept {
    if (值 >= 0) return static_cast<std::uint64_t>(值);
    return static_cast<std::uint64_t>(-(值 + 1)) + 1;
}

std::int64_t 计算单维相对相似度(
    std::int64_t 左值, std::int64_t 右值) noexcept {
    if (左值 == 右值) return 10000;
    if ((左值 < 0) != (右值 < 0)) return 0;
    const auto 左量 = I64绝对量(左值);
    const auto 右量 = I64绝对量(右值);
    const auto 较大 = (std::max)(左量, 右量);
    const auto 较小 = (std::min)(左量, 右量);
    if (较大 == 0) return 10000;
    const auto 比例 = static_cast<long double>(较小)
        / static_cast<long double>(较大);
    const auto 分数 = static_cast<std::int64_t>(比例 * 10000.0L);
    return (std::clamp)(分数, std::int64_t{0}, std::int64_t{10000});
}

std::optional<std::int64_t> 计算多维相似度(
    const std::vector<std::int64_t>& 左值,
    const std::vector<std::int64_t>& 右值) noexcept {
    if (左值.empty() || 左值.size() != 右值.size()
        || 左值.size() > (std::numeric_limits<std::uint64_t>::max)() / 10000) {
        return std::nullopt;
    }
    std::uint64_t 总分 = 0;
    for (std::size_t i = 0; i < 左值.size(); ++i) {
        总分 += static_cast<std::uint64_t>(
            计算单维相对相似度(左值[i], 右值[i]));
    }
    return static_cast<std::int64_t>(总分 / 左值.size());
}

std::optional<std::int64_t> 计算RGB相似度(
    const std::vector<std::int64_t>& 左值,
    const std::vector<std::int64_t>& 右值) noexcept {
    if (左值.size() != 3 || 右值.size() != 3) return std::nullopt;
    std::uint64_t 总差 = 0;
    for (std::size_t i = 0; i < 3; ++i) {
        if (左值[i] < 0 || 左值[i] > 255 || 右值[i] < 0 || 右值[i] > 255) {
            return std::nullopt;
        }
        总差 += static_cast<std::uint64_t>(
            左值[i] >= 右值[i] ? 左值[i] - 右值[i] : 右值[i] - 左值[i]);
    }
    constexpr std::uint64_t 最大总差 = 3 * 255;
    const auto 扣分 = (总差 * 10000 + 最大总差 / 2) / 最大总差;
    return static_cast<std::int64_t>(10000 - (std::min)(扣分, std::uint64_t{10000}));
}

bool 读取二值位(
    const std::vector<std::uint64_t>& 材料,
    std::size_t 位置) noexcept {
    return 位置 / 64 < 材料.size()
        && (材料[位置 / 64] & (std::uint64_t{1} << (位置 % 64))) != 0;
}

void 写入二值位(
    std::vector<std::uint64_t>& 材料,
    std::size_t 位置) noexcept {
    if (位置 / 64 < 材料.size()) {
        材料[位置 / 64] |= std::uint64_t{1} << (位置 % 64);
    }
}

std::optional<std::size_t> 推导二维边长(
    const std::vector<std::uint64_t>& 材料) noexcept {
    if (材料.empty()
        || 材料.size() > (std::numeric_limits<std::size_t>::max)() / 64) {
        return std::nullopt;
    }
    const auto 总位数 = 材料.size() * 64;
    std::size_t 边长 = 8;
    for (;;) {
        if (边长 > (std::numeric_limits<std::size_t>::max)() / 边长) {
            return std::nullopt;
        }
        const auto 当前位数 = 边长 * 边长;
        if (当前位数 == 总位数) return 边长;
        if (当前位数 > 总位数
            || 边长 > (std::numeric_limits<std::size_t>::max)() / 2) {
            return std::nullopt;
        }
        边长 *= 2;
    }
}

std::optional<std::size_t> 推导三维边长(
    const std::vector<std::uint64_t>& 材料) noexcept {
    if (材料.empty()
        || 材料.size() > (std::numeric_limits<std::size_t>::max)() / 64) {
        return std::nullopt;
    }
    const auto 总位数 = 材料.size() * 64;
    std::size_t 边长 = 4;
    for (;;) {
        if (边长 > (std::numeric_limits<std::size_t>::max)() / 边长) {
            return std::nullopt;
        }
        const auto 平方 = 边长 * 边长;
        if (边长 != 0 && 平方 > (std::numeric_limits<std::size_t>::max)() / 边长) {
            return std::nullopt;
        }
        const auto 当前位数 = 平方 * 边长;
        if (当前位数 == 总位数) return 边长;
        if (当前位数 > 总位数
            || 边长 > (std::numeric_limits<std::size_t>::max)() / 2) {
            return std::nullopt;
        }
        边长 *= 2;
    }
}

std::uint8_t 读取灰度(
    const std::vector<std::uint64_t>& 材料,
    std::size_t 位置) noexcept {
    const auto 位移 = static_cast<unsigned>((位置 % 8) * 8);
    return static_cast<std::uint8_t>((材料[位置 / 8] >> 位移) & 0xFF);
}

void 写入灰度(
    std::vector<std::uint64_t>& 材料,
    std::size_t 位置,
    std::uint8_t 灰度) noexcept {
    const auto 位移 = static_cast<unsigned>((位置 % 8) * 8);
    const auto 掩码 = std::uint64_t{0xFF} << 位移;
    材料[位置 / 8] = (材料[位置 / 8] & ~掩码)
        | (static_cast<std::uint64_t>(灰度) << 位移);
}

bool 二维外圈空白(
    const std::vector<std::uint64_t>& 原始材料,
    std::size_t 边长) noexcept {
    for (std::size_t i = 0; i < 边长; ++i) {
        if (读取二值位(原始材料, i)
            || 读取二值位(原始材料, (边长 - 1) * 边长 + i)
            || 读取二值位(原始材料, i * 边长)
            || 读取二值位(原始材料, i * 边长 + 边长 - 1)) {
            return false;
        }
    }
    return true;
}

std::optional<std::vector<std::uint64_t>> 从原图生成二维面积层(
    const std::vector<std::uint64_t>& 原始材料,
    std::size_t 原始边长,
    std::size_t 目标边长) {
    if (原始边长 < 8 || 目标边长 < 8 || 目标边长 > 原始边长
        || 原始边长 > (std::numeric_limits<std::uint64_t>::max)() / 原始边长) {
        return std::nullopt;
    }
    const auto 目标像素数 = 目标边长 * 目标边长;
    std::vector<std::uint64_t> 结果((目标像素数 + 7) / 8, 0);
    std::size_t 最小X = 原始边长;
    std::size_t 最小Y = 原始边长;
    std::size_t 最大X = 0;
    std::size_t 最大Y = 0;
    bool 有占用 = false;
    for (std::size_t y = 0; y < 原始边长; ++y) {
        for (std::size_t x = 0; x < 原始边长; ++x) {
            if (!读取二值位(原始材料, y * 原始边长 + x)) continue;
            有占用 = true;
            最小X = (std::min)(最小X, x);
            最小Y = (std::min)(最小Y, y);
            最大X = (std::max)(最大X, x);
            最大Y = (std::max)(最大Y, y);
        }
    }
    if (!有占用) return 结果;
    const bool 保留空白外圈 = 二维外圈空白(原始材料, 原始边长);
    const std::size_t 边距 = 保留空白外圈 ? 1 : 0;
    const std::size_t 可用边长 = 目标边长 - 边距 * 2;
    const std::size_t 原始宽 = 最大X - 最小X + 1;
    const std::size_t 原始高 = 最大Y - 最小Y + 1;
    std::size_t 目标宽 = 可用边长;
    std::size_t 目标高 = 可用边长;
    if (原始宽 >= 原始高) {
        目标高 = (std::max)(std::size_t{1},
            (原始高 * 可用边长 + 原始宽 / 2) / 原始宽);
    } else {
        目标宽 = (std::max)(std::size_t{1},
            (原始宽 * 可用边长 + 原始高 / 2) / 原始高);
    }
    const std::size_t 目标起点X = 边距 + (可用边长 - 目标宽) / 2;
    const std::size_t 目标起点Y = 边距 + (可用边长 - 目标高) / 2;
    if (原始宽 > (std::numeric_limits<std::uint64_t>::max)() / 原始高) {
        return std::nullopt;
    }
    const auto 单格总权重 = static_cast<std::uint64_t>(原始宽) * 原始高;
    for (std::size_t 目标Y = 0; 目标Y < 目标高; ++目标Y) {
        const auto 上边界 = 目标Y * 原始高;
        const auto 下边界 = (目标Y + 1) * 原始高;
        const auto 原始Y首 = 上边界 / 目标高;
        const auto 原始Y尾 = 下边界 / 目标高
            + static_cast<std::size_t>(下边界 % 目标高 != 0);
        for (std::size_t 目标X = 0; 目标X < 目标宽; ++目标X) {
            const auto 左边界 = 目标X * 原始宽;
            const auto 右边界 = (目标X + 1) * 原始宽;
            const auto 原始X首 = 左边界 / 目标宽;
            const auto 原始X尾 = 右边界 / 目标宽
                + static_cast<std::size_t>(右边界 % 目标宽 != 0);
            std::uint64_t 占用权重 = 0;
            for (std::size_t 原始Y = 原始Y首; 原始Y < 原始Y尾; ++原始Y) {
                const auto 像素上 = 原始Y * 目标高;
                const auto 像素下 = (原始Y + 1) * 目标高;
                const auto Y权重 = (std::min)(下边界, 像素下)
                    - (std::max)(上边界, 像素上);
                for (std::size_t 原始X = 原始X首; 原始X < 原始X尾; ++原始X) {
                    if (!读取二值位(原始材料,
                        (原始Y + 最小Y) * 原始边长 + 原始X + 最小X)) {
                        continue;
                    }
                    const auto 像素左 = 原始X * 目标宽;
                    const auto 像素右 = (原始X + 1) * 目标宽;
                    const auto X权重 = (std::min)(右边界, 像素右)
                        - (std::max)(左边界, 像素左);
                    占用权重 += static_cast<std::uint64_t>(X权重) * Y权重;
                }
            }
            const auto 灰度 = static_cast<std::uint8_t>(
                static_cast<long double>(占用权重) * 255.0L
                    / static_cast<long double>(单格总权重) + 0.5L);
            写入灰度(结果,
                (目标Y + 目标起点Y) * 目标边长 + 目标X + 目标起点X, 灰度);
        }
    }
    return 结果;
}

std::optional<std::vector<std::vector<std::uint64_t>>> 生成二维比较层级(
    const std::vector<std::uint64_t>& 叶子材料,
    std::size_t 叶子边长) {
    if (叶子边长 < 8 || 叶子边长 % 8 != 0
        || 叶子边长 > (std::numeric_limits<std::size_t>::max)() / 叶子边长) {
        return std::nullopt;
    }
    const auto 叶子位数 = 叶子边长 * 叶子边长;
    if (叶子材料.size() != (叶子位数 + 63) / 64) return std::nullopt;

    std::vector<std::vector<std::uint64_t>> 从根到叶;
    for (std::size_t 目标边长 = 8;; 目标边长 *= 2) {
        auto 当前层 = 从原图生成二维面积层(
            叶子材料, 叶子边长, 目标边长);
        if (!当前层) return std::nullopt;
        从根到叶.push_back(std::move(*当前层));
        if (目标边长 == 叶子边长) break;
        if (目标边长 > 叶子边长 / 2) return std::nullopt;
    }
    return 从根到叶;
}

std::optional<std::int64_t> 计算灰度层相似度(
    const std::vector<std::uint64_t>& 左层,
    const std::vector<std::uint64_t>& 右层,
    std::size_t 像素数) noexcept {
    if (像素数 == 0
        || 像素数 > (std::numeric_limits<std::uint64_t>::max)() / 255
        || 左层.size() != 右层.size()
        || 左层.size() != (像素数 + 7) / 8) {
        return std::nullopt;
    }
    std::uint64_t 总差 = 0;
    for (std::size_t i = 0; i < 像素数; ++i) {
        const auto 左 = 读取灰度(左层, i);
        const auto 右 = 读取灰度(右层, i);
        总差 += 左 >= 右 ? 左 - 右 : 右 - 左;
    }
    const auto 最大总差 = static_cast<std::uint64_t>(像素数) * 255;
    return static_cast<std::int64_t>(10000
        - (总差 * 10000 + 最大总差 / 2) / 最大总差);
}

std::optional<std::int64_t> 比较二维轮廓材料(
    const std::vector<std::uint64_t>& 左材料,
    const std::vector<std::uint64_t>& 右材料) {
    const auto 左边长 = 推导二维边长(左材料);
    const auto 右边长 = 推导二维边长(右材料);
    if (!左边长 || !右边长) return std::nullopt;
    const auto 左层级 = 生成二维比较层级(左材料, *左边长);
    const auto 右层级 = 生成二维比较层级(右材料, *右边长);
    if (!左层级 || !右层级) return std::nullopt;

    const auto 共同层数 = (std::min)(左层级->size(), 右层级->size());
    std::int64_t 相似度 = 10000;
    std::size_t 当前边长 = 8;
    for (std::size_t 层号 = 0; 层号 < 共同层数; ++层号) {
        const auto 当前 = 计算灰度层相似度(
            (*左层级)[层号], (*右层级)[层号], 当前边长 * 当前边长);
        if (!当前) return std::nullopt;
        相似度 = *当前;
        if (相似度 < 5000) return 0;
        当前边长 *= 2;
    }
    return 相似度;
}

std::optional<std::array<std::vector<std::uint64_t>, 3>> 生成体素正交投影(
    const std::vector<std::uint64_t>& 体素,
    std::size_t 边长) {
    if (边长 == 0 || 边长 > (std::numeric_limits<std::size_t>::max)() / 边长) {
        return std::nullopt;
    }
    const auto 投影位数 = 边长 * 边长;
    std::array<std::vector<std::uint64_t>, 3> 投影{
        std::vector<std::uint64_t>((投影位数 + 63) / 64, 0),
        std::vector<std::uint64_t>((投影位数 + 63) / 64, 0),
        std::vector<std::uint64_t>((投影位数 + 63) / 64, 0)};
    for (std::size_t z = 0; z < 边长; ++z) {
        for (std::size_t y = 0; y < 边长; ++y) {
            for (std::size_t x = 0; x < 边长; ++x) {
                const auto 位置 = (z * 边长 + y) * 边长 + x;
                if (!读取二值位(体素, 位置)) continue;
                写入二值位(投影[0], y * 边长 + x); // XY，沿Z投影
                写入二值位(投影[1], z * 边长 + x); // XZ，沿Y投影
                写入二值位(投影[2], z * 边长 + y); // YZ，沿X投影
            }
        }
    }
    return 投影;
}

std::optional<std::int64_t> 比较三维体素投影(
    const std::vector<std::uint64_t>& 左体素,
    const std::vector<std::uint64_t>& 右体素) {
    const auto 左边长 = 推导三维边长(左体素);
    const auto 右边长 = 推导三维边长(右体素);
    if (!左边长 || !右边长) return std::nullopt;
    const auto 左投影 = 生成体素正交投影(左体素, *左边长);
    const auto 右投影 = 生成体素正交投影(右体素, *右边长);
    if (!左投影 || !右投影) return std::nullopt;
    std::uint64_t 总分 = 0;
    for (std::size_t i = 0; i < 3; ++i) {
        auto 左投影边长 = *左边长;
        auto 右投影边长 = *右边长;
        auto 左轮廓 = (*左投影)[i];
        auto 右轮廓 = (*右投影)[i];
        while (左投影边长 < 8) {
            std::vector<std::uint64_t> 放大后(1, 0);
            for (std::size_t y = 0; y < 左投影边长; ++y) {
                for (std::size_t x = 0; x < 左投影边长; ++x) {
                    if (读取二值位(左轮廓, y * 左投影边长 + x)) {
                        for (std::size_t dy = 0; dy < 2; ++dy) {
                            for (std::size_t dx = 0; dx < 2; ++dx) {
                                写入二值位(放大后,
                                    (y * 2 + dy) * (左投影边长 * 2) + x * 2 + dx);
                            }
                        }
                    }
                }
            }
            左轮廓 = std::move(放大后);
            左投影边长 *= 2;
        }
        while (右投影边长 < 8) {
            std::vector<std::uint64_t> 放大后(1, 0);
            for (std::size_t y = 0; y < 右投影边长; ++y) {
                for (std::size_t x = 0; x < 右投影边长; ++x) {
                    if (读取二值位(右轮廓, y * 右投影边长 + x)) {
                        for (std::size_t dy = 0; dy < 2; ++dy) {
                            for (std::size_t dx = 0; dx < 2; ++dx) {
                                写入二值位(放大后,
                                    (y * 2 + dy) * (右投影边长 * 2) + x * 2 + dx);
                            }
                        }
                    }
                }
            }
            右轮廓 = std::move(放大后);
            右投影边长 *= 2;
        }
        const auto 分数 = 比较二维轮廓材料(左轮廓, 右轮廓);
        if (!分数) return std::nullopt;
        总分 += static_cast<std::uint64_t>(*分数);
    }
    return static_cast<std::int64_t>(总分 / 3);
}

std::optional<std::int64_t> 比较二值格材料(
    材料物理类型 类型, const 新特征值信息& 左, const 新特征值信息& 右) {
    if (左.物理类型 != 类型 || 右.物理类型 != 类型) return std::nullopt;
    const auto* 左位图 = std::get_if<std::vector<std::uint64_t>>(&左.材料);
    const auto* 右位图 = std::get_if<std::vector<std::uint64_t>>(&右.材料);
    if (!左位图 || !右位图) return std::nullopt;

    const auto 比较用位图 = [类型](const std::vector<std::uint64_t>& 原值,
                                std::vector<std::uint64_t>& 展开)
        -> const std::vector<std::uint64_t>& {
        const auto 字数 = 特征值内部::解析全零格字数(类型, 原值);
        if (!字数) return 原值;
        展开.resize(*字数);
        return 展开;
    };
    std::vector<std::uint64_t> 左展开, 右展开;
    const auto& 左材料 = 比较用位图(*左位图, 左展开);
    const auto& 右材料 = 比较用位图(*右位图, 右展开);
    return 类型 == 材料物理类型::二维二值格
        ? 比较二维轮廓材料(左材料, 右材料)
        : 比较三维体素投影(左材料, 右材料);
}

std::uint64_t I64有序编码(std::int64_t 值) noexcept {
    return std::bit_cast<std::uint64_t>(值) ^ (std::uint64_t{1} << 63);
}

std::int64_t I64有序编码还原(std::uint64_t 值) noexcept {
    return std::bit_cast<std::int64_t>(值 ^ (std::uint64_t{1} << 63));
}

long double I64区间测度(const 特征概念I64闭区间& 区间) noexcept {
    const auto 下界 = I64有序编码(区间.下界);
    const auto 上界 = I64有序编码(区间.上界);
    const auto 差值 = 上界 - 下界;
    return 差值 == (std::numeric_limits<std::uint64_t>::max)()
        ? 18446744073709551616.0L
        : static_cast<long double>(差值 + 1);
}

long double I64区间集合测度(
    const std::vector<特征概念I64闭区间>& 值域) noexcept {
    long double 总量 = 0;
    for (const auto& 区间 : 值域) {
        总量 += I64区间测度(区间);
    }
    return 总量;
}

long double I64区间集合交集测度(
    const std::vector<特征概念I64闭区间>& 左值域,
    const std::vector<特征概念I64闭区间>& 右值域) noexcept {
    long double 总量 = 0;
    std::size_t 左位置 = 0;
    std::size_t 右位置 = 0;
    while (左位置 < 左值域.size() && 右位置 < 右值域.size()) {
        const auto 下界 = (std::max)(
            左值域[左位置].下界, 右值域[右位置].下界);
        const auto 上界 = (std::min)(
            左值域[左位置].上界, 右值域[右位置].上界);
        if (下界 <= 上界) {
            总量 += I64区间测度({下界, 上界});
        }
        if (左值域[左位置].上界 < 右值域[右位置].上界) {
            ++左位置;
        } else {
            ++右位置;
        }
    }
    return 总量;
}

std::optional<std::int64_t> 测度转重叠度(
    long double 左测度,
    long double 右测度,
    long double 交集测度) noexcept {
    const auto 并集测度 = 左测度 + 右测度 - 交集测度;
    if (!(并集测度 > 0.0L) || 交集测度 < 0.0L) return std::nullopt;
    const auto 比例 = (std::max)(0.0L,
        (std::min)(1.0L, 交集测度 / 并集测度));
    return static_cast<std::int64_t>(比例 * 10000.0L + 0.5L);
}

std::optional<std::int64_t> 计算值域重叠度(
    const 特征概念值域& 左值域,
    const 特征概念值域& 右值域) noexcept {
    if (左值域 == 右值域) return 10000;
    if (std::holds_alternative<特征概念全材料值域>(左值域)
        || std::holds_alternative<特征概念全材料值域>(右值域)) {
        return std::nullopt;
    }
    if (const auto* 左I64 =
        std::get_if<std::vector<特征概念I64闭区间>>(&左值域)) {
        const auto* 右I64 =
            std::get_if<std::vector<特征概念I64闭区间>>(&右值域);
        if (!右I64) return std::nullopt;
        return 测度转重叠度(
            I64区间集合测度(*左I64),
            I64区间集合测度(*右I64),
            I64区间集合交集测度(*左I64, *右I64));
    }
    if (const auto* 左节点 =
        std::get_if<std::vector<稳定编码>>(&左值域)) {
        const auto* 右节点 = std::get_if<std::vector<稳定编码>>(&右值域);
        if (!右节点 || 左节点->empty() || 右节点->empty()) return std::nullopt;
        std::size_t 交集数量 = 0;
        std::size_t 左位置 = 0;
        std::size_t 右位置 = 0;
        while (左位置 < 左节点->size() && 右位置 < 右节点->size()) {
            if ((*左节点)[左位置] == (*右节点)[右位置]) {
                ++交集数量;
                ++左位置;
                ++右位置;
            } else if ((*左节点)[左位置].值 < (*右节点)[右位置].值) {
                ++左位置;
            } else {
                ++右位置;
            }
        }
        return 测度转重叠度(
            static_cast<long double>(左节点->size()),
            static_cast<long double>(右节点->size()),
            static_cast<long double>(交集数量));
    }

    const auto* 左结构 = std::get_if<特征概念结构化I64值域>(&左值域);
    const auto* 右结构 = std::get_if<特征概念结构化I64值域>(&右值域);
    if (!左结构 || !右结构
        || 左结构->分量.size() != 右结构->分量.size()
        || 左结构->分量.empty()) {
        return std::nullopt;
    }
    long double 交占左比例 = 1.0L;
    long double 交占右比例 = 1.0L;
    for (std::size_t i = 0; i < 左结构->分量.size(); ++i) {
        const auto& 左分量 = 左结构->分量[i];
        const auto& 右分量 = 右结构->分量[i];
        if (左分量.角色 != 右分量.角色 || 左分量.单位 != 右分量.单位) {
            return std::nullopt;
        }
        const auto 左测度 = I64区间集合测度(左分量.值域);
        const auto 右测度 = I64区间集合测度(右分量.值域);
        const auto 交集测度 = I64区间集合交集测度(
            左分量.值域, 右分量.值域);
        if (!(左测度 > 0.0L) || !(右测度 > 0.0L)) return std::nullopt;
        if (!(交集测度 > 0.0L)) return 0;
        交占左比例 *= 交集测度 / 左测度;
        交占右比例 *= 交集测度 / 右测度;
    }
    if (!(交占左比例 > 0.0L) || !(交占右比例 > 0.0L)) return 0;
    const auto 分母 = 1.0L / 交占左比例 + 1.0L / 交占右比例 - 1.0L;
    if (!(分母 >= 1.0L)) return std::nullopt;
    const auto 比例 = (std::max)(0.0L, (std::min)(1.0L, 1.0L / 分母));
    return static_cast<std::int64_t>(比例 * 10000.0L + 0.5L);
}

std::optional<std::int64_t> 取得I64值域代表值(
    const std::vector<特征概念I64闭区间>& 值域) noexcept {
    std::uint64_t 总量 = 0;
    bool 全I64域数量 = false;
    for (const auto& 区间 : 值域) {
        const auto 差值 = I64有序编码(区间.上界) - I64有序编码(区间.下界);
        if (差值 == (std::numeric_limits<std::uint64_t>::max)()) {
            全I64域数量 = true;
            break;
        }
        const auto 长度 = 差值 + 1;
        if (总量 > (std::numeric_limits<std::uint64_t>::max)() - 长度) {
            全I64域数量 = true;
            break;
        }
        总量 += 长度;
    }
    if (!全I64域数量 && 总量 == 0) return std::nullopt;
    std::uint64_t 位置 = 全I64域数量
        ? ((std::numeric_limits<std::uint64_t>::max)() >> 1)
        : (总量 - 1) / 2;
    for (const auto& 区间 : 值域) {
        const auto 下界 = I64有序编码(区间.下界);
        const auto 差值 = I64有序编码(区间.上界) - 下界;
        if (差值 == (std::numeric_limits<std::uint64_t>::max)()
            || 位置 <= 差值) {
            return I64有序编码还原(下界 + 位置);
        }
        位置 -= 差值 + 1;
    }
    return std::nullopt;
}

新特征比较状态 映射概念规则状态(特征概念规则状态 状态) noexcept {
    switch (状态) {
    case 特征概念规则状态::已完成:
    case 特征概念规则状态::无变化:
        return 新特征比较状态::已完成;
    case 特征概念规则状态::入口拒绝:
        return 新特征比较状态::入口拒绝;
    case 特征概念规则状态::材料类型不相容:
        return 新特征比较状态::材料类型不相容;
    case 特征概念规则状态::值不存在:
        return 新特征比较状态::值不存在;
    case 特征概念规则状态::规则不支持:
        return 新特征比较状态::规则不支持;
    case 特征概念规则状态::资源失败:
        return 新特征比较状态::资源失败;
    case 特征概念规则状态::前提已变化:
        return 新特征比较状态::前提已变化;
    case 特征概念规则状态::内部不一致:
        return 新特征比较状态::结构不一致;
    case 特征概念规则状态::成员归属未知:
        return 新特征比较状态::材料不足;
    default:
        break;
    }
    return 新特征比较状态::结构不一致;
}

struct 同类型特征概念上下文 final {
    特征概念信息 左;
    特征概念信息 右;
    稳定编码 特征类型根;
};

新特征比较状态 读取同类型特征概念(
    稳定编码 左概念节点,
    稳定编码 右概念节点,
    概念_特征类& 特征概念服务,
    std::optional<同类型特征概念上下文>& 上下文) {
    if (!有效(左概念节点) || !有效(右概念节点)) {
        return 新特征比较状态::入口拒绝;
    }
    auto 左 = 特征概念服务.获取特征概念(左概念节点);
    auto 右 = 特征概念服务.获取特征概念(右概念节点);
    if (!左 || !右) return 新特征比较状态::概念不存在;
    const auto 定位 = 特征概念服务.比较单特征概念(
        左概念节点, 右概念节点);
    if (定位.状态 != 特征概念规则状态::已完成) {
        return 映射概念规则状态(定位.状态);
    }
    if (!定位.关系) return 新特征比较状态::结构不一致;
    if (*定位.关系 == 单特征概念关系::无可比关系
        || !定位.特征类型根) {
        return 新特征比较状态::概念不相容;
    }
    if (左->材料类型 != 右->材料类型) {
        return 新特征比较状态::材料类型不相容;
    }
    if (左->单位 != 右->单位) return 新特征比较状态::单位不相容;
    if (左->比较规则 != 右->比较规则) {
        return 新特征比较状态::结构不一致;
    }
    上下文 = 同类型特征概念上下文{std::move(*左), std::move(*右), *定位.特征类型根};
    return 新特征比较状态::已完成;
}

新特征比较结果 比较双准确值(
    稳定编码 比较概念节点,
    稳定编码 特征类型根,
    const 新特征准确值& 左值,
    const 新特征准确值& 右值,
    新_特征值类& 特征值服务,
    概念_特征类& 特征概念服务) {
    新特征比较结果 结果;
    结果.材料 = 新特征比较材料::双准确值;
    const auto 概念 = 特征概念服务.获取特征概念(比较概念节点);
    const auto 根概念 = 特征概念服务.获取特征概念(特征类型根);
    if (!概念 || !根概念) {
        结果.状态 = 新特征比较状态::概念不存在;
        return 结果;
    }
    if (概念->材料类型 != 根概念->材料类型
        || 概念->单位 != 根概念->单位) {
        结果.状态 = 新特征比较状态::结构不一致;
        return 结果;
    }
    if (!准确值材料类型相容(
        概念->材料类型, 左值, 特征值服务)
        || !准确值材料类型相容(
            概念->材料类型, 右值, 特征值服务)) {
        结果.状态 = 新特征比较状态::材料类型不相容;
        return 结果;
    }

    const auto 先天类型 = 特征概念服务.获取先天特征概念();
    const bool 服务集合规则 = 概念->比较规则
        == 特征概念比较规则::服务任务集合身份判等;
    const bool 服务集合类型 = 先天类型 && 特征类型根 == 先天类型->服务任务集合;
    const bool 需求集合规则 = 概念->比较规则 == 特征概念比较规则::需求集合身份判等;
    const bool 需求集合类型 = 先天类型 && 特征类型根 == 先天类型->服务对象需求集合;
    const bool 存在集合规则 = 概念->比较规则 == 特征概念比较规则::存在集合身份判等;
    if (服务集合规则 || 服务集合类型 || 需求集合规则 || 需求集合类型 || 存在集合规则
        || 概念->比较规则 == 特征概念比较规则::消息集合身份判等 || 概念->比较规则 == 特征概念比较规则::概念集合身份判等) {
        if (服务集合规则 != 服务集合类型 || 需求集合规则 != 需求集合类型
            || 根概念->比较规则 != 概念->比较规则
            || 概念->材料类型 != 特征概念材料物理类型::U64数组
            || 概念->单位) {
            结果.状态 = 新特征比较状态::结构不一致;
            return 结果;
        }
        const auto 判等 = 特征概念服务.执行比较规则(
            概念->材料类型, 概念->比较规则, 左值, 右值, 特征值服务);
        if (判等.状态 != 特征概念规则状态::已完成 || !判等.相等) {
            结果.状态 = 判等.状态 == 特征概念规则状态::已完成
                ? 新特征比较状态::结构不一致 : 映射概念规则状态(判等.状态);
            return 结果;
        }
        结果.数值类型 = 新特征比较数值类型::精确判等;
        结果.比较值 = *判等.相等 ? 10000 : 0;
        结果.状态 = 新特征比较状态::已完成;
        return 结果;
    }

    if (概念->材料类型 == 特征概念材料物理类型::I64标量) {
        const auto* 左I64 = std::get_if<std::int64_t>(&左值);
        const auto* 右I64 = std::get_if<std::int64_t>(&右值);
        结果.数值类型 = 新特征比较数值类型::有向差值;
        结果.比较值 = 计算饱和有向差值(*左I64, *右I64);
        结果.状态 = 新特征比较状态::已完成;
        return 结果;
    }

    const auto* 左节点 = std::get_if<稳定编码>(&左值);
    const auto* 右节点 = std::get_if<稳定编码>(&右值);
    const auto 左信息 = 特征值服务.获取特征值(*左节点);
    const auto 右信息 = 特征值服务.获取特征值(*右节点);
    if (!左信息 || !右信息) {
        结果.状态 = 新特征比较状态::值不存在;
        return 结果;
    }

    if (概念->材料类型 == 特征概念材料物理类型::I64数组) {
        const auto 左抽象 = 特征概念服务.查找值对应的最具体概念(
            特征类型根, 左值, 根概念->单位, 特征值服务);
        const auto 右抽象 = 特征概念服务.查找值对应的最具体概念(
            特征类型根, 右值, 根概念->单位, 特征值服务);
        if (左抽象.状态 == 特征概念查找状态::已找到
            && 右抽象.状态 == 特征概念查找状态::已找到
            && 左抽象.概念节点 && 右抽象.概念节点) {
            const auto 抽象关系 = 特征概念服务.比较单特征概念(
                *左抽象.概念节点, *右抽象.概念节点);
            if (抽象关系.状态 != 特征概念规则状态::已完成
                || !抽象关系.关系) {
                结果.状态 = 映射概念规则状态(抽象关系.状态);
                return 结果;
            }
            结果.抽象概念关系 = *抽象关系.关系;
            结果.抽象共同上位 = 抽象关系.最近共同上位;
        } else if ((左抽象.状态 != 特征概念查找状态::未找到
                && 左抽象.状态 != 特征概念查找状态::匹配冲突)
            || (右抽象.状态 != 特征概念查找状态::未找到
                && 右抽象.状态 != 特征概念查找状态::匹配冲突)) {
            结果.状态 = 新特征比较状态::结构不一致;
            return 结果;
        }
    }

    结果.数值类型 = 新特征比较数值类型::相似度;
    if (左信息->材料 == 右信息->材料) {
        结果.比较值 = 10000;
        结果.状态 = 新特征比较状态::已完成;
        return 结果;
    }
    // 普通有序材料不采用集合身份或编码差值；完整材料不同即为零相似度。
    if (概念->材料类型 == 特征概念材料物理类型::UTF8字符串
        || (概念->材料类型 == 特征概念材料物理类型::U64数组
            && 概念->比较规则 == 特征概念比较规则::完整材料精确)) {
        结果.比较值 = 0;
        结果.状态 = 新特征比较状态::已完成;
        return 结果;
    }
    if (概念->材料类型 == 特征概念材料物理类型::I64数组) {
        const auto* 结构化 =
            std::get_if<特征概念结构化I64值域>(&概念->值域);
        const auto* 左数组 =
            std::get_if<std::vector<std::int64_t>>(&左信息->材料);
        const auto* 右数组 =
            std::get_if<std::vector<std::int64_t>>(&右信息->材料);
        if (!结构化 || !左数组 || !右数组
            || 左数组->size() != 结构化->分量.size()
            || 右数组->size() != 结构化->分量.size()) {
            结果.比较值 = -1;
            结果.状态 = 新特征比较状态::已完成;
            return 结果;
        }
        const auto 先天 = 特征概念服务.获取先天特征概念();
        结果.比较值 = 先天 && 特征类型根 == 先天->RGB颜色
            ? 计算RGB相似度(*左数组, *右数组).value_or(-1)
            : 计算多维相似度(*左数组, *右数组).value_or(-1);
        结果.状态 = 新特征比较状态::已完成;
        return 结果;
    }
    if (概念->材料类型 == 特征概念材料物理类型::二维二值格) {
        结果.比较值 = 比较二值格材料(
            材料物理类型::二维二值格, *左信息, *右信息).value_or(-1);
        结果.状态 = 新特征比较状态::已完成;
        return 结果;
    }
    if (概念->材料类型 == 特征概念材料物理类型::三维二值格) {
        结果.比较值 = 比较二值格材料(
            材料物理类型::三维二值格, *左信息, *右信息).value_or(-1);
        结果.状态 = 新特征比较状态::已完成;
        return 结果;
    }
    结果.比较值 = -1;
    结果.状态 = 新特征比较状态::已完成;
    return 结果;
}

std::optional<std::int64_t> 计算节点材料接近度(
    稳定编码 特征类型根,
    特征概念材料物理类型 材料类型,
    稳定编码 左值节点,
    稳定编码 右值节点,
    新_特征值类& 特征值服务,
    概念_特征类& 特征概念服务) {
    const auto 根概念 = 特征概念服务.获取特征概念(特征类型根);
    const auto 先天 = 特征概念服务.获取先天特征概念();
    if (!根概念) return std::nullopt;
    if (根概念->比较规则 == 特征概念比较规则::服务任务集合身份判等
        || (根概念->比较规则 == 特征概念比较规则::需求集合身份判等 || 根概念->比较规则 == 特征概念比较规则::存在集合身份判等 || 根概念->比较规则 == 特征概念比较规则::消息集合身份判等 || 根概念->比较规则 == 特征概念比较规则::概念集合身份判等)
        || (先天 && (特征类型根 == 先天->服务任务集合
            || 特征类型根 == 先天->服务对象需求集合))) {
        if (根概念->材料类型 != 材料类型) return std::nullopt;
        const auto 比较 = 比较双准确值(特征类型根, 特征类型根,
            新特征准确值{左值节点}, 新特征准确值{右值节点},
            特征值服务, 特征概念服务);
        return 比较.状态 == 新特征比较状态::已完成
            ? 比较.比较值 : std::nullopt;
    }
    const auto 期望类型 = 转换特征值材料类型(材料类型);
    const auto 左信息 = 特征值服务.获取特征值(左值节点);
    const auto 右信息 = 特征值服务.获取特征值(右值节点);
    if (!期望类型 || !左信息 || !右信息
        || 左信息->物理类型 != *期望类型
        || 右信息->物理类型 != *期望类型) {
        return std::nullopt;
    }
    if (左信息->材料 == 右信息->材料) return 10000;
    if (材料类型 == 特征概念材料物理类型::UTF8字符串) return 0;

    if (材料类型 == 特征概念材料物理类型::I64数组) {
        const auto* 左数组 =
            std::get_if<std::vector<std::int64_t>>(&左信息->材料);
        const auto* 右数组 =
            std::get_if<std::vector<std::int64_t>>(&右信息->材料);
        if (!左数组 || !右数组 || 左数组->size() != 右数组->size()) {
            return std::nullopt;
        }
        const auto 先天 = 特征概念服务.获取先天特征概念();
        return 先天 && 特征类型根 == 先天->RGB颜色
            ? 计算RGB相似度(*左数组, *右数组)
            : 计算多维相似度(*左数组, *右数组);
    }
    if (材料类型 == 特征概念材料物理类型::二维二值格) {
        return 比较二值格材料(材料物理类型::二维二值格, *左信息, *右信息);
    }
    if (材料类型 == 特征概念材料物理类型::三维二值格) {
        return 比较二值格材料(材料物理类型::三维二值格, *左信息, *右信息);
    }
    return std::nullopt;
}

void 回滚字段和节点(
    稳定编码 节点, const std::vector<稳定编码>& 字段关系组) noexcept {
    for (auto 位置 = 字段关系组.rbegin(); 位置 != 字段关系组.rend(); ++位置) {
        全局基础数据集.删除字段(*位置);
    }
    全局基础数据集.删除节点(节点);
}

} // namespace

struct 新特征I64更新准备::实现 final {
    enum class 阶段 { 未提交, 提交中, 已证零发布, 核心已发布, 空核心已复核, 已收尾, 已关闭 };
    新_特征类* owner = nullptr;
    std::thread::id 线程 = std::this_thread::get_id();
    阶段 当前阶段 = 阶段::未提交;
    稳定编码 目标;
    新特征准确值 新值 = std::int64_t{0};
    std::map<稳定编码, 新特征信息> 原特征组;
    std::map<稳定编码, 新特征信息> 核心预期组;
    std::map<稳定编码, 新特征信息> 完成特征组;
    std::vector<基础联合节点快照> 联合预期;
    std::vector<基础联合节点快照> 原概念结构;
    std::optional<特征概念信息> 原概念引用定义;
    std::optional<正式结构概念信息> 原信息存在引用范围;
    std::vector<std::pair<特征概念定义保护信息, 稳定编码>> 原信息存在引用根链;
    std::optional<基础封存追加片段> 核心片段;
    std::optional<基础片段发布回执> 核心回执;
    std::vector<基础封存追加片段> 必需附加片段;
    稳定编码 活动既有记录;
    std::optional<std::size_t> 活动新记录索引;
    std::size_t 新记录数量 = 0;
    struct 记录预期 final {
        稳定编码 持有特征, 所属特征;
        新特征准确值 值 = std::int64_t{0};
        std::int64_t 次数 = 0;
        std::variant<稳定编码, 基础组内节点引用> 引用;
    };
    std::vector<记录预期> 完整记录预期;
    bool 物理规范化 = false;
    bool 当前值设置专用 = false;
    bool 概念集合实时 = false;
    bool 信息对象实时 = false;
    稳定编码 候选类型根;
    新特征值添加结果 业务结果;
    新特征值添加结果 完成结果;

    void 核对线程() const noexcept {
        if (线程 != std::this_thread::get_id())
            特征联合更新故障(L"联合更新准备不得跨线程使用、移动或析构");
    }
    void 释放占用() noexcept {
        for (auto it = 联合更新占用表.begin(); it != 联合更新占用表.end();) {
            if (it->second == this) it = 联合更新占用表.erase(it);
            else ++it;
        }
        当前阶段 = 阶段::已关闭;
    }
    void 析构退出() noexcept {
        核对线程();
        if (当前阶段 == 阶段::已关闭) return;
        if (当前阶段 != 阶段::未提交 && 当前阶段 != 阶段::已证零发布)
            特征联合更新故障(L"联合更新已经发布但未完整结束，禁止静默释放占用");
        释放占用();
    }
};

struct 新特征当前值组准备::实现 final {
    新_特征类* owner = nullptr;
    std::thread::id 线程 = std::this_thread::get_id();
    std::unique_lock<std::recursive_mutex> 锁{新特征互斥};
    std::vector<新特征I64更新准备> 项组;
    enum class 阶段 { 未提交, 已证零发布, 已发布, 已完成, 已关闭 } 当前阶段 = 阶段::未提交;
    void 核对线程() const noexcept {
        if (线程 != std::this_thread::get_id()) 特征联合更新故障(L"当前值组凭据不得跨线程使用或析构");
    }
    ~实现() noexcept {
        核对线程();
        if (当前阶段 != 阶段::未提交 && 当前阶段 != 阶段::已证零发布 && 当前阶段 != 阶段::已关闭)
            特征联合更新故障(L"当前值组已发布但未完整结束，不能静默释放");
    }
};
新特征当前值组准备::新特征当前值组准备(std::unique_ptr<实现> p) noexcept : 实现_(std::move(p)) {}
新特征当前值组准备::~新特征当前值组准备() noexcept = default;
新特征当前值组准备::新特征当前值组准备(新特征当前值组准备&& p) noexcept {
    if (p.实现_) p.实现_->核对线程();
    实现_ = std::move(p.实现_);
}
新特征当前值组准备& 新特征当前值组准备::operator=(新特征当前值组准备&& p) noexcept {
    if (实现_) 实现_->核对线程();
    if (p.实现_) p.实现_->核对线程();
    if (this != &p) 实现_ = std::move(p.实现_);
    return *this;
}

struct 新特征引用集合更新准备::实现 final {
    explicit 实现(新特征I64更新准备&& 内容) noexcept : 核心(std::move(内容)) {}
    新特征I64更新准备 核心;
};
struct 新特征存在引用更新准备::实现 final {
    explicit 实现(新特征I64更新准备&& x) noexcept : 核心(std::move(x)) {}
    新特征I64更新准备 核心;
};
新特征存在引用更新准备::新特征存在引用更新准备(std::unique_ptr<实现> x) noexcept : 实现_(std::move(x)) {}
新特征存在引用更新准备::新特征存在引用更新准备(新特征存在引用更新准备&&) noexcept = default;
新特征存在引用更新准备& 新特征存在引用更新准备::operator=(新特征存在引用更新准备&&) noexcept = default;
新特征存在引用更新准备::~新特征存在引用更新准备() noexcept = default;
void 新_特征类::装配存在成员身份读取接口(const 特征存在成员读取接口& x) noexcept {
    std::lock_guard 锁(新特征互斥);
    if (存在成员身份读取接口_ && 存在成员身份读取接口_ != &x)
        特征联合更新故障(L"存在身份读取接口不得替换");
    存在成员身份读取接口_ = &x;
}
新特征存在引用准备结果 新_特征类::准备顶层存在引用更新(稳定编码 f, 稳定编码 e, bool 同组状态) noexcept {
    try {
        auto core = 准备顶层准确值更新(f, 新特征准确值{e}, false, nullptr, true);
        if (同组状态 && core.准备) {
            auto& 业务 = *core.准备->实现_;
            const auto FC = 业务.原特征组.at(f).特征概念节点;
            const auto 定义 = 特征概念服务_.获取特征概念(FC);
            if (!定义 || 定义->材料类型 != 特征概念材料物理类型::存在节点引用)
                return {新特征I64准备状态::预期已变化, {}};
            // 发布前仍使用核心的完整预期；状态已发表后只核对概念业务定义。
            业务.原概念引用定义 = *定义;
        }
        新特征存在引用准备结果 out;
        out.状态 = core.状态;
        if (core.准备) out.准备 = 新特征存在引用更新准备{
            std::make_unique<新特征存在引用更新准备::实现>(std::move(*core.准备))};
        return out;
    } catch (const std::bad_alloc&) { return {新特征I64准备状态::资源失败, {}}; }
    catch (const std::length_error&) { return {新特征I64准备状态::资源失败, {}}; }
    catch (...) { 特征联合更新故障(L"存在引用准备句柄建立失败"); }
}
新特征I64提交结果 新_特征类::提交顶层存在引用更新(新特征存在引用更新准备& p,
    const std::vector<基础封存追加片段>& x) noexcept {
    if (!p.实现_) 特征联合更新故障(L"存在引用提交缺少凭据");
    return 提交顶层I64更新(p.实现_->核心, x);
}
基础持久追加结果 新_特征类::提交持久顶层存在引用更新(
    新特征存在引用更新准备& 准备,
    const 基础持久运行包::视图& 预期,
    const std::vector<基础封存追加片段>& 附加片段组) noexcept {
    using 持久状态 = 基础持久状态;
    using 阶段 = 新特征I64更新准备::实现::阶段;
    try {
        std::unique_lock 锁(新特征互斥);
        if (!准备.实现_ || !准备.实现_->核心.实现_)
            特征联合更新故障(L"持久存在引用提交缺少准备凭据");
        auto& 内容 = *准备.实现_->核心.实现_;
        const auto 核对凭据 = [&](阶段 预期阶段) {
            内容.核对线程();
            if (内容.owner != this || 内容.当前阶段 != 预期阶段)
                特征联合更新故障(L"持久存在引用提交的所有者或阶段不符");
            for (const auto& 项 : 内容.原特征组) {
                const auto it = 联合更新占用表.find(项.first);
                if (it == 联合更新占用表.end() || it->second != &内容)
                    特征联合更新故障(L"持久存在引用提交的占用凭据丢失");
            }
        };
        核对凭据(阶段::未提交);

        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        const auto 原视图 = 预期;
        if (!内容.核心片段 || !会话 || !原视图) {
            内容.释放占用();
            return {持久状态::入口拒绝};
        }
        if (会话->读取() != 原视图) {
            内容.释放占用();
            return {持久状态::前提已变化};
        }

        std::vector<基础封存追加片段> 片段组;
        try {
            const auto 容量 = 片段组.max_size();
            if (附加片段组.size() >= 容量
                || 内容.必需附加片段.size() > 容量 - 1 - 附加片段组.size()) {
                内容.释放占用();
                return {持久状态::资源失败};
            }
            片段组.reserve(1 + 附加片段组.size() + 内容.必需附加片段.size());
            片段组.push_back(*内容.核心片段);
            片段组.insert(片段组.end(), 附加片段组.begin(), 附加片段组.end());
            片段组.insert(片段组.end(), 内容.必需附加片段.begin(), 内容.必需附加片段.end());
        } catch (const std::bad_alloc&) {
            内容.释放占用();
            return {持久状态::资源失败};
        } catch (const std::length_error&) {
            内容.释放占用();
            return {持久状态::资源失败};
        }

        内容.当前阶段 = 阶段::提交中;
        锁.unlock();
        auto 结果 = 会话->提交追加(原视图, 片段组);
        锁.lock();
        核对凭据(阶段::提交中);

        if (结果.持久状态 != 持久状态::已提交) {
            if (结果.持久状态 == 持久状态::无变化)
                结果.回执组.clear(); // 草稿回执不代表事实已经发布。
            if (!结果.回执组.empty() || 结果.持久状态 == 持久状态::内部不一致)
                特征联合更新故障(L"持久存在引用提交返回异常回执或内部不一致");
            内容.释放占用(); // 发布结果未知由持久会话保留，不能进入零写或完成阶段。
            return 结果;
        }

        if (结果.结构状态 != 基础节点组追加状态::已完成 || 结果.回执组.size() != 片段组.size())
            特征联合更新故障(L"持久存在引用提交的正式回执不完整");
        for (std::size_t i = 0; i < 片段组.size(); ++i) {
            if (!结果.回执组[i].对应片段(片段组[i]))
                特征联合更新故障(L"持久存在引用提交的正式回执顺序或身份不符");
        }
        内容.核心回执 = 结果.回执组.front();
        内容.当前阶段 = 阶段::核心已发布;
        return 结果;
    } catch (...) {
        特征联合更新故障(L"持久存在引用提交出现未预期工程异常");
    }
}

新特征值添加结果 新_特征类::完成顶层存在引用更新(新特征存在引用更新准备& p) noexcept {
    if (!p.实现_) 特征联合更新故障(L"存在引用完成缺少凭据");
    return 完成顶层I64更新(p.实现_->核心);
}
void 新_特征类::结束顶层存在引用更新(新特征存在引用更新准备& p) noexcept {
    if (!p.实现_) 特征联合更新故障(L"存在引用结束缺少凭据");
    结束顶层I64更新(p.实现_->核心);
}
void 新_特征类::取消顶层存在引用更新(新特征存在引用更新准备& p) noexcept {
    if (p.实现_) 取消顶层I64更新(p.实现_->核心);
}
struct 新特征概念引用更新准备::实现 final {
    explicit 实现(新特征I64更新准备&& x) noexcept : 核心(std::move(x)) {}
    新特征I64更新准备 核心;
};
新特征概念引用更新准备::新特征概念引用更新准备(std::unique_ptr<实现> x) noexcept : 实现_(std::move(x)) {}
新特征概念引用更新准备::新特征概念引用更新准备(新特征概念引用更新准备&&) noexcept = default;
新特征概念引用更新准备& 新特征概念引用更新准备::operator=(新特征概念引用更新准备&&) noexcept = default;
新特征概念引用更新准备::~新特征概念引用更新准备() noexcept = default;

bool 新_特征类::装配正式概念引用读取接口(const 概念_存在类* 范围读取,
    std::span<const 正式概念身份读取接口* const> 身份组) noexcept {
    try {
        std::lock_guard 锁(新特征互斥);
        if (!范围读取 && 身份组.empty()) {
            for (const auto& [节点, 占用] : 联合更新占用表) {
                (void)节点;
                if (static_cast<const 新特征I64更新准备::实现*>(占用)->owner == this) return false;
            }
            if (!特征概念服务_.装配概念身份范围读取(nullptr)) return false;
            概念身份读取接口组_.clear(); 概念范围读取接口_ = nullptr;
            return true;
        }
        if (!范围读取 || 身份组.empty()) return false;
        std::set<const 正式概念身份读取接口*> 唯一;
        for (const auto* x : 身份组) if (!x || !唯一.insert(x).second) return false;
        if (!唯一.contains(&特征概念服务_) || !唯一.contains(范围读取)) return false;
        std::vector<const 正式概念身份读取接口*> 新组(身份组.begin(), 身份组.end());
        if (概念范围读取接口_)
            return 概念范围读取接口_ == 范围读取 && 概念身份读取接口组_ == 新组;
        if (!特征概念服务_.装配概念身份范围读取(范围读取)) return false;
        概念身份读取接口组_.swap(新组); 概念范围读取接口_ = 范围读取;
        return true;
    } catch (const std::bad_alloc&) { return false; }
    catch (const std::length_error&) { return false; }
    catch (...) { 特征联合更新故障(L"正式概念引用读取装配工程异常"); }
}

void 新_特征类::装配信息对象身份读取接口(const 新信息对象身份读取接口* reader) noexcept {
    std::lock_guard 锁(新特征互斥);
    if (信息对象身份读取接口_ && reader && 信息对象身份读取接口_ != reader)
        特征联合更新故障(L"信息对象身份reader不得在运行中替换");
    信息对象身份读取接口_ = reader;
}
std::optional<新信息引用范围投影> 新_特征类::读取信息对象范围投影(const 特征概念信息& 定义) const {
    if (!是信息存在引用形状(定义)) return std::nullopt;
    if (!概念范围读取接口_) return std::nullopt;
    const auto& 域 = std::get<特征概念信息引用值域>(定义.值域);
    const auto 读 = 概念范围读取接口_->读取当前基础范围概念(域.内容概念);
    if (读.状态 == 新基础范围读取状态::资源失败) throw std::bad_alloc{};
    if (读.状态 == 新基础范围读取状态::依赖未就绪)
        throw std::runtime_error("information range schema not ready");
    if (读.状态 != 新基础范围读取状态::已读取 || !读.定义) return std::nullopt;
    const auto& d = *读.定义;
    if (!d.引用参数.empty()) return std::nullopt;
    if (d.原语 == 基础概念原语::正式信息身份 && d.整数参数.empty())
        return 新信息引用范围投影{域.内容概念, 新信息引用范围形状::正式信息身份};
    if (d.原语 == 基础概念原语::具名领域身份 && d.整数参数 == std::vector<std::int64_t>{17})
        return 新信息引用范围投影{域.内容概念, 新信息引用范围形状::词典材料身份};
    if (d.原语 == 基础概念原语::具名领域身份 && d.整数参数 == std::vector<std::int64_t>{18})
        return 新信息引用范围投影{域.内容概念, 新信息引用范围形状::语言分界材料身份};
    return std::nullopt;
}
新特征信息 新_特征类::读取信息对象引用实例(稳定编码 F, const 特征概念信息& 定义) const {
    // 特征owner已有互斥覆盖F及本族历史；只解码当前材料，不逐历史回调Q/E reader。
    const auto 读 = 全局基础数据集.查询节点组完整结构({F});
    if (读.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (读.状态 != 基础结构操作状态::已完成 || 读.节点组.size() != 1 || !读.节点组[0].快照)
        throw std::runtime_error("information-reference feature unavailable");
    const auto& 当前 = *读.节点组[0].快照;
    新特征信息 结果; 结果.节点 = F; 结果.特征概念节点 = 定义.节点;
    for (const auto& f : 当前.结构.字段组) {
        if (f.字段节点 != 当前值字段 && f.字段节点 != 标准值字段) continue;
        const auto* n = std::get_if<稳定编码>(&f.内容);
        if (!n || !有效(*n)) 特征联合更新故障(L"信息对象准确值不是有效引用");
        auto& 值 = f.字段节点 == 当前值字段 ? 结果.当前值 : 结果.标准值;
        if (值) 特征联合更新故障(L"信息对象准确值字段重复");
        值 = 新特征准确值{*n};
    }
    const auto 历史 = 读取历史值命中记录(F);
    if (!历史) 特征联合更新故障(L"信息对象历史不能解码");
    for (const auto& h : *历史) {
        结果.历史不同值.push_back(h.值);
        结果.历史值命中信息.push_back({h.值, h.命中次数});
    }
    return 结果;
}

新特征完整读取结果 新_特征类::读取信息对象引用当前结构(
    稳定编码 F, const 特征概念信息& 定义) const {
    using S = 新特征完整读取状态;
    const auto 特征 = 读取信息对象引用实例(F, 定义);
    const auto FT = 读取当前特征类型(F);
    if (FT.状态 == 新特征类型读取状态::资源失败) throw std::bad_alloc{};
    if (FT.状态 == 新特征类型读取状态::依赖未就绪) return {S::依赖未就绪, {}};
    if (!FT.特征类型根) return {S::特征不存在, {}};
    std::set<稳定编码> 节点组{F, 定义.节点, *FT.特征类型根};
    const auto 记录 = 读取历史值命中记录(F);
    if (!记录) 特征联合更新故障(L"信息引用当前结构历史不可读");
    for (const auto& h : *记录) 节点组.insert(h.记录节点);
    const auto 宿主组 = 节点组;
    for (const auto n : 宿主组) {
        const auto 读 = 全局基础数据集.查询完整节点结构(n);
        if (读.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
        if (读.状态 != 基础结构操作状态::已完成 || !读.结构)
            return {S::前提已变化, {}};
        for (const auto& f : 读.结构->字段组) {
            节点组.insert(f.字段节点);
            if (const auto* r = std::get_if<稳定编码>(&f.内容)) 节点组.insert(*r);
        }
    }
    const auto 读 = 全局基础数据集.查询节点组完整结构(
        std::vector<稳定编码>{节点组.begin(), 节点组.end()});
    if (读.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (读.状态 != 基础结构操作状态::已完成) return {S::前提已变化, {}};
    新特征完整保护信息 out{特征, *FT.特征类型根, {}};
    for (const auto& x : 读.节点组) {
        if (!x.快照) return {S::前提已变化, {}};
        out.完整保护组.push_back(*x.快照);
    }
    return {S::已读取, std::move(out)};
}

struct 新_特征类::普通存在引用完整读取批 final {
    稳定编码 特征节点, 特征概念节点;
    基础联合节点快照 特征预期;
    std::set<稳定编码> 已核存在;
    std::vector<基础联合节点快照> 完整保护;
};

特征概念规则状态 新_特征类::读取信息存在引用定义保护(const 特征概念信息& 定义,
    std::vector<基础联合节点快照>& 输出) const {
    using S = 特征概念规则状态;
    if (!是信息存在引用形状(定义)) return S::规则不支持;
    if (!概念范围读取接口_) return S::读取接口未装配;
    const auto FT = 特征概念服务_.读取特征概念定义保护(定义.节点);
    if (FT.前提已变化) return S::前提已变化;
    if (FT.状态 == 基础结构操作状态::资源失败) return S::资源失败;
    if (FT.状态 != 基础结构操作状态::已完成 || !FT.信息 || FT.预期节点组.empty())
        特征联合更新故障(L"信息存在引用缺少完整特征定义保护");
    if (FT.信息->定义 != 定义) return S::前提已变化;
    const auto& 域 = std::get<特征概念信息引用值域>(定义.值域);
    const auto 范围 = 概念范围读取接口_->读取正式结构概念保护(域.内容概念);
    if (范围.状态 == 正式结构操作状态::前提已变化) return S::前提已变化;
    if (范围.状态 == 正式结构操作状态::依赖未就绪) return S::读取接口未装配;
    if (范围.状态 != 正式结构操作状态::已读取) return S::规则不支持;
    if (!范围.信息 || 范围.信息->节点 != 域.内容概念 || 范围.完整保护组.empty())
        特征联合更新故障(L"信息存在引用范围成功回执不完整");
    const auto* 原语 = std::get_if<基础范围概念定义>(&范围.信息->定义);
    if (!原语 || !原语->整数参数.empty() || !原语->引用参数.empty()
        || (原语->原语 != 基础概念原语::正式信息身份 && 原语->原语 != 基础概念原语::合法存在))
        return S::规则不支持;
    std::map<稳定编码, 基础联合节点快照> 合集;
    for (const auto* 组 : std::array<const std::vector<基础联合节点快照>*, 3>{
            &输出, &FT.预期节点组, &范围.完整保护组})
        for (const auto& x : *组) {
            if (!有效(x.结构.节点.编码)) 特征联合更新故障(L"信息存在引用定义保护含无效身份");
            const auto [it, 新增] = 合集.emplace(x.结构.节点.编码, x);
            if (!新增 && !联合快照相等(it->second, x)) return S::前提已变化;
        }
    std::vector<基础联合节点快照> 完整;
    for (auto& [n, x] : 合集) { (void)n; 完整.push_back(std::move(x)); }
    if (!复核联合快照(完整)) return S::前提已变化;
    输出 = std::move(完整);
    return S::已完成;
}

特征概念规则状态 新_特征类::读取信息存在引用值保护(const 特征概念信息& 定义,
    const 新特征准确值& 值, std::vector<基础联合节点快照>& 输出) const {
    using S = 特征概念规则状态;
    auto 完整 = 输出;
    const auto 定义状态 = 读取信息存在引用定义保护(定义, 完整);
    if (定义状态 != S::已完成) return 定义状态;
    const auto* E = std::get_if<稳定编码>(&值);
    if (!E || !有效(*E)) return S::材料类型不相容;
    if (!存在成员身份读取接口_) return S::读取接口未装配;
    const auto r = 存在成员身份读取接口_->读取存在集合成员身份(*E);
    switch (r.状态) {
    case S::已完成: break;
    case S::资源失败: case S::前提已变化: case S::读取接口未装配: return r.状态;
    case S::入口拒绝: case S::材料类型不相容: case S::值不存在: return S::材料类型不相容;
    default: 特征联合更新故障(L"信息存在引用身份reader返回工程错误");
    }
    if (r.存在节点 != *E || r.身份保护.empty()
        || std::none_of(r.身份保护.begin(), r.身份保护.end(),
            [&](const auto& x) { return x.结构.节点.编码 == *E; }))
        特征联合更新故障(L"信息存在引用E身份成功回执损坏");
    std::map<稳定编码, 基础联合节点快照> 合集;
    for (const auto* 组 : std::array<const std::vector<基础联合节点快照>*, 2>{
            &完整, &r.身份保护}) for (const auto& x : *组) {
        if (!有效(x.结构.节点.编码)) 特征联合更新故障(L"信息存在引用E保护含无效身份");
        const auto [it, 新增] = 合集.emplace(x.结构.节点.编码, x);
        if (!新增 && !联合快照相等(it->second, x)) return S::前提已变化;
    }
    完整.clear();
    for (auto& [n, x] : 合集) { (void)n; 完整.push_back(std::move(x)); }
    if (!复核联合快照(完整)) return S::前提已变化;
    输出 = std::move(完整);
    return S::已完成;
}

新特征信息 新_特征类::读取信息存在引用实例(稳定编码 F, const 特征概念信息& 定义) const {
    // 复用准确值解码和历史物理reader；E不进入概念或普通材料读取路径。
    std::vector<基础联合节点快照> 保护;
    if (读取信息存在引用定义保护(定义, 保护) != 特征概念规则状态::已完成)
        特征联合更新故障(L"信息存在引用实例定义不可用");
    const auto 批 = 全局基础数据集.查询节点组完整结构({F});
    if (批.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (批.状态 != 基础结构操作状态::已完成 || 批.节点组.size() != 1
        || 批.节点组[0].查询节点 != F || !批.节点组[0].快照)
        特征联合更新故障(L"信息存在引用实例不能完整读取");
    const auto& 快照 = *批.节点组[0].快照;
    新特征信息 结果; 结果.节点 = F; 结果.特征概念节点 = 定义.节点;
    const auto 保护字段 = 特征概念服务_.存在集合成员保护字段();
    if (!有效(保护字段)) 特征联合更新故障(L"信息存在引用缺少保护字段装配");
    unsigned 类型数 = 0, 概念数 = 0;
    std::set<稳定编码> 已保护;
    for (const auto& f : 快照.结构.字段组) {
        if (f.字段节点 == 节点类型字段 || f.字段节点 == 特征概念字段) {
            auto& 数 = f.字段节点 == 节点类型字段 ? 类型数 : 概念数;
            const auto* n = std::get_if<稳定编码>(&f.内容);
            if (++数 != 1 || !n || *n != (f.字段节点 == 节点类型字段 ? 特征节点类型 : 定义.节点))
                特征联合更新故障(L"信息存在引用实例身份基数或声明损坏");
        } else if (f.字段节点 == 当前值字段 || f.字段节点 == 标准值字段) {
            auto& 值 = f.字段节点 == 当前值字段 ? 结果.当前值 : 结果.标准值;
            const auto* n = std::get_if<稳定编码>(&f.内容);
            if (值 || !n || !有效(*n)) 特征联合更新故障(L"信息存在引用当前或标准值损坏");
            值 = 新特征准确值{*n};
        } else if (f.字段节点 == 保护字段) {
            const auto* n = std::get_if<稳定编码>(&f.内容);
            if (!n || !有效(*n) || !已保护.insert(*n).second)
                特征联合更新故障(L"信息存在引用保护字段重复或损坏");
        } else if (f.字段节点 != 历史值命中记录字段)
            特征联合更新故障(L"信息存在引用实例含不支持字段、单位或聚合材料");
    }
    if (类型数 != 1 || 概念数 != 1) 特征联合更新故障(L"信息存在引用实例身份字段不全");
    for (const auto& r : 快照.入向外部关系组)
        if (r.类型 == 基础外部关系类型::父子) 特征联合更新故障(L"信息存在引用不能是归组子特征");
    for (const auto& r : 快照.出向外部关系组)
        if (r.类型 == 基础外部关系类型::父子) 特征联合更新故障(L"信息存在引用不能有归组子特征");
    const auto 历史 = 读取历史值命中记录(F);
    if (!历史) 特征联合更新故障(L"信息存在引用历史物理结构损坏");
    std::map<新特征准确值, std::int64_t> 计数;
    std::set<稳定编码> 应保护;
    std::set<稳定编码> 记录身份;
    std::int64_t 最高 = 0;
    for (const auto& h : *历史) {
        const auto* E = std::get_if<稳定编码>(&h.值);
        if (h.所属特征 != F || !E || !有效(*E)
            || !计数.emplace(h.值, h.命中次数).second || !记录身份.insert(h.记录节点).second)
            特征联合更新故障(L"信息存在引用历史所属、次数或身份损坏");
        if (读取信息存在引用值保护(定义, h.值, 保护) != 特征概念规则状态::已完成)
            特征联合更新故障(L"信息存在引用历史缺少合法E身份");
        const auto 记录批 = 全局基础数据集.查询节点组完整结构({h.记录节点});
        if (记录批.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
        if (记录批.状态 != 基础结构操作状态::已完成 || 记录批.节点组.size() != 1
            || !记录批.节点组[0].快照)
            特征联合更新故障(L"信息存在引用命中记录不能完整读取");
        const auto& 记录快照 = *记录批.节点组[0].快照;
        std::set<稳定编码> 字段集;
        for (const auto& f : 记录快照.结构.字段组)
            if (!字段集.insert(f.字段节点).second
                || (f.字段节点 != 节点类型字段 && f.字段节点 != 历史值记录准确值字段
                    && f.字段节点 != 历史值记录命中次数字段 && f.字段节点 != 历史值记录所属特征字段))
                特征联合更新故障(L"信息存在引用命中记录字段重复或越界");
        if (字段集.size() != 4 || !记录快照.入向外部关系组.empty()
            || !记录快照.出向外部关系组.empty())
            特征联合更新故障(L"信息存在引用命中记录基数或关系损坏");
        应保护.insert(*E); 最高 = (std::max)(最高, h.命中次数);
    }
    if (计数.empty()) {
        if (结果.当前值 || 结果.标准值) 特征联合更新故障(L"空信息存在引用历史含当前或标准");
    } else if (!结果.标准值 || !计数.contains(*结果.标准值) || 计数.at(*结果.标准值) != 最高
        || (结果.当前值 && !计数.contains(*结果.当前值)))
        特征联合更新故障(L"信息存在引用当前、标准与历史不一致");
    if (已保护 != 应保护) 特征联合更新故障(L"信息存在引用保活集合不等于历史身份并集");
    for (const auto& [值, 次数] : 计数) {
        结果.历史不同值.push_back(值); 结果.历史值命中信息.push_back({值, 次数});
    }
    return 结果;
}

特征概念规则状态 新_特征类::读取概念引用值保护(const 特征概念信息& 定义,
    const 新特征准确值& 值, std::vector<基础联合节点快照>& 输出) const {
    using S = 特征概念规则状态;
    if (!是正式概念引用形状(定义)) return S::规则不支持;
    const auto* 目标 = std::get_if<稳定编码>(&值);
    if (!目标 || !有效(*目标)) return S::材料类型不相容;
    if (!概念范围读取接口_ || 概念身份读取接口组_.empty()) return S::读取接口未装配;
    const auto& 域 = std::get<特征概念信息引用值域>(定义.值域);
    const auto 范围 = 概念范围读取接口_->读取正式结构概念保护(域.内容概念);
    if (范围.状态 == 正式结构操作状态::前提已变化) return S::前提已变化;
    if (范围.状态 == 正式结构操作状态::依赖未就绪) return S::读取接口未装配;
    if (范围.状态 != 正式结构操作状态::已读取) return S::规则不支持;
    if (!范围.信息 || 范围.信息->节点 != 域.内容概念 || 范围.完整保护组.empty())
        特征联合更新故障(L"正式概念引用范围读取成功载荷不完整");
    const auto* 原语 = std::get_if<基础范围概念定义>(&范围.信息->定义);
    if (!原语 || 原语->原语 != 基础概念原语::正式概念身份
        || !原语->整数参数.empty() || 原语->引用参数.size() > 1) return S::规则不支持;
    if (!原语->引用参数.empty() && 原语->引用参数.front() != *目标) return S::材料类型不相容;
    std::map<稳定编码, 基础联合节点快照> 保护;
    const auto 合并 = [&](const std::vector<基础联合节点快照>& 组) {
        for (const auto& x : 组) {
            if (!有效(x.结构.节点.编码)) 特征联合更新故障(L"概念引用保护包含无效身份");
            const auto [it, 新增] = 保护.emplace(x.结构.节点.编码, x);
            if (!新增 && !联合快照相等(it->second, x)) return false;
        }
        return true;
    };
    if (!合并(输出) || !合并(范围.完整保护组)) return S::前提已变化;
    bool 找到 = false, 未就绪 = false;
    for (const auto* reader : 概念身份读取接口组_) {
        const auto r = reader->读取正式概念身份保护(*目标);
        if (r.状态 == 正式概念读取状态::前提已变化) return S::前提已变化;
        if (r.状态 == 正式概念读取状态::依赖未就绪) { 未就绪 = true; continue; }
        if (r.状态 == 正式概念读取状态::非本提供者概念) continue;
        if (r.状态 != 正式概念读取状态::已读取 || !r.身份
            || r.身份->概念节点 != *目标 || r.身份->完整保护组.empty())
            特征联合更新故障(L"正式概念身份成功回执损坏");
        if (std::none_of(r.身份->完整保护组.begin(), r.身份->完整保护组.end(),
                [&](const auto& x) { return x.结构.节点.编码 == *目标; }))
            特征联合更新故障(L"正式概念身份保护遗漏目标");
        if (!合并(r.身份->完整保护组)) return S::前提已变化;
        找到 = true;
    }
    if (未就绪) return S::读取接口未装配;
    if (!找到) return S::材料类型不相容;
    std::vector<基础联合节点快照> 完整;
    for (auto& [节点, 快照] : 保护) { (void)节点; 完整.push_back(std::move(快照)); }
    if (!复核联合快照(完整)) return S::前提已变化;
    输出 = std::move(完整);
    return S::已完成;
}

新特征信息 新_特征类::读取正式概念引用实例(稳定编码 F, const 特征概念信息& 定义, bool 只取值) const {
    // 私有读口在调用者的领域锁内执行，不回调getter；坏持久结构不能变成未知值。
    const auto 完整 = 全局基础数据集.查询节点组完整结构({F});
    if (完整.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (完整.状态 != 基础结构操作状态::已完成 || 完整.节点组.size() != 1 || !完整.节点组[0].快照)
        特征联合更新故障(L"正式概念引用实例不能完整读取");
    const auto& 快照 = *完整.节点组[0].快照;
    新特征信息 结果; 结果.节点 = F; 结果.特征概念节点 = 定义.节点;
    std::size_t 类型数 = 0, 概念数 = 0;
    for (const auto& f : 快照.结构.字段组) {
        if (f.字段节点 == 节点类型字段 || f.字段节点 == 特征概念字段) {
            auto& 数 = f.字段节点 == 节点类型字段 ? 类型数 : 概念数;
            const auto* n = std::get_if<稳定编码>(&f.内容);
            if (++数 != 1 || !n || *n != (f.字段节点 == 节点类型字段 ? 特征节点类型 : 定义.节点))
                特征联合更新故障(L"正式概念引用实例身份声明损坏");
        } else if (f.字段节点 == 当前值字段 || f.字段节点 == 标准值字段) {
            auto& 值 = f.字段节点 == 当前值字段 ? 结果.当前值 : 结果.标准值;
            const auto* n = std::get_if<稳定编码>(&f.内容);
            if (值 || !n || !有效(*n)) 特征联合更新故障(L"概念引用准确值不是唯一稳定节点引用");
            值 = 新特征准确值{*n};
        } else if (f.字段节点 != 历史值命中记录字段)
            特征联合更新故障(L"概念引用实例包含不支持的字段或聚合材料");
    }
    if (类型数 != 1 || 概念数 != 1) 特征联合更新故障(L"概念引用实例身份字段基数损坏");
    for (const auto& x : 快照.入向外部关系组)
        if (x.类型 == 基础外部关系类型::父子) 特征联合更新故障(L"概念引用实例不能是归组子特征");
    for (const auto& x : 快照.出向外部关系组)
        if (x.类型 == 基础外部关系类型::父子) 特征联合更新故障(L"概念引用实例不能有归组子特征");
    const auto 历史 = 读取历史值命中记录(F);
    if (!历史) 特征联合更新故障(L"概念引用实例历史记录结构损坏");
    std::map<新特征准确值, std::int64_t> 计数;
    std::vector<基础联合节点快照> 保护;
    std::int64_t 最高 = 0;
    for (const auto& x : *历史) {
        if (x.所属特征 != F || !计数.emplace(x.值, x.命中次数).second)
            特征联合更新故障(L"概念引用实例历史身份、所属或命中不合法");
        const auto 值保护 = 读取概念引用值保护(定义, x.值, 保护);
        // 并发写入只使本次只读保护前提变化，不是持久结构损坏。获取路径只取值，不判定是否变化；
        // 保护读取路径交由调用者按前提变化处理。
        if (值保护 == 特征概念规则状态::前提已变化) {
            if (!只取值) throw 普通存在引用完整读取前提变化{};
        } else if (值保护 != 特征概念规则状态::已完成)
            特征联合更新故障(L"概念引用实例历史身份、所属或命中不合法");
        最高 = (std::max)(最高, x.命中次数);
    }
    if (计数.empty()) {
        if (结果.当前值 || 结果.标准值) 特征联合更新故障(L"空概念引用历史却有当前或标准值");
    } else if (!结果.标准值 || !计数.contains(*结果.标准值) || 计数.at(*结果.标准值) != 最高
        || (结果.当前值 && !计数.contains(*结果.当前值)))
        特征联合更新故障(L"概念引用实例当前/标准与历史不一致");
    for (const auto& [值, 次数] : 计数) {
        结果.历史不同值.push_back(值); 结果.历史值命中信息.push_back({值, 次数});
    }
    return 结果;
}

新特征概念引用准备结果 新_特征类::准备顶层概念引用更新(稳定编码 F, 稳定编码 N) noexcept {
    try {
        auto core = 准备顶层准确值更新(F, 新特征准确值{N}, false, nullptr, false, false, nullptr, true);
        新特征概念引用准备结果 out; out.状态 = core.状态;
        if (core.准备) out.准备 = 新特征概念引用更新准备{
            std::make_unique<新特征概念引用更新准备::实现>(std::move(*core.准备))};
        return out;
    } catch (const std::bad_alloc&) { return {新特征I64准备状态::资源失败, {}}; }
    catch (const std::length_error&) { return {新特征I64准备状态::资源失败, {}}; }
    catch (...) { 特征联合更新故障(L"概念引用准备出现工程异常"); }
}
新特征I64提交结果 新_特征类::提交顶层概念引用更新(新特征概念引用更新准备& p,
    const std::vector<基础封存追加片段>& x) noexcept {
    if (!p.实现_) 特征联合更新故障(L"概念引用提交缺少凭据");
    return 提交顶层I64更新(p.实现_->核心, x);
}
新特征值添加结果 新_特征类::完成顶层概念引用更新(新特征概念引用更新准备& p) noexcept {
    if (!p.实现_) 特征联合更新故障(L"概念引用完成缺少凭据");
    return 完成顶层I64更新(p.实现_->核心);
}
void 新_特征类::结束顶层概念引用更新(新特征概念引用更新准备& p) noexcept {
    if (!p.实现_) 特征联合更新故障(L"概念引用结束缺少凭据");
    结束顶层I64更新(p.实现_->核心);
}
void 新_特征类::取消顶层概念引用更新(新特征概念引用更新准备& p) noexcept {
    if (p.实现_) 取消顶层I64更新(p.实现_->核心);
}

struct 新特征需求引用更新准备::实现 final {
    explicit 实现(新特征I64更新准备&& x) noexcept : 核心(std::move(x)) {}
    新特征I64更新准备 核心;
    bool 历史恢复 = false;
    std::optional<特征概念信息> 恢复定义;
};
新特征需求引用更新准备::新特征需求引用更新准备(std::unique_ptr<实现> x) noexcept : 实现_(std::move(x)) {}
新特征需求引用更新准备::新特征需求引用更新准备(新特征需求引用更新准备&&) noexcept = default;
新特征需求引用更新准备& 新特征需求引用更新准备::operator=(新特征需求引用更新准备&&) noexcept = default;
新特征需求引用更新准备::~新特征需求引用更新准备() noexcept = default;
void 新_特征类::装配需求引用读取接口(const 特征需求成员读取接口* x) noexcept {
    std::lock_guard 锁(新特征互斥);
    if (需求引用读取接口_ && x && 需求引用读取接口_ != x)
        特征联合更新故障(L"需求引用读取接口不得直接替换");
    需求引用读取接口_ = x;
}
新特征需求引用准备结果 新_特征类::准备顶层需求引用更新(稳定编码 f, 稳定编码 e) noexcept {
    try {
        auto core = 准备顶层准确值更新(f, 新特征准确值{e}, false, nullptr, false, true);
        新特征需求引用准备结果 out;
        out.状态 = core.状态;
        if (core.准备) out.准备 = 新特征需求引用更新准备{
            std::make_unique<新特征需求引用更新准备::实现>(std::move(*core.准备))};
        return out;
    } catch (...) { 特征联合更新故障(L"需求引用准备句柄建立失败"); }
}
新特征I64提交结果 新_特征类::提交顶层需求引用更新(新特征需求引用更新准备& p,
    const std::vector<基础封存追加片段>& x) noexcept {
    if (!p.实现_) 特征联合更新故障(L"需求引用提交缺少凭据");
    return 提交顶层I64更新(p.实现_->核心, x);
}
新特征值添加结果 新_特征类::完成顶层需求引用更新(新特征需求引用更新准备& p) noexcept {
    if (!p.实现_) 特征联合更新故障(L"需求引用完成缺少凭据");
    if (p.实现_->历史恢复) 特征联合更新故障(L"历史恢复不得进入普通添加收尾");
    return 完成顶层I64更新(p.实现_->核心);
}
新特征需求引用准备结果 新_特征类::准备顶层需求引用历史恢复(
    const 新特征需求历史恢复请求& 输入) noexcept {
    新特征需求引用准备结果 输出;
    try {
        std::lock_guard 锁(新特征互斥);
        if (!结构仍存在() || !需求引用读取接口_ || !有效(输入.特征节点)
            || 输入.历史值命中信息.empty() || 输入.来源保护组.empty()) return 输出;
        if (联合更新占用表.contains(输入.特征节点)) {
            输出.状态 = 新特征I64准备状态::联合更新占用; return 输出;
        }
        const auto 原 = 获取特征(输入.特征节点);
        if (!原) { 输出.状态 = 新特征I64准备状态::特征不存在; return 输出; }
        if (原->上级特征节点 || 原->当前值 || 原->标准值 || !原->历史不同值.empty()
            || !原->历史值命中信息.empty() || 原->实例历史聚合值域
            || !查询归组子特征(输入.特征节点).empty()) {
            输出.状态 = 新特征I64准备状态::预期已变化; return 输出;
        }
        const auto 定义 = 特征概念服务_.获取特征概念(原->特征概念节点);
        if (!定义 || 定义->材料类型 != 特征概念材料物理类型::需求节点引用
            || 定义->比较规则 != 特征概念比较规则::需求身份精确) {
            输出.状态 = 新特征I64准备状态::材料类型不相容; return 输出;
        }
        std::map<新特征准确值, std::int64_t> 值组;
        std::vector<基础联合节点快照> 保护 = 输入.来源保护组;
        const auto 定义保护 = 特征概念服务_.读取特征概念定义保护(原->特征概念节点);
        if (定义保护.前提已变化) { 输出.状态 = 新特征I64准备状态::预期已变化; return 输出; }
        if (定义保护.状态 == 基础结构操作状态::资源失败) { 输出.状态 = 新特征I64准备状态::资源失败; return 输出; }
        if (定义保护.状态 != 基础结构操作状态::已完成 || !定义保护.信息
            || 定义保护.信息->定义 != *定义 || 定义保护.预期节点组.empty())
            特征联合更新故障(L"恢复需求特征定义缺少完整保护");
        保护.insert(保护.end(), 定义保护.预期节点组.begin(), 定义保护.预期节点组.end());
        for (const auto& 项 : 输入.历史值命中信息) {
            const auto* D = std::get_if<稳定编码>(&项.值);
            if (!D || 项.命中次数 <= 0 || !值组.emplace(项.值, 项.命中次数).second)
                return 输出;
            特征概念规则状态 身份状态 = 特征概念规则状态::已完成;
            if (!准确值与概念相容(*定义, 项.值, 特征值服务_, 存在引用读取接口_, 需求引用读取接口_, &身份状态)) {
                if (身份状态 == 特征概念规则状态::内部不一致)
                    特征联合更新故障(L"恢复需求相容性核验报告内部错误");
                输出.状态 = 身份状态 == 特征概念规则状态::资源失败 ? 新特征I64准备状态::资源失败
                    : 身份状态 == 特征概念规则状态::前提已变化 ? 新特征I64准备状态::预期已变化
                    : 身份状态 == 特征概念规则状态::读取接口未装配 ? 新特征I64准备状态::入口拒绝
                    : 新特征I64准备状态::材料类型不相容;
                return 输出;
            }
            const auto 身份 = 需求引用读取接口_->读取需求节点引用身份(*D);
            if (身份.状态 != 特征概念规则状态::已完成) {
                switch (身份.状态) {
                case 特征概念规则状态::资源失败: 输出.状态 = 新特征I64准备状态::资源失败; break;
                case 特征概念规则状态::前提已变化: 输出.状态 = 新特征I64准备状态::预期已变化; break;
                case 特征概念规则状态::读取接口未装配: 输出.状态 = 新特征I64准备状态::入口拒绝; break;
                case 特征概念规则状态::值不存在:
                case 特征概念规则状态::入口拒绝:
                case 特征概念规则状态::材料类型不相容: 输出.状态 = 新特征I64准备状态::材料类型不相容; break;
                default: 特征联合更新故障(L"恢复需求身份reader报告内部错误");
                }
                return 输出;
            }
            if (!身份.身份 || 身份.身份->需求节点 != *D || 身份.身份保护.empty())
                特征联合更新故障(L"恢复需求身份读取缺少完整保护");
            保护.insert(保护.end(), 身份.身份保护.begin(), 身份.身份保护.end());
        }
        const 新特征准确值 当前{输入.当前需求节点}, 标准{输入.标准需求节点};
        if (!值组.contains(当前) || !值组.contains(标准)) return 输出;
        for (const auto& [值, 次数] : 值组) if (次数 > 值组.at(标准)) return 输出;
        const auto 自身 = 全局基础数据集.查询节点组完整结构({输入.特征节点, 定义->节点});
        if (自身.状态 == 基础结构操作状态::资源失败) { 输出.状态 = 新特征I64准备状态::资源失败; return 输出; }
        if (自身.状态 != 基础结构操作状态::已完成 || 自身.节点组.size() != 2)
            特征联合更新故障(L"恢复目标或定义快照读取失败");
        for (const auto& 项 : 自身.节点组) {
            if (!项.快照) { 输出.状态 = 新特征I64准备状态::预期已变化; return 输出; }
            保护.push_back(*项.快照);
        }
        std::map<稳定编码, 基础联合节点快照> 唯一;
        for (const auto& 项 : 保护) {
            const auto [it, 新增] = 唯一.emplace(项.结构.节点.编码, 项);
            if (!新增 && (it->second.结构.节点 != 项.结构.节点 || it->second.结构.字段组 != 项.结构.字段组
                || it->second.入向字段组 != 项.入向字段组 || it->second.入向外部关系组 != 项.入向外部关系组
                || it->second.出向外部关系组 != 项.出向外部关系组)) {
                输出.状态 = 新特征I64准备状态::预期已变化; return 输出;
            }
        }
        auto 核心 = std::make_unique<新特征I64更新准备::实现>();
        核心->owner = this; 核心->目标 = 输入.特征节点; 核心->新值 = 当前;
        核心->原特征组.emplace(输入.特征节点, *原);
        auto 预期 = *原; 预期.当前值 = 当前; 预期.标准值 = 标准;
        基础节点组追加请求 请求;
        for (const auto& [编码, 项] : 唯一) { (void)编码; 请求.预期联合节点组.push_back(项); }
        核心->联合预期 = 请求.预期联合节点组;
        核心->原概念结构 = 定义保护.预期节点组;
        const auto 保护字段 = 特征概念服务_.需求引用保护字段();
        if (!有效(保护字段)) 特征联合更新故障(L"恢复缺少需求保护字段");
        for (const auto& [值, 次数] : 值组) {
            const auto D = std::get<稳定编码>(值);
            const auto 索引 = 请求.新节点组.size();
            请求.新节点组.push_back({{{节点类型字段, 历史值命中记录节点类型},
                {历史值记录准确值字段, D},
                {历史值记录命中次数字段, 基础值{基础原始值{次数}}},
                {历史值记录所属特征字段, 输入.特征节点}}});
            请求.追加字段组.push_back({输入.特征节点, 历史值命中记录字段, 基础组内节点引用{索引}});
            请求.追加字段组.push_back({输入.特征节点, 保护字段, D});
            核心->完整记录预期.push_back({输入.特征节点, 输入.特征节点, 值, 次数, 基础组内节点引用{索引}});
            预期.历史不同值.push_back(值); 预期.历史值命中信息.push_back({值, 次数});
        }
        请求.追加字段组.push_back({输入.特征节点, 当前值字段, 输入.当前需求节点});
        请求.追加字段组.push_back({输入.特征节点, 标准值字段, 输入.标准需求节点});
        核心->核心预期组.emplace(输入.特征节点, 预期);
        核心->新记录数量 = 请求.新节点组.size();
        const auto 封存 = 全局基础数据集.封存原子追加片段(请求);
        if (封存.状态 != 基础节点组追加状态::已完成 || !封存.片段) {
            switch (封存.状态) {
            case 基础节点组追加状态::资源失败: 输出.状态 = 新特征I64准备状态::资源失败; break;
            case 基础节点组追加状态::节点不存在:
            case 基础节点组追加状态::引用不存在:
            case 基础节点组追加状态::预期不符: 输出.状态 = 新特征I64准备状态::预期已变化; break;
            default: 特征联合更新故障(L"需求恢复核心封存返回内部错误");
            }
            return 输出;
        }
        核心->核心片段 = *封存.片段;
        auto 句柄 = std::make_unique<新特征需求引用更新准备::实现>(新特征I64更新准备{std::move(核心)});
        句柄->历史恢复 = true;
        句柄->恢复定义 = *定义;
        联合更新占用表.emplace(输入.特征节点, 句柄->核心.实现_.get());
        输出.状态 = 新特征I64准备状态::已准备;
        输出.准备 = 新特征需求引用更新准备{std::move(句柄)};
        return 输出;
    } catch (const std::bad_alloc&) { 输出.状态 = 新特征I64准备状态::资源失败; return 输出; }
    catch (const std::length_error&) { 输出.状态 = 新特征I64准备状态::资源失败; return 输出; }
    catch (...) { 特征联合更新故障(L"需求历史恢复准备遇到工程异常"); }
}
新特征值添加结果 新_特征类::完成顶层需求引用历史恢复(新特征需求引用更新准备& p) noexcept {
    try {
        std::lock_guard 锁(新特征互斥);
        if (!p.实现_ || !p.实现_->历史恢复 || !p.实现_->核心.实现_)
            特征联合更新故障(L"需求历史恢复完成入口模式错误");
        auto& 核心 = *p.实现_->核心.实现_; 核心.核对线程();
        using 阶段 = 新特征I64更新准备::实现::阶段;
        if (核心.owner != this || (核心.当前阶段 != 阶段::核心已发布 && 核心.当前阶段 != 阶段::已收尾))
            特征联合更新故障(L"需求历史恢复核心尚未发表");
        const auto it = 联合更新占用表.find(核心.目标);
        if (it == 联合更新占用表.end() || it->second != &核心 || !核心.核心片段 || !核心.核心回执
            || !核心.核心回执->对应片段(*核心.核心片段) || 核心.核心回执->新节点组().size() != 核心.新记录数量)
            特征联合更新故障(L"需求历史恢复回执或占用不一致");
        const auto 当前 = 获取特征(核心.目标);
        if (!当前 || *当前 != 核心.核心预期组.at(核心.目标) || !p.实现_->恢复定义
            || 特征概念服务_.获取特征概念(p.实现_->恢复定义->节点) != p.实现_->恢复定义)
            特征联合更新故障(L"需求历史恢复完整读回不一致");
        const auto 记录 = 读取历史值命中记录(核心.目标);
        if (!记录 || 记录->size() != 核心.完整记录预期.size()) 特征联合更新故障(L"需求历史恢复记录数量不一致");
        for (const auto& 预期 : 核心.完整记录预期) {
            const auto 编码 = 核心.核心回执->新节点组().at(std::get<基础组内节点引用>(预期.引用).索引);
            const auto r = std::find_if(记录->begin(), 记录->end(), [&](const auto& x) { return x.记录节点 == 编码; });
            if (r == 记录->end() || r->所属特征 != 核心.目标 || r->值 != 预期.值 || r->命中次数 != 预期.次数)
                特征联合更新故障(L"需求历史恢复记录身份或次数不一致");
        }
        核心.完成结果.状态 = 新特征写入状态::已完成;
        核心.完成结果.当前值已改变 = true; 核心.完成结果.历史集合已增加 = true;
        核心.完成结果.标准值已改变 = true; 核心.完成结果.命中次数已增加 = false;
        核心.完成特征组 = 核心.核心预期组; 核心.当前阶段 = 阶段::已收尾;
        return 核心.完成结果;
    } catch (...) { 特征联合更新故障(L"需求历史恢复完成遇到工程异常"); }
}
新特征需求历史恢复准备读回 新_特征类::读取需求引用历史恢复准备(const 新特征需求引用更新准备& p) const noexcept {
    std::lock_guard 锁(新特征互斥);
    新特征需求历史恢复准备读回 r;
    if (!p.实现_ || !p.实现_->历史恢复 || !p.实现_->核心.实现_) return r;
    const auto& x = *p.实现_->核心.实现_; x.核对线程();
    const auto it = 联合更新占用表.find(x.目标);
    if (x.owner != this || it == 联合更新占用表.end() || it->second != &x) return r;
    using 阶段 = 新特征I64更新准备::实现::阶段;
    r.状态 = 新特征写入状态::已完成; r.特征节点 = x.目标; r.当前需求节点 = std::get<稳定编码>(x.新值);
    r.核心已提交 = x.当前阶段 == 阶段::核心已发布 || x.当前阶段 == 阶段::已收尾;
    r.恢复已完成 = x.当前阶段 == 阶段::已收尾;
    return r;
}
void 新_特征类::结束顶层需求引用更新(新特征需求引用更新准备& p) noexcept {
    if (!p.实现_) 特征联合更新故障(L"需求引用结束缺少凭据");
    结束顶层I64更新(p.实现_->核心);
}
void 新_特征类::取消顶层需求引用更新(新特征需求引用更新准备& p) noexcept {
    if (p.实现_) 取消顶层I64更新(p.实现_->核心);
}
新特征引用集合更新准备::新特征引用集合更新准备(std::unique_ptr<实现> 内容) noexcept
    : 实现_(std::move(内容)) {}
新特征引用集合更新准备::新特征引用集合更新准备(新特征引用集合更新准备&&) noexcept = default;
新特征引用集合更新准备& 新特征引用集合更新准备::operator=(新特征引用集合更新准备&&) noexcept = default;
新特征引用集合更新准备::~新特征引用集合更新准备() noexcept = default;

新特征引用集合准备结果 新_特征类::准备顶层引用集合更新(
    稳定编码 特征节点, 稳定编码 材料节点) noexcept {
    try {
        auto 核心 = 准备顶层准确值更新(特征节点, 新特征准确值{材料节点}, true);
        新特征引用集合准备结果 结果;
        结果.状态 = 核心.状态;
        if (核心.准备) 结果.准备 = 新特征引用集合更新准备{
            std::make_unique<新特征引用集合更新准备::实现>(std::move(*核心.准备))};
        return 结果;
    } catch (...) { 特征联合更新故障(L"建立引用集合准备句柄失败"); }
}
新特征引用集合提交结果 新_特征类::提交顶层引用集合更新(
    新特征引用集合更新准备& 准备, const std::vector<基础封存追加片段>& 附加) noexcept {
    if (!准备.实现_) 特征联合更新故障(L"引用集合提交缺少准备");
    auto 结果 = 提交顶层I64更新(准备.实现_->核心, 附加);
    return {结果.状态, std::move(结果.附加片段回执组)};
}
新特征引用集合准备结果 新_特征类::准备顶层消息集合更新(
    稳定编码 特征节点, 稳定编码 材料节点, 新消息待发表凭据&& 凭据) noexcept {
    try {
        if (凭据.已采用) 特征联合更新故障(L"消息待发表凭据不得重复采用");
        凭据.已采用 = true;
        auto 核心 = 准备顶层准确值更新(特征节点, 新特征准确值{材料节点}, true, &凭据);
        新特征引用集合准备结果 结果;
        结果.状态 = 核心.状态;
        if (核心.准备) 结果.准备 = 新特征引用集合更新准备{
            std::make_unique<新特征引用集合更新准备::实现>(std::move(*核心.准备))};
        return 结果;
    } catch (...) { 特征联合更新故障(L"建立消息集合准备句柄失败"); }
}
新特征值添加结果 新_特征类::完成顶层引用集合更新(新特征引用集合更新准备& 准备) noexcept {
    if (!准备.实现_) 特征联合更新故障(L"引用集合收尾缺少准备");
    return 完成顶层I64更新(准备.实现_->核心);
}
void 新_特征类::结束顶层引用集合更新(新特征引用集合更新准备& 准备) noexcept {
    if (!准备.实现_) 特征联合更新故障(L"引用集合结束缺少准备");
    结束顶层I64更新(准备.实现_->核心);
}
void 新_特征类::取消顶层引用集合更新(新特征引用集合更新准备& 准备) noexcept {
    if (准备.实现_) 取消顶层I64更新(准备.实现_->核心);
}

新特征I64更新准备::新特征I64更新准备(std::unique_ptr<实现> 内容) noexcept
    : 实现_(std::move(内容)) {}

新特征I64更新准备::新特征I64更新准备(新特征I64更新准备&& 来源) noexcept {
    if (来源.实现_) 来源.实现_->核对线程();
    实现_ = std::move(来源.实现_);
}

新特征I64更新准备& 新特征I64更新准备::operator=(新特征I64更新准备&& 来源) noexcept {
    if (this == &来源) {
        if (实现_) 实现_->核对线程();
        return *this;
    }
    std::lock_guard 锁(新特征互斥);
    if (实现_) 实现_->析构退出();
    if (来源.实现_) 来源.实现_->核对线程();
    实现_ = std::move(来源.实现_);
    return *this;
}

新特征I64更新准备::~新特征I64更新准备() noexcept {
    if (!实现_) return;
    std::lock_guard 锁(新特征互斥);
    实现_->析构退出();
}

稳定编码 新特征I64更新准备::特征节点() const noexcept {
    if (!实现_) return {};
    实现_->核对线程();
    return 实现_->目标;
}
std::optional<std::int64_t> 新特征I64更新准备::原当前值() const noexcept {
    if (!实现_) return std::nullopt;
    实现_->核对线程();
    const auto& 值 = 实现_->原特征组.at(实现_->目标).当前值;
    return 值 ? std::optional<std::int64_t>{std::get<std::int64_t>(*值)} : std::nullopt;
}
std::int64_t 新特征I64更新准备::新当前值() const noexcept {
    if (!实现_) return 0;
    实现_->核对线程();
    const auto* 值 = std::get_if<std::int64_t>(&实现_->新值);
    if (!值) 特征联合更新故障(L"I64公开句柄不得读取集合材料");
    return *值;
}
bool 新特征I64更新准备::核心有变化() const noexcept {
    if (!实现_) return false;
    实现_->核对线程();
    return 实现_->核心片段.has_value();
}

新_特征类::新_特征类(
    新_特征值类& 特征值服务,
    概念_特征类& 特征概念服务) noexcept
    : 特征值服务_(特征值服务), 特征概念服务_(特征概念服务) {}

新_特征类::~新_特征类() noexcept {
    std::lock_guard 锁(新特征互斥);
    if (特征恢复所有者 == this) 清除特征恢复绑定();
}

namespace {
std::pair<基础结构操作状态, 稳定编码> 解码恢复顶层特征头(
    const 基础联合节点快照& 快照, 稳定编码 F, const 基础外部关系* 正式持有边 = nullptr) noexcept {
    using S = 基础结构操作状态;
    if (快照.结构.节点.编码 != F) return {S::内部不一致, {}};
    bool 命中持有 = false;
    for (const auto& 边 : 快照.入向外部关系组) {
        if (边.类型 != 基础外部关系类型::父子) continue;
        if (命中持有 || !正式持有边 || 边 != *正式持有边 || 边.目标节点 != F
            || 边.角色或顺序 != 0 || !有效(边.源节点) || 边.源节点 == F) return {S::内部不一致, {}};
        命中持有 = true;
    }
    if (命中持有 != (正式持有边 != nullptr)) return {S::内部不一致, {}};
    std::optional<稳定编码> 类型, 概念;
    for (const auto& 字段 : 快照.结构.字段组) {
        if (正式持有边 && 字段.字段节点 == 归组子特征标记字段) return {S::内部不一致, {}};
        if (字段.字段节点 != 节点类型字段 && 字段.字段节点 != 特征概念字段) continue;
        auto& 位置 = 字段.字段节点 == 节点类型字段 ? 类型 : 概念;
        const auto* 节点 = std::get_if<稳定编码>(&字段.内容);
        if (位置 || !节点 || !有效(*节点)) return {S::内部不一致, {}};
        位置 = *节点;
    }
    if (类型 != 特征节点类型 || !概念) return {S::内部不一致, {}};
    return {S::已完成, *概念};
}

struct 恢复单引用特征 final {
    std::optional<稳定编码> 当前, 标准, 聚合域;
    std::map<稳定编码, std::int64_t> 历史;
};

std::optional<恢复单引用特征> 解码恢复单引用特征(
    const 基础数据集& 数据, const 基础联合节点快照& 特征,
    稳定编码 保活字段, bool 读权限) {
    if (std::ranges::any_of(特征.出向外部关系组, [](const auto& 边) {
        return 边.类型 == 基础外部关系类型::父子;
    })) return {};
    恢复单引用特征 结果;
    std::map<稳定编码, const 基础字段关系*> 命中字段组;
    std::set<稳定编码> 实际保护;
    const auto 引用 = [](const 基础字段关系& 字段) -> std::optional<稳定编码> {
        const auto 值 = 解码准确值(字段);
        const auto* 节点 = 值 ? std::get_if<稳定编码>(&*值) : nullptr;
        return 节点 && 有效(*节点) ? std::optional{*节点} : std::nullopt;
    };
    for (const auto& 字段 : 特征.结构.字段组) {
        const auto 键 = 字段.字段节点;
        if (键 == 归组子特征标记字段 || (!读权限 && 键 == 实例历史聚合值域字段)) return {};
        if (键 == 当前值字段 || 键 == 标准值字段 || 键 == 实例历史聚合值域字段) {
            auto& 槽 = 键 == 当前值字段 ? 结果.当前
                : 键 == 标准值字段 ? 结果.标准 : 结果.聚合域;
            if (槽) return {};
            槽 = 引用(字段);
            if (!槽) return {};
        } else if (键 == 历史值字段) {
            const auto 节点 = 引用(字段);
            if (!节点 || !结果.历史.emplace(*节点, 1).second) return {};
        } else if (键 == 历史值命中记录字段) {
            const auto 节点 = 引用(字段);
            if (!节点 || !命中字段组.emplace(*节点, &字段).second) return {};
        } else if (键 == 保活字段) {
            const auto 节点 = 引用(字段);
            if (读权限 || !节点 || !实际保护.insert(*节点).second) return {};
        }
    }
    if (!命中字段组.empty()) {
        std::vector<稳定编码> 身份组;
        身份组.reserve(命中字段组.size());
        for (const auto& 项 : 命中字段组) 身份组.push_back(项.first);
        const auto 批 = 数据.查询节点组完整结构(身份组);
        if (批.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
        if (批.状态 != 基础结构操作状态::已完成 || 批.节点组.size() != 身份组.size()) return {};
        for (const auto& 项 : 批.节点组) {
            const auto 字段 = 命中字段组.find(项.查询节点);
            if (!项.快照 || 项.快照->结构.节点.编码 != 项.查询节点 || 字段 == 命中字段组.end()) return {};
            const auto& 入向字段 = 项.快照->入向字段组;
            if (std::ranges::count_if(入向字段, [](const auto& 引用字段) {
                    return 引用字段.字段节点 == 历史值命中记录字段;
                }) != 1 || std::ranges::find(入向字段, *字段->second) == 入向字段.end()) return {};
            const auto 命中 = 解码历史值命中记录(*字段->second, 项.快照->结构);
            if (!命中 || 命中->所属特征 != 特征.结构.节点.编码) return {};
            const auto* 值 = std::get_if<稳定编码>(&命中->值);
            if (!值 || !有效(*值) || !结果.历史.emplace(*值, 命中->命中次数).second) return {};
        }
    }
    if ((结果.当前 && !结果.历史.contains(*结果.当前))
        || (结果.标准 && !结果.历史.contains(*结果.标准))) return {};
    const auto 标准次数 = 结果.标准 ? 结果.历史.at(*结果.标准) : 0;
    for (const auto& [节点, 次数] : 结果.历史) {
        if ((结果.标准 && 次数 > 标准次数)
            || (!读权限 && 实际保护.erase(节点) != 1)) return {};
    }
    if (!实际保护.empty()) return {};
    return 结果;
}
}

基础持久状态 新_特征类::恢复当前权威(const 基础持久视图& 视图, 稳定编码 自我,
    std::span<const 稳定编码> 顶层特征, 新持久自我顶层特征材料& 材料, bool 核同冷建实例) noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    const auto 映射 = [](B 状态) {
        if (状态 == B::资源失败) return S::资源失败;
        if (状态 == B::节点不存在) return S::材料不完整;
        return S::结构冲突;
    };
    try {
        if (材料.所有者_) return S::入口拒绝;
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return S::入口拒绝;
        if (会话->读取().get() != &视图) return S::前提已变化;
        const auto 结构 = 读取恢复服务特征结构(视图);
        const auto 存在键 = 读取恢复服务存在结构(视图);
        std::lock_guard 锁(新特征互斥);
        if (会话->读取().get() != &视图) return S::前提已变化;
        if (结构.状态 != B::已完成) return 映射(结构.状态);
        if (存在键.状态 != B::已完成) return 映射(存在键.状态);
        if (结构.节点组.size() != 特征结构自键组.size() || 顶层特征.empty())
            return S::结构冲突;

        if (特征恢复所有者 && 特征恢复所有者 != this) return S::结构冲突;
        const bool 首次 = !核同冷建实例 && !特征恢复所有者;
        if (首次 == 特征结构已发表) return S::结构冲突;
        for (std::size_t i = 0; i < 结构.节点组.size(); ++i)
            if (*特征结构自键组[i].节点 != (首次 ? 稳定编码{} : 结构.节点组[i])) return S::结构冲突;
        if (首次) {
            for (std::size_t i = 0; i < 结构.节点组.size(); ++i)
                *特征结构自键组[i].节点 = 结构.节点组[i];
            特征结构已发表 = true;
        }

        std::vector<基础联合节点快照> 快照组;
        const auto 复核 = [&]() noexcept {
            try {
                const std::vector<稳定编码> 特征组(顶层特征.begin(), 顶层特征.end());
                const auto& 数据 = 视图.结构();
                auto 批 = 数据.查询节点组完整结构(特征组);
                if (批.状态 != B::已完成) return 映射(批.状态);
                if (批.节点组.size() != 特征组.size()) return S::结构冲突;
                快照组.reserve(特征组.size());
                for (std::size_t i = 0; i < 特征组.size(); ++i) {
                    const auto F = 特征组[i];
                    auto& 项 = 批.节点组[i];
                    if (项.查询节点 != F || !项.快照) return S::结构冲突;
                    const auto [头状态, 概念] = 解码恢复顶层特征头(*项.快照, F);
                    if (头状态 != B::已完成 || !数据.查询节点(概念))
                        return S::结构冲突;
                    const auto 持有 = 核验恢复自我服务特征持有(视图, 存在键, 自我, F);
                    if (持有 != B::已完成) return 映射(持有);
                    快照组.push_back(std::move(*项.快照));
                }
                return S::已读取;
            } catch (const std::bad_alloc&) { return S::资源失败; }
            catch (const std::length_error&) { return S::资源失败; }
            catch (...) { return S::结构冲突; }
        };
        const auto 结果 = 复核();
        const bool 视图变化 = 会话->读取().get() != &视图;
        if (视图变化 || 结果 != S::已读取) {
            if (首次) 清除特征恢复绑定();
            return 视图变化 ? S::前提已变化 : 结果;
        }
        特征恢复所有者 = this;
        材料.特征组_.swap(快照组);
        材料.视图_ = &视图;
        材料.所有者_ = this;
        材料.自我_ = 自我;
        return S::已读取;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::结构冲突; }
}

std::pair<基础持久状态, std::optional<新持久服务对象特征信息>>
新_特征类::读取当前权威服务对象特征(const 基础持久视图& 视图, 稳定编码 自我, 稳定编码 H,
    const 新持久自我顶层特征材料& 材料) const noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    using M = 特征概念材料物理类型;
    using R = std::pair<S, std::optional<新持久服务对象特征信息>>;
    std::shared_ptr<基础持久运行包> 会话;
    const auto 失败 = [&](S 状态) -> R {
        return {会话 && 会话->读取().get() != &视图 ? S::前提已变化 : 状态, {}};
    };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话 || !有效(自我) || !有效(H)) return 失败(S::入口拒绝);
        std::lock_guard 锁(新特征互斥);
        if (会话->读取().get() != &视图) return 失败(S::前提已变化);
        if (特征恢复所有者 != this || 材料.所有者_ != this
            || 材料.视图_ != &视图 || 材料.自我_ != 自我)
            return 失败(S::入口拒绝);

        const 基础联合节点快照* 服务快照 = nullptr;
        稳定编码 服务根{};
        std::map<稳定编码, bool> 根匹配;
        const auto 是单存在引用形态 = [](const 特征概念信息& 定义) {
            return 定义.材料类型 == M::存在节点引用 && !定义.单位
                && std::holds_alternative<特征概念存在引用值域>(定义.值域)
                && 定义.比较规则 == 特征概念比较规则::存在身份精确
                && 定义.聚合规则 == 特征概念聚合规则::不自动聚合;
        };
        for (const auto& 快照 : 材料.特征组_) {
            const auto [头状态, FC] = 解码恢复顶层特征头(快照, 快照.结构.节点.编码);
            if (头状态 != B::已完成) return 失败(S::结构冲突);
            const auto [路径状态, FT, 是存在引用] = 特征概念服务_.读取恢复特征类型头(视图, FC);
            if (路径状态 != B::已完成)
                return 失败(路径状态 == B::资源失败 ? S::资源失败 : S::结构冲突);
            if (!是存在引用) continue;
            const auto [根项, 首次] = 根匹配.try_emplace(FT, false);
            if (首次) {
                const auto 根 = 特征概念服务_.读取特征概念定义保护(FT);
                if (根.前提已变化) return 失败(S::前提已变化);
                if (根.状态 == B::资源失败) return 失败(S::资源失败);
                if (根.状态 != B::已完成 || !根.信息 || 根.预期节点组.empty()
                    || 根.信息->类型根 != FT || 根.信息->定义.节点 != FT)
                    return 失败(S::结构冲突);
                const auto& 定义 = 根.信息->定义;
                根项->second = 是单存在引用形态(定义)
                    && std::get<特征概念存在引用值域>(定义.值域).存在概念节点 == H;
            }
            if (!根项->second) continue;
            if (服务快照) return 失败(S::结构冲突);
            if (FC != FT) {
                const auto 概念 = 特征概念服务_.读取特征概念定义保护(FC);
                if (概念.前提已变化) return 失败(S::前提已变化);
                if (概念.状态 == B::资源失败) return 失败(S::资源失败);
                if (概念.状态 != B::已完成 || !概念.信息 || 概念.预期节点组.empty()
                    || 概念.信息->类型根 != FT || 概念.信息->定义.节点 != FC
                    || !是单存在引用形态(概念.信息->定义))
                    return 失败(S::结构冲突);
            }
            服务快照 = &快照;
            服务根 = FT;
        }
        if (!服务快照) return 失败(S::材料不完整);
        const auto 保活字段 = 特征概念服务_.存在集合成员保护字段();
        if (!有效(保活字段)) return 失败(S::结构冲突);
        const auto 引用 = 解码恢复单引用特征(视图.结构(), *服务快照, 保活字段, false);
        if (!引用) return 失败(S::结构冲突);
        新持久服务对象特征信息 结果{服务快照->结构.节点.编码, 服务根, 引用->当前};
        结果.历史.reserve(引用->历史.size());
        for (const auto& [节点, 次数] : 引用->历史) 结果.历史.push_back({节点, 次数});
        if (会话->读取().get() != &视图) return 失败(S::前提已变化);
        return {S::已读取, std::move(结果)};
    } catch (const std::bad_alloc&) { return 失败(S::资源失败); }
    catch (const std::length_error&) { return 失败(S::资源失败); }
    catch (...) { return 失败(S::结构冲突); }
}

std::pair<基础持久状态, std::optional<std::pair<稳定编码, std::uint64_t>>>
新_特征类::读取当前权威服务对象权限(const 基础持久视图& 视图, 稳定编码 对端,
    std::span<const 稳定编码> 对端顶层, 稳定编码 服务权限类型根) const noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    using R = std::pair<S, std::optional<std::pair<稳定编码, std::uint64_t>>>;
    std::shared_ptr<基础持久运行包> 会话;
    const auto 失败 = [&](S 状态) -> R {
        return {会话 && 会话->读取().get() != &视图 ? S::前提已变化 : 状态, {}};
    };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话 || !有效(对端) || !有效(服务权限类型根)) return 失败(S::入口拒绝);
        std::lock_guard 锁(新特征互斥);
        if (会话->读取().get() != &视图) return 失败(S::前提已变化);
        if (特征恢复所有者 != this) return 失败(S::入口拒绝);
        if (对端顶层.empty()) return 失败(S::材料不完整);

        const auto& 数据 = 视图.结构();
        const std::vector<稳定编码> 身份组(对端顶层.begin(), 对端顶层.end());
        const auto 批 = 数据.查询节点组完整结构(身份组);
        if (批.状态 == B::资源失败) return 失败(S::资源失败);
        if (批.状态 != B::已完成 || 批.节点组.size() != 身份组.size()) return 失败(S::结构冲突);
        const 基础联合节点快照* 权限快照 = nullptr;
        for (std::size_t i = 0; i < 批.节点组.size(); ++i) {
            const auto& 项 = 批.节点组[i];
            if (项.查询节点 != 身份组[i] || !项.快照) return 失败(S::结构冲突);
            const auto [头状态, FC] = 解码恢复顶层特征头(*项.快照, 项.查询节点);
            if (头状态 != B::已完成) return 失败(S::结构冲突);
            const auto [路径状态, FT, 是存在引用] = 特征概念服务_.读取恢复特征类型头(视图, FC);
            if (路径状态 != B::已完成)
                return 失败(路径状态 == B::资源失败 ? S::资源失败 : S::结构冲突);
            if (FT != 服务权限类型根) continue;
            if (权限快照 || FC != FT || 是存在引用) return 失败(S::结构冲突);
            权限快照 = &*项.快照;
        }
        if (!权限快照) return 失败(S::材料不完整);
        const auto F = 权限快照->结构.节点.编码;
        const auto 存在键 = 读取恢复服务存在结构(视图);
        const auto 持有 = 核验恢复自我服务特征持有(视图, 存在键, 对端, F);
        if (持有 == B::资源失败) return 失败(S::资源失败);
        if (持有 != B::已完成) return 失败(S::结构冲突);
        const auto 保活字段 = 特征概念服务_.存在集合成员保护字段();
        if (!有效(保活字段)) return 失败(S::结构冲突);
        const auto 引用 = 解码恢复单引用特征(数据, *权限快照, 保活字段, true);
        if (!引用) return 失败(S::结构冲突);
        if (!引用->当前) return 失败(S::材料不完整);
        const auto V = *引用->当前;
        if (引用->标准 != V || 引用->历史.size() != 1 || !引用->聚合域)
            return 失败(S::结构冲突);
        const auto 聚合 = 读取值域节点(*引用->聚合域, 特征概念材料物理类型::U64数组, 数据);
        const auto* 集合 = 聚合 ? std::get_if<std::vector<稳定编码>>(&*聚合) : nullptr;
        if (!集合 || 集合->size() != 1 || 集合->front() != V) return 失败(S::结构冲突);
        if (会话->读取().get() != &视图) return 失败(S::前提已变化);
        const auto 权限 = 特征值服务_.读取服务权限值(V);
        if (权限.状态 == 新服务权限值状态::资源失败) return 失败(S::资源失败);
        if (权限.状态 == 新服务权限值状态::节点不可读) return 失败(S::材料不完整);
        if (权限.状态 != 新服务权限值状态::已读取 || 权限.节点 != V || !权限.数值)
            return 失败(S::结构冲突);
        if (会话->读取().get() != &视图) return 失败(S::前提已变化);
        return {S::已读取, std::pair{F, *权限.数值}};
    } catch (const std::bad_alloc&) { return 失败(S::资源失败); }
    catch (const std::length_error&) { return 失败(S::资源失败); }
    catch (...) { return 失败(S::结构冲突); }
}

std::pair<基础持久状态, std::vector<新持久外设特征头>>
新_特征类::读取当前权威外设顶层特征(const 基础持久视图& 视图, 稳定编码 持有者,
    std::span<const 稳定编码> 顶层, std::span<const 稳定编码> 文本类型根) const noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    using R = std::pair<S, std::vector<新持久外设特征头>>;
    std::shared_ptr<基础持久运行包> 会话;
    const auto 失败 = [&](S 状态) -> R {
        return {会话 && 会话->读取().get() != &视图 ? S::前提已变化 : 状态, {}};
    };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话 || !有效(持有者)) return 失败(S::入口拒绝);
        std::lock_guard 锁(新特征互斥);
        if (会话->读取().get() != &视图) return 失败(S::前提已变化);
        if (特征恢复所有者 != this) return 失败(S::入口拒绝);

        const auto& 数据 = 视图.结构();
        if (!数据.查询节点(持有者)) return 失败(S::结构冲突);
        std::vector<稳定编码> 身份组(顶层.begin(), 顶层.end());
        std::map<稳定编码, 基础外部关系> 正式持有;
        for (const auto& 边 : 数据.查询源关系(持有者, 基础外部关系类型::父子)) {
            if (边.角色或顺序 != 0) continue;
            if (边.源节点 != 持有者 || !有效(边.目标节点) || 边.目标节点 == 持有者
                || !数据.查询节点(边.目标节点)) return 失败(S::结构冲突);
            const auto 类型组 = 数据.查询字段(边.目标节点, 节点类型字段);
            if (std::ranges::none_of(类型组, [](const auto& 类型) {
                    return 类型.内容 == 基础字段内容{特征节点类型};
                })) continue;
            if (类型组.size() != 1 || !正式持有.emplace(边.目标节点, 边).second)
                return 失败(S::结构冲突);
            身份组.push_back(边.目标节点);
        }
        if (身份组.empty()) {
            if (会话->读取().get() != &视图) return 失败(S::前提已变化);
            return {S::已读取, {}};
        }
        std::sort(身份组.begin(), 身份组.end());
        if (std::adjacent_find(身份组.begin(), 身份组.end()) != 身份组.end()) return 失败(S::结构冲突);
        const auto 批 = 数据.查询节点组完整结构(身份组);
        if (批.状态 != B::已完成 || 批.节点组.size() != 身份组.size())
            return 失败(批.状态 == B::资源失败 ? S::资源失败 : S::结构冲突);
        const auto 存在键 = 读取恢复服务存在结构(视图);
        if (存在键.状态 != B::已完成)
            return 失败(存在键.状态 == B::资源失败 ? S::资源失败 : S::结构冲突);

        std::vector<新持久外设特征头> 结果;
        结果.reserve(身份组.size());
        std::map<稳定编码, bool> 已见类型;
        for (std::size_t i = 0; i < 身份组.size(); ++i) {
            const auto F = 身份组[i];
            const auto& 项 = 批.节点组[i];
            if (项.查询节点 != F || !项.快照) return 失败(S::结构冲突);
            const auto 父 = 正式持有.find(F);
            const auto* 父边 = 父 != 正式持有.end() ? &父->second : nullptr;
            const auto [头状态, FC] = 解码恢复顶层特征头(*项.快照, F, 父边);
            if (头状态 != B::已完成) return 失败(S::结构冲突);
            const auto [路径状态, FT, 是存在引用] = 特征概念服务_.读取恢复特征类型头(视图, FC);
            if (路径状态 != B::已完成)
                return 失败(路径状态 == B::资源失败 ? S::资源失败 : S::结构冲突);
            const auto [类型位置, 首次] = 已见类型.try_emplace(FT, 父边 != nullptr);
            if (!首次 && (父边 || 类型位置->second)) return 失败(S::结构冲突);
            const auto 持有 = 父边 ? 核验恢复外设父边特征无旧持有(视图, 存在键, F)
                : 核验恢复自我服务特征持有(视图, 存在键, 持有者, F);
            if (持有 != B::已完成)
                return 失败(持有 == B::资源失败 ? S::资源失败 : S::结构冲突);

            新持久外设特征头 读回{F, FT, {}};
            if (std::ranges::find(文本类型根, FT) != 文本类型根.end()) {
                if (是存在引用) return 失败(S::结构冲突);
                for (const auto& 字段 : 项.快照->结构.字段组) {
                    if (字段.字段节点 != 当前值字段) continue;
                    const auto* 值 = std::get_if<稳定编码>(&字段.内容);
                    if (读回.文本值 || !值 || !有效(*值)) return 失败(S::结构冲突);
                    读回.文本值 = *值;
                }
                if (!读回.文本值 || !数据.查询节点(*读回.文本值)) return 失败(S::结构冲突);
            }
            结果.push_back(std::move(读回));
        }
        if (会话->读取().get() != &视图) return 失败(S::前提已变化);
        return {S::已读取, std::move(结果)};
    } catch (const std::bad_alloc&) { return 失败(S::资源失败); }
    catch (const std::length_error&) { return 失败(S::资源失败); }
    catch (...) { return 失败(S::结构冲突); }
}

std::pair<基础持久状态, std::optional<新候选窗EC顶层投影>> 新_特征类::读取候选窗EC顶层投影(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    稳定编码 窗口, const std::array<新候选接收顶层特征项, 7>& 窗口角色) const noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    using R = std::pair<S, std::optional<新候选窗EC顶层投影>>;
    if (!原视图 || !有效(窗口)) return {S::入口拒绝, {}};
    std::shared_ptr<基础持久运行包> 会话;
    const auto 失败 = [&](S 状态) -> R {
        return {会话 && 会话->读取() != 原视图 ? S::前提已变化 : 状态, {}};
    };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return 失败(S::入口拒绝);
        auto 状态 = 会话->核验候选基线(候选, 原视图);
        if (状态 != S::已读取) return 失败(状态);

        std::set<稳定编码> 角色特征, 角色类型;
        std::vector<稳定编码> 节点组{窗口};
        for (const auto& 角色 : 窗口角色) {
            if (!有效(角色.特征) || 角色.特征 == 窗口 || !有效(角色.类型根)
                || !角色特征.insert(角色.特征).second || !角色类型.insert(角色.类型根).second)
                return 失败(S::入口拒绝);
            节点组.push_back(角色.特征);
        }

        const auto [原头状态, 原头组] = 读取当前权威外设顶层特征(*原视图, 窗口, {}, {});
        if (原头状态 != S::已读取) return 失败(原头状态);
        if (原头组.size() != 窗口角色.size()) return 失败(S::结构冲突);

        std::lock_guard 锁(新特征互斥);
        if (特征恢复所有者 != this) return 失败(S::入口拒绝);
        std::sort(节点组.begin(), 节点组.end());
        const auto 原批 = 原视图->结构().查询节点组完整结构(节点组);
        if (原批.状态 != B::已完成)
            return 失败(原批.状态 == B::资源失败 ? S::资源失败 : S::结构冲突);
        const auto [候选读状态, 候选批] = 会话->读取候选节点组(候选, 节点组);
        if (候选读状态 != S::已读取) return 失败(候选读状态);
        if (原批.节点组.size() != 节点组.size() || 候选批.节点组.size() != 节点组.size())
            return 失败(S::结构冲突);
        for (std::size_t i = 0; i < 节点组.size(); ++i) {
            const auto& 原项 = 原批.节点组[i];
            const auto& 候选项 = 候选批.节点组[i];
            if (原项.查询节点 != 节点组[i] || 候选项.查询节点 != 节点组[i]
                || !原项.快照 || !候选项.快照
                || 原项.快照->结构.节点.编码 != 节点组[i] || 候选项.快照->结构.节点.编码 != 节点组[i])
                return 失败(S::结构冲突);
        }
        const auto 节点位置 = [&](稳定编码 节点) {
            return static_cast<std::size_t>(std::ranges::lower_bound(节点组, 节点.值, {}, &稳定编码::值) - 节点组.begin());
        };
        const auto 窗口位置 = 节点位置(窗口);
        const auto& 原窗 = *原批.节点组[窗口位置].快照;
        const auto& 候选窗 = *候选批.节点组[窗口位置].快照;
        // 消息可给窗增加入向字段。七个直接持有关系必须与权威前态一致。
        if (候选窗.结构.字段组 != 原窗.结构.字段组
            || 候选窗.入向外部关系组 != 原窗.入向外部关系组
            || 候选窗.出向外部关系组 != 原窗.出向外部关系组)
            return 失败(S::结构冲突);

        std::map<稳定编码, const 基础外部关系*> 直接持有;
        for (const auto& 边 : 原窗.出向外部关系组) {
            if (边.类型 != 基础外部关系类型::父子 || 边.角色或顺序 != 0) continue;
            if (!有效(边.编码) || 边.源节点 != 窗口 || !角色特征.contains(边.目标节点)
                || !直接持有.emplace(边.目标节点, &边).second)
                return 失败(S::结构冲突);
        }
        if (直接持有.size() != 窗口角色.size()) return 失败(S::结构冲突);

        新候选窗EC顶层投影 投影{窗口, {}};
        for (std::size_t i = 0; i < 窗口角色.size(); ++i) {
            const auto& 角色 = 窗口角色[i];
            const auto 原头 = std::ranges::find(原头组, 角色.特征, &新持久外设特征头::特征);
            if (原头 == 原头组.end() || 原头->类型根 != 角色.类型根) return 失败(S::结构冲突);
            const auto* 边 = 直接持有.at(角色.特征);
            const auto 位置 = 节点位置(角色.特征);
            const auto [原状态, 原概念] = 解码恢复顶层特征头(*原批.节点组[位置].快照, 角色.特征, 边);
            const auto [候选状态, 候选概念] = 解码恢复顶层特征头(*候选批.节点组[位置].快照, 角色.特征, 边);
            if (原状态 != B::已完成 || 候选状态 != B::已完成) return 失败(S::结构冲突);
            投影.项[i] = {角色.特征, 角色.类型根, 原概念, 候选概念};
        }
        状态 = 会话->核验候选基线(候选, 原视图);
        if (状态 != S::已读取) return 失败(状态);
        return {S::已读取, std::move(投影)};
    } catch (const std::bad_alloc&) { return 失败(S::资源失败); }
    catch (const std::length_error&) { return 失败(S::资源失败); }
    catch (...) { return 失败(S::结构冲突); }
}

void 新_特征类::装配存在引用读取接口(
    const 特征存在引用读取接口& 读取接口) noexcept {
    std::lock_guard 锁(新特征互斥);
    存在引用读取接口_ = &读取接口;
}

bool 新_特征类::初始化() noexcept {
    try {
        std::lock_guard 锁(新特征互斥);
        if (基础持久运行包::读取已绑定会话(全局基础数据集))
            return 特征恢复所有者 == this && 结构仍存在();
        if (!特征值服务_.初始化()
            || !特征概念服务_.初始化(特征值服务_)) return false;
        if (结构已初始化())
            return 结构仍存在() && 发表特征结构自键() == 基础结构操作状态::已完成;

        auto 建立 = [](稳定编码& 节点) {
            if (有效(节点)) return 节点仍存在(节点);
            节点 = 全局基础数据集.新建节点();
            return 有效(节点);
        };
        if (!std::ranges::all_of(特征结构自键组, [&](const auto& 项) { return 建立(*项.节点); }))
            return false;
        特征结构已发表 = 发表特征结构自键() == 基础结构操作状态::已完成;
        return 特征结构已发表;
    } catch (...) {
        return false;
    }
}

正式指代关系特征类型结果 新_特征类::读取正式指代关系特征类型(稳定编码 FT) {
    using S = 特征概念规则状态;
    if (!有效(FT)) return {S::入口拒绝};
    try {
        std::lock_guard 锁(新特征互斥);
        if (!结构已初始化()) return {S::读取接口未装配};
        const auto 读 = 全局基础数据集.查询完整节点结构(FT);
        if (读.状态 == 基础结构操作状态::资源失败) return {S::资源失败};
        if (读.状态 == 基础结构操作状态::节点不存在) return {S::值不存在};
        if (读.状态 != 基础结构操作状态::已完成 || !读.结构
            || 读.结构->节点.编码 != FT) return {S::内部不一致};

        auto 取唯一 = [&](稳定编码 字段) -> const 基础字段关系* {
            const 基础字段关系* 命中 = nullptr;
            for (const auto& 项 : 读.结构->字段组) {
                if (项.字段节点 != 字段) continue;
                if (命中) return nullptr;
                命中 = &项;
            }
            return 命中;
        };
        const auto* 类型项 = 取唯一(节点类型字段);
        const auto* 类型 = 类型项 ? std::get_if<稳定编码>(&类型项->内容) : nullptr;
        if (!类型 || *类型 != 正式指代类型节点类型) return {S::值不存在};
        const auto* 范围项 = 取唯一(指代内容范围字段);
        const auto* 范围 = 范围项 ? std::get_if<稳定编码>(&范围项->内容) : nullptr;
        const auto* 规范项 = 取唯一(规范条款字段);
        const auto* 规范值 = 规范项 ? std::get_if<基础值>(&规范项->内容) : nullptr;
        const auto* 规范 = 规范值 ? std::get_if<std::string>(&规范值->材料) : nullptr;
        const auto* 比较项 = 取唯一(规范比较字段);
        const auto* 比较值 = 比较项 ? std::get_if<基础值>(&比较项->内容) : nullptr;
        const auto* 比较 = 比较值 ? std::get_if<std::int64_t>(&比较值->材料) : nullptr;
        auto 登记 = 全局基础数据集.查询字段(正式指代类型登记, 指代类型登记字段);
        const auto* 登记节点 = 登记.size() == 1 ? std::get_if<稳定编码>(&登记.front().内容) : nullptr;
        if (!范围 || !有效(*范围) || !规范 || *规范 != 指代关系规范条款
            || !比较 || *比较 != static_cast<std::int64_t>(特征概念比较规则::信息引用身份精确)
            || !登记节点 || *登记节点 != FT) return {S::内部不一致};

        基础只读预期 预期;
        for (const auto n : {FT, *类型, *范围, 正式指代类型登记, 指代类型登记字段,
                节点类型字段, 指代内容范围字段, 规范条款字段, 规范比较字段})
            预期.节点组.emplace_back(基础节点{n});
        for (const auto* 项 : {类型项, 范围项, 规范项, 比较项})
            预期.字段集合组.push_back({FT, 项->字段节点, {}, {*项}});
        预期.字段集合组.push_back({正式指代类型登记, 指代类型登记字段, {}, std::move(登记)});
        const auto 核验 = 全局基础数据集.核验只读预期(预期);
        if (核验 == 基础节点组追加状态::资源失败) return {S::资源失败};
        if (核验 != 基础节点组追加状态::已完成) return {S::前提已变化};
        return {S::已完成, 正式指代关系特征类型信息{FT, *范围, std::move(预期)}};
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (const std::length_error&) {
        return {S::资源失败};
    }
}

正式指代关系特征类型结果 新_特征类::建立或取得正式指代关系特征类型(稳定编码 内容范围) {
    using S = 特征概念规则状态;
    if (!有效(内容范围)) return {S::入口拒绝};
    try {
        std::lock_guard 锁(新特征互斥);
        if (!结构已初始化()) return {S::读取接口未装配};
        auto 登记 = 全局基础数据集.查询字段(正式指代类型登记, 指代类型登记字段);
        if (!登记.empty()) {
            const auto* 当前 = 登记.size() == 1 ? std::get_if<稳定编码>(&登记.front().内容) : nullptr;
            if (!当前) return {S::内部不一致};
            auto 结果 = 读取正式指代关系特征类型(*当前);
            if (结果.信息 && 结果.信息->内容范围() != 内容范围) return {S::入口拒绝};
            return 结果;
        }
        基础节点组追加请求 请求;
        请求.新节点组.push_back({{
            {节点类型字段, 正式指代类型节点类型},
            {指代内容范围字段, 内容范围},
            {规范条款字段, 基础值{std::string{指代关系规范条款}}},
            {规范比较字段, 基础值{static_cast<std::int64_t>(特征概念比较规则::信息引用身份精确)}}}});
        for (const auto n : {内容范围, 正式指代类型登记, 指代类型登记字段,
                节点类型字段, 正式指代类型节点类型, 指代内容范围字段, 规范条款字段, 规范比较字段})
            请求.只读预期.节点组.emplace_back(基础节点{n});
        请求.只读预期.字段集合组.push_back({正式指代类型登记, 指代类型登记字段, {}, std::move(登记)});
        请求.窄写字段键组.push_back({正式指代类型登记, 指代类型登记字段});
        请求.追加字段组.push_back({正式指代类型登记, 指代类型登记字段, 基础组内节点引用{0}});
        const auto 发布 = 全局基础数据集.原子追加节点组(请求);
        using A = 基础节点组追加状态;
        if (发布.状态 == A::已完成 && 发布.新节点组.size() == 1)
            return 读取正式指代关系特征类型(发布.新节点组.front());
        if (发布.状态 == A::资源失败) return {S::资源失败};
        if (发布.状态 == A::预期不符 || 发布.状态 == A::节点不存在 || 发布.状态 == A::引用不存在)
            return {S::前提已变化};
        return {S::内部不一致};
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (const std::length_error&) {
        return {S::资源失败};
    }
}

新语言场景方向实例读取 新_特征类::读取语言场景方向实例(稳定编码 场景) const {
    using S = 基础结构操作状态;
    try {
        std::lock_guard 锁(新特征互斥);
        if (!结构已初始化() || !有效(场景)) return {};
        const auto 持有 = 全局基础数据集.查询字段(场景, 场景方向持有字段);
        std::vector<稳定编码> 节点组{场景};
        std::set<稳定编码> 特征组;
        for (const auto& 字段 : 持有) {
            const auto* F = std::get_if<稳定编码>(&字段.内容);
            if (!F || !有效(*F) || !特征组.insert(*F).second) return {S::内部不一致};
            const auto 采用 = 读取唯一节点字段(*F, 方向当前采用字段);
            if (!采用) return {S::内部不一致};
            节点组.push_back(*F);
            节点组.push_back(*采用);
        }
        const auto 批 = 全局基础数据集.查询节点组完整结构(节点组);
        if (批.状态 != S::已完成) return {批.状态};
        std::map<稳定编码, const 基础联合节点快照*> 图;
        for (const auto& 项 : 批.节点组) {
            if (!项.快照) return {S::节点不存在};
            图.emplace(项.查询节点, &*项.快照);
        }
        const auto 单字段 = [&](稳定编码 节点, 稳定编码 键) -> 基础字段内容 {
            const 基础字段关系* 单 = nullptr;
            for (const auto& 字段 : 图.at(节点)->结构.字段组) {
                if (字段.字段节点 != 键) continue;
                if (单) throw std::logic_error("comparison field repeated");
                单 = &字段;
            }
            if (!单) throw std::logic_error("comparison field missing");
            return 单->内容;
        };
        const auto 引用 = [&](稳定编码 节点, 稳定编码 键) {
            const auto 目标 = std::get<稳定编码>(单字段(节点, 键));
            if (!有效(目标)) throw std::logic_error("comparison reference invalid");
            return 目标;
        };
        std::vector<基础字段关系> 同次持有;
        for (const auto& 字段 : 图.at(场景)->结构.字段组)
            if (字段.字段节点 == 场景方向持有字段) 同次持有.push_back(字段);
        if (同次持有 != 持有) return {S::内部不一致};
        std::set<std::tuple<稳定编码, 稳定编码, 稳定编码>> 键组;
        新语言场景方向实例读取 结果{S::已完成};
        for (const auto F : 特征组) {
            const auto 采用 = 引用(F, 方向当前采用字段);
            const auto& 入向 = 图.at(F)->入向外部关系组;
            if (引用(F, 节点类型字段) != 特征节点类型
                || 引用(采用, 节点类型字段) != 方向采用节点类型
                || 引用(采用, 方向采用特征字段) != F || 入向.size() != 1
                || 入向.front().源节点 != 场景 || 入向.front().类型 != 基础外部关系类型::父子
                || 入向.front().角色或顺序 != 0) return {S::内部不一致};
            const auto 类型 = 引用(F, 特征概念字段);
            const auto 主体 = 引用(F, 方向主体字段);
            const auto 参照 = 引用(F, 方向参照字段);
            const auto 值 = 引用(F, 当前值字段);
            const auto 范围 = std::get<std::vector<std::uint64_t>>(
                std::get<基础值>(单字段(采用, 方向句范围字段)).材料);
            if (主体 == 参照 || 值 != 引用(采用, 当前值字段)
                || 范围.size() != 2 || 范围.front() >= 范围.back()
                || !键组.emplace(类型, 主体, 参照).second) return {S::内部不一致};
            结果.实例组.push_back({场景, 类型, 主体, 参照, 值,
                引用(采用, 方向原消息字段), 引用(采用, 方向原解释字段),
                引用(采用, 方向构式字段), 范围.front(), 范围.back(), F, 采用});
        }
        return 结果;
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (...) { return {S::内部不一致}; }
}

基础节点组追加状态 新_特征类::建立首批语言场景方向实例(稳定编码 场景,
    const std::vector<新语言场景方向实例>& 项组,
    std::vector<基础联合节点快照> 证明, 基础只读预期 只读) {
    using A = 基础节点组追加状态;
    using S = 基础结构操作状态;
    try {
        std::lock_guard 锁(新特征互斥);
        const auto 已有 = 读取语言场景方向实例(场景);
        if (已有.状态 == S::资源失败) return A::资源失败;
        if (已有.状态 != S::已完成) return A::内部不一致;
        const auto 持有 = 全局基础数据集.查询字段(场景, 场景方向持有字段);
        基础节点组追加请求 请求;
        请求.只读预期 = std::move(只读);
        请求.容许新增入向预期组 = std::move(证明);
        请求.只读预期.字段集合组.push_back({场景, 场景方向持有字段, {}, 持有});
        请求.窄写字段键组.push_back({场景, 场景方向持有字段});
        请求.窄关系端点组.push_back(场景);
        std::set<std::tuple<稳定编码, 稳定编码, 稳定编码>> 本批键;
        for (const auto& 项 : 项组) {
            if (项.场景 != 场景 || 项.主体 == 项.参照
                || !本批键.emplace(项.类型, 项.主体, 项.参照).second)
                return A::入口拒绝;
            const auto 在用 = std::ranges::find_if(已有.实例组, [&](const auto& 旧) {
                return 旧.类型 == 项.类型 && 旧.主体 == 项.主体 && 旧.参照 == 项.参照;
            });
            if (在用 != 已有.实例组.end()) continue;
            for (const auto n : {场景, 项.类型, 项.主体, 项.参照, 项.值, 项.消息,
                    项.解释定义, 项.构式, 节点类型字段, 特征节点类型, 特征概念字段, 当前值字段,
                    场景方向持有字段, 方向主体字段, 方向参照字段, 方向当前采用字段, 方向采用节点类型,
                    方向采用特征字段, 方向原消息字段, 方向原解释字段, 方向构式字段, 方向句范围字段})
                请求.只读预期.节点组.push_back({n});
            const 基础组内节点引用 F{请求.新节点组.size()};
            const 基础组内节点引用 采用{F.索引 + 1};
            请求.新节点组.push_back({{{节点类型字段, 特征节点类型}, {特征概念字段, 项.类型},
                {方向主体字段, 项.主体}, {方向参照字段, 项.参照},
                {当前值字段, 项.值}, {方向当前采用字段, 采用}}});
            请求.新节点组.push_back({{{节点类型字段, 方向采用节点类型}, {方向采用特征字段, F},
                {当前值字段, 项.值}, {方向原消息字段, 项.消息}, {方向原解释字段, 项.解释定义},
                {方向构式字段, 项.构式}, {方向句范围字段,
                    基础值{std::vector<std::uint64_t>{项.起始标量, 项.结束标量}}}}});
            请求.追加字段组.push_back({场景, 场景方向持有字段, F});
            请求.追加外部关系组.push_back({场景, F, 基础外部关系类型::父子, 0});
        }
        if (请求.新节点组.empty()) return A::已完成;
        return 全局基础数据集.原子追加节点组(请求).状态;
    } catch (const std::bad_alloc&) { return A::资源失败; }
      catch (const std::length_error&) { return A::资源失败; }
}

正式I64特征类型结果 新_特征类::读取正式I64特征类型(稳定编码 FT) const noexcept {
    using S = 特征概念规则状态;
    try {
        std::lock_guard 锁(新特征互斥);
        if (!结构已初始化()) return {S::读取接口未装配};
        if (读取唯一节点字段(FT, 节点类型字段) != 正式I64类型节点类型)
            return {S::值不存在};
        const auto 来源 = 读取唯一节点字段(FT, 规范来源引用字段);
        if (!来源 || 读取唯一节点字段(*来源, 节点类型字段) != 正式I64规格节点类型
            || 读取唯一节点字段(正式I64类型登记, 温度规格登记字段) != 来源)
            return {S::内部不一致};

        const auto 读定义字段 = [来源](稳定编码 字段) -> std::optional<基础值> {
            const auto 组 = 全局基础数据集.查询字段(*来源, 字段);
            if (组.size() != 1) return {};
            const auto* 值 = std::get_if<基础值>(&组.front().内容);
            return 值 ? std::optional{*值} : std::nullopt;
        };
        const auto 条款字段值 = 读定义字段(规范条款字段);
        const auto 域字段值 = 读定义字段(I64值域字段);
        const auto 比较字段值 = 读定义字段(规范比较字段);
        const auto 单位 = 读取唯一节点字段(*来源, 实例单位字段);
        const auto* 条款 = 条款字段值 ? std::get_if<std::string>(&条款字段值->材料) : nullptr;
        const auto* 域 = 域字段值 ? std::get_if<std::vector<std::int64_t>>(&域字段值->材料) : nullptr;
        const auto* 比较 = 比较字段值 ? std::get_if<std::int64_t>(&比较字段值->材料) : nullptr;
        if (!条款 || *条款 != 首版温度规范条款 || !域 || 域->size() != 2 || !单位
            || !比较 || *比较 != static_cast<std::int64_t>(特征概念比较规则::I64数值))
            return {S::内部不一致};

        特征概念定义 定义;
        定义.材料类型 = 特征概念材料物理类型::I64标量;
        定义.值域 = std::vector<特征概念I64闭区间>{{域->front(), 域->back()}};
        定义.单位 = 单位;
        定义.比较规则 = 特征概念比较规则::I64数值;
        定义.聚合规则 = 特征概念聚合规则::I64连续值归组;
        return {S::已完成, 正式I64特征类型信息{FT, *来源, std::move(定义)}};
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (...) {
        return {S::内部不一致};
    }
}

正式I64特征类型结果 新_特征类::建立或取得先天温度特征类型() noexcept {
    using S = 特征概念规则状态;
    using A = 基础节点组追加状态;
    try {
        constexpr auto 下界 = std::int64_t{-273};
        constexpr auto 上界 = (std::numeric_limits<std::int64_t>::max)();
        for (;;) {
            const auto 先天 = 特征概念服务_.获取先天特征概念();
            if (!先天) return {S::读取接口未装配};
            const auto 单位 = 先天->摄氏度单位;
            std::lock_guard 锁(新特征互斥);
            if (!结构已初始化()) return {S::读取接口未装配};
            const auto 已登记 = 全局基础数据集.查询字段(正式I64类型登记, 温度规格登记字段);
            if (!已登记.empty()) {
                const auto* 来源 = 已登记.size() == 1
                    ? std::get_if<稳定编码>(&已登记.front().内容) : nullptr;
                if (!来源) return {S::内部不一致};
                const auto 类型 = 全局基础数据集.查询目标字段(*来源, 规范来源引用字段);
                if (类型.size() != 1) return {S::内部不一致};
                auto 已有 = 读取正式I64特征类型(类型.front().所属节点);
                if (!已有.信息) return 已有;
                const auto* 域 = std::get_if<std::vector<特征概念I64闭区间>>(&已有.信息->完整域.值域);
                if (已有.信息->完整域.单位 != 单位 || !域 || 域->size() != 1
                    || 域->front() != 特征概念I64闭区间{下界, 上界})
                    return {S::内部不一致};
                return 已有;
            }
            基础节点组追加请求 请求;
            请求.新节点组.push_back({{{节点类型字段, 正式I64规格节点类型},
                {规范条款字段, 基础值{std::string{首版温度规范条款}}},
                {I64值域字段, 基础值{std::vector<std::int64_t>{下界, 上界}}},
                {实例单位字段, 单位},
                {规范比较字段, 基础值{static_cast<std::int64_t>(特征概念比较规则::I64数值)}}}});
            请求.新节点组.push_back({{{节点类型字段, 正式I64类型节点类型},
                {规范来源引用字段, 基础组内节点引用{0}}}});
            请求.只读预期.节点组 = {{单位}, {正式I64类型登记}, {温度规格登记字段}};
            请求.只读预期.字段集合组.push_back({正式I64类型登记, 温度规格登记字段, {}, 已登记});
            请求.窄写字段键组.push_back({正式I64类型登记, 温度规格登记字段});
            请求.追加字段组.push_back({正式I64类型登记, 温度规格登记字段, 基础组内节点引用{0}});
            const auto 发表 = 全局基础数据集.原子追加节点组(请求);
            if (发表.状态 == A::已完成)
                return 读取正式I64特征类型(发表.新节点组.at(1));
            if (发表.状态 == A::预期不符 || 发表.状态 == A::节点不存在 || 发表.状态 == A::引用不存在)
                continue;
            if (发表.状态 == A::资源失败) return {S::资源失败};
            return {S::内部不一致};
        }
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (...) {
        return {S::内部不一致};
    }
}

新特征写入状态 新_特征类::准备特征初值保护(
    稳定编码 概念, std::optional<新特征准确值> 值) noexcept {
    using S = 新特征写入状态;
    try {
        std::lock_guard 锁(新特征互斥);
        const auto definition = 特征概念服务_.获取特征概念(概念);
        if (!definition) return S::概念不存在;
        if (是本叶禁止实例写入的引用类型(*definition))
            return 值 ? S::材料类型不相容 : S::已完成;
        if (definition->材料类型 == 特征概念材料物理类型::需求节点引用) {
            if (!需求引用读取接口_) return S::入口拒绝;
            if (!值) return S::已完成;
            特征概念规则状态 status = 特征概念规则状态::已完成;
            if (准确值与概念相容(*definition, *值, 特征值服务_,
                存在引用读取接口_, 需求引用读取接口_, &status)) return S::已完成;
            return status == 特征概念规则状态::资源失败 ? S::资源失败
                : status == 特征概念规则状态::前提已变化 ? S::前提已变化
                : status == 特征概念规则状态::读取接口未装配 ? S::入口拒绝 : S::材料类型不相容;
        }
        if (!值 || (definition->比较规则 != 特征概念比较规则::存在集合身份判等
            && definition->比较规则 != 特征概念比较规则::概念集合身份判等)) return S::已完成;
        const auto* material = std::get_if<稳定编码>(&*值);
        if (!material) return S::材料类型不相容;
        const auto root = 特征概念服务_.比较单特征概念(概念, 概念);
        if (root.状态 != 特征概念规则状态::已完成 || !root.特征类型根)
            return S::结构不一致;
        const auto result = definition->比较规则 == 特征概念比较规则::概念集合身份判等
            ? 特征概念服务_.确保概念集合材料保护(*root.特征类型根, *material, 特征值服务_)
            : 特征概念服务_.确保存在集合材料保护(*root.特征类型根, *material, 特征值服务_);
        switch (result) {
        case 特征概念规则状态::已完成: return S::已完成;
        case 特征概念规则状态::前提已变化: return S::前提已变化;
        case 特征概念规则状态::资源失败: return S::资源失败;
        case 特征概念规则状态::材料类型不相容: return S::材料类型不相容;
        case 特征概念规则状态::值不存在: return S::入口拒绝;
        default: return S::结构不一致;
        }
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (...) { return S::结构不一致; }
}
稳定编码 新_特征类::建立特征(
    稳定编码 特征概念节点,
    std::optional<新特征准确值> 实际值) noexcept {
    std::unique_lock 锁(新特征互斥);
    const auto definition = 特征概念服务_.获取特征概念(特征概念节点);
    if (definition && definition->比较规则 == 特征概念比较规则::存在集合身份判等 && 实际值) {
        const auto* material = std::get_if<稳定编码>(&*实际值);
        if (!material || 特征概念服务_.核验存在集合材料保护(
            比较类型根(特征概念服务_, 特征概念节点), *material, 特征值服务_)
                != 特征概念规则状态::已完成)
            特征联合更新故障(L"未保护存在集合初值必须使用建立特征强类型入口");
    }
    // 空信息F在强类型入口内按轮重读，包装器不保留额外的递归锁层。
    if (!实际值 && definition && 是本叶禁止实例写入的引用类型(*definition))
        锁.unlock();
    return 建立特征强类型(特征概念节点, 实际值).特征节点.value_or(稳定编码{});
}
新特征建立结果 新_特征类::建立并挂接空信息引用特征(
    稳定编码 C, const 新空特征持有参与接口& 持有) noexcept {
    bool 已发表 = false;
    try {
        std::lock_guard 锁(新特征互斥);
        if (!结构已初始化()) return {新特征写入状态::入口拒绝, {}};
        // 参与者捕获的是调用者本轮材料；本入口只尝试一次，零发表由调用者重读。
        auto 请求 = 持有.构造空特征持有(基础组内节点引用{0});
        if (!请求.新节点组.empty()) 特征联合更新故障(L"空特征持有参与者不能新建节点");
        const auto 结果 = 发布空信息引用特征组合(C, 请求, {}, 已发表);
        return {结果.状态, 结果.特征节点};
    } catch (const std::bad_alloc&) {
        if (已发表) 特征联合更新故障(L"空特征发表后的回执处理资源失败");
        return {新特征写入状态::资源失败, {}};
    } catch (const std::length_error&) {
        if (已发表) 特征联合更新故障(L"空特征发表后的回执处理容量失败");
        return {新特征写入状态::资源失败, {}};
    } catch (...) { 特征联合更新故障(L"空特征及持有共同建立异常"); }
}

新特征建立结果 新_特征类::建立并挂接待完善空特征(
    稳定编码 C, const 新空特征持有参与接口& 持有) noexcept {
    using W = 新特征写入状态;
    using R = 特征概念规则状态;
    using A = 基础节点组追加状态;
    try {
        std::lock_guard 锁(新特征互斥);
        if (!结构已初始化()) return {W::入口拒绝};
        const auto 概念 = 特征概念服务_.按节点读取待完善特征概念(C);
        if (概念.状态 == R::前提已变化) return {W::前提已变化};
        if (概念.状态 == R::资源失败) return {W::资源失败};
        if (!概念.信息 || !概念.节点快照) {
            if (概念.状态 == R::值不存在) return {W::概念不存在};
            if (概念.状态 == R::读取接口未装配 || 概念.状态 == R::入口拒绝)
                return {W::入口拒绝};
            return {W::结构不一致};
        }

        auto 请求 = 持有.构造空特征持有(基础组内节点引用{0});
        if (!请求.新节点组.empty()) return {W::结构不一致};
        const auto 是持有写入 = [](const auto& 字段) {
            const auto* 引用 = std::get_if<基础组内节点引用>(&字段.内容);
            return 引用 && 引用->索引 == 0;
        };
        const auto& 字段组 = 请求.追加字段组;
        const auto 位置 = std::find_if(字段组.begin(), 字段组.end(), 是持有写入);
        if (位置 == 字段组.end() || std::any_of(std::next(位置), 字段组.end(), 是持有写入))
            return {W::入口拒绝};

        std::optional<稳定编码> 既有;
        for (const auto& 项 : 全局基础数据集.查询字段(位置->所属节点, 位置->字段节点)) {
            const auto* F = std::get_if<稳定编码>(&项.内容);
            if (!F || !有效(*F) || 读取唯一节点字段(*F, 节点类型字段) != 特征节点类型)
                return {W::结构不一致};
            if (读取唯一节点字段(*F, 特征概念字段) != C) continue;
            if (既有) return {W::结构不一致};
            既有 = *F;
        }
        if (既有) return {W::无变化, 既有};
        if (概念.信息->已完善) return {W::前提已变化};

        请求.新节点组.push_back({{{节点类型字段, 特征节点类型}, {特征概念字段, C}}});
        请求.预期联合节点组.push_back(*概念.节点快照);
        for (const auto n : {节点类型字段, 特征节点类型, 特征概念字段, C}) {
            if (std::none_of(请求.只读预期.节点组.begin(), 请求.只读预期.节点组.end(),
                [&](const auto& 项) { return 项.编码 == n; })) 请求.只读预期.节点组.push_back({n});
        }
        const auto 发布 = 全局基础数据集.原子追加节点组(请求);
        if (发布.状态 == A::资源失败) return {W::资源失败};
        if (发布.状态 == A::预期不符 || 发布.状态 == A::节点不存在 || 发布.状态 == A::引用不存在)
            return {W::前提已变化};
        if (发布.状态 != A::已完成) return {W::结构不一致};
        if (发布.新节点组.size() != 1)
            特征联合更新故障(L"待完善空实例发布回执缺少唯一F。");
        return {W::已完成, 发布.新节点组.front()};
    } catch (const std::bad_alloc&) {
        return {W::资源失败};
    } catch (const std::length_error&) {
        return {W::资源失败};
    } catch (...) {
        return {W::结构不一致};
    }
}

特征概念规则状态 新_特征类::附入待完善实例补全字段(
    基础节点组追加请求& 请求, const 基础联合节点快照& 概念,
    std::optional<稳定编码> 单位, 稳定编码 整树根, 稳定编码 适用,
    std::span<const 稳定编码> 候选持有者, const 新_存在类& 存在服务,
    const 概念_特征类& 概念服务, std::int64_t& 实例数) {
    using S = 特征概念规则状态;
    using D = 新存在顶层特征定位状态;
    using R = 基础结构操作状态;
    const auto 合并 = [&](const std::vector<基础联合节点快照>& 组) {
        for (const auto& 项 : 组) {
            const auto 是否已有 = std::find_if(请求.预期联合节点组.begin(), 请求.预期联合节点组.end(),
                [&](const auto& 原) { return 原.结构.节点 == 项.结构.节点; });
            if (是否已有 == 请求.预期联合节点组.end()) 请求.预期联合节点组.push_back(项);
            else if (!联合快照相等(*是否已有, 项)) return false;
        }
        return true;
    };
    std::set<稳定编码> 未绑定;
    for (const auto& 引用 : 概念.入向字段组) {
        if (引用.字段节点 == 特征概念字段 && !未绑定.insert(引用.所属节点).second)
            return S::内部不一致;
    }
    if (未绑定.empty()) return S::已完成;
    const auto 总组 = 未绑定;
    const std::set<稳定编码> 持有者(候选持有者.begin(), 候选持有者.end());
    for (const auto E : 持有者) {
        const auto 定位 = 存在服务.读取存在顶层特征定位保护(E);
        if (定位.状态 == D::资源失败) return S::资源失败;
        if (定位.状态 == D::前提已变化) return S::前提已变化;
        if (定位.状态 == D::依赖未就绪) return S::读取接口未装配;
        if (!定位.信息) continue;
        const auto& 顶层 = 定位.信息->顶层特征节点组;
        const auto 在此持有 = std::find_if(顶层.begin(), 顶层.end(), [&](auto F) { return 总组.contains(F); });
        if (在此持有 == 顶层.end()) continue;
        if (!未绑定.erase(*在此持有) || std::any_of(std::next(在此持有), 顶层.end(),
                [&](auto F) { return 总组.contains(F); })) return S::入口拒绝;
        const auto 归属 = 存在服务.比较存在与概念信息(E, 适用, true);
        if (归属.状态 != S::已完成) return 归属.状态;
        if (归属.归属 != 特征成员概念归属::属于) return S::成员归属未知;
        if (!合并(定位.完整保护) || !合并(归属.依据保护)) return S::前提已变化;

        const auto 批 = 全局基础数据集.查询节点组完整结构(顶层);
        if (批.状态 == R::资源失败) return S::资源失败;
        if (批.状态 != R::已完成 || 批.节点组.size() != 顶层.size()) return S::前提已变化;
        for (const auto& 行 : 批.节点组) {
            if (!行.快照 || !合并({*行.快照})) return S::前提已变化;
            const auto& 属性 = 行.快照->结构.字段组;
            const auto 读 = [&](稳定编码 字段) -> std::optional<稳定编码> {
                const auto it = std::find_if(属性.begin(), 属性.end(), [&](const auto& f) { return f.字段节点 == 字段; });
                const auto* n = it == 属性.end() ? nullptr : std::get_if<稳定编码>(&it->内容);
                return n ? std::optional{*n} : std::nullopt;
            };
            const auto C = 读(特征概念字段);
            if (读(节点类型字段) != 特征节点类型 || !C) return S::内部不一致;
            if (行.查询节点 == *在此持有) {
                if (*C != 概念.结构.节点.编码 || 属性.size() != 2) return S::前提已变化;
                if (单位) 请求.追加字段组.push_back({行.查询节点, 实例单位字段, *单位});
                continue;
            }
            const auto 同类 = 概念服务.比较单特征概念(*C, 整树根);
            if (同类.状态 == S::成员归属未知 || 同类.状态 == S::前提已变化 || 同类.状态 == S::资源失败)
                return 同类.状态;
            if (同类.状态 == S::已完成) {
                if (同类.特征类型根 == 整树根) return S::入口拒绝;
            } else if (!概念服务.是待完善特征概念节点(*C)) {
                return S::前提已变化;
            }
        }
    }
    if (!未绑定.empty()) return S::成员归属未知;
    if (总组.size() > static_cast<std::size_t>((std::numeric_limits<std::int64_t>::max)()))
        return S::资源失败;
    实例数 = static_cast<std::int64_t>(总组.size());
    if (单位) 请求.只读预期.节点组.push_back({实例单位字段});
    return S::已完成;
}

新特征建立结果 新_特征类::建立特征强类型(
    稳定编码 特征概念节点,
    std::optional<新特征准确值> 实际值) noexcept {
    const auto 记录诊断 = [](std::wstring_view 阶段, std::optional<std::uint32_t> 状态 = std::nullopt) noexcept {
        try {
            std::wostringstream 内容;
            内容 << 阶段;
            if (状态) 内容 << L"；底层状态=" << *状态;
            (void)记录运行日志(L"特征", L"建立强类型特征诊断", 内容.str());
        } catch (...) {}
    };
    bool 正在建立空信息实例 = false;
    bool 空信息实例已发布 = false;
    try {
        std::unique_lock 锁(新特征互斥);
        if (!结构仍存在()
            || !特征概念服务_.是特征概念节点(特征概念节点)) {
            return {};
        }
        const auto 概念信息 = 特征概念服务_.获取特征概念(特征概念节点);
        if (!概念信息) return {新特征写入状态::概念不存在, {}};
        if (是服务权限普通写入(特征概念服务_, *概念信息)) return {新特征写入状态::入口拒绝, {}};
        if (是本叶禁止实例写入的引用类型(*概念信息)) {
            if (实际值) return {新特征写入状态::材料类型不相容, {}};
            正在建立空信息实例 = true;
            锁.unlock();
            for (;;) {
                // 每轮持有独立锁；零发表变化时退出本轮材料和锁后再读取。
                std::lock_guard 本轮锁(新特征互斥);
                const auto 读取缺失原因 = [&]() -> 新特征建立结果 {
                    const auto 当前 = 全局基础数据集.查询完整节点结构(特征概念节点);
                    if (当前.状态 == 基础结构操作状态::资源失败)
                        return {新特征写入状态::资源失败, {}};
                    if (当前.状态 == 基础结构操作状态::节点不存在)
                        return {新特征写入状态::概念不存在, {}};
                    特征联合更新故障(L"空信息引用实例发布缺少结构引用，概念仍存在");
                };
                // 只出具本owner的空F片段；FC计数字段由概念owner出具并共同发布。
                基础节点组追加请求 请求;
                基础组内新节点 新节点;
                新节点.字段组 = {{节点类型字段, 特征节点类型},
                    {特征概念字段, 特征概念节点}};
                请求.只读预期.节点组 = {{节点类型字段}, {特征节点类型},
                    {特征概念字段}, {特征概念节点}};
                请求.新节点组.push_back(std::move(新节点));
                const auto 封存 = 全局基础数据集.封存原子追加片段(请求);
                using S = 基础节点组追加状态;
                if (封存.状态 == S::资源失败) return {新特征写入状态::资源失败, {}};
                if (封存.状态 == S::预期不符) continue;
                if (封存.状态 == S::节点不存在 || 封存.状态 == S::引用不存在)
                    return 读取缺失原因();
                if (封存.状态 != S::已完成 || !封存.片段)
                    特征联合更新故障(L"空信息引用实例片段不符合结构合同");
                const auto 发布 = 特征概念服务_.联合发布新增空实例引用(特征概念节点, *封存.片段);
                if (发布.状态 == S::资源失败) return {新特征写入状态::资源失败, {}};
                if (发布.状态 == S::预期不符) continue;
                if (发布.状态 == S::入口拒绝) return {新特征写入状态::材料类型不相容, {}};
                if (发布.状态 == S::节点不存在 || 发布.状态 == S::引用不存在)
                    return 读取缺失原因();
                if (发布.状态 != S::已完成)
                    特征联合更新故障(L"空信息引用实例联合发布返回非法状态");
                空信息实例已发布 = true;
                if (发布.片段回执组.size() != 2)
                    特征联合更新故障(L"空信息引用实例联合发布回执不完整");
                const 基础片段发布回执* 实例回执 = nullptr;
                for (const auto& 回执 : 发布.片段回执组) if (回执.对应片段(*封存.片段)) {
                    if (实例回执) 特征联合更新故障(L"空信息引用实例片段回执重复");
                    实例回执 = &回执;
                }
                if (!实例回执 || 实例回执->新节点组().size() != 1)
                    特征联合更新故障(L"空信息引用实例没有唯一新节点回执");
                const auto 节点 = 实例回执->新节点组().front();
                return {新特征写入状态::已完成, 节点};
            }
        }
        if (概念信息->材料类型 == 特征概念材料物理类型::需求节点引用
            && !需求引用读取接口_) return {新特征写入状态::入口拒绝, {}};

        auto 模板概念节点 = 特征概念节点;
        auto 模板概念信息 = 概念信息;
        if (实际值) {
            特征概念规则状态 status = 特征概念规则状态::已完成;
            if (!准确值与概念相容(
                    *概念信息, *实际值, 特征值服务_, 存在引用读取接口_, 需求引用读取接口_, &status)) {
                return {status == 特征概念规则状态::资源失败 ? 新特征写入状态::资源失败
                    : status == 特征概念规则状态::前提已变化 ? 新特征写入状态::前提已变化
                    : status == 特征概念规则状态::读取接口未装配 ? 新特征写入状态::入口拒绝
                    : 新特征写入状态::材料类型不相容, {}};
            }
            if (概念信息->材料类型 == 特征概念材料物理类型::存在节点引用
            || 概念信息->材料类型 == 特征概念材料物理类型::需求节点引用) {
                模板概念节点 = 特征概念节点;
                模板概念信息 = 概念信息;
            } else {
            const auto 类型定位 = 特征概念服务_.比较单特征概念(
                特征概念节点, 特征概念节点);
            if (类型定位.状态 != 特征概念规则状态::已完成
                || !类型定位.特征类型根) {
                return {};
            }
            if (概念信息->比较规则 == 特征概念比较规则::存在集合身份判等
                || 概念信息->比较规则 == 特征概念比较规则::概念集合身份判等) {
                const auto* n = std::get_if<稳定编码>(&*实际值);
                if (!n) return {};
                const auto protection = 概念信息->比较规则 == 特征概念比较规则::概念集合身份判等
                    ? 特征概念服务_.确保概念集合材料保护(*类型定位.特征类型根,*n,特征值服务_)
                    : 特征概念服务_.确保存在集合材料保护(*类型定位.特征类型根,*n,特征值服务_);
                if (protection != 特征概念规则状态::已完成) {
                    记录诊断(L"存在集合材料保护失败",
                        static_cast<std::uint32_t>(protection));
                    return {protection == 特征概念规则状态::前提已变化
                        ? 新特征写入状态::前提已变化 : protection == 特征概念规则状态::资源失败
                            ? 新特征写入状态::资源失败 : 新特征写入状态::结构不一致, {}};
                }
            }
            const auto 查找结果 = 特征概念服务_.查找值对应的最具体概念(
                特征概念服务_.读取实例所属特征类型(特征概念节点).value_or(*类型定位.特征类型根), *实际值,
                概念信息->单位, 特征值服务_);
            if (查找结果.状态 == 特征概念查找状态::已找到
                && 查找结果.概念节点) {
                模板概念节点 = *查找结果.概念节点;
            } else if (查找结果.状态 == 特征概念查找状态::未找到
                || 查找结果.状态 == 特征概念查找状态::匹配冲突) {
                模板概念节点 = *类型定位.特征类型根;
            } else {
                记录诊断(L"值对应的最具体概念查找失败",
                    static_cast<std::uint32_t>(查找结果.状态));
                return {查找结果.状态 == 特征概念查找状态::前提已变化
                    ? 新特征写入状态::前提已变化 : 查找结果.状态 == 特征概念查找状态::资源失败
                        ? 新特征写入状态::资源失败 : 新特征写入状态::结构不一致, {}};
            }
            模板概念信息 = 特征概念服务_.获取特征概念(模板概念节点);
            if (!模板概念信息) return {};
            }
        }

        const auto 节点 = 全局基础数据集.新建节点();
        if (!有效(节点)) return {新特征写入状态::资源失败, {}};
        std::vector<稳定编码> 已写字段;
        const auto 类型关系 = 全局基础数据集.添加字段节点(
            节点, 节点类型字段, 特征节点类型);
        if (有效(类型关系)) 已写字段.push_back(类型关系);
        const auto 概念关系 = 有效(类型关系)
            ? 全局基础数据集.添加字段节点(
                节点, 特征概念字段, 模板概念节点)
            : 稳定编码{};
        if (有效(概念关系)) 已写字段.push_back(概念关系);
        bool 完成 = 有效(类型关系) && 有效(概念关系);
        if (完成 && 模板概念信息->单位) {
            const auto 单位关系 = 全局基础数据集.添加字段节点(
                节点, 实例单位字段, *模板概念信息->单位);
            if (有效(单位关系)) 已写字段.push_back(单位关系);
            完成 = 有效(单位关系);
        }
        if (!完成) {
            回滚字段和节点(节点, 已写字段);
            return {新特征写入状态::资源失败, {}};
        }
        if (!特征概念服务_.增加当前实例引用(模板概念节点)) {
            回滚字段和节点(节点, 已写字段);
            记录诊断(L"特征概念当前实例引用增加失败");
            return {新特征写入状态::结构不一致, {}};
        }
        return {新特征写入状态::已完成, 节点};
    } catch (const std::bad_alloc&) {
        if (空信息实例已发布) 特征联合更新故障(L"空信息引用实例已发布，读回资源失败，保留事实");
        return {新特征写入状态::资源失败, {}};
    } catch (const std::length_error&) {
        if (空信息实例已发布) 特征联合更新故障(L"空信息引用实例已发布，读回长度资源失败，保留事实");
        return {正在建立空信息实例 ? 新特征写入状态::资源失败 : 新特征写入状态::结构不一致, {}};
    } catch (...) {
        if (空信息实例已发布) 特征联合更新故障(L"空信息引用实例已发布，后续工程异常，保留事实");
        return {新特征写入状态::结构不一致, {}};
    }
}

先天特征类型槽结果 新_特征类::读取所属整体类型() const noexcept {
    return 特征概念服务_.读取先天特征类型槽(先天特征类型槽::所属整体);
}

基础片段封存结果 新_特征类::准备所属整体首值追加(基础节点组追加请求& 请求,
    稳定编码 类型, 稳定编码 父, 基础组内节点引用& 特征) const {
    using A = 基础节点组追加状态;
    const auto 保活键 = 特征概念服务_.存在集合成员保护字段();
    if (!结构仍存在() || !有效(父) || !有效(保活键) || !存在成员身份读取接口_)
        return {A::入口拒绝, {}};
    auto 计数 = 特征概念服务_.封存新增先天实例计数(先天特征类型槽::所属整体, 类型, 1);
    if (计数.状态 != A::已完成 || !计数.片段) return 计数;
    特征 = 基础组内节点引用{请求.新节点组.size()};
    const 基础组内节点引用 命中{特征.索引 + 1};
    请求.新节点组.push_back({{{节点类型字段, 特征节点类型}, {特征概念字段, 类型},
        {当前值字段, 父}, {标准值字段, 父}, {保活键, 父}, {历史值命中记录字段, 命中}}});
    请求.新节点组.push_back({{{节点类型字段, 历史值命中记录节点类型},
        {历史值记录准确值字段, 父}, {历史值记录命中次数字段, 基础值{std::int64_t{1}}},
        {历史值记录所属特征字段, 特征}}});
    for (const auto n : {节点类型字段, 特征节点类型, 特征概念字段, 类型, 父, 保活键,
            当前值字段, 标准值字段, 历史值命中记录字段, 历史值命中记录节点类型,
            历史值记录准确值字段, 历史值记录命中次数字段, 历史值记录所属特征字段})
        请求.只读预期.节点组.push_back({n});
    return 计数;
}

新指代关系初建准备结果 新_特征类::准备指代关系实例初建组(
    稳定编码 C, 基础节点组追加请求 请求, const std::vector<新指代关系初建项>& 项组) {
    using A = 基础节点组追加状态;
    if (!有效(C)) return {A::入口拒绝, {}};
    try {
        std::optional<基础封存追加片段> 计数片段;
        if (!项组.empty()) {
            auto 计数 = 特征概念服务_.封存新增指代关系实例计数(C, 项组.size());
            if (计数.状态 != A::已完成) return {计数.状态, {}};
            if (!计数.片段) return {A::内部不一致, {}};
            计数片段 = std::move(计数.片段);
        } else {
            const auto 槽 = 特征概念服务_.读取先天特征类型槽(先天特征类型槽::指代关系);
            if (槽.状态 == 特征概念规则状态::资源失败) return {A::资源失败, {}};
            if (槽.状态 == 特征概念规则状态::前提已变化) return {A::预期不符, {}};
            if (槽.状态 != 特征概念规则状态::已完成 || 槽.类型根 != C || !槽.指代正式类型)
                return {A::入口拒绝, {}};
            请求.预期联合节点组.insert(请求.预期联合节点组.end(),
                槽.完整保护组.begin(), 槽.完整保护组.end());
        }
        std::lock_guard 锁(新特征互斥);
        if (!结构已初始化()) return {A::入口拒绝, {}};

        新指代关系初建准备 准备;
        准备.owner_ = this;
        准备.概念_ = C;
        准备.计数片段_ = std::move(计数片段);
        const auto 原槽数 = 请求.新节点组.size();
        std::set<std::size_t> 宿主组;
        for (const auto& 项 : 项组) {
            if (项.宿主.索引 >= 原槽数 || !有效(项.宿主持有键)
                || !宿主组.insert(项.宿主.索引).second) return {A::入口拒绝, {}};
            auto& 宿主字段 = 请求.新节点组[项.宿主.索引].字段组;
            if (std::ranges::any_of(宿主字段, [&](const auto& 字段) { return 字段.字段节点 == 项.宿主持有键; }))
                return {A::入口拒绝, {}};
            const 基础组内节点引用 F{请求.新节点组.size()};
            宿主字段.push_back({项.宿主持有键, F});
            基础组内新节点 特征{{{节点类型字段, 特征节点类型}, {特征概念字段, C}}};
            请求.只读预期.节点组.push_back({项.宿主持有键});
            std::optional<稳定编码> 首值;
            if (项.值) {
                const auto& 保护 = *项.值;
                首值 = 保护.目标();
                if (!有效(*首值)) return {A::入口拒绝, {}};
                请求.只读预期.节点组.push_back({*首值});
                const 基础组内节点引用 命中{F.索引 + 1};
                特征.字段组.push_back({当前值字段, *首值});
                特征.字段组.push_back({标准值字段, *首值});
                特征.字段组.push_back({历史值命中记录字段, 命中});
                请求.新节点组.push_back(std::move(特征));
                请求.新节点组.push_back({{{节点类型字段, 历史值命中记录节点类型},
                    {历史值记录准确值字段, *首值},
                    {历史值记录命中次数字段, 基础值{std::int64_t{1}}},
                    {历史值记录所属特征字段, F}}});
                请求.容许新增入向预期组.insert(请求.容许新增入向预期组.end(),
                    保护.联合预期().begin(), 保护.联合预期().end());
                const auto& 窄 = 保护.材料预期();
                请求.只读预期.节点组.insert(请求.只读预期.节点组.end(), 窄.节点组.begin(), 窄.节点组.end());
                请求.只读预期.字段集合组.insert(请求.只读预期.字段集合组.end(),
                    窄.字段集合组.begin(), 窄.字段集合组.end());
                请求.只读预期.外部关系集合组.insert(请求.只读预期.外部关系集合组.end(),
                    窄.外部关系集合组.begin(), 窄.外部关系集合组.end());
            } else {
                请求.新节点组.push_back(std::move(特征));
            }
            请求.追加外部关系组.push_back({项.宿主, F, 基础外部关系类型::父子, 0});
            准备.项组_.push_back({项.宿主, F, 首值, 首值.has_value()});
        }
        for (const auto n : {节点类型字段, 特征节点类型, 特征概念字段, C, 当前值字段,
                标准值字段, 历史值命中记录字段, 历史值命中记录节点类型, 历史值记录准确值字段,
                历史值记录命中次数字段, 历史值记录所属特征字段})
            请求.只读预期.节点组.push_back({n});
        准备.请求_ = std::move(请求);
        return {A::已完成, std::move(准备)};
    } catch (const std::bad_alloc&) {
        return {A::资源失败, {}};
    } catch (const std::length_error&) {
        return {A::资源失败, {}};
    }
}

基础节点组追加状态 新_特征类::准备指代关系当前值组(
    新指代关系初建准备& 准备, const std::vector<新指代关系更新项>& 项组) {
    using A = 基础节点组追加状态;
    using B = 基础结构操作状态;
    if (准备.owner_ != this || 准备.状态已准备_ || 准备.提交已尝试_ || 准备.业务片段_)
        return A::入口拒绝;
    try {
        std::lock_guard 锁(新特征互斥);
        auto 请求 = 准备.请求_;
        auto 状态项 = 准备.项组_;
        std::set<稳定编码> 已处理;
        for (const auto& 项 : 项组) {
            if (!有效(项.宿主) || !有效(项.特征) || !有效(项.宿主持有键)
                || !已处理.insert(项.特征).second
                || std::ranges::any_of(状态项, [&](const auto& i) {
                    return std::get_if<稳定编码>(&i.特征) && std::get<稳定编码>(i.特征) == 项.特征;
                })) return A::入口拒绝;
            auto 读 = 全局基础数据集.查询节点组完整结构({项.特征, 项.宿主});
            if (读.状态 == B::资源失败) return A::资源失败;
            if (读.状态 == B::节点不存在) return A::预期不符;
            if (读.状态 != B::已完成 || 读.节点组.size() != 2) return A::内部不一致;
            const auto F = std::ranges::find(读.节点组, 项.特征, &基础联合节点读取项::查询节点);
            const auto P = std::ranges::find(读.节点组, 项.宿主, &基础联合节点读取项::查询节点);
            if (F == 读.节点组.end() || P == 读.节点组.end() || !F->快照 || !P->快照)
                return A::预期不符;
            const auto& 结构 = F->快照->结构;
            const auto 持有 = std::ranges::count_if(P->快照->结构.字段组, [&](const auto& f) {
                return f.字段节点 == 项.宿主持有键 && f.内容 == 基础字段内容{项.特征};
            });
            if (持有 != 1 || std::ranges::count_if(F->快照->入向外部关系组, [&](const auto& e) {
                    return e.源节点 == 项.宿主 && e.类型 == 基础外部关系类型::父子;
                }) != 1) return A::预期不符;
            auto 单引用 = [&](稳定编码 键, std::optional<稳定编码>& out) {
                for (const auto& f : 结构.字段组) {
                    if (f.字段节点 != 键) continue;
                    const auto* n = std::get_if<稳定编码>(&f.内容);
                    if (out || !n || !有效(*n)) return false;
                    out = *n;
                }
                return true;
            };
            std::optional<稳定编码> 类型, C, 当前, 标准;
            if (!单引用(节点类型字段, 类型) || 类型 != 特征节点类型
                || !单引用(特征概念字段, C) || C != 准备.概念_
                || !单引用(当前值字段, 当前) || !单引用(标准值字段, 标准))
                return A::内部不一致;

            请求.预期联合节点组.push_back(*F->快照);
            请求.容许新增入向预期组.push_back(*P->快照);
            请求.只读预期.节点组.push_back({项.宿主});
            std::optional<稳定编码> 目标;
            if (项.值) {
                const auto& 保护 = *项.值;
                目标 = 保护.目标();
                if (!有效(*目标)) return A::入口拒绝;
                请求.只读预期.节点组.push_back({*目标});
                const auto& 窄 = 保护.材料预期();
                请求.容许新增入向预期组.insert(请求.容许新增入向预期组.end(),
                    保护.联合预期().begin(), 保护.联合预期().end());
                请求.只读预期.节点组.insert(请求.只读预期.节点组.end(), 窄.节点组.begin(), 窄.节点组.end());
                请求.只读预期.字段集合组.insert(请求.只读预期.字段集合组.end(),
                    窄.字段集合组.begin(), 窄.字段集合组.end());
                请求.只读预期.外部关系集合组.insert(请求.只读预期.外部关系集合组.end(),
                    窄.外部关系集合组.begin(), 窄.外部关系集合组.end());

            }
            if (目标 == 当前) continue;
            if (目标) {
                auto 历史 = 读取历史值命中记录(项.特征);
                if (!历史) return A::内部不一致;
                std::map<稳定编码, std::int64_t> 次数组;
                std::optional<稳定编码> 目标次数字段;
                for (const auto& h : *历史) {
                    const auto* n = std::get_if<稳定编码>(&h.值);
                    if (!n || h.所属特征 != 项.特征 || !次数组.emplace(*n, h.命中次数).second)
                        return A::内部不一致;
                    const auto 命中 = 全局基础数据集.查询节点组完整结构({h.记录节点});
                    if (命中.状态 == B::资源失败) return A::资源失败;
                    if (命中.状态 != B::已完成 || 命中.节点组.size() != 1
                        || !命中.节点组.front().快照) return A::预期不符;
                    const auto& 快照 = *命中.节点组.front().快照;
                    const auto 数量 = std::ranges::find(快照.结构.字段组, h.命中次数字段关系, &基础字段关系::编码);
                    if (数量 == 快照.结构.字段组.end() || 数量->内容 != 基础字段内容{基础值{h.命中次数}})
                        return A::预期不符;
                    请求.预期联合节点组.push_back(快照);
                    if (*n == *目标) 目标次数字段 = h.命中次数字段关系;
                }
                if ((当前 && !次数组.contains(*当前)) || (标准 && !次数组.contains(*标准))
                    || (!标准 && !次数组.empty())) return A::内部不一致;
                const auto old = 次数组.find(*目标);
                std::int64_t 目标次数 = 1;
                const auto 标准次数 = 标准 ? 次数组.at(*标准) : 0;
                if (old == 次数组.end()) {
                    const auto 槽 = 基础组内节点引用{请求.新节点组.size()};
                    请求.新节点组.push_back({{{节点类型字段, 历史值命中记录节点类型},
                        {历史值记录准确值字段, *目标}, {历史值记录命中次数字段, 基础值{目标次数}},
                        {历史值记录所属特征字段, 项.特征}}});
                    请求.追加字段组.push_back({项.特征, 历史值命中记录字段, 槽});
                } else {
                    if (old->second == (std::numeric_limits<std::int64_t>::max)() || !目标次数字段)
                        return A::内部不一致;
                    目标次数 = old->second + 1;
                    请求.替换字段组.push_back({*目标次数字段, 基础值{目标次数}});
                }
                if (!标准 || 目标次数 > 标准次数)
                    请求.当前字段赋值组.push_back({项.特征, 标准值字段, *目标});
                请求.当前字段赋值组.push_back({项.特征, 当前值字段, *目标});
            } else {
                const auto f = std::ranges::find(结构.字段组, 当前值字段, &基础字段关系::字段节点);
                if (f == 结构.字段组.end() || !当前) return A::内部不一致;
                请求.只读预期.节点组.push_back({*当前});
                请求.只读预期.字段集合组.push_back({项.特征, 当前值字段, {}, {*f}});
                请求.窄写字段键组.push_back({项.特征, 当前值字段});
                请求.删除字段关系组.push_back(f->编码);
            }
            状态项.push_back({项.宿主, 项.特征, 目标, true});
        }
        准备.请求_ = std::move(请求);
        准备.项组_ = std::move(状态项);
        return A::已完成;
    } catch (const std::bad_alloc&) { return A::资源失败; }
      catch (const std::length_error&) { return A::资源失败; }
}

基础片段组合结果 新_特征类::提交指代关系初建组(新指代关系初建准备& 准备) {
    using A = 基础节点组追加状态;
    if (准备.owner_ != this || 准备.提交已尝试_) return {A::入口拒绝, {}};
    准备.提交已尝试_ = true;
    const bool 有状态 = std::ranges::any_of(准备.项组_, [](const auto& 项) { return 项.值已改变; });
    if (有状态 && !准备.业务片段_) return {A::入口拒绝, {}};
    if (!准备.业务片段_) {
        auto 封存 = 全局基础数据集.封存原子追加片段(准备.请求_);
        if (封存.状态 != A::已完成 || !封存.片段) return {
            封存.状态 == A::已完成 ? A::内部不一致 : 封存.状态, {}};
        准备.业务片段_ = std::move(封存.片段);
    }
    if (!准备.计数片段_) return 全局基础数据集.原子追加封存片段组({*准备.业务片段_});
    return 全局基础数据集.原子追加封存片段组({*准备.业务片段_, *准备.计数片段_});
}

新宿主空信息特征建立结果 新_特征类::建立新宿主及空信息引用特征(
    稳定编码 C, 基础节点组追加请求 请求, 基础组内节点引用 宿主,
    稳定编码 宿主持有字段) noexcept {
    bool 已发表 = false;
    try {
        std::lock_guard 锁(新特征互斥);
        if (!结构已初始化() || !有效(宿主持有字段) || 宿主.索引 >= 请求.新节点组.size())
            return {};
        auto& 字段组 = 请求.新节点组[宿主.索引].字段组;
        if (std::ranges::any_of(字段组, [宿主持有字段](const auto& 字段) {
                return 字段.字段节点 == 宿主持有字段;
            })) return {};
        const 基础组内节点引用 特征{请求.新节点组.size()};
        字段组.push_back({宿主持有字段, 特征});
        请求.只读预期.节点组.push_back({宿主持有字段});
        return 发布空信息引用特征组合(C, 请求, 宿主, 已发表);
    } catch (const std::bad_alloc&) {
        if (已发表) 特征联合更新故障(L"新宿主空特征发表后的回执处理资源失败");
        return {新特征写入状态::资源失败, {}, {}};
    } catch (const std::length_error&) {
        if (已发表) 特征联合更新故障(L"新宿主空特征发表后的回执处理容量失败");
        return {新特征写入状态::资源失败, {}, {}};
    } catch (...) { 特征联合更新故障(L"新宿主及空特征共同建立异常"); }
}

新宿主空信息特征建立结果 新_特征类::发布空信息引用特征组合(
    稳定编码 C, 基础节点组追加请求& 请求, std::optional<基础组内节点引用> 宿主,
    bool& 已发表) {
    请求.新节点组.push_back({{{节点类型字段, 特征节点类型}, {特征概念字段, C}}});
    for (const auto n : {节点类型字段, 特征节点类型, 特征概念字段, C})
        请求.只读预期.节点组.push_back({n});
    using S = 基础节点组追加状态;
    const auto 非成功 = [](S 状态) -> 新宿主空信息特征建立结果 {
        if (状态 == S::资源失败) return {新特征写入状态::资源失败, {}, {}};
        if (状态 == S::预期不符 || 状态 == S::节点不存在 || 状态 == S::引用不存在)
            return {新特征写入状态::前提已变化, {}, {}};
        if (状态 == S::入口拒绝) return {新特征写入状态::材料类型不相容, {}, {}};
        特征联合更新故障(L"空信息引用及持有共同发表返回非法状态");
    };
    const auto 封存 = 全局基础数据集.封存原子追加片段(请求);
    if (封存.状态 != S::已完成) return 非成功(封存.状态);
    if (!封存.片段) 特征联合更新故障(L"空信息引用及持有封存无片段");
    const auto 发布 = 特征概念服务_.联合发布新增空实例引用(C, *封存.片段);
    if (发布.状态 != S::已完成) return 非成功(发布.状态);
    已发表 = true;
    for (const auto& 回执 : 发布.片段回执组) {
        if (!回执.对应片段(*封存.片段)) continue;
        const auto& 节点组 = 回执.新节点组();
        if (节点组.size() != 请求.新节点组.size())
            特征联合更新故障(L"空特征共同发表回执节点数不符");
        return {新特征写入状态::已完成,
            宿主 ? std::optional{节点组[宿主->索引]} : std::nullopt, 节点组.back()};
    }
    特征联合更新故障(L"空特征共同发表缺少对应回执");
}

稳定编码 新_特征类::建立区间值特征(
    稳定编码 特征概念节点,
    const 特征概念值域& 区间值) noexcept {
    try {
        // 集合约束属于条件/目标概念；本入口的实例区间schema未扩展，禁止发布半值域。
        if (std::holds_alternative<特征概念概念集合值域>(区间值)
            || std::holds_alternative<特征概念任务集合值域>(区间值)
            || (std::holds_alternative<特征概念需求集合值域>(区间值) || std::holds_alternative<特征概念存在集合值域>(区间值))) return {};
        std::lock_guard 锁(新特征互斥);
        if (!结构仍存在()) return {};
        const auto 概念信息 = 特征概念服务_.获取特征概念(特征概念节点);
        if (!概念信息) return {};
        if (是本叶禁止实例写入的引用类型(*概念信息)) return {};
        const auto 值域校验 = 特征概念服务_.比较值域(
            比较类型根(特征概念服务_, 特征概念节点), 区间值, 区间值);
        if (值域校验.状态 != 特征概念规则状态::已完成
            || 值域校验.关系 != 特征概念值域关系::相等) {
            return {};
        }

        const auto 值域节点 = 建立值域节点(区间值);
        if (!有效(值域节点)) return {};
        const auto 值域读回 = 读取值域节点(
            值域节点, 概念信息->材料类型);
        if (!值域读回 || *值域读回 != 区间值) {
            删除值域节点(值域节点);
            return {};
        }

        const auto 特征节点 = 建立特征(特征概念节点);
        if (!有效(特征节点)) {
            删除值域节点(值域节点);
            return {};
        }
        const auto 区间关系 = 全局基础数据集.添加字段节点(
            特征节点, 实例区间值字段, 值域节点);
        if (!有效(区间关系)) {
            删除值域节点(值域节点);
            (void)删除特征(特征节点);
            return {};
        }

        const auto 读回 = 获取特征(特征节点);
        if (!读回 || !读回->实例区间值
            || *读回->实例区间值 != 区间值
            || 读回->当前值 || 读回->标准值
            || !读回->历史不同值.empty()
            || !读回->历史值命中信息.empty()
            || 读回->实例历史聚合值域) {
            (void)全局基础数据集.删除字段(区间关系);
            删除值域节点(值域节点);
            (void)删除特征(特征节点);
            return {};
        }
        return 特征节点;
    } catch (...) {
        return {};
    }
}

稳定编码 新_特征类::建立或取得子特征节点(
    稳定编码 父特征节点,
    const 特征概念值域& 子值域) noexcept {
    const auto 失败 = [&](int 行) noexcept -> 稳定编码 {
        try {
            (void)记录逻辑错误日志(L"特征归组", L"建立或取得子特征节点",
                L"父特征=" + std::to_wstring(父特征节点.值) + L"；失败行=" + std::to_wstring(行));
        } catch (...) {}
        return {};
    };
    try {
        std::lock_guard 锁(新特征互斥);
        const auto 父特征 = 获取特征(父特征节点);
        if (!父特征) return 失败(__LINE__);

        const auto 父概念 = 特征概念服务_.获取特征概念(
            父特征->特征概念节点);
        if (!父概念) return 失败(__LINE__);
        if (是本叶禁止实例写入的引用类型(*父概念)) return 失败(__LINE__);

        特征概念定义 子概念定义;
        子概念定义.材料类型 = 父概念->材料类型;
        子概念定义.值域 = 子值域;
        子概念定义.单位 = 父概念->单位;
        子概念定义.比较规则 = 父概念->比较规则;
        子概念定义.聚合规则 = 父概念->聚合规则;
        稳定编码 上位概念 = 父特征->特征概念节点;
        稳定编码 子概念节点{};
        const auto 类型定位 = 特征概念服务_.比较单特征概念(
            父特征->特征概念节点, 父特征->特征概念节点);
        if (类型定位.状态 != 特征概念规则状态::已完成
            || !类型定位.特征类型根) return 失败(__LINE__);
        const auto 父域关系 = 特征概念服务_.比较值域(
            *类型定位.特征类型根, 父概念->值域, 子值域);
        if (父域关系.状态 != 特征概念规则状态::已完成
            || !父域关系.关系) return 失败(__LINE__);
        const bool 父域相等 = 父域关系.关系 == 特征概念值域关系::相等;
        if (父域相等) {
            子概念节点 = 父特征->特征概念节点;
        } else if (父域关系.关系 != 特征概念值域关系::左包含右) {
            上位概念 = *类型定位.特征类型根;
        }

        // 保留全树唯一准确概念的复用。有多个准确概念时，以已确定的直接上位消歧。
        std::vector<稳定编码> 待查概念;
        if (!父域相等) 待查概念.push_back(*类型定位.特征类型根);
        std::set<稳定编码> 已查概念;
        std::optional<稳定编码> 同父准确概念;
        bool 多个准确概念 = false;
        while (!待查概念.empty()) {
            const auto 候选 = 待查概念.back();
            待查概念.pop_back();
            if (!已查概念.insert(候选).second) return 失败(__LINE__);
            const auto 信息 = 特征概念服务_.获取特征概念(候选);
            if (!信息 || 信息->材料类型 != 父概念->材料类型
                || 信息->单位 != 父概念->单位) return 失败(__LINE__);
            const auto 域关系 = 特征概念服务_.比较值域(
                *类型定位.特征类型根, 信息->值域, 子值域);
            if (域关系.状态 != 特征概念规则状态::已完成 || !域关系.关系)
                return 失败(__LINE__);
            if (域关系.关系 == 特征概念值域关系::相等
                && 信息->比较规则 == 子概念定义.比较规则
                && 信息->聚合规则 == 子概念定义.聚合规则) {
                const auto 父关系 = 全局基础数据集.查询目标关系(候选, 基础外部关系类型::父子);
                if (父关系.size() != 1) return 失败(__LINE__);
                if (父关系.front().源节点 == 上位概念) {
                    if (同父准确概念) return 失败(__LINE__);
                    同父准确概念 = 候选;
                }
                if (有效(子概念节点)) 多个准确概念 = true;
                else 子概念节点 = 候选;
            }
            for (const auto& 关系 : 全局基础数据集.查询源关系(
                候选, 基础外部关系类型::父子)) {
                待查概念.push_back(关系.目标节点);
            }
        }
        if (多个准确概念) {
            if (!同父准确概念) return 失败(__LINE__);
            子概念节点 = *同父准确概念;
        }
        const bool 复用准确概念 = 有效(子概念节点);
        if (!复用准确概念) {
            子概念节点 = 特征概念服务_.建立或取得特征概念(
                子概念定义, 特征值服务_, 上位概念);
        }
        if (!有效(子概念节点)
            || !特征概念服务_.获取特征概念(子概念节点)) {
            return 失败(__LINE__);
        }
        const auto 概念父关系 = 全局基础数据集.查询目标关系(
            子概念节点, 基础外部关系类型::父子);
        if (概念父关系.size() != 1
            || (!复用准确概念 && 子概念节点 != 父特征->特征概念节点
                && 概念父关系.front().源节点 != 上位概念)) {
            return 失败(__LINE__);
        }
        std::vector<稳定编码> 已有;
        for (const auto& 关系 : 全局基础数据集.查询源关系(
            父特征节点, 基础外部关系类型::父子)) {
            const auto 子特征 = 获取特征(关系.目标节点);
            if (子特征 && 子特征->特征概念节点 == 子概念节点) {
                已有.push_back(关系.目标节点);
            }
        }
        std::sort(已有.begin(), 已有.end());
        已有.erase(std::unique(已有.begin(), 已有.end()), 已有.end());
        if (已有.size() == 1) return 已有.front();
        if (!已有.empty()) return 失败(__LINE__);

        const auto 子特征节点 = 建立特征(子概念节点);
        if (!有效(子特征节点)) return 失败(__LINE__);
        const auto 父子关系 = 全局基础数据集.添加关系(
            父特征节点, 子特征节点, 基础外部关系类型::父子);
        if (有效(父子关系)) return 子特征节点;
        (void)删除特征(子特征节点);
        return 失败(__LINE__);
    } catch (...) {
        return 失败(__LINE__);
    }
}

新特征匹配定义快照 新_特征类::形成特征匹配定义投影(
    const 特征概念信息& 定义, 稳定编码 类型根) const {
    新特征匹配定义快照 r{定义.节点, 类型根, 定义.材料类型, 定义.单位, 定义.比较规则, 定义.值域};
    if (是信息存在引用形状(定义)) r.信息对象范围 = 读取信息对象范围投影(定义);
    if (是正式概念引用形状(定义)) {
        const auto& 域 = std::get<特征概念信息引用值域>(定义.值域);
        const auto 读取 = 特征概念服务_.读取概念身份范围(域.内容概念);
        if (读取.状态 == 特征概念规则状态::资源失败) throw std::bad_alloc{};
        if (读取.状态 != 特征概念规则状态::已完成 || !读取.范围)
            throw std::runtime_error("concept-reference range projection unavailable");
        r.概念身份范围 = 读取.范围;
    }
    return r;
}
新特征匹配实例快照 新_特征类::形成特征匹配实例投影(
    const 新特征信息& f, const 新特征匹配定义快照& d) const {
    // 只投影调用者本次已经读取的F；不再次读取F，也不反驳旧值。
    新特征匹配实例快照 r{f.节点, f.上级特征节点, d, f.实例单位, f.当前值, {}, f.实例区间值};
    if (!f.当前值 || d.材料类型 == 特征概念材料物理类型::I64标量) return r;
    const auto* n = std::get_if<稳定编码>(&*f.当前值);
    if (!n) throw std::runtime_error("feature projection reference is not a node");
    if (d.材料类型 == 特征概念材料物理类型::信息节点引用) {
        if (!d.信息对象范围) return r;
        const bool 具名范围 = 是具名信息对象范围(d.信息对象范围->形状);
        if (!信息对象身份读取接口_) {
            if (具名范围) throw std::runtime_error("information identity reader not installed");
            return r;
        }
        const auto 身份 = 信息对象身份读取接口_->读取信息对象身份(*n);
        if (身份.状态 == 新信息对象身份读取状态::资源失败) throw std::bad_alloc{};
        if (身份.状态 == 新信息对象身份读取状态::依赖未就绪)
            throw std::runtime_error("information identity schema not ready");
        if (具名范围 && 身份.状态 == 新信息对象身份读取状态::身份不相容)
            throw std::runtime_error("named feature references an incompatible information node");
        if (身份.状态 == 新信息对象身份读取状态::已读取) {
            if (!身份.身份 || 身份.身份->信息节点 != *n)
                throw std::runtime_error("information identity projection unavailable");
            r.当前信息对象身份 = 身份.身份;
        }
    } else if (d.材料类型 != 特征概念材料物理类型::存在节点引用
        && d.材料类型 != 特征概念材料物理类型::需求节点引用) {
        r.当前完整材料 = 特征值服务_.获取特征值(*n);
    }
    return r;
}

std::optional<新特征匹配定义快照> 新_特征类::捕获特征匹配定义(
    稳定编码 特征概念节点) const noexcept {
    try {
        if (!节点仍存在(特征概念节点)) return std::nullopt;
        if (!特征概念服务_.是特征概念节点(特征概念节点))
            throw std::runtime_error("feature concept capture identity mismatch");
        const auto 定义 = 特征概念服务_.获取特征概念(特征概念节点);
        const auto 定位 = 特征概念服务_.比较单特征概念(特征概念节点, 特征概念节点);
        if (!定义 || 定位.状态 != 特征概念规则状态::已完成
            || !定位.特征类型根 || 定位.关系 != 单特征概念关系::同一)
            throw std::runtime_error("feature concept capture definition unavailable");
        const auto 根 = 特征概念服务_.获取特征概念(*定位.特征类型根);
        if (!根 || 根->材料类型 != 定义->材料类型 || 根->单位 != 定义->单位
            || 根->比较规则 != 定义->比较规则)
            throw std::runtime_error("feature concept capture root semantics inconsistent");
        return 形成特征匹配定义投影(*定义, *定位.特征类型根);
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"捕获特征匹配定义",
            L"特征定义捕获损坏，未形成业务判定。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"捕获特征匹配定义",
            L"特征定义捕获未知异常，未形成业务判定。");
    }
}

std::optional<新特征匹配实例快照> 新_特征类::捕获特征匹配实例(
    稳定编码 特征节点) const noexcept {
    try {
        新特征匹配实例快照 结果;
        {
            std::lock_guard 锁(新特征互斥);
            if (!节点仍存在(特征节点)) return std::nullopt;
            if (!结构仍存在())
                throw std::runtime_error("feature capture schema unavailable");
            const auto 类型 = 读取唯一节点字段(特征节点, 节点类型字段);
            const auto 概念 = 读取唯一节点字段(特征节点, 特征概念字段);
            if (!类型 || *类型 != 特征节点类型 || !概念 || !节点仍存在(*概念))
                throw std::runtime_error("feature capture identity or concept invalid");
            const auto 定义 = 捕获特征匹配定义(*概念);
            if (!定义) throw std::runtime_error("feature capture referenced definition missing");
            if (定义->材料类型 == 特征概念材料物理类型::信息节点引用) {
                const auto 信息定义 = 特征概念服务_.获取特征概念(*概念);
                if (!信息定义) 特征联合更新故障(L"空信息引用实例的模板已失效");
                if (定义->信息对象范围) {
                    const auto 实例 = 读取信息对象引用实例(特征节点, *信息定义);
                    结果 = 形成特征匹配实例投影(实例, *定义);
                    if (!结果.当前值 || 结果.当前信息对象身份
                        || 是具名信息对象范围(定义->信息对象范围->形状)) return 结果;
                    // 正式信息根也容纳E；明确不是Q时继续原存在读取。
                }
                std::vector<基础联合节点快照> 信息定义保护;
                bool 信息存在 = false;
                if (是信息存在引用形状(*信息定义)) {
                    const auto s = 读取信息存在引用定义保护(*信息定义, 信息定义保护);
                    信息存在 = s == 特征概念规则状态::已完成;
                    if (!信息存在 && s != 特征概念规则状态::规则不支持
                        && s != 特征概念规则状态::读取接口未装配)
                        特征联合更新故障(L"捕获信息存在引用定义遇到工程或快照故障");
                }
                if (是正式概念引用形状(*信息定义) || 信息存在) {
                    const auto 实例 = 信息存在
                        ? 读取信息存在引用实例(特征节点, *信息定义)
                        : 读取正式概念引用实例(特征节点, *信息定义, true);
                    结果.特征节点 = 特征节点; 结果.定义 = *定义;
                    结果.当前值 = 实例.当前值;
                    return 结果;
                }
                核验空信息引用实例(特征节点, *信息定义);
            }
            结果.特征节点 = 特征节点;
            结果.定义 = *定义;
            const auto 父组 = 全局基础数据集.查询目标关系(特征节点, 基础外部关系类型::父子);
            if (父组.size() > 1) throw std::runtime_error("feature capture multiple parents");
            if (!父组.empty()) {
                const auto 父 = 父组.front().源节点;
                const auto 父类型 = 读取唯一节点字段(父, 节点类型字段);
                if (父 == 特征节点 || !节点仍存在(父) || !父类型 || *父类型 != 特征节点类型)
                    throw std::runtime_error("feature capture parent invalid");
                结果.上级特征节点 = 父;
            }
            const auto 区间组 = 全局基础数据集.查询字段(特征节点, 实例区间值字段);
            if (区间组.size() > 1) throw std::runtime_error("feature capture multiple intervals");
            if (!区间组.empty()) {
                const auto* 引用 = std::get_if<稳定编码>(&区间组.front().内容);
                if (!引用) throw std::runtime_error("feature capture interval reference invalid");
                结果.实例区间值 = 读取值域节点(*引用, 定义->材料类型);
                if (!结果.实例区间值) throw std::runtime_error("feature capture interval invalid");
            }
            const auto 单位组 = 全局基础数据集.查询字段(特征节点, 实例单位字段);
            if (单位组.size() > 1) throw std::runtime_error("feature capture multiple units");
            if (!单位组.empty()) {
                const auto* 单位 = std::get_if<稳定编码>(&单位组.front().内容);
                if (!单位 || !节点仍存在(*单位))
                    throw std::runtime_error("feature capture unit invalid");
                结果.实例单位 = *单位;
            }
            const auto 当前组 = 全局基础数据集.查询字段(特征节点, 当前值字段);
            if (当前组.size() > 1) throw std::runtime_error("feature capture multiple current values");
            if (!当前组.empty()) {
                结果.当前值 = 解码准确值(当前组.front());
                if (!结果.当前值) throw std::runtime_error("feature capture current value invalid");
            }
        }
        // 不读取历史/聚合，不按当前概念值域拒绝准确值，更不查询存在归属。
        if (结果.当前值) {
            if (结果.定义.材料类型 == 特征概念材料物理类型::I64标量) {
                if (!std::holds_alternative<std::int64_t>(*结果.当前值))
                    throw std::runtime_error("feature capture I64 representation invalid");
            } else {
                const auto* 编码 = std::get_if<稳定编码>(&*结果.当前值);
                if (!编码 || !节点仍存在(*编码))
                    throw std::runtime_error("feature capture referenced value missing");
                if (结果.定义.材料类型 == 特征概念材料物理类型::需求节点引用) {
                    if (!需求引用读取接口_) return std::nullopt;
                    const auto read = 需求引用读取接口_->读取需求节点引用身份(*编码);
                    if (read.状态 == 特征概念规则状态::读取接口未装配) return std::nullopt;
                    if (read.状态 != 特征概念规则状态::已完成 || !read.身份
                        || read.身份->需求节点 != *编码)
                        throw std::runtime_error("feature capture demand identity invalid");
                }
                if (结果.定义.材料类型 != 特征概念材料物理类型::存在节点引用
                    && 结果.定义.材料类型 != 特征概念材料物理类型::需求节点引用) {
                    结果.当前完整材料 = 特征值服务_.获取特征值(*编码);
                    const auto 类型 = 转换特征值材料类型(结果.定义.材料类型);
                    if (!类型 || !结果.当前完整材料
                        || 结果.当前完整材料->节点 != *编码
                        || 结果.当前完整材料->物理类型 != *类型)
                        throw std::runtime_error("feature capture complete value invalid");
                    if (结果.定义.比较规则 == 特征概念比较规则::存在集合身份判等
                        && 特征概念服务_.核验存在集合材料保护(
                            结果.定义.特征类型根, *编码, 特征值服务_) != 特征概念规则状态::已完成)
                        throw std::runtime_error("persistent captured existence-set protection invalid");
                    if (结果.定义.比较规则 == 特征概念比较规则::消息集合身份判等) {
                        std::vector<稳定编码> 消息;
                        if (特征概念服务_.读取消息集合成员(*结果.当前值, 特征值服务_, 消息)
                            != 特征概念规则状态::已完成)
                            throw std::runtime_error("captured message-set identity invalid");
                    }
                }
            }
        }
        return 结果;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"捕获特征匹配实例",
            L"特征参与字段捕获损坏，未形成业务判定。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"捕获特征匹配实例",
            L"特征参与字段捕获未知异常，未形成业务判定。");
    }
}

新特征值域关系比较结果 新_特征类::比较捕获特征历史值域(
    const 新特征信息& F, const 新特征匹配定义快照& 来源定义,
    const 新特征匹配定义快照& 目标) const noexcept {
    using S = 新特征比较状态;
    try {
        if (!来源定义.概念身份范围 || !目标.概念身份范围) return {S::规则不支持, {}};
        auto 投影 = 形成特征匹配实例投影(F, 来源定义);
        投影.当前值.reset();
        投影.当前完整材料.reset();
        const auto 定义比较 = 比较捕获特征值域(投影, 目标);
        if (定义比较.状态 != S::值不存在) return 定义比较;
        for (const auto& C : F.历史不同值) {
            投影.当前值 = C;
            const auto 比较 = 比较捕获特征值域(投影, 目标);
            if (比较.状态 != S::已完成) return 比较;
            if (比较.关系编码 != static_cast<std::int64_t>(特征概念值域关系::分离)) return 比较;
        }
        return {S::已完成, static_cast<std::int64_t>(特征概念值域关系::分离)};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (const std::length_error&) { return {S::资源失败, {}}; }
    catch (...) { 特征联合更新故障(L"概念引用历史匹配投影不完整。"); }
}

新特征值域关系比较结果 新_特征类::比较捕获特征值域(
    const 新特征匹配实例快照& 实例,
    const 新特征匹配定义快照& 目标) const noexcept {
    try {
        const auto 核对定义身份 = [](const 新特征匹配定义快照& 定义) {
            if (!有效(定义.概念节点) || !有效(定义.特征类型根)
                || (定义.单位 && !有效(*定义.单位)))
                throw std::runtime_error("captured definition identity invalid");
            if (定义.材料类型 != 特征概念材料物理类型::I64标量
                && 定义.材料类型 != 特征概念材料物理类型::存在节点引用
                && 定义.材料类型 != 特征概念材料物理类型::需求节点引用
                && 定义.材料类型 != 特征概念材料物理类型::信息节点引用
                && !转换特征值材料类型(定义.材料类型))
                throw std::runtime_error("captured definition material type invalid");
            if (定义.材料类型 == 特征概念材料物理类型::信息节点引用) {
                const auto* 域 = std::get_if<特征概念信息引用值域>(&定义.值域);
                if (!域 || !有效(域->内容概念) || 定义.单位
                    || 定义.比较规则 != 特征概念比较规则::信息引用身份精确)
                    throw std::runtime_error("captured information-reference definition invalid");
            }
            switch (定义.比较规则) {
            case 特征概念比较规则::I64数值:
            case 特征概念比较规则::完整材料精确:
            case 特征概念比较规则::存在身份精确:
            case 特征概念比较规则::需求身份精确:
            case 特征概念比较规则::信息引用身份精确:
            case 特征概念比较规则::服务任务集合身份判等:
            case 特征概念比较规则::需求集合身份判等:
            case 特征概念比较规则::存在集合身份判等:
            case 特征概念比较规则::概念集合身份判等:
            case 特征概念比较规则::消息集合身份判等: break;
            default: throw std::runtime_error("captured definition comparison rule invalid");
            }
        };
        核对定义身份(实例.定义);
        核对定义身份(目标);
        if (!有效(实例.特征节点)
            || (实例.上级特征节点 && (!有效(*实例.上级特征节点)
                || *实例.上级特征节点 == 实例.特征节点))
            || (实例.实例单位 && !有效(*实例.实例单位)))
            throw std::runtime_error("captured feature identity invalid");
        // 先核对值式载荷的物理自洽；不因单位不同或动态依赖而吞掉坏载荷。
        if (!实例.当前值) {
            if (实例.当前完整材料)
                throw std::runtime_error("captured complete material without current value");
        } else if (实例.定义.材料类型 == 特征概念材料物理类型::I64标量) {
            if (!std::holds_alternative<std::int64_t>(*实例.当前值) || 实例.当前完整材料)
                throw std::runtime_error("captured I64 material inconsistent");
        } else {
            const auto* 编码 = std::get_if<稳定编码>(&*实例.当前值);
            if (!编码 || !有效(*编码))
                throw std::runtime_error("captured reference material invalid");
            if (实例.定义.材料类型 == 特征概念材料物理类型::存在节点引用
                || 实例.定义.材料类型 == 特征概念材料物理类型::需求节点引用
                || 实例.定义.材料类型 == 特征概念材料物理类型::信息节点引用) {
                if (实例.当前完整材料)
                    throw std::runtime_error("captured existence reference has value payload");
            } else {
                const auto 类型 = 转换特征值材料类型(实例.定义.材料类型);
                if (!类型 || !实例.当前完整材料 || 实例.当前完整材料->节点 != *编码
                    || 实例.当前完整材料->物理类型 != *类型)
                    throw std::runtime_error("captured complete material inconsistent");
                const auto& 材料 = 实例.当前完整材料->材料;
                const bool 形状正确 = *类型 == 材料物理类型::I64数组
                    ? std::holds_alternative<std::vector<std::int64_t>>(材料)
                    : *类型 == 材料物理类型::UTF8字符串
                    ? std::holds_alternative<std::string>(材料)
                    : std::holds_alternative<std::vector<std::uint64_t>>(材料);
                if (!形状正确) throw std::runtime_error("captured complete material shape invalid");
            }
        }
        if (实例.定义.材料类型 == 特征概念材料物理类型::信息节点引用
            || 目标.材料类型 == 特征概念材料物理类型::信息节点引用) {
            using S = 新特征比较状态;
            if (实例.定义.材料类型 != 目标.材料类型) return {S::材料类型不相容, {}};
            if (实例.定义.特征类型根 != 目标.特征类型根) return {S::概念不相容, {}};
            if (实例.定义.单位 != 目标.单位 || 实例.实例单位 != 目标.单位) return {S::单位不相容, {}};
            const auto* 左域 = std::get_if<特征概念信息引用值域>(&实例.定义.值域);
            const auto* 右域 = std::get_if<特征概念信息引用值域>(&目标.值域);
            if (左域 && 右域 && 左域->语义 == 信息引用语义::概念定义
                && 右域->语义 == 信息引用语义::概念定义) {
                if (!实例.定义.概念身份范围 || !目标.概念身份范围) return {S::规则不支持, {}};
                if (实例.定义.概念身份范围->内容范围 != 左域->内容概念
                    || 目标.概念身份范围->内容范围 != 右域->内容概念) return {S::材料不足, {}};
                if (!实例.当前值) return {S::值不存在, {}};
                const auto* C = std::get_if<稳定编码>(&*实例.当前值);
                if (!C || !有效(*C)) return {S::材料类型不相容, {}};
                const auto& 单点 = 目标.概念身份范围->单点概念;
                return {S::已完成, static_cast<std::int64_t>(
                    !单点 || *单点 == *C ? 特征概念值域关系::右包含左 : 特征概念值域关系::分离)};
            }
            if (!左域 || !右域 || 左域->语义 != 信息引用语义::信息对象
                || 右域->语义 != 信息引用语义::信息对象) return {S::规则不支持, {}};
            if (!实例.当前值) return {S::值不存在, {}};
            if (!实例.定义.信息对象范围 || !目标.信息对象范围) return {S::规则不支持, {}};
            if (!实例.当前信息对象身份) {
                if (实例.定义.信息对象范围->形状 == 新信息引用范围形状::正式信息身份)
                    return {S::规则不支持, {}};
                return {S::材料不足, {}};
            }
            const auto* Q = std::get_if<稳定编码>(&*实例.当前值);
            const auto& 身份 = *实例.当前信息对象身份;
            if (!Q || 身份.信息节点 != *Q || !是具名信息对象范围(身份.身份范围.形状))
                return {S::材料不足, {}};
            const auto& 左范围 = *实例.定义.信息对象范围;
            if (左范围.内容概念 != 左域->内容概念
                || (左范围.形状 != 新信息引用范围形状::正式信息身份
                    && 左范围 != 身份.身份范围)) return {S::材料不足, {}};
            const auto& 范围 = *目标.信息对象范围;
            if (范围.内容概念 != 右域->内容概念) return {S::材料不足, {}};
            if (范围.形状 != 新信息引用范围形状::正式信息身份
                && (范围.形状 != 身份.身份范围.形状
                    || 范围.内容概念 != 身份.身份范围.内容概念)) return {S::规则不支持, {}};
            return {S::已完成, static_cast<std::int64_t>(特征概念值域关系::右包含左)};
        }
        const auto 依赖当前业务 = [](const 新特征匹配定义快照& 定义) {
            return 定义.材料类型 == 特征概念材料物理类型::需求节点引用
                || 定义.材料类型 == 特征概念材料物理类型::存在节点引用
                || 定义.比较规则 == 特征概念比较规则::存在身份精确
                || 定义.比较规则 == 特征概念比较规则::服务任务集合身份判等
                || (定义.比较规则 == 特征概念比较规则::需求集合身份判等 || 定义.比较规则 == 特征概念比较规则::存在集合身份判等 || 定义.比较规则 == 特征概念比较规则::消息集合身份判等 || 定义.比较规则 == 特征概念比较规则::概念集合身份判等);
        };
        const auto 动态域 = [](const 特征概念值域& 域) {
            return std::holds_alternative<特征概念任务集合值域>(域)
                || (std::holds_alternative<特征概念需求集合值域>(域) || std::holds_alternative<特征概念存在集合值域>(域))
                || std::holds_alternative<特征概念存在引用值域>(域);
        };
        // 准确空typed集合没有任何外部成员，不需要live身份证明。
        const auto 集合规则=[](特征概念比较规则 r) {
            return r==特征概念比较规则::服务任务集合身份判等
                ||r==特征概念比较规则::需求集合身份判等
                ||r==特征概念比较规则::存在集合身份判等
                ||r==特征概念比较规则::消息集合身份判等 ||r==特征概念比较规则::概念集合身份判等;
        };
        if(实例.定义.材料类型==特征概念材料物理类型::U64数组&&集合规则(实例.定义.比较规则)
            &&std::holds_alternative<特征概念全材料值域>(目标.值域)
            &&实例.当前值&&实例.当前完整材料) {
            if(实例.定义.特征类型根!=目标.特征类型根)return {新特征比较状态::概念不相容,{}};
            if(目标.材料类型!=实例.定义.材料类型)return {新特征比较状态::材料类型不相容,{}};
            if(目标.比较规则!=实例.定义.比较规则)return {新特征比较状态::规则不支持,{}};
            if(实例.定义.单位!=目标.单位||实例.实例单位!=目标.单位)return {新特征比较状态::单位不相容,{}};
            const auto* empty=std::get_if<std::vector<std::uint64_t>>(&实例.当前完整材料->材料);
            if(empty&&empty->empty())return {新特征比较状态::已完成,static_cast<std::int64_t>(特征概念值域关系::右包含左)};
        }
        // 存在引用“值属于概念C”（R95 Q2）：目标为存在引用值域且实际有当前值时，
        // 以存在节点属于概念判定包含或分离；其余存在引用形态仍按下方规则不支持。
        if (实例.定义.材料类型 == 特征概念材料物理类型::存在节点引用
            && 目标.材料类型 == 特征概念材料物理类型::存在节点引用
            && 实例.定义.比较规则 == 特征概念比较规则::存在身份精确
            && 目标.比较规则 == 特征概念比较规则::存在身份精确) {
            const auto* 目标域 = std::get_if<特征概念存在引用值域>(&目标.值域);
            const auto* 值 = 实例.当前值 ? std::get_if<稳定编码>(&*实例.当前值) : nullptr;
            if (目标域 && 值 && 存在成员身份读取接口_) {
                if (实例.定义.特征类型根 != 目标.特征类型根) return {新特征比较状态::概念不相容, {}};
                if (实例.定义.单位 != 目标.单位) return {新特征比较状态::单位不相容, {}};
                // CONCEPT-INFO-MEMBERSHIP：取三态；未知不得折成分离。
                const auto 归属 = 存在成员身份读取接口_->判定存在集合成员概念(*值, 目标域->存在概念节点);
                if (归属.状态 == 特征概念规则状态::资源失败) throw std::bad_alloc{};
                if (归属.状态 != 特征概念规则状态::已完成
                    || 归属.归属 == 特征成员概念归属::未知) return {新特征比较状态::规则不支持, {}};
                return {新特征比较状态::已完成, static_cast<std::int64_t>(
                    归属.归属 == 特征成员概念归属::属于
                        ? 特征概念值域关系::右包含左 : 特征概念值域关系::分离)};
            }
        }
        if(实例.定义.比较规则==特征概念比较规则::概念集合身份判等
            &&目标.比较规则==特征概念比较规则::概念集合身份判等){
            if(实例.定义.特征类型根!=目标.特征类型根)return {新特征比较状态::概念不相容,{}};
            if(实例.实例单位!=目标.单位)return {新特征比较状态::单位不相容,{}};
            auto left=实例.实例区间值.value_or(实例.定义.值域);
            if(实例.当前值)left=std::vector<稳定编码>{std::get<稳定编码>(*实例.当前值)};
            const auto r=特征概念服务_.比较值域(目标.特征类型根,left,目标.值域);
            return {映射概念规则状态(r.状态), r.关系
                ? std::optional<std::int64_t>{static_cast<std::int64_t>(*r.关系)} : std::nullopt};
        }
        // 此门必须早于其它相等/全域等比较快捷返回，绝不进入live提供者。
        if (依赖当前业务(实例.定义) || 依赖当前业务(目标)
            || 动态域(实例.定义.值域) || 动态域(目标.值域)
            || (实例.实例区间值 && 动态域(*实例.实例区间值)))
            return {新特征比较状态::规则不支持, {}};
        const auto 核对纯定义 = [&](const 新特征匹配定义快照& 定义) {
            const bool I64 = 定义.材料类型 == 特征概念材料物理类型::I64标量;
            if ((I64 && 定义.比较规则 != 特征概念比较规则::I64数值)
                || (!I64 && (!转换特征值材料类型(定义.材料类型)
                    || 定义.比较规则 != 特征概念比较规则::完整材料精确)))
                throw std::runtime_error("captured definition physical rule invalid");
            const auto 自比 = 特征概念服务_.比较值域(定义.材料类型, 定义.值域, 定义.值域);
            if (自比.状态 != 特征概念规则状态::已完成
                || 自比.关系 != 特征概念值域关系::相等)
                throw std::runtime_error("captured definition domain invalid");
        };
        核对纯定义(实例.定义);
        核对纯定义(目标);
        // 准确值优先不表示可以忽略快照中同时携带的损坏区间。
        if (实例.实例区间值) {
            const auto 区间自比 = 特征概念服务_.比较值域(
                实例.定义.材料类型, *实例.实例区间值, *实例.实例区间值);
            if (区间自比.状态 != 特征概念规则状态::已完成
                || 区间自比.关系 != 特征概念值域关系::相等)
                throw std::runtime_error("captured explicit interval invalid");
        }
        if (实例.定义.特征类型根 != 目标.特征类型根)
            return {新特征比较状态::概念不相容, {}};
        if (实例.定义.材料类型 != 目标.材料类型)
            return {新特征比较状态::材料类型不相容, {}};
        if (实例.定义.比较规则 != 目标.比较规则)
            return {新特征比较状态::规则不支持, {}};
        if (实例.定义.单位 != 目标.单位 || 实例.实例单位 != 目标.单位)
            return {新特征比较状态::单位不相容, {}};

        特征概念值域 左值域;
        if (实例.当前值) {
            if (const auto* I64 = std::get_if<std::int64_t>(&*实例.当前值)) {
                左值域 = std::vector<特征概念I64闭区间>{{*I64, *I64}};
            } else {
                const auto 编码 = std::get<稳定编码>(*实例.当前值);
                const auto& 材料 = 实例.当前完整材料->材料;
                if (const auto* 结构 = std::get_if<特征概念结构化I64值域>(&目标.值域)) {
                    const auto* 数组 = std::get_if<std::vector<std::int64_t>>(&材料);
                    if (!数组 || 数组->size() != 结构->分量.size())
                        return {新特征比较状态::材料类型不相容, {}};
                    auto 单点 = *结构;
                    for (std::size_t i = 0; i < 数组->size(); ++i)
                        单点.分量[i].值域 = {{(*数组)[i], (*数组)[i]}};
                    左值域 = std::move(单点);
                } else 左值域 = std::vector<稳定编码>{编码};
            }
        } else {
            if (!实例.实例区间值) return {新特征比较状态::值不存在, {}};
            左值域 = *实例.实例区间值;
        }
        const auto 左自比 = 特征概念服务_.比较值域(目标.材料类型, 左值域, 左值域);
        if (左自比.状态 != 特征概念规则状态::已完成
            || 左自比.关系 != 特征概念值域关系::相等)
            throw std::runtime_error("captured input domain invalid");
        const auto 比较 = 特征概念服务_.比较值域(目标.材料类型, 左值域, 目标.值域);
        // 合法纯域混合形状可能尚无算法；这不是损坏，也不调用业务提供者兜底。
        if (比较.状态 == 特征概念规则状态::规则不支持)
            return {新特征比较状态::规则不支持, {}};
        if (比较.状态 != 特征概念规则状态::已完成 || !比较.关系)
            throw std::runtime_error("captured domain comparison failed");
        return {新特征比较状态::已完成, static_cast<std::int64_t>(*比较.关系)};
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"比较捕获特征值域",
            L"捕获材料结构或纯值域比较异常，未形成业务判定。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"比较捕获特征值域",
            L"捕获材料比较未知异常，未形成业务判定。");
    }
}

新名称挂接特征快照结果 新_特征类::解码顶层名称挂接特征快照(
    稳定编码 F,std::span<const 基础联合节点读取项> 批次) const {
    using 状态=新名称挂接特征快照状态;
    std::lock_guard 锁(新特征互斥);
    if(!结构已初始化())return {状态::未初始化};
    if(!有效(F))return {状态::信息不存在};
    std::set<稳定编码> 缺少,材料;
    const auto find=[&](稳定编码 id)->const 基础联合节点读取项* {
        const auto it=std::find_if(批次.begin(),批次.end(),[&](const auto& item){return item.查询节点==id;});
        return it==批次.end() ? nullptr : &*it;
    };
    const auto first=find(F);
    if(!first)return {状态::需补快照,{}, {F},{}};
    if(!first->快照)return {状态::信息不存在};
    const auto& snapshot=*first->快照;
    if(snapshot.结构.节点.编码!=F)return {状态::结构不可解码};
    for(const auto& edge:snapshot.入向外部关系组)
        if(edge.类型==基础外部关系类型::父子)return {状态::能力未支持};
    const auto unique=[](const 基础节点结构& node,稳定编码 key,bool& bad)->const 基础字段关系* {
        const 基础字段关系* result=nullptr;
        for(const auto& field:node.字段组)if(field.字段节点==key) {
            if(result){bad=true;return nullptr;}result=&field;
        }
        return result;
    };
    const auto ref=[](const 基础字段关系* field)->std::optional<稳定编码> {
        if(!field)return {};
        const auto* value=std::get_if<稳定编码>(&field->内容);
        return value&&有效(*value) ? std::optional{*value} : std::nullopt;
    };
    bool bad=false;
    const auto type=ref(unique(snapshot.结构,节点类型字段,bad));
    if(bad || !type)return {状态::结构不可解码};
    if(*type!=特征节点类型)return {状态::非本类节点};
    const auto conceptId=ref(unique(snapshot.结构,特征概念字段,bad));
    if(bad || !conceptId)return {状态::结构不可解码};
    新特征信息 out;out.节点=F;out.特征概念节点=*conceptId;
    const auto readOptionalRef=[&](稳定编码 key,std::optional<稳定编码>& dest) {
        const auto field=unique(snapshot.结构,key,bad);
        if(field){dest=ref(field);if(!dest)bad=true;}
    };
    const auto readValue=[&](稳定编码 key,std::optional<新特征准确值>& dest) {
        const auto field=unique(snapshot.结构,key,bad);
        if(field){const auto v=ref(field);if(!v)bad=true;else {dest=新特征准确值{*v};材料.insert(*v);}}
    };
    std::optional<稳定编码> 区间,聚合;
    readOptionalRef(实例单位字段,out.实例单位);
    readOptionalRef(实例区间值字段,区间);
    readOptionalRef(实例历史聚合值域字段,聚合);
    readValue(当前值字段,out.当前值);readValue(标准值字段,out.标准值);
    if(bad)return {状态::结构不可解码};
    std::vector<稳定编码> 命中节点,旧历史;
    for(const auto& field:snapshot.结构.字段组) {
        if(field.字段节点!=历史值命中记录字段 && field.字段节点!=历史值字段)continue;
        const auto value=ref(&field);if(!value)return {状态::结构不可解码};
        if(field.字段节点==历史值命中记录字段)命中节点.push_back(*value);
        else {旧历史.push_back(*value);材料.insert(*value);}
    }
    for(const auto H:命中节点) {
        const auto item=find(H);
        if(!item){缺少.insert(H);continue;}
        if(!item->快照 || item->快照->结构.节点.编码!=H)return {状态::结构不可解码};
        const auto& node=item->快照->结构;
        const auto kind=ref(unique(node,节点类型字段,bad));
        const auto owner=ref(unique(node,历史值记录所属特征字段,bad));
        const auto value=ref(unique(node,历史值记录准确值字段,bad));
        const auto countField=unique(node,历史值记录命中次数字段,bad);
        const auto* raw=countField ? std::get_if<基础值>(&countField->内容) : nullptr;
        const auto* count=raw ? std::get_if<std::int64_t>(&raw->材料) : nullptr;
        if(bad || kind!=历史值命中记录节点类型 || owner!=F || !value || !count || *count<=0)
            return {状态::结构不可解码};
        out.历史不同值.push_back(*value);out.历史值命中信息.push_back({*value,*count});材料.insert(*value);
    }
    for(const auto V:旧历史){out.历史不同值.push_back(V);out.历史值命中信息.push_back({V,1});}
    const auto domain=[&](const std::optional<稳定编码>& id,std::optional<特征概念值域>& target)->状态 {
        if(!id)return 状态::已解码;
        const auto item=find(*id);
        if(!item){缺少.insert(*id);return 状态::需补快照;}
        if(!item->快照 || item->快照->结构.节点.编码!=*id)return 状态::结构不可解码;
        const auto& node=item->快照->结构;
        const auto kind=ref(unique(node,节点类型字段,bad));
        if(bad || kind!=值域节点类型)return 状态::结构不可解码;
        const 基础字段关系* all=nullptr;
        std::vector<稳定编码> values;
        for(const auto& field:node.字段组) {
            if(field.字段节点==I64值域字段 || field.字段节点==结构化分量字段)return 状态::能力未支持;
            if(field.字段节点==全材料值域字段){if(all)return 状态::结构不可解码;all=&field;}
            else if(field.字段节点==非I64值域字段){const auto v=ref(&field);if(!v)return 状态::结构不可解码;values.push_back(*v);}
        }
        if(all) {
            const auto* raw=std::get_if<基础值>(&all->内容);
            const auto* mark=raw ? std::get_if<std::int64_t>(&raw->材料) : nullptr;
            if(!values.empty() || !mark || *mark!=1)return 状态::结构不可解码;
            target=特征概念全材料值域{};
        } else {
            if(values.empty())return 状态::结构不可解码;
            std::sort(values.begin(),values.end());
            if(std::adjacent_find(values.begin(),values.end())!=values.end())return 状态::结构不可解码;
            材料.insert(values.begin(),values.end());target=std::move(values);
        }
        return 状态::已解码;
    };
    const auto left=domain(区间,out.实例区间值),right=domain(聚合,out.实例历史聚合值域);
    if(left==状态::结构不可解码 || right==状态::结构不可解码)return {状态::结构不可解码};
    if(left==状态::能力未支持 || right==状态::能力未支持)return {状态::能力未支持};
    for(const auto V:材料) {
        const auto item=find(V);
        if(!item)缺少.insert(V);
        else if(!item->快照 || item->快照->结构.节点.编码!=V)return {状态::结构不可解码};
    }
    if(!缺少.empty())return {状态::需补快照,{}, {缺少.begin(),缺少.end()}, {材料.begin(),材料.end()}};
    std::sort(out.历史不同值.begin(),out.历史不同值.end());
    std::sort(out.历史值命中信息.begin(),out.历史值命中信息.end(),[](const auto& a,const auto& b){return a.值<b.值;});
    return {状态::已解码,std::move(out),{}, {材料.begin(),材料.end()}};
}

std::optional<新特征信息> 新_特征类::获取特征(
    稳定编码 特征节点) const noexcept {
    try {
        std::lock_guard 锁(新特征互斥);
        // 获取只负责取值，不判定是否变化：读一次即返回所读值；需要变化判定的调用方使用读取特征完整保护。
        return 获取特征可抛内部(特征节点, nullptr);
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"新_特征类::获取特征",
            L"特征内容读取异常，未形成业务结果。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"新_特征类::获取特征",
            L"特征内容读取未知异常，未形成业务结果。");
    }
}

std::optional<新特征信息> 新_特征类::获取特征可抛内部(
    稳定编码 特征节点, const 普通存在引用完整读取批* 本次批) const {
        const auto 批失配=[&]() {
            if(本次批&&!复核联合快照(本次批->完整保护))
                throw 普通存在引用完整读取前提变化{};
            特征联合更新故障(L"普通存在引用完整读取批与稳定实例不一致");
        };
        if(本次批){
            if(本次批->特征节点!=特征节点)批失配();
            if(!复核联合快照({本次批->特征预期}))throw 普通存在引用完整读取前提变化{};
        }
        if (!结构仍存在() || !节点仍存在(特征节点)) return std::nullopt;
        const auto 类型 = 读取唯一节点字段(特征节点, 节点类型字段);
        const auto 概念 = 读取唯一节点字段(特征节点, 特征概念字段);
        if (!类型 || *类型 != 特征节点类型 || !概念) return std::nullopt;
        if (!特征概念服务_.是特征概念节点(*概念)) {
            if (本次批 || !特征概念服务_.是待完善特征概念节点(*概念)) return std::nullopt;
            新特征信息 空实例{};
            空实例.节点 = 特征节点;
            空实例.特征概念节点 = *概念;
            return 空实例;
        }
        const auto 概念信息 = 特征概念服务_.获取特征概念(*概念);
        if (!概念信息) return std::nullopt;
        if(本次批&&(本次批->特征概念节点!=*概念
            ||概念信息->材料类型!=特征概念材料物理类型::存在节点引用))批失配();
        const auto 值相容=[&](const 新特征准确值& 值) {
            if(!本次批)return 准确值与概念相容(
                *概念信息,值,特征值服务_,存在引用读取接口_,需求引用读取接口_);
            const auto* E=std::get_if<稳定编码>(&值);
            if(!E||!有效(*E)||!本次批->已核存在.contains(*E))批失配();
            return true;
        };
        if (是正式概念引用形状(*概念信息)) return 读取正式概念引用实例(特征节点, *概念信息, true);
        if (是信息存在引用形状(*概念信息)) {
            const auto 范围 = 读取信息对象范围投影(*概念信息);
            if (范围 && 是具名信息对象范围(范围->形状))
                return 读取信息对象引用实例(特征节点, *概念信息);
        }
        if (是信息存在引用形状(*概念信息)) {
            std::vector<基础联合节点快照> 保护;
            const auto s = 读取信息存在引用定义保护(*概念信息, 保护);
            if (s == 特征概念规则状态::已完成)
                return 读取信息存在引用实例(特征节点, *概念信息);
            if (s != 特征概念规则状态::规则不支持 && s != 特征概念规则状态::读取接口未装配)
                特征联合更新故障(L"信息存在引用getter遇到工程或快照故障");
            // 其它信息类别仍仅允许原合同的空实例，非空绝不读成未知。
        }
        核验空信息引用实例(特征节点, *概念信息);
        if (概念信息->材料类型 == 特征概念材料物理类型::需求节点引用
            && !需求引用读取接口_) return std::nullopt;

        const auto 父关系 = 全局基础数据集.查询目标关系(
            特征节点, 基础外部关系类型::父子);
        if (父关系.size() > 1) return std::nullopt;
        if (!父关系.empty()) {
            const auto 上级类型 = 读取唯一节点字段(
                父关系.front().源节点, 节点类型字段);
            if (!上级类型 || *上级类型 != 特征节点类型) return std::nullopt;
        }

        新特征信息 结果;
        结果.节点 = 特征节点;
        if (!父关系.empty()) 结果.上级特征节点 = 父关系.front().源节点;
        结果.特征概念节点 = *概念;

        const auto 区间引用组 = 全局基础数据集.查询字段(
            特征节点, 实例区间值字段);
        if (区间引用组.size() > 1) return std::nullopt;
        if (!区间引用组.empty()) {
            const auto* 区间值域节点 =
                std::get_if<稳定编码>(&区间引用组.front().内容);
            if (!区间值域节点) return std::nullopt;
            结果.实例区间值 = 读取值域节点(
                *区间值域节点, 概念信息->材料类型);
            if (!结果.实例区间值) return std::nullopt;
        }

        const auto 聚合引用组 = 全局基础数据集.查询字段(
            特征节点, 实例历史聚合值域字段);
        if (聚合引用组.size() > 1) return std::nullopt;
        if (!聚合引用组.empty()) {
            const auto* 聚合值域节点 =
                std::get_if<稳定编码>(&聚合引用组.front().内容);
            if (!聚合值域节点) return std::nullopt;
            结果.实例历史聚合值域 = 读取值域节点(
                *聚合值域节点, 概念信息->材料类型);
            if (!结果.实例历史聚合值域) return std::nullopt;
        }

        const auto 单位字段组 = 全局基础数据集.查询字段(
            特征节点, 实例单位字段);
        if (单位字段组.size() > 1) return std::nullopt;
        if (!单位字段组.empty()) {
            const auto* 单位节点 = std::get_if<稳定编码>(&单位字段组.front().内容);
            if (!单位节点 || !节点仍存在(*单位节点)) {
                return std::nullopt;
            }
            结果.实例单位 = *单位节点;
        }

        const auto 当前字段组 = 全局基础数据集.查询字段(特征节点, 当前值字段);
        if (当前字段组.size() > 1) return std::nullopt;
        if (!当前字段组.empty()) {
            结果.当前值 = 解码准确值(当前字段组.front());
            if (!结果.当前值) return std::nullopt;
        }

        const auto 标准字段组 = 全局基础数据集.查询字段(特征节点, 标准值字段);
        if (标准字段组.size() > 1) return std::nullopt;
        if (!标准字段组.empty()) {
            结果.标准值 = 解码准确值(标准字段组.front());
            if (!结果.标准值) return std::nullopt;
        }

        const auto 命中记录组 = 读取历史值命中记录(特征节点);
        if (!命中记录组) return std::nullopt;
        for (const auto& 记录 : *命中记录组) {
            if (!值相容(记录.值)) {
                return std::nullopt;
            }
            结果.历史不同值.push_back(记录.值);
            结果.历史值命中信息.push_back({记录.值, 记录.命中次数});
        }

        for (const auto& 字段 : 全局基础数据集.查询字段(特征节点, 历史值字段)) {
            const auto 值 = 解码准确值(字段);
            if (!值 || !值相容(*值)) {
                return std::nullopt;
            }
            结果.历史不同值.push_back(*值);
            结果.历史值命中信息.push_back({*值, 1});
        }
        if (概念信息->材料类型 == 特征概念材料物理类型::存在节点引用
            || 概念信息->材料类型 == 特征概念材料物理类型::需求节点引用) {
            const bool demand = 概念信息->材料类型 == 特征概念材料物理类型::需求节点引用;
            const auto key = demand ? 特征概念服务_.需求引用保护字段()
                : 特征概念服务_.存在集合成员保护字段();
            const auto refs = 有效(key) ? 全局基础数据集.查询字段(特征节点, key)
                : std::vector<基础字段关系>{};
            if (!refs.empty() || demand) {
                if ((!demand && !存在成员身份读取接口_) || (demand && !需求引用读取接口_)) 特征联合更新故障(L"受保护单存在引用缺少身份reader");
                std::set<稳定编码> protectedNodes;
                for (const auto& r : refs) {
                    const auto* e = std::get_if<稳定编码>(&r.内容);
                    if (!e || !protectedNodes.insert(*e).second)
                        特征联合更新故障(L"单存在引用保护结构损坏");
                }
                const auto check = [&](const 新特征准确值& v) {
                    const auto* e = std::get_if<稳定编码>(&v);
                    if (!e || !protectedNodes.contains(*e))
                        特征联合更新故障(L"单存在引用历史缺少生命周期保护");
                    if (demand) {
                        const auto read = 需求引用读取接口_->读取需求节点引用身份(*e);
                        if (read.状态 != 特征概念规则状态::已完成 || !read.身份 || read.身份->需求节点 != *e)
                            特征联合更新故障(L"需求引用身份损坏");
                        return;
                    }
                    if(本次批){
                        if(!本次批->已核存在.contains(*e))批失配();
                        return;
                    }
                    const auto read = 存在成员身份读取接口_->读取存在集合成员身份(*e);
                    if (read.状态 != 特征概念规则状态::已完成 || read.存在节点 != *e)
                        特征联合更新故障(L"受保护单存在引用身份损坏");
                };
                if (demand) {
                    std::set<稳定编码> expected;
                    for (const auto& v : 结果.历史不同值) {
                        const auto* d = std::get_if<稳定编码>(&v);
                        if (!d) 特征联合更新故障(L"需求引用历史不是稳定编码");
                        expected.insert(*d);
                    }
                    if (结果.当前值) expected.insert(std::get<稳定编码>(*结果.当前值));
                    if (结果.标准值) expected.insert(std::get<稳定编码>(*结果.标准值));
                    if (expected != protectedNodes) 特征联合更新故障(L"需求引用保护与实际值不一致");
                }
                for (const auto& v : 结果.历史不同值) check(v);
                if (结果.当前值) check(*结果.当前值);
                if (结果.标准值) check(*结果.标准值);
            }
        }
        std::sort(结果.历史不同值.begin(), 结果.历史不同值.end(),
            [](const 新特征准确值& 左, const 新特征准确值& 右) {
                if (左.index() != 右.index()) return 左.index() < 右.index();
                if (const auto* 左I64 = std::get_if<std::int64_t>(&左)) {
                    return *左I64 < std::get<std::int64_t>(右);
                }
                return std::get<稳定编码>(左) < std::get<稳定编码>(右);
            });
        std::sort(结果.历史值命中信息.begin(), 结果.历史值命中信息.end(),
            [](const 新特征值命中信息& 左, const 新特征值命中信息& 右) {
                if (左.值.index() != 右.值.index()) return 左.值.index() < 右.值.index();
                if (const auto* 左I64 = std::get_if<std::int64_t>(&左.值)) {
                    return *左I64 < std::get<std::int64_t>(右.值);
                }
                return std::get<稳定编码>(左.值) < std::get<稳定编码>(右.值);
            });
        if (结果.当前值 && !值相容(*结果.当前值)) {
            return std::nullopt;
        }
        if (概念信息->比较规则 == 特征概念比较规则::存在集合身份判等) {
            const auto root = 比较类型根(特征概念服务_, 结果.特征概念节点);
            const auto verify = [&](const 新特征准确值& value) {
                const auto* material = std::get_if<稳定编码>(&value);
                if (!material || 特征概念服务_.核验存在集合材料保护(
                    root, *material, 特征值服务_) != 特征概念规则状态::已完成)
                    特征联合更新故障(L"正式存在集合当前/标准/历史材料缺失或损坏保护");
            };
            if (结果.当前值) verify(*结果.当前值);
            if (结果.标准值) verify(*结果.标准值);
            for (const auto& value : 结果.历史不同值) verify(value);
        }

        auto 值相等 = [&](const 新特征准确值& 左, const 新特征准确值& 右)
            -> std::optional<bool> {
            const auto 比较 = 特征概念服务_.执行比较规则(
                概念信息->材料类型, 概念信息->比较规则,
                左, 右, 特征值服务_);
            if (比较.状态 != 特征概念规则状态::已完成 || !比较.相等) {
                return std::nullopt;
            }
            return *比较.相等;
        };
        for (std::size_t 左 = 0; 左 < 结果.历史不同值.size(); ++左) {
            for (std::size_t 右 = 左 + 1; 右 < 结果.历史不同值.size(); ++右) {
                const auto 相等 = 值相等(
                    结果.历史不同值[左], 结果.历史不同值[右]);
                if (!相等 || *相等) return std::nullopt;
            }
        }
        if (结果.当前值) {
            bool 在历史中 = false;
            for (const auto& 历史值 : 结果.历史不同值) {
                const auto 相等 = 值相等(*结果.当前值, 历史值);
                if (!相等) return std::nullopt;
                if (*相等) {
                    在历史中 = true;
                    break;
                }
            }
            if (!在历史中) return std::nullopt;
        }
        if (结果.标准值) {
            std::optional<std::int64_t> 标准命中次数;
            std::int64_t 最高命中次数 = 0;
            for (const auto& 历史值 : 结果.历史值命中信息) {
                最高命中次数 = (std::max)(最高命中次数, 历史值.命中次数);
                const auto 相等 = 值相等(*结果.标准值, 历史值.值);
                if (!相等) return std::nullopt;
                if (*相等) 标准命中次数 = 历史值.命中次数;
            }
            if (!标准命中次数 || *标准命中次数 != 最高命中次数) {
                return std::nullopt;
            }
        } else if (!结果.历史不同值.empty()) {
            return std::nullopt;
        }
        if (概念信息->材料类型 == 特征概念材料物理类型::存在节点引用
            || 概念信息->材料类型 == 特征概念材料物理类型::需求节点引用) {
            结果.实例历史聚合值域.reset();
        } else if (结果.历史不同值.empty()) {
            结果.实例历史聚合值域.reset();
        } else {
            const auto 应有聚合 = 特征概念服务_.执行聚合规则(
                比较类型根(特征概念服务_, 结果.特征概念节点), 结果.历史不同值, 特征值服务_);
            if ((应有聚合.状态 != 特征概念规则状态::已完成
                    && 应有聚合.状态 != 特征概念规则状态::无变化)
                || !应有聚合.值域
                || !结果.实例历史聚合值域
                || *结果.实例历史聚合值域 != *应有聚合.值域) {
                // 聚合域缺失或过期不使准确值失效；写入口可据此重建。
                结果.实例历史聚合值域.reset();
            }
        }
        return 结果;
}

新特征直接引用值读取结果 新_特征类::读取特征直接引用当前值(
    稳定编码 F, 稳定编码 所需概念, 稳定编码 同批节点, bool 供联合发布) const {
    using S = 新特征类型读取状态;
    try {
        std::lock_guard 锁(新特征互斥);
        if (!结构已初始化()) return {};
        auto 读取 = 全局基础数据集.查询节点组完整结构({F, 同批节点});
        if (读取.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}, {}, {}};
        if (读取.状态 == 基础结构操作状态::节点不存在) return {S::特征不存在, {}, {}, {}};
        if (读取.状态 != 基础结构操作状态::已完成 || 读取.节点组.size() != 2)
            throw std::logic_error("feature direct reference batch is missing");
        const auto 特征项 = std::ranges::find(读取.节点组, F, &基础联合节点读取项::查询节点);
        const auto 同批项 = std::ranges::find(读取.节点组, 同批节点, &基础联合节点读取项::查询节点);
        if (特征项 == 读取.节点组.end() || 同批项 == 读取.节点组.end()
            || !特征项->快照 || !同批项->快照) return {S::特征不存在, {}, {}, {}};
        std::optional<稳定编码> 节点类型, 概念, 当前引用;
        for (const auto& 字段 : 特征项->快照->结构.字段组) {
            std::optional<稳定编码>* 目标 = nullptr;
            if (字段.字段节点 == 节点类型字段) 目标 = &节点类型;
            else if (字段.字段节点 == 特征概念字段) 目标 = &概念;
            else if (字段.字段节点 == 当前值字段) 目标 = &当前引用;
            if (!目标) continue;
            const auto* 引用 = std::get_if<稳定编码>(&字段.内容);
            if (*目标 || !引用 || !有效(*引用))
                throw std::logic_error("feature direct reference field is invalid");
            *目标 = *引用;
        }
        if (节点类型 != 特征节点类型 || 概念 != 所需概念) return {S::特征不存在, {}, {}, {}};
        新特征直接引用值读取结果 结果{S::已读取, 概念, 当前引用, std::move(同批项->快照->结构)};
        if (供联合发布) {
            auto& 预期 = 结果.特征当前预期;
            预期.节点组.push_back({F});
            for (const auto 键 : {节点类型字段, 特征概念字段, 当前值字段}) {
                预期.节点组.push_back({键});
                auto& 选择 = 预期.字段集合组.emplace_back(基础只读字段集合预期{F, 键, {}, {}});
                for (const auto& 字段 : 特征项->快照->结构.字段组)
                    if (字段.字段节点 == 键) 选择.字段组.push_back(字段);
            }
        }
        return 结果;
    } catch (const std::bad_alloc&) { return {S::资源失败, {}, {}, {}}; }
      catch (const std::length_error&) { return {S::资源失败, {}, {}, {}}; }
}

namespace {
using 关系特征状态 = 特征概念规则状态;

const 基础字段关系* 关系特征单字段(const 基础联合节点快照& 节点, 稳定编码 键) {
    const 基础字段关系* 项 = nullptr;
    for (const auto& 字段 : 节点.结构.字段组) {
        if (字段.字段节点 != 键) continue;
        if (项) throw 关系特征状态::内部不一致;
        项 = &字段;
    }
    return 项;
}
稳定编码 关系特征必需引用(const 基础联合节点快照& 节点, 稳定编码 键) {
    const auto* 字段 = 关系特征单字段(节点, 键);
    const auto* 值 = 字段 ? std::get_if<稳定编码>(&字段->内容) : nullptr;
    if (!值 || !有效(*值)) throw 关系特征状态::内部不一致;
    return *值;
}
template<class T>
const T& 关系特征必需值(const 基础联合节点快照& 节点, 稳定编码 键) {
    const auto* 字段 = 关系特征单字段(节点, 键);
    const auto* 材料 = 字段 ? std::get_if<基础值>(&字段->内容) : nullptr;
    const auto* 值 = 材料 ? std::get_if<T>(&材料->材料) : nullptr;
    if (!值) throw 关系特征状态::内部不一致;
    return *值;
}

class 关系特征读据 final {
public:
    explicit 关系特征读据(const 基础持久视图& 视图) : 数据_(视图.结构()) {}
    const 基础联合节点快照& 取(稳定编码 节点, bool 是输入 = false) {
        if (const auto 已有 = 保护_.find(节点); 已有 != 保护_.end()) return 已有->second;
        auto 批 = 数据_.查询节点组完整结构({节点});
        if (批.状态 == 基础结构操作状态::资源失败) throw 关系特征状态::资源失败;
        if (批.状态 == 基础结构操作状态::节点不存在
            || (批.状态 == 基础结构操作状态::已完成 && 批.节点组.size() == 1 && !批.节点组.front().快照))
            throw 是输入 ? 关系特征状态::值不存在 : 关系特征状态::内部不一致;
        if (批.状态 != 基础结构操作状态::已完成 || 批.节点组.size() != 1
            || 批.节点组.front().查询节点 != 节点 || 批.节点组.front().快照->结构.节点.编码 != 节点)
            throw 关系特征状态::内部不一致;
        return 保护_.emplace(节点, std::move(*批.节点组.front().快照)).first->second;
    }
    void 并入(std::vector<基础联合节点快照> 快照) {
        for (auto& 项 : 快照) {
            const auto n = 项.结构.节点.编码;
            const auto [it, 新] = 保护_.try_emplace(n, std::move(项));
            if (!新 && !联合快照相等(it->second, 项)) throw 关系特征状态::内部不一致;
        }
    }
    std::vector<基础联合节点快照> 交付() {
        std::vector<基础联合节点快照> 结果;
        for (auto& [_, 项] : 保护_) 结果.push_back(std::move(项));
        return 结果;
    }
private:
    const 基础数据集& 数据_;
    std::map<稳定编码, 基础联合节点快照> 保护_;
};

正式I64特征类型信息 解码关系正式I64类型(关系特征读据& 读据, 稳定编码 FT) {
    using S = 关系特征状态;
    const auto& 种类 = 读据.取(FT, true);
    const auto* 类型字段 = 关系特征单字段(种类, 节点类型字段);
    if (!类型字段) {
        if (关系特征单字段(种类, 规范来源引用字段)) throw S::内部不一致;
        throw S::材料类型不相容;
    }
    const auto* 类型 = std::get_if<稳定编码>(&类型字段->内容);
    if (!类型 || !有效(*类型)) throw S::内部不一致;
    if (*类型 != 正式I64类型节点类型) {
        if (关系特征单字段(种类, 规范来源引用字段)) throw S::内部不一致;
        throw S::材料类型不相容;
    }
    const auto 来源 = 关系特征必需引用(种类, 规范来源引用字段);
    const auto& 规格 = 读据.取(来源);
    if (关系特征必需引用(规格, 节点类型字段) != 正式I64规格节点类型)
        throw S::内部不一致;
    const auto 同源 = [&](const 基础字段关系& 字段) {
        return 字段.字段节点 == 规范来源引用字段;
    };
    if (std::ranges::count_if(规格.入向字段组, 同源) != 1
        || std::ranges::find_if(规格.入向字段组, 同源)->所属节点 != FT)
        throw S::内部不一致;
    const auto& 登记 = 读据.取(正式I64类型登记);
    if (关系特征必需引用(登记, 温度规格登记字段) != 来源)
        throw S::内部不一致;
    const auto& 条款 = 关系特征必需值<std::string>(规格, 规范条款字段);
    const auto& 域 = 关系特征必需值<std::vector<std::int64_t>>(规格, I64值域字段);
    const auto 比较 = 关系特征必需值<std::int64_t>(规格, 规范比较字段);
    const auto 单位 = 关系特征必需引用(规格, 实例单位字段);
    if (条款 != 首版温度规范条款 || 域.size() != 2 || 域.front() > 域.back()
        || 比较 != static_cast<std::int64_t>(特征概念比较规则::I64数值))
        throw S::内部不一致;
    for (const auto n : {单位, 节点类型字段, 正式I64类型节点类型, 正式I64规格节点类型,
            温度规格登记字段, 规范来源引用字段, 规范条款字段, I64值域字段, 规范比较字段, 实例单位字段})
        读据.取(n);
    特征概念定义 定义;
    定义.材料类型 = 特征概念材料物理类型::I64标量;
    定义.值域 = std::vector<特征概念I64闭区间>{{域.front(), 域.back()}};
    定义.单位 = 单位;
    定义.比较规则 = 特征概念比较规则::I64数值;
    定义.聚合规则 = 特征概念聚合规则::I64连续值归组;
    return {FT, 来源, std::move(定义)};
}
} // namespace

正式I64特征类型保护结果 新_特征类::读取正式I64特征类型保护(
    const 基础持久视图& 视图, 稳定编码 FT) const noexcept {
    using S = 关系特征状态;
    try {
        if (!有效(FT)) return {S::入口拒绝};
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::读取接口未装配};
        const auto 固定 = 会话->读取();
        if (固定.get() != &视图) return {S::前提已变化};
        关系特征读据 读据(视图);
        正式I64特征类型信息 正式;
        {
            std::lock_guard 锁(新特征互斥);
            if (!结构已初始化()) return {S::读取接口未装配};
            if (正式I64保护视图_.lock() == 固定) {
                if (const auto i = 正式I64保护组_.find(FT); i != 正式I64保护组_.end()) {
                    if (会话->读取() != 固定) return {S::前提已变化};
                    return i->second;
                }
            }
            正式 = 解码关系正式I64类型(读据, FT);
        }
        auto 路径 = 特征概念服务_.读取正式I64类型路径保护(视图, {}, FT);
        if (路径.状态 != S::已完成) return {路径.状态};
        if (!路径.信息 || 路径.信息->正式类型 != FT || !路径.信息->完整域
            || *路径.信息->完整域 != 正式.完整域) return {S::内部不一致};
        读据.并入(std::move(路径.保护));
        正式I64特征类型保护结果 已证{S::已完成, std::move(正式), 读据.交付(), 路径.信息->根};
        std::lock_guard 锁(新特征互斥);
        if (会话->读取() != 固定) return {S::前提已变化};
        if (正式I64保护视图_.lock() != 固定) {
            正式I64保护组_.clear();
            正式I64保护视图_ = 固定;
        }
        // 只复用同一视图的完整证明，不缓存无法证明的尝试。
        return 正式I64保护组_.try_emplace(FT, std::move(已证)).first->second;
    } catch (S s) { return {s}; }
    catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::内部不一致}; }
}

关系特征保护结果 新_特征类::读取关系特征保护(
    const 基础持久视图& 视图, 稳定编码 F, 关系特征读取范围 范围) const noexcept {
    using S = 关系特征状态;
    try {
        if (!有效(F)) return {S::入口拒绝};
        关系特征读据 读据(视图);
        关系特征保护信息 信息{F};
        const auto& 特征 = 读据.取(F, true);
        {
            std::lock_guard 锁(新特征互斥);
            if (!结构已初始化()) return {S::读取接口未装配};
            const auto* 类型 = 关系特征单字段(特征, 节点类型字段);
            if (!类型) return {关系特征单字段(特征, 特征概念字段) ? S::内部不一致 : S::材料类型不相容};
            if (关系特征必需引用(特征, 节点类型字段) != 特征节点类型) return {S::材料类型不相容};
            信息.特征概念 = 关系特征必需引用(特征, 特征概念字段);
            for (const auto n : {节点类型字段, 特征概念字段, 特征节点类型}) 读据.取(n);
        }
        const auto FC状态 = 特征概念服务_.核关系特征概念身份(读据.取(信息.特征概念));
        if (FC状态 != S::已完成) return {FC状态};
        if (范围 == 关系特征读取范围::身份) return {S::已完成, 信息, 读据.交付()};

        auto 路径 = 特征概念服务_.读取正式I64类型路径保护(视图, 信息.特征概念, {});
        if (路径.状态 != S::已完成) return {路径.状态};
        if (!路径.信息) return {S::内部不一致};
        信息.类型根 = 路径.信息->根;
        信息.正式类型 = 路径.信息->正式类型;
        读据.并入(std::move(路径.保护));
        auto 正式 = 读取正式I64特征类型保护(视图, 信息.正式类型);
        if (正式.状态 == S::材料类型不相容 || 正式.状态 == S::值不存在) return {S::内部不一致};
        if (正式.状态 != S::已完成) return {正式.状态};
        if (!正式.信息 || 正式.完整域根 != 信息.类型根 || 正式.保护.empty()) return {S::内部不一致};
        读据.并入(std::move(正式.保护));
        if (范围 == 关系特征读取范围::直接I64当前) {
            std::lock_guard 锁(新特征互斥);
            信息.单位 = 关系特征必需引用(特征, 实例单位字段);
            if (正式.信息->完整域.单位 != 信息.单位) return {S::内部不一致};
            读据.取(当前值字段);
            if (关系特征单字段(特征, 当前值字段))
                信息.当前值 = 关系特征必需值<std::int64_t>(特征, 当前值字段);
        }
        return {S::已完成, 信息, 读据.交付()};
    } catch (S s) { return {s}; }
    catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::内部不一致}; }
}

新特征类型读取结果 新_特征类::读取当前特征类型(稳定编码 F) const noexcept {
    using S = 新特征类型读取状态;
    try {
        std::lock_guard 锁(新特征互斥);
        if (!结构已初始化() || !有效(特征概念树)) return {S::依赖未就绪, {}};
        if (!有效(F)) return {S::特征不存在, {}};
        const auto 读取 = 全局基础数据集.查询节点组完整结构({F});
        if (读取.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
        if (读取.状态 == 基础结构操作状态::节点不存在) return {S::特征不存在, {}};
        if (读取.状态 != 基础结构操作状态::已完成 || 读取.节点组.size() != 1)
            特征联合更新故障(L"特征类型定位未取得根快照");
        if (!读取.节点组.front().快照) return {S::特征不存在, {}};
        std::optional<稳定编码> 类型, 概念;
        for (const auto& 字段 : 读取.节点组.front().快照->结构.字段组) {
            if (字段.字段节点 != 节点类型字段 && 字段.字段节点 != 特征概念字段) continue;
            auto& 位置 = 字段.字段节点 == 节点类型字段 ? 类型 : 概念;
            const auto* 引用 = std::get_if<稳定编码>(&字段.内容);
            if (位置 || !引用 || !有效(*引用)) 特征联合更新故障(L"特征类型定位身份字段损坏");
            位置 = *引用;
        }
        if (类型 != 特征节点类型) return {S::特征不存在, {}};
        if (!概念) 特征联合更新故障(L"特征类型定位缺少概念");
        // 同一概念分支只读取单父类型链；与F共用现有递归互斥，
        // 不遍历值域、历史、名称或收集完整保护。
        const auto 定位 = 特征概念服务_.比较单特征概念(*概念, *概念);
        if (定位.状态 == 特征概念规则状态::资源失败) return {S::资源失败, {}};
        if (定位.状态 != 特征概念规则状态::已完成 || !定位.特征类型根
            || 定位.关系 != 单特征概念关系::同一) {
            if (特征概念服务_.是待完善特征概念节点(*概念)) return {S::依赖未就绪, {}};
            特征联合更新故障(L"特征类型定位的概念链不可读");
        }
        const auto 当前类型 = 特征概念服务_.读取实例所属特征类型(*概念);
        if (!当前类型) return {S::依赖未就绪, {}};
        return {S::已读取, 当前类型};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (const std::length_error&) { return {S::资源失败, {}}; }
    catch (...) { 特征联合更新故障(L"读取当前特征类型发生工程异常"); }
}

新特征头保护结果 新_特征类::读取特征头保护(稳定编码 F) const noexcept {
    using S = 新特征头保护状态;
    try {
        std::lock_guard 锁(新特征互斥);
        if (!结构已初始化() || !有效(特征概念树)) return {S::依赖未就绪, {}, {}};
        if (!有效(F)) return {S::特征不存在, {}, {}};
        const auto 首批 = 全局基础数据集.查询节点组完整结构({F});
        if (首批.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
        if (首批.状态 == 基础结构操作状态::节点不存在) return {S::特征不存在, {}, {}};
        if (首批.状态 != 基础结构操作状态::已完成 || 首批.节点组.size() != 1
            || 首批.节点组.front().查询节点 != F)
            特征联合更新故障(L"特征头读取未取得合法根快照");
        if (!首批.节点组.front().快照) return {S::特征不存在, {}, {}};
        const auto& 首 = *首批.节点组.front().快照;
        if (首.结构.节点.编码 != F) 特征联合更新故障(L"特征头快照身份不符");

        // 只解释本族身份字段；值字段及出向子树在快照中原样保留。
        std::optional<稳定编码> 类型, 概念;
        for (const auto& 字段 : 首.结构.字段组) {
            if (字段.字段节点 != 节点类型字段 && 字段.字段节点 != 特征概念字段) continue;
            auto& 位置 = 字段.字段节点 == 节点类型字段 ? 类型 : 概念;
            const auto* 引用 = std::get_if<稳定编码>(&字段.内容);
            if (位置 || !引用 || !有效(*引用)) 特征联合更新故障(L"特征头身份字段损坏");
            位置 = *引用;
        }
        if (类型 != 特征节点类型 || !概念) 特征联合更新故障(L"特征头缺少正式类型或概念");

        std::map<稳定编码, 基础联合节点快照> 保护;
        保护.emplace(F, 首);
        const auto 合并 = [&](const std::vector<基础联合节点快照>& 组) {
            for (const auto& 项 : 组) {
                if (!有效(项.结构.节点.编码)) 特征联合更新故障(L"特征头保护携带空身份");
                const auto [it, 新] = 保护.emplace(项.结构.节点.编码, 项);
                if (!新 && !联合快照相等(it->second, 项)) return false;
            }
            return true;
        };
        新特征头信息 头{F, *概念, {}, {}};
        std::optional<基础外部关系> 父关系;
        for (const auto& 关系 : 首.入向外部关系组) {
            if (关系.类型 != 基础外部关系类型::父子) continue;
            if (父关系 || 关系.目标节点 != F || !有效(关系.源节点) || 关系.源节点 == F)
                特征联合更新故障(L"特征头父定位损坏");
            父关系 = 关系;
        }
        if (父关系) {
            const auto 父 = 全局基础数据集.查询节点组完整结构({父关系->源节点});
            if (父.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
            if (父.状态 != 基础结构操作状态::已完成 || 父.节点组.size() != 1
                || 父.节点组.front().查询节点 != 父关系->源节点 || !父.节点组.front().快照) {
                if (!复核联合快照({首})) return {S::前提已变化, {}, {}};
                特征联合更新故障(L"特征头所引用父特征不可读");
            }
            const auto& 父快照 = *父.节点组.front().快照;
            std::optional<稳定编码> 父类型;
            for (const auto& 字段 : 父快照.结构.字段组) {
                if (字段.字段节点 != 节点类型字段) continue;
                const auto* 引用 = std::get_if<稳定编码>(&字段.内容);
                if (父类型 || !引用) 特征联合更新故障(L"特征头父特征类型字段损坏");
                父类型 = *引用;
            }
            if (父快照.结构.节点.编码 != 父关系->源节点 || 父类型 != 特征节点类型
                || std::find(父快照.出向外部关系组.begin(), 父快照.出向外部关系组.end(), *父关系)
                    == 父快照.出向外部关系组.end()) {
                if (!复核联合快照({首})) return {S::前提已变化, {}, {}};
                特征联合更新故障(L"特征头父定位两端不一致");
            }
            头.上级特征节点 = 父关系->源节点;
            if (!合并({父快照})) return {S::前提已变化, {}, {}};
        }

        const auto 定义 = 特征概念服务_.读取特征概念定义保护(*概念);
        if (定义.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
        if (定义.前提已变化) return {S::前提已变化, {}, {}};
        if (定义.状态 != 基础结构操作状态::已完成 || !定义.信息
            || 定义.信息->定义.节点 != *概念 || !有效(定义.信息->类型根) || 定义.预期节点组.empty()) {
            if (!复核联合快照({首})) return {S::前提已变化, {}, {}};
            if (特征概念服务_.是待完善特征概念节点(*概念)) return {S::依赖未就绪, {}, {}};
            特征联合更新故障(L"特征头缺少正式概念定义及类型根保护");
        }
        const auto 当前类型 = 特征概念服务_.读取实例所属特征类型(*概念);
        if (!当前类型) return {S::前提已变化, {}, {}};
        头.特征类型根 = *当前类型;
        if (!合并(定义.预期节点组)) return {S::前提已变化, {}, {}};
        std::vector<基础联合节点快照> 完整;
        完整.reserve(保护.size());
        for (const auto& [节点, 快照] : 保护) 完整.push_back(快照);
        if (!复核联合快照(完整)) return {S::前提已变化, {}, {}};
        return {S::已读取, 头, std::move(完整)};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}, {}}; }
    catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取特征头保护",
            L"特征头读取发生工程异常，未形成定位材料。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取特征头保护",
            L"特征头读取发生未知工程异常，未形成定位材料。");
    }
}

新特征完整读取结果 新_特征类::读取特征完整保护(稳定编码 F) const noexcept {
    using S = 新特征完整读取状态;
    try {
        std::lock_guard 锁(新特征互斥);
        if (!结构已初始化()) return {S::依赖未就绪, {}};
        if (!有效(F)) return {S::特征不存在, {}};
        const auto 首批 = 全局基础数据集.查询节点组完整结构({F});
        if (首批.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
        if (首批.状态 == 基础结构操作状态::节点不存在) return {S::特征不存在, {}};
        if (首批.状态 != 基础结构操作状态::已完成 || 首批.节点组.size() != 1
            || 首批.节点组.front().查询节点 != F)
            特征联合更新故障(L"完整特征读取未取得合法根快照");
        if (!首批.节点组.front().快照) return {S::特征不存在, {}};
        const auto 概念节点 = 读取唯一节点字段(F, 特征概念字段);
        const auto 初始定义 = 概念节点 ? 特征概念服务_.获取特征概念(*概念节点) : std::nullopt;
        if (!初始定义 && 概念节点 && 特征概念服务_.是待完善特征概念节点(*概念节点))
            return {S::依赖未就绪, {}};
        if (初始定义 && 是信息存在引用形状(*初始定义)) {
            const auto 范围 = 读取信息对象范围投影(*初始定义);
            if (范围 && 是具名信息对象范围(范围->形状))
                return 读取信息对象引用当前结构(F, *初始定义);
        }
        if(初始定义 && 初始定义->比较规则==特征概念比较规则::概念集合身份判等){
            const auto top=获取特征(F);
            if(!top)return {S::特征不存在,{}};
            const auto root=比较类型根(特征概念服务_,top->特征概念节点);
            std::set<稳定编码> nodes,definitions;
            const auto tree=枚举特征保护子树(F);
            for(const auto n:tree){
                nodes.insert(n);
                const auto current=获取特征(n);
                if(!current)return {S::前提已变化,{}};
                const auto definition=特征概念服务_.读取特征概念定义保护(current->特征概念节点);
                if(definition.状态==基础结构操作状态::资源失败)return {S::资源失败,{}};
                if(definition.状态!=基础结构操作状态::已完成 || !definition.信息)return {S::前提已变化,{}};
                for(const auto& item:definition.预期节点组){
                    nodes.insert(item.结构.节点.编码);definitions.insert(item.结构.节点.编码);
                }
                const auto records=读取历史值命中记录(n);
                if(!records)特征联合更新故障(L"概念集合历史记录读取失败。");
                for(const auto& record:*records)nodes.insert(record.记录节点);
                for(const auto key:{实例区间值字段,实例历史聚合值域字段})
                    for(const auto& field:全局基础数据集.查询字段(n,key))
                        nodes.insert(std::get<稳定编码>(field.内容));
            }
            const auto owned=nodes;
            for(const auto n:owned){
                if(definitions.contains(n))continue;
                const auto part=全局基础数据集.查询完整节点结构(n);
                if(part.状态==基础结构操作状态::资源失败)return {S::资源失败,{}};
                if(part.状态!=基础结构操作状态::已完成 || !part.结构)return {S::前提已变化,{}};
                for(const auto& field:part.结构->字段组){
                    nodes.insert(field.字段节点);
                    if(const auto* ref=std::get_if<稳定编码>(&field.内容))nodes.insert(*ref);
                }
            }
            const auto read=全局基础数据集.查询节点组完整结构(std::vector<稳定编码>(nodes.begin(),nodes.end()));
            if(read.状态==基础结构操作状态::资源失败)return {S::资源失败,{}};
            if(read.状态!=基础结构操作状态::已完成)return {S::前提已变化,{}};
            新特征完整保护信息 out{*top,root,{}};
            for(const auto& item:read.节点组){
                if(!item.快照)return {S::前提已变化,{}};
                out.完整保护组.push_back(*item.快照);
            }
            return {S::已读取,std::move(out)};
        }
        if (初始定义 && 是信息存在引用形状(*初始定义)) {
            std::vector<基础联合节点快照> 定义保护;
            const auto s = 读取信息存在引用定义保护(*初始定义, 定义保护);
            if (s == 特征概念规则状态::前提已变化) return {S::前提已变化, {}};
            if (s == 特征概念规则状态::资源失败) return {S::资源失败, {}};
            if (s == 特征概念规则状态::读取接口未装配 || !存在成员身份读取接口_)
                return {S::依赖未就绪, {}};
            if (s != 特征概念规则状态::已完成) return {S::类型未支持, {}};
        }
        std::map<稳定编码,普通存在引用完整读取批> 普通批组;
        std::map<稳定编码,特征存在成员读取结果> 存在身份缓存;
        std::map<稳定编码,存在概念上位保护结果> 范围身份缓存;
        const auto 准备普通批=[&](稳定编码 n,const 基础联合节点快照* 已有快照) -> S {
            if(普通批组.contains(n))return S::已读取;
            普通存在引用完整读取批 本次;
            本次.特征节点=n;
            if(已有快照)本次.特征预期=*已有快照;
            else {
                const auto 原=全局基础数据集.查询节点组完整结构({n});
                if(原.状态==基础结构操作状态::资源失败)return S::资源失败;
                if(原.状态==基础结构操作状态::节点不存在)return S::前提已变化;
                if(原.状态!=基础结构操作状态::已完成||原.节点组.size()!=1
                    ||原.节点组[0].查询节点!=n)特征联合更新故障(L"普通存在引用预取材根快照不完整");
                if(!原.节点组[0].快照)return S::前提已变化;
                本次.特征预期=*原.节点组[0].快照;
            }
            std::map<稳定编码,基础联合节点快照> 保护;
            保护.emplace(n,本次.特征预期);
            const auto 稳定故障=[&](const wchar_t* 原因) {
                std::vector<基础联合节点快照> 原预期;
                for(const auto& [id,x]:保护){(void)id;原预期.push_back(x);}
                if(!复核联合快照(原预期))throw 普通存在引用完整读取前提变化{};
                特征联合更新故障(原因);
            };
            const auto 合并=[&](const std::vector<基础联合节点快照>& 组) {
                for(const auto& x:组){
                    if(!有效(x.结构.节点.编码))特征联合更新故障(L"普通存在引用保护携带空身份");
                    const auto [it,新增]=保护.emplace(x.结构.节点.编码,x);
                    if(!新增&&!联合快照相等(it->second,x))return false;
                }
                return true;
            };
            std::optional<稳定编码> FC,类型;
            for(const auto& f:本次.特征预期.结构.字段组){
                if(f.字段节点!=特征概念字段&&f.字段节点!=节点类型字段)continue;
                auto& 位置=f.字段节点==特征概念字段 ? FC : 类型;
                const auto* id=std::get_if<稳定编码>(&f.内容);
                if(位置||!id||!有效(*id))稳定故障(L"普通存在引用实例身份字段损坏");
                位置=*id;
            }
            if(类型!=特征节点类型||!FC)稳定故障(L"普通存在引用实例身份不完整");
            本次.特征概念节点=*FC;
            const auto 定义=特征概念服务_.读取特征概念定义保护(*FC);
            if(定义.前提已变化)return S::前提已变化;
            if(定义.状态==基础结构操作状态::资源失败)return S::资源失败;
            if(定义.状态!=基础结构操作状态::已完成||!定义.信息
                ||定义.信息->定义.节点!=*FC||!有效(定义.信息->类型根)||定义.预期节点组.empty())
                稳定故障(L"普通存在引用没有完整正式特征定义");
            if(!合并(定义.预期节点组))return S::前提已变化;
            const auto& C=定义.信息->定义;
            const auto* 域=std::get_if<特征概念存在引用值域>(&C.值域);
            if(C.材料类型!=特征概念材料物理类型::存在节点引用||!域||!有效(域->存在概念节点)
                ||C.单位||C.比较规则!=特征概念比较规则::存在身份精确
                ||C.聚合规则!=特征概念聚合规则::不自动聚合)return S::类型未支持;
            if(!概念范围读取接口_)return S::依赖未就绪;
            const auto 范围节点=域->存在概念节点;
            auto 范围=范围身份缓存.find(范围节点);
            if(范围==范围身份缓存.end()){
                auto 读=概念范围读取接口_->读取存在概念上位保护(范围节点);
                if(读.前提已变化)return S::前提已变化;
                if(读.状态==基础结构操作状态::资源失败)return S::资源失败;
                if(读.状态!=基础结构操作状态::已完成||!读.信息
                    ||读.信息->概念节点!=范围节点||读.预期节点组.empty()
                    ||std::none_of(读.预期节点组.begin(),读.预期节点组.end(),
                        [&](const auto& x){return x.结构.节点.编码==范围节点;}))
                    稳定故障(L"普通存在引用范围不是正式存在概念");
                范围=范围身份缓存.emplace(范围节点,std::move(读)).first;
            }
            if(!合并(范围->second.预期节点组))return S::前提已变化;
            std::set<稳定编码> 全部存在;
            const auto 收值=[&](const 新特征准确值& 值) {
                const auto* E=std::get_if<稳定编码>(&值);
                if(!E||!有效(*E))稳定故障(L"普通存在引用准确值不是非空E编码");
                全部存在.insert(*E);
            };
            const auto 收节点=[&](稳定编码 id) -> S {
                const auto 读=全局基础数据集.查询节点组完整结构({id});
                if(读.状态==基础结构操作状态::资源失败)return S::资源失败;
                if(读.状态!=基础结构操作状态::已完成||读.节点组.size()!=1
                    ||读.节点组[0].查询节点!=id||!读.节点组[0].快照)
                    稳定故障(L"普通存在引用历史或域端点缺失");
                return 合并({*读.节点组[0].快照}) ? S::已读取 : S::前提已变化;
            };
            const auto 保护字段=特征概念服务_.存在集合成员保护字段();
            for(const auto& f:本次.特征预期.结构.字段组){
                if(f.字段节点==当前值字段||f.字段节点==标准值字段||f.字段节点==历史值字段){
                    const auto 值=解码准确值(f);
                    if(!值)稳定故障(L"普通存在引用准确值字段损坏");
                    收值(*值);
                }else if(有效(保护字段)&&f.字段节点==保护字段){
                    const auto* E=std::get_if<稳定编码>(&f.内容);
                    if(!E||!有效(*E))稳定故障(L"普通存在引用生命周期端点损坏");
                    全部存在.insert(*E);
                }else if(f.字段节点==实例区间值字段||f.字段节点==实例历史聚合值域字段){
                    const auto* id=std::get_if<稳定编码>(&f.内容);
                    if(!id||!有效(*id))稳定故障(L"普通存在引用实例域引用损坏");
                    const auto s=收节点(*id);if(s!=S::已读取)return s;
                    const auto 值域=读取值域节点(*id,C.材料类型);
                    if(!值域)稳定故障(L"普通存在引用实例域不能解码");
                    if(const auto* 有限=std::get_if<std::vector<稳定编码>>(&*值域))
                        for(const auto E:*有限)收值(新特征准确值{E});
                    else if(!std::holds_alternative<特征概念全材料值域>(*值域))
                        稳定故障(L"普通存在引用实例域类型损坏");
                }
            }
            const auto 历史=读取历史值命中记录(n);
            if(!历史)稳定故障(L"普通存在引用历史命中物理记录损坏");
            for(const auto& h:*历史){
                收值(h.值);const auto s=收节点(h.记录节点);if(s!=S::已读取)return s;
            }
            if(!全部存在.empty()&&!存在成员身份读取接口_)return S::依赖未就绪;
            for(const auto E:全部存在){
                auto 身份=存在身份缓存.find(E);
                if(身份==存在身份缓存.end()){
                    auto 读=存在成员身份读取接口_->读取存在集合成员身份(E);
                    switch(读.状态){
                    case 特征概念规则状态::已完成:break;
                    case 特征概念规则状态::资源失败:return S::资源失败;
                    case 特征概念规则状态::前提已变化:return S::前提已变化;
                    case 特征概念规则状态::读取接口未装配:return S::依赖未就绪;
                    default:稳定故障(L"普通存在引用E身份读取失败");
                    }
                    if(读.存在节点!=E||读.身份保护.empty()
                        ||std::none_of(读.身份保护.begin(),读.身份保护.end(),
                            [&](const auto& x){return x.结构.节点.编码==E;}))
                        稳定故障(L"普通存在引用E身份成功回执损坏");
                    身份=存在身份缓存.emplace(E,std::move(读)).first;
                }
                if(!合并(身份->second.身份保护))return S::前提已变化;
                本次.已核存在.insert(E);
            }
            for(auto& [id,x]:保护){(void)id;本次.完整保护.push_back(std::move(x));}
            普通批组.emplace(n,std::move(本次));return S::已读取;
        };
        if(初始定义&&初始定义->材料类型==特征概念材料物理类型::存在节点引用){
            const auto s=准备普通批(F,&*首批.节点组.front().快照);if(s!=S::已读取)return {s,{}};
        }
        const auto 根批=普通批组.find(F);
        const auto 顶层 = 根批==普通批组.end() ? 获取特征(F) : 获取特征可抛内部(F,&根批->second);
        if (!顶层) 特征联合更新故障(L"已存在的完整特征根结构损坏");
        const auto 子树 = 枚举特征保护子树(F);
        std::map<稳定编码, 新特征信息> 特征组;
        std::map<稳定编码, std::vector<历史值命中物理记录>> 记录组;
        std::map<稳定编码, 基础联合节点快照> 既有保护;
        std::set<稳定编码> 节点组;
        const auto 合保护 = [&](const std::vector<基础联合节点快照>& 组) {
            for (const auto& s : 组) {
                if (!有效(s.结构.节点.编码)) 特征联合更新故障(L"完整特征保护携带空身份");
                const auto [it, 新] = 既有保护.emplace(s.结构.节点.编码, s);
                if (!新 && !联合快照相等(it->second, s)) return false;
                节点组.insert(s.结构.节点.编码);
            }
            return true;
        };
        if (!合保护({*首批.节点组.front().快照})) return {S::前提已变化, {}};
        稳定编码 类型根;
        for (const auto n : 子树) {
            if(!普通批组.contains(n)){
                const auto 子概念=读取唯一节点字段(n,特征概念字段);
                const auto 子定义=子概念 ? 特征概念服务_.获取特征概念(*子概念) : std::nullopt;
                if(子定义&&子定义->材料类型==特征概念材料物理类型::存在节点引用){
                    const auto s=准备普通批(n,nullptr);if(s!=S::已读取)return {s,{}};
                }
            }
            const auto 普通批=普通批组.find(n);
            const auto v = 普通批==普通批组.end() ? 获取特征(n) : 获取特征可抛内部(n,&普通批->second);
            const auto h = 读取历史值命中记录(n);
            if (!v || !h) 特征联合更新故障(L"完整特征子树或历史记录损坏");
            const auto 定义 = 特征概念服务_.读取特征概念定义保护(v->特征概念节点);
            if (定义.前提已变化) return {S::前提已变化, {}};
            if (定义.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
            if (定义.状态 != 基础结构操作状态::已完成 || !定义.信息)
                特征联合更新故障(L"完整特征缺少正式概念保护");
            const auto& C = 定义.信息->定义;
            const bool 信息存在 = 是信息存在引用形状(C);
            if (C.材料类型 != 特征概念材料物理类型::I64标量 && !是正式概念引用形状(C) && !信息存在
                && C.比较规则 != 特征概念比较规则::概念集合身份判等 &&普通批==普通批组.end())
                return {S::类型未支持, {}};
            if (n == F) 类型根 = 定义.信息->类型根;
            if (!合保护(定义.预期节点组)) return {S::前提已变化, {}};
            if(普通批!=普通批组.end()&&!合保护(普通批->second.完整保护))return {S::前提已变化,{}};
            if (是正式概念引用形状(C) || 信息存在) {
                std::vector<基础联合节点快照> 目标保护;
                if (信息存在) {
                    const auto s = 读取信息存在引用定义保护(C, 目标保护);
                    if (s == 特征概念规则状态::前提已变化) return {S::前提已变化, {}};
                    if (s == 特征概念规则状态::资源失败) return {S::资源失败, {}};
                    if (s == 特征概念规则状态::读取接口未装配) return {S::依赖未就绪, {}};
                    if (s != 特征概念规则状态::已完成) return {S::类型未支持, {}};
                }
                std::set<新特征准确值> 值组(v->历史不同值.begin(), v->历史不同值.end());
                if (v->当前值) 值组.insert(*v->当前值);
                if (v->标准值) 值组.insert(*v->标准值);
                for (const auto& value : 值组) {
                    const auto s = 信息存在 ? 读取信息存在引用值保护(C, value, 目标保护)
                        : 读取概念引用值保护(C, value, 目标保护);
                    if (s == 特征概念规则状态::前提已变化) return {S::前提已变化, {}};
                    if (s == 特征概念规则状态::资源失败) return {S::资源失败, {}};
                    if (s != 特征概念规则状态::已完成)
                        特征联合更新故障(L"完整特征所保存概念值缺少正式身份");
                }
                if (!目标保护.empty() && !合保护(目标保护)) return {S::前提已变化, {}};
            }
            特征组.emplace(n, *v);
            记录组.emplace(n, *h);
            节点组.insert(n);
            for (const auto& record : *h) 节点组.insert(record.记录节点);
            for (const auto 键 : {实例区间值字段, 实例历史聚合值域字段}) {
                const auto 域组 = 全局基础数据集.查询字段(n, 键);
                if (域组.size() > 1) 特征联合更新故障(L"完整特征实例域基数损坏");
                for (const auto& f : 域组) {
                    const auto* id = std::get_if<稳定编码>(&f.内容);
                    if (!id || !有效(*id)) 特征联合更新故障(L"完整特征实例域引用损坏");
                    节点组.insert(*id);
                    const auto 域 = 全局基础数据集.查询节点组完整结构({*id});
                    if (域.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
                    if (域.状态 != 基础结构操作状态::已完成 || 域.节点组.size() != 1 || !域.节点组[0].快照)
                        特征联合更新故障(L"完整特征实例域材料丢失");
                    if (!合保护({*域.节点组[0].快照})) return {S::前提已变化, {}};
                    for (const auto& d : 域.节点组[0].快照->结构.字段组)
                        if (d.字段节点 == 结构化分量字段) {
                            const auto* id = std::get_if<稳定编码>(&d.内容);
                            if (!id || !有效(*id)) 特征联合更新故障(L"完整特征实例域分量损坏");
                            节点组.insert(*id);
                        }
                }
            }
        }
        if (!有效(类型根) || !特征组.contains(F)) 特征联合更新故障(L"完整特征缺少类型根或根实例");
        // 收集本族schema及直接引用端点，不沿任意业务引用递归出第二所有者。
        const auto 原节点组 = 节点组;
        for (const auto n : 原节点组) {
            const auto x = 全局基础数据集.查询完整节点结构(n);
            if (x.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
            if (x.状态 != 基础结构操作状态::已完成 || !x.结构)
                特征联合更新故障(L"完整特征保护端点结构丢失");
            for (const auto& f : x.结构->字段组) {
                节点组.insert(f.字段节点);
                if (const auto* ref = std::get_if<稳定编码>(&f.内容)) 节点组.insert(*ref);
            }
        }
        const auto 批 = 全局基础数据集.查询节点组完整结构({节点组.begin(), 节点组.end()});
        if (批.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
        if (批.状态 != 基础结构操作状态::已完成 || 批.节点组.size() != 节点组.size())
            特征联合更新故障(L"完整特征联合读取未覆盖保护闭包");
        新特征完整保护信息 out{*顶层, 类型根, {}};
        std::map<稳定编码, const 基础联合节点快照*> 图;
        for (const auto& x : 批.节点组) {
            if (!x.快照) return {S::前提已变化, {}};
            if (x.快照->结构.节点.编码 != x.查询节点 || !图.emplace(x.查询节点, &*x.快照).second)
                特征联合更新故障(L"完整特征联合快照身份损坏");
            if (const auto p = 既有保护.find(x.查询节点);
                p != 既有保护.end() && !联合快照相等(p->second, *x.快照)) return {S::前提已变化, {}};
            out.完整保护组.push_back(*x.快照);
        }
        for (const auto& [n, v] : 特征组) {
            const auto 普通批=普通批组.find(n);
            const auto 当前 = 普通批==普通批组.end() ? 获取特征(n) : 获取特征可抛内部(n,&普通批->second);
            if (当前 != std::optional<新特征信息>{v}) return {S::前提已变化, {}};
            for (const auto& h : 记录组.at(n)) {
                std::optional<新特征准确值> 值;
                std::optional<std::int64_t> 次数;
                std::optional<稳定编码> 所属;
                for (const auto& f : 图.at(h.记录节点)->结构.字段组) {
                    if (f.字段节点 == 历史值记录准确值字段) 值 = 解码准确值(f);
                    if (f.字段节点 == 历史值记录命中次数字段)
                        次数 = std::get<std::int64_t>(std::get<基础值>(f.内容).材料);
                    if (f.字段节点 == 历史值记录所属特征字段) 所属 = std::get<稳定编码>(f.内容);
                }
                if (值 != h.值 || 次数 != h.命中次数 || 所属 != h.所属特征)
                    return {S::前提已变化, {}};
            }
        }
        if (枚举特征保护子树(F) != 子树 || !复核联合快照(out.完整保护组)) return {S::前提已变化, {}};
        return {S::已读取, std::move(out)};
    } catch (const 普通存在引用完整读取前提变化&) {return {S::前提已变化,{}};}
    catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (const std::length_error&) { return {S::资源失败, {}}; }
    catch (...) { 特征联合更新故障(L"完整特征保护读取发生工程结构异常"); }
}

void 新_特征类::核验初建I64特征可回收(
    稳定编码 特征节点, 稳定编码 预期特征概念节点,
    std::int64_t 初始值,
    const std::vector<稳定编码>& 允许外部入向字段关系组) const noexcept {
    try {
        std::lock_guard 锁(新特征互斥);
        if (!结构仍存在() || !有效(特征节点) || !有效(预期特征概念节点)
            || 联合更新占用表.contains(特征节点))
            throw std::runtime_error("initial feature reclaim identity or occupancy invalid");
        const auto 特征 = 获取特征(特征节点);
        const auto 概念 = 特征概念服务_.获取特征概念(预期特征概念节点);
        const 特征概念值域 初始域{std::vector<特征概念I64闭区间>{{初始值, 初始值}}};
        const 新特征准确值 初始准确值{初始值};
        if (!特征 || !概念 || 概念->材料类型 != 特征概念材料物理类型::I64标量
            || 概念->单位 || 特征->特征概念节点 != 预期特征概念节点
            || 特征->上级特征节点 || 特征->实例单位 || 特征->实例区间值
            || 特征->当前值 != 初始准确值 || 特征->标准值 != 初始准确值
            || 特征->历史不同值 != std::vector<新特征准确值>{初始准确值}
            || 特征->历史值命中信息 != std::vector<新特征值命中信息>{{初始准确值, 1}}
            || 特征->实例历史聚合值域 != 初始域)
            throw std::runtime_error("feature is not an unchanged initial I64 instance");

        const auto 记录组 = 读取历史值命中记录(特征节点);
        const auto 聚合域 = 读取唯一节点字段(特征节点, 实例历史聚合值域字段);
        if (!记录组 || 记录组->size() != 1 || !聚合域
            || 记录组->front().所属特征 != 特征节点
            || 记录组->front().值 != 初始准确值 || 记录组->front().命中次数 != 1
            || 读取值域节点(*聚合域, 特征概念材料物理类型::I64标量) != 初始域)
            throw std::runtime_error("initial feature private history/domain invalid");
        const auto 记录 = 记录组->front().记录节点;
        const std::vector<稳定编码> 节点组{特征节点, 记录, *聚合域};
        if (std::set<稳定编码>(节点组.begin(), 节点组.end()).size() != 节点组.size())
            throw std::runtime_error("initial feature private identities alias");
        const auto 完整组 = 全局基础数据集.查询节点组完整结构(节点组);
        if (完整组.状态 != 基础结构操作状态::已完成
            || 完整组.节点组.size() != 节点组.size())
            throw std::runtime_error("initial feature complete structure unavailable");
        std::vector<稳定编码> 自有字段;
        const auto 核对字段 = [&](const 基础联合节点快照& 快照,
            const std::vector<基础节点初始字段>& 预期) {
            if (!快照.入向外部关系组.empty() || !快照.出向外部关系组.empty()
                || 快照.结构.字段组.size() != 预期.size())
                throw std::runtime_error("initial feature has extra fields or relations");
            for (const auto& 项 : 预期) {
                const 基础字段关系* 命中 = nullptr;
                for (const auto& 字段 : 快照.结构.字段组) {
                    if (字段.字段节点 != 项.字段节点) continue;
                    if (命中 || 字段.所属节点 != 快照.结构.节点.编码 || 字段.内容 != 项.内容)
                        throw std::runtime_error("initial feature field content/cardinality changed");
                    命中 = &字段;
                }
                if (!命中) throw std::runtime_error("initial feature required field missing");
                自有字段.push_back(命中->编码);
            }
        };
        const 基础值 初始直接值{基础原始值{初始值}};
        for (const auto& 项 : 完整组.节点组) {
            if (!项.快照) throw std::runtime_error("initial feature private node missing");
            const auto 节点 = 项.快照->结构.节点.编码;
            if (节点 == 特征节点) {
                核对字段(*项.快照, {{节点类型字段, 特征节点类型},
                    {特征概念字段, 预期特征概念节点}, {当前值字段, 初始直接值},
                    {标准值字段, 初始直接值}, {历史值命中记录字段, 记录},
                    {实例历史聚合值域字段, *聚合域}});
            } else if (节点 == 记录) {
                核对字段(*项.快照, {{节点类型字段, 历史值命中记录节点类型},
                    {历史值记录准确值字段, 初始直接值}, {历史值记录所属特征字段, 特征节点},
                    {历史值记录命中次数字段, 基础值{基础原始值{std::int64_t{1}}}}});
            } else if (节点 == *聚合域) {
                核对字段(*项.快照, {{节点类型字段, 值域节点类型},
                    {I64值域字段, 基础值{基础原始值{std::vector<std::int64_t>{初始值, 初始值}}}}});
            } else throw std::runtime_error("initial feature query returned unexpected identity");
        }
        // 上层只能豁免指向F本身的精确持有字段，不能放行私有子材料消费。
        for (const auto 编码 : 允许外部入向字段关系组) {
            const auto 字段 = 全局基础数据集.查询字段关系(编码);
            const auto* 目标 = 字段 ? std::get_if<稳定编码>(&字段->内容) : nullptr;
            if (!目标 || *目标 != 特征节点)
                throw std::runtime_error("initial feature allowed reference targets private material");
        }
        if (全局基础数据集.检查节点结构引用闭包(
                节点组, 自有字段, {}, 允许外部入向字段关系组)
            != 基础结构操作状态::已完成)
            throw std::runtime_error("initial feature private closure is consumed or changed");
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"核验初建I64特征可回收",
            L"初建特征或其私有材料不能完整证明未消费；未执行删除。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"核验初建I64特征可回收",
            L"完整回收预检发生未知工程异常；未执行删除。");
    }
}

struct 新特征清理准备::实现 final {
    const 新_特征类* owner = nullptr;
    std::thread::id 线程 = std::this_thread::get_id();
    std::unique_lock<std::recursive_mutex> 锁{新特征互斥};
    std::vector<稳定编码> 根, 节点;
    std::set<稳定编码> 允许字段;
    std::vector<基础联合节点快照> 预期;
    enum class 阶段 { 未开始, 删除中, 已完成 } 状态 = 阶段::未开始;
    ~实现() {
        if (线程 != std::this_thread::get_id() || 状态 == 阶段::删除中)
            特征联合更新故障(L"特征整组清理凭据跨线程或删除中析构");
    }
};
新特征清理准备::新特征清理准备(std::unique_ptr<实现> p) : 实现_(std::move(p)) {}
新特征清理准备::~新特征清理准备() = default;
新特征清理准备::新特征清理准备(新特征清理准备&& p) noexcept {
    if (p.实现_ && p.实现_->线程 != std::this_thread::get_id())
        特征联合更新故障(L"特征清理凭据跨线程移动");
    实现_ = std::move(p.实现_);
}
新特征清理准备& 新特征清理准备::operator=(新特征清理准备&& p) noexcept {
    if ((p.实现_ && p.实现_->线程 != std::this_thread::get_id())
        || (实现_ && 实现_->线程 != std::this_thread::get_id()))
        特征联合更新故障(L"特征清理凭据跨线程移动赋值");
    if (this != &p) 实现_ = std::move(p.实现_);
    return *this;
}

新特征清理准备结果 新_特征类::准备特征组清理(
    const std::vector<稳定编码>& 根组, const std::vector<稳定编码>& 允许组) noexcept {
    using S = 新特征清理准备状态;
    try {
        auto p = std::make_unique<新特征清理准备::实现>();
        p->owner = this;
        p->根 = 根组;
        std::sort(p->根.begin(), p->根.end());
        p->根.erase(std::unique(p->根.begin(), p->根.end()), p->根.end());
        p->允许字段 = {允许组.begin(), 允许组.end()};
        if (p->根.empty()) {
            if (!p->允许字段.empty()) return {S::入口拒绝, {}};
            return {S::已准备, 新特征清理准备{std::move(p)}};
        }
        std::set<稳定编码> 特征集, 私有集;
        for (const auto 根 : p->根) {
            if (!是特征节点(根)) return {S::入口拒绝, {}};
            for (const auto n : 枚举特征保护子树(根))
                if (!特征集.insert(n).second) return {S::结构不一致, {}};
        }
        for (const auto n : 特征集)
            if (联合更新占用表.contains(n)) return {S::联合更新占用, {}};
        私有集 = 特征集;
        std::set<稳定编码> 待完善实例集;
        for (const auto n : 特征集) {
            const auto f = 获取特征(n);
            const auto h = 读取历史值命中记录(n);
            if (!f || !h) return {S::结构不一致, {}};
            const auto d = 特征概念服务_.获取特征概念(f->特征概念节点);
            if (!d) {
                if (!特征概念服务_.是待完善特征概念节点(f->特征概念节点) || !h->empty())
                    return {S::结构不一致, {}};
                待完善实例集.insert(n);
                continue;
            }
            for (const auto& x : *h) {
                if (!特征集.contains(x.所属特征)) return {S::仍被外部引用, {}};
                私有集.insert(x.记录节点);
            }
            for (const auto key : {实例区间值字段, 实例历史聚合值域字段}) {
                const auto refs = 全局基础数据集.查询字段(n, key);
                if (refs.size() > 1) return {S::结构不一致, {}};
                for (const auto& ref : refs) {
                    const auto* v = std::get_if<稳定编码>(&ref.内容);
                    if (!v || !读取值域节点(*v, d->材料类型) || !私有集.insert(*v).second)
                        return {S::结构不一致, {}};
                    for (const auto& c : 全局基础数据集.查询字段(*v, 结构化分量字段)) {
                        const auto* x = std::get_if<稳定编码>(&c.内容);
                        if (!x || !私有集.insert(*x).second) return {S::结构不一致, {}};
                    }
                }
            }
        }
        p->节点.assign(私有集.begin(), 私有集.end());
        const auto b = 全局基础数据集.查询节点组完整结构(p->节点);
        if (b.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
        if (b.状态 != 基础结构操作状态::已完成 || b.节点组.size() != p->节点.size())
            return {S::结构不一致, {}};
        std::set<稳定编码> 已见允许;
        for (const auto& x : b.节点组) {
            if (!x.快照) return {S::结构不一致, {}};
            const auto& snap = *x.快照;
            if (待完善实例集.contains(x.查询节点) && snap.结构.字段组.size() != 2)
                return {S::结构不一致, {}};
            const auto type = 读取唯一节点字段(x.查询节点, 节点类型字段);
            if (!type) return {S::结构不一致, {}};
            for (const auto& f : snap.结构.字段组) {
                bool known = f.字段节点 == 节点类型字段;
                if (*type == 特征节点类型) {
                    known |= f.字段节点 == 特征概念服务_.存在集合成员保护字段()
                        || f.字段节点 == 特征概念服务_.需求引用保护字段();
                    for (const auto k : {特征概念字段, 实例单位字段, 当前值字段, 历史值字段,
                            标准值字段, 历史值命中记录字段, 归组子特征标记字段,
                            实例区间值字段, 实例历史聚合值域字段}) known |= f.字段节点 == k;
                } else if (*type == 历史值命中记录节点类型) {
                    for (const auto k : {历史值记录准确值字段, 历史值记录命中次数字段,
                            历史值记录所属特征字段}) known |= f.字段节点 == k;
                } else if (*type == 值域节点类型) {
                    for (const auto k : {I64值域字段, 全材料值域字段, 非I64值域字段, 结构化分量字段})
                        known |= f.字段节点 == k;
                } else if (*type == 结构化分量节点类型) {
                    for (const auto k : {分量顺序字段, 分量角色字段, 分量单位字段, 分量I64值域字段})
                        known |= f.字段节点 == k;
                } else return {S::结构不一致, {}};
                if (!known) return {S::结构不一致, {}};
            }
            for (const auto& f : snap.入向字段组) {
                if (私有集.contains(f.所属节点)) continue;
                if (p->允许字段.contains(f.编码)
                    && std::binary_search(p->根.begin(), p->根.end(), x.查询节点)
                    && std::get_if<稳定编码>(&f.内容)
                    && std::get<稳定编码>(f.内容) == x.查询节点) 已见允许.insert(f.编码);
                else return {S::仍被外部引用, {}};
            }
            for (const auto& e : snap.入向外部关系组)
                if (!私有集.contains(e.源节点)) return {S::仍被外部引用, {}};
            for (const auto& e : snap.出向外部关系组)
                if (!私有集.contains(e.目标节点)) return {S::仍被外部引用, {}};
            p->预期.push_back(snap);
        }
        if (已见允许 != p->允许字段) return {S::入口拒绝, {}};
        if (!复核联合快照(p->预期)) return {S::结构不一致, {}};
        return {S::已准备, 新特征清理准备{std::move(p)}};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (...) { return {S::结构不一致, {}}; }
}
void 新_特征类::执行已准备特征组清理(新特征清理准备& 准备) noexcept {
    try {
        auto* p = 准备.实现_.get();
        if (!p || p->owner != this || p->线程 != std::this_thread::get_id()
            || p->状态 != 新特征清理准备::实现::阶段::未开始 || !p->锁.owns_lock())
            特征联合更新故障(L"特征清理凭据不属于同次调用");
        auto 预期 = p->预期;
        for (auto& s : 预期)
            std::erase_if(s.入向字段组, [&](const auto& f) { return p->允许字段.contains(f.编码); });
        if (!预期.empty() && !复核联合快照(预期))
            特征联合更新故障(L"整组特征清理前结构变化或持有字段未解除");
        p->状态 = 新特征清理准备::实现::阶段::删除中;
        for (const auto root : p->根)
            if (!删除特征(root)) 特征联合更新故障(L"整组特征清理期间失败，保留存在清理门");
        for (const auto n : p->节点)
            if (节点仍存在(n)) 特征联合更新故障(L"整组特征清理未删除完整私有结构");
        p->状态 = 新特征清理准备::实现::阶段::已完成;
        p->锁.unlock();
    } catch (...) { 特征联合更新故障(L"整组特征清理工程异常，保留清理门"); }
}

bool 新_特征类::删除特征(稳定编码 特征节点) noexcept {
    try {
        std::lock_guard 锁(新特征互斥);
        // 整棵待删子树在第一次删除前检查，避免递归中途才发现占用。
        for (const auto 节点 : 枚举特征保护子树(特征节点))
            if (联合更新占用表.contains(节点)) return false;
        const auto 特征 = 获取特征(特征节点);
        if (!特征) return false;
        const auto definition = 特征概念服务_.获取特征概念(特征->特征概念节点);
        const bool 待完善 = !definition
            && 特征概念服务_.是待完善特征概念节点(特征->特征概念节点);
        if (!definition && !待完善) return false;
        std::optional<新特征清理准备> 空信息引用清理保护;
        const bool 信息存在引用 = definition && 是信息存在引用形状(*definition);
        if (definition && definition->材料类型 == 特征概念材料物理类型::信息节点引用 && !信息存在引用) {
            // 必须在拆字段前确认未被持有；准备凭据持原F锁到本次清理退出。
            auto 准备 = 准备特征组清理({特征节点}, {});
            if (准备.状态 == 新特征清理准备状态::仍被外部引用
                || 准备.状态 == 新特征清理准备状态::联合更新占用) return false;
            if (准备.状态 != 新特征清理准备状态::已准备 || !准备.准备)
                特征联合更新故障(L"空信息引用实例退出前闭包准备发生工程故障");
            空信息引用清理保护 = std::move(准备.准备);
        }
        if (待完善 || definition->材料类型 == 特征概念材料物理类型::需求节点引用 || 信息存在引用) {
            auto p = 准备特征组清理({特征节点}, {});
            if (p.状态 != 新特征清理准备状态::已准备 || !p.准备) return false;
            auto* plan = p.准备->实现_.get();
            if (!plan) 特征联合更新故障(L"特征退出缺少清理准备");
            std::vector<稳定编码> fields, relations;
            for (const auto& snap : plan->预期) {
                for (const auto& f : snap.结构.字段组) fields.push_back(f.编码);
                for (const auto& e : snap.出向外部关系组) relations.push_back(e.编码);
            }
            std::sort(relations.begin(), relations.end());
            relations.erase(std::unique(relations.begin(), relations.end()), relations.end());
            if (全局基础数据集.原子删除节点结构(plan->节点, fields, relations)
                != 基础结构操作状态::已完成) return false;
            if (!待完善 && !特征概念服务_.减少当前实例引用(特征->特征概念节点))
                特征联合更新故障(L"特征已退出但概念引用减少失败");
            plan->状态 = 新特征清理准备::实现::阶段::已完成;
            return true;
        }

        std::vector<稳定编码> 子特征组;
        for (const auto& 关系 : 全局基础数据集.查询源关系(
            特征节点, 基础外部关系类型::父子)) {
            if (!是特征节点(关系.目标节点)) return false;
            子特征组.push_back(关系.目标节点);
        }
        std::sort(子特征组.begin(), 子特征组.end());
        子特征组.erase(std::unique(子特征组.begin(), 子特征组.end()),
            子特征组.end());
        for (const auto 子特征 : 子特征组) {
            if (!删除特征(子特征)) return false;
        }

        const auto 父关系组 = 全局基础数据集.查询目标关系(
            特征节点, 基础外部关系类型::父子);
        if (父关系组.size() > 1) return false;
        if (!父关系组.empty()
            && !全局基础数据集.删除关系(父关系组.front().编码)) {
            return false;
        }

        const auto 命中记录组 = 读取历史值命中记录(特征节点);
        if (!命中记录组) return false;
        for (const auto& 记录 : *命中记录组) {
            if (记录.所属特征 == 特征节点) 删除历史值命中记录(记录);
            else if (!全局基础数据集.删除字段(记录.持有字段关系)) return false;
        }

        const auto 区间引用组 = 全局基础数据集.查询字段(
            特征节点, 实例区间值字段);
        if (区间引用组.size() > 1) return false;
        if (!区间引用组.empty()) {
            const auto* 值域节点 =
                std::get_if<稳定编码>(&区间引用组.front().内容);
            if (!值域节点
                || !全局基础数据集.删除字段(区间引用组.front().编码)) {
                return false;
            }
            删除值域节点(*值域节点);
        }

        const auto 聚合引用组 = 全局基础数据集.查询字段(
            特征节点, 实例历史聚合值域字段);
        if (聚合引用组.size() > 1) return false;
        if (!聚合引用组.empty()) {
            const auto* 值域节点 =
                std::get_if<稳定编码>(&聚合引用组.front().内容);
            if (!值域节点
                || !全局基础数据集.删除字段(聚合引用组.front().编码)) {
                return false;
            }
            删除值域节点(*值域节点);
        }

        const auto 概念字段组 = 全局基础数据集.查询字段(
            特征节点, 特征概念字段);
        if (概念字段组.size() != 1) return false;
        const auto* 概念节点 =
            std::get_if<稳定编码>(&概念字段组.front().内容);
        if (!概念节点) return false;

        const std::array 普通字段组{
            节点类型字段, 特征概念字段, 实例单位字段,
            当前值字段, 历史值字段, 标准值字段,
            历史值命中记录字段, 归组子特征标记字段};
        for (const auto 字段 : 普通字段组) {
            for (const auto& 关系 : 全局基础数据集.查询字段(
                特征节点, 字段)) {
                if (!全局基础数据集.删除字段(关系.编码)) return false;
            }
        }
        for (const auto& ref : 全局基础数据集.查询字段(特征节点,
                特征概念服务_.存在集合成员保护字段()))
            if (!全局基础数据集.删除字段(ref.编码)) return false;
        if (!特征概念服务_.减少当前实例引用(*概念节点)) return false;
        return 全局基础数据集.删除节点(特征节点);
    } catch (...) {
        return false;
    }
}

bool 新_特征类::是特征节点(稳定编码 节点) const noexcept {
    try {
        std::lock_guard 锁(新特征互斥);
        if (!结构仍存在() || !节点仍存在(节点)) return false;
        const auto 类型 = 读取唯一节点字段(节点, 节点类型字段);
        return 类型 && *类型 == 特征节点类型;
    } catch (...) {
        return false;
    }
}

新特征比较结果 新_特征类::比较特征值(
    稳定编码 特征节点,
    const 新特征准确值& 左值,
    const 新特征准确值& 右值) const noexcept {
    新特征比较结果 结果;
    try {
        std::lock_guard 锁(新特征互斥);
        if (!结构仍存在() || !有效(特征节点)) return 结果;
        const auto 特征 = 获取特征(特征节点);
        if (!特征) {
            结果.状态 = 节点仍存在(特征节点)
                ? 新特征比较状态::结构不一致
                : 新特征比较状态::特征不存在;
            return 结果;
        }
        return 按概念比较特征值(
            特征->特征概念节点, 左值, 右值);
    } catch (...) {
        结果.状态 = 新特征比较状态::资源失败;
        return 结果;
    }
}

新特征比较结果 新_特征类::按概念比较特征值(
    稳定编码 特征概念节点,
    const 新特征准确值& 左值,
    const 新特征准确值& 右值) const noexcept {
    新特征比较结果 结果;
    try {
        std::lock_guard 锁(新特征互斥);
        if (!结构仍存在() || !有效(特征概念节点)) return 结果;
        const auto 概念 = 特征概念服务_.获取特征概念(特征概念节点);
        if (!概念) {
            结果.状态 = 新特征比较状态::概念不存在;
            return 结果;
        }
        if (概念->材料类型 == 特征概念材料物理类型::信息节点引用) {
            std::vector<基础联合节点快照> 保护;
            for (const auto* 值 : {&左值, &右值}) {
                const auto s = 是信息存在引用形状(*概念)
                    ? 读取信息存在引用值保护(*概念, *值, 保护)
                    : 读取概念引用值保护(*概念, *值, 保护);
                if (s != 特征概念规则状态::已完成) {
                    结果.状态 = s == 特征概念规则状态::前提已变化 ? 新特征比较状态::前提已变化
                        : s == 特征概念规则状态::资源失败 ? 新特征比较状态::资源失败
                        : s == 特征概念规则状态::读取接口未装配 ? 新特征比较状态::入口拒绝
                        : s == 特征概念规则状态::规则不支持 ? 新特征比较状态::规则不支持
                        : 新特征比较状态::材料类型不相容;
                    return 结果;
                }
            }
            if (是信息存在引用形状(*概念) && !复核联合快照(保护)) {
                结果.状态 = 新特征比较状态::前提已变化; return 结果;
            }
            const auto r = 特征概念服务_.执行比较规则(概念->材料类型, 概念->比较规则,
                左值, 右值, 特征值服务_);
            if (r.状态 != 特征概念规则状态::已完成 || !r.相等)
                特征联合更新故障(L"合法概念引用身份精确比较未完成");
            结果.状态 = 新特征比较状态::已完成; 结果.材料 = 新特征比较材料::双准确值;
            结果.数值类型 = 新特征比较数值类型::精确判等; 结果.比较值 = *r.相等 ? 10000 : 0;
            结果.抽象概念关系 = 单特征概念关系::同一; 结果.抽象共同上位 = 特征概念节点;
            return 结果;
        }
        if (概念->材料类型 == 特征概念材料物理类型::存在节点引用
            || 概念->材料类型 == 特征概念材料物理类型::需求节点引用) {
            特征概念规则状态 status = 特征概念规则状态::已完成;
            if (!准确值与概念相容(
                    *概念, 左值, 特征值服务_, 存在引用读取接口_, 需求引用读取接口_, &status)
                || !准确值与概念相容(
                    *概念, 右值, 特征值服务_, 存在引用读取接口_, 需求引用读取接口_, &status)) {
                结果.状态 = status == 特征概念规则状态::资源失败 ? 新特征比较状态::资源失败
                    : status == 特征概念规则状态::前提已变化 ? 新特征比较状态::前提已变化
                    : status == 特征概念规则状态::读取接口未装配 ? 新特征比较状态::入口拒绝
                    : 新特征比较状态::材料类型不相容;
                return 结果;
            }
            const auto* 左节点 = std::get_if<稳定编码>(&左值);
            const auto* 右节点 = std::get_if<稳定编码>(&右值);
            if (!左节点 || !右节点) {
                结果.状态 = 新特征比较状态::材料类型不相容;
                return 结果;
            }
            结果.材料 = 新特征比较材料::双准确值;
            结果.数值类型 = 概念->材料类型 == 特征概念材料物理类型::需求节点引用
                ? 新特征比较数值类型::精确判等 : 新特征比较数值类型::相似度;
            结果.比较值 = *左节点 == *右节点 ? 10000 : 0;
            结果.抽象概念关系 = 单特征概念关系::同一;
            结果.抽象共同上位 = 特征概念节点;
            结果.状态 = 新特征比较状态::已完成;
            return 结果;
        }
        if (!准确值材料类型相容(
            概念->材料类型, 左值, 特征值服务_)
            || !准确值材料类型相容(
                概念->材料类型, 右值, 特征值服务_)) {
            结果.状态 = 新特征比较状态::材料类型不相容;
            return 结果;
        }
        const auto 概念定位 = 特征概念服务_.比较单特征概念(
            特征概念节点, 特征概念节点);
        if (概念定位.状态 != 特征概念规则状态::已完成
            || !概念定位.特征类型根) {
            结果.状态 = 映射概念规则状态(概念定位.状态);
            return 结果;
        }
        return 比较双准确值(
            特征概念节点, *概念定位.特征类型根,
            左值, 右值, 特征值服务_, 特征概念服务_);
    } catch (const std::bad_alloc&) {
        结果.状态 = 新特征比较状态::资源失败;
        return 结果;
    } catch (const std::length_error&) {
        结果.状态 = 新特征比较状态::资源失败;
        return 结果;
    } catch (...) { 特征联合更新故障(L"特征准确值比较发生工程异常"); }
}

新特征比较结果 新_特征类::比较特征(
    稳定编码 左特征节点,
    稳定编码 右特征节点) const noexcept {
    新特征比较结果 结果;
    try {
        std::lock_guard 锁(新特征互斥);
        if (!结构仍存在() || !有效(左特征节点) || !有效(右特征节点)) {
            return 结果;
        }
        const auto 左特征 = 获取特征(左特征节点);
        const auto 右特征 = 获取特征(右特征节点);
        if (!左特征 || !右特征) {
            const bool 左存在 = 节点仍存在(左特征节点);
            const bool 右存在 = 节点仍存在(右特征节点);
            结果.状态 = 左存在 && 右存在
                ? 新特征比较状态::结构不一致
                : 新特征比较状态::特征不存在;
            return 结果;
        }
        const auto 左概念 = 特征概念服务_.获取特征概念(
            左特征->特征概念节点);
        const auto 右概念 = 特征概念服务_.获取特征概念(
            右特征->特征概念节点);
        if (!左概念 || !右概念) {
            结果.状态 = 新特征比较状态::概念不存在;
            return 结果;
        }
        const auto 概念关系 = 特征概念服务_.比较单特征概念(
            左特征->特征概念节点, 右特征->特征概念节点);
        if (概念关系.状态 != 特征概念规则状态::已完成
            || !概念关系.关系) {
            结果.状态 = 映射概念规则状态(概念关系.状态);
            return 结果;
        }
        if (*概念关系.关系 == 单特征概念关系::无可比关系
            || !概念关系.特征类型根 || !概念关系.最近共同上位) {
            结果.状态 = 新特征比较状态::概念不相容;
            return 结果;
        }
        if (左概念->材料类型 != 右概念->材料类型) {
            结果.状态 = 新特征比较状态::材料类型不相容;
            return 结果;
        }
        if (左特征->实例单位 != 右特征->实例单位
            || 左概念->单位 != 右概念->单位) {
            结果.状态 = 新特征比较状态::单位不相容;
            return 结果;
        }

        const bool 左存在引用 = 左概念->材料类型 == 特征概念材料物理类型::存在节点引用
            || 左概念->材料类型 == 特征概念材料物理类型::需求节点引用
            || 左概念->材料类型 == 特征概念材料物理类型::信息节点引用;
        if (左存在引用) {
            if (左特征->当前值 && 右特征->当前值) {
                return 按概念比较特征值(
                    *概念关系.最近共同上位,
                    *左特征->当前值, *右特征->当前值);
            }
            结果.材料 = 新特征比较材料::仅特征概念;
            结果.抽象概念关系 = 概念关系.关系;
            结果.抽象共同上位 = 概念关系.最近共同上位;
            结果.状态 = 新特征比较状态::已完成;
            return 结果;
        }

        if (左特征->当前值 && 右特征->当前值) {
            结果 = 比较双准确值(
                *概念关系.最近共同上位, *概念关系.特征类型根,
                *左特征->当前值, *右特征->当前值,
                特征值服务_, 特征概念服务_);
            return 结果;
        }
        if (左特征->当前值 && 右特征->实例历史聚合值域) {
            结果.材料 = 新特征比较材料::左准确值与右历史域;
            if ((左概念->比较规则 == 特征概念比较规则::需求集合身份判等 || 左概念->比较规则 == 特征概念比较规则::存在集合身份判等 || 左概念->比较规则 == 特征概念比较规则::消息集合身份判等 || 左概念->比较规则 == 特征概念比较规则::概念集合身份判等)) {
                const auto* n = std::get_if<稳定编码>(&*左特征->当前值);
                if (!n) { 结果.状态 = 新特征比较状态::材料类型不相容; return 结果; }
                const auto r = 特征概念服务_.比较值域(*概念关系.特征类型根,
                    *右特征->实例历史聚合值域, std::vector<稳定编码>{*n});
                结果.状态 = 映射概念规则状态(r.状态);
                if (r.状态 == 特征概念规则状态::已完成)
                    结果.准确值命中值域 = r.关系 == 特征概念值域关系::相等 || r.关系 == 特征概念值域关系::左包含右;
                return 结果;
            }
            结果.准确值命中值域 = 准确值命中值域(
                右概念->材料类型, *右特征->实例历史聚合值域,
                *左特征->当前值, 特征值服务_);
            结果.状态 = 新特征比较状态::已完成;
            return 结果;
        }
        if (左特征->实例历史聚合值域 && 右特征->当前值) {
            结果.材料 = 新特征比较材料::左历史域与右准确值;
            if ((左概念->比较规则 == 特征概念比较规则::需求集合身份判等 || 左概念->比较规则 == 特征概念比较规则::存在集合身份判等 || 左概念->比较规则 == 特征概念比较规则::消息集合身份判等 || 左概念->比较规则 == 特征概念比较规则::概念集合身份判等)) {
                const auto* n = std::get_if<稳定编码>(&*右特征->当前值);
                if (!n) { 结果.状态 = 新特征比较状态::材料类型不相容; return 结果; }
                const auto r = 特征概念服务_.比较值域(*概念关系.特征类型根,
                    *左特征->实例历史聚合值域, std::vector<稳定编码>{*n});
                结果.状态 = 映射概念规则状态(r.状态);
                if (r.状态 == 特征概念规则状态::已完成)
                    结果.准确值命中值域 = r.关系 == 特征概念值域关系::相等 || r.关系 == 特征概念值域关系::左包含右;
                return 结果;
            }
            结果.准确值命中值域 = 准确值命中值域(
                左概念->材料类型, *左特征->实例历史聚合值域,
                *右特征->当前值, 特征值服务_);
            结果.状态 = 新特征比较状态::已完成;
            return 结果;
        }
        if (左特征->实例历史聚合值域
            && 右特征->实例历史聚合值域) {
            结果.材料 = 新特征比较材料::双历史聚合值域;
            const auto 值域结果 = 特征概念服务_.比较值域(
                比较类型根(特征概念服务_, 左特征->特征概念节点),
                *左特征->实例历史聚合值域,
                *右特征->实例历史聚合值域);
            结果.状态 = 映射概念规则状态(值域结果.状态);
            结果.值域关系 = 值域结果.关系;
            return 结果;
        }

        结果.材料 = 新特征比较材料::仅特征概念;
        结果.数值类型 = 新特征比较数值类型::相似度;
        结果.比较值 = -1;
        结果.状态 = 新特征比较状态::已完成;
        return 结果;
    } catch (...) {
        结果.状态 = 新特征比较状态::资源失败;
        return 结果;
    }
}

特征任务集合条件比较结果 新_特征类::比较任务集合条件(
    稳定编码 特征类型概念节点,
    const 新特征准确值& 当前值,
    const 特征概念任务集合值域& 目标) const noexcept {
    特征任务集合条件比较结果 结果;
    try {
        if (!有效(特征类型概念节点)) return 结果;
        const auto 关系 = 特征概念服务_.比较单特征概念(
            特征类型概念节点, 特征类型概念节点);
        if (关系.状态 != 特征概念规则状态::已完成) {
            结果.状态 = 关系.状态;
            return 结果;
        }
        if (关系.特征类型根 != 特征类型概念节点) return 结果;
        const auto 类型 = 特征概念服务_.获取特征概念(特征类型概念节点);
        if (!类型 || 类型->节点 != 特征类型概念节点) {
            结果.状态 = 特征概念规则状态::内部不一致;
            return 结果;
        }
        if (类型->材料类型 != 特征概念材料物理类型::U64数组
            || 类型->比较规则 != 特征概念比较规则::服务任务集合身份判等
            || 类型->单位) {
            结果.状态 = 特征概念规则状态::材料类型不相容;
            return 结果;
        }
        return 特征概念服务_.比较任务集合值域(当前值, 目标, 特征值服务_);
    } catch (const std::bad_alloc&) {
        结果.状态 = 特征概念规则状态::资源失败;
    } catch (...) {
        结果.状态 = 特征概念规则状态::内部不一致;
    }
    return 结果;
}

新特征比较结果 新_特征类::计算任务集合新增数(
    稳定编码 特征类型根,
    const 新特征准确值& 前, const 新特征准确值& 后) const noexcept {
    新特征比较结果 结果;
    try {
        const auto 先天 = 特征概念服务_.获取先天特征概念();
        if (!先天) { 结果.状态 = 新特征比较状态::概念不存在; return 结果; }
        if (特征类型根 != 先天->服务任务集合) {
            结果.状态 = 新特征比较状态::概念不相容; return 结果;
        }
        const auto 类型 = 特征概念服务_.获取特征概念(特征类型根);
        if (!类型) { 结果.状态 = 新特征比较状态::概念不存在; return 结果; }
        if (类型->材料类型 != 特征概念材料物理类型::U64数组
            || 类型->比较规则 != 特征概念比较规则::服务任务集合身份判等
            || 类型->单位) {
            结果.状态 = 新特征比较状态::结构不一致; return 结果;
        }
        const auto* 前引用 = std::get_if<稳定编码>(&前);
        const auto* 后引用 = std::get_if<稳定编码>(&后);
        if (!前引用 || !后引用) {
            结果.状态 = 新特征比较状态::材料类型不相容; return 结果;
        }
        if (!有效(*前引用) || !有效(*后引用)) {
            结果.状态 = 新特征比较状态::结构不一致; return 结果;
        }
        const auto 前材料 = 特征值服务_.获取特征值(*前引用);
        const auto 后材料 = 特征值服务_.获取特征值(*后引用);
        if (!前材料 || !后材料) {
            结果.状态 = 新特征比较状态::值不存在; return 结果;
        }
        const auto* 前组 = std::get_if<std::vector<std::uint64_t>>(&前材料->材料);
        const auto* 后组 = std::get_if<std::vector<std::uint64_t>>(&后材料->材料);
        if (前材料->物理类型 != 材料物理类型::U64数组
            || 后材料->物理类型 != 材料物理类型::U64数组 || !前组 || !后组) {
            结果.状态 = 新特征比较状态::材料类型不相容; return 结果;
        }
        auto 前成员 = *前组;
        auto 后成员 = *后组;
        const auto 规范 = [](auto& 成员) {
            std::sort(成员.begin(), 成员.end());
            if (!成员.empty() && 成员.front() == 0) return false;
            成员.erase(std::unique(成员.begin(), 成员.end()), 成员.end());
            return true;
        };
        if (!规范(前成员) || !规范(后成员)) {
            结果.状态 = 新特征比较状态::结构不一致; return 结果;
        }
        std::int64_t 数量 = 0;
        auto 前位置 = 前成员.begin();
        for (const auto 成员 : 后成员) {
            while (前位置 != 前成员.end() && *前位置 < 成员) ++前位置;
            if (前位置 != 前成员.end() && *前位置 == 成员) continue;
            if (数量 == (std::numeric_limits<std::int64_t>::max)()) {
                结果.状态 = 新特征比较状态::结构不一致; return 结果;
            }
            ++数量;
        }
        结果.状态 = 新特征比较状态::已完成;
        结果.材料 = 新特征比较材料::双准确值;
        结果.数值类型 = 新特征比较数值类型::有向差值;
        结果.比较值 = 数量;
    } catch (const std::bad_alloc&) { 结果.状态 = 新特征比较状态::资源失败; }
    catch (...) { 结果.状态 = 新特征比较状态::结构不一致; }
    return 结果;
}

新特征值域关系比较结果 新_特征类::比较特征值域(
    const 新特征值域比较输入& 左,
    const 新特征值域比较输入& 右) const noexcept {
    新特征值域关系比较结果 结果;
    try {
        const auto 材料已提供 = [](const 新特征值域比较输入& 输入) {
            if (!有效(输入.特征类型概念节点)
                || 输入.材料.valueless_by_exception()
                || std::holds_alternative<std::monostate>(输入.材料)) return false;
            const auto* 引用 = std::get_if<新特征概念值域比较材料>(&输入.材料);
            return !引用 || 有效(引用->概念节点);
        };
        if (!材料已提供(左) || !材料已提供(右)) return 结果;

        // 只使用概念服务的公开副本；这里不访问实例特征，不持实例锁。
        std::optional<同类型特征概念上下文> 上下文;
        结果.状态 = 读取同类型特征概念(
            左.特征类型概念节点, 右.特征类型概念节点, 特征概念服务_, 上下文);
        if (结果.状态 != 新特征比较状态::已完成) return 结果;

        const auto 根定义 = 特征概念服务_.获取特征概念(上下文->特征类型根);
        if (!根定义) {
            结果.状态 = 新特征比较状态::概念不存在;
            return 结果;
        }
        if (根定义->材料类型 == 特征概念材料物理类型::信息节点引用) {
            结果.状态 = 新特征比较状态::规则不支持;
            return 结果;
        }
        if (根定义->材料类型 != 上下文->左.材料类型) {
            结果.状态 = 新特征比较状态::材料类型不相容;
            return 结果;
        }
        if (左.单位 != 上下文->左.单位 || 右.单位 != 上下文->右.单位
            || 根定义->单位 != 上下文->左.单位) {
            结果.状态 = 新特征比较状态::单位不相容;
            return 结果;
        }
        if (根定义->比较规则 != 上下文->左.比较规则) {
            结果.状态 = 新特征比较状态::结构不一致;
            return 结果;
        }

        const auto 解析值域 = [&](const 新特征值域比较输入& 输入,
                                  特征概念值域& 值域) -> 新特征比较状态 {
            if (const auto* 引用 = std::get_if<新特征概念值域比较材料>(&输入.材料)) {
                std::optional<同类型特征概念上下文> 域上下文;
                const auto 状态 = 读取同类型特征概念(
                    输入.特征类型概念节点, 引用->概念节点, 特征概念服务_, 域上下文);
                if (状态 != 新特征比较状态::已完成) return 状态;
                if (域上下文->特征类型根 != 上下文->特征类型根
                    || 域上下文->右.比较规则 != 根定义->比较规则)
                    return 新特征比较状态::结构不一致;
                if (域上下文->右.材料类型 != 根定义->材料类型)
                    return 新特征比较状态::材料类型不相容;
                if (域上下文->右.单位 != 输入.单位)
                    return 新特征比较状态::单位不相容;
                值域 = std::move(域上下文->右.值域);
                return 新特征比较状态::已完成;
            }
            if (const auto* 区间 = std::get_if<新特征直接值域比较材料>(&输入.材料)) {
                值域 = 区间->值域;
                return 新特征比较状态::已完成;
            }
            if (const auto* 准确 = std::get_if<新特征准确值比较材料>(&输入.材料)) {
                if (根定义->材料类型 == 特征概念材料物理类型::存在节点引用)
                    return 新特征比较状态::规则不支持;
                if (根定义->材料类型 == 特征概念材料物理类型::需求节点引用) {
                    特征概念规则状态 status = 特征概念规则状态::已完成;
                    if (!准确值与概念相容(*根定义, 准确->值, 特征值服务_,
                        存在引用读取接口_, 需求引用读取接口_, &status))
                        return status == 特征概念规则状态::资源失败 ? 新特征比较状态::资源失败
                            : status == 特征概念规则状态::前提已变化 ? 新特征比较状态::前提已变化
                            : status == 特征概念规则状态::读取接口未装配 ? 新特征比较状态::入口拒绝
                            : 新特征比较状态::材料类型不相容;
                    值域 = std::vector<稳定编码>{std::get<稳定编码>(准确->值)};
                    return 新特征比较状态::已完成;
                }
                if (!准确值材料类型相容(根定义->材料类型, 准确->值, 特征值服务_))
                    return 新特征比较状态::材料类型不相容;
                if (const auto* 数值 = std::get_if<std::int64_t>(&准确->值)) {
                    值域 = std::vector<特征概念I64闭区间>{{*数值, *数值}};
                    return 新特征比较状态::已完成;
                }
                const auto 编码 = std::get<稳定编码>(准确->值);
                // 同一个数组类型允许节点枚举域与结构化域，准确值表示随比较目标选择。
                const auto& 对侧 = &输入 == &左 ? 右 : 左;
                特征概念值域 对侧域 = 根定义->值域;
                if (const auto* 引用 = std::get_if<新特征概念值域比较材料>(&对侧.材料)) {
                    const auto 对侧概念 = 特征概念服务_.获取特征概念(引用->概念节点);
                    if (!对侧概念) return 新特征比较状态::概念不存在;
                    对侧域 = 对侧概念->值域;
                } else if (const auto* 直接 = std::get_if<新特征直接值域比较材料>(&对侧.材料)) 对侧域 = 直接->值域;
                if (const auto* 结构 = std::get_if<特征概念结构化I64值域>(&对侧域)) {
                    const auto 材料 = 特征值服务_.获取特征值(编码);
                    const auto* 数组 = 材料 ? std::get_if<std::vector<std::int64_t>>(&材料->材料) : nullptr;
                    if (!数组 || 数组->size() != 结构->分量.size()) return 新特征比较状态::材料类型不相容;
                    auto 单点 = *结构;
                    for (std::size_t 序号 = 0; 序号 < 数组->size(); ++序号)
                        单点.分量[序号].值域 = {{(*数组)[序号], (*数组)[序号]}};
                    值域 = std::move(单点);
                } else 值域 = std::vector<稳定编码>{编码};
                return 新特征比较状态::已完成;
            }
            if (根定义->材料类型 != 特征概念材料物理类型::I64标量)
                return 新特征比较状态::材料类型不相容;
            if (const auto* 准确 = std::get_if<新特征准确I64比较材料>(&输入.材料)) {
                值域 = std::vector<特征概念I64闭区间>{{准确->值, 准确->值}};
                return 新特征比较状态::已完成;
            }
            if (const auto* 区间 = std::get_if<新特征直接I64值域比较材料>(&输入.材料)) {
                if (区间->值域.下界 > 区间->值域.上界) return 新特征比较状态::入口拒绝;
                值域 = std::vector<特征概念I64闭区间>{区间->值域};
                return 新特征比较状态::已完成;
            }
            return 新特征比较状态::入口拒绝;
        };
        特征概念值域 左值域, 右值域;
        结果.状态 = 解析值域(左, 左值域);
        if (结果.状态 != 新特征比较状态::已完成) return 结果;
        结果.状态 = 解析值域(右, 右值域);
        if (结果.状态 != 新特征比较状态::已完成) return 结果;
        if (const auto* 集合约束 = std::get_if<特征概念任务集合值域>(&右值域)) {
            if (const auto* 准确 = std::get_if<新特征准确值比较材料>(&左.材料)) {
                const auto 集合比较 = 比较任务集合条件(上下文->特征类型根, 准确->值, *集合约束);
                结果.状态 = 映射概念规则状态(集合比较.状态);
                if (结果.状态 == 新特征比较状态::已完成 && 集合比较.比较值)
                    结果.关系编码 = static_cast<std::int64_t>(*集合比较.比较值 == 1
                        ? 特征概念值域关系::右包含左 : 特征概念值域关系::分离);
                return 结果;
            }
        }
        if (const auto* 约束 = std::get_if<特征概念存在集合值域>(&右值域)) {
            if (const auto* 准确 = std::get_if<新特征准确值比较材料>(&左.材料)) {
                const auto 比较 = 特征概念服务_.比较存在集合值域(
                    上下文->特征类型根, 准确->值, *约束, 特征值服务_);
                结果.状态 = 映射概念规则状态(比较.状态);
                if (结果.状态 == 新特征比较状态::已完成)
                    结果.关系编码 = static_cast<std::int64_t>(比较.满足 == 1
                        ? 特征概念值域关系::右包含左 : 特征概念值域关系::分离);
                return 结果;
            }
        }
        if (const auto* 约束 = std::get_if<特征概念需求集合值域>(&右值域)) {
            if (const auto* 准确 = std::get_if<新特征准确值比较材料>(&左.材料)) {
                const auto 比较 = 特征概念服务_.比较需求集合值域(
                    上下文->特征类型根, 准确->值, *约束, 特征值服务_);
                结果.状态 = 映射概念规则状态(比较.状态);
                if (结果.状态 == 新特征比较状态::已完成)
                    结果.关系编码 = static_cast<std::int64_t>(比较.满足 == 1
                        ? 特征概念值域关系::右包含左 : 特征概念值域关系::分离);
                return 结果;
            }
        }
        const auto 值域结果 = 特征概念服务_.比较值域(
            上下文->特征类型根, 左值域, 右值域);
        结果.状态 = 映射概念规则状态(值域结果.状态);
        if (结果.状态 != 新特征比较状态::已完成) return 结果;
        if (值域结果.关系) {
            switch (*值域结果.关系) {
            case 特征概念值域关系::相等:
            case 特征概念值域关系::左包含右:
            case 特征概念值域关系::右包含左:
            case 特征概念值域关系::相交:
            case 特征概念值域关系::分离:
                结果.关系编码 = static_cast<std::int64_t>(*值域结果.关系);
                return 结果;
            }
        }
        结果.状态 = 新特征比较状态::结构不一致;
        return 结果;
    } catch (...) {
        结果.状态 = 新特征比较状态::资源失败;
        结果.关系编码.reset();
        return 结果;
    }
}

新特征概念值域关系结果 新_特征类::比较特征概念值域关系(
    稳定编码 左概念节点,
    稳定编码 右概念节点) const noexcept {
    新特征概念值域关系结果 结果;
    try {
        if (!有效(左概念节点) || !有效(右概念节点)) return 结果;
        const auto 左 = 特征概念服务_.获取特征概念(左概念节点);
        const auto 右 = 特征概念服务_.获取特征概念(右概念节点);
        if (!左 || !右) {
            结果.状态 = 新特征比较状态::概念不存在;
            return 结果;
        }
        const auto 比较 = 比较特征值域(
            {左概念节点, 左->单位, 新特征概念值域比较材料{左概念节点}},
            {右概念节点, 右->单位, 新特征概念值域比较材料{右概念节点}});
        结果.状态 = 比较.状态;
        if (结果.状态 != 新特征比较状态::已完成) return 结果;
        if (!比较.关系编码) {
            结果.状态 = 新特征比较状态::结构不一致;
            return 结果;
        }
        switch (*比较.关系编码) {
        case 1: 结果.关系 = 特征概念值域关系::相等; break;
        case 2: 结果.关系 = 特征概念值域关系::左包含右; break;
        case 3: 结果.关系 = 特征概念值域关系::右包含左; break;
        case 4: 结果.关系 = 特征概念值域关系::相交; break;
        case 5: 结果.关系 = 特征概念值域关系::分离; break;
        default: 结果.状态 = 新特征比较状态::结构不一致; break;
        }
        return 结果;
    } catch (...) {
        结果.状态 = 新特征比较状态::资源失败;
        结果.关系.reset();
        return 结果;
    }
}

新特征概念相似度结果 新_特征类::计算特征概念值域重叠度(
    稳定编码 左概念节点,
    稳定编码 右概念节点) const noexcept {
    新特征概念相似度结果 结果;
    try {
        std::lock_guard 锁(新特征互斥);
        std::optional<同类型特征概念上下文> 上下文;
        结果.状态 = 读取同类型特征概念(
            左概念节点, 右概念节点, 特征概念服务_, 上下文);
        if (结果.状态 != 新特征比较状态::已完成) return 结果;
        const auto 值域关系 = 特征概念服务_.比较值域(
            上下文->特征类型根, 上下文->左.值域, 上下文->右.值域);
        if (值域关系.状态 != 特征概念规则状态::已完成
            || !值域关系.关系) {
            结果.状态 = 映射概念规则状态(值域关系.状态);
            return 结果;
        }
        if ((上下文->左.比较规则 == 特征概念比较规则::需求集合身份判等 || 上下文->左.比较规则 == 特征概念比较规则::存在集合身份判等 || 上下文->左.比较规则 == 特征概念比较规则::消息集合身份判等 || 上下文->左.比较规则 == 特征概念比较规则::概念集合身份判等)) {
            const auto* a = std::get_if<std::vector<稳定编码>>(&上下文->左.值域);
            const auto* b = std::get_if<std::vector<稳定编码>>(&上下文->右.值域);
            if (!a || !b) { 结果.状态 = 新特征比较状态::规则不支持; return 结果; }
            const auto 相等 = [&](稳定编码 x, 稳定编码 y) {
                const auto r = 特征概念服务_.比较值域(上下文->特征类型根,
                    std::vector<稳定编码>{x}, std::vector<稳定编码>{y});
                if (r.状态 != 特征概念规则状态::已完成) 特征联合更新故障(L"需求快照重叠度比较失败");
                return r.关系 == 特征概念值域关系::相等;
            };
            const auto 唯一 = [&](const auto& 输入) {
                std::vector<稳定编码> v;
                for (const auto n : 输入) if (std::none_of(v.begin(), v.end(), [&](auto x) { return 相等(x, n); }))
                    v.push_back(n);
                return v;
            };
            const auto 左 = 唯一(*a), 右 = 唯一(*b);
            const auto 交 = std::count_if(左.begin(), 左.end(), [&](auto n) {
                return std::any_of(右.begin(), 右.end(), [&](auto x) { return 相等(n, x); });
            });
            const auto 并 = 左.size() + 右.size() - 交;
            结果.相似度 = 并 == 0 ? 10000
                : static_cast<std::int64_t>(static_cast<long double>(交) / 并 * 10000.0L + 0.5L);
        } else 结果.相似度 = 计算值域重叠度(上下文->左.值域, 上下文->右.值域);
        if (!结果.相似度) 结果.状态 = 新特征比较状态::规则不支持;
        return 结果;
    } catch (...) {
        结果.状态 = 新特征比较状态::资源失败;
        结果.相似度.reset();
        return 结果;
    }
}

新特征概念相似度结果 新_特征类::计算特征概念材料接近度(
    稳定编码 左概念节点,
    稳定编码 右概念节点) const noexcept {
    新特征概念相似度结果 结果;
    try {
        std::lock_guard 锁(新特征互斥);
        std::optional<同类型特征概念上下文> 上下文;
        结果.状态 = 读取同类型特征概念(
            左概念节点, 右概念节点, 特征概念服务_, 上下文);
        if (结果.状态 != 新特征比较状态::已完成) return 结果;
        if (上下文->左.值域 == 上下文->右.值域) {
            结果.相似度 = 10000;
            return 结果;
        }

        if (const auto* 左I64 =
            std::get_if<std::vector<特征概念I64闭区间>>(&上下文->左.值域)) {
            const auto* 右I64 =
                std::get_if<std::vector<特征概念I64闭区间>>(&上下文->右.值域);
            const auto 左代表 = 取得I64值域代表值(*左I64);
            const auto 右代表 = 右I64 ? 取得I64值域代表值(*右I64) : std::nullopt;
            if (!左代表 || !右代表) {
                结果.状态 = 新特征比较状态::结构不一致;
                return 结果;
            }
            结果.相似度 = 计算单维相对相似度(*左代表, *右代表);
            return 结果;
        }

        if (const auto* 左结构 =
            std::get_if<特征概念结构化I64值域>(&上下文->左.值域)) {
            const auto* 右结构 =
                std::get_if<特征概念结构化I64值域>(&上下文->右.值域);
            if (!右结构 || 左结构->分量.size() != 右结构->分量.size()
                || 左结构->分量.empty()) {
                结果.状态 = 新特征比较状态::结构不一致;
                return 结果;
            }
            std::vector<std::int64_t> 左代表;
            std::vector<std::int64_t> 右代表;
            左代表.reserve(左结构->分量.size());
            右代表.reserve(右结构->分量.size());
            for (std::size_t i = 0; i < 左结构->分量.size(); ++i) {
                const auto& 左分量 = 左结构->分量[i];
                const auto& 右分量 = 右结构->分量[i];
                if (左分量.角色 != 右分量.角色
                    || 左分量.单位 != 右分量.单位) {
                    结果.状态 = 新特征比较状态::结构不一致;
                    return 结果;
                }
                const auto 左值 = 取得I64值域代表值(左分量.值域);
                const auto 右值 = 取得I64值域代表值(右分量.值域);
                if (!左值 || !右值) {
                    结果.状态 = 新特征比较状态::结构不一致;
                    return 结果;
                }
                左代表.push_back(*左值);
                右代表.push_back(*右值);
            }
            const auto 先天 = 特征概念服务_.获取先天特征概念();
            结果.相似度 = 先天 && 上下文->特征类型根 == 先天->RGB颜色
                ? 计算RGB相似度(左代表, 右代表)
                : 计算多维相似度(左代表, 右代表);
            if (!结果.相似度) 结果.状态 = 新特征比较状态::规则不支持;
            return 结果;
        }

        const auto* 左节点组 =
            std::get_if<std::vector<稳定编码>>(&上下文->左.值域);
        const auto* 右节点组 =
            std::get_if<std::vector<稳定编码>>(&上下文->右.值域);
        if (!左节点组 || !右节点组 || 左节点组->empty() || 右节点组->empty()) {
            结果.状态 = 新特征比较状态::规则不支持;
            return 结果;
        }
        const auto 成对相似度 = [&](稳定编码 左值, 稳定编码 右值)
            -> std::optional<std::int64_t> {
            return 计算节点材料接近度(
                上下文->特征类型根, 上下文->左.材料类型,
                左值, 右值,
                特征值服务_, 特征概念服务_);
        };
        const auto 单向最佳平均 = [&](const std::vector<稳定编码>& 来源,
                                     const std::vector<稳定编码>& 目标)
            -> std::optional<long double> {
            long double 总分 = 0;
            for (const auto 来源值 : 来源) {
                std::optional<std::int64_t> 最佳;
                for (const auto 目标值 : 目标) {
                    const auto 当前 = 成对相似度(来源值, 目标值);
                    if (!当前) return std::nullopt;
                    最佳 = 最佳 ? (std::max)(*最佳, *当前) : *当前;
                }
                if (!最佳) return std::nullopt;
                总分 += *最佳;
            }
            return 总分 / static_cast<long double>(来源.size());
        };
        const auto 左到右 = 单向最佳平均(*左节点组, *右节点组);
        const auto 右到左 = 单向最佳平均(*右节点组, *左节点组);
        if (!左到右 || !右到左) {
            结果.状态 = 新特征比较状态::规则不支持;
            return 结果;
        }
        结果.相似度 = static_cast<std::int64_t>(
            (*左到右 + *右到左) / 2.0L + 0.5L);
        return 结果;
    } catch (...) {
        结果.状态 = 新特征比较状态::资源失败;
        结果.相似度.reset();
        return 结果;
    }
}

新特征I64准备结果 新_特征类::准备顶层I64更新(
    稳定编码 特征节点, std::int64_t 新值) noexcept {
    return 准备顶层I64更新(特征节点, 新值, {});
}

新特征I64准备结果 新_特征类::准备顶层I64更新(
    稳定编码 特征节点, std::int64_t 新值,
    const std::vector<基础联合节点快照>& 附加完整预期) noexcept {
    return 准备顶层准确值更新(特征节点, 新特征准确值{新值}, false,
        nullptr, false, false, &附加完整预期);
}

新特征I64准备结果 新_特征类::准备顶层准确值更新(
    稳定编码 特征节点, const 新特征准确值& 输入值, bool 引用集合,
    新消息待发表凭据* 待发表消息, bool 单存在引用, bool 单需求引用,
    const std::vector<基础联合节点快照>* 附加完整预期, bool 单概念引用,
    bool 单信息对象引用) noexcept {
    新特征I64准备结果 结果;
    auto 新值=输入值;
#ifdef HY_EGO_DEBUG_LOG_TASK_STATE_PREMISE
    // 当前线程内绑定诊断目标，复用原末尾核同读取；不增加读取或正式条件。
    struct 特征准备诊断范围 final {
        稳定编码 原特征 = 调试内部::当前准备诊断特征;
        explicit 特征准备诊断范围(稳定编码 F) noexcept {
            调试内部::清空特征附加预期诊断();
            调试内部::当前准备诊断特征 = F;
            调试内部::附加预期差异.F = F;
        }
        ~特征准备诊断范围() noexcept { 调试内部::当前准备诊断特征 = 原特征; }
    } 观察{特征节点};
#endif
    try {
        std::lock_guard 锁(新特征互斥);
        if (!结构仍存在() || !有效(特征节点)) return 结果;
        if (联合更新占用表.contains(特征节点)) {
            结果.状态 = 新特征I64准备状态::联合更新占用;
            return 结果;
        }
        if (单需求引用 && !需求引用读取接口_) return 结果;
        if (单存在引用) {
            const auto c = 读取唯一节点字段(特征节点, 特征概念字段);
            const auto d = c ? 特征概念服务_.获取特征概念(*c) : std::nullopt;
            if (d && 是信息存在引用形状(*d)) {
                std::vector<基础联合节点快照> 保护;
                const auto s = 读取信息存在引用值保护(*d, 新值, 保护);
                if (s != 特征概念规则状态::已完成) {
                    结果.状态 = s == 特征概念规则状态::资源失败 ? 新特征I64准备状态::资源失败
                        : s == 特征概念规则状态::前提已变化 ? 新特征I64准备状态::预期已变化
                        : s == 特征概念规则状态::读取接口未装配 || s == 特征概念规则状态::规则不支持
                            ? 新特征I64准备状态::入口拒绝 : 新特征I64准备状态::材料类型不相容;
                    return 结果;
                }
            }
        }
        const auto 原特征 = 获取特征(特征节点);
        if (!原特征) {
            if (节点仍存在(特征节点)) 特征联合更新故障(L"顶层I64目标不是合法特征");
            结果.状态 = 新特征I64准备状态::特征不存在;
            return 结果;
        }
        if (原特征->上级特征节点) return 结果;
        const auto 定义 = 特征概念服务_.获取特征概念(原特征->特征概念节点);
        if (!定义) {
            结果.状态 = 新特征I64准备状态::概念不存在;
            return 结果;
        }
        const bool 信息存在引用 = 单存在引用 && 是信息存在引用形状(*定义);
        if (是本叶禁止实例写入的引用类型(*定义) && !单概念引用 && !信息存在引用 && !单信息对象引用) {
            结果.状态 = 新特征I64准备状态::材料类型不相容;
            return 结果;
        }
        const bool 单节点引用 = 单存在引用 || 单需求引用 || 单概念引用 || 单信息对象引用;
        if (单信息对象引用) {
            const auto 范围 = 读取信息对象范围投影(*定义);
            if (!范围 || !是具名信息对象范围(范围->形状))
                return 结果;
            if (!信息对象身份读取接口_) return 结果;
        }
        if (单需求引用 && !需求引用读取接口_) return 结果;
        if (单概念引用 && !是正式概念引用形状(*定义)) return 结果;
        if ((!引用集合 && 定义->材料类型 != (单概念引用 || 信息存在引用 || 单信息对象引用
                ? 特征概念材料物理类型::信息节点引用 : 单需求引用
                ? 特征概念材料物理类型::需求节点引用 : 单存在引用
                ? 特征概念材料物理类型::存在节点引用 : 特征概念材料物理类型::I64标量))
            || (引用集合 && (定义->材料类型 != 特征概念材料物理类型::U64数组
                || (定义->比较规则 != 特征概念比较规则::需求集合身份判等 && 定义->比较规则 != 特征概念比较规则::存在集合身份判等
                    && 定义->比较规则 != 特征概念比较规则::概念集合身份判等
                    && 定义->比较规则 != 特征概念比较规则::消息集合身份判等)))) {
            结果.状态 = 新特征I64准备状态::材料类型不相容;
            return 结果;
        }
        if (!引用集合 && 定义->比较规则 != (单概念引用 || 信息存在引用 || 单信息对象引用
            ? 特征概念比较规则::信息引用身份精确 : 单需求引用
            ? 特征概念比较规则::需求身份精确 : 单存在引用
            ? 特征概念比较规则::存在身份精确 : 特征概念比较规则::I64数值))
            特征联合更新故障(L"I64特征缺少正式I64比较规则");
        const bool 消息集合 = 定义->比较规则 == 特征概念比较规则::消息集合身份判等;
        const bool 概念集合 = 定义->比较规则 == 特征概念比较规则::概念集合身份判等;
        if(概念集合){
            std::vector<稳定编码> signature;
            auto status=特征概念服务_.读取概念集合成员(新值,特征值服务_,signature);
            if(status!=特征概念规则状态::已完成){
                结果.状态 = status == 特征概念规则状态::资源失败
                    ? 新特征I64准备状态::资源失败 : 新特征I64准备状态::材料类型不相容;
                return 结果;
            }
            for(const auto& old:原特征->历史不同值){
                std::vector<稳定编码> previous;
                status=特征概念服务_.读取概念集合成员(old,特征值服务_,previous);
                if(status!=特征概念规则状态::已完成)特征联合更新故障(L"概念集合历史材料读取失败。");
                if(previous==signature){新值=old;break;}
            }
            const auto* n=std::get_if<稳定编码>(&新值);
            const auto root=比较类型根(特征概念服务_,定义->节点);
            status=特征概念服务_.确保概念集合材料保护(root,*n,特征值服务_);
            if(status!=特征概念规则状态::已完成){
                结果.状态 = status == 特征概念规则状态::资源失败 ? 新特征I64准备状态::资源失败
                    : status == 特征概念规则状态::前提已变化
                        ? 新特征I64准备状态::预期已变化 : 新特征I64准备状态::材料类型不相容;
                return 结果;
            }
        }
        std::vector<基础联合节点快照> 单引用完整保护;
        std::set<稳定编码> 单引用目标组;
        const auto 单引用保护字段 = 单需求引用 ? 特征概念服务_.需求引用保护字段()
            : 特征概念服务_.存在集合成员保护字段();
        const auto 核验单引用 = [&](const 新特征准确值& value) -> bool {
            const auto* e = std::get_if<稳定编码>(&value);
            if (单信息对象引用) {
                if (!e || !有效(*e)) { 结果.状态 = 新特征I64准备状态::材料类型不相容; return false; }
                const auto 身份 = 信息对象身份读取接口_->读取信息对象身份(*e);
                if (身份.状态 == 新信息对象身份读取状态::资源失败) {
                    结果.状态 = 新特征I64准备状态::资源失败; return false;
                }
                if (身份.状态 == 新信息对象身份读取状态::依赖未就绪) return false;
                if (身份.状态 == 新信息对象身份读取状态::信息不存在) {
                    结果.状态 = 新特征I64准备状态::预期已变化; return false;
                }
                const auto 范围 = 读取信息对象范围投影(*定义);
                if (身份.状态 != 新信息对象身份读取状态::已读取 || !身份.身份
                    || 身份.身份->信息节点 != *e || !范围 || 身份.身份->身份范围 != *范围) {
                    结果.状态 = 新特征I64准备状态::材料类型不相容; return false;
                }
                单引用目标组.insert(*e);
                return true;
            }
            if (单概念引用 || 信息存在引用) {
                const auto s = 信息存在引用 ? 读取信息存在引用值保护(*定义, value, 单引用完整保护)
                    : 读取概念引用值保护(*定义, value, 单引用完整保护);
                if (s == 特征概念规则状态::已完成) {
                    单引用目标组.insert(*e); return true;
                }
                结果.状态 = s == 特征概念规则状态::前提已变化 ? 新特征I64准备状态::预期已变化
                    : s == 特征概念规则状态::资源失败 ? 新特征I64准备状态::资源失败
                    : s == 特征概念规则状态::读取接口未装配 || s == 特征概念规则状态::规则不支持
                        ? 新特征I64准备状态::入口拒绝 : 新特征I64准备状态::材料类型不相容;
                return false;
            }
            if (单需求引用) {
                if (!e || !需求引用读取接口_ || !有效(单引用保护字段))
                    特征联合更新故障(L"需求引用缺少准确D或身份读取装配");
                const auto read = 需求引用读取接口_->读取需求节点引用身份(*e);
                if (read.状态 != 特征概念规则状态::已完成) {
                    switch (read.状态) {
                    case 特征概念规则状态::资源失败: 结果.状态 = 新特征I64准备状态::资源失败; break;
                    case 特征概念规则状态::前提已变化: 结果.状态 = 新特征I64准备状态::预期已变化; break;
                    case 特征概念规则状态::读取接口未装配: 结果.状态 = 新特征I64准备状态::入口拒绝; break;
                    case 特征概念规则状态::值不存在:
                    case 特征概念规则状态::入口拒绝:
                    case 特征概念规则状态::材料类型不相容:
                        结果.状态 = 新特征I64准备状态::材料类型不相容; break;
                    default: 特征联合更新故障(L"需求引用身份reader返回内部错误");
                    }
                    return false;
                }
                if (!read.身份
                    || read.身份->需求节点 != *e || read.身份保护.empty())
                    特征联合更新故障(L"需求引用目标身份不合法");
                单引用目标组.insert(*e);
                单引用完整保护.insert(单引用完整保护.end(), read.身份保护.begin(), read.身份保护.end());
                return true;
            }
            if (!e || !存在成员身份读取接口_ || !有效(单引用保护字段))
                特征联合更新故障(L"存在引用缺少准确E或身份读取装配");
            const auto read = 存在成员身份读取接口_->读取存在集合成员身份(*e);
            if (read.状态 != 特征概念规则状态::已完成 || read.存在节点 != *e
                || read.身份保护.empty()) 特征联合更新故障(L"存在引用目标身份不合法");
            单引用目标组.insert(*e);
            单引用完整保护.insert(单引用完整保护.end(), read.身份保护.begin(), read.身份保护.end());
            return true;
        };
        if (单节点引用) {
            特征概念规则状态 身份状态 = 特征概念规则状态::已完成;
            if (!单概念引用 && !信息存在引用 && !单信息对象引用
                && !准确值与概念相容(*定义, 新值, 特征值服务_, 存在引用读取接口_, 需求引用读取接口_, &身份状态)) {
                结果.状态 = 身份状态 == 特征概念规则状态::资源失败 ? 新特征I64准备状态::资源失败
                    : 身份状态 == 特征概念规则状态::前提已变化 ? 新特征I64准备状态::预期已变化
                    : 身份状态 == 特征概念规则状态::读取接口未装配 ? 新特征I64准备状态::入口拒绝
                    : 新特征I64准备状态::材料类型不相容;
                return 结果;
            }
            if (原特征->实例历史聚合值域 || !查询归组子特征(特征节点).empty())
                特征联合更新故障(L"单存在引用不能带材料聚合或归组子特征");
            if (!核验单引用(新值)) return 结果;
            for (const auto& x : 原特征->历史不同值) if (!核验单引用(x)) return 结果;
            if (原特征->当前值 && !核验单引用(*原特征->当前值)) return 结果;
            if (原特征->标准值 && !核验单引用(*原特征->标准值)) return 结果;
        }
        std::set<稳定编码> 待发表身份;
        if (待发表消息) {
            if (!引用集合 || !消息集合 || 待发表消息->消息节点组.empty())
                特征联合更新故障(L"消息待发表凭据只能用于非空正式消息组");
            for (const auto M : 待发表消息->消息节点组)
                if (!有效(M) || !待发表身份.insert(M).second)
                    特征联合更新故障(L"待发表消息身份必须非空且不重复");
        }
        std::vector<基础联合节点快照> 消息完整保护;
        const auto 核验消息材料 = [&](const 新特征准确值& 值, bool 允许待发表) {
            const auto* n = std::get_if<稳定编码>(&值);
            const auto m = n ? 特征值服务_.获取特征值(*n) : std::nullopt;
            const auto* v = m ? std::get_if<std::vector<std::uint64_t>>(&m->材料) : nullptr;
            if (!v || !std::is_sorted(v->begin(), v->end())
                || std::adjacent_find(v->begin(), v->end()) != v->end())
                特征联合更新故障(L"消息集合准确材料不规范");
            std::size_t 命中待发表 = 0;
            for (const auto id : *v) {
                if (允许待发表 && 待发表身份.contains(稳定编码{id})) {
                    ++命中待发表;
                    continue;
                }
                std::vector<基础联合节点快照> 本成员保护;
                const auto 身份状态 = 特征概念服务_.读取消息成员身份(稳定编码{id}, &本成员保护);
                if (身份状态 == 特征概念规则状态::资源失败) throw std::bad_alloc{};
                if (身份状态 == 特征概念规则状态::前提已变化
                    || 身份状态 == 特征概念规则状态::值不存在)
                    return 新特征I64准备状态::预期已变化;
                if (身份状态 != 特征概念规则状态::已完成)
                    特征联合更新故障(L"消息集合正式成员身份不相容或读取能力未装配");
                消息完整保护.insert(消息完整保护.end(), 本成员保护.begin(), 本成员保护.end());
            }
            if (允许待发表 && 待发表消息 && 命中待发表 != 待发表身份.size())
                特征联合更新故障(L"消息集合未包含本批全部待发表消息");
            return 新特征I64准备状态::已准备;
        };
        if (引用集合) {
            if (定义->比较规则 == 特征概念比较规则::存在集合身份判等) {
                const auto* n = std::get_if<稳定编码>(&新值);
                if (!n) 特征联合更新故障(L"存在集合准确材料不是引用");
                const auto 根 = 特征概念服务_.比较单特征概念(定义->节点, 定义->节点);
                if (!根.特征类型根) 特征联合更新故障(L"存在集合类型根不可读");
                const auto s = 特征概念服务_.确保存在集合材料保护(
                    *根.特征类型根, *n, 特征值服务_);
                if (s == 特征概念规则状态::前提已变化) {
                    结果.状态 = 新特征I64准备状态::预期已变化;
                    return 结果;
                }
                if (s != 特征概念规则状态::已完成)
                    特征联合更新故障(L"存在集合写前正式保护失败");
            }
            if (消息集合) {
                const auto 状态 = 核验消息材料(新值, true);
                if (状态 != 新特征I64准备状态::已准备) { 结果.状态 = 状态; return 结果; }
            } else if (!概念集合) {
                const auto 判等 = 按概念比较特征值(定义->节点, 新值, 新值);
                if (判等.状态 != 新特征比较状态::已完成 || 判等.比较值 != 10000)
                    特征联合更新故障(L"需求集合更新含非法材料或成员");
            }
            const auto* 编码 = std::get_if<稳定编码>(&新值);
            const auto 材料 = 编码 ? 特征值服务_.获取特征值(*编码) : std::nullopt;
            const auto* 成员 = 材料 ? std::get_if<std::vector<std::uint64_t>>(&材料->材料) : nullptr;
            if (!成员 || (!概念集合 && (!std::is_sorted(成员->begin(), 成员->end())
                || std::adjacent_find(成员->begin(), 成员->end()) != 成员->end())))
                特征联合更新故障(L"集合联合更新只接受规范化准确材料");
        }

        新特征I64更新准备 准备{std::make_unique<新特征I64更新准备::实现>()};
        auto& 内容 = *准备.实现_;
        内容.owner = this;
        内容.目标 = 特征节点;
        内容.新值 = 新值;
        内容.概念集合实时 = 概念集合;
        内容.信息对象实时 = 单信息对象引用;
        if (单概念引用 || 信息存在引用) 内容.原概念引用定义 = *定义;
        if (信息存在引用) {
            const auto& 域 = std::get<特征概念信息引用值域>(定义->值域);
            const auto 范围 = 概念范围读取接口_->读取正式结构概念保护(域.内容概念);
            if (范围.状态 == 正式结构操作状态::前提已变化) {
                结果.状态 = 新特征I64准备状态::预期已变化; return 结果;
            }
            if (范围.状态 != 正式结构操作状态::已读取 || !范围.信息)
                特征联合更新故障(L"信息存在引用准备的范围定义读回失败");
            // 定义必须仍是已保护的同一范围，不能以fresh替换先前读集。
            for (const auto& fresh : 范围.完整保护组) {
                const auto old = std::find_if(单引用完整保护.begin(), 单引用完整保护.end(),
                    [&](const auto& x) { return x.结构.节点.编码 == fresh.结构.节点.编码; });
                if (old == 单引用完整保护.end() || !联合快照相等(*old, fresh)) {
                    结果.状态 = 新特征I64准备状态::预期已变化; return 结果;
                }
            }
            内容.原信息存在引用范围 = *范围.信息;
            std::set<稳定编码> 已读链;
            auto 当前概念 = 定义->节点;
            for (;;) {
                if (!已读链.insert(当前概念).second) 特征联合更新故障(L"信息存在引用准备的FT根链有环");
                const auto d = 特征概念服务_.读取特征概念定义保护(当前概念);
                if (d.前提已变化) { 结果.状态 = 新特征I64准备状态::预期已变化; return 结果; }
                if (d.状态 == 基础结构操作状态::资源失败) { 结果.状态 = 新特征I64准备状态::资源失败; return 结果; }
                if (d.状态 != 基础结构操作状态::已完成 || !d.信息)
                    特征联合更新故障(L"信息存在引用准备的FT根链定义缺失");
                for (const auto& fresh : d.预期节点组) {
                    const auto old = std::find_if(单引用完整保护.begin(), 单引用完整保护.end(),
                        [&](const auto& x) { return x.结构.节点.编码 == fresh.结构.节点.编码; });
                    if (old == 单引用完整保护.end() || !联合快照相等(*old, fresh)) {
                        结果.状态 = 新特征I64准备状态::预期已变化; return 结果;
                    }
                }
                const auto snap = std::find_if(d.预期节点组.begin(), d.预期节点组.end(),
                    [&](const auto& x) { return x.结构.节点.编码 == 当前概念; });
                if (snap == d.预期节点组.end()) 特征联合更新故障(L"信息存在引用FT根链未保护自身");
                std::vector<稳定编码> 父;
                for (const auto& r : snap->入向外部关系组)
                    if (r.类型 == 基础外部关系类型::父子) 父.push_back(r.源节点);
                if (父.size() != 1) 特征联合更新故障(L"信息存在引用FT根链直接父不唯一");
                内容.原信息存在引用根链.push_back({*d.信息, 父.front()});
                if (当前概念 == d.信息->类型根) break;
                当前概念 = 父.front();
            }
        }
        if (待发表消息) 内容.必需附加片段.push_back(待发表消息->身份及来源片段);
        const auto 保护组 = 枚举特征保护子树(特征节点);
        for (const auto 节点 : 保护组) {
            if (联合更新占用表.contains(节点)) {
                结果.状态 = 新特征I64准备状态::联合更新占用;
                return 结果;
            }
        }
        std::map<稳定编码, std::vector<历史值命中物理记录>> 原记录组;
        std::map<稳定编码, std::vector<基础字段关系>> 原直接组;
        std::set<稳定编码> 快照节点组;
        std::set<稳定编码> 概念节点组;
        std::vector<基础联合节点快照> 集合完整保护 = 单引用完整保护;
        if (单节点引用 && !单概念引用 && !单信息对象引用) 快照节点组.insert(单引用保护字段);
        for (const auto& x : 集合完整保护) 快照节点组.insert(x.结构.节点.编码);
        if (引用集合 && !概念集合) {
            const auto 捕获 = 捕获引用集合更新保护内部(特征节点, 消息集合);
            if (捕获.状态 == 新特征引用集合保护状态::前提已变化) {
                结果.状态 = 新特征I64准备状态::预期已变化; return 结果;
            }
            if (捕获.状态 == 新特征引用集合保护状态::资源失败) {
                结果.状态 = 新特征I64准备状态::资源失败; return 结果;
            }
            if (捕获.状态 != 新特征引用集合保护状态::已读取 || !捕获.信息)
                特征联合更新故障(L"集合核心完整保护读取失败");
            内容.候选类型根 = 捕获.信息->特征类型根;
            集合完整保护 = 捕获.信息->完整保护组;
            集合完整保护.insert(集合完整保护.end(), 消息完整保护.begin(), 消息完整保护.end());
            if (待发表消息) {
                for (const auto M : 待发表身份) {
                    const auto it = std::find_if(待发表消息->完整前提.begin(), 待发表消息->完整前提.end(),
                        [&](const auto& x) { return x.结构.节点.编码 == M; });
                    if (it == 待发表消息->完整前提.end() || !it->结构.字段组.empty()
                        || !it->入向字段组.empty() || !it->入向外部关系组.empty()
                        || !it->出向外部关系组.empty()) 特征联合更新故障(L"待发表消息不是完整私有空节点");
                }
                集合完整保护.insert(集合完整保护.end(), 待发表消息->完整前提.begin(), 待发表消息->完整前提.end());
            }
            for (const auto& 项 : 集合完整保护) 快照节点组.insert(项.结构.节点.编码);
        }
        for (const auto 节点 : 保护组) {
            const auto 信息 = 获取特征(节点);
            const auto 记录 = 读取历史值命中记录(节点);
            if (!信息 || !记录) 特征联合更新故障(L"参与特征历史记录或父归属损坏");
            内容.原特征组.emplace(节点, *信息);
            原记录组.emplace(节点, *记录);
            原直接组.emplace(节点, 全局基础数据集.查询字段(节点, 历史值字段));
            快照节点组.insert(节点);
            快照节点组.insert(信息->特征概念节点);
            概念节点组.insert(信息->特征概念节点);
            for (const auto& 项 : *记录) 快照节点组.insert(项.记录节点);
        }
        if (!概念集合 && !单信息对象引用 && 内容.原特征组.at(特征节点) != *原特征) {
            结果.状态 = 新特征I64准备状态::预期已变化;
            return 结果;
        }
        内容.核心预期组 = 内容.原特征组;
        if (引用集合) {
            const auto 加入材料 = [&](const 新特征准确值& 值) {
                const auto* 编码 = std::get_if<稳定编码>(&值);
                const auto 材料 = 编码 ? 特征值服务_.获取特征值(*编码) : std::nullopt;
                const auto* 成员 = 材料 ? std::get_if<std::vector<std::uint64_t>>(&材料->材料) : nullptr;
                if (!成员) 特征联合更新故障(L"引用集合保护无法读取准确材料");
                快照节点组.insert(*编码);
                if(!概念集合)for (const auto 需求 : *成员) 快照节点组.insert(稳定编码{需求});
            };
            加入材料(新值);
            for (const auto& [节点, 信息] : 内容.原特征组) {
                (void)节点;
                for (const auto& 值 : 信息.历史不同值) 加入材料(值);
            }
        }
        // 包含schema、概念/值域及本次变更引用端点；所有预期最终由一次联合读取取得。
        if (单信息对象引用) 快照节点组.insert(单引用目标组.begin(), 单引用目标组.end());
        const auto 初始节点组 = 快照节点组;
        for (const auto 节点 : 初始节点组) {
            if(概念集合 && 概念节点组.contains(节点))continue;
            const auto 结构 = 全局基础数据集.查询完整节点结构(节点);
            if (结构.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
            if (单信息对象引用 && (结构.状态 == 基础结构操作状态::节点不存在
                || (结构.状态 == 基础结构操作状态::已完成 && !结构.结构))) {
                结果.状态 = 新特征I64准备状态::预期已变化; return 结果;
            }
            if (结构.状态 != 基础结构操作状态::已完成 || !结构.结构)
                特征联合更新故障(L"准备引用端点枚举失败");
            for (const auto& 字段 : 结构.结构->字段组) {
                快照节点组.insert(字段.字段节点);
                if (const auto* 引用 = std::get_if<稳定编码>(&字段.内容))
                    快照节点组.insert(*引用);
            }
        }
        for (const auto 节点 : std::array{节点类型字段, 历史值命中记录节点类型,
                历史值记录准确值字段, 历史值记录命中次数字段,
                历史值记录所属特征字段, 历史值命中记录字段,
                当前值字段, 标准值字段, 历史值字段}) 快照节点组.insert(节点);
        const auto 快照 = 全局基础数据集.查询节点组完整结构(
            std::vector<稳定编码>{快照节点组.begin(), 快照节点组.end()});
        if (快照.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
        if (快照.状态 != 基础结构操作状态::已完成 || 快照.节点组.size() != 快照节点组.size())
            特征联合更新故障(L"准备联合读取未取得完整节点结构");
        for (const auto& 项 : 快照.节点组) {
            if (!项.快照) {
                结果.状态 = 新特征I64准备状态::预期已变化;
                return 结果;
            }
            内容.联合预期.push_back(*项.快照);
            if (!概念集合 && !单信息对象引用) for (const auto& 旧 : 集合完整保护)
                if (旧.结构.节点.编码 == 项.查询节点 && !联合快照相等(旧, *项.快照)) {
                    结果.状态 = 新特征I64准备状态::预期已变化; return 结果;
                }
            if (概念节点组.contains(项.查询节点)) 内容.原概念结构.push_back(*项.快照);
        }
        // 附加节点仅作为同次真实F更新的CAS前提，不取得其写入/占用权。
#ifdef HY_EGO_DEBUG_LOG_TASK_STATE_PREMISE
        调试内部::附加预期差异.最后检查位置 = __LINE__;
#endif
        if (附加完整预期) for (const auto& 外部 : *附加完整预期) {
            const auto 节点 = 外部.结构.节点.编码;
            if (!有效(节点)) return 结果;
            const auto 已有 = std::find_if(内容.联合预期.begin(), 内容.联合预期.end(),
                [&](const auto& 项) { return 项.结构.节点.编码 == 节点; });
            if (已有 != 内容.联合预期.end()) {
                if (!联合快照相等(*已有, 外部)) {
#ifdef HY_EGO_DEBUG_LOG_TASK_STATE_PREMISE
                    调试内部::采样特征附加预期差异(*已有, 外部, __LINE__);
#endif
                    结果.状态 = 新特征I64准备状态::预期已变化;
                    return 结果;
                }
            } else 内容.联合预期.push_back(外部);
        }
        const auto 找快照 = [&](稳定编码 节点) -> const 基础联合节点快照& {
            const auto it = std::find_if(内容.联合预期.begin(), 内容.联合预期.end(),
                [&](const auto& 项) { return 项.结构.节点.编码 == 节点; });
            if (it == 内容.联合预期.end()) 特征联合更新故障(L"缺少原子写入联合预期");
            return *it;
        };
        // 旧规则保留其快照互证；概念集合直接消费当前材料，写入前提由L1裁决。
        if (!概念集合 && !单信息对象引用) for (const auto& [节点, 信息] : 内容.原特征组) {
            if (获取特征(节点) != std::optional<新特征信息>{信息}) {
                结果.状态 = 新特征I64准备状态::预期已变化;
                return 结果;
            }
            std::vector<基础字段关系> 直接;
            std::vector<稳定编码> 持有;
            for (const auto& 字段 : 找快照(节点).结构.字段组) {
                if (字段.字段节点 == 历史值字段) 直接.push_back(字段);
                if (字段.字段节点 == 历史值命中记录字段) 持有.push_back(字段.编码);
            }
            if (直接 != 原直接组.at(节点) || 持有.size() != 原记录组.at(节点).size()) {
                结果.状态 = 新特征I64准备状态::预期已变化;
                return 结果;
            }
            for (const auto& 记录 : 原记录组.at(节点)) {
                const auto& 宿主字段 = 找快照(节点).结构.字段组;
                const auto 持有位置 = std::find_if(宿主字段.begin(), 宿主字段.end(),
                    [&](const auto& 项) { return 项.编码 == 记录.持有字段关系; });
                if (持有位置 == 宿主字段.end()
                    || 持有位置->内容 != 基础字段内容{记录.记录节点}) {
                    结果.状态 = 新特征I64准备状态::预期已变化;
                    return 结果;
                }
                const auto& 字段组 = 找快照(记录.记录节点).结构.字段组;
                const auto it = std::find_if(字段组.begin(), 字段组.end(),
                    [&](const auto& 项) { return 项.编码 == 记录.命中次数字段关系; });
                if (it == 字段组.end()
                    || it->内容 != 基础字段内容{基础值{基础原始值{记录.命中次数}}}) {
                    结果.状态 = 新特征I64准备状态::预期已变化;
                    return 结果;
                }
                std::optional<新特征准确值> 快照值;
                std::optional<稳定编码> 快照owner, 快照类型;
                for (const auto& 字段 : 字段组) {
                    if (字段.字段节点 == 历史值记录准确值字段) 快照值 = 解码准确值(字段);
                    if (字段.字段节点 == 历史值记录所属特征字段)
                        if (const auto* 引用 = std::get_if<稳定编码>(&字段.内容)) 快照owner = *引用;
                    if (字段.字段节点 == 节点类型字段)
                        if (const auto* 引用 = std::get_if<稳定编码>(&字段.内容)) 快照类型 = *引用;
                }
                if (快照值 != std::optional<新特征准确值>{记录.值}
                    || 快照owner != 记录.所属特征 || 快照类型 != 历史值命中记录节点类型) {
                    结果.状态 = 新特征I64准备状态::预期已变化;
                    return 结果;
                }
            }
        }
        if (!概念集合 && !单信息对象引用 && 特征概念服务_.获取特征概念(定义->节点) != 定义) {
            结果.状态 = 新特征I64准备状态::预期已变化;
            return 结果;
        }

        基础节点组追加请求 请求;
        请求.预期联合节点组 = 内容.联合预期;
        if (单节点引用 && !单概念引用 && !单信息对象引用) {
            std::set<稳定编码> 已保护;
            for (const auto& x : 找快照(特征节点).结构.字段组) {
                if (x.字段节点 != 单引用保护字段) continue;
                const auto* e = std::get_if<稳定编码>(&x.内容);
                if (!e || !单引用目标组.contains(*e) || !已保护.insert(*e).second)
                    特征联合更新故障(L"存在引用保护字段有重复或非历史目标");
            }
            for (const auto e : 单引用目标组)
                if (!已保护.contains(e)) 请求.追加字段组.push_back({特征节点, 单引用保护字段, e});
        }
        struct 记录定位 final {
            std::variant<稳定编码, 基础组内节点引用> 引用;
            std::int64_t 原次数 = 0, 新次数 = 0;
        };
        std::map<新特征准确值, 记录定位> 父记录;
        const auto 核验准确值 = [&](const 新特征准确值& 值) -> const 新特征准确值& {
            if (引用集合) {
                if (消息集合) {
                    const auto 状态 = 核验消息材料(值, 值 == 新值);
                    if (状态 != 新特征I64准备状态::已准备) throw 状态;
                } else if (!概念集合) {
                    const auto 判等 = 按概念比较特征值(定义->节点, 值, 值);
                    if (判等.状态 != 新特征比较状态::已完成 || 判等.比较值 != 10000)
                        特征联合更新故障(L"集合历史含非法材料");
                }
            } else if (单节点引用) {
                const auto* e = std::get_if<稳定编码>(&值);
                if (!e || !单引用目标组.contains(*e)) 特征联合更新故障(L"存在引用历史未取得完整保护");
            } else if (!std::holds_alternative<std::int64_t>(值))
                特征联合更新故障(L"I64历史含非I64材料");
            return 值;
        };
        const auto 编码准确值 = [](const 新特征准确值& 值) -> 基础字段内容 {
            if (const auto* 数值 = std::get_if<std::int64_t>(&值))
                return 基础值{基础原始值{*数值}};
            return std::get<稳定编码>(值);
        };
        const auto 编码组内准确值 = [&](const 新特征准确值& 值) -> 基础组内字段内容 {
            return std::visit([](const auto& x) -> 基础组内字段内容 { return x; }, 编码准确值(值));
        };
        const auto 新建记录 = [&](const 新特征准确值& 值, std::int64_t 旧次数) {
            const auto 次数 = 旧次数 + (值 == 新值 ? 1 : 0);
            const auto 索引 = 请求.新节点组.size();
            请求.新节点组.push_back({{
                {节点类型字段, 历史值命中记录节点类型},
                {历史值记录准确值字段, 编码组内准确值(值)},
                {历史值记录命中次数字段, 基础值{基础原始值{次数}}},
                {历史值记录所属特征字段, 特征节点}}});
            请求.追加字段组.push_back({特征节点, 历史值命中记录字段, 基础组内节点引用{索引}});
            内容.完整记录预期.push_back({特征节点, 特征节点, 值, 次数, 基础组内节点引用{索引}});
            if (!父记录.emplace(值, 记录定位{基础组内节点引用{索引}, 旧次数, 次数}).second)
                特征联合更新故障(L"顶层历史值重复");
            if (值 == 新值) 内容.活动新记录索引 = 索引;
        };
        for (const auto& 记录 : 原记录组.at(特征节点)) {
            if (记录.所属特征 != 特征节点) 特征联合更新故障(L"顶层历史记录归属错误");
            const auto 值 = 核验准确值(记录.值);
            const auto 次数 = 值 == 新值 && 记录.命中次数 < (std::numeric_limits<std::int64_t>::max)()
                ? 记录.命中次数 + 1 : 记录.命中次数;
            if (!父记录.emplace(值, 记录定位{记录.记录节点, 记录.命中次数, 次数}).second)
                特征联合更新故障(L"顶层历史值重复");
            if (次数 != 记录.命中次数)
                请求.替换字段组.push_back({记录.命中次数字段关系, 基础值{基础原始值{次数}}});
            if (值 == 新值) 内容.活动既有记录 = 记录.记录节点;
            // 完整反向持有者只能是本F或正式直接子F，不能遗漏其它真实持有者。
            for (const auto& 字段 : 找快照(记录.记录节点).入向字段组) {
                if (字段.字段节点 != 历史值命中记录字段) continue;
                const auto it = 内容.原特征组.find(字段.所属节点);
                if (it == 内容.原特征组.end()
                    || (字段.所属节点 != 特征节点 && it->second.上级特征节点 != 特征节点))
                    特征联合更新故障(L"历史记录存在闭包外或跨代持有者");
            }
        }
        for (const auto& 字段 : 原直接组.at(特征节点)) {
            const auto 值 = 解码准确值(字段);
            if (!值) 特征联合更新故障(L"旧直接历史材料损坏");
            新建记录(核验准确值(*值), 1);
            请求.删除字段关系组.push_back(字段.编码);
            内容.物理规范化 = true;
        }
        const bool 历史已有 = 父记录.contains(新值);
        if (!历史已有) 新建记录(新值, 0);
        const auto& 活动 = 父记录.at(新值);
        内容.业务结果.历史集合已增加 = !历史已有;
        内容.业务结果.命中次数已增加 = 活动.新次数 > 活动.原次数;
        内容.业务结果.当前值已改变 = !原特征->当前值 || 核验准确值(*原特征->当前值) != 新值;
        const auto 设置准确值 = [&](稳定编码 节点, 稳定编码 字段键, const 新特征准确值& 值) {
            const auto& 字段组 = 找快照(节点).结构.字段组;
            const 基础字段关系* 旧 = nullptr;
            for (const auto& 字段 : 字段组) if (字段.字段节点 == 字段键) {
                if (旧) 特征联合更新故障(L"唯一I64字段出现重复");
                旧 = &字段;
            }
            const auto 材料 = 编码准确值(值);
            if (!旧) 请求.追加字段组.push_back({节点, 字段键, 编码组内准确值(值)});
            else if (旧->内容 != 基础字段内容{材料}) 请求.替换字段组.push_back({旧->编码, 材料});
        };
        auto& 顶层预期 = 内容.核心预期组.at(特征节点);
        顶层预期.当前值 = 新特征准确值{新值};
        if (内容.业务结果.当前值已改变) 设置准确值(特征节点, 当前值字段, 新值);
        顶层预期.历史不同值.clear();
        顶层预期.历史值命中信息.clear();
        for (const auto& [值, 记录] : 父记录) {
            顶层预期.历史不同值.push_back(新特征准确值{值});
            顶层预期.历史值命中信息.push_back({新特征准确值{值}, 记录.新次数});
        }
        if (!原特征->标准值 || 活动.新次数 > 父记录.at(核验准确值(*原特征->标准值)).新次数) {
            顶层预期.标准值 = 新特征准确值{新值};
            内容.业务结果.标准值已改变 = true;
            设置准确值(特征节点, 标准值字段, 新值);
        }

        std::set<新特征准确值> 直接分组成员;
        std::set<稳定编码> 已归组父记录;
        const auto 直接子组 = 查询归组子特征(特征节点);
        for (const auto 子 : 直接子组) {
            auto& 预期 = 内容.核心预期组.at(子);
            for (const auto& 项 : 预期.历史值命中信息) 直接分组成员.insert(核验准确值(项.值));
            for (const auto& 记录 : 原记录组.at(子)) {
                if (记录.所属特征 == 子) continue;
                const auto it = 父记录.find(核验准确值(记录.值));
                if (记录.所属特征 != 特征节点 || it == 父记录.end()
                    || !std::holds_alternative<稳定编码>(it->second.引用)
                    || std::get<稳定编码>(it->second.引用) != 记录.记录节点
                    || !已归组父记录.insert(记录.记录节点).second)
                    特征联合更新故障(L"父共享历史来源错误或同一记录重复归组");
                for (auto& 项 : 预期.历史值命中信息)
                    if (项.值 == 记录.值) 项.命中次数 = it->second.新次数;
            }
            for (const auto& 字段 : 原直接组.at(子)) {
                const auto 值 = 解码准确值(字段);
                if (!值) 特征联合更新故障(L"旧子历史材料损坏");
                // 旧字段没有共享来源证据；以(子F,值)建立自己的记录，次数仍为1。
                const auto 索引 = 请求.新节点组.size();
                请求.新节点组.push_back({{
                    {节点类型字段, 历史值命中记录节点类型},
                    {历史值记录准确值字段, 编码组内准确值(核验准确值(*值))},
                    {历史值记录命中次数字段, 基础值{基础原始值{std::int64_t{1}}}},
                    {历史值记录所属特征字段, 子}}});
                请求.追加字段组.push_back({子, 历史值命中记录字段, 基础组内节点引用{索引}});
                内容.完整记录预期.push_back({子, 子, 核验准确值(*值), 1, 基础组内节点引用{索引}});
                请求.删除字段关系组.push_back(字段.编码);
                内容.物理规范化 = true;
            }
            if (!预期.标准值 || 预期.历史值命中信息.empty())
                特征联合更新故障(L"已有归组缺少标准值或成员");
            const auto 原标准位置 = std::find_if(预期.历史值命中信息.begin(), 预期.历史值命中信息.end(),
                [&](const auto& 项) { return 项.值 == *预期.标准值; });
            if (原标准位置 == 预期.历史值命中信息.end()) 特征联合更新故障(L"子标准未出现在自己的历史中");
            auto 标准 = *原标准位置;
            for (const auto& 项 : 预期.历史值命中信息)
                if (项.命中次数 > 标准.命中次数) 标准 = 项;
            预期.标准值 = 标准.值;
            设置准确值(子, 标准值字段, 核验准确值(标准.值));
        }
        // 已存在分组必须覆盖更新前父历史；真正的新值由一次收尾选择接收组。
        if (!直接子组.empty()) for (const auto& 值 : 原特征->历史不同值)
            if (!直接分组成员.contains(核验准确值(值)))
                特征联合更新故障(L"既有归组未覆盖父历史");
        for (const auto& [持有者, 记录组] : 原记录组) for (const auto& 记录 : 记录组) {
            const auto 值 = 核验准确值(记录.值);
            const auto 次数 = 记录.所属特征 == 特征节点
                ? 父记录.at(值).新次数 : 记录.命中次数;
            内容.完整记录预期.push_back({持有者, 记录.所属特征, 值, 次数, 记录.记录节点});
        }
        内容.新记录数量 = 请求.新节点组.size();
        for (const auto 节点 : 保护组) 联合更新占用表.emplace(节点, &内容);
#ifdef HY_EGO_DEBUG_LOG_TASK_STATE_PREMISE
        调试内部::附加预期差异.最后检查位置 = __LINE__;
#endif
        if (!概念集合 && !单信息对象引用 && !复核联合快照(内容.联合预期)) {
            结果.状态 = 新特征I64准备状态::预期已变化;
            return 结果;
        }
        const bool 核心有写入 = !请求.新节点组.empty() || !请求.追加字段组.empty()
            || !请求.替换字段组.empty() || !请求.删除字段关系组.empty();
        if (核心有写入) {
#ifdef HY_EGO_DEBUG_LOG_TASK_STATE_PREMISE
            调试内部::附加预期差异.最后检查位置 = __LINE__;
#endif
            const auto 封存 = 全局基础数据集.封存原子追加片段(请求);
            if (封存.状态 != 基础节点组追加状态::已完成 || !封存.片段) {
                if (封存.状态 == 基础节点组追加状态::资源失败) {
                    结果.状态 = 新特征I64准备状态::资源失败;
                    return 结果;
                }
                if (封存.状态 == 基础节点组追加状态::预期不符
                    || (单信息对象引用 && (封存.状态 == 基础节点组追加状态::节点不存在
                        || 封存.状态 == 基础节点组追加状态::引用不存在))) {
                    结果.状态 = 新特征I64准备状态::预期已变化;
                    return 结果;
                }
                特征联合更新故障(L"feature构造的核心封存片段不合合同");
            }
            内容.核心片段 = *封存.片段;
        }
        结果.状态 = 新特征I64准备状态::已准备;
        结果.准备 = std::move(准备);
        return 结果;
    } catch (新特征I64准备状态 状态) {
        // 仅本轮消息材料准备的技术重读信号；未发表，不进入业务结果。
        结果.状态 = 状态;
        return 结果;
    } catch (const std::bad_alloc&) {
        结果.状态 = 新特征I64准备状态::资源失败;
        return 结果;
    } catch (const std::length_error&) {
        结果.状态 = 新特征I64准备状态::资源失败;
        return 结果;
    } catch (...) {
        特征联合更新故障(L"准备顶层I64更新出现未解释工程异常");
    }
}

基础持久状态 新_特征类::准备任务初建特征组(const 基础持久视图& 视图,
    const std::array<稳定编码, 2>& 首值类型, std::int64_t 初始状态,
    std::span<const 稳定编码> 因素类型, 基础节点组追加请求& 请求,
    任务初建特征准备材料& 材料) const {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    using A = 基础节点组追加状态;
    using 区间组 = std::vector<特征概念I64闭区间>;
    if (因素类型.size() != 新任务因素特征种类数) return S::入口拒绝;
    std::shared_ptr<基础持久运行包> 会话;
    const auto 核同视图 = [&] {
        if (会话->读取().get() != &视图) throw S::前提已变化;
    };
    try {
        std::set<稳定编码> 类型根组(首值类型.begin(), 首值类型.end());
        类型根组.insert(因素类型.begin(), 因素类型.end());
        if (类型根组.size() != 首值类型.size() + 因素类型.size()
            || !std::ranges::all_of(类型根组, [](auto 类型根) { return 有效(类型根); }))
            return S::入口拒绝;
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return S::入口拒绝;
        std::lock_guard 锁(新特征互斥);
        if (特征恢复所有者 != this || !结构已初始化()) return S::入口拒绝;
        核同视图();

        const auto 读概念 = [&](稳定编码 概念, 稳定编码 类型根) {
            auto 读 = 特征概念服务_.读取特征概念定义保护(概念);
            核同视图();
            if (读.前提已变化) throw S::前提已变化;
            if (读.状态 == B::资源失败) throw S::资源失败;
            if (读.状态 != B::已完成 || !读.信息 || 读.信息->定义.节点 != 概念
                || 读.信息->类型根 != 类型根 || 读.信息->实例所属特征类型 != 类型根)
                throw S::结构冲突;
            const auto 端点 = std::ranges::find_if(读.预期节点组,
                [概念](const auto& 项) { return 项.结构.节点.编码 == 概念; });
            if (端点 == 读.预期节点组.end()) throw S::结构冲突;
            const auto 是父边 = [](const auto& 边) { return 边.类型 == 基础外部关系类型::父子; };
            const auto& 入向 = 端点->入向外部关系组;
            const auto 父边 = std::ranges::find_if(入向, 是父边);
            if (父边 == 入向.end() || 父边->角色或顺序 != 0
                || (概念 == 类型根 && 父边->源节点 != 特征概念树)
                || std::find_if(std::next(父边), 入向.end(), 是父边) != 入向.end())
                throw S::结构冲突;
            for (const auto& 项 : 读.预期节点组) {
                const auto 已有 = std::ranges::find_if(请求.预期联合节点组,
                    [&](const auto& 原) { return 原.结构.节点 == 项.结构.节点; });
                if (已有 == 请求.预期联合节点组.end()) 请求.预期联合节点组.push_back(项);
                else if (!联合快照相等(*已有, 项)) throw S::前提已变化;
            }
            return std::move(读.信息->定义);
        };
        const auto 是普通整数 = [](const 特征概念信息& 定义) {
            const auto* 域 = std::get_if<区间组>(&定义.值域);
            return 定义.材料类型 == 特征概念材料物理类型::I64标量 && !定义.单位
                && 定义.比较规则 == 特征概念比较规则::I64数值
                && 定义.聚合规则 == 特征概念聚合规则::不自动聚合 && 域 && !域->empty();
        };
        const auto 命中 = [&](const 特征概念信息& 定义, std::int64_t 值) {
            return 准确值命中值域(定义.材料类型, 定义.值域, 新特征准确值{值}, 特征值服务_);
        };

        任务初建特征准备材料 准备{};
        std::map<稳定编码, std::size_t> 既有计数;
        const std::array<std::int64_t, 2> 首值组{初始状态, 0};
        for (std::size_t i = 0; i < 首值类型.size(); ++i) {
            const auto 类型根 = 首值类型[i];
            const auto 值 = 首值组[i];
            const auto 根定义 = 读概念(类型根, 类型根);
            if (!是普通整数(根定义) || !命中(根定义, 值)) return S::结构冲突;
            const 特征概念值域 准确域 = 区间组{{值, 值}};
            const std::vector<历史值命中物理记录> 首值记录{{{}, {}, {}, {}, 新特征准确值{值}, 1}};
            const auto 选中 = 查找最具体的历史包含概念(类型根, 首值记录, 特征值服务_, 特征概念服务_,
                历史I64准确域查找{类型根, 准确域, 根定义}, true);
            核同视图();
            if (!选中) return S::结构冲突;
            const auto 定义 = *选中 == 类型根 ? 根定义 : 读概念(*选中, 类型根);
            if (!是普通整数(定义) || !命中(定义, 值)) return S::结构冲突;
            if (定义.值域 == 准确域) {
                准备.最终概念[i] = *选中;
                ++既有计数[*选中];
            } else {
                基础组内节点引用 概念槽{};
                const auto 状态 = 特征概念服务_.准备任务初建I64单值概念(
                    视图, 类型根, *选中, 值, 请求, 概念槽);
                if (状态 != S::已读取) return 状态;
                准备.最终概念[i] = 概念槽;
            }
        }
        for (std::size_t i = 0; i < 因素类型.size(); ++i) {
            const auto 类型根 = 因素类型[i];
            const auto 定义 = 读概念(类型根, 类型根);
            const bool 合法 = i + 1 < 因素类型.size() ? 是普通整数(定义)
                : 定义.材料类型 == 特征概念材料物理类型::U64数组 && !定义.单位
                    && std::holds_alternative<特征概念全材料值域>(定义.值域)
                    && 定义.比较规则 == 特征概念比较规则::完整材料精确
                    && 定义.聚合规则 == 特征概念聚合规则::完整材料精确集合;
            if (!合法) return S::结构冲突;
            ++既有计数[类型根];
        }
        for (const auto& [概念, 数量] : 既有计数) {
            auto 封存 = 特征概念服务_.封存新增既有概念实例计数(视图, 概念, 数量);
            核同视图();
            if (封存.状态 == A::预期不符) return S::前提已变化;
            if (封存.状态 == A::资源失败) return S::资源失败;
            if (封存.状态 != A::已完成 || !封存.片段) return S::结构冲突;
            准备.既有计数片段组.push_back(std::move(*封存.片段));
            请求.只读预期.节点组.push_back({概念});
        }

        for (const auto 节点 : {节点类型字段, 特征节点类型, 特征概念字段, 当前值字段, 标准值字段,
                历史值命中记录字段, 历史值命中记录节点类型, 历史值记录准确值字段,
                历史值记录命中次数字段, 历史值记录所属特征字段, 实例历史聚合值域字段,
                值域节点类型, I64值域字段})
            请求.只读预期.节点组.push_back({节点});
        for (std::size_t i = 0; i < 首值组.size(); ++i) {
            const auto 值 = 首值组[i];
            const 基础组内节点引用 F{请求.新节点组.size()};
            const 基础组内节点引用 命中记录{F.索引 + 1}, 聚合域{F.索引 + 2};
            const auto 概念 = std::visit([](auto 项) -> 基础组内字段内容 { return 项; }, 准备.最终概念[i]);
            请求.新节点组.push_back({{{节点类型字段, 特征节点类型}, {特征概念字段, 概念},
                {当前值字段, 基础值{值}}, {标准值字段, 基础值{值}}, {历史值命中记录字段, 命中记录},
                {实例历史聚合值域字段, 聚合域}}});
            请求.新节点组.push_back({{{节点类型字段, 历史值命中记录节点类型},
                {历史值记录准确值字段, 基础值{值}}, {历史值记录命中次数字段, 基础值{std::int64_t{1}}},
                {历史值记录所属特征字段, F}}});
            请求.新节点组.push_back({{{节点类型字段, 值域节点类型},
                {I64值域字段, 基础值{std::vector<std::int64_t>{值, 值}}}}});
            准备.首值特征[i] = F;
        }
        for (const auto 类型根 : 因素类型) {
            准备.因素特征.push_back({请求.新节点组.size()});
            请求.新节点组.push_back({{{节点类型字段, 特征节点类型}, {特征概念字段, 类型根}}});
        }
        核同视图();
        材料 = std::move(准备);
        return S::已读取;
    } catch (S 状态) { return 会话 && 会话->读取().get() != &视图 ? S::前提已变化 : 状态; }
    catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
}

新开窗特征概念准备状态 新_特征类::准备开窗实例特征(const 基础持久视图& 视图,
    基础组内节点引用 场景, 基础组内节点引用 窗口, const 新开窗值准备材料& 值,
    const 新开窗特征概念准备材料& 概念, 基础节点组追加请求& 请求,
    std::array<基础组内节点引用, 9>& 特征组) const {
    using S = 新开窗特征概念准备状态;
    const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
    if (!会话) return S::未绑定;
    std::lock_guard 锁(新特征互斥);
    if (会话->读取().get() != &视图) return S::前提已变化;
    if (特征恢复所有者 != this || !结构已初始化()) return S::未绑定;

    const auto 原槽数 = 请求.新节点组.size();
    if (场景.索引 == 窗口.索引 || 场景.索引 >= 原槽数 || 窗口.索引 >= 原槽数)
        return S::输入拒绝;
    if (std::ranges::any_of(请求.追加外部关系组, [&](const auto& 边) {
            const auto* 源 = std::get_if<基础组内节点引用>(&边.源节点);
            return 源 && (源->索引 == 场景.索引 || 源->索引 == 窗口.索引)
                && 边.类型 == 基础外部关系类型::父子 && 边.角色或顺序 == 0;
        })) return S::输入拒绝;
    const auto 引用有效 = [&](const auto& 引用) {
        if (const auto* 节点 = std::get_if<稳定编码>(&引用)) return 有效(*节点) && 视图.结构().查询节点(*节点).has_value();
        const auto* 槽 = std::get_if<基础组内节点引用>(&引用);
        return 槽 && 槽->索引 < 原槽数 && 槽->索引 != 场景.索引 && 槽->索引 != 窗口.索引;
    };
    if (!有效(值.空U64) || !视图.结构().查询节点(值.空U64)
        || !std::ranges::all_of(值.身份值, 引用有效)
        || !std::ranges::all_of(概念.最终概念, 引用有效)) return S::结构不一致;

    const auto 转为字段 = [](const auto& 引用) {
        return std::visit([](auto 项) -> 基础组内字段内容 { return 项; }, 引用);
    };
    const auto 保留 = [&](稳定编码 节点) {
        auto& 组 = 请求.只读预期.节点组;
        if (std::ranges::find(组, 节点, &基础节点::编码) == 组.end()) 组.push_back({节点});
    };
    for (const auto 节点 : {节点类型字段, 特征节点类型, 特征概念字段, 值域节点类型,
            实例区间值字段, 实例历史聚合值域字段, 全材料值域字段, I64值域字段, 非I64值域字段,
            当前值字段, 标准值字段, 历史值命中记录字段, 历史值命中记录节点类型,
            历史值记录准确值字段, 历史值记录命中次数字段, 历史值记录所属特征字段, 值.空U64}) 保留(节点);
    for (const auto& 身份 : 值.身份值)
        if (const auto* 节点 = std::get_if<稳定编码>(&身份)) 保留(*节点);

    for (std::size_t i = 0; i < 特征组.size(); ++i) {
        const auto& 所属概念 = 概念.最终概念[i];
        if (const auto* 节点 = std::get_if<稳定编码>(&所属概念)) 保留(*节点);
        const 基础组内节点引用 F{请求.新节点组.size()};
        基础组内新节点 实例{{{节点类型字段, 特征节点类型}, {特征概念字段, 转为字段(所属概念)}}};
        基础组内新节点 值域{{{节点类型字段, 值域节点类型}}};
        if (i == 3 || i == 5) {
            实例.字段组.push_back({实例区间值字段, 基础组内节点引用{F.索引 + 1}});
            值域.字段组.push_back({全材料值域字段, 基础值{std::int64_t{1}}});
            请求.新节点组.push_back(std::move(实例));
        } else {
            const bool 是计数 = i == 2 || i == 4;
            基础组内字段内容 首值 = 值.空U64;
            if (i < 2) 首值 = 转为字段(值.身份值[i]);
            if (是计数) 首值 = 基础值{std::int64_t{0}};
            const 基础组内节点引用 命中{F.索引 + 1}, 聚合{F.索引 + 2};
            实例.字段组.push_back({当前值字段, 首值});
            实例.字段组.push_back({标准值字段, 首值});
            实例.字段组.push_back({历史值命中记录字段, 命中});
            实例.字段组.push_back({实例历史聚合值域字段, 聚合});
            请求.新节点组.push_back(std::move(实例));
            请求.新节点组.push_back({{{节点类型字段, 历史值命中记录节点类型},
                {历史值记录准确值字段, 首值}, {历史值记录命中次数字段, 基础值{std::int64_t{1}}},
                {历史值记录所属特征字段, F}}});
            if (是计数) 值域.字段组.push_back({I64值域字段, 基础值{std::vector<std::int64_t>{0, 0}}});
            else 值域.字段组.push_back({非I64值域字段, 首值});
        }
        请求.新节点组.push_back(std::move(值域));
        请求.追加外部关系组.push_back({i < 2 ? 场景 : 窗口, F, 基础外部关系类型::父子, 0});
        特征组[i] = F;
    }
    return 会话->读取().get() == &视图 ? S::已准备 : S::前提已变化;
}

基础持久状态 新_特征类::读取开窗候选首值(const 基础持久视图& 视图,
    const 基础节点组追加请求& 请求, const std::array<基础组内节点引用, 2>& 主体,
    const std::array<基础组内节点引用, 9>& 特征, std::array<新开窗候选首值, 7>& 输出) const {
    using S = 基础持久状态;
    const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
    if (!会话) return S::入口拒绝;
    std::lock_guard 锁(新特征互斥);
    if (会话->读取().get() != &视图) return S::前提已变化;
    if (特征恢复所有者 != this) return S::入口拒绝;
    const auto 槽有效 = [&](auto 槽) { return 槽.索引 < 请求.新节点组.size(); };
    if (!std::ranges::all_of(主体, 槽有效) || 主体[0].索引 == 主体[1].索引) return S::结构冲突;
    std::set<std::size_t> 已见{主体[0].索引, 主体[1].索引};
    std::array<新开窗候选首值, 7> 结果{};
    std::size_t 数量 = 0;
    for (std::size_t i = 0; i < 特征.size(); ++i) {
        const auto F = 特征[i];
        const auto E = 主体[i < 2 ? 0 : 1];
        if (!槽有效(F) || !已见.insert(F.索引).second) return S::结构冲突;
        std::size_t 父边数 = 0;
        for (const auto& 边 : 请求.追加外部关系组) {
            const auto* 目标 = std::get_if<基础组内节点引用>(&边.目标节点);
            if (边.类型 != 基础外部关系类型::父子 || !目标 || 目标->索引 != F.索引) continue;
            const auto* 源 = std::get_if<基础组内节点引用>(&边.源节点);
            if (边.角色或顺序 != 0 || !源 || 源->索引 != E.索引 || ++父边数 != 1) return S::结构冲突;
        }
        if (父边数 != 1) return S::结构冲突;
        const auto& 字段 = 请求.新节点组[F.索引].字段组;
        const auto 类型 = std::ranges::find(字段, 节点类型字段, &基础组内初始字段::字段节点);
        const auto* 类型节点 = 类型 == 字段.end() ? nullptr : std::get_if<稳定编码>(&类型->内容);
        if (!类型节点 || *类型节点 != 特征节点类型
            || std::ranges::count(字段, 节点类型字段, &基础组内初始字段::字段节点) != 1) return S::结构冲突;
        const auto 当前 = std::ranges::find(字段, 当前值字段, &基础组内初始字段::字段节点);
        if (i == 3 || i == 5) {
            if (当前 != 字段.end()) return S::结构冲突;
            continue;
        }
        if (当前 == 字段.end() || std::ranges::count(字段, 当前值字段, &基础组内初始字段::字段节点) != 1)
            return S::结构冲突;
        auto& 项 = 结果[数量++];
        项.特征 = F;
        项.持有者 = E;
        if (i == 2 || i == 4) {
            const auto* 值 = std::get_if<基础值>(&当前->内容);
            const auto* 整数 = 值 ? std::get_if<std::int64_t>(&值->材料) : nullptr;
            if (!整数) return S::结构冲突;
            项.准确值 = *整数;
        } else if (const auto* 节点 = std::get_if<稳定编码>(&当前->内容)) {
            if (!有效(*节点) || !视图.结构().查询节点(*节点)) return S::结构冲突;
            项.准确值 = *节点;
        } else {
            const auto* 槽 = std::get_if<基础组内节点引用>(&当前->内容);
            if (i >= 6 || !槽 || !槽有效(*槽) || 槽->索引 == F.索引
                || 槽->索引 == 主体[0].索引 || 槽->索引 == 主体[1].索引) return S::结构冲突;
            项.准确值 = *槽;
        }
    }
    if (会话->读取().get() != &视图) return S::前提已变化;
    输出 = 结果;
    return S::已读取;
}

namespace {
using 接收持久状态 = 基础持久状态;

基础联合节点快照 取接收节点快照(基础联合节点查询结果&& 批, 稳定编码 节点) {
    using B = 基础结构操作状态;
    if (批.状态 == B::资源失败) throw 接收持久状态::资源失败;
    if (批.状态 != B::已完成 || 批.节点组.size() != 1 || 批.节点组[0].查询节点 != 节点
        || !批.节点组[0].快照 || 批.节点组[0].快照->结构.节点.编码 != 节点)
        throw 接收持久状态::结构冲突;
    return std::move(*批.节点组[0].快照);
}

struct 接收顶层字段组 final {
    const 基础字段关系* 当前 = nullptr;
    const 基础字段关系* 标准 = nullptr;
    const 基础字段关系* 聚合 = nullptr;
    const 基础字段关系* 区间 = nullptr;
    std::vector<历史值命中物理记录> 命中;
};

稳定编码 接收字段引用(const 基础字段关系* 字段) {
    const auto* 节点 = 字段 ? std::get_if<稳定编码>(&字段->内容) : nullptr;
    if (!节点 || !有效(*节点)) throw 接收持久状态::结构冲突;
    return *节点;
}

接收顶层字段组 解码接收顶层字段(const 基础联合节点快照& F, const auto& 取节点,
    std::optional<稳定编码> 归组父 = {}) {
    接收顶层字段组 结果;
    std::set<稳定编码> 记录组;
    bool 有归组标记 = false;
    for (const auto& 字段 : F.结构.字段组) {
        const auto 键 = 字段.字段节点;
        if (键 == 归组子特征标记字段 && 归组父) {
            if (有归组标记 || 字段.内容 != 基础字段内容{基础值{std::int64_t{1}}})
                throw 接收持久状态::结构冲突;
            有归组标记 = true;
            continue;
        }
        if (键 == 历史值命中记录字段) {
            const auto 记录节点 = 接收字段引用(&字段);
            const auto& 记录快照 = 取节点(记录节点);
            const auto 记录 = 解码历史值命中记录(字段, 记录快照.结构);
            if (!记录 || 记录快照.结构.字段组.size() != 4
                || (记录->所属特征 != F.结构.节点.编码 && 记录->所属特征 != 归组父)
                || !记录组.insert(记录节点).second
                || std::ranges::find(记录快照.入向字段组, 字段) == 记录快照.入向字段组.end())
                throw 接收持久状态::结构冲突;
            结果.命中.push_back(*记录);
            continue;
        }
        if (键 == 节点类型字段 || 键 == 特征概念字段) continue;
        auto** 槽 = 键 == 当前值字段 ? &结果.当前
            : 键 == 标准值字段 ? &结果.标准
            : 键 == 实例历史聚合值域字段 ? &结果.聚合
            : 键 == 实例区间值字段 ? &结果.区间 : nullptr;
        if (!槽 || *槽) throw 接收持久状态::结构冲突;
        *槽 = &字段;
    }
    if (归组父 && !有归组标记) throw 接收持久状态::结构冲突;
    std::sort(结果.命中.begin(), 结果.命中.end(),
        [](const auto& 左, const auto& 右) { return 左.记录节点 < 右.记录节点; });
    return 结果;
}

特征概念值域 解码接收顶层聚合(const 基础节点结构& 结构, bool 整数) {
    std::vector<特征概念I64闭区间> 区间;
    std::vector<稳定编码> 成员;
    bool 有类型 = false;
    for (const auto& 字段 : 结构.字段组) {
        if (字段.字段节点 == 节点类型字段) {
            if (有类型 || 接收字段引用(&字段) != 值域节点类型) throw 接收持久状态::结构冲突;
            有类型 = true;
        } else if (整数 && 字段.字段节点 == I64值域字段) {
            const auto* 值 = std::get_if<基础值>(&字段.内容);
            const auto* 平铺 = 值 ? std::get_if<std::vector<std::int64_t>>(&值->材料) : nullptr;
            if (!区间.empty() || !平铺 || 平铺->empty() || 平铺->size() % 2 != 0)
                throw 接收持久状态::结构冲突;
            for (std::size_t i = 0; i < 平铺->size(); i += 2)
                区间.push_back({(*平铺)[i], (*平铺)[i + 1]});
        } else if (!整数 && 字段.字段节点 == 非I64值域字段) {
            成员.push_back(接收字段引用(&字段));
        } else {
            throw 接收持久状态::结构冲突;
        }
    }
    if (!有类型 || (整数 ? 区间.empty() : 成员.empty())) throw 接收持久状态::结构冲突;
    if (整数) return 区间;
    std::sort(成员.begin(), 成员.end());
    return 成员;
}
} // namespace

std::pair<基础持久状态, std::optional<新候选首收集合F证明>> 新_特征类::读取候选首收集合F(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选首收集合事实& 事实, const 新候选接收顶层特征材料& 顶层) const noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    const auto& 集合 = 顶层.特征组[2];
    if (!原视图 || !有效(事实.窗口) || !有效(事实.原消息) || !有效(事实.V0) || !有效(事实.V1)
        || 事实.V0 == 事实.V1 || 顶层.窗口 != 事实.窗口 || 顶层.原消息 != 事实.原消息
        || !有效(集合.特征) || !有效(集合.类型根) || !有效(集合.原特征概念)) return {S::入口拒绝, {}};
    std::shared_ptr<基础持久运行包> 会话;
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::入口拒绝, {}};
        std::lock_guard 锁(新特征互斥);
        if (特征恢复所有者 != this) return {S::入口拒绝, {}};
        const auto 基线 = 会话->核验候选基线(候选, 原视图);
        if (基线 != S::已读取) return {基线, {}};
        const auto 取原 = [&](稳定编码 节点) {
            return 取接收节点快照(原视图->结构().查询节点组完整结构({节点}), 节点);
        };
        const auto 取候选 = [&](稳定编码 节点) {
            auto [状态, 批] = 会话->读取候选节点组(候选, {节点});
            if (状态 != S::已读取) throw 状态;
            return 取接收节点快照(std::move(批), 节点);
        };
        const auto 原窗 = 取原(事实.窗口);
        const auto 现窗 = 取候选(事实.窗口);
        const auto 原 = 取原(集合.特征);
        auto 现 = 取候选(集合.特征);
        const auto 父 = std::ranges::find_if(原.入向外部关系组, [&](const auto& 边) {
            return 边.类型 == 基础外部关系类型::父子 && 边.角色或顺序 == 0 && 边.源节点 == 事实.窗口;
        });
        if (父 == 原.入向外部关系组.end() || std::ranges::count(原窗.出向外部关系组, *父) != 1
            || std::ranges::count(现窗.出向外部关系组, *父) != 1) throw S::结构冲突;
        const auto [前状态, 前概念] = 解码恢复顶层特征头(原, 集合.特征, &*父);
        const auto [后状态, 后概念] = 解码恢复顶层特征头(现, 集合.特征, &*父);
        if (前状态 != B::已完成 || 后状态 != B::已完成
            || 前概念 != 集合.原特征概念 || 后概念 != 前概念) throw S::结构冲突;
        const auto 旧字段 = 解码接收顶层字段(原, 取原);
        const auto 新字段 = 解码接收顶层字段(现, 取候选);
        if (接收字段引用(旧字段.当前) != 事实.V0 || 接收字段引用(旧字段.标准) != 事实.V0
            || 接收字段引用(新字段.当前) != 事实.V1 || 接收字段引用(新字段.标准) != 事实.V0
            || *旧字段.标准 != *新字段.标准 || 旧字段.当前->编码 != 新字段.当前->编码)
            throw S::结构冲突;
        const 新特征准确值 空{事实.V0}, 首值{事实.V1};
        if (旧字段.命中.size() != 1 || 旧字段.命中.front().值 != 空 || 旧字段.命中.front().命中次数 != 1
            || 新字段.命中.size() != 2 || !std::ranges::any_of(新字段.命中, [&](const auto& 项) {
                const auto& 旧 = 旧字段.命中.front();
                return 项.记录节点 == 旧.记录节点 && 项.持有字段关系 == 旧.持有字段关系
                    && 项.命中次数字段关系 == 旧.命中次数字段关系 && 项.值 == 空 && 项.命中次数 == 1;
            }) || !std::ranges::any_of(新字段.命中, [&](const auto& 项) {
                return 项.记录节点 == 集合.本次命中记录 && 项.值 == 首值 && 项.命中次数 == 1;
            })) throw S::结构冲突;
        std::vector<稳定编码> 历史域{事实.V0, 事实.V1};
        std::sort(历史域.begin(), 历史域.end());
        if (解码接收顶层聚合(取原(接收字段引用(旧字段.聚合)).结构, false)
                != 特征概念值域{std::vector<稳定编码>{事实.V0}}
            || 解码接收顶层聚合(取候选(接收字段引用(新字段.聚合)).结构, false)
                != 特征概念值域{历史域}) throw S::结构冲突;
        const auto 原概念字段 = std::ranges::find(原.结构.字段组, 特征概念字段, &基础字段关系::字段节点);
        const auto 现概念字段 = std::ranges::find(现.结构.字段组, 特征概念字段, &基础字段关系::字段节点);
        if (原概念字段 == 原.结构.字段组.end() || 现概念字段 == 现.结构.字段组.end()
            || *原概念字段 != *现概念字段) throw S::结构冲突;
        const auto 末次 = 会话->核验候选基线(候选, 原视图);
        if (末次 != S::已读取) return {末次, {}};
        return {S::已读取, 新候选首收集合F证明{集合.特征, 集合.类型根, 前概念, *现概念字段, std::move(现)}};
    } catch (S 状态) { return {会话 && 会话->读取() != 原视图 ? S::前提已变化 : 状态, {}}; }
    catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (const std::length_error&) { return {S::资源失败, {}}; }
    catch (...) { return {S::结构冲突, {}}; }
}

基础持久状态 新_特征类::准备候选首收集合F改挂(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选首收集合事实& 事实, const 新候选首收集合F证明& 特征,
    const 新候选首收集合FC材料& 概念, 基础节点组追加请求& 请求) const noexcept {
    return 核验候选首收集合F改挂(原视图, 候选, 事实, 特征, 概念, &请求);
}

基础持久状态 新_特征类::读取候选首收集合F改挂(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选首收集合事实& 事实, const 新候选首收集合F证明& 特征,
    const 新候选首收集合FC材料& 概念) const noexcept {
    return 核验候选首收集合F改挂(原视图, 候选, 事实, 特征, 概念, nullptr);
}

基础持久状态 新_特征类::核验候选首收集合F改挂(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选首收集合事实& 事实, const 新候选首收集合F证明& 特征,
    const 新候选首收集合FC材料& 概念, 基础节点组追加请求* 准备请求) const noexcept {
    using S = 基础持久状态;
    if (!原视图 || !有效(概念.最终概念) || 特征.类型根 != 概念.类型根
        || 特征.原概念 != 概念.原空概念 || 特征.特征 != 特征.实际特征.结构.节点.编码)
        return S::入口拒绝;
    std::shared_ptr<基础持久运行包> 会话;
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return S::入口拒绝;
        std::lock_guard 锁(新特征互斥);
        if (特征恢复所有者 != this) return S::入口拒绝;
        const auto 取候选 = [&](稳定编码 节点) {
            auto [状态, 批] = 会话->读取候选节点组(候选, {节点});
            if (状态 != S::已读取) throw 状态;
            return 取接收节点快照(std::move(批), 节点);
        };
        const auto 基线 = 会话->核验候选基线(候选, 原视图);
        if (基线 != S::已读取) return 基线;
        const auto 实际 = 取候选(特征.特征);
        auto 期望字段 = 特征.实际特征.结构.字段组;
        const auto 关系 = std::ranges::find(期望字段, 特征.原概念字段);
        if (关系 == 期望字段.end() || 关系->字段节点 != 特征概念字段
            || 关系->内容 != 基础字段内容{特征.原概念}) throw S::结构冲突;
        if (!准备请求) 关系->内容 = 概念.最终概念;
        if (实际.结构.字段组 != 期望字段 || 实际.入向字段组 != 特征.实际特征.入向字段组
            || 实际.入向外部关系组 != 特征.实际特征.入向外部关系组
            || 实际.出向外部关系组 != 特征.实际特征.出向外部关系组) throw S::结构冲突;
        const auto 字段 = 解码接收顶层字段(实际, 取候选);
        if (接收字段引用(字段.当前) != 事实.V1 || 接收字段引用(字段.标准) != 事实.V0
            || 字段.命中.size() != 2) throw S::结构冲突;
        for (const auto 值 : {事实.V0, 事实.V1}) {
            if (std::ranges::count_if(字段.命中, [&](const auto& 项) {
                    return 项.值 == 新特征准确值{值} && 项.命中次数 == 1;
                }) != 1) throw S::结构冲突;
        }
        std::vector<稳定编码> 历史域{事实.V0, 事实.V1};
        std::sort(历史域.begin(), 历史域.end());
        if (解码接收顶层聚合(取候选(接收字段引用(字段.聚合)).结构, false)
            != 特征概念值域{历史域}) throw S::结构冲突;
        const auto 末次 = 会话->核验候选基线(候选, 原视图);
        if (末次 != S::已读取) return 末次;
        if (准备请求) {
            准备请求->预期联合节点组.push_back(实际);
            if (特征.原概念 != 概念.最终概念)
                准备请求->替换字段组.push_back({特征.原概念字段.编码, 概念.最终概念});
        }
        return S::已读取;
    } catch (S 状态) { return 会话 && 会话->读取() != 原视图 ? S::前提已变化 : 状态; }
    catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::结构冲突; }
}

新候选接收顶层特征结果 新_特征类::采用候选接收顶层特征(
    const std::shared_ptr<const 基础持久视图>& 原视图,
    基础持久追加候选& 候选, const 新候选接收顶层特征输入& 输入) const noexcept {
    using S = 基础持久状态;
    using A = 基础节点组追加状态;
    using B = 基础结构操作状态;
    using M = 特征概念材料物理类型;
    using C = 特征概念比较规则;
    using G = 特征概念聚合规则;
    constexpr std::array 类型{M::I64标量, M::UTF8字符串, M::U64数组};
    constexpr std::array 比较{C::I64数值, C::完整材料精确, C::消息集合身份判等};
    constexpr std::array 聚合规则{G::I64连续值归组, G::完整材料精确集合, G::完整材料精确集合};
    constexpr auto 上限 = (std::numeric_limits<std::int64_t>::max)();
    if (!原视图 || !有效(输入.窗口) || !有效(输入.原消息) || !有效(输入.原集合值) || 输入.正文.empty())
        return {S::入口拒绝};
    std::shared_ptr<基础持久运行包> 会话;
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::入口拒绝};
        const auto 确认候选 = [&] {
            const auto 状态 = 会话->核验候选基线(候选, 原视图);
            if (状态 != S::已读取) throw 状态;
        };
        确认候选();
        const auto& 数据 = 原视图->结构();
        const auto 原节点存在 = [&](稳定编码 节点) {
            const auto 读取 = 数据.查询完整节点结构(节点);
            if (读取.状态 == B::节点不存在) return false;
            if (读取.状态 == B::资源失败) throw S::资源失败;
            if (读取.状态 != B::已完成 || !读取.结构 || 读取.结构->节点.编码 != 节点)
                throw S::结构冲突;
            return true;
        };
        if (原节点存在(输入.原消息)) return {S::入口拒绝};
        const auto 码 = [](const 新候选接收值引用& 值) {
            return std::visit([](const auto& 项) {
                if constexpr (std::is_same_v<std::decay_t<decltype(项)>, 稳定编码>) return 项;
                else return 项.编码();
            }, 值);
        };
        const auto 正文 = 码(输入.正文值), 集合 = 码(输入.接收集合值);
        if (!有效(正文) || !有效(集合) || 正文 == 集合) return {S::入口拒绝};
        std::array<新持久状态来源特征, 3> 原特征;
        std::set<稳定编码> 特征身份, 类型身份;
        for (std::size_t i = 0; i < 原特征.size(); ++i) {
            const auto& 项 = 输入.特征组[i];
            if (!有效(项.特征) || !有效(项.类型根) || !特征身份.insert(项.特征).second
                || !类型身份.insert(项.类型根).second) return {S::入口拒绝};
            auto& 原 = 原特征[i];
            const auto 状态 = 读取持久状态来源特征(*原视图, 项.特征, 原);
            if (状态 == S::前提已变化 || 状态 == S::资源失败) throw 状态;
            if (状态 != S::已读取 || 原.存在 != 输入.窗口 || 原.类型根 != 项.类型根
                || 原.材料类型 != 类型[i]) throw S::结构冲突;
            const auto 规则 = 特征概念服务_.读取特征概念定义保护(原.当前概念);
            if (规则.前提已变化) throw S::前提已变化;
            if (规则.状态 == B::资源失败) throw S::资源失败;
            if (规则.状态 != B::已完成 || !规则.信息 || 规则.信息->类型根 != 项.类型根
                || 规则.信息->定义.材料类型 != 类型[i] || 规则.信息->定义.比较规则 != 比较[i]
                || 规则.信息->定义.聚合规则 != 聚合规则[i]) throw S::结构冲突;
        }

        std::lock_guard 锁(新特征互斥);
        确认候选();
        if (特征恢复所有者 != this) throw S::入口拒绝;
        const auto 值键 = 读取恢复特征值结构(*原视图);
        if (值键.状态 == 新特征值保护读取状态::资源失败) throw S::资源失败;
        if (值键.状态 != 新特征值保护读取状态::已读取) throw S::结构冲突;
        std::map<稳定编码, 基础联合节点快照> 原缓存, 候选缓存;
        const auto 取原 = [&](稳定编码 节点) -> const 基础联合节点快照& {
            if (const auto 项 = 原缓存.find(节点); 项 != 原缓存.end()) return 项->second;
            return 原缓存.emplace(节点, 取接收节点快照(数据.查询节点组完整结构({节点}), 节点)).first->second;
        };
        const auto 取候选 = [&](稳定编码 节点) -> const 基础联合节点快照& {
            if (const auto 项 = 候选缓存.find(节点); 项 != 候选缓存.end()) return 项->second;
            auto [状态, 批] = 会话->读取候选节点组(候选, {节点});
            if (状态 == S::资源失败) throw 状态;
            if (状态 != S::已读取) throw S::结构冲突;
            return 候选缓存.emplace(节点, 取接收节点快照(std::move(批), 节点)).first->second;
        };
        const auto 核原结构 = [&](稳定编码 节点) -> const 基础联合节点快照& {
            const auto& 原 = 取原(节点);
            if (!联合快照相等(原, 取候选(节点))) throw S::结构冲突;
            return 原;
        };
        const auto 解码材料 = [&](const 基础联合节点快照& 快照, 材料物理类型 物理类型) {
            auto 值 = 新_特征值类::解码特征值快照(快照.结构, 值键.解码结构());
            if (快照.结构.字段组.size() != 3 || 值.状态 != 新特征值快照解码状态::已解码
                || !值.信息 || 值.信息->物理类型 != 物理类型 || 值.信息->节点 != 快照.结构.节点.编码)
                throw S::结构冲突;
            return std::move(值.信息->材料);
        };
        const auto 解码集合 = [&](const 基础联合节点快照& 快照) {
            auto 成员 = std::get<std::vector<std::uint64_t>>(解码材料(快照, 材料物理类型::U64数组));
            if (!std::is_sorted(成员.begin(), 成员.end()) || std::adjacent_find(成员.begin(), 成员.end()) != 成员.end()
                || (!成员.empty() && 成员.front() == 0)) throw S::结构冲突;
            return 成员;
        };
        const auto 旧成员 = 解码集合(取原(输入.原集合值));
        auto 新成员 = 旧成员;
        const auto 插入 = std::lower_bound(新成员.begin(), 新成员.end(), 输入.原消息.值);
        if (插入 != 新成员.end() && *插入 == 输入.原消息.值) throw S::结构冲突;
        新成员.insert(插入, 输入.原消息.值);
        if (!std::ranges::equal(新成员, 输入.完整集合成员, {},
                std::identity{}, &稳定编码::值)
            || 解码集合(取候选(集合)) != 新成员
            || 解码材料(取候选(正文), 材料物理类型::UTF8字符串) != 新特征值材料{std::string(输入.正文)})
            throw S::结构冲突;
        const auto* 旧计数 = 原特征[0].当前值 ? std::get_if<std::int64_t>(&*原特征[0].当前值) : nullptr;
        if (!旧计数 || *旧计数 < 0 || static_cast<std::uint64_t>(*旧计数) != 旧成员.size()
            || 原特征[2].当前值 != 新特征准确值{输入.原集合值}) throw S::结构冲突;
        if (*旧计数 == 上限) throw S::入口拒绝;

        基础节点组追加请求 写入;
        std::vector<基础候选节点凭据> 凭据;
        for (const auto* 引用 : {&输入.正文值, &输入.接收集合值}) {
            const auto 节点 = 码(*引用);
            const auto* 前段 = std::get_if<基础候选节点凭据>(引用);
            if (原节点存在(节点)) {
                if (前段 || 取原(节点).结构.字段组 != 取候选(节点).结构.字段组)
                    throw S::结构冲突;
            } else {
                if (!前段) throw S::入口拒绝;
                凭据.push_back(*前段);
            }
        }
        const auto 准确内容 = [](const 新特征准确值& 值) -> 基础字段内容 {
            if (const auto* 整数 = std::get_if<std::int64_t>(&值)) return 基础值{*整数};
            return std::get<稳定编码>(值);
        };
        const auto 组内内容 = [](const 基础字段内容& 内容) {
            return std::visit([](const auto& 值) -> 基础组内字段内容 { return 值; }, 内容);
        };
        const auto 取准确值 = [](const 基础字段关系* 字段) -> std::optional<新特征准确值> {
            if (!字段) return {};
            auto 值 = 解码准确值(*字段);
            if (!值) throw S::结构冲突;
            return 值;
        };
        const std::array<新特征准确值, 3> 新值{*旧计数 + 1, 正文, 集合};
        struct 写入预期 final {
            接收顶层字段组 原;
            新特征准确值 标准;
            std::optional<基础组内节点引用> 新记录槽, 新聚合槽;
            稳定编码 活动记录;
            特征概念值域 聚合;
        };
        std::array<写入预期, 3> 预期;
        std::set<稳定编码> 聚合节点;
        for (std::size_t i = 0; i < 预期.size(); ++i) {
            const auto F = 输入.特征组[i].特征;
            auto& 项 = 预期[i];
            项.原 = 解码接收顶层字段(核原结构(F), 核原结构);
            const auto& 原 = 项.原;
            const auto 旧现值 = 取准确值(原.当前), 旧标准 = 取准确值(原.标准);
            if (旧现值 != 原特征[i].当前值 || static_cast<bool>(旧标准) != static_cast<bool>(旧现值)
                || static_cast<bool>(原.聚合) != static_cast<bool>(旧现值)
                || 原.命中.empty() == static_cast<bool>(旧现值) || (!旧现值 && i != 1))
                throw S::结构冲突;
            if (原.区间) {
                if (i != 1 || 读取值域节点(接收字段引用(原.区间), 类型[i], 数据)
                        != 特征概念值域{特征概念全材料值域{}})
                    throw S::结构冲突;
                (void)核原结构(接收字段引用(原.区间));
            } else if (!旧现值) throw S::结构冲突;

            std::set<新特征准确值> 不同值;
            std::set<std::string> 历史正文;
            std::set<std::vector<std::uint64_t>> 历史集合;
            std::int64_t 标准次数 = 0, 最高次数 = 0;
            for (const auto& 记录 : 原.命中) {
                if (!不同值.insert(记录.值).second) throw S::结构冲突;
                最高次数 = (std::max)(最高次数, 记录.命中次数);
                if (记录.值 == 旧标准) 标准次数 = 记录.命中次数;
                if (i == 0) {
                    const auto* n = std::get_if<std::int64_t>(&记录.值);
                    if (!n || *n < 0 || *n > *旧计数) throw S::结构冲突;
                    continue;
                }
                const auto* 节点 = std::get_if<稳定编码>(&记录.值);
                if (!节点 || !有效(*节点) || 取原(*节点).结构.字段组 != 取候选(*节点).结构.字段组)
                    throw S::结构冲突;
                if (i == 1) {
                    auto 文字 = std::get<std::string>(解码材料(取原(*节点), 材料物理类型::UTF8字符串));
                    if ((文字 == 输入.正文 && *节点 != 正文) || !历史正文.insert(std::move(文字)).second)
                        throw S::结构冲突;
                } else {
                    auto 成员 = 解码集合(取原(*节点));
                    if (!std::includes(旧成员.begin(), 旧成员.end(), 成员.begin(), 成员.end())
                        || !历史集合.insert(std::move(成员)).second) throw S::结构冲突;
                }
            }
            if (旧现值 && (!不同值.contains(*旧现值) || !标准次数 || 标准次数 != 最高次数))
                throw S::结构冲突;

            std::vector<历史值命中物理记录> 计算记录 = 原.命中;
            const auto 活动 = std::ranges::find(计算记录, 新值[i], &历史值命中物理记录::值);
            std::int64_t 本次次数 = 1;
            if (活动 != 计算记录.end()) {
                if (i != 1) throw S::结构冲突;
                if (活动->命中次数 == 上限) throw S::入口拒绝;
                本次次数 = ++活动->命中次数;
                项.活动记录 = 活动->记录节点;
                写入.替换字段组.push_back({活动->命中次数字段关系, 基础值{本次次数}});
            } else {
                项.新记录槽 = 基础组内节点引用{写入.新节点组.size()};
                写入.新节点组.push_back({{{节点类型字段, 历史值命中记录节点类型},
                    {历史值记录准确值字段, 组内内容(准确内容(新值[i]))},
                    {历史值记录命中次数字段, 基础值{本次次数}}, {历史值记录所属特征字段, F}}});
                写入.追加字段组.push_back({F, 历史值命中记录字段, *项.新记录槽});
                计算记录.push_back({{}, F, {}, {}, 新值[i], 本次次数});
            }
            项.标准 = !旧标准 || 本次次数 > 标准次数 ? 新值[i] : *旧标准;
            const auto 写准确字段 = [&](const 基础字段关系* 原字段, 稳定编码 键,
                const std::optional<新特征准确值>& 旧值, const 新特征准确值& 值) {
                if (旧值 == 值) return;
                auto 内容 = 准确内容(值);
                if (原字段) 写入.替换字段组.push_back({原字段->编码, std::move(内容)});
                else 写入.追加字段组.push_back({F, 键, 组内内容(内容)});
            };
            写准确字段(原.当前, 当前值字段, 旧现值, 新值[i]);
            写准确字段(原.标准, 标准值字段, 旧标准, 项.标准);

            auto 新聚合 = 历史记录形成有限值域(类型[i], 计算记录);
            if (!新聚合) throw S::结构冲突;
            项.聚合 = std::move(*新聚合);
            if (!原.聚合) {
                项.新聚合槽 = 基础组内节点引用{写入.新节点组.size()};
                写入.新节点组.push_back({{{节点类型字段, 值域节点类型}, {非I64值域字段, 正文}}});
                写入.追加字段组.push_back({F, 实例历史聚合值域字段, *项.新聚合槽});
                continue;
            }
            const auto 节点 = 接收字段引用(原.聚合);
            const auto& 域 = 核原结构(节点);
            const auto 旧聚合 = 历史记录形成有限值域(类型[i], 原.命中);
            if (!聚合节点.insert(节点).second || !旧聚合
                || 解码接收顶层聚合(域.结构, i == 0) != *旧聚合) throw S::结构冲突;
            std::vector<稳定编码> 域字段;
            for (const auto& 字段 : 域.结构.字段组) 域字段.push_back(字段.编码);
            const auto 闭包 = 数据.检查节点结构引用闭包({节点}, 域字段, {}, {原.聚合->编码});
            if (闭包 == B::资源失败) throw S::资源失败;
            if (闭包 != B::已完成) throw S::结构冲突;
            if (*旧聚合 == 项.聚合) continue;
            if (i == 0) {
                std::vector<std::int64_t> 平铺;
                for (const auto& 区间 : std::get<std::vector<特征概念I64闭区间>>(项.聚合)) {
                    平铺.push_back(区间.下界);
                    平铺.push_back(区间.上界);
                }
                const auto 字段 = std::ranges::find(域.结构.字段组, I64值域字段, &基础字段关系::字段节点);
                写入.替换字段组.push_back({字段->编码, 基础值{std::move(平铺)}});
            } else {
                const auto& 旧值组 = std::get<std::vector<稳定编码>>(*旧聚合);
                const auto& 新值组 = std::get<std::vector<稳定编码>>(项.聚合);
                if (!std::includes(新值组.begin(), 新值组.end(), 旧值组.begin(), 旧值组.end())) throw S::结构冲突;
                for (const auto 值 : 新值组)
                    if (!std::binary_search(旧值组.begin(), 旧值组.end(), 值))
                        写入.追加字段组.push_back({节点, 非I64值域字段, 值});
            }
        }

        for (const auto& [节点, 快照] : 候选缓存) 写入.预期联合节点组.push_back(快照);
        确认候选();
        const auto [封存, 片段] = 会话->封存候选片段(候选, 写入, 凭据);
        if (封存 == A::资源失败) throw S::资源失败;
        if (封存 != A::已完成 || !片段) throw S::结构冲突;
        const auto 应用 = 会话->追加候选阶段(候选, std::span{&*片段, 1});
        if (应用 == A::资源失败) throw S::资源失败;
        if (应用 != A::已完成) throw S::结构冲突;
        const auto 取凭据 = [&](基础组内节点引用 槽) {
            const auto [状态, 结果] = 会话->读取候选新节点(候选, *片段, 槽.索引);
            if (状态 == A::资源失败) throw S::资源失败;
            if (状态 != A::已完成 || !结果 || !有效(结果->编码())) throw S::结构冲突;
            return *结果;
        };
        const auto 计数命中 = 取凭据(*预期[0].新记录槽);
        候选缓存.clear();
        std::array<新候选接收顶层特征读回, 3> 读回;
        for (std::size_t i = 0; i < 读回.size(); ++i) {
            const auto F = 输入.特征组[i].特征;
            (void)核原结构(原特征[i].当前概念);
            (void)核原结构(原特征[i].类型根);
            const auto& 项 = 预期[i];
            const auto& 前 = 取原(F);
            const auto& 后 = 取候选(F);
            const auto& 原 = 项.原;
            const auto 实际 = 解码接收顶层字段(后, 取候选);
            if (后.入向外部关系组 != 前.入向外部关系组 || 后.出向外部关系组 != 前.出向外部关系组
                || static_cast<bool>(实际.区间) != static_cast<bool>(原.区间)
                || (原.区间 && *实际.区间 != *原.区间)
                || 取准确值(实际.当前) != 新值[i] || 取准确值(实际.标准) != 项.标准
                || (原.当前 && 实际.当前->编码 != 原.当前->编码)
                || (原.标准 && 实际.标准->编码 != 原.标准->编码))
                throw S::结构冲突;
            for (const auto& 字段 : 前.结构.字段组)
                if ((字段.字段节点 == 节点类型字段 || 字段.字段节点 == 特征概念字段)
                    && std::ranges::find(后.结构.字段组, 字段) == 后.结构.字段组.end())
                    throw S::结构冲突;
            const auto 实际域节点 = 接收字段引用(实际.聚合);
            const auto 应有域节点 = 项.新聚合槽 ? 取凭据(*项.新聚合槽).编码() : 接收字段引用(原.聚合);
            const auto& 域快照 = 取候选(实际域节点);
            auto 实际域 = 解码接收顶层聚合(域快照.结构, i == 0);
            if (实际域节点 != 应有域节点 || 实际域 != 项.聚合 || (原.聚合 && *实际.聚合 != *原.聚合))
                throw S::结构冲突;
            if (原.聚合) {
                for (const auto& 字段 : 取原(应有域节点).结构.字段组) {
                    const auto& 域字段 = 域快照.结构.字段组;
                    const auto 读回字段 = std::ranges::lower_bound(域字段, 字段.编码.值, {},
                        [](const auto& 项) { return 项.编码.值; });
                    if (读回字段 == 域字段.end() || 读回字段->编码 != 字段.编码
                        || 读回字段->字段节点 != 字段.字段节点 || 读回字段->所属节点 != 字段.所属节点
                        || (字段.字段节点 != I64值域字段 && 读回字段->内容 != 字段.内容))
                        throw S::结构冲突;
                }
            }
            std::optional<基础候选节点凭据> 活动凭据;
            if (项.新记录槽) 活动凭据 = i == 0 ? 计数命中 : 取凭据(*项.新记录槽);
            const auto 活动 = 活动凭据 ? 活动凭据->编码() : 项.活动记录;
            std::vector<新候选接收顶层命中> 命中;
            bool 找到活动 = false;
            for (const auto& 记录 : 实际.命中) {
                const auto 旧 = std::ranges::lower_bound(原.命中, 记录.记录节点.值, {},
                    [](const auto& 项) { return 项.记录节点.值; });
                const bool 本次 = 记录.记录节点 == 活动;
                if (本次) 找到活动 = true;
                if (旧 == 原.命中.end() || 旧->记录节点 != 记录.记录节点) {
                    if (!本次 || !项.新记录槽 || 记录.值 != 新值[i] || 记录.命中次数 != 1) throw S::结构冲突;
                } else if (记录.值 != 旧->值 || 记录.持有字段关系 != 旧->持有字段关系
                    || 记录.命中次数字段关系 != 旧->命中次数字段关系
                    || 记录.命中次数 != 旧->命中次数 + (本次 ? 1 : 0)) {
                    throw S::结构冲突;
                }
                if (const auto* 值节点 = std::get_if<稳定编码>(&记录.值);
                    值节点 && 记录.值 != 新值[i]
                    && 取候选(*值节点).结构.字段组 != 取原(*值节点).结构.字段组)
                    throw S::结构冲突;
                命中.push_back({记录.记录节点, 记录.值, 记录.命中次数});
            }
            if (!找到活动 || 命中.size() != 原.命中.size() + (项.新记录槽 ? 1 : 0)) throw S::结构冲突;
            读回[i] = {F, 输入.特征组[i].类型根, 原特征[i].当前概念, 原特征[i].当前值,
                *取准确值(实际.当前), *取准确值(实际.标准), 原特征[i].当前值 != 新值[i],
                活动, std::move(命中), std::move(实际域),
                项.新记录槽 ? std::optional{项.新记录槽->索引} : std::nullopt, std::move(活动凭据)};
        }
        if (解码集合(取候选(集合)) != 新成员
            || 解码材料(取候选(正文), 材料物理类型::UTF8字符串) != 新特征值材料{std::string(输入.正文)})
            throw S::结构冲突;
        确认候选();
        return {S::已读取, 新候选接收顶层特征材料{输入.窗口, 输入.原消息, std::move(读回),
            *片段, 预期[0].新记录槽->索引, 计数命中}};
    } catch (S 状态) {
        return {会话 && 会话->读取() != 原视图 ? S::前提已变化 : 状态};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::结构冲突}; }
}

namespace {
std::int64_t 接收归组计数(const 新特征准确值& 值) {
    const auto* 整数 = std::get_if<std::int64_t>(&值);
    if (!整数 || *整数 < 0) throw 接收持久状态::结构冲突;
    return *整数;
}

std::int64_t 计算接收计数相似度(std::int64_t 左, std::int64_t 右) noexcept {
    constexpr std::int64_t 满分 = 10000;
    if (左 == 右) return 满分;
    const auto 最大值 = (std::max)(左, 右);
    const auto 差 = 最大值 - (std::min)(左, 右);
    std::int64_t 下界 = 0, 上界 = 满分;
    // 以 ceil(q * 最大值 / 满分) 比较比例，避免求宽乘积。
    while (下界 < 上界) {
        const auto 商 = 下界 + (上界 - 下界 + 1) / 2;
        const auto 所需差 = (最大值 / 满分) * 商 + ((最大值 % 满分) * 商 + 满分 - 1) / 满分;
        if (所需差 <= 差) 下界 = 商;
        else 上界 = 商 - 1;
    }
    return 满分 - 下界;
}

std::vector<新候选接收顶层命中> 投影接收命中(const 接收顶层字段组& 字段) {
    std::vector<新候选接收顶层命中> 结果;
    结果.reserve(字段.命中.size());
    for (const auto& 项 : 字段.命中) 结果.push_back({项.记录节点, 项.值, 项.命中次数});
    return 结果;
}

特征概念值域 重算接收计数组域(const std::vector<新候选接收顶层命中>& 命中) {
    std::vector<历史值命中物理记录> 记录;
    记录.reserve(命中.size());
    for (const auto& 项 : 命中) 记录.push_back({项.记录, {}, {}, {}, 项.值, 项.次数});
    auto 域 = 历史记录形成有限值域(特征概念材料物理类型::I64标量, 记录);
    if (!域) throw 接收持久状态::结构冲突;
    return std::move(*域);
}
} // namespace

新候选接收归组结果 新_特征类::准备候选接收特征归组(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选接收顶层特征材料& 顶层) const noexcept {
    using S = 基础持久状态;
    using A = 基础节点组追加状态;
    using B = 基础结构操作状态;
    using G = 新候选接收归组状态;
    using M = 特征概念材料物理类型;
    constexpr std::array 材料类型组{M::I64标量, M::UTF8字符串, M::U64数组};
    constexpr std::int64_t 阈值 = 9000;
    if (!原视图 || !有效(顶层.窗口) || !有效(顶层.原消息)) return {S::入口拒绝};
    std::shared_ptr<基础持久运行包> 会话;
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::入口拒绝};
        const auto 核候选 = [&] {
            const auto 状态 = 会话->核验候选基线(候选, 原视图);
            if (状态 != S::已读取) throw 状态;
        };
        核候选();
        std::lock_guard 锁(新特征互斥);
        if (特征恢复所有者 != this) throw S::入口拒绝;
        const auto& 数据 = 原视图->结构();
        const auto 核槽 = [&](std::size_t 槽, 稳定编码 编码) {
            const auto [状态, 凭据] = 会话->读取候选新节点(候选, 顶层.原片段, 槽);
            if (状态 == A::资源失败) throw S::资源失败;
            if (状态 != A::已完成 || !凭据 || !有效(编码) || 凭据->编码() != 编码)
                throw S::结构冲突;
        };
        核槽(顶层.数量命中局部槽, 顶层.数量命中凭据.编码());
        std::map<稳定编码, 基础联合节点快照> 原缓存, 候选缓存;
        const auto 取原 = [&](稳定编码 节点) -> const 基础联合节点快照& {
            if (const auto 项 = 原缓存.find(节点); 项 != 原缓存.end()) return 项->second;
            return 原缓存.emplace(节点, 取接收节点快照(数据.查询节点组完整结构({节点}), 节点)).first->second;
        };
        const auto 取候选 = [&](稳定编码 节点) -> const 基础联合节点快照& {
            if (const auto 项 = 候选缓存.find(节点); 项 != 候选缓存.end()) return 项->second;
            auto [状态, 批] = 会话->读取候选节点组(候选, {节点});
            if (状态 == S::资源失败) throw 状态;
            if (状态 != S::已读取) throw S::结构冲突;
            return 候选缓存.emplace(节点, 取接收节点快照(std::move(批), 节点)).first->second;
        };
        const auto 取准确值 = [](const 基础字段关系* 字段) -> std::optional<新特征准确值> {
            if (!字段) return {};
            auto 值 = 解码准确值(*字段);
            if (!值) throw S::结构冲突;
            return 值;
        };
        const auto 取唯一字段 = [](const 基础联合节点快照& 快照, 稳定编码 键) {
            const 基础字段关系* 结果 = nullptr;
            for (const auto& 字段 : 快照.结构.字段组) {
                if (字段.字段节点 != 键) continue;
                if (结果) throw S::结构冲突;
                结果 = &字段;
            }
            return 结果;
        };
        const auto 核类型 = [&](稳定编码 概念, 稳定编码 类型根, M 类型) {
            const auto [状态, 实际根, 直接引用] = 特征概念服务_.读取恢复特征类型头(*原视图, 概念);
            if (状态 == B::资源失败) throw S::资源失败;
            if (状态 != B::已完成 || 直接引用 || 实际根 != 类型根) throw S::结构冲突;
            const auto 定义 = 特征概念服务_.读取特征概念定义保护(概念);
            if (定义.前提已变化) throw S::前提已变化;
            if (定义.状态 == B::资源失败) throw S::资源失败;
            if (定义.状态 != B::已完成 || !定义.信息 || 定义.信息->定义.材料类型 != 类型)
                throw S::结构冲突;
            return std::pair{定义.信息->定义.比较规则, 定义.信息->定义.聚合规则};
        };
        std::optional<新特征值快照解码结构> 值结构;
        const auto 核子值材料 = [&](const 新特征准确值& 值, 材料物理类型 类型) {
            const auto* 节点 = std::get_if<稳定编码>(&值);
            if (!节点 || !有效(*节点)) throw S::结构冲突;
            if (!值结构) {
                const auto 键 = 读取恢复特征值结构(*原视图);
                if (键.状态 == 新特征值保护读取状态::资源失败) throw S::资源失败;
                if (键.状态 != 新特征值保护读取状态::已读取) throw S::结构冲突;
                值结构 = 键.解码结构();
            }
            const auto& 原 = 取原(*节点).结构;
            if (原.字段组.size() != 3 || 原.字段组 != 取候选(*节点).结构.字段组)
                throw S::结构冲突;
            const auto 实际 = 新_特征值类::解码特征值快照(原, *值结构);
            if (实际.状态 != 新特征值快照解码状态::已解码 || !实际.信息
                || 实际.信息->节点 != *节点 || 实际.信息->物理类型 != 类型) throw S::结构冲突;
            if (类型 == 材料物理类型::U64数组) {
                const auto* 成员 = std::get_if<std::vector<std::uint64_t>>(&实际.信息->材料);
                if (!成员 || (!成员->empty() && 成员->front() == 0)
                    || !std::is_sorted(成员->begin(), 成员->end())
                    || std::adjacent_find(成员->begin(), 成员->end()) != 成员->end()) throw S::结构冲突;
            }
        };

        新候选接收归组材料 结果{顶层.窗口, 顶层.原消息, {}};
        std::set<稳定编码> 父编码组, 根编码组, 新槽编码组;
        for (std::size_t i = 0; i < 结果.父项.size(); ++i) {
            const auto& 输入 = 顶层.特征组[i];
            const auto 类型 = 材料类型组[i];
            const bool 是计数 = i == 0;
            const auto 父 = 输入.特征;
            if (!有效(父) || !有效(输入.类型根) || !父编码组.insert(父).second
                || !根编码组.insert(输入.类型根).second) throw S::入口拒绝;
            const auto& 原快照 = 取原(父);
            const auto& 候选快照 = 取候选(父);
            const auto 父边 = std::ranges::find_if(原快照.入向外部关系组, [&](const auto& 边) {
                return 边.类型 == 基础外部关系类型::父子 && 边.角色或顺序 == 0 && 边.源节点 == 顶层.窗口;
            });
            if (父边 == 原快照.入向外部关系组.end()
                || 候选快照.出向外部关系组 != 原快照.出向外部关系组) throw S::结构冲突;
            const auto [前头状态, 前概念] = 解码恢复顶层特征头(原快照, 父, &*父边);
            const auto [后头状态, 后概念] = 解码恢复顶层特征头(候选快照, 父, &*父边);
            if (前头状态 != B::已完成 || 后头状态 != B::已完成 || 前概念 != 输入.原特征概念 || 后概念 != 前概念)
                throw S::结构冲突;
            const auto [比较规则, 聚合规则] = 核类型(前概念, 输入.类型根, 类型);
            if (!是计数) {
                using C = 特征概念比较规则;
                const auto 预期比较 = i == 1 ? C::完整材料精确 : C::消息集合身份判等;
                if (比较规则 != 预期比较 || 聚合规则 != 特征概念聚合规则::完整材料精确集合)
                    throw S::结构冲突;
            }
            const auto 原 = 解码接收顶层字段(原快照, 取原);
            const auto 实际 = 解码接收顶层字段(候选快照, 取候选);
            const auto 原当前 = 取准确值(原.当前), 原标准 = 取准确值(原.标准);
            const auto 后历史 = 投影接收命中(实际);
            const auto 后域 = 解码接收顶层聚合(取候选(接收字段引用(实际.聚合)).结构, 是计数);
            if (原当前 != 输入.原当前值 || 取准确值(实际.当前) != 输入.当前值
                || 取准确值(实际.标准) != 输入.标准值 || 后历史 != 输入.历史命中 || 后域 != 输入.历史聚合)
                throw S::结构冲突;
            const auto 活动 = std::ranges::find(后历史, 输入.本次命中记录, &新候选接收顶层命中::记录);
            if (活动 == 后历史.end() || 活动->值 != 输入.当前值
                || static_cast<bool>(输入.本次新增命中局部槽) != static_cast<bool>(输入.本次新增命中凭据))
                throw S::结构冲突;
            const auto 原活动 = std::ranges::find(原.命中, 活动->记录, &历史值命中物理记录::记录节点);
            if (输入.本次新增命中凭据) {
                const auto 槽 = *输入.本次新增命中局部槽;
                if (原活动 != 原.命中.end() || 活动->次数 != 1
                    || 输入.本次新增命中凭据->编码() != 活动->记录 || !新槽编码组.insert(活动->记录).second
                    || (是计数 && (槽 != 顶层.数量命中局部槽 || 活动->记录 != 顶层.数量命中凭据.编码())))
                    throw S::结构冲突;
                核槽(槽, 活动->记录);
            } else if (是计数 || 原活动 == 原.命中.end() || 原活动->值 != 活动->值
                || 原活动->命中次数 == (std::numeric_limits<std::int64_t>::max)()
                || 活动->次数 != 原活动->命中次数 + 1) {
                throw S::结构冲突;
            }

            auto& 输出 = 结果.父项[i];
            输出 = {父, 输入.类型根, 前概念, G::保持父实例, 后域};
            std::vector<新候选接收归组子项> 子项;
            std::map<新特征准确值, std::size_t> 旧准确值覆盖;
            std::set<新特征准确值> 旧父值;
            for (const auto& 记录 : 原.命中) 旧父值.insert(记录.值);
            std::set<稳定编码> 已分父记录;
            for (const auto& 边 : 原快照.出向外部关系组) {
                if (边.类型 != 基础外部关系类型::父子) continue;
                const auto& 子原快照 = 取原(边.目标节点);
                if (!取唯一字段(子原快照, 归组子特征标记字段)) continue;
                const auto& 子实际快照 = 取候选(边.目标节点);
                const auto 反向数 = std::ranges::count_if(子原快照.入向外部关系组, [](const auto& 项) {
                    return 项.类型 == 基础外部关系类型::父子;
                });
                if (边.角色或顺序 != 0 || 边.源节点 != 父 || 反向数 != 1
                    || std::ranges::find(子原快照.入向外部关系组, 边) == 子原快照.入向外部关系组.end()
                    || !联合快照相等(子原快照, 子实际快照)
                    || 接收字段引用(取唯一字段(子原快照, 节点类型字段)) != 特征节点类型)
                    throw S::结构冲突;
                const auto 子概念 = 接收字段引用(取唯一字段(子原快照, 特征概念字段));
                核类型(子概念, 输入.类型根, 类型);
                const auto 子原 = 解码接收顶层字段(子原快照, 取原, 父);
                const auto 子实际 = 解码接收顶层字段(子实际快照, 取候选, 父);
                const auto 子当前 = 取准确值(子原.当前), 子标准 = 取准确值(子原.标准);
                if (!子当前 || !子标准 || 子原.命中.empty() || 子原.命中.size() != 子实际.命中.size())
                    throw S::结构冲突;
                std::set<新特征准确值> 子准确值;
                std::int64_t 标准次数 = 0, 最高次数 = 0;
                for (std::size_t j = 0; j < 子原.命中.size(); ++j) {
                    const auto& 原命中 = 子原.命中[j];
                    const auto& 后命中 = 子实际.命中[j];
                    if (原命中.记录节点 != 后命中.记录节点 || 原命中.值 != 后命中.值
                        || 原命中.所属特征 != 后命中.所属特征 || !子准确值.insert(原命中.值).second)
                        throw S::结构冲突;
                    if (原命中.所属特征 == 父) {
                        const auto 持有 = std::ranges::find(原.命中, 原命中.记录节点, &历史值命中物理记录::记录节点);
                        if (持有 == 原.命中.end() || !已分父记录.insert(原命中.记录节点).second) throw S::结构冲突;
                    } else if (原命中.命中次数 != 后命中.命中次数) throw S::结构冲突;
                    if (是计数) {
                        if (!旧父值.contains(原命中.值)) throw S::结构冲突;
                    } else {
                        核子值材料(原命中.值, i == 1 ? 材料物理类型::UTF8字符串 : 材料物理类型::U64数组);
                    }
                    ++旧准确值覆盖[原命中.值];
                    if (原命中.值 == *子标准) 标准次数 = 原命中.命中次数;
                    最高次数 = (std::max)(最高次数, 原命中.命中次数);
                }
                if (!子准确值.contains(*子当前) || !标准次数 || 标准次数 != 最高次数) throw S::结构冲突;
                const auto& 子域原 = 取原(接收字段引用(子原.聚合));
                const auto& 子域后 = 取候选(子域原.结构.节点.编码);
                auto 子域 = 解码接收顶层聚合(子域后.结构, 是计数);
                const auto 重算 = 历史记录形成有限值域(类型, 子原.命中);
                if (!联合快照相等(子域原, 子域后) || !重算 || 子域 != *重算) throw S::结构冲突;
                子项.push_back({边.目标节点, 子概念, *子当前, *子标准, 投影接收命中(子实际), std::move(子域)});
            }

            if (!是计数) {
                if (!子项.empty()) 输出.状态 = G::归组用途待裁决;
                continue;
            }
            const auto 活动计数 = 接收归组计数(活动->值);
            if (!原当前 || !原标准 || 原.命中.empty() || 活动计数 == 0
                || 接收归组计数(*原当前) != 活动计数 - 1) throw S::结构冲突;
            const auto 与活动评分 = [&](const 新特征准确值& 值) {
                return 计算接收计数相似度(接收归组计数(值), 活动计数);
            };
            const auto 新单组 = [&] {
                std::vector<新候选接收顶层命中> 命中{*活动};
                auto 域 = 重算接收计数组域(命中);
                return 新候选接收归组子项{{}, {}, 活动->值, 活动->值, std::move(命中), std::move(域)};
            };
            if (子项.empty()) {
                std::vector<std::int64_t> 旧值组;
                for (const auto& 项 : 原.命中) 旧值组.push_back(接收归组计数(项.值));
                std::sort(旧值组.begin(), 旧值组.end());
                for (std::size_t j = 1; j < 旧值组.size(); ++j) {
                    if (旧值组[j] == 旧值组[j - 1]
                        || 计算接收计数相似度(旧值组[j - 1], 旧值组[j]) < 阈值) throw S::结构冲突;
                }
                if (旧值组.empty() || std::ranges::any_of(旧值组, [&](auto 值) {
                    return 计算接收计数相似度(值, 活动计数) >= 阈值;
                })) continue;
                if (!原当前 || !原标准) throw S::结构冲突;
                auto 旧历史 = 投影接收命中(原);
                auto 旧域 = 重算接收计数组域(旧历史);
                子项.push_back({{}, {}, *原当前, *原标准, std::move(旧历史), std::move(旧域)});
                子项.push_back(新单组());
                输出.本次接收子项 = 1;
            } else {
                for (const auto& 项 : 原.命中)
                    if (旧准确值覆盖[项.值] != 1) throw S::结构冲突;
                std::sort(子项.begin(), 子项.end(),
                    [](const auto& 左, const auto& 右) { return 左.既有子特征 < 右.既有子特征; });
                std::optional<std::size_t> 已持有, 相似首选;
                std::int64_t 最高标准分 = -1;
                for (std::size_t j = 0; j < 子项.size(); ++j) {
                    const auto& 子 = 子项[j];
                    if (std::ranges::find(子.历史命中, 活动->记录, &新候选接收顶层命中::记录) != 子.历史命中.end()) {
                        if (已持有) throw S::结构冲突;
                        已持有 = j;
                    }
                    const auto 标准分 = 与活动评分(子.标准值);
                    if (标准分 > 最高标准分 && std::ranges::any_of(子.历史命中, [&](const auto& 项) {
                        return 与活动评分(项.值) >= 阈值;
                    })) {
                        最高标准分 = 标准分;
                        相似首选 = j;
                    }
                }
                const auto 选择 = 已持有 ? 已持有 : 相似首选;
                for (std::size_t j = 0; j < 子项.size(); ++j) {
                    auto& 子 = 子项[j];
                    if (选择 == j) {
                        if (std::ranges::find(子.历史命中, 活动->值, &新候选接收顶层命中::值) == 子.历史命中.end())
                            子.历史命中.push_back(*活动);
                        子.当前值 = 活动->值;
                    }
                    const auto 原子标准 = std::ranges::find(子.历史命中, 子.标准值, &新候选接收顶层命中::值);
                    if (原子标准 == 子.历史命中.end()) throw S::结构冲突;
                    const auto* 标准 = &*原子标准;
                    for (const auto& 项 : 子.历史命中) {
                        if (项.次数 > 标准->次数 || (项.次数 == 标准->次数 && 标准 != &*原子标准 && 项.记录 < 标准->记录))
                            标准 = &项;
                    }
                    if (选择 != j && 标准->值 != 子.标准值) throw S::结构冲突;
                    子.标准值 = 标准->值;
                    子.预期聚合 = 重算接收计数组域(子.历史命中);
                }
                if (选择) 输出.本次接收子项 = *选择;
                else {
                    输出.本次接收子项 = 子项.size();
                    子项.push_back(新单组());
                }
            }
            输出.状态 = G::已裁决子组;
            输出.子项 = std::move(子项);
        }
        核候选();
        return {S::已读取, std::move(结果)};
    } catch (S 状态) {
        return {会话 && 会话->读取() != 原视图 ? S::前提已变化 : 状态};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::结构冲突}; }
}

namespace {
std::pair<基础联合节点快照, 稳定编码> 核首次正文特征绑定(
    const 基础持久运行包& 会话, const 基础持久视图& 原视图, const 基础持久追加候选& 候选,
    const 新候选接收顶层特征材料& 顶层, const 新候选首次正文具体概念材料& 概念, 稳定编码 预期概念) {
    using S = 基础持久状态;
    using A = 基础节点组追加状态;
    using B = 基础结构操作状态;
    const auto& 正文 = 顶层.特征组[1];
    const 新特征准确值 正文值{概念.正文值};
    if (!有效(正文.特征) || !有效(顶层.窗口) || !有效(概念.正文值) || 正文.原当前值
        || 正文.类型根 != 概念.类型根 || 正文.原特征概念 != 概念.类型根
        || 正文.当前值 != 正文值 || 正文.标准值 != 正文值 || !正文.当前值变化
        || 正文.历史命中.size() != 1 || 正文.历史命中.front() != 新候选接收顶层命中{正文.本次命中记录, 正文值, 1})
        throw S::入口拒绝;
    const auto [见证状态, 见证] = 会话.读取候选新节点(候选, 顶层.原片段, 顶层.数量命中局部槽);
    if (见证状态 == A::资源失败) throw S::资源失败;
    if (见证状态 != A::已完成 || !见证 || 见证->编码() != 顶层.数量命中凭据.编码())
        throw S::结构冲突;
    const auto 取原 = [&](稳定编码 节点) {
        return 取接收节点快照(原视图.结构().查询节点组完整结构({节点}), 节点);
    };
    const auto 取候选 = [&](稳定编码 节点) {
        auto [状态, 批] = 会话.读取候选节点组(候选, {节点});
        if (状态 == S::资源失败) throw 状态;
        if (状态 != S::已读取) throw S::结构冲突;
        return 取接收节点快照(std::move(批), 节点);
    };
    const auto 原 = 取原(正文.特征);
    auto 实际 = 取候选(正文.特征);
    const auto 父边 = std::ranges::find_if(原.入向外部关系组, [&](const auto& 边) {
        return 边.类型 == 基础外部关系类型::父子 && 边.角色或顺序 == 0 && 边.源节点 == 顶层.窗口;
    });
    if (父边 == 原.入向外部关系组.end() || 原.出向外部关系组 != 实际.出向外部关系组)
        throw S::结构冲突;
    const auto [原状态, 原概念] = 解码恢复顶层特征头(原, 正文.特征, &*父边);
    const auto [实际状态, 实际概念] = 解码恢复顶层特征头(实际, 正文.特征, &*父边);
    if (原状态 != B::已完成 || 实际状态 != B::已完成 || 原概念 != 概念.类型根 || 实际概念 != 预期概念)
        throw S::结构冲突;
    const auto 旧字段 = 解码接收顶层字段(原, 取原);
    const auto 新字段 = 解码接收顶层字段(实际, 取候选);
    if (旧字段.当前 || 旧字段.标准 || 旧字段.聚合 || !旧字段.命中.empty() || !旧字段.区间
        || !新字段.当前 || !新字段.标准 || !新字段.区间 || *新字段.区间 != *旧字段.区间
        || 解码准确值(*新字段.当前) != 正文值 || 解码准确值(*新字段.标准) != 正文值
        || 投影接收命中(新字段) != 正文.历史命中)
        throw S::结构冲突;
    const auto 域 = 解码接收顶层聚合(取候选(接收字段引用(新字段.聚合)).结构, false);
    if (域 != 正文.历史聚合 || 域 != 特征概念值域{std::vector<稳定编码>{概念.正文值}})
        throw S::结构冲突;
    const auto 原关系 = std::ranges::find(原.结构.字段组, 特征概念字段, &基础字段关系::字段节点);
    const auto 实际关系 = std::ranges::find(实际.结构.字段组, 特征概念字段, &基础字段关系::字段节点);
    if (原关系 == 原.结构.字段组.end() || 实际关系 == 实际.结构.字段组.end()
        || !有效(原关系->编码) || 原关系->编码 != 实际关系->编码
        || 原关系->所属节点 != 正文.特征 || 实际关系->所属节点 != 正文.特征)
        throw S::结构冲突;
    const auto 关系 = 原关系->编码;
    return {std::move(实际), 关系};
}
} // namespace

新候选首次正文封存结果 新_特征类::封存候选首次正文特征概念绑定(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选接收顶层特征材料& 顶层, const 新候选首次正文具体概念材料& 概念) const noexcept {
    using S = 基础持久状态;
    using A = 基础节点组追加状态;
    if (!原视图 || !有效(概念.具体概念) || 概念.具体概念 == 概念.类型根) return {S::入口拒绝};
    std::shared_ptr<基础持久运行包> 会话;
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::入口拒绝};
        std::lock_guard 锁(新特征互斥);
        if (特征恢复所有者 != this) return {S::入口拒绝};
        const auto 核验 = 会话->核验候选基线(候选, 原视图);
        if (核验 != S::已读取) return {核验};
        auto [特征, 关系] = 核首次正文特征绑定(*会话, *原视图, 候选, 顶层, 概念, 概念.类型根);
        auto [状态, 批] = 会话->读取候选节点组(候选, {概念.类型根, 概念.具体概念});
        if (状态 == S::资源失败) return {状态};
        if (状态 != S::已读取 || 批.节点组.size() != 2) return {S::结构冲突};
        基础节点组追加请求 请求;
        请求.预期联合节点组.push_back(std::move(特征));
        for (const auto 节点 : {概念.类型根, 概念.具体概念}) {
            const auto 位置 = std::ranges::find(批.节点组, 节点, &基础联合节点读取项::查询节点);
            if (位置 == 批.节点组.end()) return {S::结构冲突};
            auto& 项 = *位置;
            if (!项.快照 || 项.快照->结构.节点.编码 != 节点)
                return {S::结构冲突};
            请求.预期联合节点组.push_back(std::move(*项.快照));
        }
        请求.替换字段组.push_back({关系, 概念.具体概念});
        const auto 凭据 = 概念.新概念凭据
            ? std::span{&*概念.新概念凭据, 1} : std::span<const 基础候选节点凭据>{};
        auto [封存, 片段] = 会话->封存候选片段(候选, 请求, 凭据);
        const auto 后核验 = 会话->核验候选基线(候选, 原视图);
        if (后核验 != S::已读取) return {后核验};
        if (封存 == A::资源失败) return {S::资源失败};
        if (封存 != A::已完成 || !片段) return {S::结构冲突};
        return {S::已读取, std::move(片段)};
    } catch (S 状态) { return {会话 && 会话->读取() != 原视图 ? S::前提已变化 : 状态}; }
    catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::结构冲突}; }
}

基础持久状态 新_特征类::读取候选首次正文特征概念绑定(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选接收顶层特征材料& 顶层, const 新候选首次正文具体概念材料& 概念) const noexcept {
    using S = 基础持久状态;
    if (!原视图 || !有效(概念.具体概念) || 概念.具体概念 == 概念.类型根) return S::入口拒绝;
    std::shared_ptr<基础持久运行包> 会话;
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return S::入口拒绝;
        std::lock_guard 锁(新特征互斥);
        if (特征恢复所有者 != this) return S::入口拒绝;
        const auto 核验 = 会话->核验候选基线(候选, 原视图);
        if (核验 != S::已读取) return 核验;
        (void)核首次正文特征绑定(*会话, *原视图, 候选, 顶层, 概念, 概念.具体概念);
        return 会话->核验候选基线(候选, 原视图);
    } catch (S 状态) { return 会话 && 会话->读取() != 原视图 ? S::前提已变化 : 状态; }
    catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::结构冲突; }
}

namespace {
struct 首次数量特征读回 final {
    基础联合节点快照 父;
    稳定编码 原概念关系;
    std::array<稳定编码, 2> 命中;
};

首次数量特征读回 核首次接收数量特征(const 基础持久运行包& 会话,
    const 基础持久视图& 原视图, const 基础持久追加候选& 候选,
    const 新候选接收顶层特征材料& 顶层, const 新候选接收归组材料& 归组,
    const auto& 取候选, 稳定编码 当前概念) {
    using S = 基础持久状态;
    using A = 基础节点组追加状态;
    using B = 基础结构操作状态;
    using 区间组 = std::vector<特征概念I64闭区间>;
    const auto& 数量 = 顶层.特征组[0];
    const auto& 子组 = 归组.父项[0];
    const 新特征准确值 零{std::int64_t{0}}, 一{std::int64_t{1}};
    if (!有效(数量.特征) || !有效(顶层.窗口) || !有效(顶层.原消息)
        || !有效(数量.原特征概念) || !有效(数量.类型根) || 数量.原特征概念 == 数量.类型根
        || 数量.原当前值 != 零 || 数量.当前值 != 一 || 数量.标准值 != 零 || !数量.当前值变化
        || 数量.历史命中.size() != 2 || 数量.历史聚合 != 特征概念值域{区间组{{0, 1}}}
        || 归组.窗口 != 顶层.窗口 || 归组.原消息 != 顶层.原消息
        || 子组.父特征 != 数量.特征 || 子组.类型根 != 数量.类型根 || 子组.原特征概念 != 数量.原特征概念
        || 子组.父聚合 != 数量.历史聚合 || 子组.状态 != 新候选接收归组状态::已裁决子组
        || 子组.子项.size() != 2 || 子组.本次接收子项 != 1) throw S::入口拒绝;
    if (数量.本次新增命中局部槽 != 顶层.数量命中局部槽 || !数量.本次新增命中凭据
        || 数量.本次新增命中凭据->编码() != 数量.本次命中记录
        || 顶层.数量命中凭据.编码() != 数量.本次命中记录) throw S::结构冲突;
    const auto [槽状态, 槽凭据] = 会话.读取候选新节点(候选, 顶层.原片段, 顶层.数量命中局部槽);
    if (槽状态 == A::资源失败) throw S::资源失败;
    if (槽状态 != A::已完成 || !槽凭据 || 槽凭据->编码() != 数量.本次命中记录) throw S::结构冲突;
    const auto 取原 = [&](稳定编码 节点) {
        return 取接收节点快照(原视图.结构().查询节点组完整结构({节点}), 节点);
    };
    const auto 原 = 取原(数量.特征);
    auto 实际 = 取候选(数量.特征);
    const auto 父边 = std::ranges::find_if(原.入向外部关系组, [&](const auto& 边) {
        return 边.类型 == 基础外部关系类型::父子 && 边.角色或顺序 == 0 && 边.源节点 == 顶层.窗口;
    });
    if (父边 == 原.入向外部关系组.end() || 原.入向外部关系组 != 实际.入向外部关系组)
        throw S::结构冲突;
    const auto [原状态, 原概念] = 解码恢复顶层特征头(原, 数量.特征, &*父边);
    const auto [现状态, 现概念] = 解码恢复顶层特征头(实际, 数量.特征, &*父边);
    if (原状态 != B::已完成 || 现状态 != B::已完成 || 原概念 != 数量.原特征概念 || 现概念 != 当前概念)
        throw S::结构冲突;
    const auto 旧字段 = 解码接收顶层字段(原, 取原);
    const auto 新字段 = 解码接收顶层字段(实际, 取候选);
    if (!旧字段.当前 || !旧字段.标准 || !新字段.当前 || !新字段.标准 || 旧字段.区间 || 新字段.区间
        || 旧字段.命中.size() != 1 || 新字段.命中.size() != 2
        || 解码准确值(*旧字段.当前) != 零 || 解码准确值(*旧字段.标准) != 零
        || 解码准确值(*新字段.当前) != 一 || *新字段.标准 != *旧字段.标准
        || 新字段.当前->编码 != 旧字段.当前->编码 || 投影接收命中(新字段) != 数量.历史命中)
        throw S::结构冲突;
    const auto 旧聚合节点 = 接收字段引用(旧字段.聚合);
    if (接收字段引用(新字段.聚合) != 旧聚合节点 || *新字段.聚合 != *旧字段.聚合
        || 解码接收顶层聚合(取原(旧聚合节点).结构, true) != 特征概念值域{区间组{{0, 0}}}
        || 解码接收顶层聚合(取候选(旧聚合节点).结构, true) != 数量.历史聚合) throw S::结构冲突;
    const auto& 旧 = 旧字段.命中.front();
    const auto 新零 = std::ranges::find(新字段.命中, 旧.记录节点, &历史值命中物理记录::记录节点);
    if (旧.值 != 零 || 旧.命中次数 != 1 || 新零 == 新字段.命中.end() || 新零->值 != 零 || 新零->命中次数 != 1
        || 新零->持有字段关系 != 旧.持有字段关系 || 新零->命中次数字段关系 != 旧.命中次数字段关系
        || 旧.记录节点 == 数量.本次命中记录) throw S::结构冲突;
    const std::array 命中{旧.记录节点, 数量.本次命中记录};
    for (std::size_t i = 0; i < 命中.size(); ++i) {
        const auto 值 = static_cast<std::int64_t>(i);
        const 新特征准确值 准确值{值};
        const 新候选接收顶层命中 证据{命中[i], 准确值, 1};
        const auto& 子 = 子组.子项[i];
        if (子.既有子特征 || 子.原子特征概念 || 子.当前值 != 准确值 || 子.标准值 != 准确值
            || 子.历史命中.size() != 1 || 子.历史命中.front() != 证据
            || std::ranges::find(数量.历史命中, 证据) == 数量.历史命中.end()
            || 子.预期聚合 != 特征概念值域{区间组{{值, 值}}}) throw S::结构冲突;
    }
    const auto 原关系 = std::ranges::find(原.结构.字段组, 特征概念字段, &基础字段关系::字段节点);
    const auto 实际关系 = std::ranges::find(实际.结构.字段组, 特征概念字段, &基础字段关系::字段节点);
    if (原关系 == 原.结构.字段组.end() || 实际关系 == 实际.结构.字段组.end() || !有效(原关系->编码)
        || 原关系->编码 != 实际关系->编码 || 原关系->所属节点 != 数量.特征 || 实际关系->所属节点 != 数量.特征)
        throw S::结构冲突;
    return {std::move(实际), 原关系->编码, 命中};
}
} // namespace

std::pair<基础持久状态, std::optional<稳定编码>> 新_特征类::读取候选首次接收数量原概念关系(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选接收顶层特征材料& 顶层, const 新候选接收归组材料& 归组) const noexcept {
    using S = 基础持久状态;
    if (!原视图) return {S::入口拒绝, {}};
    std::shared_ptr<基础持久运行包> 会话;
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::入口拒绝, {}};
        std::lock_guard 锁(新特征互斥);
        if (特征恢复所有者 != this) return {S::入口拒绝, {}};
        auto 状态 = 会话->核验候选基线(候选, 原视图);
        if (状态 != S::已读取) return {状态, {}};
        const auto 取候选 = [&](稳定编码 节点) {
            auto [读状态, 批] = 会话->读取候选节点组(候选, {节点});
            if (读状态 != S::已读取) throw 读状态;
            return 取接收节点快照(std::move(批), 节点);
        };
        const auto 结果 = 核首次接收数量特征(*会话, *原视图, 候选, 顶层, 归组, 取候选,
            顶层.特征组[0].原特征概念);
        状态 = 会话->核验候选基线(候选, 原视图);
        return {状态, 状态 == S::已读取 ? std::optional{结果.原概念关系} : std::nullopt};
    } catch (S 状态) { return {会话 && 会话->读取() != 原视图 ? S::前提已变化 : 状态, {}}; }
    catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (const std::length_error&) { return {S::资源失败, {}}; }
    catch (...) { return {S::结构冲突, {}}; }
}

新候选首次数量子特征结果 新_特征类::采用候选首次接收数量子特征(
    const std::shared_ptr<const 基础持久视图>& 原视图, 基础持久追加候选& 候选,
    const 新候选接收顶层特征材料& 顶层, const 新候选接收归组材料& 归组,
    const 新候选首次数量概念材料& 概念) const noexcept {
    using S = 基础持久状态;
    using A = 基础节点组追加状态;
    if (!原视图 || 概念.类型根 != 顶层.特征组[0].类型根 || 概念.原零概念 != 顶层.特征组[0].原特征概念)
        return {S::入口拒绝};
    std::shared_ptr<基础持久运行包> 会话;
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::入口拒绝};
        std::lock_guard 锁(新特征互斥);
        if (特征恢复所有者 != this) return {S::入口拒绝};
        const auto 核候选 = [&] {
            const auto 状态 = 会话->核验候选基线(候选, 原视图);
            if (状态 != S::已读取) throw 状态;
        };
        核候选();
        const auto 取候选 = [&](稳定编码 节点) {
            auto [状态, 批] = 会话->读取候选节点组(候选, {节点});
            if (状态 != S::已读取) throw 状态;
            return 取接收节点快照(std::move(批), 节点);
        };
        const auto 前 = 核首次接收数量特征(*会话, *原视图, 候选, 顶层, 归组, 取候选, 概念.原零概念);
        const auto 父 = 前.父.结构.节点.编码;
        const auto 原父 = 取接收节点快照(原视图->结构().查询节点组完整结构({父}), 父);
        if (前.父.出向外部关系组 != 原父.出向外部关系组) throw S::结构冲突;
        const auto& 具体概念 = 概念.具体概念组;
        const auto 最终父概念 = 具体概念[0].节点;
        if (概念.原位扩大 != (最终父概念 == 概念.原零概念)
            || (!概念.原位扩大 && 具体概念[1].节点 != 概念.原零概念)) return {S::结构冲突};
        基础节点组追加请求 请求;
        请求.预期联合节点组.push_back(前.父);
        for (const auto 节点 : 前.命中) 请求.预期联合节点组.push_back(取候选(节点));
        std::vector<基础候选节点凭据> 凭据{顶层.数量命中凭据};
        std::set<稳定编码> 概念编码;
        for (const auto& 项 : 具体概念) {
            if (!有效(项.节点) || !概念编码.insert(项.节点).second) throw S::结构冲突;
            请求.预期联合节点组.push_back(取候选(项.节点));
            if (项.新节点凭据) 凭据.push_back(*项.新节点凭据);
        }
        if (!概念.原位扩大) 请求.替换字段组.push_back({前.原概念关系, 最终父概念});
        for (std::size_t i = 0; i < 前.命中.size(); ++i) {
            const auto 槽 = 请求.新节点组.size();
            const auto 值 = static_cast<std::int64_t>(i);
            请求.新节点组.push_back({{{节点类型字段, 特征节点类型}, {特征概念字段, 具体概念[i+1].节点},
                {归组子特征标记字段, 基础值{std::int64_t{1}}}, {当前值字段, 基础值{值}}, {标准值字段, 基础值{值}},
                {历史值命中记录字段, 前.命中[i]}, {实例历史聚合值域字段, 基础组内节点引用{槽 + 1}}}});
            请求.新节点组.push_back({{{节点类型字段, 值域节点类型},
                {I64值域字段, 基础值{std::vector<std::int64_t>{值, 值}}}}});
            请求.追加外部关系组.push_back({父, 基础组内节点引用{槽}, 基础外部关系类型::父子, 0});
        }
        核候选();
        const auto [封存, 片段] = 会话->封存候选片段(候选, 请求, 凭据);
        if (封存 == A::资源失败) throw S::资源失败;
        if (封存 != A::已完成 || !片段) throw S::结构冲突;
        const auto 应用 = 会话->追加候选阶段(候选, std::span{&*片段, 1});
        if (应用 == A::资源失败) throw S::资源失败;
        if (应用 != A::已完成) throw S::结构冲突;
        const auto 取凭据 = [&](std::size_t 槽) {
            const auto [状态, 结果] = 会话->读取候选新节点(候选, *片段, 槽);
            if (状态 == A::资源失败) throw S::资源失败;
            if (状态 != A::已完成 || !结果 || !有效(结果->编码())) throw S::结构冲突;
            return *结果;
        };
        const std::array 子凭据{取凭据(0), 取凭据(2)};
        const std::array 聚合节点{取凭据(1).编码(), 取凭据(3).编码()};
        const auto 后 = 核首次接收数量特征(*会话, *原视图, 候选, 顶层, 归组, 取候选, 最终父概念);
        if (后.命中 != 前.命中 || 后.原概念关系 != 前.原概念关系
            || 后.父.出向外部关系组.size() != 前.父.出向外部关系组.size() + 2
            || !std::ranges::all_of(前.父.出向外部关系组,
                [&](const auto& 边) { return std::ranges::find(后.父.出向外部关系组, 边) != 后.父.出向外部关系组.end(); }))
            throw S::结构冲突;
        for (std::size_t i = 0; i < 子凭据.size(); ++i) {
            const auto 子编码 = 子凭据[i].编码();
            const auto 子 = 取候选(子编码);
            const auto& 预期 = 归组.父项[0].子项[i];
            const auto 边 = std::ranges::find_if(后.父.出向外部关系组, [&](const auto& 项) {
                return 项.源节点 == 父 && 项.目标节点 == 子编码 && 项.角色或顺序 == 0 && 项.类型 == 基础外部关系类型::父子;
            });
            const auto 类型 = std::ranges::find(子.结构.字段组, 节点类型字段, &基础字段关系::字段节点);
            const auto FC = std::ranges::find(子.结构.字段组, 特征概念字段, &基础字段关系::字段节点);
            if (边 == 后.父.出向外部关系组.end() || 子.入向外部关系组.size() != 1 || 子.入向外部关系组.front() != *边
                || 子.结构.字段组.size() != 7 || 类型 == 子.结构.字段组.end() || FC == 子.结构.字段组.end()
                || 类型->内容 != 基础字段内容{特征节点类型} || FC->内容 != 基础字段内容{具体概念[i+1].节点})
                throw S::结构冲突;
            const auto 字段 = 解码接收顶层字段(子, 取候选, 父);
            const auto& 聚合 = 取候选(聚合节点[i]);
            if (!字段.当前 || !字段.标准 || 字段.区间
                || 解码准确值(*字段.当前) != 预期.当前值 || 解码准确值(*字段.标准) != 预期.标准值
                || 投影接收命中(字段) != 预期.历史命中 || 接收字段引用(字段.聚合) != 聚合节点[i]
                || 聚合.入向字段组.size() != 1 || 聚合.入向字段组.front() != *字段.聚合
                || 解码接收顶层聚合(聚合.结构, true) != 预期.预期聚合) throw S::结构冲突;
        }
        核候选();
        return {S::已读取, 新候选首次数量子特征材料{父, 最终父概念, 子凭据}};
    } catch (S 状态) { return {会话 && 会话->读取() != 原视图 ? S::前提已变化 : 状态}; }
    catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::结构冲突}; }
}

基础持久状态 新_特征类::枚举持久状态来源特征(const 基础持久视图& 视图, 稳定编码 E,
    std::vector<稳定编码>& 输出) const noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    try {
        const auto& 数据 = 视图.结构();
        const auto 边组 = 数据.查询源关系(E, 基础外部关系类型::父子);
        if (std::ranges::none_of(边组, [](const auto& 项) { return 项.角色或顺序 == 0; })) {
            输出.clear();
            return S::已读取;
        }
        const auto 键 = 读取恢复服务特征结构(视图);
        if (键.状态 != B::已完成) return 键.状态 == B::资源失败 ? S::资源失败 : S::结构冲突;
        const auto 类型键 = 查找恢复特征结构键(键, &节点类型字段);
        const auto 类型 = 查找恢复特征结构键(键, &特征节点类型);
        std::vector<稳定编码> 组;
        for (const auto& 边 : 边组) {
            if (边.角色或顺序 != 0) continue;
            const auto 项 = 数据.查询字段(边.目标节点, 类型键);
            if (std::ranges::none_of(项, [&](const auto& 字段) {
                    return 字段.内容 == 基础字段内容{类型};
                })) continue;
            if (项.size() != 1 || 边.源节点 != E || 边.目标节点 == E) return S::结构冲突;
            组.push_back(边.目标节点);
        }
        std::sort(组.begin(), 组.end());
        if (std::adjacent_find(组.begin(), 组.end()) != 组.end()) return S::结构冲突;
        输出 = std::move(组);
        return S::已读取;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::结构冲突; }
}

基础持久状态 新_特征类::读取持久状态来源特征(const 基础持久视图& 视图, 稳定编码 F,
    新持久状态来源特征& 输出) const noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    const auto 映射 = [](B 状态) { return 状态 == B::资源失败 ? S::资源失败 : S::结构冲突; };
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return S::入口拒绝;
        std::lock_guard 锁(新特征互斥);
        if (会话->读取().get() != &视图) return S::前提已变化;
        if (特征恢复所有者 != this) return S::入口拒绝;
        const auto& 数据 = 视图.结构();
        const auto 批 = 数据.查询节点组完整结构({F});
        if (批.状态 != B::已完成 || 批.节点组.size() != 1 || !批.节点组.front().快照) return 映射(批.状态);
        const auto& 快照 = *批.节点组.front().快照;
        const auto 父 = std::ranges::find_if(快照.入向外部关系组, [](const auto& 边) {
            return 边.类型 == 基础外部关系类型::父子 && 边.角色或顺序 == 0;
        });
        if (父 == 快照.入向外部关系组.end()) return S::结构冲突;
        const auto [头状态, FC] = 解码恢复顶层特征头(快照, F, &*父);
        if (头状态 != B::已完成) return 映射(头状态);
        const auto 存在状态 = 新_存在类::核验持久状态来源存在(视图, 父->源节点);
        if (存在状态 != B::已完成) return 映射(存在状态);
        const auto 存在键 = 读取恢复服务存在结构(视图);
        if (存在键.状态 != B::已完成) return 映射(存在键.状态);
        const auto 持有状态 = 核验恢复外设父边特征无旧持有(视图, 存在键, F);
        if (持有状态 != B::已完成) return 映射(持有状态);
        const auto [路径状态, FT, 直接存在值] = 特征概念服务_.读取恢复特征类型头(视图, FC);
        if (路径状态 != B::已完成 || 直接存在值) return 映射(路径状态);
        const auto 根 = 特征概念服务_.读取特征概念定义保护(FT);
        if (根.前提已变化 || 会话->读取().get() != &视图) return S::前提已变化;
        if (根.状态 != B::已完成 || !根.信息 || 根.预期节点组.empty()
            || 根.信息->类型根 != FT || 根.信息->定义.节点 != FT) return 映射(根.状态);
        std::vector<稳定编码> 保护节点;
        for (const auto& 项 : 根.预期节点组) 保护节点.push_back(项.结构.节点.编码);
        const auto 保护 = 数据.查询节点组完整结构(保护节点);
        if (保护.状态 != B::已完成 || 保护.节点组.size() != 保护节点.size()) return 映射(保护.状态);
        for (const auto& 原 : 根.预期节点组) {
            const auto 项 = std::ranges::find(保护.节点组, 原.结构.节点.编码, &基础联合节点读取项::查询节点);
            if (项 == 保护.节点组.end() || !项->快照 || !联合快照相等(原, *项->快照)) return S::结构冲突;
        }
        std::optional<新特征准确值> 当前值;
        for (const auto& 字段 : 快照.结构.字段组) {
            if (字段.字段节点 != 当前值字段) continue;
            if (当前值) return S::结构冲突;
            当前值 = 解码准确值(字段);
            if (!当前值) return S::结构冲突;
        }
        if (会话->读取().get() != &视图) return S::前提已变化;
        输出 = {父->源节点, FC, FT, 根.信息->定义.材料类型, 当前值};
        return S::已读取;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::结构冲突; }
}

基础片段封存结果 新_特征类::准备服务权限首值追加(基础节点组追加请求& 请求,
    稳定编码 类型, const std::variant<稳定编码, 基础组内节点引用>& 值,
    基础组内节点引用& 特征) const {
    using A = 基础节点组追加状态;
    std::optional<新服务权限值结果> 正式材料;
    if (const auto* 节点 = std::get_if<稳定编码>(&值)) {
        正式材料 = 特征值服务_.读取服务权限值(*节点);
        if (正式材料->状态 == 新服务权限值状态::资源失败) return {A::资源失败, {}};
        if (正式材料->状态 != 新服务权限值状态::已读取 || !正式材料->数值) return {A::入口拒绝, {}};
    } else if (!特征值服务_.核对服务权限值组内槽(请求, std::get<基础组内节点引用>(值))) {
        return {A::入口拒绝, {}};
    }
    const auto 值字段 = std::visit([](const auto& 引用) -> 基础组内字段内容 { return 引用; }, 值);
    const auto 计数 = 特征概念服务_.封存新增先天实例计数(先天特征类型槽::服务权限, 类型, 1);
    if (计数.状态 != A::已完成 || !计数.片段) return 计数;
    特征 = {请求.新节点组.size()};
    const 基础组内节点引用 命中{特征.索引 + 1}, 汇总{特征.索引 + 2};
    请求.新节点组.push_back({{{节点类型字段, 特征节点类型}, {特征概念字段, 类型},
        {当前值字段, 值字段}, {标准值字段, 值字段}, {历史值命中记录字段, 命中},
        {实例历史聚合值域字段, 汇总}}});
    请求.新节点组.push_back({{{节点类型字段, 历史值命中记录节点类型},
        {历史值记录准确值字段, 值字段}, {历史值记录命中次数字段, 基础值{std::int64_t{1}}},
        {历史值记录所属特征字段, 特征}}});
    请求.新节点组.push_back({{{节点类型字段, 值域节点类型}, {非I64值域字段, 值字段}}});
    for (const auto n : {值域节点类型, 非I64值域字段, 实例历史聚合值域字段})
        请求.只读预期.节点组.push_back({n});
    for (const auto n : {节点类型字段, 特征节点类型, 特征概念字段, 类型, 当前值字段,
            标准值字段, 历史值命中记录字段, 历史值命中记录节点类型,
            历史值记录准确值字段, 历史值记录命中次数字段, 历史值记录所属特征字段})
        请求.只读预期.节点组.push_back({n});
    if (正式材料) {
        const auto& 守卫 = 正式材料->窄预期;
        auto& 预期 = 请求.只读预期;
        预期.节点组.insert(预期.节点组.end(), 守卫.节点组.begin(), 守卫.节点组.end());
        预期.字段集合组.insert(预期.字段集合组.end(), 守卫.字段集合组.begin(), 守卫.字段集合组.end());
    }
    return 计数;
}

新特征当前值候选 新_特征类::读取准备当前值候选(const 新特征存在引用更新准备& 准备) const {
    if (!准备.实现_ || !准备.实现_->核心.实现_)
        特征联合更新故障(L"存在引用候选缺少准备");
    const auto& p = *准备.实现_->核心.实现_;
    p.核对线程();
    std::lock_guard 锁(新特征互斥);
    const auto 占用 = 联合更新占用表.find(p.目标);
    if (p.owner != this || p.当前阶段 != 新特征I64更新准备::实现::阶段::未提交
        || 占用 == 联合更新占用表.end() || 占用->second != &p)
        特征联合更新故障(L"存在引用候选不属于本owner的未提交准备");
    const auto& F = p.核心预期组.at(p.目标);
    新特征当前值候选 r;
    r.准备_ = &准备; r.特征_ = p.目标; r.概念_ = F.特征概念节点;
    r.类型根_ = F.特征概念节点; r.当前值_ = F.当前值;
    r.已改变_ = p.业务结果.当前值已改变;
    return r;
}

std::optional<新特征准确值> 新_特征类::读取准备原当前值(const 新特征存在引用更新准备& 准备) const {
    (void)读取准备当前值候选(准备);
    const auto& 核心 = *准备.实现_->核心.实现_;
    return 核心.原特征组.at(核心.目标).当前值;
}

新特征当前值组准备结果 新_特征类::准备特征当前值组(
    const std::vector<新特征当前值设置项>& 请求组) noexcept {
    using S = 新特征I64准备状态;
    try {
        std::lock_guard 锁(新特征互斥);
        auto p = std::make_unique<新特征当前值组准备::实现>();
        p->owner = this;
        if (请求组.empty()) return {S::入口拒绝, {}};
        auto 请求 = 请求组;
        std::sort(请求.begin(), 请求.end(), [](const auto& a, const auto& b) { return a.特征节点 < b.特征节点; });
        std::set<稳定编码> 全子树;
        p->项组.reserve(请求.size());
        for (std::size_t i = 0; i < 请求.size(); ++i) {
            auto& q = 请求[i];
            if (!有效(q.特征节点) || (i && 请求[i - 1].特征节点 == q.特征节点)) return {S::入口拒绝, {}};
            const auto 读取 = 读取特征完整保护(q.特征节点);
            if (读取.状态 != 新特征完整读取状态::已读取) {
                switch (读取.状态) {
                case 新特征完整读取状态::特征不存在: return {S::特征不存在, {}};
                case 新特征完整读取状态::前提已变化: return {S::预期已变化, {}};
                case 新特征完整读取状态::资源失败: return {S::资源失败, {}};
                case 新特征完整读取状态::类型未支持: return {S::材料类型不相容, {}};
                default: return {S::入口拒绝, {}};
                }
            }
            if (!读取.信息) 特征联合更新故障(L"组设置完整读取成功却无载荷");
            const auto& 原 = 读取.信息->特征;
            if (原.上级特征节点) return {S::入口拒绝, {}};
            const auto 子树 = 枚举特征保护子树(q.特征节点);
            for (const auto n : 子树) {
                if (!全子树.insert(n).second) return {S::入口拒绝, {}};
                if (联合更新占用表.contains(n)) return {S::联合更新占用, {}};
            }
            const auto C = 特征概念服务_.获取特征概念(原.特征概念节点);
            if (!C) return {S::概念不存在, {}};
            const bool 概念引用 = 是正式概念引用形状(*C);
            const bool 概念集合=C->比较规则==特征概念比较规则::概念集合身份判等;
            const auto 信息范围 = 读取信息对象范围投影(*C);
            const bool 信息对象 = 信息范围 && 是具名信息对象范围(信息范围->形状);
            bool 指代存在引用 = false;
            if (信息范围 && 信息范围->形状 == 新信息引用范围形状::正式信息身份) {
                const auto 槽 = 特征概念服务_.读取当前先天特征类型槽(先天特征类型槽::指代消解结果);
                if (槽.状态 == 特征概念规则状态::资源失败) return {S::资源失败, {}};
                if (槽.状态 == 特征概念规则状态::前提已变化) return {S::预期已变化, {}};
                指代存在引用 = 槽.类型根 && *槽.类型根 == 读取.信息->特征类型根;
            }
            if (q.计入本次实际采用 && ((!信息对象 && !概念引用) || !q.新当前值)) return {S::入口拒绝, {}};
            if (C->材料类型 != 特征概念材料物理类型::I64标量
                && !概念引用 && !概念集合 && !信息对象 && !指代存在引用)
                return {S::材料类型不相容, {}};
            if (概念集合 && q.新当前值 && 原.当前值 && q.新当前值 != 原.当前值) {
                const auto 比较 = 特征概念服务_.执行比较规则(
                    C->材料类型, C->比较规则, *q.新当前值, *原.当前值, 特征值服务_);
                switch (比较.状态) {
                case 特征概念规则状态::已完成: break;
                case 特征概念规则状态::资源失败: return {S::资源失败, {}};
                case 特征概念规则状态::前提已变化:
                case 特征概念规则状态::值不存在: return {S::预期已变化, {}};
                case 特征概念规则状态::材料类型不相容: return {S::材料类型不相容, {}};
                default: 特征联合更新故障(L"设置概念集合当前值时比较失败。");
                }
                // 设置逻辑同值不增加命中，并保留既有历史材料身份。
                if (比较.相等.value()) q.新当前值 = 原.当前值;
            }
            if (q.新当前值 && (q.新当前值 != 原.当前值 || q.计入本次实际采用)) {
                auto core = 准备顶层准确值更新(q.特征节点, *q.新当前值, 概念集合,
                    nullptr, 指代存在引用, false, nullptr, 概念引用, 信息对象);
                if (core.状态 != S::已准备) return {core.状态, {}};
                if (!core.准备) 特征联合更新故障(L"组设置核心准备成功却无凭据");
                core.准备->实现_->候选类型根 = 读取.信息->特征类型根;
                p->项组.push_back(std::move(*core.准备));
                continue;
            }
            // 设置同值不增加命中；清空只删除顶层current。两者仍参加原占用状态机。
            新特征I64更新准备 core{std::make_unique<新特征I64更新准备::实现>()};
            auto& 内容 = *core.实现_;
            内容.owner = this;
            内容.目标 = q.特征节点;
            内容.当前值设置专用 = true;
            内容.概念集合实时 = 概念集合;
            内容.信息对象实时 = 信息对象;
            内容.候选类型根 = 读取.信息->特征类型根;
            内容.联合预期 = 读取.信息->完整保护组;
            if (概念引用) 内容.原概念引用定义 = *C;
            for (const auto n : 子树) {
                const auto f = 获取特征(n);
                if (!f) 特征联合更新故障(L"组设置保护子树读取失败");
                内容.原特征组.emplace(n, *f);
            }
            内容.核心预期组 = 内容.原特征组;
            内容.核心预期组.at(q.特征节点).当前值 = q.新当前值;
            内容.业务结果.状态 = q.新当前值 == 原.当前值 ? 新特征写入状态::无变化 : 新特征写入状态::已完成;
            内容.业务结果.当前值已改变 = q.新当前值 != 原.当前值;
            if (内容.业务结果.当前值已改变) {
                基础节点组追加请求 r;
                r.预期联合节点组 = 内容.联合预期;
                const auto it = std::find_if(内容.联合预期.begin(), 内容.联合预期.end(),
                    [&](const auto& x) { return x.结构.节点.编码 == q.特征节点; });
                if (it == 内容.联合预期.end()) 特征联合更新故障(L"组清空缺少顶层物理预期");
                for (const auto& f : it->结构.字段组) if (f.字段节点 == 当前值字段) {
                    if (!原.当前值 || 解码准确值(f) != 原.当前值 || !r.删除字段关系组.empty())
                        特征联合更新故障(L"组清空的唯一current与原载荷不符");
                    r.删除字段关系组.push_back(f.编码);
                }
                if (r.删除字段关系组.size() != 1 || q.新当前值)
                    特征联合更新故障(L"组清空没有精确的唯一当前字段");
                const auto seal = 全局基础数据集.封存原子追加片段(r);
                if (seal.状态 == 基础节点组追加状态::资源失败) return {S::资源失败, {}};
                if (seal.状态 == 基础节点组追加状态::预期不符
                    || seal.状态 == 基础节点组追加状态::节点不存在 || seal.状态 == 基础节点组追加状态::引用不存在)
                    return {S::预期已变化, {}};
                if (seal.状态 != 基础节点组追加状态::已完成 || !seal.片段)
                    特征联合更新故障(L"组清空合法片段封存失败");
                内容.核心片段 = *seal.片段;
            }
            for (const auto n : 子树) 联合更新占用表.emplace(n, &内容);
            p->项组.push_back(std::move(core));
        }
        for (const auto& core : p->项组)
            if (!core.实现_->概念集合实时 && !core.实现_->信息对象实时 && !复核联合快照(core.实现_->联合预期)) return {S::预期已变化, {}};
        return {S::已准备, 新特征当前值组准备{std::move(p)}};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (const std::length_error&) { return {S::资源失败, {}}; }
    catch (...) { 特征联合更新故障(L"当前值组准备出现工程结构异常"); }
}

新特征当前值候选 新_特征类::读取准备当前值候选(
    const 新特征当前值组准备& 准备, 稳定编码 特征) const {
    if (!准备.实现_) 特征联合更新故障(L"特征候选缺少当前值组准备");
    const auto& p = *准备.实现_;
    p.核对线程();
    if (p.owner != this || !p.锁.owns_lock()
        || p.当前阶段 != 新特征当前值组准备::实现::阶段::未提交)
        特征联合更新故障(L"特征候选必须在本owner的未提交准备内读取");
    for (const auto& core : p.项组) {
        const auto& 项 = *core.实现_;
        if (项.目标 != 特征) continue;
        const auto& 内容 = 项.核心预期组.at(特征);
        新特征当前值候选 结果;
        结果.准备_ = &准备;
        结果.特征_ = 特征;
        结果.概念_ = 内容.特征概念节点;
        // 类型根已在本次准备的读取材料中确定；当前值取规范化后材料。
        结果.类型根_ = 项.候选类型根;
        结果.当前值_ = 内容.当前值;
        结果.已改变_ = 项.业务结果.当前值已改变;
        return 结果;
    }
    特征联合更新故障(L"特征候选不在本次准备组中");
}

新特征当前值候选 新_特征类::读取准备当前值候选(
    const 新特征引用集合更新准备& 准备) const {
    if (!准备.实现_ || !准备.实现_->核心.实现_)
        特征联合更新故障(L"集合候选缺少特征准备");
    const auto& p = *准备.实现_->核心.实现_;
    p.核对线程();
    std::lock_guard 锁(新特征互斥);
    const auto 占用 = 联合更新占用表.find(p.目标);
    if (p.owner != this || p.当前阶段 != 新特征I64更新准备::实现::阶段::未提交
        || 占用 == 联合更新占用表.end() || 占用->second != &p)
        特征联合更新故障(L"集合候选不属于本owner当前未提交准备");
    const auto& 内容 = p.核心预期组.at(p.目标);
    新特征当前值候选 r;
    r.准备_ = &准备; r.特征_ = p.目标; r.概念_ = 内容.特征概念节点;
    r.类型根_ = p.候选类型根; r.当前值_ = 内容.当前值;
    r.已改变_ = p.业务结果.当前值已改变;
    return r;
}

std::optional<新特征准确值> 新_特征类::读取准备原当前值(
    const 新特征引用集合更新准备& 准备) const {
    if (!准备.实现_ || !准备.实现_->核心.实现_)
        特征联合更新故障(L"集合原值缺少特征准备");
    const auto& p = *准备.实现_->核心.实现_;
    p.核对线程();
    std::lock_guard lock(新特征互斥);
    const auto i = 联合更新占用表.find(p.目标);
    if (p.owner != this || p.当前阶段 != 新特征I64更新准备::实现::阶段::未提交
        || i == 联合更新占用表.end() || i->second != &p)
        特征联合更新故障(L"集合原值只能从本owner当前未提交准备读取");
    return p.原特征组.at(p.目标).当前值;
}

std::optional<新特征准确值> 新_特征类::读取准备原当前值(
    const 新特征当前值组准备& 准备, 稳定编码 特征) const {
    if (!准备.实现_) 特征联合更新故障(L"组原值缺少当前值准备");
    const auto& p = *准备.实现_;
    p.核对线程();
    if (p.owner != this || !p.锁.owns_lock()
        || p.当前阶段 != 新特征当前值组准备::实现::阶段::未提交)
        特征联合更新故障(L"组原值必须在本owner的未提交准备内读取");
    for (const auto& core : p.项组) {
        const auto& item = *core.实现_;
        if (item.目标 == 特征) return item.原特征组.at(特征).当前值;
    }
    特征联合更新故障(L"组原值不在本次准备中");
}

新特征I64提交结果 新_特征类::提交特征当前值组(
    新特征当前值组准备& 准备, const std::vector<基础封存追加片段>& 附加片段组) noexcept {
    新特征I64提交结果 out;
    try {
        if (!准备.实现_) return out;
        auto& p = *准备.实现_;
        p.核对线程();
        using G = 新特征当前值组准备::实现::阶段;
        using C = 新特征I64更新准备::实现::阶段;
        if (p.owner != this || p.当前阶段 != G::未提交 || !p.锁.owns_lock())
            特征联合更新故障(L"当前值组重复提交或owner不符");
        if (附加片段组.size() > (std::numeric_limits<std::size_t>::max)() - p.项组.size()) {
            p.当前阶段 = G::已证零发布;
            return {基础节点组追加状态::资源失败, {}};
        }
        std::vector<基础封存追加片段> 片段组;
        std::vector<std::pair<std::size_t, std::size_t>> 核心定位;
        片段组.reserve(p.项组.size() + 附加片段组.size());
        核心定位.reserve(p.项组.size());
        out.附加片段回执组.reserve(附加片段组.size());
        for (std::size_t i = 0; i < p.项组.size(); ++i) {
            auto& core = *p.项组[i].实现_;
            if (core.owner != this || core.当前阶段 != C::未提交 || !core.必需附加片段.empty())
                特征联合更新故障(L"当前值组包含不合法的单项核心");
            for (const auto& [n, f] : core.原特征组) {
                (void)f;
                const auto it = 联合更新占用表.find(n);
                if (it == 联合更新占用表.end() || it->second != &core)
                    特征联合更新故障(L"当前值组单项占用凭据丢失");
            }
            if (!core.概念集合实时 && !core.信息对象实时 && !复核联合快照(core.联合预期)) {
                p.当前阶段 = G::已证零发布;
                out.状态 = 基础节点组追加状态::预期不符;
                return out;
            }
            if (core.核心片段) {
                核心定位.push_back({i, 片段组.size()});
                片段组.push_back(*core.核心片段);
            }
        }
        const auto 附加起点 = 片段组.size();
        for (const auto& x : 附加片段组) 片段组.push_back(x);
        if (片段组.empty()) {
            for (auto& x : p.项组) x.实现_->当前阶段 = C::空核心已复核;
            p.当前阶段 = G::已发布;
            out.状态 = 基础节点组追加状态::已完成;
            return out;
        }
        const auto 发布 = 全局基础数据集.原子追加封存片段组(片段组);
        out.状态 = 发布.状态;
        if (发布.状态 != 基础节点组追加状态::已完成) {
            if (!发布.片段回执组.empty()) 特征联合更新故障(L"当前值组零发布却携带回执");
            p.当前阶段 = G::已证零发布;
            return out;
        }
        p.当前阶段 = G::已发布;
        if (发布.片段回执组.size() != 片段组.size()) 特征联合更新故障(L"当前值组发布回执数量不符");
        for (std::size_t i = 0; i < 片段组.size(); ++i)
            if (!发布.片段回执组[i].对应片段(片段组[i])) 特征联合更新故障(L"当前值组回执错配");
        for (auto& x : p.项组) x.实现_->当前阶段 = C::空核心已复核;
        for (const auto& [项, 槽] : 核心定位) {
            p.项组[项].实现_->核心回执 = 发布.片段回执组[槽];
            p.项组[项].实现_->当前阶段 = C::核心已发布;
        }
        for (std::size_t i = 0; i < 附加片段组.size(); ++i)
            out.附加片段回执组.push_back(发布.片段回执组[附加起点 + i]);
        return out;
    } catch (const std::bad_alloc&) {
        if (准备.实现_ && 准备.实现_->当前阶段 != 新特征当前值组准备::实现::阶段::未提交)
            特征联合更新故障(L"当前值组非零写阶段发生资源故障");
        if (准备.实现_) 准备.实现_->当前阶段 = 新特征当前值组准备::实现::阶段::已证零发布;
        return {基础节点组追加状态::资源失败, {}};
    } catch (const std::length_error&) {
        if (准备.实现_ && 准备.实现_->当前阶段 != 新特征当前值组准备::实现::阶段::未提交)
            特征联合更新故障(L"当前值组非零写阶段发生长度分配故障");
        if (准备.实现_) 准备.实现_->当前阶段 = 新特征当前值组准备::实现::阶段::已证零发布;
        return {基础节点组追加状态::资源失败, {}};
    } catch (...) { 特征联合更新故障(L"当前值组提交发生工程结构异常"); }
}

新特征当前值组完成结果 新_特征类::完成特征当前值组(新特征当前值组准备& 准备) noexcept {
    try {
        if (!准备.实现_) 特征联合更新故障(L"当前值组收尾缺少凭据");
        auto& p = *准备.实现_;
        p.核对线程();
        using G = 新特征当前值组准备::实现::阶段;
        if (p.owner != this || !p.锁.owns_lock() || (p.当前阶段 != G::已发布 && p.当前阶段 != G::已完成))
            特征联合更新故障(L"当前值组未提交或已关闭，不能收尾");
        新特征当前值组完成结果 out;
        out.项结果组.reserve(p.项组.size());
        for (auto& core : p.项组) {
            const auto r = 完成顶层I64更新(core);
            if (r.状态 != 新特征写入状态::已完成 && r.状态 != 新特征写入状态::无变化)
                特征联合更新故障(L"当前值组单项收尾未完成");
            out.项结果组.push_back({core.实现_->目标, r});
        }
        p.当前阶段 = G::已完成;
        return out;
    } catch (...) { 特征联合更新故障(L"当前值组发布后收尾失败，保留已发布事实"); }
}

void 新_特征类::结束特征当前值组(新特征当前值组准备& 准备) noexcept {
    if (!准备.实现_) 特征联合更新故障(L"当前值组结束缺少凭据");
    auto& p = *准备.实现_;
    p.核对线程();
    using G = 新特征当前值组准备::实现::阶段;
    if (p.owner != this || p.当前阶段 != G::已完成 || !p.锁.owns_lock())
        特征联合更新故障(L"当前值组未完整收尾，不能结束");
    for (auto& core : p.项组) 结束顶层I64更新(core);
    p.当前阶段 = G::已关闭;
    p.锁.unlock();
}
void 新_特征类::取消特征当前值组(新特征当前值组准备& 准备) noexcept {
    if (!准备.实现_) return;
    auto& p = *准备.实现_;
    p.核对线程();
    using G = 新特征当前值组准备::实现::阶段;
    if (p.owner != this || (p.当前阶段 != G::未提交 && p.当前阶段 != G::已证零发布) || !p.锁.owns_lock())
        特征联合更新故障(L"当前值组未证明零发布，禁止取消");
    for (auto& core : p.项组) 取消顶层I64更新(core);
    p.当前阶段 = G::已关闭;
    p.锁.unlock();
}

新特征I64提交结果 新_特征类::提交顶层I64更新(
    新特征I64更新准备& 准备,
    const std::vector<基础封存追加片段>& 附加片段组) noexcept {
    新特征I64提交结果 结果;
    try {
        std::lock_guard 锁(新特征互斥);
        if (!准备.实现_) return 结果;
        auto& 内容 = *准备.实现_;
        内容.核对线程();
        using 阶段 = 新特征I64更新准备::实现::阶段;
        if (内容.owner != this || 内容.当前阶段 != 阶段::未提交)
            特征联合更新故障(L"联合更新owner不符或重复提交");
        for (const auto& [节点, 信息] : 内容.原特征组) {
            (void)信息;
            const auto it = 联合更新占用表.find(节点);
            if (it == 联合更新占用表.end() || it->second != &内容)
                特征联合更新故障(L"提交时联合更新占用凭据丢失");
        }
        if (!内容.核心片段) {
            if (!附加片段组.empty() || !内容.必需附加片段.empty()) {
                内容.当前阶段 = 阶段::已证零发布;
                return 结果;
            }
            if (!内容.概念集合实时 && !内容.信息对象实时 && !复核联合快照(内容.联合预期)) {
                内容.当前阶段 = 阶段::已证零发布;
                结果.状态 = 基础节点组追加状态::预期不符;
                return 结果;
            }
            内容.当前阶段 = 阶段::空核心已复核;
            结果.状态 = 基础节点组追加状态::已完成;
            return 结果;
        }
        // 本owner的回执槽为optional；返回容量及组合输入均在唯一发布前分配。
        if (附加片段组.size() == (std::numeric_limits<std::size_t>::max)()) {
            内容.当前阶段 = 阶段::已证零发布;
            结果.状态 = 基础节点组追加状态::资源失败;
            return 结果;
        }
        结果.附加片段回执组.reserve(附加片段组.size());
        std::vector<基础封存追加片段> 片段组;
        片段组.reserve(附加片段组.size() + 内容.必需附加片段.size() + 1);
        片段组.push_back(*内容.核心片段);
        for (const auto& 片段 : 附加片段组) 片段组.push_back(片段);
        for (const auto& 片段 : 内容.必需附加片段) 片段组.push_back(片段);
        内容.当前阶段 = 阶段::提交中;
        const auto 发布 = 全局基础数据集.原子追加封存片段组(片段组);
        结果.状态 = 发布.状态;
        if (发布.状态 != 基础节点组追加状态::已完成) {
            if (!发布.片段回执组.empty()) 特征联合更新故障(L"零发布结果却携带成功回执");
            内容.当前阶段 = 阶段::已证零发布;
            return 结果;
        }
        内容.当前阶段 = 阶段::核心已发布;
        if (发布.片段回执组.size() != 片段组.size()
            || !发布.片段回执组.front().对应片段(*内容.核心片段))
            特征联合更新故障(L"组合发布回执数量或自有片段身份错误");
        内容.核心回执 = 发布.片段回执组.front();
        for (std::size_t i = 0; i < 内容.必需附加片段.size(); ++i)
            if (!发布.片段回执组[1 + 附加片段组.size() + i].对应片段(内容.必需附加片段[i]))
                特征联合更新故障(L"消息必需发布片段回执不符");
        for (std::size_t i = 0; i < 附加片段组.size(); ++i) {
            if (!发布.片段回执组[i + 1].对应片段(附加片段组[i]))
                特征联合更新故障(L"附加发布回执与输入片段不对应");
            结果.附加片段回执组.push_back(发布.片段回执组[i + 1]);
        }
        return 结果;
    } catch (const std::bad_alloc&) {
        if (准备.实现_) {
            using 阶段 = 新特征I64更新准备::实现::阶段;
            if (准备.实现_->当前阶段 != 阶段::未提交)
                特征联合更新故障(L"核心发布阶段出现未证明零写的资源异常");
            准备.实现_->当前阶段 = 阶段::已证零发布;
        }
        结果.状态 = 基础节点组追加状态::资源失败;
        return 结果;
    } catch (const std::length_error&) {
        if (准备.实现_) {
            using 阶段 = 新特征I64更新准备::实现::阶段;
            if (准备.实现_->当前阶段 != 阶段::未提交)
                特征联合更新故障(L"核心发布阶段出现未证明零写的容量异常");
            准备.实现_->当前阶段 = 阶段::已证零发布;
        }
        结果.状态 = 基础节点组追加状态::资源失败;
        return 结果;
    } catch (...) {
        特征联合更新故障(L"提交顶层I64更新出现工程异常");
    }
}

新特征值添加结果 新_特征类::完成顶层I64更新(新特征I64更新准备& 准备) noexcept {
    try {
        std::lock_guard 锁(新特征互斥);
        if (!准备.实现_) 特征联合更新故障(L"收尾缺少联合更新准备");
        auto& 内容 = *准备.实现_;
        内容.核对线程();
        using 阶段 = 新特征I64更新准备::实现::阶段;
        if (内容.owner != this) 特征联合更新故障(L"收尾owner不符");
        if (内容.当前阶段 == 阶段::已收尾) {
            if (!内容.概念集合实时 && !内容.信息对象实时) for (const auto& [节点, 信息] : 内容.完成特征组)
                if (获取特征(节点) != std::optional<新特征信息>{信息})
                    特征联合更新故障(L"重复收尾时正式特征偏离已经完成的结果");
            return 内容.完成结果;
        }
        if (内容.当前阶段 != 阶段::核心已发布 && 内容.当前阶段 != 阶段::空核心已复核)
            特征联合更新故障(L"核心未发布或未只读复核，不得收尾");
        if (内容.当前值设置专用) {
            if (内容.核心片段 && (!内容.核心回执
                || !内容.核心回执->对应片段(*内容.核心片段)
                || !内容.核心回执->新节点组().empty()
                || !内容.核心回执->追加字段关系组().empty()
                || !内容.核心回执->追加外部关系组().empty()))
                特征联合更新故障(L"组清空的实际回执不是精确的仅删current片段");
            for (const auto& [n, expected] : 内容.核心预期组) {
                const auto it = 联合更新占用表.find(n);
                if (it == 联合更新占用表.end() || it->second != &内容
                    || (!内容.概念集合实时 && !内容.信息对象实时 && 获取特征(n) != std::optional<新特征信息>{expected}))
                    特征联合更新故障(L"组清空或同值复用改变了历史、标准、聚合或子特征");
                内容.完成特征组.emplace(n, expected);
            }
            内容.完成结果 = 内容.业务结果;
            内容.当前阶段 = 阶段::已收尾;
            return 内容.完成结果;
        }
        稳定编码 活动记录 = 内容.活动既有记录;
        if (内容.核心片段) {
            if (!内容.核心回执 || !内容.核心回执->对应片段(*内容.核心片段)
                || 内容.核心回执->新节点组().size() != 内容.新记录数量)
                特征联合更新故障(L"收尾自有精确发布回执不符");
            if (内容.活动新记录索引) {
                if (*内容.活动新记录索引 >= 内容.核心回执->新节点组().size())
                    特征联合更新故障(L"活动命中记录局部索引越界");
                活动记录 = 内容.核心回执->新节点组()[*内容.活动新记录索引];
            }
        }
        if (!有效(活动记录)) 特征联合更新故障(L"收尾无法解析本次活动记录");
        if (内容.信息对象实时) {
            内容.业务结果.状态 = 内容.物理规范化 || 内容.业务结果.当前值已改变
                || 内容.业务结果.历史集合已增加 || 内容.业务结果.命中次数已增加
                || 内容.业务结果.标准值已改变
                ? 新特征写入状态::已完成 : 新特征写入状态::无变化;
            for (const auto& [n, expected] : 内容.核心预期组) {
                const auto it = 联合更新占用表.find(n);
                if (it == 联合更新占用表.end() || it->second != &内容)
                    特征联合更新故障(L"信息对象引用收尾占用丢失");
                内容.完成特征组.emplace(n, expected);
            }
            内容.完成结果 = 内容.业务结果;
            内容.当前阶段 = 阶段::已收尾;
            return 内容.完成结果;
        }
        const auto 核对记录预期 = [&]() {
            for (const auto& 预期 : 内容.完整记录预期) {
                稳定编码 编码;
                if (const auto* 既有 = std::get_if<稳定编码>(&预期.引用)) 编码 = *既有;
                else {
                    const auto 索引 = std::get<基础组内节点引用>(预期.引用).索引;
                    if (!内容.核心回执 || 索引 >= 内容.核心回执->新节点组().size())
                        特征联合更新故障(L"完整历史记录局部索引没有对应回执");
                    编码 = 内容.核心回执->新节点组()[索引];
                }
                const auto 记录组 = 读取历史值命中记录(预期.持有特征);
                if (!记录组) 特征联合更新故障(L"本次记录预期持有者不可读");
                const auto it = std::find_if(记录组->begin(), 记录组->end(),
                    [&](const auto& 项) { return 项.记录节点 == 编码; });
                if (it == 记录组->end() || it->所属特征 != 预期.所属特征
                    || it->值 != 新特征准确值{预期.值} || it->命中次数 != 预期.次数)
                    特征联合更新故障(L"本次父/子记录身份、owner、次数或持有归属不符");
            }
        };
        if (!内容.概念集合实时) 核对记录预期();
        const auto 核心相等 = [](const 新特征信息& 左, const 新特征信息& 右) {
            return 左.节点 == 右.节点 && 左.上级特征节点 == 右.上级特征节点
                && 左.特征概念节点 == 右.特征概念节点
                && 左.当前值 == 右.当前值 && 左.标准值 == 右.标准值
                && 左.历史不同值 == 右.历史不同值
                && 左.历史值命中信息 == 右.历史值命中信息;
        };
        // getter严格核对current∈history、唯一正命中、标准最大值；必须在归组之前成立。
        if (!内容.概念集合实时) for (const auto& [节点, 信息] : 内容.核心预期组) {
            const auto it = 联合更新占用表.find(节点);
            const auto 当前 = 获取特征(节点);
            if (it == 联合更新占用表.end() || it->second != &内容
                || !当前 || !核心相等(*当前, 信息))
                特征联合更新故障(L"原子核心读回与冻结预期不一致");
        }
        auto 完成 = 完成添加值归组(内容.原特征组.at(内容.目标),
            新特征准确值{内容.新值}, 活动记录, 内容.业务结果, &内容);
        if (完成.状态 != 新特征写入状态::已完成 && 完成.状态 != 新特征写入状态::无变化)
            特征联合更新故障(L"原子核心已发布，一次归组收尾无法完成");

        const auto 原定义 = 特征概念服务_.获取特征概念(
            内容.原特征组.at(内容.目标).特征概念节点);
        if (!原定义) 特征联合更新故障(L"收尾原特征概念不可读");
        if (原定义->材料类型 == 特征概念材料物理类型::存在节点引用
            || 原定义->材料类型 == 特征概念材料物理类型::需求节点引用
            || 原定义->材料类型 == 特征概念材料物理类型::信息节点引用) {
            // E身份不是数值/材料样本，不生成历史聚合域，也不改变参数范围概念。
            const auto 当前 = 获取特征(内容.目标);
            const auto 概念模板未变 = [&]() {
                if (!内容.原概念引用定义) return 复核联合快照(内容.原概念结构);
                const auto& 原 = *内容.原概念引用定义;
                if (内容.原信息存在引用范围) {
                    auto 原语义 = 原, 当前语义 = *原定义;
                    原语义.当前引用实例数量 = 0; 当前语义.当前引用实例数量 = 0;
                    if (原语义 != 当前语义 || !概念范围读取接口_) return false;
                    if (内容.原信息存在引用根链.empty()) return false;
                    for (const auto& [旧定义, 旧父] : 内容.原信息存在引用根链) {
                        const auto d = 特征概念服务_.读取特征概念定义保护(旧定义.定义.节点);
                        if (d.状态 != 基础结构操作状态::已完成 || d.前提已变化 || !d.信息
                            || d.信息->类型根 != 旧定义.类型根) return false;
                        auto a = d.信息->定义, b = 旧定义.定义;
                        a.当前引用实例数量 = 0; b.当前引用实例数量 = 0;
                        if (a != b) return false;
                        const auto s = std::find_if(d.预期节点组.begin(), d.预期节点组.end(),
                            [&](const auto& x) { return x.结构.节点.编码 == 旧定义.定义.节点; });
                        if (s == d.预期节点组.end()) return false;
                        std::vector<稳定编码> 父;
                        for (const auto& r : s->入向外部关系组)
                            if (r.类型 == 基础外部关系类型::父子) 父.push_back(r.源节点);
                        if (父 != std::vector<稳定编码>{旧父}) return false;
                    }
                    const auto& 域 = std::get<特征概念信息引用值域>(原.值域);
                    const auto 范围 = 概念范围读取接口_->读取正式结构概念保护(域.内容概念);
                    if (范围.状态 != 正式结构操作状态::已读取 || !范围.信息
                        || *范围.信息 != *内容.原信息存在引用范围) return false;
                    // 新增保护入向不是改义；范围、FT及全部保留E仍由完整读口共同核验。
                    const auto 完整 = 读取特征完整保护(内容.目标);
                    return 完整.状态 == 新特征完整读取状态::已读取 && 完整.信息
                        && 完整.信息->特征 == *当前;
                }
                // 名称、其它F的引用计数和本次新增入向均不改变正式模板。
                return 原定义->节点 == 原.节点 && 原定义->材料类型 == 原.材料类型
                    && 原定义->值域 == 原.值域 && 原定义->单位 == 原.单位
                    && 原定义->比较规则 == 原.比较规则 && 原定义->聚合规则 == 原.聚合规则;
            };
            if (完成.聚合结果 || !当前 || 当前->实例历史聚合值域
                || 当前->特征概念节点 != 内容.原特征组.at(内容.目标).特征概念节点
                || !核心相等(*当前, 内容.核心预期组.at(内容.目标))
                || 内容.原特征组.size() != 1
                || !查询归组子特征(内容.目标).empty()
                || 枚举特征保护子树(内容.目标) != std::vector<稳定编码>{内容.目标}
                || !概念模板未变())
                特征联合更新故障(L"单存在引用收尾发生非法聚合、分组或概念改变");
            核对记录预期();
            内容.完成特征组.emplace(内容.目标, *当前);
            if (内容.物理规范化 || 内容.完成特征组 != 内容.原特征组)
                完成.状态 = 新特征写入状态::已完成;
            内容.完成结果 = 完成;
            内容.当前阶段 = 阶段::已收尾;
            return 完成;
        }

        // 不改变分组归属；补齐各直接组自己的派生聚合/概念正常成功链。
        const auto 直接子组 = 查询归组子特征(内容.目标);
        for (const auto 子 : 直接子组) {
            const auto 信息 = 获取特征(子);
            const auto 记录 = 读取历史值命中记录(子);
            const auto 定义 = 信息 ? 特征概念服务_.获取特征概念(信息->特征概念节点) : std::nullopt;
            if (!信息 || !记录 || !定义) 特征联合更新故障(L"收尾直接组结构不可读");
            const auto 聚合 = 特征概念服务_.执行聚合规则(
                比较类型根(特征概念服务_, 信息->特征概念节点), 信息->历史不同值, 特征值服务_);
            if ((聚合.状态 != 特征概念规则状态::已完成 && 聚合.状态 != 特征概念规则状态::无变化)
                || !聚合.值域) 特征联合更新故障(L"收尾子历史无法聚合");
            if ((!信息->实例历史聚合值域 || *信息->实例历史聚合值域 != *聚合.值域)
                && !发布历史聚合值域(子, 定义->材料类型, *聚合.值域))
                特征联合更新故障(L"收尾子历史聚合发布失败");
            if (!同步实例所属概念(子, 信息->特征概念节点, *聚合.值域,
                    *记录, 特征值服务_, 特征概念服务_))
                特征联合更新故障(L"收尾子特征概念同步失败");
            if (!完成所属概念兄弟整理(子, 特征概念服务_))
                特征联合更新故障(L"收尾子概念兄弟整理失败");
        }
        if (!完成所属概念兄弟整理(内容.目标, 特征概念服务_))
            特征联合更新故障(L"收尾顶层概念兄弟整理失败");
        const auto 最终子树 = 枚举特征保护子树(内容.目标);
        for (const auto 节点 : 最终子树) {
            const auto [it, 新增] = 联合更新占用表.emplace(节点, &内容);
            if (!新增 && it->second != &内容) 特征联合更新故障(L"收尾最终子树占用冲突");
            const auto 信息 = 获取特征(节点);
            if (!信息) 特征联合更新故障(L"收尾最终特征不可读");
            内容.完成特征组.emplace(节点, *信息);
        }
        if (内容.概念集合实时) {
            内容.完成结果 = 完成;
            内容.当前阶段 = 阶段::已收尾;
            return 完成;
        }
        const auto& 顶层 = 内容.完成特征组.at(内容.目标);
        const auto& 预期 = 内容.核心预期组.at(内容.目标);
        if (顶层.当前值 != 预期.当前值 || 顶层.标准值 != 预期.标准值
            || 顶层.历史不同值 != 预期.历史不同值 || 顶层.历史值命中信息 != 预期.历史值命中信息
            || !完成.聚合结果 || !完成.聚合结果->值域
            || 顶层.实例历史聚合值域 != 完成.聚合结果->值域)
            特征联合更新故障(L"收尾改变核心事实或顶层聚合不完整");
        std::set<新特征准确值> 覆盖;
        std::set<稳定编码> 共享归组记录;
        for (const auto 子 : 直接子组) {
            const auto& 信息 = 内容.完成特征组.at(子);
            const auto 记录组 = 读取历史值命中记录(子);
            if (!记录组 || !信息.实例历史聚合值域)
                特征联合更新故障(L"收尾子特征缺历史聚合");
            for (const auto& 记录 : *记录组) {
                const auto& 值 = 记录.值;
                覆盖.insert(值);
                if (记录.所属特征 == 子) continue;
                const auto it = std::find_if(顶层.历史值命中信息.begin(), 顶层.历史值命中信息.end(),
                    [&](const auto& 项) { return 项.值 == 记录.值; });
                if (记录.所属特征 != 内容.目标 || it == 顶层.历史值命中信息.end()
                    || it->命中次数 != 记录.命中次数 || !共享归组记录.insert(记录.记录节点).second)
                    特征联合更新故障(L"收尾直接组成员覆盖、共享命中或owner错误");
            }
        }
        if (!直接子组.empty()) for (const auto& 值 : 顶层.历史不同值)
            if (!覆盖.contains(值))
                特征联合更新故障(L"收尾直接分组未完整覆盖父历史");
        核对记录预期();
        for (const auto& [节点, 原] : 内容.原特征组) {
            if (节点 == 内容.目标 || 原.上级特征节点 == 内容.目标) continue;
            const auto it = 内容.完成特征组.find(节点);
            if (it == 内容.完成特征组.end() || it->second != 原)
                特征联合更新故障(L"顶层收尾越权改变更深归组特征");
        }
        const bool 派生改变 = 内容.完成特征组 != 内容.原特征组
            || !复核联合快照(内容.原概念结构);
        if (内容.物理规范化 || 派生改变) 完成.状态 = 新特征写入状态::已完成;
        内容.完成结果 = 完成;
        内容.当前阶段 = 阶段::已收尾;
        return 完成;
    } catch (...) {
        特征联合更新故障(L"核心发布后收尾遇到工程资源或结构异常");
    }
}

void 新_特征类::结束顶层I64更新(新特征I64更新准备& 准备) noexcept {
    try {
        std::lock_guard 锁(新特征互斥);
        if (!准备.实现_) 特征联合更新故障(L"结束缺少联合更新准备");
        auto& 内容 = *准备.实现_;
        内容.核对线程();
        if (内容.owner != this || 内容.当前阶段 != 新特征I64更新准备::实现::阶段::已收尾)
            特征联合更新故障(L"联合更新尚未完整收尾，不得结束");
        for (const auto& [节点, 信息] : 内容.完成特征组) {
            const auto it = 联合更新占用表.find(节点);
            if (it == 联合更新占用表.end() || it->second != &内容
                || (!内容.概念集合实时 && !内容.信息对象实时 && 获取特征(节点) != std::optional<新特征信息>{信息}))
                特征联合更新故障(L"结束时特征事实或占用凭据发生非法改变");
        }
        内容.释放占用();
    } catch (...) {
        特征联合更新故障(L"结束联合更新读回失败");
    }
}

void 新_特征类::取消顶层I64更新(新特征I64更新准备& 准备) noexcept {
    std::lock_guard 锁(新特征互斥);
    if (!准备.实现_) return;
    auto& 内容 = *准备.实现_;
    内容.核对线程();
    if (内容.owner != this) 特征联合更新故障(L"取消联合更新owner不符");
    内容.析构退出();
}

新特征值添加结果 新_特征类::添加特征值(
    稳定编码 特征节点,
    const 新特征准确值& 输入值) noexcept {
    auto 新值=输入值;
    新特征值添加结果 结果;
    调试内部::最近I64写入诊断 = {特征节点.值, 0, 0};
    try {
        {
            std::lock_guard 锁(新特征互斥);
            if (结构仍存在() && 有效(特征节点)) {
                const auto 概念节点 = 读取唯一节点字段(特征节点, 特征概念字段);
                const auto 入口定义 = 概念节点 ? 特征概念服务_.获取特征概念(*概念节点) : std::nullopt;
                if (入口定义 && 是服务权限普通写入(特征概念服务_, *入口定义)) return 结果;
                // 显式写口先处理装配/范围不支持，不经noexcept getter将其误报为坏结构。
                if (入口定义 && 是信息存在引用形状(*入口定义)) {
                    std::vector<基础联合节点快照> 保护;
                    const auto s = 读取信息存在引用值保护(*入口定义, 新值, 保护);
                    if (s != 特征概念规则状态::已完成) {
                        结果.状态 = s == 特征概念规则状态::资源失败 ? 新特征写入状态::资源失败
                            : s == 特征概念规则状态::前提已变化 ? 新特征写入状态::前提已变化
                            : s == 特征概念规则状态::读取接口未装配 || s == 特征概念规则状态::规则不支持
                                ? 新特征写入状态::入口拒绝 : 新特征写入状态::材料类型不相容;
                        return 结果;
                    }
                }
                const auto f = 获取特征(特征节点);
                const auto c = f ? 特征概念服务_.获取特征概念(f->特征概念节点) : std::nullopt;
                if(c && !f->上级特征节点 && c->比较规则==特征概念比较规则::概念集合身份判等){
                    const auto* material=std::get_if<稳定编码>(&新值);
                    if(!material){结果.状态=新特征写入状态::材料类型不相容;return 结果;}
                    auto p=准备顶层引用集合更新(特征节点,*material);
                    if(p.状态!=新特征I64准备状态::已准备 || !p.准备){
                        switch(p.状态){
                        case 新特征I64准备状态::联合更新占用:结果.状态=新特征写入状态::联合更新占用;break;
                        case 新特征I64准备状态::预期已变化:结果.状态=新特征写入状态::前提已变化;break;
                        case 新特征I64准备状态::资源失败:结果.状态=新特征写入状态::资源失败;break;
                        case 新特征I64准备状态::材料类型不相容:结果.状态=新特征写入状态::材料类型不相容;break;
                        default:结果.状态=新特征写入状态::入口拒绝;break;
                        }
                        return 结果;
                    }
                    const auto commit=提交顶层引用集合更新(*p.准备,{});
                    if(commit.状态!=基础节点组追加状态::已完成){
                        取消顶层引用集合更新(*p.准备);
                        结果.状态 = commit.状态 == 基础节点组追加状态::资源失败
                            ? 新特征写入状态::资源失败 : 新特征写入状态::前提已变化;
                        return 结果;
                    }
                    auto out=完成顶层引用集合更新(*p.准备);
                    结束顶层引用集合更新(*p.准备);return out;
                }
                if (c && 是信息存在引用形状(*c)) {
                    const auto* e = std::get_if<稳定编码>(&新值);
                    if (!e || !有效(*e)) { 结果.状态 = 新特征写入状态::材料类型不相容; return 结果; }
                    auto p = 准备顶层存在引用更新(特征节点, *e);
                    if (p.状态 == 新特征I64准备状态::已准备 && !p.准备)
                        特征联合更新故障(L"信息存在引用准备成功却缺少凭据");
                    if (p.状态 != 新特征I64准备状态::已准备) {
                        switch (p.状态) {
                        case 新特征I64准备状态::材料类型不相容: 结果.状态 = 新特征写入状态::材料类型不相容; break;
                        case 新特征I64准备状态::特征不存在: 结果.状态 = 新特征写入状态::特征不存在; break;
                        case 新特征I64准备状态::概念不存在: 结果.状态 = 新特征写入状态::概念不存在; break;
                        case 新特征I64准备状态::资源失败: 结果.状态 = 新特征写入状态::资源失败; break;
                        case 新特征I64准备状态::预期已变化: 结果.状态 = 新特征写入状态::前提已变化; break;
                        case 新特征I64准备状态::联合更新占用: 结果.状态 = 新特征写入状态::联合更新占用; break;
                        case 新特征I64准备状态::入口拒绝: 结果.状态 = 新特征写入状态::入口拒绝; break;
                        default: 特征联合更新故障(L"信息存在引用准备返回未解释状态");
                        }
                        return 结果;
                    }
                    const auto commit = 提交顶层存在引用更新(*p.准备, {});
                    if (commit.状态 != 基础节点组追加状态::已完成) {
                        取消顶层存在引用更新(*p.准备);
                        switch (commit.状态) {
                        case 基础节点组追加状态::资源失败: 结果.状态 = 新特征写入状态::资源失败; break;
                        case 基础节点组追加状态::预期不符:
                        case 基础节点组追加状态::节点不存在:
                        case 基础节点组追加状态::引用不存在: 结果.状态 = 新特征写入状态::前提已变化; break;
                        default: 特征联合更新故障(L"合法信息存在引用组合提交发生工程错误");
                        }
                        return 结果;
                    }
                    auto out = 完成顶层存在引用更新(*p.准备);
                    结束顶层存在引用更新(*p.准备);
                    return out;
                }
                if (c && 是本叶禁止实例写入的引用类型(*c)) {
                    const auto* n = std::get_if<稳定编码>(&新值);
                    if (!是正式概念引用形状(*c) || !n || !有效(*n)) {
                        结果.状态 = 新特征写入状态::材料类型不相容; return 结果;
                    }
                    auto p = 准备顶层概念引用更新(特征节点, *n);
                    if (p.状态 != 新特征I64准备状态::已准备 || !p.准备) {
                        switch (p.状态) {
                        case 新特征I64准备状态::材料类型不相容: 结果.状态 = 新特征写入状态::材料类型不相容; break;
                        case 新特征I64准备状态::特征不存在: 结果.状态 = 新特征写入状态::特征不存在; break;
                        case 新特征I64准备状态::概念不存在: 结果.状态 = 新特征写入状态::概念不存在; break;
                        case 新特征I64准备状态::资源失败: 结果.状态 = 新特征写入状态::资源失败; break;
                        case 新特征I64准备状态::预期已变化: 结果.状态 = 新特征写入状态::前提已变化; break;
                        case 新特征I64准备状态::联合更新占用: 结果.状态 = 新特征写入状态::联合更新占用; break;
                        default: 结果.状态 = 新特征写入状态::入口拒绝; break;
                        }
                        return 结果;
                    }
                    const auto commit = 提交顶层概念引用更新(*p.准备, {});
                    if (commit.状态 != 基础节点组追加状态::已完成) {
                        取消顶层概念引用更新(*p.准备);
                        switch (commit.状态) {
                        case 基础节点组追加状态::资源失败: 结果.状态 = 新特征写入状态::资源失败; break;
                        case 基础节点组追加状态::预期不符:
                        case 基础节点组追加状态::节点不存在:
                        case 基础节点组追加状态::引用不存在: 结果.状态 = 新特征写入状态::前提已变化; break;
                        default: 特征联合更新故障(L"合法概念引用组合提交发生内部错误");
                        }
                        return 结果;
                    }
                    auto out = 完成顶层概念引用更新(*p.准备);
                    结束顶层概念引用更新(*p.准备);
                    return out;
                }
                if (c && c->材料类型 == 特征概念材料物理类型::需求节点引用) {
                    const auto* d = std::get_if<稳定编码>(&新值);
                    if (!d || !需求引用读取接口_) return 结果;
                    auto p = 准备顶层需求引用更新(特征节点, *d);
                    if (p.状态 != 新特征I64准备状态::已准备 || !p.准备) {
                        switch (p.状态) {
                        case 新特征I64准备状态::材料类型不相容: 结果.状态 = 新特征写入状态::材料类型不相容; break;
                        case 新特征I64准备状态::特征不存在: 结果.状态 = 新特征写入状态::特征不存在; break;
                        case 新特征I64准备状态::概念不存在: 结果.状态 = 新特征写入状态::概念不存在; break;
                        case 新特征I64准备状态::资源失败: 结果.状态 = 新特征写入状态::资源失败; break;
                        case 新特征I64准备状态::预期已变化: 结果.状态 = 新特征写入状态::前提已变化; break;
                        case 新特征I64准备状态::联合更新占用: 结果.状态 = 新特征写入状态::联合更新占用; break;
                        default: 结果.状态 = 新特征写入状态::入口拒绝; break;
                        }
                        return 结果;
                    }
                    const auto commit = 提交顶层需求引用更新(*p.准备, {});
                    if (commit.状态 != 基础节点组追加状态::已完成) {
                        取消顶层需求引用更新(*p.准备);
                        switch (commit.状态) {
                        case 基础节点组追加状态::资源失败:
                            结果.状态 = 新特征写入状态::资源失败; break;
                        case 基础节点组追加状态::预期不符:
                        case 基础节点组追加状态::节点不存在:
                        case 基础节点组追加状态::引用不存在:
                            结果.状态 = 新特征写入状态::前提已变化; break;
                        default:
                            特征联合更新故障(L"合法需求引用组合提交发生内部错误，不能伪装为前提变化");
                        }
                        return 结果;
                    }
                    auto out = 完成顶层需求引用更新(*p.准备);
                    结束顶层需求引用更新(*p.准备);
                    return out;
                }
            }
        }
        bool 使用顶层I64路径 = false;
        {
            std::lock_guard 锁(新特征互斥);
            if (联合更新占用表.contains(特征节点)) {
                结果.状态 = 新特征写入状态::联合更新占用;
                return 结果;
            }
            if (结构仍存在() && 有效(特征节点)
                && std::holds_alternative<std::int64_t>(新值)) {
                const auto 特征 = 获取特征(特征节点);
                if (!特征 && 节点仍存在(特征节点))
                    特征联合更新故障(L"添加I64入口读取到损坏特征，不能降级旧路径");
                const auto 概念 = 特征 && !特征->上级特征节点
                    ? 特征概念服务_.获取特征概念(特征->特征概念节点) : std::nullopt;
                if (特征 && !特征->上级特征节点 && !概念)
                    特征联合更新故障(L"添加I64入口特征概念不可读，不能降级旧路径");
                使用顶层I64路径 = 概念 && 概念->材料类型 == 特征概念材料物理类型::I64标量;
            }
        }
        if (使用顶层I64路径) {
            // 单次普通写入不向外移交准备凭据；同锁完成全过程，避免其它合法
            // F/FC写入在prepare与commit间改变共享schema节点的入向保护。
            std::lock_guard 完整写入锁(新特征互斥);
            auto 准备 = 准备顶层I64更新(特征节点, std::get<std::int64_t>(新值));
            if (准备.状态 != 新特征I64准备状态::已准备 || !准备.准备) {
                调试内部::最近I64写入诊断 = {特征节点.值, 1, static_cast<std::uint64_t>(准备.状态)};
                switch (准备.状态) {
                case 新特征I64准备状态::联合更新占用: 结果.状态 = 新特征写入状态::联合更新占用; break;
                case 新特征I64准备状态::特征不存在: 结果.状态 = 新特征写入状态::特征不存在; break;
                case 新特征I64准备状态::概念不存在: 结果.状态 = 新特征写入状态::概念不存在; break;
                case 新特征I64准备状态::材料类型不相容: 结果.状态 = 新特征写入状态::材料类型不相容; break;
                case 新特征I64准备状态::资源失败: 结果.状态 = 新特征写入状态::资源失败; break;
                case 新特征I64准备状态::预期已变化: 结果.状态 = 新特征写入状态::前提已变化; break;
                default: 结果.状态 = 新特征写入状态::入口拒绝; break;
                }
                return 结果;
            }
            const auto 提交 = 提交顶层I64更新(*准备.准备, {});
            if (提交.状态 != 基础节点组追加状态::已完成) {
                调试内部::最近I64写入诊断 = {特征节点.值, 2, static_cast<std::uint64_t>(提交.状态)};
                取消顶层I64更新(*准备.准备);
                结果.状态 = 提交.状态 == 基础节点组追加状态::资源失败
                    ? 新特征写入状态::资源失败
                    : 提交.状态 == 基础节点组追加状态::预期不符
                        ? 新特征写入状态::前提已变化 : 新特征写入状态::入口拒绝;
                return 结果;
            }
            结果 = 完成顶层I64更新(*准备.准备);
            结束顶层I64更新(*准备.准备);
            return 结果;
        }
        std::lock_guard 锁(新特征互斥);
        if (联合更新占用表.contains(特征节点)) {
            结果.状态 = 新特征写入状态::联合更新占用;
            return 结果;
        }
        if (!结构仍存在() || !有效(特征节点)) return 结果;
        const auto 特征 = 获取特征(特征节点);
        if (!特征) {
            结果.状态 = 节点仍存在(特征节点)
                ? 新特征写入状态::结构不一致
                : 新特征写入状态::特征不存在;
            return 结果;
        }
        const auto 概念 = 特征概念服务_.获取特征概念(特征->特征概念节点);
        if (!概念) {
            结果.状态 = 新特征写入状态::概念不存在;
            return 结果;
        }
        if (!准确值与概念相容(
            *概念, 新值, 特征值服务_, 存在引用读取接口_, 需求引用读取接口_)) {
            结果.状态 = 新特征写入状态::材料类型不相容;
            return 结果;
        }

        if(概念->比较规则==特征概念比较规则::概念集合身份判等){
            const auto status=准备特征初值保护(概念->节点,新值);
            if(status!=新特征写入状态::已完成){结果.状态=status;return 结果;}
            for(const auto& old:特征->历史不同值){
                const auto eq=特征概念服务_.执行比较规则(概念->材料类型,概念->比较规则,old,新值,特征值服务_);
                if(eq.状态!=特征概念规则状态::已完成 || !eq.相等)特征联合更新故障(L"概念集合历史签名读取失败。");
                if(*eq.相等){新值=old;break;}
            }
        }
        if (概念->比较规则 == 特征概念比较规则::服务任务集合身份判等
            || (概念->比较规则 == 特征概念比较规则::需求集合身份判等 || 概念->比较规则 == 特征概念比较规则::存在集合身份判等 || 概念->比较规则 == 特征概念比较规则::消息集合身份判等)) {
            // 首值没有历史可比较，也必须在任何事实写入前校验成员材料及类型身份。
            const auto 校验 = 按概念比较特征值(概念->节点, 新值, 新值);
            if (校验.状态 != 新特征比较状态::已完成
                || 校验.数值类型 != 新特征比较数值类型::精确判等
                || 校验.比较值 != 10000) {
                结果.状态 = 校验.状态 == 新特征比较状态::资源失败
                    ? 新特征写入状态::资源失败 : 校验.状态 == 新特征比较状态::前提已变化
                        ? 新特征写入状态::前提已变化 : 新特征写入状态::结构不一致;
                return 结果;
            }
        }

        if (概念->比较规则 == 特征概念比较规则::存在集合身份判等) {
            const auto* n = std::get_if<稳定编码>(&新值);
            const auto 根 = 特征概念服务_.比较单特征概念(概念->节点, 概念->节点);
            if (!n || !根.特征类型根)
                特征联合更新故障(L"存在集合历史/当前材料写前保护失败");
            const auto protection = 特征概念服务_.确保存在集合材料保护(*根.特征类型根, *n, 特征值服务_);
            if (protection == 特征概念规则状态::前提已变化) {
                结果.状态 = 新特征写入状态::前提已变化;
                return 结果;
            }
            if (protection != 特征概念规则状态::已完成)
                特征联合更新故障(L"存在集合历史/当前材料写前保护失败");
        }
        auto 值相等 = [&](const 新特征准确值& 左, const 新特征准确值& 右)
            -> std::optional<bool> {
            const auto 比较 = 特征概念服务_.执行比较规则(
                概念->材料类型, 概念->比较规则, 左, 右, 特征值服务_);
            if (比较.状态 != 特征概念规则状态::已完成 || !比较.相等) {
                return std::nullopt;
            }
            return *比较.相等;
        };

        bool 历史已有 = false;
        for (const auto& 历史值 : 特征->历史不同值) {
            const auto 相等 = 值相等(历史值, 新值);
            if (!相等) {
                结果.状态 = 新特征写入状态::结构不一致;
                return 结果;
            }
            if (*相等) {
                历史已有 = true;
                break;
            }
        }

        const auto 物理记录组 = 读取历史值命中记录(特征节点);
        if (!物理记录组) {
            结果.状态 = 新特征写入状态::结构不一致;
            return 结果;
        }
        std::optional<历史值命中物理记录> 原记录;
        for (const auto& 记录 : *物理记录组) {
            const auto 相等 = 值相等(记录.值, 新值);
            if (!相等) {
                结果.状态 = 新特征写入状态::结构不一致;
                return 结果;
            }
            if (*相等) {
                if (原记录) {
                    结果.状态 = 新特征写入状态::结构不一致;
                    return 结果;
                }
                原记录 = 记录;
            }
        }

        std::optional<基础字段关系> 旧直接历史字段;
        for (const auto& 字段 : 全局基础数据集.查询字段(
            特征节点, 历史值字段)) {
            const auto 值 = 解码准确值(字段);
            if (!值) {
                结果.状态 = 新特征写入状态::结构不一致;
                return 结果;
            }
            const auto 相等 = 值相等(*值, 新值);
            if (!相等) {
                结果.状态 = 新特征写入状态::结构不一致;
                return 结果;
            }
            if (*相等) {
                if (旧直接历史字段 || 原记录) {
                    结果.状态 = 新特征写入状态::结构不一致;
                    return 结果;
                }
                旧直接历史字段 = 字段;
            }
        }

        std::optional<历史值命中物理记录> 活动记录;
        bool 新建记录 = false;
        bool 修改过次数 = false;
        std::int64_t 原命中次数 = 0;
        if (原记录) {
            活动记录 = *原记录;
            原命中次数 = 原记录->命中次数;
            if (原命中次数 < (std::numeric_limits<std::int64_t>::max)()) {
                const auto 新次数 = 原命中次数 + 1;
                if (!全局基础数据集.修改字段值(
                    原记录->命中次数字段关系,
                    基础值{基础原始值{新次数}})) {
                    结果.状态 = 新特征写入状态::资源失败;
                    return 结果;
                }
                活动记录->命中次数 = 新次数;
                修改过次数 = true;
                结果.命中次数已增加 = true;
            }
        } else {
            const auto 初始次数 = 旧直接历史字段 ? std::int64_t{2} : std::int64_t{1};
            活动记录 = 建立历史值命中记录(特征节点, 新值, 初始次数);
            if (!活动记录) {
                结果.状态 = 新特征写入状态::资源失败;
                return 结果;
            }
            新建记录 = true;
            结果.命中次数已增加 = true;
            结果.历史集合已增加 = !历史已有;
        }

        const auto 回滚命中记录 = [&]() noexcept {
            if (!活动记录) return;
            if (新建记录) {
                删除历史值命中记录(*活动记录);
            } else if (修改过次数) {
                (void)全局基础数据集.修改字段值(
                    活动记录->命中次数字段关系,
                    基础值{基础原始值{原命中次数}});
            }
            结果.命中次数已增加 = false;
            结果.历史集合已增加 = false;
        };

        bool 当前相同 = false;
        if (特征->当前值) {
            const auto 相等 = 值相等(*特征->当前值, 新值);
            if (!相等) {
                回滚命中记录();
                结果.状态 = 新特征写入状态::结构不一致;
                return 结果;
            }
            当前相同 = *相等;
        }

        稳定编码 新当前字段关系{};
        std::optional<基础字段关系> 原当前字段关系;
        if (!当前相同) {
            const auto 当前字段组 = 全局基础数据集.查询字段(特征节点, 当前值字段);
            bool 写入成功 = false;
            if (当前字段组.empty()) {
                新当前字段关系 = 写入准确值字段(特征节点, 当前值字段, 新值);
                写入成功 = 有效(新当前字段关系);
            } else if (当前字段组.size() == 1) {
                原当前字段关系 = 当前字段组.front();
                写入成功 = 修改准确值字段(当前字段组.front().编码, 新值);
            }
            if (!写入成功) {
                回滚命中记录();
                结果.状态 = 当前字段组.size() > 1
                    ? 新特征写入状态::结构不一致
                    : 新特征写入状态::资源失败;
                return 结果;
            }
            结果.当前值已改变 = true;
        }

        const auto 回滚当前值 = [&]() noexcept {
            if (!结果.当前值已改变) return;
            if (有效(新当前字段关系)) {
                (void)全局基础数据集.删除字段(新当前字段关系);
            } else if (原当前字段关系 && 特征->当前值) {
                (void)修改准确值字段(
                    原当前字段关系->编码, *特征->当前值);
            }
            结果.当前值已改变 = false;
        };

        const auto 标准字段组 = 全局基础数据集.查询字段(特征节点, 标准值字段);
        if (标准字段组.size() > 1) {
            回滚当前值();
            回滚命中记录();
            结果.状态 = 新特征写入状态::结构不一致;
            return 结果;
        }
        bool 应替换标准值 = !特征->标准值;
        if (特征->标准值) {
            std::optional<std::int64_t> 当前标准次数;
            for (const auto& 历史值 : 特征->历史值命中信息) {
                const auto 相等 = 值相等(历史值.值, *特征->标准值);
                if (!相等) {
                    回滚当前值();
                    回滚命中记录();
                    结果.状态 = 新特征写入状态::结构不一致;
                    return 结果;
                }
                if (*相等) 当前标准次数 = 历史值.命中次数;
            }
            if (!当前标准次数) {
                回滚当前值();
                回滚命中记录();
                结果.状态 = 新特征写入状态::结构不一致;
                return 结果;
            }
            const auto 与标准相等 = 值相等(*特征->标准值, 新值);
            if (!与标准相等) {
                回滚当前值();
                回滚命中记录();
                结果.状态 = 新特征写入状态::结构不一致;
                return 结果;
            }
            应替换标准值 = !*与标准相等
                && 活动记录->命中次数 > *当前标准次数;
        }
        if (应替换标准值) {
            bool 写入成功 = false;
            if (标准字段组.empty()) {
                写入成功 = 有效(写入准确值字段(
                    特征节点, 标准值字段, 新值));
            } else {
                写入成功 = 修改准确值字段(标准字段组.front().编码, 新值);
            }
            if (!写入成功) {
                回滚当前值();
                回滚命中记录();
                结果.状态 = 新特征写入状态::资源失败;
                return 结果;
            }
            结果.标准值已改变 = true;
        }

        if (旧直接历史字段
            && !全局基础数据集.删除字段(旧直接历史字段->编码)) {
            结果.状态 = 新特征写入状态::值已更新但聚合未完成;
            return 结果;
        }

        return 完成添加值归组(*特征, 新值, 活动记录->记录节点, 结果);
    } catch (...) {
        结果.状态 = 结果.历史集合已增加
            || 结果.命中次数已增加
            || 结果.当前值已改变
            || 结果.标准值已改变
            ? 新特征写入状态::值已更新但聚合未完成
            : 新特征写入状态::资源失败;
        return 结果;
    }
}

新特征值添加结果 新_特征类::完成添加值归组(
    const 新特征信息& 原特征, const 新特征准确值& 新值,
    稳定编码 活动记录节点, 新特征值添加结果 结果,
    const void* 联合凭据) noexcept {
    const auto 收尾失败 = [&](int 行) noexcept {
        try {
            (void)记录逻辑错误日志(L"特征归组", L"完成添加值归组",
                L"特征=" + std::to_wstring(原特征.节点.值)
                + L"；活动记录=" + std::to_wstring(活动记录节点.值)
                + L"；失败行=" + std::to_wstring(行));
        } catch (...) {}
        结果.状态 = 新特征写入状态::值已更新但聚合未完成;
        return 结果;
    };
    try {
        const auto 特征节点 = 原特征.节点;
        const auto* 特征 = &原特征;
        const auto 概念 = 特征概念服务_.获取特征概念(原特征.特征概念节点);
        if (!概念) {
            return 收尾失败(__LINE__);
        }
        const auto 值相等 = [&](const 新特征准确值& 左, const 新特征准确值& 右)
            -> std::optional<bool> {
            const auto 比较 = 特征概念服务_.执行比较规则(
                概念->材料类型, 概念->比较规则, 左, 右, 特征值服务_);
            if (比较.状态 != 特征概念规则状态::已完成 || !比较.相等)
                return std::nullopt;
            return *比较.相等;
        };
        const auto 最新记录组 = 读取历史值命中记录(特征节点);
        if (!最新记录组 || 最新记录组->empty()) {
            return 收尾失败(__LINE__);
        }
        const auto 当前记录位置 = std::find_if(
            最新记录组->begin(), 最新记录组->end(),
            [&](const auto& 记录) { return 记录.记录节点 == 活动记录节点; });
        if (当前记录位置 == 最新记录组->end()) {
            return 收尾失败(__LINE__);
        }

        if (概念->材料类型 == 特征概念材料物理类型::存在节点引用
            || 概念->材料类型 == 特征概念材料物理类型::需求节点引用
            || 概念->材料类型 == 特征概念材料物理类型::信息节点引用) {
            结果.聚合结果.reset();
            结果.状态 = 结果.历史集合已增加
                    || 结果.命中次数已增加
                    || 结果.当前值已改变
                    || 结果.标准值已改变
                ? 新特征写入状态::已完成
                : 新特征写入状态::无变化;
            return 结果;
        }

        const auto 类型定位 = 特征概念服务_.比较单特征概念(
            特征->特征概念节点, 特征->特征概念节点);
        if (类型定位.状态 != 特征概念规则状态::已完成
            || !类型定位.特征类型根) {
            return 收尾失败(__LINE__);
        }
        constexpr std::int64_t 初始归组相似度阈值 = 9000;
        const bool 连续连接归组 =
            概念->材料类型 == 特征概念材料物理类型::I64标量;
        const auto 计算归组相似度 = [&](const 新特征准确值& 左,
            const 新特征准确值& 右) -> std::optional<std::int64_t> {
            if (连续连接归组) {
                const auto* 左I64 = std::get_if<std::int64_t>(&左);
                const auto* 右I64 = std::get_if<std::int64_t>(&右);
                return 左I64 && 右I64
                    ? std::optional<std::int64_t>{
                        计算单维相对相似度(*左I64, *右I64)}
                    : std::nullopt;
            }
            const auto* 左节点 = std::get_if<稳定编码>(&左);
            const auto* 右节点 = std::get_if<稳定编码>(&右);
            if (!左节点 || !右节点) return std::nullopt;
            return 计算节点材料接近度(
                *类型定位.特征类型根, 概念->材料类型,
                *左节点, *右节点, 特征值服务_, 特征概念服务_)
                .value_or(-1);
        };

        const auto 设置唯一准确值字段 = [&](稳定编码 节点,
            稳定编码 字段, const 新特征准确值& 值) {
            const auto 字段组 = 全局基础数据集.查询字段(节点, 字段);
            if (字段组.empty()) return 有效(写入准确值字段(节点, 字段, 值));
            if (联合凭据 && 字段组.size() == 1 && 解码准确值(字段组.front()) == 值)
                return true;
            return 字段组.size() == 1
                && 修改准确值字段(字段组.front().编码, 值);
        };

        const auto 建立或更新归组子特征 = [&](
            std::optional<稳定编码> 已有子特征,
            const std::vector<历史值命中物理记录>& 成员记录,
            const 历史值命中物理记录& 标准记录)
            -> std::optional<稳定编码> {
            const auto 子失败 = [&](int 行) -> std::optional<稳定编码> {
                try {
                    (void)记录逻辑错误日志(L"特征归组", L"建立或更新归组子特征",
                        L"父特征=" + std::to_wstring(特征节点.值)
                        + L"；已有子特征=" + std::to_wstring(已有子特征 ? 已有子特征->值 : 0)
                        + L"；成员数量=" + std::to_wstring(成员记录.size())
                        + L"；失败行=" + std::to_wstring(行));
                } catch (...) {}
                return std::nullopt;
            };
            const auto 子值域 = 历史记录形成有限值域(
                概念->材料类型, 成员记录);
            if (!子值域) return 子失败(__LINE__);
            稳定编码 子特征节点{};
            if (已有子特征) {
                const auto 子概念 = 读取唯一节点字段(
                    *已有子特征, 特征概念字段);
                const auto 子概念信息 = 子概念
                    ? 特征概念服务_.获取特征概念(*子概念) : std::nullopt;
                const auto 上位关系 = 子概念
                    ? 全局基础数据集.查询目标关系(
                        *子概念, 基础外部关系类型::父子)
                    : std::vector<基础外部关系>{};
                if (!子概念信息 || 上位关系.size() != 1) {
                    return 子失败(__LINE__);
                }
                子特征节点 = *已有子特征;
            } else {
                子特征节点 = 建立或取得子特征节点(特征节点, *子值域);
                if (!有效(子特征节点)) return 子失败(__LINE__);
                const auto 标记组 = 全局基础数据集.查询字段(
                    子特征节点, 归组子特征标记字段);
                if (标记组.empty()) {
                    if (!有效(全局基础数据集.添加字段值(
                        子特征节点, 归组子特征标记字段,
                        基础值{基础原始值{std::int64_t{1}}}))) {
                        return 子失败(__LINE__);
                    }
                } else if (标记组.size() != 1
                    || 读取唯一I64字段(
                        子特征节点, 归组子特征标记字段) != 1) {
                    return 子失败(__LINE__);
                }
            }

            if (联合凭据) {
                const auto [位置, 新增] = 联合更新占用表.emplace(子特征节点, 联合凭据);
                if (!新增 && 位置->second != 联合凭据)
                    特征联合更新故障(L"收尾子特征被其它联合更新占用");
            }
            auto 已有关联 = 全局基础数据集.查询字段(
                子特征节点, 历史值命中记录字段);
            for (const auto& 记录 : 成员记录) {
                const bool 已有 = std::any_of(
                    已有关联.begin(), 已有关联.end(), [&](const auto& 字段) {
                        const auto* 节点 = std::get_if<稳定编码>(&字段.内容);
                        return 节点 && *节点 == 记录.记录节点;
                    });
                if (!已有 && !有效(全局基础数据集.添加字段节点(
                    子特征节点, 历史值命中记录字段, 记录.记录节点))) {
                    return 子失败(__LINE__);
                }
            }
            std::vector<特征概念准确值> 聚合输入;
            聚合输入.reserve(成员记录.size());
            for (const auto& 记录 : 成员记录) 聚合输入.push_back(记录.值);
            const auto 子聚合 = 特征概念服务_.执行聚合规则(
                比较类型根(特征概念服务_, 概念->节点), 聚合输入, 特征值服务_);
            if ((子聚合.状态 != 特征概念规则状态::已完成
                    && 子聚合.状态 != 特征概念规则状态::无变化)
                || !子聚合.值域) {
                return 子失败(__LINE__);
            }
            const auto 原子聚合 = 联合凭据 ? 获取特征(子特征节点) : std::nullopt;
            const bool 子域需发布 = !原子聚合 || !原子聚合->实例历史聚合值域
                || *原子聚合->实例历史聚合值域 != *子聚合.值域;
            if (!设置唯一准确值字段(
                子特征节点, 标准值字段, 标准记录.值)
                || (子域需发布 && !发布历史聚合值域(
                    子特征节点, 概念->材料类型, *子聚合.值域))) {
                return 子失败(__LINE__);
            }
            const auto 子特征信息 = 获取特征(子特征节点);
            if (!子特征信息 || !同步实例所属概念(
                子特征节点, 子特征信息->特征概念节点,
                *子聚合.值域, 成员记录,
                特征值服务_, 特征概念服务_)) {
                return 子失败(__LINE__);
            }
            const bool 接收当前值 = std::any_of(
                成员记录.begin(), 成员记录.end(), [&](const auto& 记录) {
                    // 顶层联合路径允许接收组复用其独立同值记录；并非必须共享父record。
                    return 联合凭据 ? 记录.值 == 新值 : 记录.记录节点 == 活动记录节点;
                });
            if (接收当前值 && !设置唯一准确值字段(
                子特征节点, 当前值字段, 新值)) {
                return 子失败(__LINE__);
            }
            return 子特征节点;
        };

        const auto 子特征组 = 查询归组子特征(特征节点);
        if (子特征组.empty()) {
            bool 加入现有单区间 = !结果.历史集合已增加
                || 特征->历史不同值.empty();
            if (!加入现有单区间 && 特征->标准值) {
                if (连续连接归组) {
                    for (const auto& 历史值 : 特征->历史不同值) {
                        const auto 相似度 = 计算归组相似度(历史值, 新值);
                        if (!相似度) {
                            return 收尾失败(__LINE__);
                        }
                        if (*相似度 >= 初始归组相似度阈值) {
                            加入现有单区间 = true;
                            break;
                        }
                    }
                } else {
                    const auto 相似度 = 计算归组相似度(*特征->标准值, 新值);
                    if (!相似度) {
                        return 收尾失败(__LINE__);
                    }
                    加入现有单区间 = *相似度 >= 初始归组相似度阈值;
                }
            }

            if (加入现有单区间) {
                // 单一区间直接由本实例的正式所属概念表达，不再维护旁路概念字段。
            } else {
                std::vector<历史值命中物理记录> 原区间记录;
                for (const auto& 记录 : *最新记录组) {
                    if (记录.记录节点 != 活动记录节点) {
                        原区间记录.push_back(记录);
                    }
                }
                if (原区间记录.empty() || !特征->标准值) {
                    return 收尾失败(__LINE__);
                }
                const auto 原标准位置 = std::find_if(
                    原区间记录.begin(), 原区间记录.end(), [&](const auto& 记录) {
                        const auto 相等 = 值相等(记录.值, *特征->标准值);
                        return 相等 && *相等;
                    });
                if (原标准位置 == 原区间记录.end()) {
                    return 收尾失败(__LINE__);
                }
                const auto 原子特征 = 建立或更新归组子特征(
                    std::nullopt, 原区间记录, *原标准位置);
                const auto 新子特征 = 建立或更新归组子特征(
                    std::nullopt,
                    std::vector<历史值命中物理记录>{*当前记录位置},
                    *当前记录位置);
                if (!原子特征 || !新子特征) {
                    return 收尾失败(__LINE__);
                }
                结果.接收子特征节点 = *新子特征;
            }
        } else {
            struct 候选区间 final {
                稳定编码 子特征;
                std::vector<历史值命中物理记录> 记录;
                历史值命中物理记录 标准;
                std::int64_t 标准相似度 = -1;
                bool 已含当前记录 = false;
            };
            std::vector<候选区间> 候选组;
            std::optional<候选区间> 已属区间;
            for (const auto 子特征 : 子特征组) {
                const auto 子记录 = 读取历史值命中记录(子特征);
                const auto 子标准字段组 = 全局基础数据集.查询字段(
                    子特征, 标准值字段);
                const auto 子标准值 = 子标准字段组.size() == 1
                    ? 解码准确值(子标准字段组.front()) : std::nullopt;
                if (!子标准值 || !子记录 || 子记录->empty()) {
                    return 收尾失败(__LINE__);
                }
                const auto 标准位置 = std::find_if(
                    子记录->begin(), 子记录->end(), [&](const auto& 记录) {
                        const auto 相等 = 值相等(记录.值, *子标准值);
                        return 相等 && *相等;
                    });
                if (标准位置 == 子记录->end()) {
                    return 收尾失败(__LINE__);
                }
                const bool 已含 = std::any_of(
                    子记录->begin(), 子记录->end(), [&](const auto& 记录) {
                        return 记录.记录节点 == 活动记录节点;
                    });
                const auto 标准相似度 = 计算归组相似度(标准位置->值, 新值);
                if (!标准相似度) {
                    return 收尾失败(__LINE__);
                }
                候选区间 候选{子特征, *子记录, *标准位置, *标准相似度, 已含};
                if (已含) {
                    if (已属区间) {
                        结果.状态 = 新特征写入状态::结构不一致;
                        return 结果;
                    }
                    已属区间 = 候选;
                    continue;
                }
                bool 连接 = *标准相似度 >= 初始归组相似度阈值;
                if (连续连接归组 && !连接) {
                    for (const auto& 记录 : *子记录) {
                        const auto 相似度 = 计算归组相似度(记录.值, 新值);
                        if (!相似度) {
                            return 收尾失败(__LINE__);
                        }
                        if (*相似度 >= 初始归组相似度阈值) {
                            连接 = true;
                            break;
                        }
                    }
                }
                if (连接) 候选组.push_back(std::move(候选));
            }

            候选区间 接收区间;
            if (已属区间) {
                接收区间 = *已属区间;
            } else if (!候选组.empty()) {
                std::sort(候选组.begin(), 候选组.end(), [](const auto& 左, const auto& 右) {
                    if (左.标准相似度 != 右.标准相似度) {
                        return 左.标准相似度 > 右.标准相似度;
                    }
                    return 左.子特征 < 右.子特征;
                });
                接收区间 = 候选组.front();
                const bool 已有同值 = 联合凭据 && std::any_of(
                    接收区间.记录.begin(), 接收区间.记录.end(),
                    [&](const auto& 记录) { return 记录.值 == 新值; });
                if (!已有同值) 接收区间.记录.push_back(*当前记录位置);
            } else {
                const auto 新子特征 = 建立或更新归组子特征(
                    std::nullopt,
                    std::vector<历史值命中物理记录>{*当前记录位置},
                    *当前记录位置);
                if (!新子特征) {
                    return 收尾失败(__LINE__);
                }
                结果.接收子特征节点 = *新子特征;
            }
            if (!结果.接收子特征节点) {
                auto 新标准 = 接收区间.标准;
                if (联合凭据) {
                    // 只让真正进入该组的成员竞争；父同值记录可能没有加入。
                    for (const auto& 成员 : 接收区间.记录)
                        if (成员.命中次数 > 新标准.命中次数) 新标准 = 成员;
                } else if (当前记录位置->命中次数 > 新标准.命中次数) {
                    新标准 = *当前记录位置;
                }
                const auto 已更新子特征 = 建立或更新归组子特征(
                    接收区间.子特征, 接收区间.记录, 新标准);
                if (!已更新子特征) {
                    return 收尾失败(__LINE__);
                }
                结果.接收子特征节点 = *已更新子特征;
            }
        }

        auto 聚合输入 = 特征->历史不同值;
        if (结果.历史集合已增加) 聚合输入.push_back(新值);
        结果.聚合结果 = 特征概念服务_.执行聚合规则(
            比较类型根(特征概念服务_, 概念->节点), 聚合输入, 特征值服务_);
        if (结果.聚合结果->状态 != 特征概念规则状态::已完成
            && 结果.聚合结果->状态 != 特征概念规则状态::无变化) {
            return 收尾失败(__LINE__);
        }
        if (!结果.聚合结果->值域) {
            return 收尾失败(__LINE__);
        }
        const bool 值域需要写回 = !特征->实例历史聚合值域
            || *特征->实例历史聚合值域 != *结果.聚合结果->值域;
        if (值域需要写回
            && !发布历史聚合值域(
                特征节点, 概念->材料类型, *结果.聚合结果->值域)) {
            return 收尾失败(__LINE__);
        }
        if (!同步实例所属概念(
            特征节点, 特征->特征概念节点,
            *结果.聚合结果->值域, *最新记录组,
            特征值服务_, 特征概念服务_)) {
            return 收尾失败(__LINE__);
        }
        if (!结果.历史集合已增加
            && !结果.命中次数已增加
            && !结果.当前值已改变
            && !结果.标准值已改变
            && !值域需要写回) {
            结果.状态 = 新特征写入状态::无变化;
            return 结果;
        }
        结果.状态 = 新特征写入状态::已完成;
        return 结果;
    } catch (...) {
        return 收尾失败(__LINE__);
    }
}

新特征引用集合保护结果 新_特征类::捕获引用集合更新保护(稳定编码 节点) const noexcept {
    return 捕获引用集合更新保护内部(节点, false);
}
新特征引用集合保护结果 新_特征类::捕获引用集合更新保护内部(
    稳定编码 节点, bool 允许未知消息) const noexcept {
    using S = 新特征引用集合保护状态;
    try {
        std::lock_guard 锁(新特征互斥);
        const auto 顶层 = 获取特征(节点);
        if (!顶层 || 顶层->上级特征节点) return {};
        const auto* 当前材料 = 顶层->当前值 ? std::get_if<稳定编码>(&*顶层->当前值) : nullptr;
        if (顶层->当前值 && !当前材料) return {};
        const auto 定义 = 特征概念服务_.读取特征概念定义保护(顶层->特征概念节点);
        if (定义.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
        if (定义.前提已变化) return {S::前提已变化, {}};
        if (定义.状态 != 基础结构操作状态::已完成 || !定义.信息) return {S::结构不一致, {}};
        if ((定义.信息->定义.比较规则 != 特征概念比较规则::需求集合身份判等 && 定义.信息->定义.比较规则 != 特征概念比较规则::存在集合身份判等
            && 定义.信息->定义.比较规则 != 特征概念比较规则::概念集合身份判等
            && 定义.信息->定义.比较规则 != 特征概念比较规则::消息集合身份判等)) return {};
        if (!当前材料 && (!允许未知消息 || 定义.信息->定义.比较规则 != 特征概念比较规则::消息集合身份判等))
            return {};
        if(定义.信息->定义.比较规则==特征概念比较规则::概念集合身份判等){
            const auto complete=读取特征完整保护(节点);
            if(complete.状态==新特征完整读取状态::资源失败)return {S::资源失败,{}};
            if(complete.状态!=新特征完整读取状态::已读取 || !complete.信息)return {S::前提已变化,{}};
            新特征引用集合保护信息 out{complete.信息->特征,complete.信息->特征类型根,*当前材料,{},complete.信息->完整保护组};
            const auto status=特征概念服务_.读取概念集合成员(*顶层->当前值,特征值服务_,out.当前需求节点组);
            if(status==特征概念规则状态::资源失败)return {S::资源失败,{}};
            if(status!=特征概念规则状态::已完成)return {S::结构不一致,{}};
            return {S::已读取,std::move(out)};
        }
        if (顶层->当前值) {
            const auto 合法 = 按概念比较特征值(定义.信息->类型根, *顶层->当前值, *顶层->当前值);
            if (合法.状态 == 新特征比较状态::资源失败) return {S::资源失败, {}};
            if (合法.状态 == 新特征比较状态::前提已变化) return {S::前提已变化, {}};
            if (合法.状态 != 新特征比较状态::已完成 || 合法.比较值 != 10000) return {S::结构不一致, {}};
        }
        const auto 子树 = 枚举特征保护子树(节点);
        std::map<稳定编码, 新特征信息> 特征组;
        std::map<稳定编码, std::vector<历史值命中物理记录>> 记录组;
        std::map<稳定编码, 基础联合节点快照> 已有保护;
        std::set<稳定编码> 编码组;
        const auto 加保护 = [&](const auto& 组) {
            for (const auto& s : 组) {
                const auto [i, 新] = 已有保护.emplace(s.结构.节点.编码, s);
                if (!新 && !联合快照相等(i->second, s)) return false;
                编码组.insert(s.结构.节点.编码);
            }
            return true;
        };
        if (!加保护(定义.预期节点组)) return {S::前提已变化, {}};
        const auto 加材料 = [&](const 新特征准确值& 值) {
            const auto* n = std::get_if<稳定编码>(&值);
            const auto m = n ? 特征值服务_.获取特征值(*n) : std::nullopt;
            const auto* v = m ? std::get_if<std::vector<std::uint64_t>>(&m->材料) : nullptr;
            if (!n || !v) return false;
            if (定义.信息->定义.比较规则 == 特征概念比较规则::消息集合身份判等) {
                std::vector<稳定编码> 消息;
                std::vector<基础联合节点快照> 保护;
                const auto 状态 = 特征概念服务_.读取消息集合成员(值, 特征值服务_, 消息, &保护);
                if (状态 == 特征概念规则状态::资源失败) throw std::bad_alloc{};
                if (状态 == 特征概念规则状态::前提已变化
                    || 状态 == 特征概念规则状态::值不存在) throw S::前提已变化;
                if (状态 != 特征概念规则状态::已完成) return false;
                if (!加保护(保护)) throw S::前提已变化;
            }
            编码组.insert(*n);
            for (const auto d : *v) 编码组.insert(稳定编码{d});
            return true;
        };
        for (const auto f : 子树) {
            const auto v = 获取特征(f);
            const auto h = 读取历史值命中记录(f);
            if (!v || !h) return {S::结构不一致, {}};
            特征组.emplace(f, *v); 记录组.emplace(f, *h); 编码组.insert(f);
            // 实例域是feature owner私有结构；只跟随明确拥有边，不递归任意引用。
            for (const auto 键 : {实例区间值字段, 实例历史聚合值域字段}) {
                for (const auto& 引用 : 全局基础数据集.查询字段(f, 键)) {
                    const auto* 域 = std::get_if<稳定编码>(&引用.内容);
                    if (!域) return {S::结构不一致, {}};
                    const auto 批 = 全局基础数据集.查询节点组完整结构({*域});
                    if (批.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
                    if (批.状态 != 基础结构操作状态::已完成 || 批.节点组.size() != 1 || !批.节点组[0].快照)
                        return {S::结构不一致, {}};
                    const auto& 快照 = *批.节点组[0].快照;
                    if (!加保护(std::vector<基础联合节点快照>{快照})) return {S::前提已变化, {}};
                    for (const auto& 项 : 快照.结构.字段组) {
                        if (项.字段节点 == 非I64值域字段) {
                            const auto* 材料 = std::get_if<稳定编码>(&项.内容);
                            if (!材料 || !加材料(新特征准确值{*材料})) return {S::结构不一致, {}};
                        } else if (项.字段节点 == 结构化分量字段) {
                            const auto* 分量 = std::get_if<稳定编码>(&项.内容);
                            if (!分量) return {S::结构不一致, {}};
                            编码组.insert(*分量);
                        }
                    }
                }
            }
            for (const auto& x : *h) 编码组.insert(x.记录节点);
            for (const auto& x : v->历史不同值) if (!加材料(x)) return {S::结构不一致, {}};
            if (v->当前值 && !加材料(*v->当前值)) return {S::结构不一致, {}};
            if (v->标准值 && !加材料(*v->标准值)) return {S::结构不一致, {}};
            const auto c = 特征概念服务_.读取特征概念定义保护(v->特征概念节点);
            if (c.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
            if (c.前提已变化) return {S::前提已变化, {}};
            if (c.状态 != 基础结构操作状态::已完成 || !c.信息) return {S::结构不一致, {}};
            if (!加保护(c.预期节点组)) return {S::前提已变化, {}};
        }
        const auto b = 全局基础数据集.查询节点组完整结构({编码组.begin(), 编码组.end()});
        if (b.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
        if (b.状态 != 基础结构操作状态::已完成 || b.节点组.size() != 编码组.size())
            return {S::结构不一致, {}};
        新特征引用集合保护信息 out{*顶层, 定义.信息->类型根, 当前材料 ? *当前材料 : 稳定编码{}, {}, {}};
        std::map<稳定编码, const 基础联合节点快照*> 图;
        for (const auto& x : b.节点组) {
            if (!x.快照) return {S::结构不一致, {}};
            图.emplace(x.查询节点, &*x.快照);
            if (const auto i = 已有保护.find(x.查询节点);
                i != 已有保护.end() && !联合快照相等(i->second, *x.快照)) return {S::前提已变化, {}};
            out.完整保护组.push_back(*x.快照);
        }
        // 将同批历史记录逐项与载荷对应；不能只核验顶层当前材料。
        for (const auto& [f, 组] : 记录组) for (const auto& h : 组) {
            std::optional<新特征准确值> 值;
            std::optional<std::int64_t> 次数;
            std::optional<稳定编码> 所属;
            for (const auto& x : 图.at(h.记录节点)->结构.字段组) {
                if (x.字段节点 == 历史值记录准确值字段) 值 = 解码准确值(x);
                if (x.字段节点 == 历史值记录命中次数字段) 次数 = std::get<std::int64_t>(std::get<基础值>(x.内容).材料);
                if (x.字段节点 == 历史值记录所属特征字段) 所属 = std::get<稳定编码>(x.内容);
            }
            if (值 != h.值 || 次数 != h.命中次数 || 所属 != h.所属特征) return {S::前提已变化, {}};
        }
        if (枚举特征保护子树(节点) != 子树) return {S::前提已变化, {}};
        for (const auto& [f, v] : 特征组) if (获取特征(f) != std::optional<新特征信息>{v})
            return {S::前提已变化, {}};
        if (!复核联合快照(out.完整保护组)) return {S::前提已变化, {}};
        if (当前材料) {
            const auto m = 特征值服务_.获取特征值(*当前材料);
            const auto* 成员 = m ? std::get_if<std::vector<std::uint64_t>>(&m->材料) : nullptr;
            if (!成员) return {S::结构不一致, {}};
            for (const auto n : *成员) out.当前需求节点组.push_back(稳定编码{n});
        }
        std::sort(out.当前需求节点组.begin(), out.当前需求节点组.end());
        out.当前需求节点组.erase(std::unique(out.当前需求节点组.begin(), out.当前需求节点组.end()), out.当前需求节点组.end());
        return {S::已读取, std::move(out)};
    } catch (S 状态) { return {状态, {}}; }
    catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (const std::length_error&) { return {S::资源失败, {}}; }
    catch (...) { return {S::结构不一致, {}}; }
}

基础结构自键读回 读取恢复服务特征结构(const 基础持久视图& 视图) {
    std::array<std::string_view, 特征结构自键组.size()> 标记{};
    for (std::size_t i = 0; i < 标记.size(); ++i)
        标记[i] = 特征结构自键组[i].标记;
    return 读取基础结构自键(视图, 标记);
}

基础结构操作状态 核验恢复服务对象特征(const 基础持久视图& 视图,
    const 基础结构自键读回& 键组, 稳定编码 F, 稳定编码 FT) {
    using S = 基础结构操作状态;
    if (!有效(F) || !有效(FT) || F == FT) return S::入口拒绝;
    if (键组.状态 != S::已完成) return 键组.状态;
    try {
        const auto 实际键组 = 读取恢复服务特征结构(视图);
        if (实际键组.状态 != S::已完成) return 实际键组.状态;
        if (键组.节点组 != 实际键组.节点组) return S::内部不一致;
        const auto 键 = [&](const 稳定编码* 位置) { return 查找恢复特征结构键(实际键组, 位置); };
        const auto& 数据 = 视图.结构();
        const auto 读取 = 数据.查询完整节点结构(F);
        if (读取.状态 != S::已完成) return 读取.状态;
        if (!读取.结构 || 读取.结构->节点.编码 != F) return S::内部不一致;
        const auto 类型 = 数据.查询字段(F, 键(&节点类型字段));
        const auto 概念 = 数据.查询字段(F, 键(&特征概念字段));
        if (类型.size() != 1 || 类型.front().内容 != 基础字段内容{键(&特征节点类型)}
            || 概念.size() != 1 || 概念.front().内容 != 基础字段内容{FT})
            return S::内部不一致;
        const std::array 禁止字段{
            键(&归组子特征标记字段), 键(&当前值字段), 键(&标准值字段), 键(&历史值字段),
            键(&历史值命中记录字段), 键(&实例区间值字段), 键(&实例历史聚合值域字段)
        };
        if (std::ranges::any_of(读取.结构->字段组, [&](const auto& 字段) {
            return std::ranges::find(禁止字段, 字段.字段节点) != 禁止字段.end();
        })) return S::内部不一致;
        using R = 基础外部关系类型;
        if (!数据.查询源关系(F, R::父子).empty() || !数据.查询目标关系(F, R::父子).empty())
            return S::内部不一致;
        return S::已完成;
    } catch (const std::bad_alloc&) {
        return S::资源失败;
    } catch (const std::length_error&) {
        return S::资源失败;
    }
}

} // namespace 海中鱼巣
