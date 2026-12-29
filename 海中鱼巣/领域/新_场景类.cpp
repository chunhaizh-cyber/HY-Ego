#include "新_场景类.h"
#include "../核心/治理分段计时.h"
#include "结构键.绑定.h"
#include "抽象材料.操作.h"
#include "世界挂接.全局根.h"
#include "../核心/容错检查.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <map>
#include <mutex>
#include <new>
#include <set>
#include <stdexcept>
#include <tuple>
#include <utility>

namespace 海中鱼巣 {

struct 新任务治理场景发布准备::内容 final {
    const 新_场景类* 所有者;
    稳定编码 场景, 专属概念;
    新任务虚拟存在引用 目标;
    基础封存追加片段 片段;
    std::vector<基础联合节点快照> 撤销预期;
};
新任务治理场景发布准备::新任务治理场景发布准备(std::shared_ptr<const 内容> 值) noexcept
    : 内容_(std::move(值)) {}
稳定编码 新任务治理场景发布准备::候选场景节点() const noexcept { return 内容_->场景; }
const 基础封存追加片段& 新任务治理场景发布准备::场景片段() const noexcept { return 内容_->片段; }

struct 新方法治理场景发布准备::内容 final {
    const 新_场景类* 所有者;
    稳定编码 场景, 专属概念;
    新方法虚拟存在引用 目标;
    基础封存追加片段 片段;
    std::vector<基础联合节点快照> 撤销预期;
};
新方法治理场景发布准备::新方法治理场景发布准备(std::shared_ptr<const 内容> 值) noexcept
    : 内容_(std::move(值)) {}
稳定编码 新方法治理场景发布准备::候选场景节点() const noexcept { return 内容_->场景; }
const 基础封存追加片段& 新方法治理场景发布准备::场景片段() const noexcept { return 内容_->片段; }

namespace {

std::recursive_mutex 新场景互斥;

稳定编码 场景身份字段{};
稳定编码 场景节点类型{};
稳定编码 成员存在字段{};
稳定编码 边界存在字段{};
稳定编码 状态列表字段{};
稳定编码 动态列表字段{};
稳定编码 根用途字段{}, 治理引用类型字段{}, 治理引用类型{}, 所属治理场景字段{};
稳定编码 来源子场景来源字段{}, 接收语言解释成员字段{}, 接收指代实例成员字段{};
稳定编码 局部组成消息字段{}, 局部组成定义字段{}, 局部组成范围字段{}, 局部组成状态字段{};
稳定编码 局部对象来源字段{}, 局部对象构式字段{}, 局部对象范围字段{};
稳定编码 局部具名特征字段{}, 局部具名特征消息字段{}, 局部具名特征定义字段{}, 局部具名特征范围字段{};
稳定编码 临时交互索引字段{}, 临时交互来源字段{}, 临时交互自我字段{},
    临时交互对端字段{}, 临时交互窗口字段{};

稳定编码 本窗目标描述索引{}, 本窗目标描述来源字段{}, 本窗目标描述正文{}, 本窗目标对应编码{}, 本窗目标对应验收选择{};

bool 临时交互根标记(const 基础联合节点快照& 快照) {
    return std::ranges::any_of(快照.结构.字段组,
        [](const auto& 字段) { return 字段.字段节点 == 临时交互来源字段; });
}
稳定编码 治理引用种类字段{}, 治理参与节点字段{}, 治理任务字段{};
稳定编码 治理虚拟存在字段{}, 治理状态特征字段{}, 治理现实来源场景字段{};
稳定编码 治理所属任务字段{}, 治理所属虚拟存在字段{}, 治理所属状态特征字段{};
稳定编码 治理所属方法字段{}, 治理所属方法虚拟存在字段{}, 治理所属方法启用特征字段{};
稳定编码 治理方法字段{}, 治理方法虚拟存在字段{}, 治理方法启用特征字段{};

struct 场景自键 final {
    std::string_view 标记;
    稳定编码* 节点;
};

稳定编码 抽象结果宿主{}, 抽象来源消息{}, 抽象来源前提{}, 抽象作用位置{}, 抽象建立调用{}, 抽象成员归属{}, 抽象成员类别{};
constexpr std::array<场景自键, 56> 场景自键组{{
    {"HY-Ego/4202/场景身份字段/v1", &场景身份字段},
    {"HY-Ego/4202/场景节点类型/v1", &场景节点类型},
    {"HY-Ego/4202/成员存在字段/v1", &成员存在字段},
    {"HY-Ego/4202/边界存在字段/v1", &边界存在字段},
    {"HY-Ego/4202/状态列表字段/v1", &状态列表字段},
    {"HY-Ego/4202/动态列表字段/v1", &动态列表字段},
    {"HY-Ego/4202/根用途字段/v1", &根用途字段},
    {"HY-Ego/4202/来源子场景来源字段/v1", &来源子场景来源字段},
    {"HY-Ego/4202/临时交互索引字段/v1", &临时交互索引字段},
    {"HY-Ego/4202/临时交互来源字段/v1", &临时交互来源字段},
    {"HY-Ego/4202/临时交互自我字段/v1", &临时交互自我字段},
    {"HY-Ego/4202/临时交互对端字段/v1", &临时交互对端字段},
    {"HY-Ego/4202/临时交互窗口字段/v1", &临时交互窗口字段},
    {"HY-Ego/4202/接收语言解释成员字段/v1", &接收语言解释成员字段},
    {"HY-Ego/4202/接收指代实例成员字段/v1", &接收指代实例成员字段},
    {"HY-Ego/4202/局部组成消息字段/v1", &局部组成消息字段},
    {"HY-Ego/4202/局部组成定义字段/v1", &局部组成定义字段},
    {"HY-Ego/4202/局部组成范围字段/v1", &局部组成范围字段},
    {"HY-Ego/4202/局部组成状态字段/v1", &局部组成状态字段},
    {"HY-Ego/4202/局部对象来源字段/v1", &局部对象来源字段},
    {"HY-Ego/4202/局部对象构式字段/v1", &局部对象构式字段},
    {"HY-Ego/4202/局部对象范围字段/v1", &局部对象范围字段},
    {"HY-Ego/4202/局部具名特征字段/v1", &局部具名特征字段},
    {"HY-Ego/4202/局部具名特征消息字段/v1", &局部具名特征消息字段},
    {"HY-Ego/4202/局部具名特征定义字段/v1", &局部具名特征定义字段},
    {"HY-Ego/4202/局部具名特征范围字段/v1", &局部具名特征范围字段},
    {"HY-Ego/4202/治理引用类型字段/v1", &治理引用类型字段},
    {"HY-Ego/4202/治理引用类型/v1", &治理引用类型},
    {"HY-Ego/4202/所属治理场景字段/v1", &所属治理场景字段},
    {"HY-Ego/4202/治理引用种类字段/v1", &治理引用种类字段},
    {"HY-Ego/4202/治理参与节点字段/v1", &治理参与节点字段},
    {"HY-Ego/4202/治理任务字段/v1", &治理任务字段},
    {"HY-Ego/4202/治理虚拟存在字段/v1", &治理虚拟存在字段},
    {"HY-Ego/4202/治理状态特征字段/v1", &治理状态特征字段},
    {"HY-Ego/4202/治理现实来源场景字段/v1", &治理现实来源场景字段},
    {"HY-Ego/4202/治理所属任务字段/v1", &治理所属任务字段},
    {"HY-Ego/4202/治理所属虚拟存在字段/v1", &治理所属虚拟存在字段},
    {"HY-Ego/4202/治理所属状态特征字段/v1", &治理所属状态特征字段},
    {"HY-Ego/4202/治理所属方法字段/v1", &治理所属方法字段},
    {"HY-Ego/4202/治理所属方法虚拟存在字段/v1", &治理所属方法虚拟存在字段},
    {"HY-Ego/4202/治理所属方法启用特征字段/v1", &治理所属方法启用特征字段},
    {"HY-Ego/4202/治理方法字段/v1", &治理方法字段},
    {"HY-Ego/4202/治理方法虚拟存在字段/v1", &治理方法虚拟存在字段},
    {"HY-Ego/4202/治理方法启用特征字段/v1", &治理方法启用特征字段},
    {"HY-Ego/4202/本窗目标描述索引/v1", &本窗目标描述索引},
    {"HY-Ego/4202/本窗目标描述来源字段/v1", &本窗目标描述来源字段},
    {"HY-Ego/4202/本窗目标描述正文/v1", &本窗目标描述正文},
    {"HY-Ego/4202/本窗目标对应编码/v1", &本窗目标对应编码},
    {"HY-Ego/4202/本窗目标对应验收选择/v1", &本窗目标对应验收选择},
    {"HY-Ego/4202/抽象结果宿主/v1", &抽象结果宿主},
    {"HY-Ego/4202/抽象来源消息/v1", &抽象来源消息},
    {"HY-Ego/4202/抽象来源前提/v1", &抽象来源前提},
    {"HY-Ego/4202/抽象作用位置/v1", &抽象作用位置},
    {"HY-Ego/4202/抽象建立调用/v1", &抽象建立调用},
    {"HY-Ego/4202/抽象成员归属/v1", &抽象成员归属},
    {"HY-Ego/4202/抽象成员类别/v1", &抽象成员类别},
}};

constexpr std::size_t 场景身份索引 = 0;
constexpr std::size_t 场景类型索引 = 1;
constexpr std::size_t 场景成员索引 = 2;
constexpr std::size_t 场景状态列表索引 = 4;
constexpr std::size_t 场景动态列表索引 = 5;
constexpr std::size_t 场景根用途索引 = 6;
constexpr std::size_t 场景临时来源索引 = 9;
static_assert(场景自键组[场景身份索引].节点 == &场景身份字段
    && 场景自键组[场景类型索引].节点 == &场景节点类型
    && 场景自键组[场景成员索引].节点 == &成员存在字段
    && 场景自键组[场景状态列表索引].节点 == &状态列表字段
    && 场景自键组[场景动态列表索引].节点 == &动态列表字段
    && 场景自键组[场景根用途索引].节点 == &根用途字段
    && 场景自键组[场景临时来源索引].节点 == &临时交互来源字段);

[[noreturn]] void 治理场景工程失败(const char* 原因) {
    throw std::runtime_error(原因);
}

[[noreturn]] void 报告治理场景工程异常() noexcept {
    try { throw; }
    catch (const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"场景治理组织",
            L"治理场景引用、用途或状态动态组织发生工程异常；保留事实并终止。", e.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"场景治理组织",
            L"治理场景组织发生未知工程异常；保留事实并终止。");
    }
}

constexpr std::int64_t 场景组成子场景关系角色 = 3;

bool 节点仍存在(稳定编码 节点) noexcept {
    return 有效(节点) && 全局基础数据集.查询节点(节点).has_value();
}

bool 结构已初始化() noexcept {
    return 有效(场景身份字段)
        && 有效(场景节点类型)
        && 有效(成员存在字段)
        && 有效(边界存在字段)
        && 有效(状态列表字段)
        && 有效(动态列表字段) && 有效(根用途字段) && 有效(来源子场景来源字段)
        && 有效(临时交互索引字段) && 有效(临时交互来源字段) && 有效(临时交互自我字段)
        && 有效(临时交互对端字段) && 有效(临时交互窗口字段)
        && 有效(本窗目标描述索引) && 有效(本窗目标描述来源字段) && 有效(本窗目标描述正文)
        && 有效(本窗目标对应编码) && 有效(本窗目标对应验收选择)
        && 有效(抽象结果宿主) && 有效(抽象来源消息) && 有效(抽象来源前提)
        && 有效(抽象作用位置) && 有效(抽象建立调用) && 有效(抽象成员归属)
        && 有效(抽象成员类别)
        && 有效(接收语言解释成员字段) && 有效(接收指代实例成员字段)
        && 有效(局部组成消息字段) && 有效(局部组成定义字段)
        && 有效(局部组成范围字段) && 有效(局部组成状态字段)
        && 有效(局部对象来源字段) && 有效(局部对象构式字段) && 有效(局部对象范围字段)
        && 有效(局部具名特征字段) && 有效(局部具名特征消息字段)
        && 有效(局部具名特征定义字段) && 有效(局部具名特征范围字段)
        && 有效(治理引用类型字段) && 有效(治理引用类型) && 有效(所属治理场景字段)
        && 有效(治理引用种类字段) && 有效(治理参与节点字段) && 有效(治理任务字段)
        && 有效(治理虚拟存在字段) && 有效(治理状态特征字段) && 有效(治理现实来源场景字段)
        && 有效(治理所属任务字段) && 有效(治理所属虚拟存在字段) && 有效(治理所属状态特征字段)
        && 有效(治理所属方法字段) && 有效(治理所属方法虚拟存在字段) && 有效(治理所属方法启用特征字段)
        && 有效(治理方法字段) && 有效(治理方法虚拟存在字段) && 有效(治理方法启用特征字段);
}

bool 结构仍存在() noexcept {
    return 结构已初始化()
        && 节点仍存在(场景身份字段)
        && 节点仍存在(场景节点类型)
        && 节点仍存在(成员存在字段)
        && 节点仍存在(边界存在字段)
        && 节点仍存在(状态列表字段)
        && 节点仍存在(动态列表字段) && 节点仍存在(根用途字段)
        && 节点仍存在(临时交互索引字段) && 节点仍存在(临时交互来源字段)
        && 节点仍存在(临时交互自我字段) && 节点仍存在(临时交互对端字段)
        && 节点仍存在(临时交互窗口字段)
        && 节点仍存在(本窗目标描述索引) && 节点仍存在(本窗目标描述来源字段) && 节点仍存在(本窗目标描述正文)
        && 节点仍存在(本窗目标对应编码) && 节点仍存在(本窗目标对应验收选择)
        && 节点仍存在(抽象结果宿主) && 节点仍存在(抽象来源消息) && 节点仍存在(抽象来源前提)
        && 节点仍存在(抽象作用位置) && 节点仍存在(抽象建立调用) && 节点仍存在(抽象成员归属)
        && 节点仍存在(抽象成员类别)
        && 节点仍存在(来源子场景来源字段) && 节点仍存在(接收语言解释成员字段)
        && 节点仍存在(接收指代实例成员字段)
        && 节点仍存在(局部组成消息字段) && 节点仍存在(局部组成定义字段)
        && 节点仍存在(局部组成范围字段) && 节点仍存在(局部组成状态字段)
        && 节点仍存在(局部对象来源字段) && 节点仍存在(局部对象构式字段) && 节点仍存在(局部对象范围字段)
        && 节点仍存在(局部具名特征字段) && 节点仍存在(局部具名特征消息字段)
        && 节点仍存在(局部具名特征定义字段) && 节点仍存在(局部具名特征范围字段)
        && 节点仍存在(治理引用类型字段) && 节点仍存在(治理引用类型)
        && 节点仍存在(所属治理场景字段) && 节点仍存在(治理引用种类字段)
        && 节点仍存在(治理参与节点字段) && 节点仍存在(治理任务字段)
        && 节点仍存在(治理虚拟存在字段) && 节点仍存在(治理状态特征字段)
        && 节点仍存在(治理现实来源场景字段) && 节点仍存在(治理所属任务字段)
        && 节点仍存在(治理所属虚拟存在字段) && 节点仍存在(治理所属状态特征字段)
        && 节点仍存在(治理所属方法字段) && 节点仍存在(治理所属方法虚拟存在字段)
        && 节点仍存在(治理所属方法启用特征字段) && 节点仍存在(治理方法字段)
        && 节点仍存在(治理方法虚拟存在字段) && 节点仍存在(治理方法启用特征字段);
}

std::optional<稳定编码> 读取唯一节点字段(
    稳定编码 节点, 稳定编码 字段) {
    const auto 字段组 = 全局基础数据集.查询字段(节点, 字段);
    if (字段组.size() != 1) return std::nullopt;
    const auto* 目标 = std::get_if<稳定编码>(&字段组.front().内容);
    return 目标 ? std::optional<稳定编码>{*目标} : std::nullopt;
}

void 排序去重(std::vector<稳定编码>& 节点组) {
    std::sort(节点组.begin(), 节点组.end());
    节点组.erase(std::unique(节点组.begin(), 节点组.end()), 节点组.end());
}

void 读取场景写集预期(基础节点组追加请求& 请求, std::vector<稳定编码> 节点组) {
    排序去重(节点组);
    auto 读取 = 全局基础数据集.查询节点组完整结构(节点组);
    if (读取.状态 != 基础结构操作状态::已完成 || 读取.节点组.size() != 节点组.size())
        治理场景工程失败("scene composition snapshot unavailable");
    for (auto& 项 : 读取.节点组) {
        if (!项.快照) 治理场景工程失败("scene composition endpoint missing");
        请求.预期联合节点组.push_back(std::move(*项.快照));
    }
}

void 核验场景候选未被消费(const std::vector<基础联合节点快照>& 预期) {
    if (预期.empty()) 治理场景工程失败("candidate rollback has no complete snapshot");
    std::vector<稳定编码> 节点组;
    for (const auto& 项 : 预期) 节点组.push_back(项.结构.节点.编码);
    const auto 当前 = 全局基础数据集.查询节点组完整结构(节点组);
    if (当前.状态 != 基础结构操作状态::已完成 || 当前.节点组.size() != 预期.size())
        治理场景工程失败("candidate rollback snapshot unavailable");
    for (const auto& 旧 : 预期) {
        const auto it = std::find_if(当前.节点组.begin(), 当前.节点组.end(),
            [&](const auto& 项) { return 项.查询节点 == 旧.结构.节点.编码; });
        if (it == 当前.节点组.end() || !it->快照 || it->快照->结构.节点 != 旧.结构.节点
            || it->快照->结构.字段组 != 旧.结构.字段组
            || it->快照->入向字段组 != 旧.入向字段组
            || it->快照->入向外部关系组 != 旧.入向外部关系组
            || it->快照->出向外部关系组 != 旧.出向外部关系组)
            治理场景工程失败("candidate was changed or consumed; preserve it before any cleanup");
    }
}

[[noreturn]] void 报告场景范围成员读取工程异常() noexcept {
    try { throw; }
    catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取本树范围成员完整",
            L"场景范围完整读取发生工程异常；未形成完整候选。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取本树范围成员完整",
            L"场景范围完整读取发生未知工程异常；未形成完整候选。");
    }
}

基础联合节点查询结果 读取场景范围单节点(稳定编码 节点) {
    auto 读回 = 全局基础数据集.查询节点组完整结构({节点});
    if (读回.状态 == 基础结构操作状态::已完成
        && (读回.节点组.size() != 1 || 读回.节点组.front().查询节点 != 节点)) {
        throw std::logic_error("scene range L1 singleton result shape mismatch");
    }
    return 读回;
}

std::vector<基础外部关系> 场景层级关系组(
    const std::vector<基础外部关系>& 关系组) {
    std::vector<基础外部关系> 结果;
    for (const auto& 关系 : 关系组) {
        if (关系.类型 == 基础外部关系类型::父子
            && 关系.角色或顺序 == 场景组成子场景关系角色) {
            结果.push_back(关系);
        }
    }
    return 结果;
}

bool 场景范围快照一致(const 基础联合节点快照& 初读,
    const 基础联合节点快照& 末读) {
    return 初读.结构.节点 == 末读.结构.节点
        && 初读.结构.字段组 == 末读.结构.字段组
        && 场景层级关系组(初读.入向外部关系组)
            == 场景层级关系组(末读.入向外部关系组)
        && 场景层级关系组(初读.出向外部关系组)
            == 场景层级关系组(末读.出向外部关系组);
}

std::optional<long double> 面到参考点平方距离(
    const 场景三维边界候选面& 面,
    const 三维毫米坐标& 参考点) {
    if (面.面序号 == 0 || 面.顶点组.size() < 3) return std::nullopt;
    const auto& 原点 = 面.顶点组.front();
    std::array<long double, 3> 法向量{};
    bool 已找到法向量 = false;
    for (std::size_t i = 1; i + 1 < 面.顶点组.size(); ++i) {
        const std::array<long double, 3> 左{
            static_cast<long double>(面.顶点组[i].X) - 原点.X,
            static_cast<long double>(面.顶点组[i].Y) - 原点.Y,
            static_cast<long double>(面.顶点组[i].Z) - 原点.Z};
        for (std::size_t j = i + 1; j < 面.顶点组.size(); ++j) {
            const std::array<long double, 3> 右{
                static_cast<long double>(面.顶点组[j].X) - 原点.X,
                static_cast<long double>(面.顶点组[j].Y) - 原点.Y,
                static_cast<long double>(面.顶点组[j].Z) - 原点.Z};
            法向量 = {
                左[1] * 右[2] - 左[2] * 右[1],
                左[2] * 右[0] - 左[0] * 右[2],
                左[0] * 右[1] - 左[1] * 右[0]};
            const auto 模平方 = 法向量[0] * 法向量[0]
                + 法向量[1] * 法向量[1]
                + 法向量[2] * 法向量[2];
            if (模平方 > 0) {
                已找到法向量 = true;
                break;
            }
        }
        if (已找到法向量) break;
    }
    if (!已找到法向量) return std::nullopt;

    const auto 模平方 = 法向量[0] * 法向量[0]
        + 法向量[1] * 法向量[1]
        + 法向量[2] * 法向量[2];
    constexpr long double 共面相对误差 = 1e-12L;
    for (const auto& 顶点 : 面.顶点组) {
        const auto 点积 = 法向量[0]
                * (static_cast<long double>(顶点.X) - 原点.X)
            + 法向量[1]
                * (static_cast<long double>(顶点.Y) - 原点.Y)
            + 法向量[2]
                * (static_cast<long double>(顶点.Z) - 原点.Z);
        if (点积 * 点积 > 模平方 * 共面相对误差) return std::nullopt;
    }
    const auto 参考点积 = 法向量[0]
            * (static_cast<long double>(参考点.X) - 原点.X)
        + 法向量[1]
            * (static_cast<long double>(参考点.Y) - 原点.Y)
        + 法向量[2]
            * (static_cast<long double>(参考点.Z) - 原点.Z);
    return 参考点积 * 参考点积 / 模平方;
}

std::optional<long double> 线段到参考点平方距离(
    const 场景二维边界候选线段& 线段,
    const 二维毫米坐标& 参考点) {
    if (线段.线段序号 == 0 || 线段.起点 == 线段.终点) return std::nullopt;
    const auto X差 = static_cast<long double>(线段.终点.X) - 线段.起点.X;
    const auto Y差 = static_cast<long double>(线段.终点.Y) - 线段.起点.Y;
    const auto 长度平方 = X差 * X差 + Y差 * Y差;
    if (长度平方 <= 0) return std::nullopt;
    const auto 参考X = static_cast<long double>(参考点.X) - 线段.起点.X;
    const auto 参考Y = static_cast<long double>(参考点.Y) - 线段.起点.Y;
    const auto 比例 = (std::clamp)(
        (参考X * X差 + 参考Y * Y差) / 长度平方, 0.0L, 1.0L);
    const auto 最近X = static_cast<long double>(线段.起点.X) + 比例 * X差;
    const auto 最近Y = static_cast<long double>(线段.起点.Y) + 比例 * Y差;
    const auto 距离X = static_cast<long double>(参考点.X) - 最近X;
    const auto 距离Y = static_cast<long double>(参考点.Y) - 最近Y;
    return 距离X * 距离X + 距离Y * 距离Y;
}

struct 二维点小于 final {
    bool operator()(const 二维毫米坐标& 左, const 二维毫米坐标& 右) const {
        return 左.X < 右.X || (左.X == 右.X && 左.Y < 右.Y);
    }
};

struct 三维点小于 final {
    bool operator()(const 三维毫米坐标& 左, const 三维毫米坐标& 右) const {
        if (左.X != 右.X) return 左.X < 右.X;
        if (左.Y != 右.Y) return 左.Y < 右.Y;
        return 左.Z < 右.Z;
    }
};

struct 二维无向边 final {
    二维毫米坐标 一端;
    二维毫米坐标 另一端;
};

struct 二维无向边小于 final {
    bool operator()(const 二维无向边& 左, const 二维无向边& 右) const {
        二维点小于 比较;
        if (比较(左.一端, 右.一端)) return true;
        if (比较(右.一端, 左.一端)) return false;
        return 比较(左.另一端, 右.另一端);
    }
};

struct 三维无向边 final {
    三维毫米坐标 一端;
    三维毫米坐标 另一端;
};

struct 三维无向边小于 final {
    bool operator()(const 三维无向边& 左, const 三维无向边& 右) const {
        三维点小于 比较;
        if (比较(左.一端, 右.一端)) return true;
        if (比较(右.一端, 左.一端)) return false;
        return 比较(左.另一端, 右.另一端);
    }
};

二维无向边 形成无向边(二维毫米坐标 左, 二维毫米坐标 右) {
    return 二维点小于{}(右, 左)
        ? 二维无向边{右, 左} : 二维无向边{左, 右};
}

三维无向边 形成无向边(三维毫米坐标 左, 三维毫米坐标 右) {
    return 三维点小于{}(右, 左)
        ? 三维无向边{右, 左} : 三维无向边{左, 右};
}

std::optional<std::vector<场景二维边界闭合环>> 形成二维闭合环(
    const std::vector<场景二维边界线段>& 线段组) {
    if (线段组.size() < 3) return std::nullopt;
    std::map<二维毫米坐标, std::vector<std::size_t>, 二维点小于> 邻接;
    std::map<二维无向边, std::size_t, 二维无向边小于> 边计数;
    for (std::size_t i = 0; i < 线段组.size(); ++i) {
        const auto& 线段 = 线段组[i];
        if (线段.起点 == 线段.终点) return std::nullopt;
        邻接[线段.起点].push_back(i);
        邻接[线段.终点].push_back(i);
        if (++边计数[形成无向边(线段.起点, 线段.终点)] != 1) {
            return std::nullopt;
        }
    }
    for (const auto& [_, 相邻线段] : 邻接) {
        if (相邻线段.size() != 2) return std::nullopt;
    }

    std::vector<bool> 已访问(线段组.size(), false);
    std::vector<场景二维边界闭合环> 结果;
    for (std::size_t 起始线段 = 0; 起始线段 < 线段组.size(); ++起始线段) {
        if (已访问[起始线段]) continue;
        场景二维边界闭合环 环;
        auto 当前点 = 线段组[起始线段].起点;
        const auto 起点 = 当前点;
        auto 当前线段 = 起始线段;
        for (;;) {
            if (已访问[当前线段]) return std::nullopt;
            已访问[当前线段] = true;
            环.顶点组.push_back(当前点);
            环.来源边界存在组.push_back(线段组[当前线段].边界存在节点);
            const auto& 线段 = 线段组[当前线段];
            二维毫米坐标 下一点;
            if (线段.起点 == 当前点) 下一点 = 线段.终点;
            else if (线段.终点 == 当前点) 下一点 = 线段.起点;
            else return std::nullopt;
            if (下一点 == 起点) break;
            const auto 位置 = 邻接.find(下一点);
            if (位置 == 邻接.end()) {
                return std::nullopt;
            }
            const auto& 相邻 = 位置->second;
            const auto 下一线段 = 相邻[0] == 当前线段 ? 相邻[1] : 相邻[0];
            当前点 = 下一点;
            当前线段 = 下一线段;
        }
        if (环.顶点组.size() < 3) return std::nullopt;
        排序去重(环.来源边界存在组);
        结果.push_back(std::move(环));
    }
    return 结果;
}

std::optional<std::vector<场景三维边界线段>> 形成三维闭合边线(
    const std::vector<场景三维边界面>& 面组) {
    if (面组.size() < 4) return std::nullopt;
    std::map<三维无向边, std::size_t, 三维无向边小于> 边计数;
    for (const auto& 面 : 面组) {
        if (面.顶点组.size() < 3) return std::nullopt;
        for (std::size_t i = 0; i < 面.顶点组.size(); ++i) {
            const auto& 起点 = 面.顶点组[i];
            const auto& 终点 = 面.顶点组[(i + 1) % 面.顶点组.size()];
            if (起点 == 终点) return std::nullopt;
            ++边计数[形成无向边(起点, 终点)];
        }
    }
    std::vector<场景三维边界线段> 结果;
    结果.reserve(边计数.size());
    for (const auto& [边, 次数] : 边计数) {
        if (次数 != 2) return std::nullopt;
        结果.push_back({边.一端, 边.另一端});
    }
    return 结果;
}

bool 距离相同(long double 左, long double 右) {
    const auto 尺度 = (std::max)({1.0L, std::fabs(左), std::fabs(右)});
    return std::fabs(左 - 右) <= 尺度 * 1e-12L;
}

std::vector<基础外部关系> 查询父场景关系(稳定编码 场景节点) {
    std::vector<基础外部关系> 结果;
    for (const auto& 关系 : 全局基础数据集.查询目标关系(
        场景节点, 基础外部关系类型::父子)) {
        if (关系.角色或顺序 == 场景组成子场景关系角色) {
            结果.push_back(关系);
        }
    }
    return 结果;
}

std::vector<基础外部关系> 查询子场景关系(稳定编码 场景节点) {
    std::vector<基础外部关系> 结果;
    for (const auto& 关系 : 全局基础数据集.查询源关系(
        场景节点, 基础外部关系类型::父子)) {
        if (关系.角色或顺序 == 场景组成子场景关系角色) {
            结果.push_back(关系);
        }
    }
    return 结果;
}

新场景树用途 读取根用途(稳定编码 根) {
    const auto 字段 = 全局基础数据集.查询字段(根, 根用途字段);
    if (字段.empty()) return 新场景树用途::普通;
    if (字段.size() != 1) 治理场景工程失败("duplicate scene root purpose");
    const auto* 值 = std::get_if<基础值>(&字段.front().内容);
    const auto* 数值 = 值 ? std::get_if<std::int64_t>(&值->材料) : nullptr;
    if (!数值 || (*数值 != 1 && *数值 != 2)) 治理场景工程失败("invalid scene root purpose");
    return static_cast<新场景树用途>(*数值);
}

// 只解析正式场景组织，不依赖当前视图的根；供跨世界拒绝分类使用。
std::optional<稳定编码> 读取组织根(稳定编码 节点) {
    const auto 标记 = 全局基础数据集.查询字段(节点, 场景身份字段);
    if (标记.empty()) return std::nullopt;
    std::set<稳定编码> 已访问;
    auto 当前 = 节点;
    for (;;) {
        if (!已访问.insert(当前).second) 治理场景工程失败("scene parent cycle");
        if (读取唯一节点字段(当前, 场景身份字段) != 场景节点类型)
            治理场景工程失败("invalid scene identity on root chain");
        const auto 父 = 查询父场景关系(当前);
        if (父.empty()) return 当前;
        if (父.size() != 1 || !全局基础数据集.查询字段(当前, 根用途字段).empty())
            治理场景工程失败("invalid scene root or parent cardinality");
        当前 = 父.front().源节点;
    }
}

struct 治理引用记录 final {
    稳定编码 节点, 场景, 参与节点;
    新治理参与者种类 种类;
    std::optional<新任务虚拟存在引用> 任务;
    std::optional<稳定编码> 来源场景;
    std::optional<新方法虚拟存在引用> 方法;
    friend bool operator==(const 治理引用记录&, const 治理引用记录&) = default;
};

治理引用记录 解析治理引用(const 基础节点结构& 结构) {
    const auto 取字段 = [&](稳定编码 键) -> const 基础字段关系* {
        const 基础字段关系* 结果 = nullptr;
        for (const auto& 字段 : 结构.字段组) if (字段.字段节点 == 键) {
            if (结果) 治理场景工程失败("duplicate governance reference field");
            结果 = &字段;
        }
        return 结果;
    };
    const auto 取引用 = [&](稳定编码 键) {
        const auto* 字段 = 取字段(键);
        const auto* 值 = 字段 ? std::get_if<稳定编码>(&字段->内容) : nullptr;
        if (!值 || !节点仍存在(*值)) 治理场景工程失败("missing governance reference endpoint");
        return *值;
    };
    if (取引用(治理引用类型字段) != 治理引用类型)
        治理场景工程失败("invalid governance reference type");
    治理引用记录 结果{结构.节点.编码, 取引用(所属治理场景字段),
        取引用(治理参与节点字段), 新治理参与者种类::任务虚拟存在, {}, {}};
    const auto* 种类字段 = 取字段(治理引用种类字段);
    const auto* 值 = 种类字段 ? std::get_if<基础值>(&种类字段->内容) : nullptr;
    const auto* 种类 = 值 ? std::get_if<std::int64_t>(&值->材料) : nullptr;
    if (!种类 || (*种类 != 1 && *种类 != 2 && *种类 != 3)) 治理场景工程失败("invalid governance participant kind");
    结果.种类 = static_cast<新治理参与者种类>(*种类);
    if (结果.种类 == 新治理参与者种类::任务虚拟存在) {
        if (结构.字段组.size() != 7 || 取字段(治理现实来源场景字段)
            || 取字段(治理方法字段) || 取字段(治理方法虚拟存在字段) || 取字段(治理方法启用特征字段))
            治理场景工程失败("mixed task and real participant reference");
        结果.任务 = 新任务虚拟存在引用{取引用(治理任务字段),
            取引用(治理虚拟存在字段), 取引用(治理状态特征字段)};
        if (结果.任务->虚拟存在节点 != 结果.参与节点)
            治理场景工程失败("governance task participant identity mismatch");
    } else if (结果.种类 == 新治理参与者种类::方法虚拟存在) {
        if (结构.字段组.size() != 7 || 取字段(治理现实来源场景字段)
            || 取字段(治理任务字段) || 取字段(治理虚拟存在字段) || 取字段(治理状态特征字段))
            治理场景工程失败("mixed method participant reference");
        结果.方法 = 新方法虚拟存在引用{取引用(治理方法字段),
            取引用(治理方法虚拟存在字段), 取引用(治理方法启用特征字段)};
        if (结果.方法->虚拟存在节点 != 结果.参与节点)
            治理场景工程失败("governance method participant identity mismatch");
    } else {
        if (结构.字段组.size() != 5 || 取字段(治理任务字段)
            || 取字段(治理虚拟存在字段) || 取字段(治理状态特征字段)
            || 取字段(治理方法字段) || 取字段(治理方法虚拟存在字段) || 取字段(治理方法启用特征字段))
            治理场景工程失败("mixed real and task participant reference");
        结果.来源场景 = 取引用(治理现实来源场景字段);
    }
    const auto 根 = 读取组织根(结果.场景);
    if (!根 || 读取根用途(*根) != 新场景树用途::内部治理)
        治理场景工程失败("governance reference outside governance tree");
    return 结果;
}

std::vector<治理引用记录> 读取治理引用组(稳定编码 场景) {
    const auto 读回 = 全局基础数据集.查询字段引用节点结构(场景, 所属治理场景字段);
    if (读回.状态 != 基础结构操作状态::已完成)
        治理场景工程失败("governance reference collection read failed");
    std::vector<治理引用记录> 结果;
    std::set<稳定编码> 已有参与者;
    const auto 所属任务 = 全局基础数据集.查询字段(场景, 治理所属任务字段);
    const auto 所属虚拟 = 全局基础数据集.查询字段(场景, 治理所属虚拟存在字段);
    const auto 所属特征 = 全局基础数据集.查询字段(场景, 治理所属状态特征字段);
    const auto 所属方法 = 全局基础数据集.查询字段(场景, 治理所属方法字段);
    const auto 方法虚拟 = 全局基础数据集.查询字段(场景, 治理所属方法虚拟存在字段);
    const auto 方法特征 = 全局基础数据集.查询字段(场景, 治理所属方法启用特征字段);
    const bool 有方法归属 = !所属方法.empty() || !方法虚拟.empty() || !方法特征.empty();
    if (!所属任务.empty() || !所属虚拟.empty() || !所属特征.empty()) {
        if (有方法归属) 治理场景工程失败("scene has mixed task and method ownership");
        const auto 任务 = 读取唯一节点字段(场景, 治理所属任务字段);
        const auto 虚拟 = 读取唯一节点字段(场景, 治理所属虚拟存在字段);
        const auto 特征 = 读取唯一节点字段(场景, 治理所属状态特征字段);
        const auto 根 = 读取组织根(场景);
        if (!任务 || !虚拟 || !特征 || !节点仍存在(*任务) || !节点仍存在(*虚拟)
            || !节点仍存在(*特征) || !根 || *根 == 场景
            || 读取根用途(*根) != 新场景树用途::内部治理)
            治理场景工程失败("task scene ownership fields inconsistent");
        结果.push_back({{}, 场景, *虚拟, 新治理参与者种类::任务虚拟存在,
            新任务虚拟存在引用{*任务, *虚拟, *特征}, {}});
        已有参与者.insert(*虚拟);
    }
    if (有方法归属) {
        const auto 方法 = 读取唯一节点字段(场景, 治理所属方法字段);
        const auto 虚拟 = 读取唯一节点字段(场景, 治理所属方法虚拟存在字段);
        const auto 特征 = 读取唯一节点字段(场景, 治理所属方法启用特征字段);
        const auto 根 = 读取组织根(场景);
        const auto 父 = 查询父场景关系(场景);
        if (!方法 || !虚拟 || !特征 || !节点仍存在(*方法) || !节点仍存在(*虚拟)
            || !节点仍存在(*特征) || !根 || *根 == 场景 || 父.size() != 1
            || 父.front().源节点 != *根 || 读取根用途(*根) != 新场景树用途::内部治理
            || 全局基础数据集.查询目标字段(*方法, 治理所属方法字段).size() != 1)
            治理场景工程失败("method scene ownership fields inconsistent");
        结果.push_back({{}, 场景, *虚拟, 新治理参与者种类::方法虚拟存在,
            {}, {}, 新方法虚拟存在引用{*方法, *虚拟, *特征}});
        已有参与者.insert(*虚拟);
    }
    for (const auto& 结构 : 读回.来源节点组) {
        auto 项 = 解析治理引用(结构);
        if (项.场景 != 场景 || !已有参与者.insert(项.参与节点).second)
            治理场景工程失败("ambiguous governance participant");
        结果.push_back(std::move(项));
    }
    return 结果;
}

void 发布治理引用(const 治理引用记录& 记录) {
    if (static_cast<int>(记录.任务.has_value()) + static_cast<int>(记录.来源场景.has_value())
        + static_cast<int>(记录.方法.has_value()) != 1)
        治理场景工程失败("governance reference branch is not unique");
    基础组内新节点 节点;
    节点.字段组 = {{治理引用类型字段, 治理引用类型}, {所属治理场景字段, 记录.场景},
        {治理参与节点字段, 记录.参与节点},
        {治理引用种类字段, 基础值{static_cast<std::int64_t>(记录.种类)}}};
    if (记录.任务) {
        节点.字段组.push_back({治理任务字段, 记录.任务->任务节点});
        节点.字段组.push_back({治理虚拟存在字段, 记录.任务->虚拟存在节点});
        节点.字段组.push_back({治理状态特征字段, 记录.任务->状态特征节点});
    } else if (记录.方法) {
        节点.字段组.push_back({治理方法字段, 记录.方法->方法节点});
        节点.字段组.push_back({治理方法虚拟存在字段, 记录.方法->虚拟存在节点});
        节点.字段组.push_back({治理方法启用特征字段, 记录.方法->启用特征节点});
    } else 节点.字段组.push_back({治理现实来源场景字段, *记录.来源场景});
    const auto 结果 = 全局基础数据集.原子建立节点组({节点});
    if (结果.状态 != 基础结构操作状态::已完成 || 结果.节点组.size() != 1)
        治理场景工程失败("atomic governance reference publication failed");
    const auto 读回 = 全局基础数据集.查询完整节点结构(结果.节点组.front());
    if (读回.状态 != 基础结构操作状态::已完成 || !读回.结构)
        治理场景工程失败("governance reference publication readback failed");
    const auto 已有 = 解析治理引用(*读回.结构);
    if (已有.场景 != 记录.场景 || 已有.参与节点 != 记录.参与节点
        || 已有.种类 != 记录.种类 || 已有.任务 != 记录.任务 || 已有.来源场景 != 记录.来源场景
        || 已有.方法 != 记录.方法)
        治理场景工程失败("governance reference publication mismatch");
}

bool 子场景向下可达(稳定编码 起点, 稳定编码 目标) {
    std::vector<稳定编码> 待访问{起点};
    std::set<std::uint64_t> 已访问;
    while (!待访问.empty()) {
        const auto 当前 = 待访问.back();
        待访问.pop_back();
        if (当前 == 目标) return true;
        if (!已访问.insert(当前.值).second) continue;
        for (const auto& 关系 : 查询子场景关系(当前)) {
            待访问.push_back(关系.目标节点);
        }
    }
    return false;
}

constexpr long double 朝向误差上限 = 0.001L;

long double 朝向行点积(
    const 三维朝向矩阵& 矩阵,
    std::size_t 左行,
    std::size_t 右行) {
    long double 结果 = 0;
    for (std::size_t 列 = 0; 列 < 3; ++列) {
        结果 += static_cast<long double>(矩阵.分量[左行 * 3 + 列])
            * static_cast<long double>(矩阵.分量[右行 * 3 + 列]);
    }
    return 结果;
}

bool 朝向矩阵有效(const 三维朝向矩阵& 矩阵) {
    for (const auto 分量 : 矩阵.分量) {
        if (!std::isfinite(分量)) return false;
    }
    for (std::size_t 行 = 0; 行 < 3; ++行) {
        if (std::fabs(朝向行点积(矩阵, 行, 行) - 1.0L)
            > 朝向误差上限) {
            return false;
        }
        for (std::size_t 其它行 = 行 + 1; 其它行 < 3; ++其它行) {
            if (std::fabs(朝向行点积(矩阵, 行, 其它行))
                > 朝向误差上限) {
                return false;
            }
        }
    }
    const auto& 值 = 矩阵.分量;
    const long double 行列式 =
        static_cast<long double>(值[0])
            * (static_cast<long double>(值[4]) * 值[8]
                - static_cast<long double>(值[5]) * 值[7])
        - static_cast<long double>(值[1])
            * (static_cast<long double>(值[3]) * 值[8]
                - static_cast<long double>(值[5]) * 值[6])
        + static_cast<long double>(值[2])
            * (static_cast<long double>(值[3]) * 值[7]
                - static_cast<long double>(值[4]) * 值[6]);
    return std::fabs(行列式 - 1.0L) <= 朝向误差上限;
}

std::optional<std::int64_t> 舍入毫米(long double 数值) {
    if (!std::isfinite(数值)) return std::nullopt;
    constexpr auto 最小 = static_cast<long double>(
        std::numeric_limits<std::int64_t>::min());
    constexpr auto 最大 = static_cast<long double>(
        std::numeric_limits<std::int64_t>::max());
    if (数值 < 最小 || 数值 > 最大) return std::nullopt;
    return static_cast<std::int64_t>(std::llround(数值));
}

std::optional<三维毫米坐标> 计算相对坐标(
    const 三维毫米坐标& 自我坐标,
    const 三维朝向矩阵& 自我朝向,
    const 三维毫米坐标& 存在坐标) {
    const std::array<long double, 3> 差值{
        static_cast<long double>(存在坐标.X) - 自我坐标.X,
        static_cast<long double>(存在坐标.Y) - 自我坐标.Y,
        static_cast<long double>(存在坐标.Z) - 自我坐标.Z};
    std::array<std::optional<std::int64_t>, 3> 分量;
    // 朝向矩阵把自我坐标旋转到场景坐标；转置矩阵执行逆旋转。
    for (std::size_t 自我轴 = 0; 自我轴 < 3; ++自我轴) {
        long double 数值 = 0;
        for (std::size_t 场景轴 = 0; 场景轴 < 3; ++场景轴) {
            数值 += static_cast<long double>(
                自我朝向.分量[场景轴 * 3 + 自我轴]) * 差值[场景轴];
        }
        分量[自我轴] = 舍入毫米(数值);
        if (!分量[自我轴]) return std::nullopt;
    }
    return 三维毫米坐标{*分量[0], *分量[1], *分量[2]};
}

场景相对坐标刷新状态 核验自我姿态(
    稳定编码 场景节点,
    const 自我场景姿态& 姿态,
    std::uint64_t 当前时刻) {
    if (!有效(姿态.自我节点) || 姿态.场景节点 != 场景节点
        || !姿态.定位坐标) {
        return 场景相对坐标刷新状态::需要自我定位坐标;
    }
    if (!姿态.朝向矩阵) {
        return 场景相对坐标刷新状态::需要自我朝向;
    }
    if (!朝向矩阵有效(*姿态.朝向矩阵)) {
        return 场景相对坐标刷新状态::朝向矩阵不合法;
    }
    if (姿态.定位序号 == 0 || 姿态.姿态序号 == 0
        || 姿态.边界定义序号 == 0
        || 姿态.有效截止时刻 < 姿态.形成时刻
        || 当前时刻 > 姿态.有效截止时刻) {
        return 场景相对坐标刷新状态::自我姿态已失效;
    }
    return 场景相对坐标刷新状态::已完成;
}

enum class 相对坐标项形成状态 : std::uint8_t {
    已完成,
    需要定位坐标,
    坐标超出范围
};

struct 相对坐标项形成结果 final {
    相对坐标项形成状态 状态 = 相对坐标项形成状态::需要定位坐标;
    std::optional<场景存在相对坐标> 坐标项;
};

相对坐标项形成结果 形成相对坐标项(
    稳定编码 存在节点,
    const 场景定位坐标读回& 定位,
    const 自我场景姿态& 自我姿态,
    std::uint64_t 当前时刻) {
    if (定位.存在节点 != 存在节点 || 定位.定位序号 == 0
        || 定位.有效截止时刻 < 定位.形成时刻
        || 当前时刻 > 定位.有效截止时刻) {
        return {};
    }
    const auto 相对坐标 = 计算相对坐标(
        *自我姿态.定位坐标, *自我姿态.朝向矩阵, 定位.定位坐标);
    if (!相对坐标) {
        return {相对坐标项形成状态::坐标超出范围, std::nullopt};
    }
    const auto 形成时刻 = std::max(
        定位.形成时刻, 自我姿态.形成时刻);
    const auto 有效截止时刻 = std::min(
        定位.有效截止时刻, 自我姿态.有效截止时刻);
    if (有效截止时刻 < 形成时刻) return {};
    return {
        相对坐标项形成状态::已完成,
        场景存在相对坐标{
            存在节点,
            *相对坐标,
            定位.定位序号,
            自我姿态.姿态序号,
            自我姿态.边界定义序号,
            形成时刻,
            有效截止时刻}};
}

场景定位坐标读回 形成自我定位读回(
    const 自我场景姿态& 自我姿态) {
    return {
        自我姿态.自我节点,
        *自我姿态.定位坐标,
        自我姿态.定位序号,
        自我姿态.形成时刻,
        自我姿态.有效截止时刻};
}

新场景操作状态 映射存在失败(新存在操作状态 状态) noexcept {
    switch (状态) {
    case 新存在操作状态::前提已变化: return 新场景操作状态::存在前提已变化;
    case 新存在操作状态::仍被存在集合引用: return 新场景操作状态::存在仍被存在集合引用;
    case 新存在操作状态::清理前提已变化: return 新场景操作状态::存在清理前提已变化;
    case 新存在操作状态::特征联合更新占用: return 新场景操作状态::存在特征联合更新占用;
    case 新存在操作状态::特征仍被外部引用: return 新场景操作状态::存在特征仍被外部引用;
    case 新存在操作状态::已完成:
        return 新场景操作状态::已完成;
    case 新存在操作状态::无变化:
        return 新场景操作状态::无变化;
    case 新存在操作状态::仍有子存在:
        return 新场景操作状态::存在仍有子存在;
    case 新存在操作状态::仍被状态引用:
        return 新场景操作状态::存在仍被状态引用;
    case 新存在操作状态::资源失败:
        return 新场景操作状态::资源失败;
    default:
        return 新场景操作状态::存在建立失败;
    }
}

} // namespace

新_场景类::新_场景类(
    稳定编码& 场景树根节点,
    新_存在类& 存在服务,
    新_状态类& 状态服务,
    新_动态类& 动态服务, 新场景树用途 用途) noexcept
    : 场景树根节点_(场景树根节点),
      用途_(用途),
      存在服务_(存在服务),
      状态服务_(状态服务),
      动态服务_(动态服务) {}

新场景状态参与绑定 新_场景类::取得场景状态参与绑定(稳定编码 场景) {
    std::lock_guard 锁(新场景互斥);
    if (!是场景节点(场景)) throw 基础节点组追加状态::节点不存在;
    const auto 读取 = 全局基础数据集.查询节点组完整结构({场景});
    if (读取.状态 == 基础结构操作状态::资源失败) throw 基础节点组追加状态::资源失败;
    if (读取.状态 == 基础结构操作状态::节点不存在
        || (读取.状态 == 基础结构操作状态::已完成 && 读取.节点组.size() == 1 && !读取.节点组.front().快照))
        throw 基础节点组追加状态::节点不存在;
    if (读取.状态 != 基础结构操作状态::已完成 || 读取.节点组.size() != 1)
        throw std::logic_error("scene state host read failed");
    新场景状态参与绑定 绑定;
    绑定.owner_ = this; 绑定.场景_ = 场景;
    绑定.状态列表键_ = 状态列表字段; 绑定.动态列表键_ = 动态列表字段;
    绑定.本轮宿主_ = *读取.节点组.front().快照;
    return 绑定;
}

基础节点组追加状态 新_场景类::封存指代关系状态组挂接(
    const 新场景状态参与绑定& 绑定, 新指代关系初建准备& 准备) const {
    using A = 基础节点组追加状态;
    if (绑定.owner_ != this || !准备.owner_ || !准备.状态已准备_
        || 准备.业务片段_ || 准备.提交已尝试_) return A::入口拒绝;
    try {
        auto 请求 = 准备.请求_;
        if (!准备.状态槽组_.empty()) {
            请求.预期联合节点组.push_back(绑定.本轮宿主_);
            for (const auto 槽 : 准备.状态槽组_)
                请求.追加字段组.push_back({绑定.场景_, 绑定.状态列表键_, 槽});
        }
        auto 封存 = 全局基础数据集.封存原子追加片段(请求);
        if (封存.状态 == A::已完成 && !封存.片段) return A::内部不一致;
        if (封存.状态 == A::已完成) 准备.业务片段_ = std::move(封存.片段);
        return 封存.状态;
    } catch (const std::bad_alloc&) {
        return A::资源失败;
    } catch (const std::length_error&) {
        return A::资源失败;
    }
}

void 新_场景类::合并服务权限状态挂接(const 新场景状态参与绑定& 绑定,
    基础节点组追加请求& 请求, 基础组内节点引用 状态, bool 同服务场景) const {
    if (绑定.owner_ != this || 状态.索引 >= 请求.新节点组.size())
        throw std::logic_error("service permission state binding mismatch");
    if (!同服务场景) 请求.预期联合节点组.push_back(绑定.本轮宿主_);
    请求.追加字段组.push_back({绑定.场景_, 绑定.状态列表键_, 状态});
}

新场景状态封存结果 新_场景类::封存场景状态挂接(
    const 新场景状态参与绑定& 绑定, 新特征状态参与材料 参与) const {
    // 纯构造：F准备资格仍有效，禁止进入场景/状态getter及其运行锁。
    if (绑定.owner_ != this)
        throw std::logic_error("state scene binding belongs to a different owner");
    新场景状态封存结果 结果;
    结果.状态槽 = 参与.状态槽_;
    参与.请求_.预期联合节点组.push_back(绑定.本轮宿主_);
    参与.请求_.追加字段组.push_back({绑定.场景_, 绑定.状态列表键_,
        基础组内节点引用{参与.状态槽_}});
    结果.封存 = 全局基础数据集.封存原子追加片段(参与.请求_);
    return 结果;
}

新词条场景记录读取结果 新_场景类::读取词条场景记录(
    const 新场景状态参与绑定& 绑定) const {
    if (绑定.owner_ != this)
        throw std::logic_error("word record scene binding belongs to a different owner");
    using S = 新词条场景记录读取状态;
    try {
        const auto 读取 = 全局基础数据集.查询完整节点结构(绑定.场景_);
        if (读取.状态 == 基础结构操作状态::节点不存在) return {S::场景不存在};
        if (读取.状态 == 基础结构操作状态::资源失败) return {S::资源失败};
        if (读取.状态 != 基础结构操作状态::已完成 || !读取.结构)
            throw std::logic_error("word record scene structure read failed");
        新词条场景记录读取结果 结果{S::已读取, 绑定.场景_};
        for (const auto& 字段 : 读取.结构->字段组) {
            if (字段.字段节点 == 绑定.状态列表键_)
                结果.状态节点组.push_back(std::get<稳定编码>(字段.内容));
            else if (字段.字段节点 == 绑定.动态列表键_)
                结果.动态节点组.push_back(std::get<稳定编码>(字段.内容));
        }
        std::sort(结果.状态节点组.begin(), 结果.状态节点组.end());
        std::sort(结果.动态节点组.begin(), 结果.动态节点组.end());
        return 结果;
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
}

bool 新_场景类::初始化() noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (用途_ != 新场景树用途::普通 && 用途_ != 新场景树用途::内部治理)
            治理场景工程失败("invalid configured scene purpose");
        if (!存在服务_.初始化() || !状态服务_.初始化()
            || !动态服务_.初始化()) return false;
        if (结构已初始化()) return 结构仍存在();
        return 结构键内部::绑定字段键(全局基础数据集, 场景自键组);
    } catch (...) {
        报告治理场景工程异常();
    }
}

std::optional<稳定编码> 新_场景类::获取根场景() const noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        return 有效(场景树根节点_) && 是场景节点(场景树根节点_)
            ? std::optional<稳定编码>{场景树根节点_}
            : std::nullopt;
    } catch (...) {
        return std::nullopt;
    }
}

新场景建立结果 新_场景类::建立根场景() noexcept {
    新场景建立结果 结果;
    try {
        std::lock_guard 锁(新场景互斥);
        if (!结构仍存在()) return 结果;
        if (有效(场景树根节点_)) {
            const auto 信息 = 获取场景(场景树根节点_);
            if (!信息 || 信息->父场景节点 || !有效(信息->专属存在概念节点)
                || 全局基础数据集.查询字段(场景树根节点_, 根用途字段).size() != 1
                || 读取根用途(场景树根节点_) != 用途_) {
                结果.状态 = 新场景操作状态::结构不一致;
                return 结果;
            }
            结果.状态 = 新场景操作状态::无变化;
            结果.场景节点 = 信息->节点;
            结果.专属存在概念节点 = 信息->专属存在概念节点;
            return 结果;
        }

        // 根的存在化和世界挂接之间若曾中断，不能从空的进程变量推定另建。
        // 无所属世界的根既不能任意认领，也不能由后续世界掩盖。
        if (有效(全局根场景节点)) {
            const auto 登记 = 新_全局根类::完整读回();
            const auto 场景组 = 全局基础数据集.查询字段引用节点结构(场景节点类型, 场景身份字段);
            if (登记.状态 == 全局根操作状态::资源失败 || 场景组.状态 == 基础结构操作状态::资源失败)
                return {新场景操作状态::资源失败};
            if (登记.状态 != 全局根操作状态::已完成 || 场景组.状态 != 基础结构操作状态::已完成
                || 场景组.引用字段组.size() != 场景组.来源节点组.size()) return {新场景操作状态::结构不一致};
            for (const auto& 项 : 场景组.来源节点组) {
                const auto 码 = 项.节点.编码;
                if (std::ranges::none_of(项.字段组, [](const auto& 字段) { return 字段.字段节点 == 根用途字段; }))
                    continue;
                if (std::ranges::none_of(登记.挂接组, [&](const auto& 关系) { return 关系.世界根节点 == 码; }))
                    return {新场景操作状态::结构不一致};
            }
        }
        基础节点组追加请求 请求;
        请求.新节点组.push_back({{{场景身份字段, 场景节点类型},
            {根用途字段, 基础值{static_cast<std::int64_t>(用途_)}}}});
        const auto 建 = 全局基础数据集.原子追加节点组(请求);
        if (建.状态 != 基础节点组追加状态::已完成)
            return {建.状态 == 基础节点组追加状态::资源失败
                ? 新场景操作状态::资源失败 : 新场景操作状态::结构不一致};
        if (建.新节点组.size() != 1 || 建.新节点初始字段关系组.size() != 1
            || 建.新节点初始字段关系组.front().size() != 2)
            治理场景工程失败("scene root publication receipt mismatch");
        const auto 节点 = 建.新节点组.front();
        const auto 存在结果 = 存在服务_.初始化存在节点(
            节点, 新存在建立请求{}, true, std::nullopt);
        if (存在结果.状态 != 新存在操作状态::已完成
            || !存在结果.专属存在概念节点) {
            if (全局基础数据集.原子删除节点结构({节点}, 建.新节点初始字段关系组.front(), {})
                != 基础结构操作状态::已完成) 治理场景工程失败("scene root cleanup failed");
            结果.状态 = 映射存在失败(存在结果.状态);
            return 结果;
        }
        场景树根节点_ = 节点;
        结果.状态 = 新场景操作状态::已完成;
        结果.场景节点 = 节点;
        结果.专属存在概念节点 = 存在结果.专属存在概念节点;
        return 结果;
    } catch (...) {
        报告治理场景工程异常();
    }
}

新场景建立结果 新_场景类::建立场景(
    稳定编码 父场景节点) noexcept {
    新场景建立结果 结果;
    try {
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(父场景节点)) {
            结果.状态 = 新场景操作状态::父场景不合法;
            return 结果;
        }
        const auto 节点 = 全局基础数据集.新建节点();
        if (!有效(节点)) {
            结果.状态 = 新场景操作状态::资源失败;
            return 结果;
        }
        const auto 场景字段 = 全局基础数据集.添加字段节点(
            节点, 场景身份字段, 场景节点类型);
        const auto 父子关系 = 有效(场景字段)
            ? 全局基础数据集.添加关系(
                父场景节点, 节点, 基础外部关系类型::父子,
                场景组成子场景关系角色)
            : 稳定编码{};
        if (!有效(父子关系)) {
            if (有效(场景字段)) (void)全局基础数据集.删除字段(场景字段);
            (void)全局基础数据集.删除节点(节点);
            结果.状态 = 新场景操作状态::资源失败;
            return 结果;
        }
        const auto 存在结果 = 存在服务_.初始化存在节点(
            节点, 新存在建立请求{}, true, std::nullopt);
        if (存在结果.状态 != 新存在操作状态::已完成
            || !存在结果.专属存在概念节点) {
            (void)全局基础数据集.删除关系(父子关系);
            (void)全局基础数据集.删除字段(场景字段);
            (void)全局基础数据集.删除节点(节点);
            结果.状态 = 映射存在失败(存在结果.状态);
            return 结果;
        }
        结果.状态 = 新场景操作状态::已完成;
        结果.场景节点 = 节点;
        结果.专属存在概念节点 = 存在结果.专属存在概念节点;
        return 结果;
    } catch (...) {
        结果.状态 = 新场景操作状态::资源失败;
        return 结果;
    }
}

新来源子场景结果 新_场景类::读取来源子场景(
    稳定编码 父场景, 稳定编码 来源) const noexcept {
    using S = 新来源子场景状态;
    try {
        std::lock_guard 锁(新场景互斥);
        if (!有效(来源) || !结构仍存在() || !是场景节点(父场景)
            || 读取组织根(父场景) != std::optional{场景树根节点_}) return {};
        std::map<稳定编码, 基础联合节点快照> 预期;
        bool 变化 = false, 资源失败 = false;
        const auto 取快照 = [&](稳定编码 节点) -> std::optional<基础联合节点快照> {
            const auto 批 = 全局基础数据集.查询节点组完整结构({节点});
            if (批.状态 == 基础结构操作状态::资源失败) { 资源失败 = true; return {}; }
            if (批.状态 == 基础结构操作状态::节点不存在) { 变化 = true; return {}; }
            if (批.状态 != 基础结构操作状态::已完成 || 批.节点组.size() != 1)
                治理场景工程失败("source scene snapshot read failed");
            if (!批.节点组[0].快照) { 变化 = true; return {}; }
            const auto& 新 = *批.节点组[0].快照;
            预期.insert_or_assign(节点, 新);
            return 新;
        };
        if (!取快照(来源)) return {资源失败 ? S::资源失败 : S::前提已变化, {}, {}};
        // 祖先保护保证本次正式组织根；不展开无关子场景。
        auto 沿链 = 父场景;
        std::set<稳定编码> 祖先;
        for (;;) {
            if (!祖先.insert(沿链).second) 治理场景工程失败("source scene ancestry cycle");
            if (!取快照(沿链)) break;
            if (沿链 == 场景树根节点_) break;
            const auto 父 = 查询父场景关系(沿链);
            if (父.size() != 1) 治理场景工程失败("source scene ancestry missing");
            沿链 = 父[0].源节点;
        }
        std::optional<新来源子场景信息> 命中;
        const auto 候选 = 全局基础数据集.查询目标字段(来源, 来源子场景来源字段);
        for (const auto& 字段 : 候选) {
            const auto 场景 = 获取场景(字段.所属节点);
            const auto 来源值 = 全局基础数据集.查询字段(字段.所属节点, 来源子场景来源字段);
            if (!场景 || !场景->父场景节点 || 来源值.size() != 1
                || 来源值[0] != 字段 || 字段.内容 != 基础字段内容{来源})
                治理场景工程失败("source scene registration corrupt");
            if (!取快照(场景->节点) || !取快照(场景->专属存在概念节点)) break;
            if (读取组织根(场景->节点) != std::optional{场景树根节点_}
                || *场景->父场景节点 != 父场景) continue;
            if (命中) 治理场景工程失败("source scene key duplicated");
            命中 = 新来源子场景信息{父场景, 场景->节点, 来源};
        }
        if (资源失败) return {S::资源失败, {}, {}};
        if (变化) return {S::前提已变化, {}, {}};
        新来源子场景结果 结果{命中 ? S::已存在 : S::未建立, 命中, {}};
        // 未建立仍携内部真实否定读集，不能据资源失败猜未建立。
        for (auto& [_, 快照] : 预期) 结果.完整保护.push_back(std::move(快照));
        return 结果;
    } catch (const std::bad_alloc&) { return {S::资源失败, {}, {}}; }
    catch (const std::length_error&) { return {S::资源失败, {}, {}}; }
    catch (...) { 报告治理场景工程异常(); }
}

新接收语言解释场景结果 新_场景类::读取接收语言解释场景(
    const 新来源子场景结果& 来源) const {
    using S = 新来源子场景状态;
    if (来源.状态 != S::已存在) return {来源.状态, {}};
    if (!来源.信息 || 用途_ != 新场景树用途::普通)
        治理场景工程失败("language interpretation source scene is invalid");

    const auto 场景 = 来源.信息->场景节点;
    const auto 快照 = std::find_if(来源.完整保护.begin(), 来源.完整保护.end(),
        [场景](const auto& 项) { return 项.结构.节点.编码 == 场景; });
    if (快照 == 来源.完整保护.end())
        治理场景工程失败("language interpretation source scene snapshot is missing");

    新接收语言解释场景绑定 绑定;
    绑定.场景_ = 场景;
    绑定.预期_.节点组 = {{场景}, {来源子场景来源字段}, {接收语言解释成员字段}};
    基础只读字段集合预期 来源预期{场景, 来源子场景来源字段, {}, {}};
    基础只读字段集合预期 成员预期{场景, 接收语言解释成员字段, {}, {}};
    绑定.指代成员预期_ = {场景, 接收指代实例成员字段, {}, {}};
    for (const auto& 字段 : 快照->结构.字段组) {
        if (字段.字段节点 == 来源子场景来源字段) 来源预期.字段组.push_back(字段);
        if (字段.字段节点 == 接收语言解释成员字段) 成员预期.字段组.push_back(字段);
        if (字段.字段节点 == 接收指代实例成员字段) {
            const auto* 实例 = std::get_if<稳定编码>(&字段.内容);
            if (!实例 || !有效(*实例)) 治理场景工程失败("received reference member is invalid");
            绑定.指代实例组_.push_back(*实例);
            绑定.指代成员预期_.字段组.push_back(字段);
        }
    }
    if (来源预期.字段组.size() != 1 || 来源预期.字段组.front().内容 != 基础字段内容{来源.信息->来源节点}
        || 成员预期.字段组.size() > 1)
        治理场景工程失败("language interpretation scene binding is inconsistent");
    if (!成员预期.字段组.empty()) {
        const auto* 记录 = std::get_if<稳定编码>(&成员预期.字段组.front().内容);
        if (!记录 || !有效(*记录)) 治理场景工程失败("language interpretation member is invalid");
        绑定.记录_ = *记录;
    }
    绑定.预期_.字段集合组.push_back(std::move(来源预期));
    绑定.预期_.字段集合组.push_back(std::move(成员预期));
    return {S::已存在, std::move(绑定)};
}

bool 新_场景类::合并接收指代实例挂接(const 新接收语言解释场景绑定& 绑定,
    基础节点组追加请求& 请求, 基础组内节点引用 实例) const {
    if (!有效(绑定.场景_) || 实例.索引 >= 请求.新节点组.size())
        return false;
    if (!绑定.记录_ && !std::ranges::any_of(请求.追加字段组, [&](const auto& f) {
        const auto* 槽 = std::get_if<基础组内节点引用>(&f.内容);
        return f.所属节点 == 绑定.场景_ && f.字段节点 == 接收语言解释成员字段
            && 槽 && 槽->索引 < 请求.新节点组.size();
    })) return false;
    auto& 预期 = 请求.只读预期;
    预期.节点组.insert(预期.节点组.end(), 绑定.预期_.节点组.begin(), 绑定.预期_.节点组.end());
    预期.字段集合组.insert(预期.字段集合组.end(),
        绑定.预期_.字段集合组.begin(), 绑定.预期_.字段集合组.end());
    预期.节点组.push_back({接收指代实例成员字段});
    预期.字段集合组.push_back(绑定.指代成员预期_);
    请求.窄写字段键组.push_back({绑定.场景_, 接收指代实例成员字段});
    请求.追加字段组.push_back({绑定.场景_, 接收指代实例成员字段, 实例});
    return true;
}

新接收局部对象组结果 新_场景类::读取接收局部对象组按场景保护(
    稳定编码 根,稳定编码 场景,稳定编码& 来源消息) const {
    using S = 新来源子场景状态;
    try {
        if (!有效(根) || !有效(场景)) return {};
        std::lock_guard 锁(新场景互斥);
        if (查询父场景(场景) != std::optional{根}) return {};
        const auto 候选 = 读取唯一节点字段(场景,来源子场景来源字段);
        if (!候选) return {};
        const auto 来源 = 读取来源子场景(根,*候选);
        if (来源.状态 != S::已存在) return {来源.状态,{}};
        if (!来源.信息 || 来源.信息->场景节点 != 场景) return {S::前提已变化,{}};
        auto 结果 = 读取接收局部对象组(来源,true);
        if (结果.状态 == S::已存在) 来源消息 = *候选;
        return 结果;
    } catch (const std::bad_alloc&) { return {S::资源失败,{}}; }
      catch (const std::length_error&) { return {S::资源失败,{}}; }
}

新接收局部对象组结果 新_场景类::读取接收局部对象组(const 新来源子场景结果& 来源, bool 带保护) const {
    using S = 新来源子场景状态;
    using L1 = 基础结构操作状态;
    if (来源.状态 != S::已存在) return {来源.状态, {}};
    if (!来源.信息 || 用途_ != 新场景树用途::普通) return {};
    try {
        std::lock_guard 锁(新场景互斥);
        const auto 场景 = 来源.信息->场景节点;
        const auto 快照 = std::ranges::find_if(来源.完整保护, [场景](const auto& 项) {
            return 项.结构.节点.编码 == 场景;
        });
        if (快照 == 来源.完整保护.end())
            治理场景工程失败("received local object scene snapshot is missing");
        std::vector<稳定编码> 成员;
        for (const auto& 字段 : 快照->结构.字段组) {
            if (字段.字段节点 != 成员存在字段) continue;
            const auto* E = std::get_if<稳定编码>(&字段.内容);
            if (!E || !有效(*E)) 治理场景工程失败("received scene member is invalid");
            成员.push_back(*E);
        }
        if (成员.empty()) return {S::已存在, {},带保护 ? 来源.完整保护 : std::vector<基础联合节点快照>{}};
        const auto 批 = 全局基础数据集.查询节点组完整结构(成员);
        if (批.状态 == L1::资源失败) return {S::资源失败, {}};
        if (批.状态 == L1::节点不存在) return {S::前提已变化, {}};
        if (批.状态 != L1::已完成 || 批.节点组.size() != 成员.size())
            治理场景工程失败("received local object batch cannot be read");

        新接收局部对象组结果 结果{S::已存在, {}};
        if (带保护) 结果.完整保护 = 来源.完整保护;
        const auto 并入 = [&](const 基础联合节点快照& s) {
            if (!带保护) return true;
            const auto i = std::ranges::find_if(结果.完整保护,[&](const auto& p) {
                return p.结构.节点.编码 == s.结构.节点.编码;
            });
            if (i == 结果.完整保护.end()) { 结果.完整保护.push_back(s); return true; }
            return i->结构.节点 == s.结构.节点 && i->结构.字段组 == s.结构.字段组
                && i->入向字段组 == s.入向字段组 && i->入向外部关系组 == s.入向外部关系组
                && i->出向外部关系组 == s.出向外部关系组;
        };
        std::set<std::tuple<稳定编码, std::uint64_t, std::uint64_t>> 锚点组;
        for (const auto& 项 : 批.节点组) {
            if (!项.快照 || !并入(*项.快照)) return {S::前提已变化, {}};
            新接收局部对象声明 声明;
            for (const auto& 字段 : 项.快照->结构.字段组) {
                const auto 键 = 字段.字段节点;
                if (键 == 局部对象来源字段 || 键 == 局部对象构式字段) {
                    auto& 引用 = 键 == 局部对象来源字段 ? 声明.前置来源 : 声明.构式;
                    const auto* 节点 = std::get_if<稳定编码>(&字段.内容);
                    if (有效(引用) || !节点 || !有效(*节点))
                        治理场景工程失败("received local object reference is invalid");
                    引用 = *节点;
                } else if (键 == 局部对象范围字段) {
                    const auto* 值 = std::get_if<基础值>(&字段.内容);
                    const auto* 范围 = 值 ? std::get_if<std::vector<std::uint64_t>>(&值->材料) : nullptr;
                    if (声明.结束标量 || !范围 || 范围->size() != 2 || 范围->front() >= 范围->back())
                        治理场景工程失败("received local object range is invalid");
                    声明.起始标量 = 范围->front();
                    声明.结束标量 = 范围->back();
                }
            }
            if (!有效(声明.前置来源) && !有效(声明.构式) && !声明.结束标量) continue;
            if (!有效(声明.前置来源) || !有效(声明.构式) || !声明.结束标量
                || !锚点组.emplace(声明.前置来源, 声明.起始标量, 声明.结束标量).second)
                治理场景工程失败("received local object declaration is incomplete or repeated");
            const auto& 入向 = 项.快照->入向字段组;
            const auto 挂接 = std::ranges::find(入向, 成员存在字段, &基础字段关系::字段节点);
            if (挂接 == 入向.end() || 挂接->所属节点 != 场景
                || std::count_if(入向.begin(), 入向.end(), [](const auto& 字段) {
                    return 字段.字段节点 == 成员存在字段;
                }) != 1) return {S::前提已变化, {}};
            const auto 身份 = 存在服务_.读取存在集合成员身份(项.查询节点);
            using E = 特征概念规则状态;
            if (身份.状态 == E::资源失败) return {S::资源失败, {}};
            if (身份.状态 == E::值不存在 || 身份.状态 == E::前提已变化 || 身份.状态 == E::读取接口未装配)
                return {S::前提已变化, {}};
            if (身份.状态 != E::已完成 || 身份.存在节点 != 项.查询节点 || !身份.当前概念引用)
                治理场景工程失败("published local object has no formal existence identity");
            if (带保护 && (身份.身份保护.empty() || !std::ranges::all_of(身份.身份保护,并入)))
                return {S::前提已变化, {}};
            结果.对象组.push_back({场景, 项.查询节点, *身份.当前概念引用,
                身份.引用存在根 ? std::nullopt : 身份.当前概念引用, 声明});
        }
        if (带保护) {
            const auto 核验 = 全局基础数据集.核验联合节点预期(结果.完整保护);
            if (核验 == 基础节点组追加状态::资源失败) return {S::资源失败,{}};
            if (核验 != 基础节点组追加状态::已完成) return {S::前提已变化,{}};
        }
        return 结果;
    } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
      catch (const std::length_error&) { return {S::资源失败, {}}; }
}

新存在操作状态 新_场景类::准备接收角色节点(基础节点组追加请求& 请求, 稳定编码 父场景,
    const std::variant<新接收局部对象声明, 基础组内节点引用>& 来源) const {
    using E = 新存在操作状态;
    if (!有效(父场景)) return E::入口拒绝;
    const 基础组内节点引用 对象{请求.新节点组.size()};
    基础组内新节点 项;
    if (const auto* 声明 = std::get_if<新接收局部对象声明>(&来源)) {
        if (!有效(声明->前置来源) || !有效(声明->构式) || 声明->起始标量 >= 声明->结束标量)
            return E::入口拒绝;
        项.字段组 = {{局部对象来源字段, 声明->前置来源}, {局部对象构式字段, 声明->构式},
            {局部对象范围字段, 基础值{std::vector<std::uint64_t>{声明->起始标量, 声明->结束标量}}}};
        for (const auto k : {声明->前置来源, 声明->构式, 局部对象来源字段, 局部对象构式字段,
                              局部对象范围字段, 成员存在字段}) 请求.只读预期.节点组.push_back({k});
        请求.追加字段组.push_back({父场景, 成员存在字段, 对象});
    } else {
        const auto 根 = std::get<基础组内节点引用>(来源);
        if (根.索引 >= 对象.索引) return E::入口拒绝;
        // 直接父子边即范围归属。不能把整体再挂作普通成员，或复制其数量。
        项.字段组 = {{场景身份字段, 场景节点类型}, {来源子场景来源字段, 根}};
        for (const auto k : {场景身份字段, 场景节点类型, 来源子场景来源字段})
            请求.只读预期.节点组.push_back({k});
        请求.追加外部关系组.push_back({父场景, 对象, 基础外部关系类型::父子, 场景组成子场景关系角色});
    }
    请求.新节点组.push_back(std::move(项));
    return 存在服务_.准备零特征存在追加(请求, 对象);
}

新接收局部对象结果 新_场景类::建立或取得接收局部对象(
    const 新来源子场景结果& 来源, const 新接收局部对象声明& 声明) {
    using S = 新来源子场景状态;
    using L1 = 基础节点组追加状态;
    using E = 新存在操作状态;
    if (!有效(声明.前置来源) || !有效(声明.构式) || 声明.起始标量 >= 声明.结束标量) return {};
    std::lock_guard 锁(新场景互斥);
    try {
        const auto 当前组 = 读取接收局部对象组(来源);
        if (当前组.状态 != S::已存在) return {当前组.状态, {}};
        const auto 匹配 = [&](const 新接收局部对象信息& 项) {
            return 项.声明.前置来源 == 声明.前置来源 && 项.声明.起始标量 == 声明.起始标量
                && 项.声明.结束标量 == 声明.结束标量;
        };
        const auto 已有 = std::ranges::find_if(当前组.对象组, 匹配);
        if (已有 != 当前组.对象组.end())
            return 已有->声明.构式 == 声明.构式 ? 新接收局部对象结果{S::已存在, *已有} : 新接收局部对象结果{};

        const auto 场景 = 来源.信息->场景节点;
        const auto 快照 = std::ranges::find_if(来源.完整保护, [场景](const auto& 项) {
            return 项.结构.节点.编码 == 场景;
        });
        if (快照 == 来源.完整保护.end())
            治理场景工程失败("received local object scene snapshot is missing");

        基础节点组追加请求 请求;
        请求.预期联合节点组 = {*快照};
        const auto 准备 = 准备接收角色节点(请求, 场景, 声明);
        if (准备 == E::前提已变化) return {S::前提已变化, {}};
        if (准备 != E::已完成) 治理场景工程失败("local object existence preparation failed");

        const auto 写入 = 全局基础数据集.原子追加节点组(请求);
        if (写入.状态 == L1::资源失败) return {S::资源失败, {}};
        if (写入.状态 == L1::预期不符 || 写入.状态 == L1::节点不存在 || 写入.状态 == L1::引用不存在)
            return {S::前提已变化, {}};
        if (写入.状态 != L1::已完成 || 写入.新节点组.size() != 1 || !有效(写入.新节点组.front()))
            治理场景工程失败("local object publication rejected valid request");

        const auto 重读来源 = 读取来源子场景(来源.信息->父场景节点, 来源.信息->来源节点);
        const auto 读回 = 读取接收局部对象组(重读来源);
        if (读回.状态 == S::资源失败 || 读回.状态 == S::前提已变化) return {读回.状态, {}};
        const auto 项 = std::ranges::find_if(读回.对象组, 匹配);
        if (读回.状态 != S::已存在 || 项 == 读回.对象组.end() || 项->存在 != 写入.新节点组.front())
            治理场景工程失败("published local object cannot be read back");
        return {S::已建立, *项};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
      catch (const std::length_error&) { return {S::资源失败, {}}; }
}

std::optional<新本窗目标描述副本> 新_场景类::读取本窗目标描述副本(
    稳定编码 场景, 稳定编码 语言存在) const {
    std::lock_guard 锁(新场景互斥);
    if (!有效(语言存在) || !是场景节点(场景)) return {};
    std::optional<新本窗目标描述副本> 结果;
    for (const auto& 项 : 全局基础数据集.查询字段(场景, 本窗目标描述索引)) {
        const auto E = std::get<稳定编码>(项.内容);
        const auto 来源组 = 全局基础数据集.查询字段(E, 本窗目标描述来源字段);
        const auto 正文组 = 全局基础数据集.查询字段(E, 本窗目标描述正文);
        if (来源组.size() != 1 || 正文组.size() != 1 || 查询所属场景(E) != 场景)
            治理场景工程失败("local description member structure is invalid");
        const auto& 来源 = std::get<std::vector<std::uint64_t>>(std::get<基础值>(来源组.front().内容).材料);
        const auto& 描述 = std::get<std::string>(std::get<基础值>(正文组.front().内容).材料);
        if (来源.size() != 10 || !来源[0] || !来源[1] || !来源[2] || !来源[3]
            || 来源[4] >= 来源[5] || 来源[6] >= 来源[7]
            || 来源[8] < 来源[6] || 来源[9] > 来源[7] || 来源[8] >= 来源[9] || 描述.empty())
            治理场景工程失败("local description provenance is invalid");
        if (来源[0] != 语言存在.值) continue;
        if (结果 || E == 语言存在)
            治理场景工程失败("local description identity is not a unique copy");
        结果 = 新本窗目标描述副本{场景,E,{{来源[0]},{来源[1]},{来源[2]},{来源[3]},
            来源[4],来源[5],来源[6],来源[7],来源[8],来源[9],描述}};
    }
    return 结果;
}

std::optional<新本窗目标对应> 新_场景类::读取本窗目标对应(
    稳定编码 场景, 稳定编码 语言存在) const {
    std::lock_guard 锁(新场景互斥);
    const auto 副本 = 读取本窗目标描述副本(场景,语言存在);
    if (!副本) return {};
    const auto 对应 = 全局基础数据集.查询字段(副本->存在,本窗目标对应编码);
    const auto 选择 = 全局基础数据集.查询字段(副本->存在,本窗目标对应验收选择);
    if (对应.empty() && 选择.empty()) return {};
    if (对应.size()!=1 || 选择.size()!=1)
        治理场景工程失败("local target correspondence cardinality is invalid");
    const auto& 编码 = std::get<std::vector<std::uint64_t>>(std::get<基础值>(对应.front().内容).材料);
    const auto& 名称 = std::get<std::string>(std::get<基础值>(选择.front().内容).材料);
    if (编码.size()!=3 || !编码[0] || !编码[1] || !编码[2] || 编码[0]==编码[1] || 名称.empty())
        治理场景工程失败("local target correspondence material is invalid");
    return 新本窗目标对应{{编码[0]},{编码[1]},{编码[2]},名称};
}

新场景范围成员读取状态 新_场景类::读取本窗目标对应保护(稳定编码 场景,稳定编码 语言存在,
    std::optional<新本窗目标描述副本>& 副本,std::optional<新本窗目标对应>& 对应,
    std::vector<基础联合节点快照>& 保护) const {
    using S = 新场景范围成员读取状态;
    using B = 基础结构操作状态;
    using V = 基础节点组追加状态;
    if (!有效(场景) || !有效(语言存在)) return S::起点不可读;
    try {
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(场景)) return S::起点不可读;
        const auto 取 = [&](稳定编码 id) -> 基础联合节点快照 {
            auto r = 全局基础数据集.查询节点组完整结构({id});
            if (r.状态 == B::资源失败) throw S::资源失败;
            if (r.状态 != B::已完成 || r.节点组.size() != 1 || !r.节点组.front().快照)
                throw S::读取已变化;
            return std::move(*r.节点组.front().快照);
        };
        auto s = 取(场景);
        if (!临时交互根标记(s)) return S::不属本树;
        std::vector<基础联合节点快照> 读据;
        std::set<稳定编码> 已见;
        for (const auto& f : s.结构.字段组) {
            if (f.字段节点 != 本窗目标描述索引) continue;
            const auto* id = std::get_if<稳定编码>(&f.内容);
            if (!id || !有效(*id) || !已见.insert(*id).second) return S::结构不一致;
            读据.push_back(取(*id));
        }
        读据.push_back(std::move(s));
        auto d = 读取本窗目标描述副本(场景,语言存在);
        auto t = d ? 读取本窗目标对应(场景,语言存在) : std::nullopt;
        if (d && !已见.contains(d->存在)) return S::读取已变化;
        const auto 核验 = 全局基础数据集.核验联合节点预期(读据);
        if (核验 == V::资源失败) return S::资源失败;
        if (核验 != V::已完成) return S::读取已变化;
        副本 = std::move(d);
        对应 = std::move(t);
        保护 = std::move(读据);
        return S::已完成;
    } catch (S s) { return s; }
      catch (const std::bad_alloc&) { return S::资源失败; }
      catch (const std::length_error&) { return S::资源失败; }
      catch (...) { return S::结构不一致; }
}

std::optional<新本窗目标对应> 新_场景类::采用本窗目标对应(
    const 新本窗目标描述副本& 预期, const 新本窗目标对应& 对应,
    基础只读预期 角色, std::vector<基础联合节点快照> 来源) {
    using A = 基础节点组追加状态;
    using B = 基础结构操作状态;
    std::lock_guard 锁(新场景互斥);
    const auto& 键 = 预期.来源;
    const auto 副本 = 读取本窗目标描述副本(预期.场景,键.语言存在);
    if (!副本 || 副本->存在 != 预期.存在 || 副本->来源 != 键
        || !有效(对应.杯) || !有效(对应.子水) || !有效(对应.特征类型)
        || 对应.杯 == 对应.子水 || 对应.杯 == 键.语言存在 || 对应.子水 == 键.语言存在
        || 对应.杯 == 副本->存在 || 对应.子水 == 副本->存在 || 对应.验收选择.empty()
        || 来源.empty() || 角色.节点组.empty()) return {};
    const auto 本窗 = 全局基础数据集.查询节点组完整结构({预期.场景,预期.存在});
    if (本窗.状态 == B::资源失败) throw std::bad_alloc{};
    if (本窗.状态 != B::已完成 || 本窗.节点组.size()!=2 || !本窗.节点组[0].快照
        || !本窗.节点组[1].快照 || !临时交互根标记(*本窗.节点组[0].快照)) return {};
    if (const auto 已有 = 读取本窗目标对应(预期.场景,键.语言存在)) {
        if (*已有 != 对应 || 全局基础数据集.核验只读预期(角色) != A::已完成) return {};
        return 已有;
    }
    基础节点组追加请求 请求;
    请求.只读预期 = std::move(角色);
    请求.预期联合节点组.push_back(*本窗.节点组[0].快照);
    请求.预期联合节点组.push_back(*本窗.节点组[1].快照);
    请求.容许新增入向预期组 = std::move(来源);
    请求.追加字段组 = {
        {预期.存在,本窗目标对应编码,基础值{std::vector<std::uint64_t>{对应.杯.值,对应.子水.值,对应.特征类型.值}}},
        {预期.存在,本窗目标对应验收选择,基础值{对应.验收选择}}};
    const auto 写入 = 全局基础数据集.原子追加节点组(请求);
    if (写入.状态 == A::资源失败) throw std::bad_alloc{};
    if (写入.状态 == A::预期不符 || 写入.状态 == A::节点不存在 || 写入.状态 == A::引用不存在) return {};
    if (写入.状态 != A::已完成) 治理场景工程失败("local target correspondence publication failed");
    const auto 读回 = 读取本窗目标对应(预期.场景,键.语言存在);
    if (!读回 || *读回 != 对应) 治理场景工程失败("local target correspondence readback failed");
    return 读回;
}

std::optional<新本窗目标描述副本> 新_场景类::采用本窗目标描述(
    稳定编码 场景, const 新本窗目标描述来源& 源, 基础只读预期 角色保护,
    std::vector<基础联合节点快照> 来源保护) {
    using B = 基础结构操作状态;
    using A = 基础节点组追加状态;
    std::lock_guard 锁(新场景互斥);
    if (!有效(源.语言存在) || !有效(源.声明消息) || !有效(源.需求消息) || !有效(源.需求角色事实)
        || 源.声明消息 == 源.需求消息 || 源.声明始 >= 源.声明末 || 源.需求始 >= 源.需求末
        || 源.目标始 < 源.需求始 || 源.目标末 > 源.需求末 || 源.目标始 >= 源.目标末
        || 源.描述.empty() || 来源保护.empty()) return {};
    const auto 本窗 = 全局基础数据集.查询节点组完整结构({场景});
    if (本窗.状态 == B::资源失败) throw std::bad_alloc{};
    if (本窗.状态 != B::已完成 || 本窗.节点组.size() != 1 || !本窗.节点组.front().快照
        || !临时交互根标记(*本窗.节点组.front().快照)) return {};
    if (全局基础数据集.核验只读预期(角色保护) != A::已完成) return {};
    if (auto 已有 = 读取本窗目标描述副本(场景, 源.语言存在)) {
        const auto& 旧 = 已有->来源;
        if (旧.声明消息 == 源.声明消息 && 旧.声明始 == 源.声明始 && 旧.声明末 == 源.声明末
            && 旧.描述 == 源.描述) return 已有;
        return {};
    }

    基础节点组追加请求 请求;
    请求.只读预期 = std::move(角色保护);
    请求.预期联合节点组.push_back(*本窗.节点组.front().快照);
    请求.容许新增入向预期组 = std::move(来源保护);
    请求.新节点组.push_back({{
        {本窗目标描述来源字段,基础值{std::vector<std::uint64_t>{源.语言存在.值,源.声明消息.值,
            源.需求消息.值,源.需求角色事实.值,源.声明始,源.声明末,源.需求始,源.需求末,源.目标始,源.目标末}}},
        {本窗目标描述正文,基础值{源.描述}}}});
    const 基础组内节点引用 对象{0};
    const auto 准备 = 存在服务_.准备零特征存在追加(请求,对象);
    if (准备 == 新存在操作状态::前提已变化) return {};
    if (准备 != 新存在操作状态::已完成) 治理场景工程失败("local description existence preparation failed");
    请求.追加字段组.push_back({场景,成员存在字段,对象});
    请求.追加字段组.push_back({场景,本窗目标描述索引,对象});
    const auto 发表 = 全局基础数据集.原子追加节点组(请求);
    if (发表.状态 == A::资源失败) throw std::bad_alloc{};
    if (发表.状态 == A::预期不符 || 发表.状态 == A::节点不存在 || 发表.状态 == A::引用不存在) return {};
    if (发表.状态 != A::已完成 || 发表.新节点组.size() != 1)
        治理场景工程失败("local description publication rejected");
    const auto 读回 = 读取本窗目标描述副本(场景, 源.语言存在);
    if (!读回 || 读回->存在 != 发表.新节点组.front())
        治理场景工程失败("local description publication could not be read back");
    return 读回;
}

std::optional<新局部具名特征信息> 新_场景类::读取接收局部具名特征(
    稳定编码 E, const 新_特征类& 特征) const {
    std::lock_guard 锁(新场景互斥);
    const auto 特征组 = 全局基础数据集.查询字段(E, 局部具名特征字段);
    if (特征组.empty()) return {};
    const auto 读取引用 = [&](稳定编码 键) {
        const auto 项 = 全局基础数据集.查询字段(E, 键);
        if (项.size() != 1) 治理场景工程失败("local feature reference is not unique");
        const auto* 引用 = std::get_if<稳定编码>(&项.front().内容);
        if (!引用 || !有效(*引用)) 治理场景工程失败("local feature reference is invalid");
        return *引用;
    };
    const auto F = 读取引用(局部具名特征字段);
    const auto M = 读取引用(局部具名特征消息字段);
    const auto 定义 = 读取引用(局部具名特征定义字段);
    const auto 范围组 = 全局基础数据集.查询字段(E, 局部具名特征范围字段);
    const auto* 值 = 范围组.size() == 1 ? std::get_if<基础值>(&范围组.front().内容) : nullptr;
    const auto* 范围 = 值 ? std::get_if<std::vector<std::uint64_t>>(&值->材料) : nullptr;
    const auto 正式 = 特征.获取特征(F);
    if (!范围 || 范围->size() != 2 || 范围->front() >= 范围->back() || !正式
        || 正式->节点 != F || 正式->上级特征节点 || !有效(正式->特征概念节点))
        治理场景工程失败("local named feature is unreadable");
    return 新局部具名特征信息{E, 正式->特征概念节点, F,
        {M, 定义, 范围->front(), 范围->back()}, !正式->当前值};
}

新来源子场景状态 新_场景类::读取接收局部具名特征保护(稳定编码 根,稳定编码 E,
    const 新_特征类& 特征,稳定编码& 场景,std::optional<新局部具名特征信息>& 信息,
    std::vector<基础联合节点快照>& 保护) const {
    using S = 新来源子场景状态;
    using V = 基础节点组追加状态;
    信息.reset();
    if (!有效(根) || !有效(E)) return S::输入不合法;
    try {
        std::lock_guard 锁(新场景互斥);
        const auto 所属 = 查询所属场景(E);
        if (!所属) return S::输入不合法;
        稳定编码 原消息{};
        auto 对象组 = 读取接收局部对象组按场景保护(根,*所属,原消息);
        if (对象组.状态 != S::已存在) return 对象组.状态;
        if (std::ranges::none_of(对象组.对象组,[&](const auto& x){return x.存在 == E;}))
            return S::输入不合法;
        auto 证据 = std::move(对象组.完整保护);
        const auto e = std::ranges::find_if(证据,[&](const auto& s){return s.结构.节点.编码 == E;});
        if (e == 证据.end() || !有效(原消息)) return S::前提已变化;
        const auto 字段 = [&](稳定编码 键) -> const 基础字段内容* {
            const 基础字段内容* p = nullptr;
            for (const auto& f : e->结构.字段组) {
                if (f.字段节点 != 键) continue;
                if (p) throw S::输入不合法;
                p = &f.内容;
            }
            return p;
        };
        const auto* pF = 字段(局部具名特征字段);
        const auto* pM = 字段(局部具名特征消息字段);
        const auto* pI = 字段(局部具名特征定义字段);
        const auto* pR = 字段(局部具名特征范围字段);
        if (!pF && (pM || pI || pR)) return S::输入不合法;
        std::optional<新局部具名特征信息> 结果;
        if (pF) {
            const auto* F = std::get_if<稳定编码>(pF);
            const auto* M = pM ? std::get_if<稳定编码>(pM) : nullptr;
            const auto* I = pI ? std::get_if<稳定编码>(pI) : nullptr;
            const auto* val = pR ? std::get_if<基础值>(pR) : nullptr;
            const auto* range = val ? std::get_if<std::vector<std::uint64_t>>(&val->材料) : nullptr;
            if (!F || !M || !I || !有效(*F) || !有效(*M) || !有效(*I) ||
                !range || range->size() != 2 || range->front() >= range->back()) return S::输入不合法;
            using F状态 = 新特征完整读取状态;
            auto f = 特征.读取特征完整保护(*F);
            if (f.状态 == F状态::资源失败) return S::资源失败;
            if (f.状态 != F状态::已读取 || !f.信息 || f.信息->完整保护组.empty()) return S::前提已变化;
            const auto& 事实 = f.信息->特征;
            if (事实.节点 != *F || 事实.上级特征节点 || !有效(事实.特征概念节点)) return S::输入不合法;
            结果 = 新局部具名特征信息{E,事实.特征概念节点,*F,{*M,*I,range->front(),range->back()},!事实.当前值};
            for (auto& s : f.信息->完整保护组) 证据.push_back(std::move(s));
        }
        std::map<稳定编码,基础联合节点快照> 唯一;
        for (auto& s : 证据) {
            const auto [it,新] = 唯一.try_emplace(s.结构.节点.编码,std::move(s));
            if (!新) {
                const auto& a = it->second;
                if (a.结构.节点 != s.结构.节点 || a.结构.字段组 != s.结构.字段组 ||
                    a.入向字段组 != s.入向字段组 || a.入向外部关系组 != s.入向外部关系组 ||
                    a.出向外部关系组 != s.出向外部关系组) return S::前提已变化;
            }
        }
        证据.clear();
        for (auto& [_,s] : 唯一) 证据.push_back(std::move(s));
        const auto 核验 = 全局基础数据集.核验联合节点预期(证据);
        if (核验 == V::资源失败) return S::资源失败;
        if (核验 != V::已完成) return S::前提已变化;
        场景 = *所属;
        信息 = std::move(结果);
        保护 = std::move(证据);
        return S::已存在;
    } catch (S s) { return s; }
      catch (const std::bad_alloc&) { return S::资源失败; }
      catch (const std::length_error&) { return S::资源失败; }
}

std::optional<新局部组成信息> 新_场景类::读取接收局部组成(
    稳定编码 子, const 新_特征类& 特征服务) const {
    std::lock_guard 锁(新场景互斥);
    const auto 状态节点 = 读取唯一节点字段(子, 局部组成状态字段);
    if (!状态节点) return {};
    const auto 消息 = 读取唯一节点字段(子, 局部组成消息字段);
    const auto 定义 = 读取唯一节点字段(子, 局部组成定义字段);
    const auto 范围字段 = 全局基础数据集.查询字段(子, 局部组成范围字段);
    const auto* 材料 = 范围字段.size() == 1 ? std::get_if<基础值>(&范围字段.front().内容) : nullptr;
    const auto* 范围 = 材料 ? std::get_if<std::vector<std::uint64_t>>(&材料->材料) : nullptr;
    const auto 场景 = 查询所属场景(子);
    const auto 证据 = 状态服务_.获取状态(*状态节点);
    const auto 子读回 = 存在服务_.获取存在(子);
    if (!消息 || !定义 || !范围 || 范围->size() != 2 || 范围->front() >= 范围->back()
        || !场景 || !证据 || !子读回 || !子读回->父存在节点)
        治理场景工程失败("published local composition source or endpoint unreadable");
    const auto 父 = *子读回->父存在节点;
    const auto 特征 = 特征服务.获取特征(证据->来源实例特征节点);
    const auto 状态组 = 查询状态列表(*场景);
    const auto 边 = 存在服务_.读取存在直接组成保护(父);
    if (证据->被描述存在节点 != 子 || 证据->固定准确值 != 新特征准确值{父}
        || !特征 || 特征->当前值 != 新特征准确值{父}
        || 特征->特征概念节点 != 证据->特征类型概念节点
        || std::ranges::count(子读回->特征节点组, 特征->节点) != 1
        || !存在服务_.核对局部组成专属概念(子, 子读回->专属存在概念节点, 特征->特征概念节点)
        || std::ranges::count(状态组, *状态节点) != 1
        || 查询所属场景(父) != 场景
        || 边.状态 != 基础结构操作状态::已完成
        || std::ranges::count(边.组成边组, 子, &基础外部关系::目标节点) != 1)
        治理场景工程失败("published local composition participants disagree");
    return 新局部组成信息{*场景, 父, 子, 特征->特征概念节点, 特征->节点,
        子读回->专属存在概念节点, *状态节点,
        {*消息, *定义, 范围->front(), 范围->back()}, 证据->强时间};
}

新来源子场景状态 新_场景类::读取接收局部组成保护(
    稳定编码 根,稳定编码 整体,稳定编码 部分,const 新_特征类& 特征,
    std::optional<新局部组成信息>& 结果,std::vector<基础联合节点快照>& 保护) const {
    using S = 新来源子场景状态;
    using B = 基础结构操作状态;
    using V = 基础节点组追加状态;
    结果.reset();
    if (!有效(根) || !有效(整体) || !有效(部分)) return S::输入不合法;
    try {
        std::lock_guard 锁(新场景互斥);
        const auto 场 = 查询所属场景(部分);
        if (!场 || 查询所属场景(整体) != 场) return S::输入不合法;
        稳定编码 原消息{};
        auto 范围 = 读取接收局部对象组按场景保护(根,*场,原消息);
        if (范围.状态 != S::已存在) return 范围.状态;
        const auto 成员 = [&](稳定编码 e) {
            return std::ranges::find(范围.对象组,e,&新接收局部对象信息::存在) != 范围.对象组.end();
        };
        if (!成员(整体) || !成员(部分) || !有效(原消息) || 范围.完整保护.empty()) return S::输入不合法;
        std::map<稳定编码,基础联合节点快照> 批;
        const auto 核入 = [&](std::vector<基础联合节点快照> in) {
            for (auto& s : in) {
                const auto [it,新] = 批.try_emplace(s.结构.节点.编码,std::move(s));
                if (!新) {
                    const auto& a = it->second;
                    if (a.结构.节点 != s.结构.节点 || a.结构.字段组 != s.结构.字段组 ||
                        a.入向字段组 != s.入向字段组 || a.入向外部关系组 != s.入向外部关系组 ||
                        a.出向外部关系组 != s.出向外部关系组) throw S::前提已变化;
                }
            }
        };
        核入(std::move(范围.完整保护));
        const auto 部分快照 = 批.find(部分);
        if (部分快照 == 批.end()) return S::前提已变化;
        const auto& 字段 = 部分快照->second.结构.字段组;
        const auto 引用数 = [&](稳定编码 键) {
            return std::ranges::count_if(字段,[&](const auto& 项){return 项.字段节点 == 键;});
        };
        const auto 消息数 = 引用数(局部组成消息字段), 定义数 = 引用数(局部组成定义字段);
        const auto 范围数 = 引用数(局部组成范围字段), 状态数 = 引用数(局部组成状态字段);
        const bool 无记录 = 消息数 == 0 && 定义数 == 0 && 范围数 == 0 && 状态数 == 0;
        if (!无记录 && (消息数 != 1 || 定义数 != 1 || 范围数 != 1 || 状态数 != 1))
            return S::结构不一致;
        auto 实际 = 读取接收局部组成(部分,特征);
        if (无记录 == 实际.has_value()) return S::前提已变化;
        if (实际) {
            if (实际->场景 != *场 || 实际->子 != 部分 || !成员(实际->父)) return S::前提已变化;
            const auto 空间 = 批.find(部分);
            if (空间 == 批.end() || std::ranges::count_if(空间->second.结构.字段组,[&](const auto& f){
                return f.字段节点 == 局部组成状态字段 && f.内容 == 基础字段内容{实际->状态};
            }) != 1) return S::前提已变化;
            auto 结构 = 存在服务_.读取存在直接组成保护(实际->父);
            if (结构.状态 == B::资源失败) return S::资源失败;
            if (结构.状态 != B::已完成 || 结构.前提已变化 || 结构.预期节点组.empty() ||
                std::ranges::count(结构.组成边组,部分,&基础外部关系::目标节点) != 1) return S::前提已变化;
            核入(std::move(结构.预期节点组));
            auto st = 状态服务_.读取状态关系字段保护(实际->状态);
            if (st.状态 == B::资源失败) return S::资源失败;
            if (st.状态 != B::已完成 || !st.信息 || st.保护.empty() ||
                st.信息->被描述存在节点 != 部分 || st.信息->来源实例特征节点 != 实际->特征 ||
                st.信息->固定准确值 != 新特征准确值{实际->父}) return S::前提已变化;
            核入(std::move(st.保护));
            auto f = 特征.读取特征完整保护(实际->特征);
            using F = 新特征完整读取状态;
            if (f.状态 == F::资源失败) return S::资源失败;
            if (f.状态 != F::已读取 || !f.信息 || f.信息->完整保护组.empty() ||
                f.信息->特征.当前值 != 新特征准确值{实际->父}) return S::前提已变化;
            核入(std::move(f.信息->完整保护组));
        }
        std::vector<基础联合节点快照> 读据;
        for (auto& [_,x] : 批) 读据.push_back(std::move(x));
        const auto 状态 = 全局基础数据集.核验联合节点预期(读据);
        if (状态 == V::资源失败) return S::资源失败;
        if (状态 != V::已完成) return S::前提已变化;
        结果 = std::move(实际);
        保护 = std::move(读据);
        return S::已存在;
    } catch (S s) { return s; }
      catch (const std::bad_alloc&) { return S::资源失败; }
      catch (const std::length_error&) { return S::资源失败; }
}

新特征建立结果 新_场景类::采用接收局部具名特征(const 新来源子场景结果& 来源,
    稳定编码 E, 稳定编码 C, const 新局部具名特征来源& 声明, 基础只读预期 预期, 新_特征类& 特征) {
    using W = 新特征写入状态;
    using S = 新来源子场景状态;
    using L = 基础结构操作状态;
    if (!有效(E) || !有效(C) || !有效(声明.消息) || !有效(声明.解释定义)
        || 声明.起始标量 >= 声明.结束标量) return {W::入口拒绝};
    std::lock_guard 锁(新场景互斥);
    const auto 对象组 = 读取接收局部对象组(来源);
    if (对象组.状态 == S::资源失败) return {W::资源失败};
    if (对象组.状态 != S::已存在 || !来源.信息) return {W::前提已变化};
    if (std::ranges::none_of(对象组.对象组, [&](const auto& 项) { return 项.存在 == E; }))
        return {W::入口拒绝};
    if (const auto 已有 = 读取接收局部具名特征(E, 特征); 已有 && 已有->概念 != C)
        return {W::入口拒绝};

    const auto 保护 = 全局基础数据集.查询节点组完整结构({E, 声明.解释定义});
    if (保护.状态 == L::资源失败) return {W::资源失败};
    if (保护.状态 != L::已完成 || 保护.节点组.size() != 2) return {W::前提已变化};
    基础节点组追加请求 请求;
    请求.只读预期 = std::move(预期);
    请求.预期联合节点组 = 来源.完整保护;
    for (const auto& 项 : 保护.节点组) {
        if (!项.快照) return {W::前提已变化};
        请求.预期联合节点组.push_back(*项.快照);
    }
    for (const auto n : {局部具名特征字段, 局部具名特征消息字段, 局部具名特征定义字段,
            局部具名特征范围字段, 声明.消息}) {
        if (std::ranges::none_of(请求.只读预期.节点组, [&](const auto& 项) { return 项.编码 == n; }))
            请求.只读预期.节点组.push_back({n});
    }
    class 局部对象持有 final : public 新空特征持有参与接口 {
    public:
        局部对象持有(基础节点组追加请求 输入, 稳定编码 对象, 新局部具名特征来源 来源)
            : 请求_(std::move(输入)), 对象_(对象), 来源_(来源) {}
        基础节点组追加请求 构造空特征持有(基础组内节点引用 F) const override {
            auto 结果 = 请求_;
            结果.追加字段组 = {{对象_, 局部具名特征字段, F},
                {对象_, 局部具名特征消息字段, 来源_.消息},
                {对象_, 局部具名特征定义字段, 来源_.解释定义},
                {对象_, 局部具名特征范围字段,
                    基础值{std::vector<std::uint64_t>{来源_.起始标量, 来源_.结束标量}}}};
            return 结果;
        }
    private:
        基础节点组追加请求 请求_;
        稳定编码 对象_;
        新局部具名特征来源 来源_;
    } 持有{std::move(请求), E, 声明};
    return 特征.建立并挂接待完善空特征(C, 持有);
}

新临时交互场景保护读取 新_场景类::读取本树临时场景来源保护(
    稳定编码 目标,bool 按窗口) const noexcept {
    using S = 新场景范围成员读取状态;
    using B = 基础结构操作状态;
    try {
        if (!有效(目标)) return {S::起点不可读};
        std::lock_guard 锁(新场景互斥);
        if (!结构仍存在() || !获取根场景()) return {S::根不可读};
        const auto root = 全局基础数据集.查询节点组完整结构({场景树根节点_});
        if (root.状态 == B::资源失败) return {S::资源失败};
        if (root.状态 != B::已完成 || root.节点组.size() != 1 || !root.节点组.front().快照)
            return {S::结构不一致};
        const auto& 根 = *root.节点组.front().快照;
        std::set<稳定编码> idx;
        for (const auto& f : 根.结构.字段组) if (f.字段节点 == 临时交互索引字段) {
            const auto* value = std::get_if<稳定编码>(&f.内容);
            if (!value || !有效(*value) || !idx.insert(*value).second) return {S::结构不一致};
        }
        std::vector<基础联合节点快照> proof{根};
        if (!idx.empty()) {
            const auto batch = 全局基础数据集.查询节点组完整结构({idx.begin(),idx.end()});
            if (batch.状态 == B::资源失败) return {S::资源失败};
            if (batch.状态 != B::已完成 || batch.节点组.size() != idx.size()) return {S::读取已变化};
            for (const auto& x : batch.节点组) {
                if (!x.快照 || !idx.contains(x.查询节点)) return {S::读取已变化};
                proof.push_back(*x.快照);
            }
        }
        const auto records = 读取本树正式临时交互场景();
        if (records.size() != idx.size()) return {S::读取已变化};
        std::optional<新临时交互场景信息> hit;
        for (const auto& record : records) {
            if (!idx.erase(record.场景)) return {S::读取已变化};
            if ((按窗口 ? record.来源.外设窗口 : record.场景) != 目标) continue;
            if (hit) return {S::结构不一致};
            hit = record;
        }
        if (hit) {
            const std::set<稳定编码> roles{hit->自我,hit->本窗对端,hit->窗口副本,hit->父场景};
            const auto l1 = 全局基础数据集.查询节点组完整结构({roles.begin(),roles.end()});
            if (l1.状态 == B::资源失败) return {S::资源失败};
            if (l1.状态 != B::已完成 || l1.节点组.size() != roles.size()) return {S::读取已变化};
            for (const auto& x : l1.节点组) {
                if (!x.快照) return {S::读取已变化};
                const auto old = std::ranges::find_if(proof,[&](const auto& p){
                    return p.结构.节点.编码 == x.查询节点;
                });
                if (old == proof.end()) proof.push_back(*x.快照);
            }
            if (!存在服务_.是存在节点(hit->自我) || !存在服务_.是存在节点(hit->本窗对端)
                || 查询所属场景(hit->本窗对端) != std::optional{hit->场景}
                || 查询所属场景(hit->窗口副本) != std::optional{hit->场景}
                || 查询父场景(hit->场景) != std::optional{hit->父场景}) return {S::读取已变化};
        }
        const auto check = 全局基础数据集.核验联合节点预期(proof);
        if (check == 基础节点组追加状态::资源失败) return {S::资源失败};
        if (check != 基础节点组追加状态::已完成) return {S::读取已变化};
        return {S::已完成,std::move(hit),std::move(proof)};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (...) { return {S::结构不一致}; }
}

std::vector<新临时交互场景信息> 新_场景类::读取本树正式临时交互场景(
    std::optional<稳定编码> 参与类型, const 新_特征类* 特征) const {
    std::lock_guard 锁(新场景互斥);
    std::vector<新临时交互场景信息> 结果;
    if (!结构仍存在() || !获取根场景()) return 结果;
    std::set<稳定编码> 场景组, 窗口组, 外设场景组;
    for (const auto& 项 : 全局基础数据集.查询字段(场景树根节点_, 临时交互索引字段)) {
        const auto 场景 = std::get<稳定编码>(项.内容);
        const auto 父 = 查询父场景(场景);
        if (!父 || !场景组.insert(场景).second)
            治理场景工程失败("temporary interaction scene index is invalid");
        const auto 材料 = 全局基础数据集.查询字段(场景, 临时交互来源字段);
        if (材料.size() != 1) 治理场景工程失败("temporary interaction source missing");
        const auto& 编码 = std::get<std::vector<std::uint64_t>>(std::get<基础值>(材料.front().内容).材料);
        if (编码.size() != 4 || std::ranges::any_of(编码, [](auto 项) { return 项 == 0; }))
            治理场景工程失败("temporary interaction source invalid");
        新临时交互场景来源 来源{{编码[0]}, {编码[1]}, {编码[2]}, {编码[3]}};
        const auto 读角色 = [&](稳定编码 键) {
            const auto 字段 = 全局基础数据集.查询字段(场景, 键);
            if (字段.size() != 1) 治理场景工程失败("temporary interaction role missing");
            const auto E = std::get<稳定编码>(字段.front().内容);
            if (!存在服务_.是存在节点(E)) 治理场景工程失败("temporary interaction role is not an existence");
            return E;
        };
        const auto 窗口 = 读角色(临时交互窗口字段);
        const auto 自我 = 读角色(临时交互自我字段);
        const auto 对端 = 读角色(临时交互对端字段);
        if (窗口 == 自我 || 窗口 == 对端 || 自我 == 对端
            || 查询所属场景(窗口) != std::optional{场景}
            || 查询所属场景(对端) != std::optional{场景}
            || !窗口组.insert(来源.外设窗口).second
            || !外设场景组.insert(来源.外设场景).second)
            治理场景工程失败("temporary interaction window or member mismatch");
        std::optional<稳定编码> 参与F;
        if (参与类型 && 特征) {
            const auto 信息 = 获取场景(场景);
            if (!信息) 治理场景工程失败("temporary scene cannot be read through scene owner");
            for (const auto f : 信息->特征节点组) {
                const auto F = 特征->获取特征(f);
                if (!F) 治理场景工程失败("temporary scene feature is unreadable");
                if (特征->读取当前特征类型(f).特征类型根 != 参与类型)
                    continue;
                if (参与F || F->当前值 != std::optional<新特征准确值>{新特征准确值{对端}})
                    治理场景工程失败("temporary scene participant feature conflicts with source role");
                参与F = f;
            }
        }
        结果.push_back({来源, 场景, *父, 窗口, 自我, 对端, 参与F});
    }
    return 结果;
}

新临时交互场景结果 新_场景类::建立或取得临时交互场景(
    const 新临时交互场景来源& 来源, 稳定编码 父场景, 稳定编码 自我,
    稳定编码 参与类型, 稳定编码 窗口标识类型,
    const 新状态强时间& 时间, const 新_特征类& 特征) {
    using S = 新场景范围成员读取状态;
    using L1 = 基础节点组追加状态;
    std::lock_guard 锁(新场景互斥);
    if (!有效(参与类型) || !有效(窗口标识类型)
        || !有效(来源.外设场景) || !有效(来源.外设窗口) || !有效(来源.确认) || !有效(来源.外设对端)
        || 来源.外设场景.值 > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)())
        || !获取根场景() || 查询所属场景(自我) != std::optional{父场景}
        || !存在属于场景范围(场景树根节点_, 父场景)) return {S::起点不可读};
    const 新特征准确值 标识值{static_cast<std::int64_t>(来源.外设场景.值)};
    const auto 读窗口标识 = [&](const 新存在信息& 窗口) {
        std::optional<新特征信息> 标识;
        for (const auto F : 窗口.特征节点组) {
            const auto 类型 = 特征.读取当前特征类型(F);
            if (类型.状态 == 新特征类型读取状态::资源失败) throw std::bad_alloc{};
            if (类型.状态 != 新特征类型读取状态::已读取)
                治理场景工程失败("temporary window feature type unreadable");
            if (类型.特征类型根 != 窗口标识类型) continue;
            auto 信息 = 特征.获取特征(F);
            if (标识 || !信息 || 信息->当前值 != std::optional{标识值})
                治理场景工程失败("temporary window identifier invalid");
            标识 = std::move(信息);
        }
        if (!标识) 治理场景工程失败("temporary window identifier missing");
        return std::move(*标识);
    };
    const auto 是窗口初态 = [&](const 新状态信息& 状态, 稳定编码 W, const 新特征信息& F) {
        return 状态.被描述存在节点 == W && 状态.来源实例特征节点 == F.节点
            && 状态.特征类型概念节点 == F.特征概念节点
            && 状态.固定准确值 == std::optional{标识值}
            && 状态.强时间.语义 == 新状态时间语义::实例绝对UTC;
    };
    const auto 查同窗 = [&]() -> 新临时交互场景结果 {
        for (const auto& 项 : 读取本树正式临时交互场景(参与类型, &特征)) {
            if (项.来源.外设场景 != 来源.外设场景 && 项.来源.外设窗口 != 来源.外设窗口) continue;
            if (项.来源 != 来源 || 项.父场景 != 父场景 || 项.自我 != 自我) return {S::读取已变化};
            const auto 窗口 = 存在服务_.获取存在(项.窗口副本);
            const auto 场景 = 获取场景(项.场景);
            if (!窗口 || !场景) 治理场景工程失败("temporary window or scene unreadable");
            const auto F = 读窗口标识(*窗口);
            bool 已有初态 = false;
            for (const auto 节点 : 场景->状态节点组) {
                const auto 状态 = 状态服务_.获取状态(节点);
                if (!状态) 治理场景工程失败("temporary scene state unreadable");
                if (状态->来源实例特征节点 != F.节点) continue;
                if (已有初态 || !是窗口初态(*状态, 项.窗口副本, F) || 状态->被引用次数 <= 0)
                    治理场景工程失败("temporary window initial state invalid");
                已有初态 = true;
            }
            if (!已有初态) 治理场景工程失败("temporary window initial state missing");
            return {S::已完成, 项};
        }
        return {S::起点不可读};
    };
    try {
        if (auto 已有 = 查同窗(); 已有.状态 != S::起点不可读) return 已有;
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    }

    // 候选在场景成员、状态挂接和按窗索引同组发表之前不具备可见的窗口身份。
    const auto 候选 = 全局基础数据集.新建节点();
    if (!有效(候选)) return {S::资源失败};
    稳定编码 对端{}, 窗口{};
    bool 已初始化候选 = false, 已初始化对端 = false, 已初始化窗口 = false, 已发表 = false;
    struct 初态材料 final {
        std::optional<稳定编码> 节点;
        bool 已保护 = false;
    } 参与初态, 窗口初态;
    const auto 撤销 = [&] {
        if (已发表) return;
        for (const auto* 初态 : {&窗口初态, &参与初态}) {
            if (初态->已保护 && 状态服务_.撤销增加引用(*初态->节点) != 新状态操作状态::已完成)
                治理场景工程失败("temporary initial state protection rollback failed");
            if (初态->节点 && 状态服务_.删除状态(*初态->节点) != 新状态操作状态::已完成)
                治理场景工程失败("temporary initial state rollback failed");
        }
        for (const auto& [节点, 已初始化] : {std::pair{窗口, 已初始化窗口},
                std::pair{候选, 已初始化候选}, std::pair{对端, 已初始化对端}}) {
            if (已初始化 && 存在服务_.清理存在节点内容(节点) != 新存在操作状态::已完成)
                治理场景工程失败("temporary interaction candidate existence cleanup failed");
            if (有效(节点) && !全局基础数据集.删除节点(节点))
                治理场景工程失败("temporary interaction candidate cleanup failed");
        }
    };
    try {
        对端 = 全局基础数据集.新建节点();
        if (!有效(对端)) { 撤销(); return {S::资源失败}; }
        const auto 对端结果 = 存在服务_.初始化存在节点(对端, {}, true, std::nullopt);
        已初始化对端 = 对端结果.状态 == 新存在操作状态::已完成;
        if (!已初始化对端) {
            撤销();
            return {对端结果.状态 == 新存在操作状态::资源失败 ? S::资源失败 : S::结构不一致};
        }
        const auto 建立 = 存在服务_.初始化存在节点(
            候选, {std::nullopt, {{参与类型, 新特征准确值{对端}}}}, false, 时间);
        已初始化候选 = 建立.状态 == 新存在操作状态::已完成;
        if (!已初始化候选) {
            撤销();
            return {建立.状态 == 新存在操作状态::资源失败 ? S::资源失败
                : 建立.状态 == 新存在操作状态::前提已变化 ? S::读取已变化 : S::结构不一致};
        }
        if (!建立.专属存在概念节点 || 建立.初始状态节点组.size() != 1)
            治理场景工程失败("participant feature initial state is missing");
        参与初态.节点 = 建立.初始状态节点组.front();
        const auto 场景存在 = 存在服务_.获取存在(候选);
        if (!场景存在 || 场景存在->特征节点组.size() != 1)
            治理场景工程失败("candidate participant feature identity is missing");

        窗口 = 全局基础数据集.新建节点();
        if (!有效(窗口)) { 撤销(); return {S::资源失败}; }
        const auto 窗口建立 = 存在服务_.初始化存在节点(
            窗口, {std::nullopt, {{窗口标识类型, 标识值}}}, false, 时间);
        已初始化窗口 = 窗口建立.状态 == 新存在操作状态::已完成;
        if (!已初始化窗口) {
            撤销();
            return {窗口建立.状态 == 新存在操作状态::资源失败 ? S::资源失败
                : 窗口建立.状态 == 新存在操作状态::前提已变化 ? S::读取已变化 : S::结构不一致};
        }
        if (!窗口建立.专属存在概念节点 || 窗口建立.初始状态节点组.size() != 1)
            治理场景工程失败("candidate window feature initial state is missing");
        窗口初态.节点 = 窗口建立.初始状态节点组.front();
        const auto 窗口存在 = 存在服务_.获取存在(窗口);
        if (!窗口存在 || 窗口存在->专属存在概念节点 != *窗口建立.专属存在概念节点)
            治理场景工程失败("candidate window existence unreadable");
        const auto 标识特征 = 读窗口标识(*窗口存在);
        const auto 窗口状态 = 状态服务_.获取状态(*窗口初态.节点);
        if (!窗口状态 || !是窗口初态(*窗口状态, 窗口, 标识特征) || 窗口状态->强时间 != 时间)
            治理场景工程失败("candidate window state does not match its identifier");

        for (auto* 初态 : {&参与初态, &窗口初态}) {
            const auto 状态引用 = 状态服务_.增加引用(*初态->节点);
            if (状态引用 != 新状态操作状态::已完成) {
                撤销();
                return {状态引用 == 新状态操作状态::资源失败 ? S::资源失败 : S::结构不一致};
            }
            初态->已保护 = true;
        }

        基础节点组追加请求 请求;
        请求.追加字段组 = {
            {候选, 场景身份字段, 场景节点类型},
            {候选, 临时交互来源字段, 基础值{std::vector<std::uint64_t>{
                来源.外设场景.值, 来源.外设窗口.值, 来源.确认.值, 来源.外设对端.值}}},
            {候选, 临时交互自我字段, 自我}, {候选, 临时交互窗口字段, 窗口},
            {候选, 临时交互对端字段, 对端}, {候选, 成员存在字段, 窗口}, {候选, 成员存在字段, 对端},
            {候选, 状态列表字段, *参与初态.节点}, {候选, 状态列表字段, *窗口初态.节点},
            {场景树根节点_, 临时交互索引字段, 候选}};
        请求.追加外部关系组.push_back({父场景, 候选, 基础外部关系类型::父子, 场景组成子场景关系角色});
        std::vector<稳定编码> 预期节点{场景树根节点_, 父场景, 候选, 自我, 对端, 窗口,
            *参与初态.节点, *窗口初态.节点, *建立.专属存在概念节点, *窗口建立.专属存在概念节点,
            场景存在->特征节点组.front(), 标识特征.节点};
        排序去重(预期节点);
        const auto 快照 = 全局基础数据集.查询节点组完整结构(预期节点);
        if (快照.状态 == 基础结构操作状态::资源失败) { 撤销(); return {S::资源失败}; }
        if (快照.状态 != 基础结构操作状态::已完成) { 撤销(); return {S::结构不一致}; }
        for (const auto& 节点 : 快照.节点组) {
            if (!节点.快照) { 撤销(); return {S::读取已变化}; }
            请求.预期联合节点组.push_back(*节点.快照);
        }
        for (auto K : {场景身份字段, 场景节点类型, 临时交互索引字段, 临时交互来源字段,
                临时交互自我字段, 临时交互窗口字段, 临时交互对端字段, 成员存在字段, 状态列表字段})
            请求.只读预期.节点组.push_back({K});
        const auto 写入 = 全局基础数据集.原子追加节点组(请求);
        已发表 = 写入.状态 == L1::已完成;
        if (!已发表) {
            撤销();
            if (写入.状态 == L1::资源失败) return {S::资源失败};
            if (写入.状态 == L1::预期不符 || 写入.状态 == L1::节点不存在 || 写入.状态 == L1::引用不存在)
                return {S::读取已变化};
            return {S::结构不一致};
        }
        const auto 回读 = 查同窗();
        const auto 已发表场景 = 获取场景(候选);
        const auto 已发表参与 = 状态服务_.获取状态(*参与初态.节点);
        if (!回读.信息 || 回读.信息->场景 != 候选 || 回读.信息->窗口副本 != 窗口
            || 回读.信息->参与交互者特征 != 场景存在->特征节点组.front()
            || !已发表场景 || std::ranges::count(已发表场景->状态节点组, *参与初态.节点) != 1
            || std::ranges::count(已发表场景->状态节点组, *窗口初态.节点) != 1
            || !已发表参与 || 已发表参与->被描述存在节点 != 候选
            || 已发表参与->来源实例特征节点 != 回读.信息->参与交互者特征
            || 已发表参与->固定准确值 != std::optional{新特征准确值{对端}}
            || 已发表参与->强时间 != 时间 || 已发表参与->被引用次数 <= 0)
            治理场景工程失败("temporary interaction published but cannot be read back");
        return 回读;
    } catch (const std::bad_alloc&) {
        撤销();
        return {S::资源失败};
    }
}

新来源子场景结果 新_场景类::建立或取得来源子场景(
    稳定编码 父场景, 稳定编码 来源) noexcept {
    using S = 新来源子场景状态;
    稳定编码 候选{};
    稳定编码 候选概念{};
    bool 已发表 = false;
    std::vector<基础联合节点快照> 撤销预期;
    const auto 读取当前写集 = [](基础节点组追加请求& 请求, std::vector<稳定编码> 节点组) {
        排序去重(节点组);
        auto 读取 = 全局基础数据集.查询节点组完整结构(节点组);
        if (读取.状态 == 基础结构操作状态::资源失败
            || 读取.状态 == 基础结构操作状态::节点不存在) return 读取.状态;
        if (读取.状态 != 基础结构操作状态::已完成 || 读取.节点组.size() != 节点组.size())
            治理场景工程失败("source scene preparation read failed");
        for (auto& 项 : 读取.节点组) {
            if (!项.快照) return 基础结构操作状态::节点不存在;
            请求.预期联合节点组.push_back(std::move(*项.快照));
        }
        return 基础结构操作状态::已完成;
    };
    const auto 回收未公开候选 = [&] {
        if (!有效(候选) || 已发表) return;
        std::lock_guard 锁(新场景互斥);
        if (!全局基础数据集.查询字段(候选, 场景身份字段).empty()
            || !全局基础数据集.查询字段(候选, 来源子场景来源字段).empty()
            || !查询父场景关系(候选).empty()) return;
        if (撤销预期.empty()) {
            基础节点组追加请求 清理;
            if (读取当前写集(清理, {候选, 候选概念}) != 基础结构操作状态::已完成)
                治理场景工程失败("unpublished source scene cleanup material unavailable");
            撤销预期 = std::move(清理.预期联合节点组);
        }
        核验场景候选未被消费(撤销预期);
        if (存在服务_.清理存在节点内容(候选) != 新存在操作状态::已完成
            || !全局基础数据集.删除节点(候选))
            治理场景工程失败("unpublished source scene cleanup failed");
        候选 = {};
    };
    try {
        std::lock_guard 锁(新场景互斥);
        const auto 已有 = 读取来源子场景(父场景, 来源);
        if (已有.状态 != S::未建立) return 已有;
        候选 = 全局基础数据集.新建节点();
        if (!有效(候选)) return {S::资源失败, {}, {}};
        const auto 存在 = 存在服务_.初始化存在节点(候选, {}, true, std::nullopt);
        if (存在.状态 != 新存在操作状态::已完成 || !存在.专属存在概念节点)
            治理场景工程失败("source scene candidate existence initialization failed");
        候选概念 = *存在.专属存在概念节点;
        基础节点组追加请求 清理预期;
        const auto 清理读取 = 读取当前写集(清理预期, {候选, 候选概念});
        if (清理读取 == 基础结构操作状态::资源失败) {
            回收未公开候选();
            return {S::资源失败, {}, {}};
        }
        if (清理读取 != 基础结构操作状态::已完成)
            治理场景工程失败("private source scene candidate disappeared");
        撤销预期 = std::move(清理预期.预期联合节点组);
        基础节点组追加请求 请求;
        请求.追加字段组 = {{候选, 场景身份字段, 场景节点类型},
            {候选, 来源子场景来源字段, 来源}};
        请求.追加外部关系组 = {{父场景, 候选, 基础外部关系类型::父子,
            场景组成子场景关系角色}};
        const auto 准备读取 = 读取当前写集(请求, {候选, 候选概念, 父场景,
            来源, 场景身份字段, 场景节点类型, 来源子场景来源字段});
        if (准备读取 != 基础结构操作状态::已完成) {
            回收未公开候选();
            return {准备读取 == 基础结构操作状态::资源失败 ? S::资源失败 : S::前提已变化, {}, {}};
        }
        const auto 写入 = 全局基础数据集.原子追加节点组(请求);
        已发表 = 写入.状态 == 基础节点组追加状态::已完成;
        auto 读回 = 读取来源子场景(父场景, 来源);
        if (读回.状态 == S::已存在) {
            if (!读回.信息) 治理场景工程失败("source scene success missing identity");
            if (读回.信息->场景节点 != 候选)
                治理场景工程失败("serialized source scene publication returned another candidate");
            读回.状态 = S::已建立;
            return 读回;
        }
        if (读回.状态 == S::资源失败 || 读回.状态 == S::前提已变化) {
            回收未公开候选();
            return 读回;
        }
        if (写入.状态 == 基础节点组追加状态::已完成)
            治理场景工程失败("published source scene cannot be read back; preserve prefix");
        if (读回.状态 != S::未建立)
            治理场景工程失败("source scene publication outcome unresolved; preserve candidate");
        回收未公开候选();
        if (写入.状态 == 基础节点组追加状态::资源失败) return {S::资源失败, {}, {}};
        if (写入.状态 == 基础节点组追加状态::预期不符
            || 写入.状态 == 基础节点组追加状态::节点不存在
            || 写入.状态 == 基础节点组追加状态::引用不存在) return {S::前提已变化, {}, {}};
        治理场景工程失败("source scene publication rejected valid request");
    } catch (const std::bad_alloc&) {
        try { 回收未公开候选(); } catch (...) { 报告治理场景工程异常(); }
        return {S::资源失败, {}, {}};
    } catch (const std::length_error&) {
        try { 回收未公开候选(); } catch (...) { 报告治理场景工程异常(); }
        return {S::资源失败, {}, {}};
    }
    catch (...) { 报告治理场景工程异常(); }
}

新场景操作状态 新_场景类::迁移子场景(
    稳定编码 场景节点,
    稳定编码 新父场景节点) noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (场景属于临时交互范围(场景节点) || 场景属于临时交互范围(新父场景节点))
            return 新场景操作状态::入口拒绝;
        if (!是场景节点(场景节点)) {
            return 新场景操作状态::场景不存在;
        }
        if (!全局基础数据集.查询字段(场景节点, 来源子场景来源字段).empty())
            return 新场景操作状态::入口拒绝;
        if (!是场景节点(新父场景节点)) {
            return 新场景操作状态::父场景不合法;
        }
        if (场景节点 == 场景树根节点_) {
            return 新场景操作状态::根场景不可操作;
        }
        if (!全局基础数据集.查询字段(场景节点, 治理所属方法字段).empty()
            && 新父场景节点 != 场景树根节点_)
            return 新场景操作状态::父场景不合法;
        if (场景节点 == 新父场景节点
            || 子场景向下可达(场景节点, 新父场景节点)) {
            return 新场景操作状态::会形成环;
        }
        const auto 原父关系 = 查询父场景关系(场景节点);
        if (原父关系.size() != 1
            || !是场景节点(原父关系.front().源节点)) {
            return 新场景操作状态::结构不一致;
        }
        if (原父关系.front().源节点 == 新父场景节点) {
            return 新场景操作状态::无变化;
        }
        return 全局基础数据集.修改关系(
            原父关系.front().编码,
            新父场景节点,
            场景节点,
            基础外部关系类型::父子,
            场景组成子场景关系角色)
            ? 新场景操作状态::已完成
            : 新场景操作状态::资源失败;
    } catch (...) {
        return 新场景操作状态::资源失败;
    }
}

新场景操作状态 新_场景类::删除空场景(
    稳定编码 场景节点) noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (场景属于临时交互范围(场景节点)) return 新场景操作状态::入口拒绝;
        if (!是场景节点(场景节点)) {
            return 新场景操作状态::场景不存在;
        }
        if (!全局基础数据集.查询字段(场景节点, 来源子场景来源字段).empty())
            return 新场景操作状态::入口拒绝;
        if (场景节点 == 场景树根节点_) {
            return 新场景操作状态::根场景不可操作;
        }
        const auto 子场景关系组 = 查询子场景关系(场景节点);
        const auto 成员字段组 = 全局基础数据集.查询字段(
            场景节点, 成员存在字段);
        const auto 状态字段组 = 全局基础数据集.查询字段(
            场景节点, 状态列表字段);
        const auto 动态字段组 = 全局基础数据集.查询字段(
            场景节点, 动态列表字段);
        if (!子场景关系组.empty() || !成员字段组.empty()
            || !状态字段组.empty() || !动态字段组.empty()
            || !读取治理引用组(场景节点).empty()) {
            return 新场景操作状态::场景非空;
        }
        for (const auto& 字段 : 全局基础数据集.查询目标字段(
            场景节点, 边界存在字段)) {
            if (字段.所属节点 != 场景节点) {
                return 新场景操作状态::存在仍被边界引用;
            }
        }
        const auto 父关系 = 查询父场景关系(场景节点);
        const auto 场景字段组 = 全局基础数据集.查询字段(
            场景节点, 场景身份字段);
        const auto 边界字段组 = 全局基础数据集.查询字段(
            场景节点, 边界存在字段);
        if (父关系.size() != 1
            || !是场景节点(父关系.front().源节点)
            || 场景字段组.size() != 1) {
            return 新场景操作状态::结构不一致;
        }
        const auto 清理状态 = 存在服务_.清理存在节点内容(场景节点);
        if (清理状态 != 新存在操作状态::已完成) {
            return 映射存在失败(清理状态);
        }
        for (const auto& 字段 : 边界字段组)
            if (!全局基础数据集.删除字段(字段.编码))
                治理场景工程失败("scene boundary deletion failed after existence cleanup");
        if (!全局基础数据集.删除关系(父关系.front().编码)
            || !全局基础数据集.删除字段(场景字段组.front().编码)
            || !全局基础数据集.删除节点(场景节点)) {
            治理场景工程失败("scene physical deletion failed after existence cleanup");
        }
        return 新场景操作状态::已完成;
    } catch (...) {
        报告治理场景工程异常();
    }
}

std::optional<新场景信息> 新_场景类::获取场景(
    稳定编码 场景节点) const noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(场景节点)) return std::nullopt;
        新场景信息 结果;
        // 1140、4202：场景的概念引用既可能是专属概念，也可能仍是存在根。
        // 两者均由存在所有者核验。专属信息损坏时不可当作空场景。
        if (const auto 专属 = 存在服务_.查询专属存在概念(场景节点)) {
            auto 存在信息 = 存在服务_.获取存在(场景节点);
            if (!存在信息 || 存在信息->专属存在概念节点 != *专属) return std::nullopt;
            结果.专属存在概念节点 = *专属;
            结果.特征节点组 = std::move(存在信息->特征节点组);
        } else {
            const auto 身份 = 存在服务_.读取存在集合成员身份(场景节点);
            if (身份.状态 != 特征概念规则状态::已完成 || 身份.存在节点 != 场景节点
                || !身份.引用存在根 || !身份.当前概念引用 || 身份.身份保护.empty()) return std::nullopt;
            结果.专属存在概念节点 = *身份.当前概念引用;
        }
        const auto 父关系 = 查询父场景关系(场景节点);
        if ((场景节点 == 场景树根节点_ && !父关系.empty())
            || (场景节点 != 场景树根节点_ && 父关系.size() != 1)) {
            return std::nullopt;
        }

        结果.节点 = 场景节点;
        if (!父关系.empty()) 结果.父场景节点 = 父关系.front().源节点;

        结果.直接成员存在组 = 查询直接成员存在(场景节点);
        结果.边界存在组 = 查询边界存在(场景节点);
        结果.直接子场景组 = 查询直接子场景(场景节点);
        结果.状态节点组 = 查询状态列表(场景节点);
        结果.动态节点组 = 查询动态列表(场景节点);
        if (用途_ == 新场景树用途::内部治理) {
            const auto 子关系 = 查询子场景关系(场景节点);
            if (子关系.size() != 结果.直接子场景组.size())
                治理场景工程失败("governance child scene list is malformed or duplicated");
            for (const auto& 关系 : 子关系) {
                if (!是场景节点(关系.目标节点)
                    || std::find(结果.直接子场景组.begin(), 结果.直接子场景组.end(), 关系.目标节点)
                        == 结果.直接子场景组.end())
                    治理场景工程失败("governance child scene cannot be read completely");
                const auto 子父关系 = 查询父场景关系(关系.目标节点);
                if (子父关系.size() != 1 || 子父关系.front().编码 != 关系.编码)
                    治理场景工程失败("governance child scene has no unique parent");
            }
            // 通用列表读取会去重/返回空；迁移必须辨别完整空表与损坏，不能漏迁。
            const auto 核验唯一列表 = [&](稳定编码 字段, const std::vector<稳定编码>& 节点组) {
                const auto 列表 = 全局基础数据集.查询字段(场景节点, 字段);
                if (列表.size() != 节点组.size()) 治理场景工程失败("governance fact list is malformed or duplicated");
                for (const auto& 项 : 列表) {
                    const auto* 节点 = std::get_if<稳定编码>(&项.内容);
                    if (!节点 || std::find(节点组.begin(), 节点组.end(), *节点) == 节点组.end())
                        治理场景工程失败("governance fact list cannot be read completely");
                    const auto 归属 = 全局基础数据集.查询目标字段(*节点, 字段);
                    if (归属.size() != 1 || 归属.front().编码 != 项.编码)
                        治理场景工程失败("governance fact has multiple scene memberships");
                }
            };
            核验唯一列表(状态列表字段, 结果.状态节点组);
            核验唯一列表(动态列表字段, 结果.动态节点组);
        }
        return 结果;
    } catch (...) {
        return std::nullopt;
    }
}

bool 新_场景类::是场景节点(稳定编码 节点) const noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        const auto 是场景结构节点 = [&](稳定编码 候选) {
            if (!结构仍存在() || !节点仍存在(候选)
                || !存在服务_.是存在节点(候选)) return false;
            const auto 类型 = 读取唯一节点字段(候选, 场景身份字段);
            return 类型 && *类型 == 场景节点类型;
        };
        if (!有效(场景树根节点_)
            || !是场景结构节点(场景树根节点_)
            || !是场景结构节点(节点)) return false;
        if (读取根用途(场景树根节点_) != 用途_)
            治理场景工程失败("scene view purpose does not match its root");

        std::set<std::uint64_t> 已访问;
        auto 当前 = 节点;
        while (当前 != 场景树根节点_) {
            if (!已访问.insert(当前.值).second) return false;
            const auto 父关系 = 查询父场景关系(当前);
            if (父关系.size() != 1
                || !是场景结构节点(父关系.front().源节点)) {
                return false;
            }
            当前 = 父关系.front().源节点;
        }
        return 查询父场景关系(场景树根节点_).empty();
    } catch (...) {
        报告治理场景工程异常();
    }
}

std::optional<新任务治理场景发布准备> 新_场景类::准备任务治理场景(
    稳定编码 父场景, const 新任务虚拟存在引用& 引用) noexcept {
    稳定编码 候选;
    bool 已初始化存在 = false;
    std::vector<基础联合节点快照> 撤销预期;
    try {
        std::lock_guard 锁(新场景互斥);
        if (用途_ != 新场景树用途::内部治理 || 获取根场景() != 父场景
            || 读取任务治理场景(引用.任务节点) || !节点仍存在(引用.任务节点)
            || !节点仍存在(引用.虚拟存在节点) || !节点仍存在(引用.状态特征节点))
            治理场景工程失败("invalid task scene preparation");
        候选 = 全局基础数据集.新建节点();
        if (!有效(候选)) return std::nullopt;
        const auto 存在 = 存在服务_.初始化存在节点(候选, {}, true, std::nullopt);
        if (存在.状态 == 新存在操作状态::资源失败
            || 存在.状态 == 新存在操作状态::专属概念失败
            || 存在.状态 == 新存在操作状态::前提已变化) {
            // 初始化存在节点失败时已自行回滚；只删除本入口新建的裸候选节点。
            const auto 裸候选 = std::exchange(候选, 稳定编码{});
            if (!全局基础数据集.删除节点(裸候选))
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"准备任务治理场景", L"候选存在初始化未完成，裸候选节点清理失败。");
            return std::nullopt;
        }
        if (存在.状态 != 新存在操作状态::已完成 || !存在.专属存在概念节点)
            治理场景工程失败("candidate scene existence preparation failed");
        已初始化存在 = true;
        基础节点组追加请求 清理快照;
        读取场景写集预期(清理快照, {候选, *存在.专属存在概念节点});
        撤销预期 = std::move(清理快照.预期联合节点组);
        基础节点组追加请求 请求;
        请求.追加字段组 = {{候选, 场景身份字段, 场景节点类型},
            {候选, 治理所属任务字段, 引用.任务节点},
            {候选, 治理所属虚拟存在字段, 引用.虚拟存在节点},
            {候选, 治理所属状态特征字段, 引用.状态特征节点}};
        请求.追加外部关系组 = {{父场景, 候选, 基础外部关系类型::父子, 场景组成子场景关系角色}};
        读取场景写集预期(请求, {父场景, 候选, 场景节点类型,
            引用.任务节点, 引用.虚拟存在节点, 引用.状态特征节点});
        const auto 封存 = 全局基础数据集.封存原子追加片段(请求);
        if (封存.状态 != 基础节点组追加状态::已完成 || !封存.片段)
            治理场景工程失败("candidate scene seal failed");
        return 新任务治理场景发布准备{std::make_shared<const 新任务治理场景发布准备::内容>(
            新任务治理场景发布准备::内容{this, 候选, *存在.专属存在概念节点, 引用, *封存.片段, 撤销预期})};
    } catch (...) {
        // 本入口从不发表场景身份；只撤销它自己准备的未挂树存在。
        if (有效(候选)) {
            // 没有取得完整快照时不能推断初始化没有留下内容；先保留现场。
            if (!已初始化存在 || 撤销预期.empty())
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"准备任务治理场景", L"候选初始化状态无法完整还原，保留现场。");
            try { 核验场景候选未被消费(撤销预期); }
            catch (...) { 报告治理场景工程异常(); }
            if (存在服务_.清理存在节点内容(候选) != 新存在操作状态::已完成)
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"准备任务治理场景", L"候选存在清理失败。");
            if (!全局基础数据集.删除节点(候选))
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"准备任务治理场景", L"候选节点清理失败。");
        }
        return std::nullopt;
    }
}

void 新_场景类::撤销未发布任务治理场景(const 新任务治理场景发布准备& 准备) noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (!准备.内容_ || 准备.内容_->所有者 != this) 治理场景工程失败("foreign scene preparation");
        const auto 场景 = 准备.内容_->场景;
        if (!节点仍存在(场景)) return;
        核验场景候选未被消费(准备.内容_->撤销预期);
        if (!全局基础数据集.查询字段(场景, 场景身份字段).empty()
            || !查询父场景关系(场景).empty()
            || !全局基础数据集.查询字段(场景, 治理所属任务字段).empty())
            治理场景工程失败("published scene cannot be rolled back");
        const auto 存在 = 存在服务_.获取存在(场景);
        if (!存在 || 存在->专属存在概念节点 != 准备.内容_->专属概念
            || 存在服务_.清理存在节点内容(场景) != 新存在操作状态::已完成
            || !全局基础数据集.删除节点(场景))
            治理场景工程失败("candidate scene rollback failed");
    } catch (...) { 报告治理场景工程异常(); }
}

特征概念规则状态 新_场景类::判断治理虚拟参与保护(
    稳定编码 scene,新治理参与者种类 kind,稳定编码 member,bool& 匹配,
    std::vector<基础联合节点快照>& 保护) const noexcept {
    using S = 特征概念规则状态;
    using B = 基础结构操作状态;
    try {
        匹配 = false;
        if (!有效(scene) || !有效(member)) return S::入口拒绝;
        if (kind != 新治理参与者种类::任务虚拟存在 && kind != 新治理参与者种类::方法虚拟存在)
            return S::规则不支持;
        const bool method = kind == 新治理参与者种类::方法虚拟存在;
        std::lock_guard 锁(新场景互斥);
        const auto root = 获取根场景();
        if (用途_ != 新场景树用途::内部治理 || !root) return S::读取接口未装配;
        if (!是场景节点(scene) || 读取组织根(scene) != root || scene == *root) return S::材料类型不相容;
        // 先由正式归属核候选资格，不能将裸编码不存在于局部组直接当作否定。
        const auto inverse = 全局基础数据集.查询目标字段(member,
            method ? 治理所属方法虚拟存在字段 : 治理所属虚拟存在字段);
        if (inverse.empty()) return S::材料类型不相容;
        if (inverse.size() != 1) return S::内部不一致;
        const auto origin = inverse.front().所属节点;
        if (!是场景节点(origin) || 读取组织根(origin) != root) return S::内部不一致;
        const auto rows = 读取治理引用组(scene);
        const auto originRows = 读取治理引用组(origin);
        const auto own = std::ranges::find_if(originRows,[&](const auto& row) {
            return row.参与节点 == member && row.种类 == kind;
        });
        if (own == originRows.end()) return S::内部不一致;
        std::set<稳定编码> ids{*root,scene,origin,member,场景身份字段,场景节点类型,根用途字段,
            所属治理场景字段,治理引用类型字段,治理引用类型,治理引用种类字段,治理参与节点字段,
            治理所属虚拟存在字段,治理所属方法虚拟存在字段};
        const auto add = [&](const auto& row) {
            if (有效(row.节点)) ids.insert(row.节点);
            ids.insert(row.参与节点);
            if (row.任务) {
                ids.insert(row.任务->任务节点);
                ids.insert(row.任务->状态特征节点);
            }
            if (row.方法) {
                ids.insert(row.方法->方法节点);
                ids.insert(row.方法->启用特征节点);
            }
            if (row.来源场景) ids.insert(*row.来源场景);
        };
        for (const auto& row : rows) add(row);
        for (const auto& row : originRows) add(row);
        auto batch = 全局基础数据集.查询节点组完整结构(std::vector<稳定编码>(ids.begin(),ids.end()));
        if (batch.状态 != B::已完成) return batch.状态 == B::资源失败 ? S::资源失败 : S::内部不一致;
        if (batch.节点组.size() != ids.size()) return S::内部不一致;
        std::vector<基础联合节点快照> proof;
        for (auto& item : batch.节点组) {
            if (!item.快照) return S::前提已变化;
            proof.push_back(std::move(*item.快照));
        }
        if (读取治理引用组(scene) != rows || 读取治理引用组(origin) != originRows) return S::前提已变化;
        const auto check = 全局基础数据集.核验联合节点预期(proof);
        if (check == 基础节点组追加状态::资源失败) return S::资源失败;
        if (check != 基础节点组追加状态::已完成) return S::前提已变化;
        匹配 = std::ranges::any_of(rows,[&](const auto& row){return row.参与节点 == member && row.种类 == kind;});
        保护 = std::move(proof);
        return S::已完成;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (...) { return S::内部不一致; }
}

特征概念规则状态 新_场景类::判断治理场景归属保护(
    稳定编码 owner,稳定编码 candidate,bool 方法场景,bool& 匹配,
    std::vector<基础联合节点快照>& 保护) const noexcept {
    using S = 特征概念规则状态;
    using B = 基础结构操作状态;
    try {
        匹配 = false;
        if (!有效(owner) || !有效(candidate)) return S::入口拒绝;
        std::lock_guard 锁(新场景互斥);
        if (用途_ != 新场景树用途::内部治理) return S::材料类型不相容;
        const auto root = 获取根场景();
        if (!root) return S::读取接口未装配;
        const auto ownerKey = 方法场景 ? 治理所属方法字段 : 治理所属任务字段;
        const auto candidateOwner = 读取唯一节点字段(candidate,ownerKey);
        if (!candidateOwner || candidate == *root) return S::材料类型不相容;
        using Row = std::array<稳定编码,4>;
        const auto get = [&](稳定编码 id) -> std::optional<Row> {
            if (方法场景) {
                const auto r = 读取方法治理场景(id);
                if (!r) return {};
                return Row{r->根场景节点,r->场景节点,r->方法引用.虚拟存在节点,r->方法引用.启用特征节点};
            }
            const auto r = 读取任务治理场景(id);
            if (!r) return {};
            return Row{r->根场景节点,r->场景节点,r->任务引用.虚拟存在节点,r->任务引用.状态特征节点};
        };
        const auto actual = get(owner);
        if (!actual) return S::值不存在;
        const auto expected = get(*candidateOwner);
        if (!expected || (*expected)[1] != candidate || (*actual)[0] != *root || (*expected)[0] != *root)
            return S::内部不一致;
        std::set<稳定编码> ids{owner,*candidateOwner,ownerKey,场景身份字段,场景节点类型,
            方法场景 ? 治理所属方法虚拟存在字段 : 治理所属虚拟存在字段,
            方法场景 ? 治理所属方法启用特征字段 : 治理所属状态特征字段};
        ids.insert(actual->begin(),actual->end());
        ids.insert(expected->begin(),expected->end());
        auto batch = 全局基础数据集.查询节点组完整结构(std::vector<稳定编码>(ids.begin(),ids.end()));
        if (batch.状态 != B::已完成) return batch.状态 == B::资源失败 ? S::资源失败 : S::内部不一致;
        if (batch.节点组.size() != ids.size()) return S::内部不一致;
        std::vector<基础联合节点快照> proof;
        for (auto& item : batch.节点组) {
            if (!item.快照) return S::前提已变化;
            proof.push_back(std::move(*item.快照));
        }
        if (get(owner) != actual || get(*candidateOwner) != expected) return S::前提已变化;
        const auto check = 全局基础数据集.核验联合节点预期(proof);
        if (check == 基础节点组追加状态::资源失败) return S::资源失败;
        if (check != 基础节点组追加状态::已完成) return S::前提已变化;
        匹配 = (*actual)[1] == candidate;
        保护 = std::move(proof);
        return S::已完成;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (...) { return S::内部不一致; }
}

std::optional<新任务治理场景信息> 新_场景类::读取任务治理场景(稳定编码 任务) const noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (用途_ != 新场景树用途::内部治理 || !获取根场景())
            治理场景工程失败("task scene reader has no governance root");
        const auto 字段组 = 全局基础数据集.查询目标字段(任务, 治理所属任务字段);
        if (字段组.empty()) return std::nullopt;
        if (字段组.size() != 1) 治理场景工程失败("task has multiple governance scenes");
        const auto 场景 = 字段组.front().所属节点;
        // 归属读取只需合法身份、直属父与三引用。状态、动态的完整性由事实读口独立核验。
        const auto 父 = 查询父场景关系(场景);
        if (场景 == 场景树根节点_ || !是场景节点(场景)
            || 父.size() != 1 || 父.front().源节点 != 场景树根节点_)
            治理场景工程失败("task governance scene parent/identity mismatch");
        const auto 归属任务 = 读取唯一节点字段(场景, 治理所属任务字段);
        const auto 虚拟 = 读取唯一节点字段(场景, 治理所属虚拟存在字段);
        const auto 特征 = 读取唯一节点字段(场景, 治理所属状态特征字段);
        if (归属任务 != 任务 || !虚拟 || !特征 || !节点仍存在(*虚拟) || !节点仍存在(*特征))
            治理场景工程失败("task governance scene ownership incomplete");
        (void)读取治理引用组(场景);
        return 新任务治理场景信息{场景树根节点_, 场景, {任务, *虚拟, *特征}};
    } catch (...) { 报告治理场景工程异常(); }
}

std::optional<新方法治理场景发布准备> 新_场景类::准备方法治理场景(
    稳定编码 父场景, const 新方法虚拟存在引用& 引用) noexcept {
    稳定编码 候选;
    std::vector<基础联合节点快照> 撤销预期;
    try {
        std::lock_guard 锁(新场景互斥);
        if (用途_ != 新场景树用途::内部治理 || 获取根场景() != 父场景
            || 读取方法治理场景(引用.方法节点) || !节点仍存在(引用.方法节点)
            || !节点仍存在(引用.虚拟存在节点) || !节点仍存在(引用.启用特征节点))
            治理场景工程失败("invalid method scene preparation");
        候选 = 全局基础数据集.新建节点();
        if (!有效(候选)) return std::nullopt;
        const auto 存在 = 存在服务_.初始化存在节点(候选, {}, true, std::nullopt);
        if (存在.状态 != 新存在操作状态::已完成 || !存在.专属存在概念节点)
            治理场景工程失败("candidate method scene existence preparation failed");
        基础节点组追加请求 清理快照;
        读取场景写集预期(清理快照, {候选, *存在.专属存在概念节点});
        撤销预期 = std::move(清理快照.预期联合节点组);
        基础节点组追加请求 请求;
        请求.追加字段组 = {{候选, 场景身份字段, 场景节点类型},
            {候选, 治理所属方法字段, 引用.方法节点},
            {候选, 治理所属方法虚拟存在字段, 引用.虚拟存在节点},
            {候选, 治理所属方法启用特征字段, 引用.启用特征节点}};
        请求.追加外部关系组 = {{父场景, 候选, 基础外部关系类型::父子, 场景组成子场景关系角色}};
        读取场景写集预期(请求, {父场景, 候选, 场景节点类型,
            引用.方法节点, 引用.虚拟存在节点, 引用.启用特征节点});
        const auto 封存 = 全局基础数据集.封存原子追加片段(请求);
        if (封存.状态 != 基础节点组追加状态::已完成 || !封存.片段)
            治理场景工程失败("candidate method scene seal failed");
        return 新方法治理场景发布准备{std::make_shared<const 新方法治理场景发布准备::内容>(
            新方法治理场景发布准备::内容{this, 候选, *存在.专属存在概念节点, 引用, *封存.片段, 撤销预期})};
    } catch (...) {
        // 只清理拥有完整快照且从未公开的候选；工程异常不会转为业务空结果。
        if (有效(候选) && !撤销预期.empty()) {
            try {
                核验场景候选未被消费(撤销预期);
                if (存在服务_.清理存在节点内容(候选) != 新存在操作状态::已完成
                    || !全局基础数据集.删除节点(候选))
                    治理场景工程失败("candidate method scene cleanup failed");
            } catch (...) { 报告治理场景工程异常(); }
        }
        报告治理场景工程异常();
    }
}

void 新_场景类::撤销未发布方法治理场景(const 新方法治理场景发布准备& 准备) noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (!准备.内容_ || 准备.内容_->所有者 != this)
            治理场景工程失败("foreign method scene preparation");
        const auto 场景 = 准备.内容_->场景;
        if (!节点仍存在(场景)) return;
        核验场景候选未被消费(准备.内容_->撤销预期);
        if (!全局基础数据集.查询字段(场景, 场景身份字段).empty()
            || !查询父场景关系(场景).empty()
            || !全局基础数据集.查询字段(场景, 治理所属方法字段).empty())
            治理场景工程失败("published method scene cannot be rolled back as candidate");
        const auto 存在 = 存在服务_.获取存在(场景);
        if (!存在 || 存在->专属存在概念节点 != 准备.内容_->专属概念
            || 存在服务_.清理存在节点内容(场景) != 新存在操作状态::已完成
            || !全局基础数据集.删除节点(场景))
            治理场景工程失败("candidate method scene rollback failed");
    } catch (...) { 报告治理场景工程异常(); }
}

std::optional<新方法治理场景信息> 新_场景类::读取方法治理场景(稳定编码 方法) const noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (用途_ != 新场景树用途::内部治理 || !获取根场景())
            治理场景工程失败("method scene reader has no governance root");
        const auto 字段组 = 全局基础数据集.查询目标字段(方法, 治理所属方法字段);
        if (字段组.empty()) return std::nullopt;
        if (字段组.size() != 1) 治理场景工程失败("method has multiple governance scenes");
        const auto 场景 = 字段组.front().所属节点;
        const auto 信息 = 获取场景(场景);
        if (!信息 || 信息->父场景节点 != 场景树根节点_ || 场景 == 场景树根节点_)
            治理场景工程失败("method governance scene parent/identity mismatch");
        const auto 归属方法 = 读取唯一节点字段(场景, 治理所属方法字段);
        const auto 虚拟 = 读取唯一节点字段(场景, 治理所属方法虚拟存在字段);
        const auto 特征字段组 = 全局基础数据集.查询字段(场景, 治理所属方法启用特征字段);
        const auto* 特征 = 特征字段组.size() == 1
            ? std::get_if<稳定编码>(&特征字段组.front().内容) : nullptr;
        if (归属方法 != 方法 || !虚拟 || !特征 || !节点仍存在(方法)
            || !节点仍存在(*虚拟) || !节点仍存在(*特征))
            治理场景工程失败("method governance scene ownership incomplete");
        (void)读取治理引用组(场景);
        return 新方法治理场景信息{场景树根节点_, 场景,
            {方法, *虚拟, *特征}, 特征字段组.front().编码};
    } catch (...) { 报告治理场景工程异常(); }
}

新场景操作状态 新_场景类::添加治理方法引用(稳定编码 场景节点,
    const 新方法虚拟存在引用& 引用, const 新方法治理对象读取接口& 读取器) noexcept {
    try {
        if (用途_ != 新场景树用途::内部治理 || !是场景节点(场景节点))
            return 新场景操作状态::入口拒绝;
        // 不持场景锁进入方法 owner，避免方法发布/回收方向的锁倒置。
        const auto 方法 = 读取器.读取方法虚拟存在引用(引用);
        if (!方法 || 方法->引用 != 引用 || !节点仍存在(方法->专属存在概念节点))
            return 新场景操作状态::入口拒绝;
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(场景节点)) return 新场景操作状态::场景不存在;
        const auto 归属 = 读取方法治理场景(引用.方法节点);
        if (!归属) return 新场景操作状态::存在不存在;
        if (归属->方法引用 != 引用) 治理场景工程失败("method reference ownership mismatch");
        for (const auto& 已有 : 读取治理引用组(场景节点)) {
            if (已有.参与节点 != 引用.虚拟存在节点) continue;
            if (已有.种类 != 新治理参与者种类::方法虚拟存在 || 已有.方法 != 引用)
                治理场景工程失败("method governance reference identity conflict");
            return 新场景操作状态::无变化;
        }
        发布治理引用({{}, 场景节点, 引用.虚拟存在节点,
            新治理参与者种类::方法虚拟存在, {}, {}, 引用});
        return 新场景操作状态::已完成;
    } catch (...) { 报告治理场景工程异常(); }
}

std::optional<新治理场景参与者> 新_场景类::读取治理参与者(稳定编码 场景节点,
    稳定编码 参与节点, const 新方法治理对象读取接口& 读取器) const noexcept {
    try {
        std::optional<治理引用记录> 记录;
        {
            std::lock_guard 锁(新场景互斥);
            if (用途_ != 新场景树用途::内部治理 || !是场景节点(场景节点)) return {};
            for (const auto& 项 : 读取治理引用组(场景节点))
                if (项.参与节点 == 参与节点) 记录 = 项;
        }
        if (!记录 || !记录->方法) return {};
        const auto 方法 = 读取器.读取方法虚拟存在引用(*记录->方法);
        std::lock_guard 锁(新场景互斥);
        // 方法回收可能在读取器等待方法锁时完成；失效快照不是损坏证据。
        if (!是场景节点(场景节点)) return {};
        bool 一致 = false;
        for (const auto& 项 : 读取治理引用组(场景节点)) if (项 == *记录) 一致 = true;
        if (!一致) return {};
        if (!方法 || 方法->引用 != *记录->方法 || !节点仍存在(方法->专属存在概念节点))
            治理场景工程失败("registered method semantic projection unavailable");
        const auto 归属 = 读取方法治理场景(方法->引用.方法节点);
        if (!归属 || 归属->方法引用 != 方法->引用)
            治理场景工程失败("registered method participant has no complete own scene");
        return 新治理场景参与者{场景节点, 参与节点, 方法->专属存在概念节点,
            新治理参与者种类::方法虚拟存在, {}, {}, 方法->引用};
    } catch (...) { 报告治理场景工程异常(); }
}

新场景操作状态 新_场景类::添加治理状态(稳定编码 场景节点, 稳定编码 状态节点,
    const 新方法治理对象读取接口& 读取器, const 概念_特征类& 概念服务) noexcept {
    try {
        if (用途_ != 新场景树用途::内部治理 || !是场景节点(场景节点))
            return 新场景操作状态::入口拒绝;
        const auto 状态 = 状态服务_.获取状态(状态节点);
        if (!状态) return 新场景操作状态::状态不存在;
        const auto 参与者 = 读取治理参与者(场景节点, 状态->被描述存在节点, 读取器);
        if (!参与者 || !参与者->方法引用) return 新场景操作状态::状态与场景不一致;
        const auto 方法 = 读取器.读取方法虚拟存在引用(*参与者->方法引用);
        if (!方法 || 方法->引用 != *参与者->方法引用) return 新场景操作状态::状态与场景不一致;
        const auto 结论 = 核验方法治理状态(*方法, *状态, 概念服务);
        if (结论 != 新场景操作状态::已完成) return 结论;
        const auto 结果 = 添加已核验状态(场景节点, 状态节点, true, {}, 方法->引用, nullptr,
            状态->来源实例特征节点);
        if (结果 == 新场景操作状态::结构不一致 || 结果 == 新场景操作状态::资源失败)
            治理场景工程失败("method governance state attachment failed");
        return 结果;
    } catch (...) { 报告治理场景工程异常(); }
}

// METHOD-LEARN-STATE：方法治理场景状态的来源特征可为启用或两个配对数特征；值域与类型根逐特征核验。
新场景操作状态 新_场景类::核验方法治理状态(const 新方法虚拟存在读回& 方法,
    const 新状态信息& 状态, const 概念_特征类& 概念服务) const {
    const auto F = 状态.来源实例特征节点;
    const auto* 值 = (状态.固定准确值 ? std::get_if<std::int64_t>(&*状态.固定准确值) : nullptr);
    if (状态.被描述存在节点 != 方法.引用.虚拟存在节点 || !方法.含方法特征(F) || !值
        || 状态.强时间.语义 != 新状态时间语义::实例绝对UTC)
        return 新场景操作状态::状态与场景不一致;
    稳定编码 类型根;
    if (F == 方法.引用.启用特征节点) {
        if (*值 != 0 && *值 != 1) return 新场景操作状态::状态与场景不一致;
        类型根 = 方法.启用特征类型概念节点;
    } else {
        if (*值 < 0) return 新场景操作状态::状态与场景不一致;
        类型根 = 方法.条件结果配对数 && F == 方法.条件结果配对数->特征节点
            ? 方法.条件结果配对数->特征类型概念节点 : 方法.已知结果配对数->特征类型概念节点;
    }
    // S保存形成时的FC，不能拿历史子FC和当前FT根直接比较编码。
    const auto 关系 = 概念服务.比较单特征概念(状态.特征类型概念节点, 状态.特征类型概念节点);
    if (关系.状态 != 特征概念规则状态::已完成)
        治理场景工程失败("method state historical feature concept read failed");
    if (关系.关系 != 单特征概念关系::同一 || 关系.特征类型根 != 类型根)
        return 新场景操作状态::状态与场景不一致;
    return 新场景操作状态::已完成;
}

新场景操作状态 新_场景类::添加治理动态(稳定编码 场景节点, 稳定编码 动态节点,
    const 新方法治理对象读取接口& 读取器, const 概念_特征类& 概念服务) noexcept {
    try {
        if (用途_ != 新场景树用途::内部治理 || !是场景节点(场景节点))
            return 新场景操作状态::入口拒绝;
        const auto 动态 = 动态服务_.获取动态(动态节点);
        if (!动态) return 新场景操作状态::动态不存在;
        稳定编码 治理特征;
        std::optional<新方法虚拟存在读回> 方法;
        if (动态->种类 == 新动态种类::动作) {
            // METHOD-LEARN-STATE：以方法虚拟存在为目标的治理动作；执行主体引用由下层按本场景引用组核验。
            if (动态->动作目标种类 != 新动作目标种类::方法虚拟存在
                || !动态->动作目标方法虚拟存在 || !动态->动作目标特征节点)
                return 新场景操作状态::动态与场景不一致;
            const auto 目标 = 读取治理参与者(场景节点, 动态->动作目标方法虚拟存在->虚拟存在节点, 读取器);
            if (!目标 || 目标->方法引用 != 动态->动作目标方法虚拟存在)
                return 新场景操作状态::动态与场景不一致;
            方法 = 读取器.读取方法虚拟存在引用(*目标->方法引用);
            if (!方法 || 方法->引用 != *目标->方法引用 || !方法->含方法特征(*动态->动作目标特征节点))
                return 新场景操作状态::动态与场景不一致;
            治理特征 = *动态->动作目标特征节点;
        } else {
            if (动态->种类 != 新动态种类::原子 || 动态->状态节点组.size() != 2)
                return 新场景操作状态::入口拒绝;
            const auto 参与者 = 读取治理参与者(场景节点, 动态->主题存在节点, 读取器);
            if (!参与者 || !参与者->方法引用) return 新场景操作状态::动态与场景不一致;
            方法 = 读取器.读取方法虚拟存在引用(*参与者->方法引用);
            if (!方法 || 方法->引用 != *参与者->方法引用)
                return 新场景操作状态::动态与场景不一致;
            const auto 前 = 状态服务_.获取状态(动态->状态节点组[0]);
            const auto 后 = 状态服务_.获取状态(动态->状态节点组[1]);
            if (!前 || !后 || 前->固定准确值 == 后->固定准确值
                || 前->强时间.纳秒 >= 后->强时间.纳秒
                || 前->来源实例特征节点 != 后->来源实例特征节点)
                return 新场景操作状态::动态与场景不一致;
            for (const auto* 状态 : {&*前, &*后})
                if (核验方法治理状态(*方法, *状态, 概念服务) != 新场景操作状态::已完成)
                    return 新场景操作状态::动态与场景不一致;
            治理特征 = 前->来源实例特征节点;
        }
        const auto 结果 = 添加已核验动态(场景节点, 动态节点, true, {}, 方法->引用, nullptr, 治理特征);
        if (结果 == 新场景操作状态::结构不一致 || 结果 == 新场景操作状态::资源失败)
            治理场景工程失败("method governance dynamic attachment failed");
        return 结果;
    } catch (...) { 报告治理场景工程异常(); }
}

void 新_场景类::回收未消费方法治理场景(const 新方法虚拟存在引用& 引用,
    const 新方法治理对象读取接口& 读取器) noexcept {
    try {
        const auto 方法 = 读取器.读取方法虚拟存在引用(引用);
        if (!方法 || 方法->引用 != 引用) 治理场景工程失败("method scene disposal owner unavailable");
        std::lock_guard 锁(新场景互斥);
        const auto 归属 = 读取方法治理场景(引用.方法节点);
        if (!归属 || 归属->方法引用 != 引用) 治理场景工程失败("method scene disposal ownership mismatch");
        const auto 信息 = 获取场景(归属->场景节点);
        const auto 参与者 = 读取治理引用组(归属->场景节点);
        if (!信息 || !信息->直接子场景组.empty() || !信息->直接成员存在组.empty()
            || !信息->边界存在组.empty() || !信息->状态节点组.empty() || !信息->动态节点组.empty()
            || !信息->特征节点组.empty() || 参与者.size() != 1 || 参与者.front().方法 != 引用
            || 有效(参与者.front().节点))
            治理场景工程失败("method scene was consumed and cannot be disposed");
        for (const auto 字段 : {治理方法字段, 治理方法虚拟存在字段, 治理方法启用特征字段}) {
            const auto 目标 = 字段 == 治理方法字段 ? 引用.方法节点
                : 字段 == 治理方法虚拟存在字段 ? 引用.虚拟存在节点 : 引用.启用特征节点;
            if (!全局基础数据集.查询目标字段(目标, 字段).empty())
                治理场景工程失败("method has external scene participants; preserve disposal batch");
        }
        基础节点组追加请求 请求;
        读取场景写集预期(请求, {归属->根场景节点, 归属->场景节点, 信息->专属存在概念节点,
            引用.方法节点, 引用.虚拟存在节点, 引用.启用特征节点});
        const auto 场景快照 = std::find_if(请求.预期联合节点组.begin(), 请求.预期联合节点组.end(),
            [&](const auto& 项) { return 项.结构.节点.编码 == 归属->场景节点; });
        if (场景快照 == 请求.预期联合节点组.end() || 场景快照->入向字段组.size() != 1
            || 场景快照->入向字段组.front().所属节点 != 信息->专属存在概念节点
            || std::get_if<稳定编码>(&场景快照->入向字段组.front().内容) == nullptr
            || std::get<稳定编码>(场景快照->入向字段组.front().内容) != 归属->场景节点
            || 场景快照->入向外部关系组.size() != 1 || !场景快照->出向外部关系组.empty())
            治理场景工程失败("method scene disposal has external references");
        const auto 概念快照 = std::find_if(请求.预期联合节点组.begin(), 请求.预期联合节点组.end(),
            [&](const auto& 项) { return 项.结构.节点.编码 == 信息->专属存在概念节点; });
        if (概念快照 == 请求.预期联合节点组.end() || 概念快照->入向字段组.size() != 1
            || 概念快照->入向字段组.front().所属节点 != 归属->场景节点
            || 概念快照->入向外部关系组.size() != 1 || !概念快照->出向外部关系组.empty())
            治理场景工程失败("method scene dedicated concept has external consumers");
        const auto& 父 = 场景快照->入向外部关系组.front();
        if (父.源节点 != 归属->根场景节点 || 父.目标节点 != 归属->场景节点
            || 父.类型 != 基础外部关系类型::父子 || 父.角色或顺序 != 场景组成子场景关系角色)
            治理场景工程失败("method scene disposal parent mismatch");
        for (const auto 字段 : {治理所属方法字段, 治理所属方法虚拟存在字段, 治理所属方法启用特征字段}) {
            const auto 字段组 = 全局基础数据集.查询字段(归属->场景节点, 字段);
            if (字段组.size() != 1) 治理场景工程失败("method scene disposal ownership changed");
            请求.删除字段关系组.push_back(字段组.front().编码);
        }
        if (全局基础数据集.原子追加节点组(请求).状态 != 基础节点组追加状态::已完成)
            治理场景工程失败("method scene disposal ownership CAS failed");
        // 归属仍在时空场景删除会拒绝；移除归属后失败必须保留现场并终止。
        if (删除空场景(归属->场景节点) != 新场景操作状态::已完成)
            治理场景工程失败("published unconsumed method scene disposal failed");
    } catch (...) { 报告治理场景工程异常(); }
}

std::vector<稳定编码> 新_场景类::查询治理参与节点(稳定编码 场景) const noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (用途_ != 新场景树用途::内部治理 || !是场景节点(场景))
            治理场景工程失败("invalid governance participant scope");
        std::vector<稳定编码> 结果;
        for (const auto& 引用 : 读取治理引用组(场景)) 结果.push_back(引用.参与节点);
        std::sort(结果.begin(), 结果.end());
        return 结果;
    } catch (...) { 报告治理场景工程异常(); }
}

新场景操作状态 新_场景类::添加治理任务引用(稳定编码 场景节点,
    const 新任务虚拟存在引用& 引用, const 新内部治理对象读取接口& 读取器) noexcept {
    try {
        if (用途_ != 新场景树用途::内部治理 || !是场景节点(场景节点))
            return 新场景操作状态::入口拒绝;
        const auto 语义 = 读取器.读取任务虚拟存在语义(引用);
        if (!语义 || 语义->状态.引用 != 引用 || !节点仍存在(语义->专属存在概念节点))
            return 新场景操作状态::入口拒绝;
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(场景节点)) return 新场景操作状态::场景不存在;
        const auto 所属任务 = 读取唯一节点字段(场景节点, 治理所属任务字段);
        if (所属任务 && *所属任务 != 引用.任务节点)
            治理场景工程失败("task scene rejects a foreign task owner");
        for (const auto& 已有 : 读取治理引用组(场景节点)) {
            if (已有.参与节点 != 引用.虚拟存在节点) continue;
            if (已有.种类 != 新治理参与者种类::任务虚拟存在 || 已有.任务 != 引用)
                治理场景工程失败("task governance reference identity conflict");
            return 新场景操作状态::无变化;
        }
        发布治理引用({{}, 场景节点, 引用.虚拟存在节点,
            新治理参与者种类::任务虚拟存在, 引用, {}});
        return 新场景操作状态::已完成;
    } catch (...) { 报告治理场景工程异常(); }
}

新场景操作状态 新_场景类::原子迁移治理状态动态(稳定编码 原场景, 稳定编码 目标场景,
    const std::vector<稳定编码>& 状态组, const std::vector<稳定编码>& 动态组,
    const 新内部治理对象读取接口& 读取器) noexcept {
    try {
        std::optional<新任务治理场景信息> 归属;
        {
            std::lock_guard 锁(新场景互斥);
            const auto 任务 = 读取唯一节点字段(目标场景, 治理所属任务字段);
            if (!任务 || 获取根场景() != 原场景 || 原场景 == 目标场景)
                治理场景工程失败("invalid governance migration scope");
            归属 = 读取任务治理场景(*任务);
            if (!归属 || 归属->场景节点 != 目标场景) 治理场景工程失败("migration target mismatch");
        }
        // 所有task回调均在场景锁外；后续持锁发布只消费值式核验材料。
        const auto 客体 = 读取治理参与者(目标场景, 归属->任务引用.虚拟存在节点, 读取器);
        if (!客体 || 客体->任务引用 != 归属->任务引用)
            治理场景工程失败("migration task participant unavailable");
        std::map<稳定编码, 新状态信息> 状态材料;
        std::map<稳定编码, 新动态信息> 动态材料;
        for (const auto 节点 : 状态组) {
            const auto 状态 = 状态服务_.获取状态(节点);
            if (!状态 || 状态->被描述存在节点 != 归属->任务引用.虚拟存在节点
                || 状态->来源实例特征节点 != 归属->任务引用.状态特征节点
                || !状态材料.emplace(节点, *状态).second)
                治理场景工程失败("migration state identity mismatch");
        }
        for (const auto 节点 : 动态组) {
            const auto 动态 = 动态服务_.获取动态(节点);
            if (!动态 || !动态材料.emplace(节点, *动态).second)
                治理场景工程失败("migration dynamic missing/duplicate");
            if (动态->种类 == 新动态种类::动作) {
                const auto 主体 = 读取治理参与者(目标场景, 动态->主题存在节点, 读取器);
                if (动态->动作目标种类 != 新动作目标种类::任务虚拟存在
                    || 动态->动作目标任务虚拟存在 != 归属->任务引用 || !主体
                    || 主体->种类 != 新治理参与者种类::现实执行主体引用
                    || 动态->动作结果组.size() != 1
                    || std::find(动态组.begin(), 动态组.end(), 动态->动作结果组.front().结果动态节点) == 动态组.end())
                    治理场景工程失败("migration action closure mismatch");
            } else if (动态->种类 != 新动态种类::原子
                || 动态->主题存在节点 != 归属->任务引用.虚拟存在节点 || 动态->状态节点组.size() != 2
                || !状态材料.contains(动态->状态节点组[0]) || !状态材料.contains(动态->状态节点组[1]))
                治理场景工程失败("migration atomic dynamic closure mismatch");
        }
        if (状态组.empty() || 动态组.empty()) 治理场景工程失败("empty migration package");
        std::lock_guard 锁(新场景互斥);
        if (读取任务治理场景(归属->任务引用.任务节点) != 归属)
            治理场景工程失败("migration ownership changed");
        基础节点组追加请求 请求;
        std::vector<稳定编码> 预期节点{原场景, 目标场景};
        std::optional<bool> 已在目标;
        const auto 收集 = [&](const std::vector<稳定编码>& 节点组, 稳定编码 列表) {
            for (const auto 节点 : 节点组) {
                const auto 挂接 = 全局基础数据集.查询目标字段(节点, 列表);
                if (挂接.size() != 1 || (挂接.front().所属节点 != 原场景 && 挂接.front().所属节点 != 目标场景))
                    治理场景工程失败("migration fact has no unique source owner");
                const bool 在目标 = 挂接.front().所属节点 == 目标场景;
                if (已在目标 && *已在目标 != 在目标) 治理场景工程失败("partly moved migration package");
                已在目标 = 在目标;
                预期节点.push_back(节点);
                if (!在目标) {
                    请求.删除字段关系组.push_back(挂接.front().编码);
                    请求.追加字段组.push_back({目标场景, 列表, 节点});
                }
            }
        };
        收集(状态组, 状态列表字段);
        收集(动态组, 动态列表字段);
        for (const auto& [节点, 信息] : 状态材料)
            if (状态服务_.获取状态(节点) != 信息) 治理场景工程失败("migration state changed before publication");
        for (const auto& [节点, 信息] : 动态材料)
            if (动态服务_.获取动态(节点) != 信息) 治理场景工程失败("migration dynamic changed before publication");
        if (*已在目标) return 新场景操作状态::无变化;
        读取场景写集预期(请求, std::move(预期节点));
        const auto 发布 = 全局基础数据集.原子追加节点组(请求);
        if (发布.状态 != 基础节点组追加状态::已完成)
            治理场景工程失败("atomic governance migration failed; no partial move permitted");
        for (const auto& [节点, 信息] : 状态材料) {
            const auto 挂接 = 全局基础数据集.查询目标字段(节点, 状态列表字段);
            if (挂接.size() != 1 || 挂接.front().所属节点 != 目标场景 || 状态服务_.获取状态(节点) != 信息)
                治理场景工程失败("migration state/count readback mismatch");
        }
        for (const auto& [节点, 信息] : 动态材料) {
            const auto 挂接 = 全局基础数据集.查询目标字段(节点, 动态列表字段);
            if (挂接.size() != 1 || 挂接.front().所属节点 != 目标场景 || 动态服务_.获取动态(节点) != 信息)
                治理场景工程失败("migration dynamic/count readback mismatch");
        }
        return 新场景操作状态::已完成;
    } catch (...) { 报告治理场景工程异常(); }
}

新场景操作状态 新_场景类::添加治理执行主体引用(稳定编码 场景节点,
    稳定编码 执行主体节点, 稳定编码 现实场景节点, const 新_场景类& 现实场景) noexcept {
    try {
        if (用途_ != 新场景树用途::内部治理 || !是场景节点(场景节点)
            || 现实场景.用途_ != 新场景树用途::普通
            || !现实场景.存在属于场景范围(现实场景节点, 执行主体节点)) return 新场景操作状态::入口拒绝;
        const auto 主体 = 存在服务_.获取存在(执行主体节点);
        if (!主体) return 新场景操作状态::入口拒绝;
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(场景节点)) return 新场景操作状态::场景不存在;
        for (const auto& 已有 : 读取治理引用组(场景节点)) {
            if (已有.参与节点 != 执行主体节点) continue;
            if (已有.种类 != 新治理参与者种类::现实执行主体引用 || 已有.来源场景 != 现实场景节点)
                治理场景工程失败("real actor governance reference identity conflict");
            return 新场景操作状态::无变化;
        }
        发布治理引用({{}, 场景节点, 执行主体节点,
            新治理参与者种类::现实执行主体引用, {}, 现实场景节点});
        return 新场景操作状态::已完成;
    } catch (...) { 报告治理场景工程异常(); }
}

std::optional<新治理场景参与者> 新_场景类::读取治理参与者(稳定编码 场景节点,
    稳定编码 参与节点, const 新内部治理对象读取接口& 读取器) const noexcept {
    try {
        std::optional<治理引用记录> 记录;
        {
            std::lock_guard 锁(新场景互斥);
            if (用途_ != 新场景树用途::内部治理 || !是场景节点(场景节点)) return {};
            for (const auto& 项 : 读取治理引用组(场景节点))
                if (项.参与节点 == 参与节点) 记录 = 项;
        }
        if (!记录 || 记录->方法) return {};
        稳定编码 概念;
        if (记录->任务) {
            const auto 语义 = 读取器.读取任务虚拟存在语义(*记录->任务);
            if (!语义 || 语义->状态.引用 != *记录->任务 || !节点仍存在(语义->专属存在概念节点))
                治理场景工程失败("registered task semantic projection unavailable");
            概念 = 语义->专属存在概念节点;
        } else {
            const auto 主体 = 存在服务_.获取存在(参与节点);
            if (!主体) 治理场景工程失败("registered real actor unavailable");
            概念 = 主体->专属存在概念节点;
        }
        // 回调之后只重读正式引用，不在场景锁内重入任务owner。
        std::lock_guard 锁(新场景互斥);
        bool 一致 = false;
        for (const auto& 项 : 读取治理引用组(场景节点)) if (项 == *记录) 一致 = true;
        if (!一致) 治理场景工程失败("governance participant changed during read");
        return 新治理场景参与者{场景节点, 参与节点, 概念, 记录->种类,
            记录->任务, 记录->来源场景};
    } catch (...) { 报告治理场景工程异常(); }
}

新场景操作状态 新_场景类::添加治理状态(稳定编码 场景节点, 稳定编码 状态节点,
    const 新内部治理对象读取接口& 读取器) noexcept {
    try {
        if (用途_ != 新场景树用途::内部治理 || !是场景节点(场景节点)) return 新场景操作状态::入口拒绝;
        const auto 状态 = 状态服务_.获取状态(状态节点);
        if (!状态) return 新场景操作状态::状态不存在;
        const auto 参与者 = 读取治理参与者(场景节点, 状态->被描述存在节点, 读取器);
        if (!参与者 || !参与者->任务引用)
            return 新场景操作状态::状态与场景不一致;
        // 回调任务owner在场景锁外；锁内只使用值式身份复核自身组织。
        const auto 特征组 = 读取器.读取任务虚拟存在特征组(*参与者->任务引用);
        // TASK-STATE-CAUSAL 切片2：来源实例特征可为任务状态、服务值或本任务因素特征。
        if (!特征组 || 特征组->引用 != *参与者->任务引用
            || !特征组->含任务特征(状态->来源实例特征节点))
            return 新场景操作状态::状态与场景不一致;
        const auto 结果 = 添加已核验状态(场景节点, 状态节点, true,
            新任务虚拟存在特征引用{特征组->引用, 状态->来源实例特征节点});
        if (结果 == 新场景操作状态::结构不一致 || 结果 == 新场景操作状态::资源失败)
            治理场景工程失败("governance state attachment failed");
        return 结果;
    } catch (...) { 报告治理场景工程异常(); }
}

新场景操作状态 新_场景类::添加治理动态(稳定编码 场景节点, 稳定编码 动态节点,
    const 新内部治理对象读取接口& 读取器) noexcept {
    try {
        if (用途_ != 新场景树用途::内部治理 || !是场景节点(场景节点)) return 新场景操作状态::入口拒绝;
        const auto 动态 = 动态服务_.获取动态(动态节点);
        治理分段计时::记(L"挂接读取动态",动态节点.值);
        if (!动态) return 新场景操作状态::动态不存在;
        std::optional<新任务虚拟存在特征引用> 治理特征;
        if (动态->种类 == 新动态种类::动作) {
            if (动态->动作目标种类 != 新动作目标种类::任务虚拟存在
                || !动态->动作目标任务虚拟存在 || !动态->动作目标特征节点)
                return 新场景操作状态::动态与场景不一致;
            const auto 主体 = 读取治理参与者(场景节点, 动态->主题存在节点, 读取器);
            const auto 目标 = 读取治理参与者(场景节点, 动态->动作目标任务虚拟存在->虚拟存在节点, 读取器);
            if (!主体 || 主体->种类 != 新治理参与者种类::现实执行主体引用 || !目标
                || 目标->任务引用 != 动态->动作目标任务虚拟存在)
                return 新场景操作状态::动态与场景不一致;
            // 实际目标F可为状态或服务值；任务三字段引用中的stateF保持原义。
            const auto 特征组 = 读取器.读取任务虚拟存在特征组(*目标->任务引用);
            if (!特征组 || 特征组->引用 != *目标->任务引用
                || (*动态->动作目标特征节点 != 特征组->状态.特征节点
                    && (!特征组->服务值 || *动态->动作目标特征节点 != 特征组->服务值->特征节点)))
                return 新场景操作状态::动态与场景不一致;
            治理特征 = 新任务虚拟存在特征引用{特征组->引用, *动态->动作目标特征节点};
        } else {
            if (动态->种类 != 新动态种类::原子) return 新场景操作状态::入口拒绝;
            const auto 目标 = 读取治理参与者(场景节点, 动态->主题存在节点, 读取器);
            治理分段计时::记(L"挂接读取参与者",动态节点.值);
            if (!目标 || !目标->任务引用) return 新场景操作状态::动态与场景不一致;
            const auto 特征组 = 读取器.读取任务虚拟存在特征组(*目标->任务引用);
            if (!特征组 || 特征组->引用 != *目标->任务引用 || 动态->状态节点组.size() != 2)
                return 新场景操作状态::动态与场景不一致;
            治理分段计时::记(L"挂接读取任务特征",动态节点.值);
            const auto 前 = 状态服务_.获取状态(动态->状态节点组[0]);
            const auto 后 = 状态服务_.获取状态(动态->状态节点组[1]);
            治理分段计时::记(L"挂接读取前后态",动态节点.值);
            if (!前 || !后 || 前->被描述存在节点 != 特征组->引用.虚拟存在节点
                || 后->被描述存在节点 != 前->被描述存在节点
                || 后->来源实例特征节点 != 前->来源实例特征节点
                || (前->来源实例特征节点 != 特征组->状态.特征节点
                    && (!特征组->服务值 || 前->来源实例特征节点 != 特征组->服务值->特征节点)))
                return 新场景操作状态::动态与场景不一致;
            治理特征 = 新任务虚拟存在特征引用{特征组->引用, 前->来源实例特征节点};
        }
        const auto 结果 = 添加已核验动态(场景节点, 动态节点, true, 治理特征);
        if (结果 == 新场景操作状态::结构不一致 || 结果 == 新场景操作状态::资源失败)
            治理场景工程失败("governance dynamic attachment failed");
        return 结果;
    } catch (...) { 报告治理场景工程异常(); }
}

bool 新_场景类::属于内部治理组织(稳定编码 节点) const noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (!节点仍存在(节点)) return false;
        if (!结构仍存在()) 治理场景工程失败("scene classification schema unavailable");
        const auto 是治理场景 = [&](稳定编码 候选) {
            const auto 根 = 读取组织根(候选);
            return 根 && 读取根用途(*根) == 新场景树用途::内部治理;
        };
        if (是治理场景(节点)) return true;
        for (const auto 字段 : {治理所属虚拟存在字段, 治理所属状态特征字段}) {
            for (const auto& 引用 : 全局基础数据集.查询目标字段(节点, 字段)) {
                bool 已核验 = false;
                for (const auto& 参与者 : 读取治理引用组(引用.所属节点))
                    if (参与者.任务 && !有效(参与者.节点)
                        && (参与者.任务->虚拟存在节点 == 节点 || 参与者.任务->状态特征节点 == 节点)) 已核验 = true;
                if (!已核验)
                    治理场景工程失败("governance owner classification mismatch");
                return true;
            }
        }
        for (const auto 字段 : {治理所属方法虚拟存在字段, 治理所属方法启用特征字段}) {
            for (const auto& 引用 : 全局基础数据集.查询目标字段(节点, 字段)) {
                bool 已核验 = false;
                for (const auto& 参与者 : 读取治理引用组(引用.所属节点))
                    if (参与者.方法 && !有效(参与者.节点)
                        && (参与者.方法->虚拟存在节点 == 节点 || 参与者.方法->启用特征节点 == 节点)) 已核验 = true;
                if (!已核验) 治理场景工程失败("method owner classification mismatch");
                return true;
            }
        }
        for (const auto 字段 : {治理虚拟存在字段, 治理状态特征字段}) {
            const auto 来源 = 全局基础数据集.查询字段引用节点结构(节点, 字段);
            if (来源.状态 != 基础结构操作状态::已完成)
                治理场景工程失败("governance classification reference read failed");
            for (const auto& 结构 : 来源.来源节点组) {
                const auto 引用 = 解析治理引用(结构);
                if (!引用.任务) 治理场景工程失败("invalid governance task classification reference");
                return true;
            }
        }
        for (const auto 字段 : {治理方法虚拟存在字段, 治理方法启用特征字段}) {
            const auto 来源 = 全局基础数据集.查询字段引用节点结构(节点, 字段);
            if (来源.状态 != 基础结构操作状态::已完成)
                治理场景工程失败("method classification reference read failed");
            for (const auto& 结构 : 来源.来源节点组) {
                const auto 引用 = 解析治理引用(结构);
                if (!引用.方法) 治理场景工程失败("invalid governance method classification reference");
                return true;
            }
        }
        for (const auto 列表 : {状态列表字段, 动态列表字段}) {
            const auto 挂接 = 全局基础数据集.查询目标字段(节点, 列表);
            if (挂接.size() > 1) 治理场景工程失败("state or dynamic has multiple scene owners");
            if (!挂接.empty() && 是治理场景(挂接.front().所属节点)) return true;
        }
        // 场景自身的特征仍由存在owner持有；不把共享概念或执行主体归入治理实例。
        for (const auto& 字段 : 全局基础数据集.查询目标字段(场景节点类型, 场景身份字段)) {
            if (!是治理场景(字段.所属节点)) continue;
            const auto 信息 = 存在服务_.获取存在(字段.所属节点);
            if (!信息) 治理场景工程失败("governance scene feature holder unavailable");
            if (std::find(信息->特征节点组.begin(), 信息->特征节点组.end(), 节点) != 信息->特征节点组.end()) return true;
        }
        return false;
    } catch (...) { 报告治理场景工程异常(); }
}

新场景成员建立结果 新_场景类::建立成员存在(
    稳定编码 场景节点,
    const 新存在建立请求& 请求,
    const 新状态强时间& 初始状态时间) noexcept {
    新场景成员建立结果 结果;
    try {
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(场景节点)) {
            结果.状态 = 新场景操作状态::场景不存在;
            return 结果;
        }
        if (请求.父存在节点) {
            const auto 父场景 = 查询所属场景(*请求.父存在节点);
            if (!父场景 || *父场景 != 场景节点) {
                结果.状态 = 新场景操作状态::存在已属于其它场景;
                return 结果;
            }
        }
        const auto 节点 = 全局基础数据集.新建节点();
        if (!有效(节点)) {
            结果.状态 = 新场景操作状态::资源失败;
            return 结果;
        }
        const auto 成员字段 = 全局基础数据集.添加字段节点(
            场景节点, 成员存在字段, 节点);
        if (!有效(成员字段)) {
            (void)全局基础数据集.删除节点(节点);
            结果.状态 = 新场景操作状态::资源失败;
            return 结果;
        }
        auto 存在结果 = 存在服务_.初始化存在节点(
            节点, 请求, false, 初始状态时间);
        if (存在结果.状态 != 新存在操作状态::已完成) {
            (void)全局基础数据集.删除字段(成员字段);
            (void)全局基础数据集.删除节点(节点);
            结果.状态 = 映射存在失败(存在结果.状态);
            return 结果;
        }
        结果.状态 = 新场景操作状态::已完成;
        结果.存在节点 = 节点;
        结果.专属存在概念节点 = 存在结果.专属存在概念节点;
        结果.初始状态节点组 = std::move(存在结果.初始状态节点组);
        for (std::size_t i = 0; i < 结果.初始状态节点组.size(); ++i) {
            const auto 状态节点 = 结果.初始状态节点组[i];
            const auto 挂接状态 = 添加状态(场景节点, 状态节点);
            if (挂接状态 != 新场景操作状态::已完成
                && 挂接状态 != 新场景操作状态::无变化) {
                for (std::size_t j = i; j < 结果.初始状态节点组.size(); ++j) {
                    (void)状态服务_.删除状态(结果.初始状态节点组[j]);
                }
                结果.初始状态节点组.resize(i);
                结果.状态 = 新场景操作状态::存在已建立但状态挂接未完成;
                return 结果;
            }
        }
        return 结果;
    } catch (...) {
        结果.状态 = 新场景操作状态::资源失败;
        return 结果;
    }
}

新场景成员建立结果 新_场景类::建立区间成员存在(
    稳定编码 场景节点,
    const 新场景区间成员建立请求& 请求) noexcept {
    新场景成员建立结果 结果;
    稳定编码 已建节点{};
    稳定编码 已建成员字段{};
    bool 已初始化存在 = false;
    try {
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(场景节点)) {
            结果.状态 = 新场景操作状态::场景不存在;
            return 结果;
        }
        if (请求.父存在节点) {
            const auto 父场景 = 查询所属场景(*请求.父存在节点);
            if (!父场景 || *父场景 != 场景节点) {
                结果.状态 = 新场景操作状态::存在已属于其它场景;
                return 结果;
            }
        }

        已建节点 = 全局基础数据集.新建节点();
        if (!有效(已建节点)) {
            结果.状态 = 新场景操作状态::资源失败;
            return 结果;
        }
        已建成员字段 = 全局基础数据集.添加字段节点(
            场景节点, 成员存在字段, 已建节点);
        if (!有效(已建成员字段)) {
            (void)全局基础数据集.删除节点(已建节点);
            已建节点 = {};
            结果.状态 = 新场景操作状态::资源失败;
            return 结果;
        }

        新存在建立请求 空请求;
        空请求.父存在节点 = 请求.父存在节点;
        const auto 存在结果 = 存在服务_.初始化存在节点(
            已建节点, 空请求, true, std::nullopt);
        if (存在结果.状态 != 新存在操作状态::已完成
            || !存在结果.专属存在概念节点) {
            (void)全局基础数据集.删除字段(已建成员字段);
            (void)全局基础数据集.删除节点(已建节点);
            已建成员字段 = {};
            已建节点 = {};
            结果.状态 = 映射存在失败(存在结果.状态);
            return 结果;
        }
        已初始化存在 = true;

        for (const auto& 初始特征 : 请求.初始特征组) {
            const auto 添加 = 存在服务_.添加特征区间值(
                已建节点, 初始特征.特征概念节点, 初始特征.区间值);
            if (添加.状态 == 新存在操作状态::已完成
                && 添加.特征节点 && !添加.状态结果) {
                continue;
            }
            const auto 清理 = 删除成员存在(场景节点, 已建节点);
            if (清理 == 新场景操作状态::已完成) {
                已建节点 = {};
                已建成员字段 = {};
                已初始化存在 = false;
            }
            结果.状态 = 清理 == 新场景操作状态::已完成
                ? 映射存在失败(添加.状态)
                : 新场景操作状态::结构不一致;
            return 结果;
        }

        结果.状态 = 新场景操作状态::已完成;
        结果.存在节点 = 已建节点;
        结果.专属存在概念节点 = 存在结果.专属存在概念节点;
        return 结果;
    } catch (...) {
        if (有效(已建节点)) {
            if (已初始化存在) {
                (void)删除成员存在(场景节点, 已建节点);
            } else {
                if (有效(已建成员字段)) {
                    (void)全局基础数据集.删除字段(已建成员字段);
                }
                (void)全局基础数据集.删除节点(已建节点);
            }
        }
        结果.状态 = 新场景操作状态::资源失败;
        return 结果;
    }
}

新场景操作状态 新_场景类::迁移成员存在(
    稳定编码 存在节点,
    稳定编码 目标场景节点) noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (用途_ == 新场景树用途::普通 && 属于内部治理组织(存在节点))
            return 新场景操作状态::入口拒绝;
        if (!存在服务_.是存在节点(存在节点) || 是场景节点(存在节点)) {
            return 新场景操作状态::存在不存在;
        }
        if (!是场景节点(目标场景节点)) {
            return 新场景操作状态::场景不存在;
        }
        const auto 原场景 = 查询所属场景(存在节点);
        if (!原场景) return 新场景操作状态::结构不一致;
        if (场景属于临时交互范围(*原场景) || 场景属于临时交互范围(目标场景节点))
            return 新场景操作状态::入口拒绝;
        if (*原场景 == 目标场景节点) return 新场景操作状态::无变化;
        if (!全局基础数据集.查询字段(存在节点, 局部对象来源字段).empty())
            return 新场景操作状态::入口拒绝;
        // 1150 §5第2项：已有状态或动态不阻止迁移，已挂接的状态与动态留在原发生场景。
        // 坐标步骤：当前代码没有绝对坐标特征类型，无需置空/写入（INTERACTION-SCENE-LAYERING Q5=A）。

        const auto 原字段组 = 全局基础数据集.查询目标字段(
            存在节点, 成员存在字段);
        if (原字段组.size() != 1
            || 原字段组.front().所属节点 != *原场景) {
            return 新场景操作状态::结构不一致;
        }
        const auto 新字段 = 全局基础数据集.添加字段节点(
            目标场景节点, 成员存在字段, 存在节点);
        if (!有效(新字段)) return 新场景操作状态::资源失败;
        if (!全局基础数据集.删除字段(原字段组.front().编码)) {
            (void)全局基础数据集.删除字段(新字段);
            return 新场景操作状态::资源失败;
        }
        return 新场景操作状态::已完成;
    } catch (...) {
        return 新场景操作状态::资源失败;
    }
}

新场景操作状态 新_场景类::删除成员存在(
    稳定编码 场景节点,
    稳定编码 存在节点) noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(场景节点)) return 新场景操作状态::场景不存在;
        if (!存在服务_.是存在节点(存在节点) || 是场景节点(存在节点)) {
            return 新场景操作状态::存在不存在;
        }
        // 局部声明及其身份由接收来源持有，通用成员清理不能拆开。
        if (!全局基础数据集.查询字段(存在节点, 局部对象来源字段).empty())
            return 新场景操作状态::入口拒绝;
        const auto 字段组 = 全局基础数据集.查询目标字段(
            存在节点, 成员存在字段);
        if (字段组.size() != 1 || 字段组.front().所属节点 != 场景节点) {
            return 新场景操作状态::结构不一致;
        }
        if (!存在服务_.查询直接子存在(存在节点).empty()) {
            return 新场景操作状态::存在仍有子存在;
        }
        if (!全局基础数据集.查询目标字段(
            存在节点, 边界存在字段).empty()) {
            return 新场景操作状态::存在仍被边界引用;
        }
        if (!状态服务_.按存在查询状态(存在节点).empty()) {
            return 新场景操作状态::存在仍被状态引用;
        }
        if (!动态服务_.按主题查询动态(存在节点).empty()) {
            return 新场景操作状态::存在仍被动态引用;
        }
        const auto 清理状态 = 存在服务_.清理存在节点内容(存在节点);
        if (清理状态 != 新存在操作状态::已完成) {
            return 映射存在失败(清理状态);
        }
        if (!全局基础数据集.删除字段(字段组.front().编码)
            || !全局基础数据集.删除节点(存在节点))
            治理场景工程失败("member physical deletion failed after existence cleanup");
        return 新场景操作状态::已完成;
    } catch (...) {
        报告治理场景工程异常();
    }
}

std::optional<稳定编码> 新_场景类::查询所属场景(
    稳定编码 存在节点) const noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (!存在服务_.是存在节点(存在节点)) return std::nullopt;
        if (是场景节点(存在节点)) return std::nullopt;
        const auto 字段组 = 全局基础数据集.查询目标字段(
            存在节点, 成员存在字段);
        if (字段组.size() != 1 || !是场景节点(字段组.front().所属节点)) {
            return std::nullopt;
        }
        return 字段组.front().所属节点;
    } catch (...) {
        return std::nullopt;
    }
}

std::optional<稳定编码> 新_场景类::查询父场景(
    稳定编码 场景节点) const noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(场景节点)) return std::nullopt;
        const auto 关系组 = 查询父场景关系(场景节点);
        if (关系组.empty() && 场景节点 == 场景树根节点_) return std::nullopt;
        return 关系组.size() == 1 && 是场景节点(关系组.front().源节点)
            ? std::optional<稳定编码>{关系组.front().源节点}
            : std::nullopt;
    } catch (...) {
        return std::nullopt;
    }
}

std::vector<稳定编码> 新_场景类::查询直接子场景(
    稳定编码 场景节点) const noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        std::vector<稳定编码> 结果;
        if (!是场景节点(场景节点)) return 结果;
        for (const auto& 关系 : 查询子场景关系(场景节点)) {
            if (!是场景节点(关系.目标节点)) return {};
            结果.push_back(关系.目标节点);
        }
        排序去重(结果);
        return 结果;
    } catch (...) {
        return {};
    }
}

std::vector<稳定编码> 新_场景类::查询直接成员存在(
    稳定编码 场景节点) const noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (场景属于临时交互范围(场景节点)) return {};
        std::vector<稳定编码> 结果;
        if (!是场景节点(场景节点)) return 结果;
        for (const auto& 字段 : 全局基础数据集.查询字段(
            场景节点, 成员存在字段)) {
            const auto* 存在节点 = std::get_if<稳定编码>(&字段.内容);
            if (!存在节点 || !存在服务_.是存在节点(*存在节点)
                || 是场景节点(*存在节点)) return {};
            结果.push_back(*存在节点);
        }
        排序去重(结果);
        return 结果;
    } catch (...) {
        return {};
    }
}

新场景范围成员读取结果 新_场景类::读取本树范围成员完整() const noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        auto 范围 = 读取指定场景范围完整(场景树根节点_);
        return {范围.状态, 范围.根场景节点,
            std::move(范围.场景成员组), std::move(范围.范围成员存在组)};
    } catch (...) { 报告场景范围成员读取工程异常(); }
}

新指定场景范围读取结果 新_场景类::读取指定场景范围完整(稳定编码 起始场景) const noexcept {
    return 读取指定场景范围实现(起始场景, nullptr);
}

// 4202 §3.2。限定于同一工作存在、同一前提出现和同一抽象分支。
// 不从场景成员总数、名称或现实实例推定成员资格。
抽象整体状态 新_场景类::读取计量范围来源(稳定编码 场景,稳定编码 范围,稳定编码 工作,
    std::vector<整体来源定位>& out,std::vector<基础联合节点快照>& proof) const {
    using S=抽象整体状态;
    using R=新场景范围成员读取状态;
    if (!有效(场景)||!有效(范围)||!有效(工作)||场景==场景树根节点_||!out.empty()) return S::拒绝;
    auto batch=读取指定场景范围保护(场景);
    const auto& r=batch.范围;
    if (r.状态==R::资源失败) return S::资源失败;
    if (r.状态==R::读取已变化) return S::前提变化;
    if (r.状态==R::结构不一致) return S::结构不一致;
    if (r.状态!=R::已完成||r.根场景节点!=场景树根节点_||!r.直接父场景节点) return S::拒绝;
    const auto host=std::ranges::find(r.场景成员组,场景,&新场景范围成员项::场景节点);
    if (host==r.场景成员组.end()||std::ranges::count(host->直接成员存在组,工作)!=1) return S::拒绝;
    const auto& all=batch.完整保护;
    const auto pos=std::ranges::find_if(all,[&](const auto& p){return p.结构.节点.编码==场景;});
    if (pos==all.end()) return S::结构不一致;
    std::vector<整体来源定位> rows;
    for (const auto& e:场景层级关系组(pos->出向外部关系组)) {
        if (e.源节点!=场景) return S::结构不一致;
        if (范围!=场景 && 范围!=e.目标节点) continue;
        const auto i=std::ranges::find_if(all,[&](const auto& p){return p.结构.节点.编码==e.目标节点;});
        if (i==all.end()) return S::结构不一致;
        整体来源定位 row{e.目标节点};
        for (const auto& field:i->结构.字段组) {
            auto* slot=field.字段节点==抽象结果宿主 ? &row.工作 :
                field.字段节点==抽象来源消息 ? &row.消息 :
                field.字段节点==抽象来源前提 ? &row.前提 :
                field.字段节点==抽象建立调用 ? &row.首次调用 : nullptr;
            if (!slot) continue;
            const auto* id=std::get_if<稳定编码>(&field.内容);
            if (!id||!有效(*id)||有效(*slot)) return S::结构不一致;
            *slot=*id;
        }
        // 未标明的子场景不能静默略去，也不能借它取得写入范围。
        if (!有效(row.工作)||!有效(row.消息)||!有效(row.前提)||!有效(row.首次调用)
            ||row.工作==工作) return S::未绑定;
        rows.push_back(row);
    }
    if (rows.empty()||(范围!=场景 && rows.size()!=1)) return S::未绑定;
    const auto s=抽象材料加工::合并保护(proof,std::move(batch.完整保护));
    if (s==S::已读取) out=std::move(rows);
    return s;
}

bool 新_场景类::核对直属整体范围(稳定编码 场景, const std::vector<稳定编码>& 已选,
    const std::vector<基础联合节点快照>& 保护) {
    // 只核完整性。不从邻接关系推定使用资格，不从场景树自动添入其他组。
    const auto p=std::ranges::find_if(保护,[&](const auto& n){return n.结构.节点.编码==场景;});
    if (p==保护.end() || 已选.empty()) return false;
    const auto edges=场景层级关系组(p->出向外部关系组);
    if (edges.size()!=已选.size()) return false;
    std::set<稳定编码> remaining(已选.begin(),已选.end());
    for (const auto& edge:edges)
        if (edge.源节点!=场景 || !remaining.erase(edge.目标节点)) return false;
    return remaining.empty();
}

抽象整体读回 新_场景类::读取抽象整体(const 整体依据& q,
    std::optional<稳定编码> 续用,std::int64_t 需分辨,
    std::vector<基础联合节点快照>& 保护) const {
    using S=抽象整体状态;
    using R=新场景范围成员读取状态;
    using A=基础节点组追加状态;
    if (需分辨<0 || 需分辨>q.总数 || (续用 && !有效(*续用))
        || q.场景==场景树根节点_ || 保护.empty()) return {};
    std::vector<基础联合节点快照> 根保护;
    const auto 根=新_全局根类::完整读回(&根保护);
    for (auto& n:根保护) 保护.push_back(std::move(n));
    if (根.状态==全局根操作状态::资源失败) return {S::资源失败};
    if (根.状态!=全局根操作状态::已完成) return {S::结构不一致};
    if (std::ranges::none_of(根.挂接组,[&](const auto& r){
        return r.登记键==static_cast<std::int64_t>(世界类型登记键::抽象) && r.世界根节点==场景树根节点_;
    })) return {};
    auto 范围=读取指定场景范围保护(q.场景);
    const auto& r=范围.范围;
    if (r.状态==R::资源失败) return {S::资源失败};
    if (r.状态==R::读取已变化) return {S::前提变化};
    if (r.状态==R::结构不一致) return {S::结构不一致};
    if (r.状态!=R::已完成 || r.根场景节点!=场景树根节点_ || !r.直接父场景节点) return {};
    const auto it=std::ranges::find(r.场景成员组,q.场景,&新场景范围成员项::场景节点);
    if (it==r.场景成员组.end()) return {S::结构不一致};
    const auto& 本地=it->直接成员存在组;
    if (!std::binary_search(本地.begin(),本地.end(),q.工作)) return {};
    const auto& 快照=范围.完整保护;
    const auto 取快照=[&](稳定编码 n)->const 基础联合节点快照& {
        const auto i=std::ranges::lower_bound(快照,n.值,{},[](const auto& x){return x.结构.节点.编码.值;});
        if (i==快照.end() || i->结构.节点.编码!=n) throw std::logic_error("missing local object");
        return *i;
    };
    const auto 取=[&](稳定编码 n,稳定编码 key)->const 基础字段内容* {
        const 基础字段内容* value=nullptr;
        for (const auto& f:取快照(n).结构.字段组) if (f.字段节点==key) {
            if (value) throw std::logic_error("duplicate abstract binding");
            value=&f.内容;
        }
        return value;
    };
    const auto 引用=[&](稳定编码 n,稳定编码 key) {
        const auto* p=取(n,key);
        if (!p) return 稳定编码{};
        const auto* id=std::get_if<稳定编码>(p);
        if (!id || !有效(*id)) throw std::logic_error("invalid abstract reference");
        return *id;
    };
    抽象整体读回 out{S::未绑定};
    // 结果引用指向整体本身。沿工作节点的入向绑定找唯一视角，不能按同类或同量猜测。
    const 新场景范围成员项* 内部=nullptr;
    for (const auto& edge:取快照(q.工作).入向字段组) {
        if (edge.字段节点!=抽象结果宿主) continue;
        const auto n=edge.所属节点;
        const auto 子=std::ranges::find(r.场景成员组,n,&新场景范围成员项::场景节点);
        if (内部 || n==q.场景 || 子==r.场景成员组.end() || 引用(n,抽象结果宿主)!=q.工作
            || 取(n,抽象成员归属)) return {S::结构不一致};
        const auto& 视角=取快照(n);
        const auto 父=场景层级关系组(视角.入向外部关系组);
        if (父.size()!=1 || 父.front().源节点!=q.场景 ||
            std::ranges::any_of(视角.入向字段组,[](const auto& f){return f.字段节点==成员存在字段;}))
            return {S::结构不一致};
        const auto* pos=取(n,抽象作用位置);
        if (!pos || 引用(n,抽象来源消息)!=q.消息 || 引用(n,抽象来源前提)!=q.前提
            || *pos!=基础字段内容{基础值{std::vector<std::int64_t>{q.假设,q.量化,q.归类}}}) return {};
        内部=&*子;
        out.整体=n;
        out.首次调用=引用(n,抽象建立调用);
        if (!有效(out.首次调用)) return {S::结构不一致};
    }
    const auto 工作=存在服务_.获取存在(q.工作);
    if (!工作) return {S::前提变化};
    auto& fs=存在服务_.特征服务_;
    for (const auto f:工作->特征节点组) {
        const auto t=fs.读取当前特征类型(f);
        if (t.状态!=新特征类型读取状态::已读取 || !t.特征类型根) return {S::前提变化};
        if (t.特征类型根!=q.结果类型) continue;
        if (有效(out.引用特征)) return {S::结构不一致};
        out.引用特征=f;
    }
    if (有效(q.已冻结引用) && out.引用特征!=q.已冻结引用) return {S::前提变化};
    if (!有效(out.整体) && 有效(out.引用特征) && !有效(q.已冻结引用)) return {};
    if (有效(out.整体)) {
        if (!有效(out.引用特征)) return {S::结构不一致};
        // 零特征引用存在根。后来取得个体特征并派生专属概念，不改变原成员身份。
        const auto 核对象=[&](稳定编码 n) {
            using C=特征概念规则状态;
            auto e=存在服务_.读取存在集合成员身份(n);
            if (e.状态==C::资源失败) return S::资源失败;
            if (e.状态==C::前提已变化 || e.状态==C::值不存在) return S::前提变化;
            if (e.状态!=C::已完成 || e.存在节点!=n || !e.当前概念引用 || e.身份保护.empty()
                || e.引用存在根!=(*e.当前概念引用==q.存在根)) return S::结构不一致;
            // 本次独立构造不产生组成父边。整体仅有场景父边，个体只取成员归属。
            for (const auto& 边:取快照(n).入向外部关系组)
                if (边.类型==基础外部关系类型::父子 && 边.角色或顺序!=场景组成子场景关系角色)
                    return S::结构不一致;
            for (auto& x:e.身份保护) 保护.push_back(std::move(x));
            return S::已读取;
        };
        if (!内部) return {S::结构不一致};
        const auto 整体状态=核对象(out.整体);
        if (整体状态!=S::已读取) return {整体状态};
        // 内部场景可以为空，也可包含其它描述对象。只取明确绑定到本整体的个体。
        const auto& 本组=内部->直接成员存在组;

        for (const auto n:本组) if (引用(n,抽象成员归属)==out.整体) {
            if (n==q.工作 || n==out.整体 || 引用(n,抽象成员类别)!=q.类别
                || !有效(引用(n,抽象建立调用)) || 取(n,抽象结果宿主))
                return {S::结构不一致};
            const auto 成员状态=核对象(n);
            if (成员状态!=S::已读取) return {成员状态};
            out.成员.push_back(n);
        }
        if (out.成员.size()>static_cast<std::size_t>(q.总数) ||
            !抽象材料加工::核对成员(out.整体,out.成员,快照,抽象成员归属)) return {S::结构不一致};
        std::vector<稳定编码> 检查{out.引用特征};
        for (const auto& s:快照) if (s.结构.节点.编码==q.场景)
            for (const auto& f:s.结构.字段组) if (f.字段节点==状态列表字段)
                检查.push_back(std::get<稳定编码>(f.内容));
        auto 材料=全局基础数据集.查询节点组完整结构(检查);
        if (材料.状态==基础结构操作状态::资源失败) return {S::资源失败};
        if (材料.状态!=基础结构操作状态::已完成 || 材料.节点组.size()!=检查.size()) return {S::前提变化};
        for (auto& item:材料.节点组) {
            if (!item.快照) return {S::前提变化};
            保护.push_back(std::move(*item.快照));
        }
        const auto f=fs.获取特征(out.引用特征);
        if (!f || f->当前值!=新特征准确值{out.整体} || f->标准值!=f->当前值) return {S::结构不一致};
        for (std::size_t k=1;k<检查.size();++k) {
            const auto state=状态服务_.获取状态(检查[k]);
            if (!state) return {S::前提变化};
            if (state->来源实例特征节点!=out.引用特征) continue;
            if (有效(out.首状态) || state->被描述存在节点!=q.工作 || state->特征类型概念节点!=q.结果类型
                || state->固定准确值!=f->当前值) return {S::结构不一致};
            out.首状态=检查[k];
        }
        if (!有效(out.首状态)) return {S::结构不一致};
        out.状态=S::已读取;
    }
    const auto verified=抽象材料加工::合并保护(保护,std::move(范围.完整保护));
    if (verified!=S::已读取) return {verified};
    // 指回的必须是本条原前提下的同一整体。内部只有正式归属的个体可以抵扣需分辨数。
    if (续用 && (out.状态!=S::已读取 || out.整体!=*续用)) return {};
    if (out.状态==S::已读取 && out.成员.size()>=static_cast<std::size_t>(需分辨))
        out.状态=S::已满足;
    return out;
}

抽象整体读回 新_场景类::发表抽象整体(const 整体依据& q,稳定编码 调用,
    const 新状态强时间& 时间,std::optional<稳定编码> 续用,std::int64_t 需分辨,
    std::vector<基础联合节点快照> 保护) const {
    using S=抽象整体状态;
    using A=基础节点组追加状态;
    if (!有效(调用)
        || 时间.语义!=新状态时间语义::实例绝对UTC || 时间.纳秒<0) return {};
    const auto 有据=[&](稳定编码 id) {
        return 有效(id) && std::ranges::any_of(保护,[&](const auto& n){return n.结构.节点.编码==id;});
    };
    if (!有据(调用) || !有据(q.消息) || !有据(q.前提) || !有据(q.类别) || !有据(q.存在根)) return {};
    auto out=读取抽象整体(q,续用,需分辨,保护);
    if (out.状态!=S::已读取 && out.状态!=S::未绑定) return out;
    const auto m=static_cast<std::size_t>(需分辨);
    const auto 失败=[](A a) {
        if (a==A::资源失败) return S::资源失败;
        if (a==A::节点不存在 || a==A::引用不存在 || a==A::预期不符) return S::前提变化;
        return a==A::入口拒绝 ? S::拒绝 : S::结构不一致;
    };
    基础节点组追加请求 req;
    req.预期联合节点组=std::move(保护);
    for (const auto k:{成员存在字段,抽象建立调用,调用})
        req.只读预期.节点组.push_back({k});
    基础组内节点引用 g{};
    std::variant<稳定编码,基础组内节点引用> f{out.引用特征};
    std::optional<基础组内节点引用> state;
    std::vector<基础组内节点引用> slots;
    if (!续用) {
        if (out.状态!=S::未绑定 || 有效(out.整体)) return {};
        const auto a=存在服务_.准备同组零特征目标(req,q.工作,q.结果类型,g,f);
        if (a!=A::已完成) return {失败(a)};
        auto& fields=req.新节点组.at(g.索引).字段组;
        fields.push_back({抽象结果宿主,q.工作});
        fields.push_back({抽象来源消息,q.消息});
        fields.push_back({抽象来源前提,q.前提});
        fields.push_back({抽象作用位置,基础值{std::vector<std::int64_t>{q.假设,q.量化,q.归类}}});
        fields.push_back({抽象建立调用,调用});
        // 同一个新存在即内部场景。它在外层只有场景父边，不再作为普通成员重复挂接。
        fields.push_back({场景身份字段,场景节点类型});
        state=状态服务_.准备节点引用首状态(req,q.工作,f,q.结果类型,g,时间);
        if (!state) return {S::结构不一致};
        req.追加外部关系组.push_back({q.场景,g,基础外部关系类型::父子,场景组成子场景关系角色});
        req.追加字段组.push_back({q.场景,状态列表字段,*state});
        for (const auto k:{场景身份字段,场景节点类型,抽象结果宿主,抽象来源消息,抽象来源前提,
                           抽象作用位置,状态列表字段})
            req.只读预期.节点组.push_back({k});
    } else if (!有效(*续用) || out.状态!=S::已读取) return {};
    // 首次分辨与续用共享成员准备。新整体由本组引用定位，所有成员一次发表。
    if (m>out.成员.size()) {
        const auto k=m-out.成员.size();
        if (k>slots.max_size() || m>out.成员.max_size()) return {S::资源失败};
        slots.reserve(k);
        out.成员.reserve(m);
        for (const auto key:{抽象成员归属,抽象成员类别})
            req.只读预期.节点组.push_back({key});
        for (std::size_t i=0;i<k;++i) {
            const 基础组内节点引用 slot{req.新节点组.size()};
            req.新节点组.emplace_back();
            const auto s=存在服务_.准备零特征存在追加(req,slot);
            if (s!=新存在操作状态::已完成)
                return {s==新存在操作状态::前提已变化 ? S::前提变化 : S::结构不一致};
            auto& fields=req.新节点组.at(slot.索引).字段组;
            if (续用) fields.push_back({抽象成员归属,*续用});
            else fields.push_back({抽象成员归属,g});
            fields.push_back({抽象成员类别,q.类别});
            fields.push_back({抽象建立调用,调用});
            if (续用) req.追加字段组.push_back({out.整体,成员存在字段,slot});
            else req.新节点组.at(g.索引).字段组.push_back({成员存在字段,slot});
            slots.push_back(slot);
        }
    }
    // 宿主同时受场景与存在所有者保护。由同一请求封存合并相同预期，拒绝不一致。
    const auto commit=全局基础数据集.提交结构变化(req);
    using P=基础组合发表状态;
    if (commit.状态==P::前提已变化) return {S::前提变化};
    if (commit.状态==P::资源失败) return {S::资源失败};
    if (commit.状态==P::入口拒绝) return {S::拒绝};
    if (commit.状态!=P::已发表) return {S::结构不一致};
    if (commit.回执组.size()!=1) return {S::发布待核};
    const auto& ids=commit.回执组.front().新节点组();
    if (ids.size()!=req.新节点组.size()) return {S::发布待核};
    if (state) {
        out.整体=ids[g.索引];
        if (const auto* created=std::get_if<基础组内节点引用>(&f))
            out.引用特征=ids[created->索引];
        out.首状态=ids[state->索引];
        out.首次调用=调用;
    }
    for (auto slot:slots) out.成员.push_back(ids[slot.索引]);
    out.状态=S::已发表;
    return out;
}

新指定场景范围保护结果 新_场景类::读取指定场景范围保护(稳定编码 起始场景) const noexcept {
    新指定场景范围保护结果 结果;
    结果.范围 = 读取指定场景范围实现(起始场景, &结果.完整保护);
    return 结果;
}

新场景范围成员读取状态 新_场景类::判断场景正式引用组保护(
    稳定编码 场景, 新场景引用组种类 种类, 稳定编码 引用, bool& 匹配,
    std::vector<基础联合节点快照>& 保护) const noexcept {
    using S = 新场景范围成员读取状态;
    using B = 基础结构操作状态;
    using J = 新场景引用组种类;
    try {
        匹配 = false;
        auto r = 读取指定场景范围保护(场景);
        if (r.范围.状态 != S::已完成) return r.范围.状态;
        if (std::ranges::find(r.范围.场景成员组,场景,&新场景范围成员项::场景节点)
            == r.范围.场景成员组.end()) return S::起点不可读;
        const auto host = std::ranges::find_if(r.完整保护,[&](const auto& n){return n.结构.节点.编码 == 场景;});
        if (host == r.完整保护.end()) return S::结构不一致;
        const auto 键 = 种类 == J::边界 ? 边界存在字段 : 种类 == J::状态 ? 状态列表字段
            : 种类 == J::动态 ? 动态列表字段 : 稳定编码{};
        if (!有效(键) || !有效(引用)) return S::起点不可读;
        std::set<稳定编码> 范围;
        for (const auto& f : host->结构.字段组) {
            if (f.字段节点 != 键) continue;
            const auto* id = std::get_if<稳定编码>(&f.内容);
            if (!id || !有效(*id) || !范围.insert(*id).second) return S::结构不一致;
        }
        std::vector<稳定编码> 查询{范围.begin(),范围.end()};
        if (!范围.contains(引用)) 查询.push_back(引用);
        std::sort(查询.begin(),查询.end()); // 联合查询按稳定身份升序返回。
        auto 批 = 全局基础数据集.查询节点组完整结构(查询);
        if (批.状态 == B::资源失败) return S::资源失败;
        if (批.状态 != B::已完成 || 批.节点组.size() != 查询.size()) return S::结构不一致;
        for (std::size_t i = 0; i != 查询.size(); ++i) {
            auto& 项 = 批.节点组[i];
            const auto id = 查询[i];
            if (项.查询节点 != id) return S::结构不一致;
            if (!项.快照) return 范围.contains(id) ? S::结构不一致 : S::起点不可读;
            const auto 合格 = 种类 == J::边界 ? 存在服务_.是存在节点(id) :
                种类 == J::状态 ? 状态服务_.是状态节点(id) : 动态服务_.是动态节点(id);
            if (!合格) return 范围.contains(id) ? S::结构不一致 : S::不属本树;
            r.完整保护.push_back(std::move(*项.快照));
        }
        匹配 = 范围.contains(引用);
        保护 = std::move(r.完整保护);
        return S::已完成;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::结构不一致; }
}

新指定场景范围读取结果 新_场景类::读取指定场景范围实现(
    稳定编码 起始场景, std::vector<基础联合节点快照>* 保护) const noexcept {
    using 状态 = 新场景范围成员读取状态;
    新指定场景范围读取结果 结果;
    try {
        std::lock_guard 锁(新场景互斥);
        const auto 根 = 场景树根节点_;
        if (!有效(根) || !有效(场景身份字段) || !有效(场景节点类型)
            || !有效(成员存在字段) || !有效(根用途字段)
            || !节点仍存在(场景身份字段) || !节点仍存在(场景节点类型)
            || !节点仍存在(成员存在字段) || !节点仍存在(根用途字段)) {
            return 结果;
        }
        if (用途_ != 新场景树用途::普通 && 用途_ != 新场景树用途::内部治理) {
            结果.状态 = 状态::结构不一致;
            return 结果;
        }

        struct 待访问场景 final {
            稳定编码 节点;
            std::optional<基础外部关系> 预期父关系;
        };
        struct 场景发现项 final {
            基础联合节点快照 首读;
            std::vector<稳定编码> 直接成员;
        };
        struct 成员发现项 final {
            稳定编码 所属场景, 成员字段关系;
            基础联合节点快照 首读;
        };
        const auto 否定复核状态 = [&](稳定编码 节点,
            const 基础联合节点快照& 首读, bool 是场景) {
            const auto 复核 = 读取场景范围单节点(节点);
            if (复核.状态 == 基础结构操作状态::资源失败) return 状态::资源失败;
            if (复核.状态 == 基础结构操作状态::内部不一致)
                return 状态::结构不一致;
            if (复核.状态 != 基础结构操作状态::已完成)
                throw std::logic_error("scene range L1 recheck rejected valid node");
            if (!复核.节点组.front().快照) return 状态::读取已变化;
            const auto& 末读 = *复核.节点组.front().快照;
            if (是场景 ? !场景范围快照一致(首读, 末读)
                : 首读.结构.字段组 != 末读.结构.字段组) {
                return 状态::读取已变化;
            }
            return 状态::结构不一致;
        };

        std::map<稳定编码, 场景发现项> 场景组;
        std::map<稳定编码, 成员发现项> 成员组;
        // 先只沿父链确认本树归属，不因读取局部范围提前展开根的其它子树。
        std::map<稳定编码, 基础联合节点快照> 父链;
        std::optional<基础外部关系> 起点父关系;
        auto 沿链节点 = 起始场景;
        while (沿链节点 != 根) {
            if (!有效(沿链节点) || 父链.contains(沿链节点)) {
                结果.状态 = 有效(沿链节点) ? 状态::结构不一致 : 状态::起点不可读;
                return 结果;
            }
            auto 读回 = 读取场景范围单节点(沿链节点);
            if (读回.状态 == 基础结构操作状态::资源失败) { 结果.状态 = 状态::资源失败; return 结果; }
            if (读回.状态 == 基础结构操作状态::内部不一致) { 结果.状态 = 状态::结构不一致; return 结果; }
            if (读回.状态 != 基础结构操作状态::已完成) throw std::logic_error("scene ancestry read rejected");
            if (!读回.节点组.front().快照) { 结果.状态 = 状态::起点不可读; return 结果; }
            auto 快照 = std::move(*读回.节点组.front().快照);
            if (临时交互根标记(快照)) { 结果.状态 = 状态::不属本树; return 结果; }
            std::size_t 身份数 = 0;
            for (const auto& 字段 : 快照.结构.字段组) {
                if (字段.字段节点 != 场景身份字段) continue;
                const auto* 类型 = std::get_if<稳定编码>(&字段.内容);
                if (!类型 || *类型 != 场景节点类型) { 结果.状态 = 状态::起点不可读; return 结果; }
                ++身份数;
            }
            if (身份数 != 1) { 结果.状态 = 状态::起点不可读; return 结果; }
            const auto 父关系 = 场景层级关系组(快照.入向外部关系组);
            if (父关系.empty()) { 结果.状态 = 状态::不属本树; return 结果; }
            if (父关系.size() != 1 || !有效(父关系.front().编码)
                || 父关系.front().目标节点 != 沿链节点 || !有效(父关系.front().源节点)) {
                结果.状态 = 状态::结构不一致; return 结果;
            }
            if (沿链节点 == 起始场景) 起点父关系 = 父关系.front();
            父链.emplace(沿链节点, std::move(快照));
            沿链节点 = 父关系.front().源节点;
        }
        if (起始场景 != 根) {
            auto 根读回 = 读取场景范围单节点(根);
            if (根读回.状态 == 基础结构操作状态::资源失败) { 结果.状态 = 状态::资源失败; return 结果; }
            if (根读回.状态 == 基础结构操作状态::内部不一致) { 结果.状态 = 状态::结构不一致; return 结果; }
            if (根读回.状态 != 基础结构操作状态::已完成) throw std::logic_error("scene ancestry root read rejected");
            if (!根读回.节点组.front().快照) return 结果;
            auto 根快照 = std::move(*根读回.节点组.front().快照);
            if (!场景层级关系组(根快照.入向外部关系组).empty()) { 结果.状态 = 状态::结构不一致; return 结果; }
            父链.emplace(根, std::move(根快照));
            for (const auto& [节点, 快照] : 父链) {
                std::size_t 身份数 = 0, 用途数 = 0;
                for (const auto& 字段 : 快照.结构.字段组) {
                    if (!有效(字段.编码) || !有效(字段.字段节点) || 字段.所属节点 != 节点) {
                        结果.状态 = 状态::结构不一致; return 结果;
                    }
                    if (字段.字段节点 == 场景身份字段) {
                        const auto* 类型 = std::get_if<稳定编码>(&字段.内容);
                        if (!类型 || *类型 != 场景节点类型) { 结果.状态 = 状态::结构不一致; return 结果; }
                        ++身份数;
                    }
                    if (字段.字段节点 == 根用途字段) {
                        ++用途数;
                        const auto* 值 = std::get_if<基础值>(&字段.内容);
                        const auto* 数值 = 值 ? std::get_if<std::int64_t>(&值->材料) : nullptr;
                        if (节点 != 根 || !数值 || *数值 != static_cast<std::int64_t>(用途_)) {
                            结果.状态 = 状态::结构不一致; return 结果;
                        }
                    }
                }
                if (身份数 != 1 || 用途数 > 1
                    || (节点 == 根 && 用途数 == 0 && 用途_ != 新场景树用途::普通)) {
                    结果.状态 = 状态::结构不一致; return 结果;
                }
                if (!存在服务_.是存在节点(节点)) { 结果.状态 = 否定复核状态(节点, 快照, true); return 结果; }
                if (节点 == 根) continue;
                const auto 父关系 = 场景层级关系组(快照.入向外部关系组).front();
                const auto 父 = 父链.find(父关系.源节点);
                if (父 == 父链.end()) throw std::logic_error("scene ancestry closure missing parent");
                const auto 子关系 = 场景层级关系组(父->second.出向外部关系组);
                if (std::count(子关系.begin(), 子关系.end(), 父关系) != 1) { 结果.状态 = 状态::结构不一致; return 结果; }
            }
        }
        std::set<稳定编码> 已发现场景{起始场景};
        std::vector<待访问场景> 待访问{{起始场景, 起点父关系}};
        while (!待访问.empty()) {
            const auto 当前 = std::move(待访问.back());
            待访问.pop_back();
            auto 场景读回 = 读取场景范围单节点(当前.节点);
            if (场景读回.状态 == 基础结构操作状态::资源失败) {
                结果.状态 = 状态::资源失败;
                return 结果;
            }
            if (场景读回.状态 == 基础结构操作状态::内部不一致) {
                结果.状态 = 状态::结构不一致;
                return 结果;
            }
            if (场景读回.状态 != 基础结构操作状态::已完成)
                throw std::logic_error("scene range L1 rejected valid scene request");
            if (!场景读回.节点组.front().快照) {
                结果.状态 = 当前.预期父关系 ? 状态::结构不一致 : 状态::根不可读;
                return 结果;
            }
            auto 场景快照 = std::move(*场景读回.节点组.front().快照);
            if (场景快照.结构.节点.编码 != 当前.节点) {
                结果.状态 = 状态::结构不一致;
                return 结果;
            }
            const auto 入向父关系 = 场景层级关系组(场景快照.入向外部关系组);
            if (当前.预期父关系
                ? 入向父关系.size() != 1 || 入向父关系.front() != *当前.预期父关系
                : !入向父关系.empty()) {
                结果.状态 = 状态::结构不一致;
                return 结果;
            }

            std::size_t 身份数 = 0, 用途数 = 0;
            for (const auto& 字段 : 场景快照.结构.字段组) {
                if (!有效(字段.编码) || !有效(字段.字段节点)
                    || 字段.所属节点 != 当前.节点) {
                    结果.状态 = 状态::结构不一致;
                    return 结果;
                }
                if (字段.字段节点 == 场景身份字段) {
                    ++身份数;
                    const auto* 类型 = std::get_if<稳定编码>(&字段.内容);
                    if (!类型 || *类型 != 场景节点类型) {
                        结果.状态 = 状态::结构不一致;
                        return 结果;
                    }
                }
                if (字段.字段节点 == 根用途字段) {
                    ++用途数;
                    const auto* 值 = std::get_if<基础值>(&字段.内容);
                    const auto* 数值 = 值 ? std::get_if<std::int64_t>(&值->材料) : nullptr;
                    if (!数值 || (*数值 != 1 && *数值 != 2)
                        || (当前.节点 == 根
                            && *数值 != static_cast<std::int64_t>(用途_))) {
                        结果.状态 = 状态::结构不一致;
                        return 结果;
                    }
                }
            }
            if (身份数 != 1 || (当前.节点 == 根
                    ? 用途数 > 1 || (用途数 == 0 && 用途_ != 新场景树用途::普通)
                    : 用途数 != 0)) {
                结果.状态 = 状态::结构不一致;
                return 结果;
            }
            if (!存在服务_.是存在节点(当前.节点)) {
                结果.状态 = 否定复核状态(当前.节点, 场景快照, true);
                return 结果;
            }

            if (临时交互根标记(场景快照)) {
                // 仍保护临时根的标记及父边，普通候选范围不展开其子树。
                父链.emplace(当前.节点, std::move(场景快照));
                continue;
            }
            std::vector<稳定编码> 直接成员;
            for (const auto& 字段 : 场景快照.结构.字段组) {
                if (字段.字段节点 != 成员存在字段) continue;
                const auto* 成员 = std::get_if<稳定编码>(&字段.内容);
                if (!成员 || !有效(*成员) || 成员组.contains(*成员)) {
                    结果.状态 = 状态::结构不一致;
                    return 结果;
                }
                auto 成员读回 = 读取场景范围单节点(*成员);
                if (成员读回.状态 == 基础结构操作状态::资源失败) {
                    结果.状态 = 状态::资源失败;
                    return 结果;
                }
                if (成员读回.状态 == 基础结构操作状态::内部不一致) {
                    结果.状态 = 状态::结构不一致;
                    return 结果;
                }
                if (成员读回.状态 != 基础结构操作状态::已完成)
                    throw std::logic_error("scene range L1 rejected valid member request");
                if (!成员读回.节点组.front().快照) {
                    结果.状态 = 状态::结构不一致;
                    return 结果;
                }
                auto 成员快照 = std::move(*成员读回.节点组.front().快照);
                if (成员快照.结构.节点.编码 != *成员
                    || std::any_of(成员快照.结构.字段组.begin(),
                        成员快照.结构.字段组.end(), [&](const auto& 当前字段) {
                            return 当前字段.字段节点 == 场景身份字段;
                        })) {
                    结果.状态 = 状态::结构不一致;
                    return 结果;
                }
                if (!存在服务_.是存在节点(*成员)) {
                    结果.状态 = 否定复核状态(*成员, 成员快照, false);
                    return 结果;
                }
                成员组.emplace(*成员, 成员发现项{
                    当前.节点, 字段.编码, std::move(成员快照)});
                直接成员.push_back(*成员);
            }
            std::sort(直接成员.begin(), 直接成员.end());
            const auto 出向子关系 = 场景层级关系组(场景快照.出向外部关系组);
            for (const auto& 关系 : 出向子关系) {
                if (!有效(关系.编码) || 关系.源节点 != 当前.节点
                    || !有效(关系.目标节点)
                    || !已发现场景.insert(关系.目标节点).second) {
                    结果.状态 = 状态::结构不一致;
                    return 结果;
                }
                待访问.push_back({关系.目标节点, 关系});
            }
            场景组.emplace(当前.节点,
                场景发现项{std::move(场景快照), std::move(直接成员)});
        }

        std::vector<稳定编码> 联合节点;
        联合节点.reserve(场景组.size() + 成员组.size());
        for (const auto& [节点, _] : 场景组) 联合节点.push_back(节点);
        for (const auto& [节点, _] : 成员组) 联合节点.push_back(节点);
        for (const auto& [节点, _] : 父链)
            if (!场景组.contains(节点)) 联合节点.push_back(节点);
        std::sort(联合节点.begin(), 联合节点.end());
        if (std::adjacent_find(联合节点.begin(), 联合节点.end()) != 联合节点.end()) {
            结果.状态 = 状态::结构不一致;
            return 结果;
        }
        auto 联合读回 = 全局基础数据集.查询节点组完整结构(联合节点);
        if (联合读回.状态 == 基础结构操作状态::资源失败) {
            结果.状态 = 状态::资源失败;
            return 结果;
        }
        if (联合读回.状态 == 基础结构操作状态::内部不一致) {
            结果.状态 = 状态::结构不一致;
            return 结果;
        }
        if (联合读回.状态 != 基础结构操作状态::已完成
            || 联合读回.节点组.size() != 联合节点.size()) {
            throw std::logic_error("scene range L1 rejected valid union request");
        }
        for (std::size_t i = 0; i < 联合节点.size(); ++i) {
            const auto& 项 = 联合读回.节点组[i];
            if (项.查询节点 != 联合节点[i])
                throw std::logic_error("scene range L1 union order mismatch");
            if (!项.快照) {
                结果.状态 = 状态::读取已变化;
                return 结果;
            }
            const auto 祖先 = 父链.find(项.查询节点);
            if (祖先 != 父链.end() && !场景范围快照一致(祖先->second, *项.快照)) {
                结果.状态 = 状态::读取已变化; return 结果;
            }
            const auto 场景 = 场景组.find(项.查询节点);
            if (场景 != 场景组.end()) {
                if (!场景范围快照一致(场景->second.首读, *项.快照)) {
                    结果.状态 = 状态::读取已变化;
                    return 结果;
                }
                continue;
            }
            if (祖先 != 父链.end()) continue;
            const auto 成员 = 成员组.find(项.查询节点);
            if (成员 == 成员组.end())
                throw std::logic_error("scene range union contains unknown node");
            if (std::any_of(项.快照->结构.字段组.begin(),
                    项.快照->结构.字段组.end(), [&](const auto& 字段) {
                        return 字段.字段节点 == 场景身份字段;
                    })) {
                结果.状态 = 状态::读取已变化;
                return 结果;
            }
            std::size_t 归属字段数 = 0;
            bool 归属互证 = false;
            for (const auto& 字段 : 项.快照->入向字段组) {
                if (字段.字段节点 != 成员存在字段) continue;
                ++归属字段数;
                const auto* 目标 = std::get_if<稳定编码>(&字段.内容);
                if (有效(字段.编码) && 字段.编码 == 成员->second.成员字段关系
                    && 字段.所属节点 == 成员->second.所属场景
                    && 目标 && *目标 == 项.查询节点) 归属互证 = true;
            }
            if (归属字段数 != 1 || !归属互证) {
                结果.状态 = 状态::结构不一致;
                return 结果;
            }
            if (!存在服务_.是存在节点(项.查询节点)) {
                结果.状态 = 否定复核状态(项.查询节点, *项.快照, false);
                return 结果;
            }
        }

        新指定场景范围读取结果 完成;
        完成.状态 = 状态::已完成;
        完成.根场景节点 = 根;
        完成.起始场景节点 = 起始场景;
        if (起点父关系) 完成.直接父场景节点 = 起点父关系->源节点;
        完成.场景成员组.reserve(场景组.size());
        for (auto& [节点, 场景] : 场景组)
            完成.场景成员组.push_back({节点, std::move(场景.直接成员)});
        完成.范围成员存在组.reserve(成员组.size());
        for (const auto& [节点, _] : 成员组)
            完成.范围成员存在组.push_back(节点);
        if (保护) {
            std::vector<基础联合节点快照> 完整保护;
            完整保护.reserve(联合读回.节点组.size());
            for (auto& 项 : 联合读回.节点组) 完整保护.push_back(std::move(*项.快照));
            *保护 = std::move(完整保护);
        }
        return 完成;
    } catch (const std::bad_alloc&) {
        结果.状态 = 状态::资源失败;
        return 结果;
    } catch (const std::length_error&) {
        结果.状态 = 状态::资源失败;
        return 结果;
    } catch (...) {
        报告场景范围成员读取工程异常();
    }
}

bool 新_场景类::场景属于临时交互范围(稳定编码 场景) const {
    std::set<稳定编码> 已见;
    while (有效(场景)) {
        if (!已见.insert(场景).second) 治理场景工程失败("temporary interaction ancestry cycle");
        if (!全局基础数据集.查询字段(场景, 临时交互来源字段).empty()) return true;
        const auto 父 = 查询父场景关系(场景);
        if (父.empty()) return false;
        if (父.size() != 1) 治理场景工程失败("temporary interaction ancestry invalid");
        场景 = 父.front().源节点;
    }
    治理场景工程失败("temporary interaction ancestry has invalid parent");
}

std::vector<稳定编码> 新_场景类::查询场景范围存在(
    稳定编码 场景节点) const noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        std::vector<稳定编码> 结果;
        if (!是场景节点(场景节点) || 场景属于临时交互范围(场景节点)) return 结果;
        std::vector<稳定编码> 待访问{场景节点};
        std::set<std::uint64_t> 已访问场景;
        while (!待访问.empty()) {
            const auto 当前场景 = 待访问.back();
            待访问.pop_back();
            if (!已访问场景.insert(当前场景.值).second) return {};
            if (!全局基础数据集.查询字段(当前场景, 临时交互来源字段).empty()) continue;
            const auto 直接成员 = 查询直接成员存在(当前场景);
            结果.insert(结果.end(), 直接成员.begin(), 直接成员.end());
            const auto 子场景组 = 查询直接子场景(当前场景);
            待访问.insert(待访问.end(), 子场景组.begin(), 子场景组.end());
        }
        排序去重(结果);
        return 结果;
    } catch (...) {
        return {};
    }
}

bool 新_场景类::存在属于场景范围(
    稳定编码 场景节点,
    稳定编码 存在节点) const noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(场景节点)
            || !存在服务_.是存在节点(存在节点)) {
            return false;
        }
        if (场景属于临时交互范围(场景节点)) return false;
        if (是场景节点(存在节点)) {
            return !场景属于临时交互范围(存在节点) && 子场景向下可达(场景节点, 存在节点);
        }
        const auto 所属场景 = 查询所属场景(存在节点);
        return 所属场景 && !场景属于临时交互范围(*所属场景)
            && 子场景向下可达(场景节点, *所属场景);
    } catch (...) {
        return false;
    }
}

新场景操作状态 新_场景类::添加边界存在(
    稳定编码 场景节点,
    稳定编码 边界存在节点) noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(场景节点)) return 新场景操作状态::场景不存在;
        if (用途_ == 新场景树用途::普通 && 属于内部治理组织(边界存在节点))
            return 新场景操作状态::入口拒绝;
        if (!存在服务_.是存在节点(边界存在节点)) {
            return 新场景操作状态::存在不存在;
        }
        const auto 已有字段 = 全局基础数据集.查询字段(
            场景节点, 边界存在字段);
        for (const auto& 字段 : 已有字段) {
            const auto* 已有节点 = std::get_if<稳定编码>(&字段.内容);
            if (!已有节点) return 新场景操作状态::结构不一致;
            if (*已有节点 == 边界存在节点) return 新场景操作状态::无变化;
        }
        return 有效(全局基础数据集.添加字段节点(
            场景节点, 边界存在字段, 边界存在节点))
            ? 新场景操作状态::已完成
            : 新场景操作状态::资源失败;
    } catch (...) {
        return 新场景操作状态::资源失败;
    }
}

新场景操作状态 新_场景类::移除边界存在(
    稳定编码 场景节点,
    稳定编码 边界存在节点) noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(场景节点)) return 新场景操作状态::场景不存在;
        std::optional<稳定编码> 待删除字段;
        for (const auto& 字段 : 全局基础数据集.查询字段(
            场景节点, 边界存在字段)) {
            const auto* 已有节点 = std::get_if<稳定编码>(&字段.内容);
            if (!已有节点) return 新场景操作状态::结构不一致;
            if (*已有节点 != 边界存在节点) continue;
            if (待删除字段) return 新场景操作状态::结构不一致;
            待删除字段 = 字段.编码;
        }
        if (!待删除字段) return 新场景操作状态::无变化;
        return 全局基础数据集.删除字段(*待删除字段)
            ? 新场景操作状态::已完成
            : 新场景操作状态::资源失败;
    } catch (...) {
        return 新场景操作状态::资源失败;
    }
}

std::vector<稳定编码> 新_场景类::查询边界存在(
    稳定编码 场景节点) const noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        std::vector<稳定编码> 结果;
        if (!是场景节点(场景节点)) return 结果;
        for (const auto& 字段 : 全局基础数据集.查询字段(
            场景节点, 边界存在字段)) {
            const auto* 存在节点 = std::get_if<稳定编码>(&字段.内容);
            if (!存在节点 || !存在服务_.是存在节点(*存在节点)) return {};
            结果.push_back(*存在节点);
        }
        排序去重(结果);
        return 结果;
    } catch (...) {
        return {};
    }
}

新场景操作状态 新_场景类::添加状态(
    稳定编码 场景节点,
    稳定编码 状态节点) noexcept {
    return 添加已核验状态(场景节点, 状态节点, false);
}
新场景操作状态 新_场景类::添加状态(
    稳定编码 场景节点, 稳定编码 状态节点, 新事实追加保护增量& 增量) noexcept {
    增量 = {};
    return 添加已核验状态(场景节点, 状态节点, false, {}, {}, &增量);
}

新场景操作状态 新_场景类::添加已核验状态(
    稳定编码 场景节点, 稳定编码 状态节点, bool 治理,
    std::optional<新任务虚拟存在特征引用> 治理特征,
    std::optional<新方法虚拟存在引用> 治理方法, 新事实追加保护增量* 增量,
    std::optional<稳定编码> 治理方法特征) noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(场景节点)) return 新场景操作状态::场景不存在;
        if (治理方法特征 && !治理方法) return 新场景操作状态::入口拒绝;
        const auto 状态信息 = 状态服务_.获取状态(状态节点);
        if (!状态信息) return 新场景操作状态::状态不存在;
        if (治理 != (用途_ == 新场景树用途::内部治理)) return 新场景操作状态::入口拒绝;
        if ((治理特征 && 治理方法) || 治理 != (治理特征.has_value() || 治理方法.has_value()))
            return 新场景操作状态::入口拒绝;
        if (治理 && !治理方法 && !全局基础数据集.查询字段(场景节点, 治理所属方法字段).empty())
            return 新场景操作状态::状态与场景不一致;
        bool 发生于本场景 = false;
        if (治理方法) {
            const auto 所属 = 读取方法治理场景(治理方法->方法节点);
            if (!所属 || 所属->场景节点 != 场景节点 || 所属->方法引用 != 治理方法)
                return 新场景操作状态::状态与场景不一致;
            for (const auto& 引用 : 读取治理引用组(场景节点))
                if (引用.方法 == 治理方法 && 引用.参与节点 == 状态信息->被描述存在节点
                    && 治理方法特征.value_or(治理方法->启用特征节点) == 状态信息->来源实例特征节点)
                    发生于本场景 = true;
        } else if (治理) {
            const auto 所属 = 读取任务治理场景(治理特征->任务引用.任务节点);
            if (!所属 || 所属->场景节点 != 场景节点 || 所属->任务引用 != 治理特征->任务引用)
                return 新场景操作状态::状态与场景不一致;
            for (const auto& 引用 : 读取治理引用组(场景节点))
                if (引用.任务 == 治理特征->任务引用
                    && 引用.参与节点 == 状态信息->被描述存在节点
                    && 治理特征->特征节点 == 状态信息->来源实例特征节点) 发生于本场景 = true;
        } else {
            if (属于内部治理组织(状态信息->被描述存在节点)
                || 属于内部治理组织(状态信息->来源实例特征节点)
                || 属于内部治理组织(状态节点)) return 新场景操作状态::状态与场景不一致;
            发生于本场景 = 状态信息->被描述存在节点 == 场景节点;
            if (!发生于本场景) {
                const auto 所属场景 = 查询所属场景(状态信息->被描述存在节点);
                发生于本场景 = 所属场景 && *所属场景 == 场景节点;
            }
        }
        if (!发生于本场景) return 新场景操作状态::状态与场景不一致;

        const auto 已有挂接 = 全局基础数据集.查询目标字段(
            状态节点, 状态列表字段);
        if (已有挂接.size() > 1) return 新场景操作状态::结构不一致;
        if (已有挂接.size() == 1) {
            const auto& 字段 = 已有挂接.front();
            if (!是场景节点(字段.所属节点)
                || 字段.字段节点 != 状态列表字段) {
                return 新场景操作状态::结构不一致;
            }
            return 字段.所属节点 == 场景节点
                ? 新场景操作状态::无变化
                : 新场景操作状态::状态与场景不一致;
        }

        for (const auto& 字段 : 全局基础数据集.查询字段(
            场景节点, 状态列表字段)) {
            const auto* 已有状态 = std::get_if<稳定编码>(&字段.内容);
            if (!已有状态 || !状态服务_.是状态节点(*已有状态)) {
                return 新场景操作状态::结构不一致;
            }
            if (*已有状态 == 状态节点) return 新场景操作状态::无变化;
        }
        if (增量) 增量->新增字段组.reserve(1);
        const auto 新字段 = 全局基础数据集.添加字段节点(
            场景节点, 状态列表字段, 状态节点);
        if (!有效(新字段)) return 新场景操作状态::资源失败;
        新事实追加保护增量 引用增量;
        const auto 增加引用结果 = 增量
            ? 状态服务_.增加引用(状态节点, 引用增量)
            : 状态服务_.增加引用(状态节点);
        if (增加引用结果 != 新状态操作状态::已完成) {
            if (治理) 治理场景工程失败("published governance state reference increment failed; preserve facts");
            (void)全局基础数据集.删除字段(新字段);
            return 增加引用结果 == 新状态操作状态::状态不存在
                ? 新场景操作状态::状态不存在
                : 新场景操作状态::结构不一致;
        }
        std::size_t 命中数 = 0;
        for (const auto& 字段 : 全局基础数据集.查询字段(
            场景节点, 状态列表字段)) {
            const auto* 已有状态 = std::get_if<稳定编码>(&字段.内容);
            if (!已有状态 || !状态服务_.是状态节点(*已有状态)) {
                if (治理) 治理场景工程失败("published governance state list is malformed; preserve facts");
                (void)全局基础数据集.删除字段(新字段);
                (void)状态服务_.减少引用(状态节点);
                return 新场景操作状态::结构不一致;
            }
            if (*已有状态 == 状态节点) ++命中数;
        }
        if (命中数 != 1) {
            if (治理) 治理场景工程失败("published governance state readback mismatch; preserve facts");
            (void)全局基础数据集.删除字段(新字段);
            (void)状态服务_.减少引用(状态节点);
            return 新场景操作状态::结构不一致;
        }
        if (增量) {
            const auto 字段 = 全局基础数据集.查询字段关系(新字段);
            if (!字段 || 字段->所属节点 != 场景节点 || 字段->字段节点 != 状态列表字段
                || 字段->内容 != 基础字段内容{状态节点})
                治理场景工程失败("state scene append receipt mismatch");
            增量->新增字段组.push_back(*字段);
            增量->字段变化组 = std::move(引用增量.字段变化组);
        }
        return 新场景操作状态::已完成;
    } catch (...) {
        报告治理场景工程异常();
    }
}

新场景操作状态 新_场景类::移除状态(
    稳定编码 场景节点,
    稳定编码 状态节点) noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(场景节点)) return 新场景操作状态::场景不存在;
        for (const auto 动态节点 : 查询动态列表(场景节点)) {
            const auto 动态信息 = 动态服务_.获取动态(动态节点);
            if (!动态信息) return 新场景操作状态::结构不一致;
            if (std::find(动态信息->状态节点组.begin(),
                动态信息->状态节点组.end(), 状态节点)
                != 动态信息->状态节点组.end()) {
                return 新场景操作状态::状态仍被动态引用;
            }
        }
        std::optional<稳定编码> 待删除字段;
        for (const auto& 字段 : 全局基础数据集.查询字段(
            场景节点, 状态列表字段)) {
            const auto* 已有状态 = std::get_if<稳定编码>(&字段.内容);
            if (!已有状态 || !状态服务_.是状态节点(*已有状态)) {
                return 新场景操作状态::结构不一致;
            }
            if (*已有状态 != 状态节点) continue;
            if (待删除字段) return 新场景操作状态::结构不一致;
            待删除字段 = 字段.编码;
        }
        if (!待删除字段) return 新场景操作状态::无变化;
        if (!全局基础数据集.删除字段(*待删除字段)) {
            return 新场景操作状态::资源失败;
        }
        const auto 减少引用结果 = 状态服务_.减少引用(状态节点);
        if (减少引用结果 == 新状态操作状态::已完成) {
            return 新场景操作状态::已完成;
        }
        const auto 恢复字段 = 全局基础数据集.添加字段节点(
            场景节点, 状态列表字段, 状态节点);
        return 有效(恢复字段)
            ? 新场景操作状态::结构不一致
            : 新场景操作状态::资源失败;
    } catch (...) {
        return 新场景操作状态::资源失败;
    }
}

std::vector<稳定编码> 新_场景类::查询状态列表(
    稳定编码 场景节点) const noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        std::vector<稳定编码> 结果;
        if (!是场景节点(场景节点)) return 结果;
        for (const auto& 字段 : 全局基础数据集.查询字段(
            场景节点, 状态列表字段)) {
            const auto* 状态节点 = std::get_if<稳定编码>(&字段.内容);
            if (!状态节点 || !状态服务_.获取状态(*状态节点)) return {};
            结果.push_back(*状态节点);
        }
        排序去重(结果);
        return 结果;
    } catch (...) {
        return {};
    }
}

新场景操作状态 新_场景类::添加动态(
    稳定编码 场景节点,
    稳定编码 动态节点) noexcept {
    return 添加已核验动态(场景节点, 动态节点, false);
}
新场景操作状态 新_场景类::添加动态(
    稳定编码 场景节点, 稳定编码 动态节点, 新事实追加保护增量& 增量) noexcept {
    增量 = {};
    return 添加已核验动态(场景节点, 动态节点, false, {}, {}, &增量);
}

新场景操作状态 新_场景类::添加已核验动态(
    稳定编码 场景节点, 稳定编码 动态节点, bool 治理,
    std::optional<新任务虚拟存在特征引用> 治理特征,
    std::optional<新方法虚拟存在引用> 治理方法, 新事实追加保护增量* 增量,
    std::optional<稳定编码> 治理方法特征) noexcept {
    try {
        if(治理)治理分段计时::记(L"挂接等场景锁",动态节点.值);
        std::lock_guard 锁(新场景互斥);
        if(治理)治理分段计时::记(L"挂接取得场景锁",动态节点.值);
        if (!是场景节点(场景节点)) return 新场景操作状态::场景不存在;
        if (治理方法特征 && !治理方法) return 新场景操作状态::入口拒绝;
        const auto 动态信息 = 动态服务_.获取动态(动态节点);
        if(治理)治理分段计时::记(L"挂接锁内核动态",动态节点.值);
        if (!动态信息) return 新场景操作状态::动态不存在;
        if (治理 != (用途_ == 新场景树用途::内部治理)) return 新场景操作状态::入口拒绝;
        if ((治理特征 && 治理方法) || 治理 != (治理特征.has_value() || 治理方法.has_value()))
            return 新场景操作状态::入口拒绝;
        if (治理 && !治理方法 && !全局基础数据集.查询字段(场景节点, 治理所属方法字段).empty())
            return 新场景操作状态::动态与场景不一致;
        if (治理方法) {
            const auto 所属 = 读取方法治理场景(治理方法->方法节点);
            if (!所属 || 所属->场景节点 != 场景节点 || 所属->方法引用 != 治理方法)
                return 新场景操作状态::动态与场景不一致;
        }
        // 所属种类必须先于既有挂接早退核验，旧治理动作不得借重放进入普通场景。
        if (动态信息->种类 == 新动态种类::动作) {
            if (治理) {
                // METHOD-LEARN-STATE：方法治理场景容纳以方法虚拟存在为目标的治理动作。
                if (治理方法) {
                    if (动态信息->动作目标种类 != 新动作目标种类::方法虚拟存在
                        || !动态信息->动作目标方法虚拟存在 || 动态信息->动作目标存在节点
                        || 动态信息->动作目标任务虚拟存在
                        || 动态信息->动作目标方法虚拟存在 != 治理方法 || !治理方法特征
                        || 动态信息->动作目标特征节点 != 治理方法特征)
                        return 新场景操作状态::动态与场景不一致;
                } else if (动态信息->动作目标种类 != 新动作目标种类::任务虚拟存在
                    || !动态信息->动作目标任务虚拟存在 || 动态信息->动作目标存在节点
                    || !治理特征 || 动态信息->动作目标任务虚拟存在 != 治理特征->任务引用
                    || 动态信息->动作目标特征节点 != 治理特征->特征节点)
                    return 新场景操作状态::动态与场景不一致;
                bool 主体合法 = false, 目标合法 = false;
                for (const auto& 引用 : 读取治理引用组(场景节点)) {
                    if (引用.种类 == 新治理参与者种类::现实执行主体引用
                        && 引用.参与节点 == 动态信息->主题存在节点) 主体合法 = true;
                    if (治理方法 ? 引用.方法 == 治理方法
                        : (引用.任务 && 引用.任务 == 动态信息->动作目标任务虚拟存在)) 目标合法 = true;
                }
                if (!主体合法 || !目标合法) return 新场景操作状态::动态与场景不一致;
            } else if ((动态信息->动作目标种类 != 新动作目标种类::普通存在
                    && 动态信息->动作目标种类 != 新动作目标种类::词条
                    && 动态信息->动作目标种类 != 新动作目标种类::语言材料范围)
                || (动态信息->动作目标种类 == 新动作目标种类::词条
                    ? !动态信息->动作目标词条节点 : !动态信息->动作目标存在节点)
                || (动态信息->动作目标特征节点 && 属于内部治理组织(*动态信息->动作目标特征节点))
                || !存在属于场景范围(场景节点, 动态信息->主题存在节点)) {
                return 新场景操作状态::动态与场景不一致;
            }
        } else {
            if (!治理 && (属于内部治理组织(动态信息->主题存在节点) || 属于内部治理组织(动态节点)))
                return 新场景操作状态::动态与场景不一致;
            if (治理 && 动态信息->种类 != 新动态种类::原子) return 新场景操作状态::入口拒绝;
            if (治理) {
                const auto 虚拟 = 治理方法 ? 治理方法->虚拟存在节点 : 治理特征->任务引用.虚拟存在节点;
                const auto 特征 = 治理方法 ? 治理方法特征.value_or(治理方法->启用特征节点)
                    : 治理特征->特征节点;
                if (动态信息->主题存在节点 != 虚拟
                    || 动态信息->状态节点组.size() != 2)
                    return 新场景操作状态::动态与场景不一致;
                bool 目标合法 = false;
                for (const auto& 引用 : 读取治理引用组(场景节点))
                    if (治理方法 ? 引用.方法 == 治理方法 : 引用.任务 == 治理特征->任务引用) 目标合法 = true;
                if (!目标合法) return 新场景操作状态::动态与场景不一致;
                for (const auto s : 动态信息->状态节点组) {
                    const auto 状态 = 状态服务_.获取状态(s);
                    if (!状态 || 状态->被描述存在节点 != 虚拟 || 状态->来源实例特征节点 != 特征)
                        return 新场景操作状态::动态与场景不一致;
                }
            }
            const auto 场景状态 = 查询状态列表(场景节点);
            for (const auto 状态节点 : 动态信息->状态节点组)
                if (std::find(场景状态.begin(), 场景状态.end(), 状态节点) == 场景状态.end())
                    return 新场景操作状态::动态与场景不一致;
        }

        const auto 已有挂接 = 全局基础数据集.查询目标字段(
            动态节点, 动态列表字段);
        if (已有挂接.size() > 1) return 新场景操作状态::结构不一致;
        if (已有挂接.size() == 1) {
            const auto& 字段 = 已有挂接.front();
            if (!是场景节点(字段.所属节点)
                || 字段.字段节点 != 动态列表字段) {
                return 新场景操作状态::结构不一致;
            }
            return 字段.所属节点 == 场景节点
                ? 新场景操作状态::无变化
                : 新场景操作状态::动态与场景不一致;
        }

        for (const auto& 字段 : 全局基础数据集.查询字段(
            场景节点, 动态列表字段)) {
            const auto* 已有动态 = std::get_if<稳定编码>(&字段.内容);
            if (!已有动态 || !动态服务_.是动态节点(*已有动态)) {
                return 新场景操作状态::结构不一致;
            }
            if (*已有动态 == 动态节点) return 新场景操作状态::无变化;
        }

        if (增量) 增量->新增字段组.reserve(1);
        const auto 新字段 = 全局基础数据集.添加字段节点(
            场景节点, 动态列表字段, 动态节点);
        if (!有效(新字段)) return 新场景操作状态::资源失败;
        新事实追加保护增量 引用增量;
        const auto 增加引用结果 = 增量
            ? 动态服务_.增加引用(动态节点, 引用增量)
            : 动态服务_.增加引用(动态节点);
        if (增加引用结果 != 新动态操作状态::已完成) {
            if (治理) 治理场景工程失败("published governance dynamic reference increment failed; preserve facts");
            (void)全局基础数据集.删除字段(新字段);
            return 增加引用结果 == 新动态操作状态::动态不存在
                ? 新场景操作状态::动态不存在
                : 新场景操作状态::结构不一致;
        }
        std::size_t 命中数 = 0;
        for (const auto& 字段 : 全局基础数据集.查询字段(
            场景节点, 动态列表字段)) {
            const auto* 已有动态 = std::get_if<稳定编码>(&字段.内容);
            if (!已有动态 || !动态服务_.是动态节点(*已有动态)) {
                if (治理) 治理场景工程失败("published governance dynamic list is malformed; preserve facts");
                (void)全局基础数据集.删除字段(新字段);
                (void)动态服务_.减少引用(动态节点);
                return 新场景操作状态::结构不一致;
            }
            if (*已有动态 == 动态节点) ++命中数;
        }
        if (命中数 != 1) {
            if (治理) 治理场景工程失败("published governance dynamic readback mismatch; preserve facts");
            (void)全局基础数据集.删除字段(新字段);
            (void)动态服务_.减少引用(动态节点);
            return 新场景操作状态::结构不一致;
        }
        if (增量) {
            const auto 字段 = 全局基础数据集.查询字段关系(新字段);
            if (!字段 || 字段->所属节点 != 场景节点 || 字段->字段节点 != 动态列表字段
                || 字段->内容 != 基础字段内容{动态节点})
                治理场景工程失败("dynamic scene append receipt mismatch");
            增量->新增字段组.push_back(*字段);
            增量->字段变化组 = std::move(引用增量.字段变化组);
        }
        return 新场景操作状态::已完成;
    } catch (...) {
        报告治理场景工程异常();
    }
}

新场景操作状态 新_场景类::移除动态(
    稳定编码 场景节点,
    稳定编码 动态节点) noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(场景节点)) return 新场景操作状态::场景不存在;
        std::optional<稳定编码> 待删除字段;
        for (const auto& 字段 : 全局基础数据集.查询字段(
            场景节点, 动态列表字段)) {
            const auto* 已有动态 = std::get_if<稳定编码>(&字段.内容);
            if (!已有动态 || !动态服务_.是动态节点(*已有动态)) {
                return 新场景操作状态::结构不一致;
            }
            if (*已有动态 != 动态节点) continue;
            if (待删除字段) return 新场景操作状态::结构不一致;
            待删除字段 = 字段.编码;
        }
        if (!待删除字段) return 新场景操作状态::无变化;
        if (!全局基础数据集.删除字段(*待删除字段)) {
            return 新场景操作状态::资源失败;
        }
        const auto 减少引用结果 = 动态服务_.减少引用(动态节点);
        if (减少引用结果 == 新动态操作状态::已完成) {
            return 新场景操作状态::已完成;
        }
        const auto 恢复字段 = 全局基础数据集.添加字段节点(
            场景节点, 动态列表字段, 动态节点);
        return 有效(恢复字段)
            ? 新场景操作状态::结构不一致
            : 新场景操作状态::资源失败;
    } catch (...) {
        return 新场景操作状态::资源失败;
    }
}

std::optional<稳定编码> 新_场景类::查询动态所属场景(稳定编码 动态节点) const {
    std::lock_guard 锁(新场景互斥);
    const auto 挂接 = 全局基础数据集.查询目标字段(动态节点, 动态列表字段);
    if (挂接.empty()) return {};
    if (挂接.size() != 1 || !是场景节点(挂接.front().所属节点))
        throw std::logic_error("dynamic attachment does not belong to this scene tree");
    return 挂接.front().所属节点;
}

std::vector<稳定编码> 新_场景类::查询动态列表(
    稳定编码 场景节点) const noexcept {
    try {
        std::lock_guard 锁(新场景互斥);
        std::vector<稳定编码> 结果;
        if (!是场景节点(场景节点)) return 结果;
        for (const auto& 字段 : 全局基础数据集.查询字段(
            场景节点, 动态列表字段)) {
            const auto* 动态节点 = std::get_if<稳定编码>(&字段.内容);
            if (!动态节点 || !动态服务_.获取动态(*动态节点)) return {};
            结果.push_back(*动态节点);
        }
        排序去重(结果);
        return 结果;
    } catch (...) {
        return {};
    }
}

场景二维边界计算结果 新_场景类::计算二维场景边界(
    const 场景二维边界几何读取接口& 几何读取,
    稳定编码 场景节点,
    const 二维毫米坐标& 场景内部参考点) const noexcept {
    场景二维边界计算结果 结果;
    try {
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(场景节点)) {
            结果.状态 = 场景边界计算状态::场景不存在;
            return 结果;
        }
        const auto 边界存在组 = 查询边界存在(场景节点);
        if (边界存在组.empty()) {
            结果.状态 = 场景边界计算状态::边界存在组为空;
            return 结果;
        }
        结果.边界线段组.reserve(边界存在组.size());
        for (const auto 边界存在节点 : 边界存在组) {
            if (!存在服务_.是存在节点(边界存在节点)) {
                结果.状态 = 场景边界计算状态::边界存在不存在;
                结果.边界线段组.clear();
                return 结果;
            }
            const auto 候选线段组 = 几何读取.读取二维边界候选线段(
                场景节点, 边界存在节点);
            if (候选线段组.empty()) {
                结果.需要获取边界几何的存在组.push_back(边界存在节点);
                continue;
            }
            std::vector<long double> 距离组;
            距离组.reserve(候选线段组.size());
            for (const auto& 候选线段 : 候选线段组) {
                const auto 距离 = 线段到参考点平方距离(
                    候选线段, 场景内部参考点);
                if (!距离) {
                    结果.状态 = 场景边界计算状态::边界几何不合法;
                    结果.边界线段组.clear();
                    return 结果;
                }
                距离组.push_back(*距离);
            }

            const bool 属于当前场景范围 = 存在属于场景范围(
                场景节点, 边界存在节点);
            std::size_t 选择位置 = 0;
            for (std::size_t i = 1; i < 距离组.size(); ++i) {
                const bool 更合适 = 属于当前场景范围
                    ? 距离组[i] > 距离组[选择位置]
                    : 距离组[i] < 距离组[选择位置];
                if (更合适) 选择位置 = i;
            }
            for (std::size_t i = 0; i < 距离组.size(); ++i) {
                if (i != 选择位置
                    && 距离相同(距离组[i], 距离组[选择位置])) {
                    结果.状态 = 场景边界计算状态::边界线段无法唯一确定;
                    结果.边界线段组.clear();
                    return 结果;
                }
            }
            const auto& 选择线段 = 候选线段组[选择位置];
            结果.边界线段组.push_back({
                边界存在节点,
                选择线段.线段序号,
                属于当前场景范围,
                选择线段.起点,
                选择线段.终点});
        }
        if (!结果.需要获取边界几何的存在组.empty()) {
            结果.状态 = 结果.边界线段组.empty()
                ? 场景边界计算状态::边界几何缺失
                : 场景边界计算状态::部分完成;
            return 结果;
        }
        auto 闭合环组 = 形成二维闭合环(结果.边界线段组);
        if (!闭合环组) {
            结果.状态 = 场景边界计算状态::边界未闭合;
            return 结果;
        }
        结果.闭合环组 = std::move(*闭合环组);
        结果.状态 = 场景边界计算状态::已完成;
        return 结果;
    } catch (...) {
        结果.状态 = 场景边界计算状态::资源失败;
        结果.边界线段组.clear();
        结果.闭合环组.clear();
        结果.需要获取边界几何的存在组.clear();
        return 结果;
    }
}

场景三维边界计算结果 新_场景类::计算三维场景边界(
    const 场景三维边界几何读取接口& 几何读取,
    稳定编码 场景节点,
    const 三维毫米坐标& 场景内部参考点) const noexcept {
    场景三维边界计算结果 结果;
    try {
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(场景节点)) {
            结果.状态 = 场景边界计算状态::场景不存在;
            return 结果;
        }
        const auto 边界存在组 = 查询边界存在(场景节点);
        if (边界存在组.empty()) {
            结果.状态 = 场景边界计算状态::边界存在组为空;
            return 结果;
        }
        结果.边界面组.reserve(边界存在组.size());
        for (const auto 边界存在节点 : 边界存在组) {
            if (!存在服务_.是存在节点(边界存在节点)) {
                结果.状态 = 场景边界计算状态::边界存在不存在;
                结果.边界面组.clear();
                return 结果;
            }
            const auto 候选面组 = 几何读取.读取三维边界候选面(
                场景节点, 边界存在节点);
            if (候选面组.empty()) {
                结果.需要获取边界几何的存在组.push_back(边界存在节点);
                continue;
            }
            std::vector<long double> 距离组;
            距离组.reserve(候选面组.size());
            for (const auto& 候选面 : 候选面组) {
                const auto 距离 = 面到参考点平方距离(
                    候选面, 场景内部参考点);
                if (!距离) {
                    结果.状态 = 场景边界计算状态::边界几何不合法;
                    结果.边界面组.clear();
                    return 结果;
                }
                距离组.push_back(*距离);
            }

            const bool 属于当前场景范围 = 存在属于场景范围(
                场景节点, 边界存在节点);
            std::size_t 选择位置 = 0;
            for (std::size_t i = 1; i < 距离组.size(); ++i) {
                const bool 更合适 = 属于当前场景范围
                    ? 距离组[i] > 距离组[选择位置]
                    : 距离组[i] < 距离组[选择位置];
                if (更合适) 选择位置 = i;
            }
            for (std::size_t i = 0; i < 距离组.size(); ++i) {
                if (i != 选择位置
                    && 距离相同(距离组[i], 距离组[选择位置])) {
                    结果.状态 = 场景边界计算状态::边界面无法唯一确定;
                    结果.边界面组.clear();
                    return 结果;
                }
            }
            const auto& 选择面 = 候选面组[选择位置];
            auto 顶点组 = 选择面.顶点组;
            if (顶点组.size() > 3 && 顶点组.front() == 顶点组.back()) {
                顶点组.pop_back();
            }
            结果.边界面组.push_back({
                边界存在节点,
                选择面.面序号,
                属于当前场景范围,
                std::move(顶点组)});
        }
        if (!结果.需要获取边界几何的存在组.empty()) {
            结果.状态 = 结果.边界面组.empty()
                ? 场景边界计算状态::边界几何缺失
                : 场景边界计算状态::部分完成;
            return 结果;
        }
        auto 边界线段组 = 形成三维闭合边线(结果.边界面组);
        if (!边界线段组) {
            结果.状态 = 场景边界计算状态::边界未闭合;
            return 结果;
        }
        结果.边界线段组 = std::move(*边界线段组);
        结果.状态 = 场景边界计算状态::已完成;
        return 结果;
    } catch (...) {
        结果.状态 = 场景边界计算状态::资源失败;
        结果.边界面组.clear();
        结果.边界线段组.clear();
        结果.需要获取边界几何的存在组.clear();
        return 结果;
    }
}

新场景特征添加结果 新_场景类::添加场景特征(
    稳定编码 场景节点,
    稳定编码 特征概念节点,
    const 新特征准确值& 初始值,
    const 新状态强时间& 强时间) noexcept {
    return 添加场景内存在特征(
        场景节点, 场景节点, 特征概念节点, 初始值, 强时间);
}

新场景特征添加结果 新_场景类::添加场景特征区间值(
    稳定编码 场景节点,
    稳定编码 特征概念节点,
    const 特征概念值域& 区间值) noexcept {
    return 添加场景内存在特征区间值(
        场景节点, 场景节点, 特征概念节点, 区间值);
}

新场景特征值更新结果 新_场景类::更新场景特征值(
    稳定编码 场景节点,
    稳定编码 特征节点,
    const 新特征准确值& 新值,
    const 新状态强时间& 强时间) noexcept {
    return 更新场景内存在特征值(
        场景节点, 场景节点, 特征节点, 新值, 强时间);
}

新场景特征添加结果 新_场景类::添加场景内存在特征(
    稳定编码 场景节点,
    稳定编码 存在节点,
    稳定编码 特征概念节点,
    const 新特征准确值& 初始值,
    const 新状态强时间& 强时间) noexcept {
    新场景特征添加结果 结果;
    try {
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(场景节点)) {
            结果.状态 = 新场景操作状态::场景不存在;
            return 结果;
        }
        const bool 是场景自身 = 存在节点 == 场景节点;
        const auto 所属场景 = 是场景自身
            ? std::optional<稳定编码>{场景节点}
            : 查询所属场景(存在节点);
        if (!所属场景 || *所属场景 != 场景节点) {
            结果.状态 = 新场景操作状态::存在已属于其它场景;
            return 结果;
        }
        结果.存在结果 = 存在服务_.添加特征(
            存在节点, 特征概念节点, 初始值, 强时间);
        if (!结果.存在结果->状态结果
            || !结果.存在结果->状态结果->状态节点) {
            结果.状态 = 结果.存在结果->特征节点
                ? 新场景操作状态::特征已改变但状态挂接未完成
                : 新场景操作状态::存在建立失败;
            return 结果;
        }
        结果.状态节点 = 结果.存在结果->状态结果->状态节点;
        const auto 挂接状态 = 添加状态(场景节点, *结果.状态节点);
        if (挂接状态 != 新场景操作状态::已完成
            && 挂接状态 != 新场景操作状态::无变化) {
            (void)状态服务_.删除状态(*结果.状态节点);
            结果.状态节点.reset();
            结果.存在结果->状态结果->状态 = 新状态操作状态::状态不存在;
            结果.存在结果->状态结果->状态节点.reset();
            结果.存在结果->状态结果->状态信息.reset();
            结果.状态 = 新场景操作状态::特征已改变但状态挂接未完成;
            return 结果;
        }
        结果.状态 = 新场景操作状态::已完成;
        return 结果;
    } catch (...) {
        结果.状态 = 新场景操作状态::资源失败;
        return 结果;
    }
}

新场景特征添加结果 新_场景类::添加场景内存在特征区间值(
    稳定编码 场景节点,
    稳定编码 存在节点,
    稳定编码 特征概念节点,
    const 特征概念值域& 区间值) noexcept {
    新场景特征添加结果 结果;
    try {
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(场景节点)) {
            结果.状态 = 新场景操作状态::场景不存在;
            return 结果;
        }
        const bool 是场景自身 = 存在节点 == 场景节点;
        const auto 所属场景 = 是场景自身
            ? std::optional<稳定编码>{场景节点}
            : 查询所属场景(存在节点);
        if (!所属场景 || *所属场景 != 场景节点) {
            结果.状态 = 新场景操作状态::存在已属于其它场景;
            return 结果;
        }
        结果.存在结果 = 存在服务_.添加特征区间值(
            存在节点, 特征概念节点, 区间值);
        if (结果.存在结果->状态 != 新存在操作状态::已完成
            || !结果.存在结果->特征节点) {
            结果.状态 = 新场景操作状态::存在建立失败;
            return 结果;
        }
        结果.状态 = 新场景操作状态::已完成;
        return 结果;
    } catch (...) {
        结果.状态 = 新场景操作状态::资源失败;
        return 结果;
    }
}

新场景特征值更新结果 新_场景类::更新场景内存在特征值(
    稳定编码 场景节点,
    稳定编码 存在节点,
    稳定编码 特征节点,
    const 新特征准确值& 新值,
    const 新状态强时间& 强时间) noexcept {
    新场景特征值更新结果 结果;
    try {
        std::lock_guard 锁(新场景互斥);
        if (!是场景节点(场景节点)) {
            结果.状态 = 新场景操作状态::场景不存在;
            return 结果;
        }
        const bool 是场景自身 = 存在节点 == 场景节点;
        const auto 所属场景 = 是场景自身
            ? std::optional<稳定编码>{场景节点}
            : 查询所属场景(存在节点);
        if (!所属场景 || *所属场景 != 场景节点) {
            结果.状态 = 新场景操作状态::存在已属于其它场景;
            return 结果;
        }
        结果.存在结果 = 存在服务_.更新特征值(
            存在节点, 特征节点, 新值, 强时间);
        if (结果.存在结果->状态 == 新存在操作状态::无变化) {
            结果.状态 = 新场景操作状态::无变化;
            return 结果;
        }
        if (!结果.存在结果->状态结果
            || !结果.存在结果->状态结果->状态节点) {
            结果.状态 = 结果.存在结果->特征结果
                    && 结果.存在结果->特征结果->当前值已改变
                ? 新场景操作状态::特征已改变但状态挂接未完成
                : 新场景操作状态::存在建立失败;
            return 结果;
        }
        结果.状态节点 = 结果.存在结果->状态结果->状态节点;
        const auto 挂接状态 = 添加状态(场景节点, *结果.状态节点);
        if (挂接状态 != 新场景操作状态::已完成
            && 挂接状态 != 新场景操作状态::无变化) {
            (void)状态服务_.删除状态(*结果.状态节点);
            结果.状态节点.reset();
            结果.存在结果->状态结果->状态 = 新状态操作状态::状态不存在;
            结果.存在结果->状态结果->状态节点.reset();
            结果.存在结果->状态结果->状态信息.reset();
            结果.状态 = 新场景操作状态::特征已改变但状态挂接未完成;
            return 结果;
        }
        结果.状态 = 结果.存在结果->状态
                == 新存在操作状态::特征已更新但专属概念未完成
            ? 新场景操作状态::状态已挂接但专属概念未完成
            : 新场景操作状态::已完成;
        return 结果;
    } catch (...) {
        结果.状态 = 新场景操作状态::资源失败;
        return 结果;
    }
}

std::vector<稳定编码> 新_场景类::查询场景全部特征(
    稳定编码 场景节点) const noexcept {
    return 是场景节点(场景节点)
        ? 存在服务_.查询全部特征(场景节点)
        : std::vector<稳定编码>{};
}

场景相对坐标刷新结果 新_场景类::刷新场景存在相对坐标(
    const 场景定位坐标读取接口& 定位读取,
    const 自我场景姿态& 自我姿态,
    std::uint64_t 当前时刻) const noexcept {
    场景相对坐标刷新结果 结果;
    try {
        if (!是场景节点(自我姿态.场景节点)) {
            结果.状态 = 场景相对坐标刷新状态::场景不存在;
            return 结果;
        }
        const auto 场景信息 = 获取场景(自我姿态.场景节点);
        if (!场景信息) {
            结果.状态 = 场景相对坐标刷新状态::结构不一致;
            return 结果;
        }
        结果.状态 = 核验自我姿态(
            自我姿态.场景节点, 自我姿态, 当前时刻);
        if (结果.状态 != 场景相对坐标刷新状态::已完成) return 结果;

        结果.相对坐标组.reserve(场景信息->直接成员存在组.size());
        for (const auto 存在节点 : 场景信息->直接成员存在组) {
            const auto 定位 = 存在节点 == 自我姿态.自我节点
                ? std::optional<场景定位坐标读回>{
                    形成自我定位读回(自我姿态)}
                : 定位读取.读取存在定位坐标(
                    自我姿态.场景节点, 存在节点);
            const auto 形成结果 = 定位
                ? 形成相对坐标项(
                    存在节点, *定位, 自我姿态, 当前时刻)
                : 相对坐标项形成结果{};
            if (形成结果.状态 == 相对坐标项形成状态::坐标超出范围) {
                结果.状态 = 场景相对坐标刷新状态::坐标超出范围;
                结果.相对坐标组.clear();
                结果.需要获取定位坐标的存在组.clear();
                return 结果;
            }
            if (!形成结果.坐标项) {
                结果.需要获取定位坐标的存在组.push_back(存在节点);
                continue;
            }
            结果.相对坐标组.push_back(*形成结果.坐标项);
        }
        结果.状态 = 结果.需要获取定位坐标的存在组.empty()
            ? 场景相对坐标刷新状态::已完成
            : 场景相对坐标刷新状态::部分完成;
        return 结果;
    } catch (...) {
        结果.状态 = 场景相对坐标刷新状态::资源失败;
        结果.相对坐标组.clear();
        结果.需要获取定位坐标的存在组.clear();
        return 结果;
    }
}

场景相对坐标刷新结果 新_场景类::刷新单个存在相对坐标(
    const 场景定位坐标读取接口& 定位读取,
    const 自我场景姿态& 自我姿态,
    稳定编码 存在节点,
    std::uint64_t 当前时刻) const noexcept {
    场景相对坐标刷新结果 结果;
    try {
        if (!是场景节点(自我姿态.场景节点)) {
            结果.状态 = 场景相对坐标刷新状态::场景不存在;
            return 结果;
        }
        const auto 场景信息 = 获取场景(自我姿态.场景节点);
        if (!场景信息) {
            结果.状态 = 场景相对坐标刷新状态::结构不一致;
            return 结果;
        }
        结果.状态 = 核验自我姿态(
            自我姿态.场景节点, 自我姿态, 当前时刻);
        if (结果.状态 != 场景相对坐标刷新状态::已完成) return 结果;
        if (std::find(
                场景信息->直接成员存在组.begin(),
                场景信息->直接成员存在组.end(),
                存在节点)
            == 场景信息->直接成员存在组.end()) {
            结果.状态 = 场景相对坐标刷新状态::存在不属于场景;
            return 结果;
        }

        const auto 定位 = 存在节点 == 自我姿态.自我节点
            ? std::optional<场景定位坐标读回>{
                形成自我定位读回(自我姿态)}
            : 定位读取.读取存在定位坐标(
                自我姿态.场景节点, 存在节点);
        const auto 形成结果 = 定位
            ? 形成相对坐标项(存在节点, *定位, 自我姿态, 当前时刻)
            : 相对坐标项形成结果{};
        if (形成结果.状态 == 相对坐标项形成状态::坐标超出范围) {
            结果.状态 = 场景相对坐标刷新状态::坐标超出范围;
            return 结果;
        }
        if (!形成结果.坐标项) {
            结果.状态 = 场景相对坐标刷新状态::部分完成;
            结果.需要获取定位坐标的存在组.push_back(存在节点);
            return 结果;
        }
        结果.状态 = 场景相对坐标刷新状态::已完成;
        结果.相对坐标组.push_back(*形成结果.坐标项);
        return 结果;
    } catch (...) {
        结果.状态 = 场景相对坐标刷新状态::资源失败;
        结果.相对坐标组.clear();
        结果.需要获取定位坐标的存在组.clear();
        return 结果;
    }
}

} // namespace 海中鱼巣
