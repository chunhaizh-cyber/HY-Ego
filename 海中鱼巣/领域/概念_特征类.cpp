#include "概念_特征类.h"
#include "概念_特征.恢复.h"
#include "../核心/基础数据集.持久运行包.h"
#include "新_特征类.h"
#include "新_特征值.恢复.h"
#include "新_存在类.h"
#include "概念_存在类.h"
#include "恢复.服务对象所有者.h"
#include "../核心/容错检查.h"
#include <algorithm>
#include <array>
#include <functional>
#include <iterator>
#include <limits>
#include <map>
#include <mutex>
#include <new>
#include <set>
#include <stdexcept>
#include <string_view>
#include <thread>
#include <type_traits>
#include <utility>

namespace 海中鱼巣 {

稳定编码 特征概念树{};

namespace 领域同步内部 {
extern std::recursive_mutex 存在特征互斥;
}

特征需求引用读取结果 特征需求成员读取接口::读取需求节点引用身份(稳定编码) const noexcept {
    特征需求引用读取结果 结果;
    结果.状态 = 特征概念规则状态::读取接口未装配;
    return 结果;
}

namespace {

std::recursive_mutex& 特征概念树互斥 = 领域同步内部::存在特征互斥;

bool 是I64类型(特征概念材料物理类型 类型) noexcept;
std::optional<材料物理类型> 转换特征值材料类型(
    特征概念材料物理类型 类型) noexcept;
std::uint64_t 计算I64绝对差(
    std::int64_t 左值, std::int64_t 右值) noexcept;
bool 相邻或重叠(
    const 特征概念I64闭区间& 左,
    const 特征概念I64闭区间& 右) noexcept;
std::optional<稳定编码> 读取唯一节点字段(
    稳定编码 节点, 稳定编码 字段, const 基础数据集& 数据 = 全局基础数据集);

稳定编码 节点类型字段{};
稳定编码 特征概念节点类型{};
稳定编码 特征类别根节点类型{}, 特征类别根登记字段{};
稳定编码 信息引用语义字段{}, 信息引用内容概念字段{};
稳定编码 先天类型槽记录类型{}, 先天类型槽字段{}, 先天类型槽序号字段{}, 先天类型槽根字段{};
稳定编码 材料类型字段{};
稳定编码 I64值域字段{};
稳定编码 I64已知成员字段{}, I64已知成员节点类型{}, I64已知成员数值字段{}, I64已知成员来源字段{};
稳定编码 全材料值域字段{};
稳定编码 非I64值域字段{};
稳定编码 存在引用值域字段{};
稳定编码 任务集合值域字段{};
稳定编码 至少一个任务字段{};
稳定编码 必含任务字段{};
稳定编码 必含需求任务字段{};
稳定编码 必含服务要求任务字段{};
稳定编码 需求集合值域字段{};
稳定编码 至少一个需求字段{};
稳定编码 必含需求字段{};
稳定编码 存在集合值域字段{}, 至少一个存在字段{}, 必含存在字段{};
// R102：三种集合值域共用的概念成员与概念子集字段（多节点引用）。
稳定编码 集合含概念成员字段{}, 集合全部属于概念字段{};
稳定编码 存在集合保护节点类型{}, 存在集合保护来源字段{}, 存在集合成员保护键{};
稳定编码 消息集合成员保护键{};
稳定编码 概念集合值域字段{}, 至少一个概念字段{}, 必含概念字段{};
稳定编码 概念集合保护节点类型{}, 概念集合保护来源字段{}, 概念集合成员保护键{};
稳定编码 需求引用保护键{}, 需求域引用保护键{};
const 特征消息成员读取接口* 消息成员读取器 = nullptr;
稳定编码 结构化分量字段{};
稳定编码 结构化分量节点类型{};
稳定编码 分量顺序字段{};
稳定编码 分量角色字段{};
稳定编码 分量材料类型字段{};
稳定编码 分量I64值域字段{};
稳定编码 分量单位字段{};
稳定编码 单位字段{};
稳定编码 比较规则字段{};
稳定编码 聚合规则字段{};
稳定编码 名称关系字段{};
稳定编码 正式I64类型关联字段{}, 指代正式类型关联字段{};
稳定编码 待完善特征概念节点类型{};
稳定编码 待完善特征概念登记字段{};
稳定编码 待完善特征概念来源字段{};
稳定编码 待完善特征概念词条字段{};
稳定编码 待完善特征概念构式字段{}, 待完善特征概念原文范围字段{}, 待完善I64声明上位字段{};
稳定编码 子类型适用存在概念字段{};
稳定编码 子类型定义来源字段{};
稳定编码 当前引用实例数字段{};

特征概念规则状态 校验需求引用组(const std::vector<稳定编码>& 组,
    const 特征需求成员读取接口* 接口,
    std::vector<基础联合节点快照>* 保护 = nullptr) {
    if (组.empty()) return 特征概念规则状态::已完成;
    if (!接口) return 特征概念规则状态::读取接口未装配;
    for (const auto 节点 : 组) {
        const auto 读取 = 接口->读取需求节点引用身份(节点);
        if (读取.状态 == 特征概念规则状态::内部不一致)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求节点引用核验", L"需求owner返回内部结构损坏。");
        if (读取.状态 != 特征概念规则状态::已完成) return 读取.状态;
        if (!读取.身份 || 读取.身份->需求节点 != 节点 || 读取.身份保护.empty())
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求节点引用核验", L"成功身份回执缺少D或保护快照。");
        if (保护) 保护->insert(保护->end(), 读取.身份保护.begin(), 读取.身份保护.end());
    }
    return 特征概念规则状态::已完成;
}

稳定编码 三维坐标X角色{};
稳定编码 三维坐标Y角色{};
稳定编码 三维坐标Z角色{};
稳定编码 三维尺寸X跨度角色{};
稳定编码 三维尺寸Y跨度角色{};
稳定编码 三维尺寸Z跨度角色{};
稳定编码 RGB红色角色{};
稳定编码 RGB绿色角色{};
稳定编码 RGB蓝色角色{};
先天特征概念集合 先天概念{};
const 概念_特征类* 恢复概念持有者 = nullptr;

struct 特征概念自键位置 final {
    std::string_view 标记;
    稳定编码* 节点;
};

// 结构标记固定，代码变量改名时不得改动字面值。
constexpr std::array<特征概念自键位置, 79> 特征概念自键组{{
    {"HY-Ego/7160/特征概念树/v1", &特征概念树},
    {"HY-Ego/7160/节点类型字段/v1", &节点类型字段},
    {"HY-Ego/7160/特征概念节点类型/v1", &特征概念节点类型},
    {"HY-Ego/7160/特征类别根节点类型/v1", &特征类别根节点类型},
    {"HY-Ego/7160/特征类别根登记字段/v1", &特征类别根登记字段},
    {"HY-Ego/7160/信息引用语义字段/v1", &信息引用语义字段},
    {"HY-Ego/7160/信息引用内容概念字段/v1", &信息引用内容概念字段},
    {"HY-Ego/7160/先天类型槽记录类型/v1", &先天类型槽记录类型},
    {"HY-Ego/7160/先天类型槽字段/v1", &先天类型槽字段},
    {"HY-Ego/7160/先天类型槽序号字段/v1", &先天类型槽序号字段},
    {"HY-Ego/7160/先天类型槽根字段/v1", &先天类型槽根字段},
    {"HY-Ego/7160/材料类型字段/v1", &材料类型字段},
    {"HY-Ego/7160/I64值域字段/v1", &I64值域字段},
    {"HY-Ego/7160/全材料值域字段/v1", &全材料值域字段},
    {"HY-Ego/7160/I64已知成员字段/v1", &I64已知成员字段},
    {"HY-Ego/7160/I64已知成员节点类型/v1", &I64已知成员节点类型},
    {"HY-Ego/7160/I64已知成员数值字段/v1", &I64已知成员数值字段},
    {"HY-Ego/7160/I64已知成员来源字段/v1", &I64已知成员来源字段},
    {"HY-Ego/7160/非I64值域字段/v1", &非I64值域字段},
    {"HY-Ego/7160/存在引用值域字段/v1", &存在引用值域字段},
    {"HY-Ego/7160/任务集合值域字段/v1", &任务集合值域字段},
    {"HY-Ego/7160/至少一个任务字段/v1", &至少一个任务字段},
    {"HY-Ego/7160/必含任务字段/v1", &必含任务字段},
    {"HY-Ego/7160/必含需求任务字段/v1", &必含需求任务字段},
    {"HY-Ego/7160/必含服务要求任务字段/v1", &必含服务要求任务字段},
    {"HY-Ego/7160/需求集合值域字段/v1", &需求集合值域字段},
    {"HY-Ego/7160/至少一个需求字段/v1", &至少一个需求字段},
    {"HY-Ego/7160/必含需求字段/v1", &必含需求字段},
    {"HY-Ego/7160/存在集合值域字段/v1", &存在集合值域字段},
    {"HY-Ego/7160/至少一个存在字段/v1", &至少一个存在字段},
    {"HY-Ego/7160/必含存在字段/v1", &必含存在字段},
    {"HY-Ego/7160/集合含概念成员字段/v1", &集合含概念成员字段},
    {"HY-Ego/7160/集合全部属于概念字段/v1", &集合全部属于概念字段},
    {"HY-Ego/7160/存在集合保护节点类型/v1", &存在集合保护节点类型},
    {"HY-Ego/7160/存在集合保护来源字段/v1", &存在集合保护来源字段},
    {"HY-Ego/7160/存在集合成员保护键/v1", &存在集合成员保护键},
    {"HY-Ego/7160/消息集合成员保护键/v1", &消息集合成员保护键},
    {"HY-Ego/7160/需求引用保护键/v1", &需求引用保护键},
    {"HY-Ego/7160/概念集合值域字段/v1", &概念集合值域字段},
    {"HY-Ego/7160/至少一个概念字段/v1", &至少一个概念字段},
    {"HY-Ego/7160/必含概念字段/v1", &必含概念字段},
    {"HY-Ego/7160/概念集合保护节点类型/v1", &概念集合保护节点类型},
    {"HY-Ego/7160/概念集合保护来源字段/v1", &概念集合保护来源字段},
    {"HY-Ego/7160/概念集合成员保护键/v1", &概念集合成员保护键},
    {"HY-Ego/7160/需求域引用保护键/v1", &需求域引用保护键},
    {"HY-Ego/7160/结构化分量字段/v1", &结构化分量字段},
    {"HY-Ego/7160/结构化分量节点类型/v1", &结构化分量节点类型},
    {"HY-Ego/7160/分量顺序字段/v1", &分量顺序字段},
    {"HY-Ego/7160/分量角色字段/v1", &分量角色字段},
    {"HY-Ego/7160/分量材料类型字段/v1", &分量材料类型字段},
    {"HY-Ego/7160/分量I64值域字段/v1", &分量I64值域字段},
    {"HY-Ego/7160/分量单位字段/v1", &分量单位字段},
    {"HY-Ego/7160/单位字段/v1", &单位字段},
    {"HY-Ego/7160/比较规则字段/v1", &比较规则字段},
    {"HY-Ego/7160/待完善特征概念节点类型/v1", &待完善特征概念节点类型},
    {"HY-Ego/7160/待完善特征概念登记字段/v1", &待完善特征概念登记字段},
    {"HY-Ego/7160/待完善特征概念来源字段/v1", &待完善特征概念来源字段},
    {"HY-Ego/7160/待完善特征概念词条字段/v1", &待完善特征概念词条字段},
    {"HY-Ego/7160/待完善特征概念构式字段/v1", &待完善特征概念构式字段},
    {"HY-Ego/7160/待完善特征概念原文范围字段/v1", &待完善特征概念原文范围字段},
    {"HY-Ego/7160/待完善I64声明上位字段/v1", &待完善I64声明上位字段},
    {"HY-Ego/7160/子类型适用存在概念字段/v1", &子类型适用存在概念字段},
    {"HY-Ego/7160/子类型定义来源字段/v1", &子类型定义来源字段},
    {"HY-Ego/7160/聚合规则字段/v1", &聚合规则字段},
    {"HY-Ego/7160/名称关系字段/v1", &名称关系字段},
    {"HY-Ego/7160/正式I64类型关联字段/v1", &正式I64类型关联字段},
    {"HY-Ego/7160/指代正式类型关联字段/v1", &指代正式类型关联字段},
    {"HY-Ego/7160/当前引用实例数字段/v1", &当前引用实例数字段},
    {"HY-Ego/7160/毫米单位/v1", &先天概念.毫米单位},
    {"HY-Ego/7160/摄氏度单位/v1", &先天概念.摄氏度单位},
    {"HY-Ego/7160/三维坐标X角色/v1", &三维坐标X角色},
    {"HY-Ego/7160/三维坐标Y角色/v1", &三维坐标Y角色},
    {"HY-Ego/7160/三维坐标Z角色/v1", &三维坐标Z角色},
    {"HY-Ego/7160/三维尺寸X跨度角色/v1", &三维尺寸X跨度角色},
    {"HY-Ego/7160/三维尺寸Y跨度角色/v1", &三维尺寸Y跨度角色},
    {"HY-Ego/7160/三维尺寸Z跨度角色/v1", &三维尺寸Z跨度角色},
    {"HY-Ego/7160/RGB红色角色/v1", &RGB红色角色},
    {"HY-Ego/7160/RGB绿色角色/v1", &RGB绿色角色},
    {"HY-Ego/7160/RGB蓝色角色/v1", &RGB蓝色角色},
}};

constexpr std::array<特征概念自键位置, 9> 先天概念自键组{{
    {"HY-Ego/7160/先天角色/三维空间坐标/v1", &先天概念.三维空间坐标},
    {"HY-Ego/7160/先天角色/三维空间尺寸/v1", &先天概念.三维空间尺寸},
    {"HY-Ego/7160/先天角色/RGB颜色/v1", &先天概念.RGB颜色},
    {"HY-Ego/7160/先天角色/二维轮廓/v1", &先天概念.二维轮廓},
    {"HY-Ego/7160/先天角色/三维体素/v1", &先天概念.三维体素},
    {"HY-Ego/7160/先天角色/服务任务集合/v1", &先天概念.服务任务集合},
    {"HY-Ego/7160/先天角色/服务对象需求集合/v1", &先天概念.服务对象需求集合},
    {"HY-Ego/7160/先天角色/交互对象集合/v1", &先天概念.交互对象集合},
    {"HY-Ego/7160/先天角色/需求/v1", &先天概念.需求},
}};

void 清空恢复概念引用(const 新_特征值类*& 值服务) noexcept {
    for (const auto& 项 : 特征概念自键组) *项.节点 = {};
    先天概念 = {};
    值服务 = nullptr;
    恢复概念持有者 = nullptr;
}

template<std::size_t N>
基础结构操作状态 发表特征概念键组(const std::array<特征概念自键位置, N>& 位置组) {
    std::array<基础自键定义, N> 定义{};
    for (std::size_t i = 0; i < 定义.size(); ++i) {
        const auto& 项 = 位置组[i];
        定义[i] = {项.标记, *项.节点};
    }
    return 发表基础结构自键(全局基础数据集, 定义);
}

std::array<特征概念定义, 9> 构造先天概念根定义(稳定编码 毫米单位,
    const std::array<稳定编码, 9>& 分量角色) {
    const auto 最小值 = (std::numeric_limits<std::int64_t>::min)();
    const auto 最大值 = (std::numeric_limits<std::int64_t>::max)();
    const auto 结构化 = [&](std::size_t 起点, std::optional<稳定编码> 单位, 特征概念I64闭区间 区间) {
        特征概念定义 定义;
        定义.材料类型 = 特征概念材料物理类型::I64数组;
        特征概念结构化I64值域 分量域;
        for (std::size_t i = 起点; i < 起点 + 3; ++i)
            分量域.分量.push_back({分量角色[i], 单位, {区间}});
        定义.值域 = std::move(分量域);
        定义.比较规则 = 特征概念比较规则::完整材料精确;
        定义.聚合规则 = 特征概念聚合规则::完整材料精确集合;
        return 定义;
    };
    const auto 全材料 = [](特征概念材料物理类型 类型,
        特征概念比较规则 比较 = 特征概念比较规则::完整材料精确,
        特征概念聚合规则 聚合 = 特征概念聚合规则::完整材料精确集合) {
        特征概念定义 定义;
        定义.材料类型 = 类型;
        定义.值域 = 特征概念全材料值域{};
        定义.比较规则 = 比较;
        定义.聚合规则 = 聚合;
        return 定义;
    };
    using M = 特征概念材料物理类型;
    using C = 特征概念比较规则;
    using A = 特征概念聚合规则;
    return {结构化(0, 毫米单位, {最小值, 最大值}), 结构化(3, 毫米单位, {0, 最大值}),
        结构化(6, std::nullopt, {0, 255}), 全材料(M::二维二值格), 全材料(M::三维二值格),
        全材料(M::U64数组, C::服务任务集合身份判等, A::不自动聚合),
        全材料(M::U64数组, C::需求集合身份判等), 全材料(M::U64数组, C::存在集合身份判等),
        全材料(M::需求节点引用, C::需求身份精确, A::不自动聚合)};
}


bool 结构已初始化() noexcept {
    return 有效(特征概念树)
        && 有效(节点类型字段)
        && 有效(特征概念节点类型)
        && 有效(特征类别根节点类型) && 有效(特征类别根登记字段)
        && 有效(信息引用语义字段) && 有效(信息引用内容概念字段)
        && 有效(先天类型槽记录类型) && 有效(先天类型槽字段) && 有效(先天类型槽序号字段) && 有效(先天类型槽根字段)
        && 有效(材料类型字段)
        && 有效(I64值域字段) && 有效(I64已知成员字段) && 有效(I64已知成员节点类型)
        && 有效(I64已知成员数值字段) && 有效(I64已知成员来源字段)
        && 有效(全材料值域字段)
        && 有效(非I64值域字段)
        && 有效(存在引用值域字段)
        && 有效(任务集合值域字段)
        && 有效(至少一个任务字段)
        && 有效(必含任务字段)
        && 有效(必含需求任务字段)
        && 有效(必含服务要求任务字段)
        && 有效(需求集合值域字段)
        && 有效(存在集合值域字段) && 有效(至少一个存在字段) && 有效(必含存在字段)
        && 有效(集合含概念成员字段) && 有效(集合全部属于概念字段)
        && 有效(存在集合保护节点类型) && 有效(存在集合保护来源字段) && 有效(存在集合成员保护键)
        && 有效(消息集合成员保护键)
        && 有效(概念集合值域字段) && 有效(至少一个概念字段) && 有效(必含概念字段)
        && 有效(概念集合保护节点类型) && 有效(概念集合保护来源字段) && 有效(概念集合成员保护键)
        && 有效(需求引用保护键) && 有效(需求域引用保护键)
        && 有效(至少一个需求字段)
        && 有效(必含需求字段)
        && 有效(结构化分量字段)
        && 有效(结构化分量节点类型)
        && 有效(分量顺序字段)
        && 有效(分量角色字段)
        && 有效(分量材料类型字段)
        && 有效(分量I64值域字段)
        && 有效(分量单位字段)
        && 有效(单位字段)
        && 有效(比较规则字段)
        && 有效(聚合规则字段)
        && 有效(名称关系字段)
        && 有效(待完善特征概念节点类型)
        && 有效(待完善特征概念登记字段)
        && 有效(待完善特征概念来源字段)
        && 有效(待完善特征概念词条字段)
        && 有效(待完善特征概念构式字段) && 有效(待完善特征概念原文范围字段) && 有效(待完善I64声明上位字段)
        && 有效(子类型适用存在概念字段)
        && 有效(子类型定义来源字段)
        && 有效(当前引用实例数字段);
}

bool 节点仍存在(稳定编码 节点) noexcept {
    return 有效(节点) && 全局基础数据集.查询节点(节点).has_value();
}

bool 结构仍存在() noexcept {
    return 结构已初始化()
        && 节点仍存在(特征概念树)
        && 节点仍存在(节点类型字段)
        && 节点仍存在(特征概念节点类型)
        && 节点仍存在(特征类别根节点类型) && 节点仍存在(特征类别根登记字段)
        && 节点仍存在(信息引用语义字段) && 节点仍存在(信息引用内容概念字段)
        && 节点仍存在(先天类型槽记录类型) && 节点仍存在(先天类型槽字段)
        && 节点仍存在(先天类型槽序号字段) && 节点仍存在(先天类型槽根字段)
        && 节点仍存在(材料类型字段)
        && 节点仍存在(I64值域字段) && 节点仍存在(I64已知成员字段) && 节点仍存在(I64已知成员节点类型)
        && 节点仍存在(I64已知成员数值字段) && 节点仍存在(I64已知成员来源字段)
        && 节点仍存在(全材料值域字段)
        && 节点仍存在(非I64值域字段)
        && 节点仍存在(存在引用值域字段)
        && 节点仍存在(任务集合值域字段)
        && 节点仍存在(至少一个任务字段)
        && 节点仍存在(必含任务字段)
        && 节点仍存在(必含需求任务字段)
        && 节点仍存在(必含服务要求任务字段)
        && 节点仍存在(需求集合值域字段)
        && 节点仍存在(存在集合值域字段) && 节点仍存在(至少一个存在字段) && 节点仍存在(必含存在字段)
        && 节点仍存在(集合含概念成员字段) && 节点仍存在(集合全部属于概念字段)
        && 节点仍存在(存在集合保护节点类型) && 节点仍存在(存在集合保护来源字段) && 节点仍存在(存在集合成员保护键)
        && 节点仍存在(消息集合成员保护键)
        && 节点仍存在(概念集合值域字段) && 节点仍存在(至少一个概念字段) && 节点仍存在(必含概念字段)
        && 节点仍存在(概念集合保护节点类型) && 节点仍存在(概念集合保护来源字段) && 节点仍存在(概念集合成员保护键)
        && 节点仍存在(需求引用保护键) && 节点仍存在(需求域引用保护键)
        && 节点仍存在(至少一个需求字段)
        && 节点仍存在(必含需求字段)
        && 节点仍存在(结构化分量字段)
        && 节点仍存在(结构化分量节点类型)
        && 节点仍存在(分量顺序字段)
        && 节点仍存在(分量角色字段)
        && 节点仍存在(分量材料类型字段)
        && 节点仍存在(分量I64值域字段)
        && 节点仍存在(分量单位字段)
        && 节点仍存在(单位字段)
        && 节点仍存在(比较规则字段)
        && 节点仍存在(聚合规则字段)
        && 节点仍存在(名称关系字段)
        && 节点仍存在(当前引用实例数字段);
}

稳定编码 新建结构节点() noexcept {
    // 字段定义节点只作为内部字段关系的键，不进入概念树外部根链。
    return 全局基础数据集.新建节点();
}

bool 是支持的材料类型(特征概念材料物理类型 类型) noexcept {
    switch (类型) {
    case 特征概念材料物理类型::I64标量:
    case 特征概念材料物理类型::U64数组:
    case 特征概念材料物理类型::I64数组:
    case 特征概念材料物理类型::UTF8字符串:
    case 特征概念材料物理类型::二维二值格:
    case 特征概念材料物理类型::三维二值格:
    case 特征概念材料物理类型::存在节点引用:
    case 特征概念材料物理类型::需求节点引用:
    case 特征概念材料物理类型::信息节点引用:
        return true;
    }
    return false;
}

bool 是支持的比较规则(特征概念比较规则 规则) noexcept {
    return 规则 == 特征概念比较规则::I64数值
        || 规则 == 特征概念比较规则::完整材料精确
        || 规则 == 特征概念比较规则::存在身份精确
        || 规则 == 特征概念比较规则::服务任务集合身份判等
        || 规则 == 特征概念比较规则::需求集合身份判等
        || 规则 == 特征概念比较规则::存在集合身份判等
        || 规则 == 特征概念比较规则::消息集合身份判等
        || 规则 == 特征概念比较规则::需求身份精确
        || 规则 == 特征概念比较规则::信息引用身份精确
        || 规则 == 特征概念比较规则::概念集合身份判等;
}

bool 是支持的聚合规则(特征概念聚合规则 规则) noexcept {
    return 规则 == 特征概念聚合规则::不自动聚合
        || 规则 == 特征概念聚合规则::I64连续值归组
        || 规则 == 特征概念聚合规则::完整材料精确集合;
}

bool 规范化I64区间组(std::vector<特征概念I64闭区间>& 区间组) {
    if (区间组.empty()) return false;
    for (const auto& 区间 : 区间组) {
        if (区间.下界 > 区间.上界) return false;
    }
    std::sort(区间组.begin(), 区间组.end(), [](const auto& 左, const auto& 右) {
        return 左.下界 < 右.下界
            || (左.下界 == 右.下界 && 左.上界 < 右.上界);
    });
    std::vector<特征概念I64闭区间> 归并;
    for (const auto& 区间 : 区间组) {
        if (归并.empty() || !相邻或重叠(归并.back(), 区间)) {
            归并.push_back(区间);
        } else if (区间.上界 > 归并.back().上界) {
            归并.back().上界 = 区间.上界;
        }
    }
    区间组 = std::move(归并);
    return true;
}

bool 规则与材料相容(const 特征概念定义& 定义) noexcept {
    if (定义.比较规则 == 特征概念比较规则::概念集合身份判等)
        return 定义.材料类型 == 特征概念材料物理类型::U64数组 && !定义.单位
            && 定义.聚合规则 == 特征概念聚合规则::完整材料精确集合
            && (std::holds_alternative<特征概念全材料值域>(定义.值域)
                || std::holds_alternative<特征概念概念集合值域>(定义.值域)
                || std::holds_alternative<std::vector<稳定编码>>(定义.值域));
    if (!是支持的材料类型(定义.材料类型)
        || !是支持的比较规则(定义.比较规则)
        || !是支持的聚合规则(定义.聚合规则)) {
        return false;
    }
    if (定义.材料类型 == 特征概念材料物理类型::信息节点引用) {
        const auto* 域 = std::get_if<特征概念信息引用值域>(&定义.值域);
        return 域 && 有效(域->内容概念)
            && (域->语义 == 信息引用语义::信息对象 || 域->语义 == 信息引用语义::概念定义)
            && 定义.比较规则 == 特征概念比较规则::信息引用身份精确
            && 定义.聚合规则 == 特征概念聚合规则::不自动聚合 && !定义.单位;
    }
    if (定义.材料类型 == 特征概念材料物理类型::需求节点引用) {
        return 定义.比较规则 == 特征概念比较规则::需求身份精确
            && 定义.聚合规则 == 特征概念聚合规则::不自动聚合 && !定义.单位
            && (std::holds_alternative<特征概念全材料值域>(定义.值域)
                || std::holds_alternative<std::vector<稳定编码>>(定义.值域));
    }
    if (定义.比较规则 == 特征概念比较规则::消息集合身份判等) {
        return 定义.材料类型 == 特征概念材料物理类型::U64数组 && !定义.单位
            && 定义.聚合规则 == 特征概念聚合规则::完整材料精确集合
            && (std::holds_alternative<特征概念全材料值域>(定义.值域)
                || std::holds_alternative<std::vector<稳定编码>>(定义.值域));
    }
    if (定义.比较规则 == 特征概念比较规则::存在集合身份判等) {
        return 定义.材料类型 == 特征概念材料物理类型::U64数组 && !定义.单位
            && 定义.聚合规则 == 特征概念聚合规则::完整材料精确集合
            && (std::holds_alternative<特征概念全材料值域>(定义.值域)
                || std::holds_alternative<特征概念存在集合值域>(定义.值域)
                || std::holds_alternative<std::vector<稳定编码>>(定义.值域));
    }
    if (定义.比较规则 == 特征概念比较规则::需求集合身份判等) {
        return 定义.材料类型 == 特征概念材料物理类型::U64数组
            && !定义.单位
            && 定义.聚合规则 == 特征概念聚合规则::完整材料精确集合
            && (std::holds_alternative<特征概念全材料值域>(定义.值域)
                || std::holds_alternative<特征概念需求集合值域>(定义.值域)
                || std::holds_alternative<std::vector<稳定编码>>(定义.值域));
    }
    if (定义.比较规则 == 特征概念比较规则::服务任务集合身份判等) {
        return 定义.材料类型 == 特征概念材料物理类型::U64数组
            && !定义.单位
            && 定义.聚合规则 == 特征概念聚合规则::不自动聚合
            && (std::holds_alternative<特征概念全材料值域>(定义.值域)
                || std::holds_alternative<特征概念任务集合值域>(定义.值域)
                || std::holds_alternative<std::vector<稳定编码>>(定义.值域));
    }
    if (定义.材料类型 == 特征概念材料物理类型::存在节点引用) {
        const auto* 引用域 = std::get_if<特征概念存在引用值域>(&定义.值域);
        return 引用域 && 有效(引用域->存在概念节点)
            && !定义.单位
            && 定义.比较规则 == 特征概念比较规则::存在身份精确
            && 定义.聚合规则 == 特征概念聚合规则::不自动聚合;
    }
    if (是I64类型(定义.材料类型)) {
        return 定义.比较规则 == 特征概念比较规则::I64数值
            && 定义.聚合规则 != 特征概念聚合规则::完整材料精确集合
            && (std::holds_alternative<std::vector<特征概念I64闭区间>>(定义.值域)
                || std::holds_alternative<特征概念I64已知值集>(定义.值域));
    }
    if (定义.比较规则 != 特征概念比较规则::完整材料精确
        || 定义.聚合规则 == 特征概念聚合规则::I64连续值归组) {
        return false;
    }
    if (std::holds_alternative<特征概念结构化I64值域>(定义.值域)) {
        return 定义.材料类型 == 特征概念材料物理类型::I64数组;
    }
    return std::holds_alternative<特征概念全材料值域>(定义.值域)
        || std::holds_alternative<std::vector<稳定编码>>(定义.值域);
}

// R102：概念成员与概念子集组排序去重；概念成员非空蕴含非空，"至少一个"标志归零。
template <class 集合> bool 规范化概念成员组(集合& x, bool& 至少一个) {
    for (auto* 组 : {&x.含概念成员组, &x.全部属于概念组}) {
        if (std::any_of(组->begin(), 组->end(), [](稳定编码 n) { return !有效(n); })) return false;
        std::sort(组->begin(), 组->end());
        组->erase(std::unique(组->begin(), 组->end()), 组->end());
    }
    if (!x.含概念成员组.empty()) 至少一个 = false;
    return true;
}

bool 规范化I64已知成员(特征概念I64已知值集& 域) {
    auto& 组 = 域.成员组;
    if (组.empty() || std::ranges::any_of(组, [](const auto& 项) { return !有效(项.采用来源); }))
        return false;
    std::ranges::sort(组, {}, &特征概念I64已知值成员::值);
    组.erase(std::unique(组.begin(), 组.end()), 组.end());
    return std::ranges::adjacent_find(组, {}, &特征概念I64已知值成员::值) == 组.end();
}

std::optional<特征概念定义> 规范化定义(const 特征概念定义& 输入) {
    if (!规则与材料相容(输入)) return std::nullopt;

    特征概念定义 结果 = 输入;
    if (auto* 域 = std::get_if<特征概念概念集合值域>(&结果.值域)) {
        auto& 组 = 域->必含概念节点组;
        std::sort(组.begin(), 组.end()); 组.erase(std::unique(组.begin(), 组.end()), 组.end());
        if (!组.empty()) 域->至少一个概念 = true;
        else if (!域->至少一个概念) 结果.值域 = 特征概念全材料值域{};
    }
    if (auto* 区间组 = std::get_if<std::vector<特征概念I64闭区间>>(&结果.值域)) {
        if (!规范化I64区间组(*区间组)) return std::nullopt;
    } else if (auto* 已知 = std::get_if<特征概念I64已知值集>(&结果.值域)) {
        if (!规范化I64已知成员(*已知)) return std::nullopt;
    } else if (auto* 节点组 = std::get_if<std::vector<稳定编码>>(&结果.值域)) {
        if ((节点组->empty() && 结果.材料类型 != 特征概念材料物理类型::需求节点引用)
            || std::any_of(节点组->begin(), 节点组->end(),
                [](稳定编码 节点) { return !有效(节点); })) {
            return std::nullopt;
        }
        std::sort(节点组->begin(), 节点组->end());
        节点组->erase(
            std::unique(节点组->begin(), 节点组->end()), 节点组->end());
    } else if (auto* 集合 = std::get_if<特征概念存在集合值域>(&结果.值域)) {
        auto& 组 = 集合->必含存在节点组;
        if (std::any_of(组.begin(), 组.end(), [](稳定编码 n) { return !有效(n); })) return {};
        std::sort(组.begin(), 组.end());
        组.erase(std::unique(组.begin(), 组.end()), 组.end());
        if (!组.empty()) 集合->至少一个存在 = false;
        if (!规范化概念成员组(*集合, 集合->至少一个存在)) return {};
    } else if (auto* 需求集合 = std::get_if<特征概念需求集合值域>(&结果.值域)) {
        auto& 组 = 需求集合->必含需求节点组;
        if (std::any_of(组.begin(), 组.end(),
            [](稳定编码 节点) { return !有效(节点); })) return std::nullopt;
        std::sort(组.begin(), 组.end());
        组.erase(std::unique(组.begin(), 组.end()), 组.end());
        if (!组.empty()) 需求集合->至少一个需求 = false;
        if (!规范化概念成员组(*需求集合, 需求集合->至少一个需求)) return std::nullopt;
    } else if (auto* 集合 = std::get_if<特征概念任务集合值域>(&结果.值域)) {
        for (auto* 组 : {&集合->必含任务节点组, &集合->必含需求任务组,
                &集合->必含服务要求任务组}) {
            if (std::any_of(组->begin(), 组->end(),
                [](稳定编码 节点) { return !有效(节点); })) return std::nullopt;
            std::sort(组->begin(), 组->end());
            组->erase(std::unique(组->begin(), 组->end()), 组->end());
        }
        if (!集合->必含任务节点组.empty() || !集合->必含需求任务组.empty()
            || !集合->必含服务要求任务组.empty()) {
            集合->至少一个任务 = false;
        }
        if (!规范化概念成员组(*集合, 集合->至少一个任务)) return std::nullopt;
    } else if (auto* 结构化 =
        std::get_if<特征概念结构化I64值域>(&结果.值域)) {
        if (结构化->分量.empty()) return std::nullopt;
        std::vector<稳定编码> 已有角色;
        for (auto& 分量 : 结构化->分量) {
            if (!有效(分量.角色) || !规范化I64区间组(分量.值域)
                || (分量.单位 && !有效(*分量.单位))) {
                return std::nullopt;
            }
            if (std::find(已有角色.begin(), 已有角色.end(), 分量.角色)
                != 已有角色.end()) {
                return std::nullopt;
            }
            已有角色.push_back(分量.角色);
        }
    }

    if (结果.单位 && !有效(*结果.单位)) return std::nullopt;
    if (std::any_of(结果.名称关系.begin(), 结果.名称关系.end(),
        [](稳定编码 节点) { return !有效(节点); })) {
        return std::nullopt;
    }
    std::sort(结果.名称关系.begin(), 结果.名称关系.end());
    结果.名称关系.erase(
        std::unique(结果.名称关系.begin(), 结果.名称关系.end()),
        结果.名称关系.end());
    return 结果;
}

特征概念定义 转为定义(const 特征概念信息& 信息) {
    return {
        信息.材料类型,
        信息.值域,
        信息.单位,
        信息.比较规则,
        信息.聚合规则,
        信息.名称关系};
}

特征概念规则状态 转换任务成员读取状态(特征任务成员读取状态 状态) noexcept {
    switch (状态) {
    case 特征任务成员读取状态::已读取: return 特征概念规则状态::已完成;
    case 特征任务成员读取状态::未装配: return 特征概念规则状态::读取接口未装配;
    case 特征任务成员读取状态::节点不存在: return 特征概念规则状态::值不存在;
    case 特征任务成员读取状态::资源失败: return 特征概念规则状态::资源失败;
    case 特征任务成员读取状态::结构不一致: return 特征概念规则状态::内部不一致;
    }
    return 特征概念规则状态::内部不一致;
}

using 任务需求身份组 = std::vector<std::pair<稳定编码, 稳定编码>>;

// 诊断责任：向上送出。接口只解码需求结构，不递归确认或其它领域锁。
特征概念规则状态 校验需求成员(
    const std::vector<稳定编码>& 成员, const 特征需求成员读取接口* 接口) {
    if (!接口) return 特征概念规则状态::读取接口未装配;
    for (const auto 节点 : 成员) {
        if (!有效(节点)) return 特征概念规则状态::入口拒绝;
        const auto 读取 = 接口->读取需求集合成员身份(节点);
        if (读取.状态 != 特征概念规则状态::已完成) return 读取.状态;
        if (!读取.身份 || 读取.身份->需求节点 != 节点
            || !有效(读取.身份->主体存在节点) || !读取.身份->被认知) {
            return 特征概念规则状态::内部不一致;
        }
    }
    return 特征概念规则状态::已完成;
}

特征概念规则状态 读取需求集合材料(
    const 特征概念准确值& 值, const 新_特征值类& 值服务,
    const 特征需求成员读取接口* 接口, std::vector<稳定编码>& 成员) {
    const auto* 节点 = std::get_if<稳定编码>(&值);
    if (!节点 || !有效(*节点)) return 特征概念规则状态::材料类型不相容;
    const auto 信息 = 值服务.获取特征值(*节点);
    if (!信息) return 特征概念规则状态::值不存在;
    const auto* 数组 = std::get_if<std::vector<std::uint64_t>>(&信息->材料);
    if (!数组 || 信息->物理类型 != 材料物理类型::U64数组)
        return 特征概念规则状态::材料类型不相容;
    成员.reserve(数组->size());
    for (const auto 编码 : *数组) 成员.push_back(稳定编码{编码});
    std::sort(成员.begin(), 成员.end());
    成员.erase(std::unique(成员.begin(), 成员.end()), 成员.end());
    return 校验需求成员(成员, 接口);
}

// R102（设计v0.2 §5.2—5.4）：蕴含、可满足性均为三态，未证明不等于不成立。
enum class 集合三态 : std::uint8_t { 成立 = 1, 不成立, 未能判定 };

template <class 集合> bool 有概念项(const 集合& x) {
    return !x.含概念成员组.empty() || !x.全部属于概念组.empty();
}

// 概念项蕴含证据：弱的概念成员C由强的同一概念成员、或“强全部属于C且强非空”证明；
// 弱的概念子集D由强的同一概念子集证明。未证明的项返回未能判定（不当作不成立）。
template <class 集合> 集合三态 概念项蕴含(const 集合& 强, bool 强非空, const 集合& 弱) {
    const auto 有 = [](const std::vector<稳定编码>& 组, 稳定编码 n) {
        return std::binary_search(组.begin(), 组.end(), n);
    };
    for (const auto C : 弱.含概念成员组)
        if (!有(强.含概念成员组, C) && !(强非空 && 有(强.全部属于概念组, C))) return 集合三态::未能判定;
    for (const auto D : 弱.全部属于概念组)
        if (!有(强.全部属于概念组, D)) return 集合三态::未能判定;
    return 集合三态::成立;
}

// 组合：旧部分（实例/标志）已得出真值。旧部分不成立且强无概念项时，强的最小见证集合即反例 → 不成立；
// 旧部分不成立而强有概念项时无法构造反例 → 未能判定；旧部分成立则取概念项证据。
template <class 集合> 集合三态 组合蕴含(bool 旧部分成立, const 集合& 强, bool 强非空, const 集合& 弱) {
    if (!旧部分成立) return 有概念项(强) ? 集合三态::未能判定 : 集合三态::不成立;
    if (!有概念项(弱)) return 集合三态::成立;
    return 概念项蕴含(强, 强非空, 弱);
}

// 两个约束的联合可满足性（§5.4）：无概念子集时恒可满足；有概念子集时，
// 实例成员对某概念子集证明不属于 → 不可满足；全部实例成员对全部概念子集证明属于，
// 且每个概念成员等于每个概念子集，且有非空要求时存在实例或概念成员 → 可满足；其余未能判定。
template <class 判定函数> 集合三态 约束联合可满足(
    const std::vector<稳定编码>& 实例并, const std::vector<稳定编码>& 概念成员并,
    const std::vector<稳定编码>& 概念子集并, bool 非空要求, bool 有未判身份要求, 判定函数&& 判定,
    特征概念规则状态& 状态) {
    状态 = 特征概念规则状态::已完成;
    if (概念子集并.empty()) return 集合三态::成立;
    bool 全部证明 = !有未判身份要求;
    for (const auto m : 实例并)
        for (const auto D : 概念子集并) {
            const auto r = 判定(m, D);
            if (r.状态 != 特征概念规则状态::已完成) { 状态 = r.状态; return 集合三态::未能判定; }
            if (r.归属 == 特征成员概念归属::不属于) return 集合三态::不成立;
            if (r.归属 != 特征成员概念归属::属于) 全部证明 = false;
        }
    for (const auto C : 概念成员并)
        for (const auto D : 概念子集并) if (C != D) 全部证明 = false;
    if (非空要求 && 实例并.empty() && 概念成员并.empty()) 全部证明 = false;
    return 全部证明 ? 集合三态::成立 : 集合三态::未能判定;
}

// 建立/更新前核验（v0.2 §3.1、§5.4）：概念节点须存在；单个约束被证明不可满足（实例成员
// 被证明不属于某概念子集）时拒绝。判定接口未装配或未知不拒绝（允许未能判定的值域）。
bool 集合概念项可建立(const 特征概念值域& 域, const 特征存在成员读取接口* 存在,
    const 特征需求成员读取接口* 需求, const 特征任务成员读取接口* 任务) {
    const auto 检 = [](const auto& x, const std::vector<稳定编码>& 实例, auto&& 判) {
        for (const auto* 组 : {&x.含概念成员组, &x.全部属于概念组})
            for (const auto C : *组) if (!节点仍存在(C)) return false;
        for (const auto D : x.全部属于概念组)
            for (const auto m : 实例) {
                const auto r = 判(m, D);
                if (r.状态 == 特征概念规则状态::已完成 && r.归属 == 特征成员概念归属::不属于) return false;
            }
        return true;
    };
    if (const auto* x = std::get_if<特征概念存在集合值域>(&域))
        return 检(*x, x->必含存在节点组, [&](稳定编码 m, 稳定编码 D) {
            return 存在 ? 存在->判定存在集合成员概念(m, D) : 特征成员概念归属结果{}; });
    if (const auto* x = std::get_if<特征概念需求集合值域>(&域))
        return 检(*x, x->必含需求节点组, [&](稳定编码 m, 稳定编码 D) {
            return 需求 ? 需求->判定需求集合成员概念(m, D) : 特征成员概念归属结果{}; });
    if (const auto* x = std::get_if<特征概念任务集合值域>(&域))
        return 检(*x, x->必含任务节点组, [&](稳定编码 m, 稳定编码 D) {
            return 任务 ? 任务->判定任务集合成员概念(m, D) : 特征成员概念归属结果{}; });
    return true;
}

// 由三态蕴含与可相交性组合值域关系；无法定论返回空（调用方给出“成员归属未知”）。
std::optional<特征概念值域关系> 组合约束关系(集合三态 左含右, 集合三态 右含左, 集合三态 可相交) {
    using R = 特征概念值域关系;
    if (左含右 == 集合三态::成立 && 右含左 == 集合三态::成立) return R::相等;
    if (左含右 == 集合三态::成立 && 右含左 == 集合三态::不成立) return R::左包含右;
    if (右含左 == 集合三态::成立 && 左含右 == 集合三态::不成立) return R::右包含左;
    if (左含右 == 集合三态::不成立 && 右含左 == 集合三态::不成立) {
        if (可相交 == 集合三态::成立) return R::相交;
        if (可相交 == 集合三态::不成立) return R::分离;
    }
    return std::nullopt;
}

std::vector<稳定编码> 并集(const std::vector<稳定编码>& a, const std::vector<稳定编码>& b) {
    std::vector<稳定编码> r;
    std::set_union(a.begin(), a.end(), b.begin(), b.end(), std::back_inserter(r));
    return r;
}

// R102：按概念成员与概念子集核验当前成员。判定返回非已完成时原样返回（工程/重读路径）；
// 不满足置位；无不满足而有未知时记入未知组，由调用方映射为“成员归属未知”。
template <class 判定函数> 特征概念规则状态 核验概念成员项(
    const std::vector<稳定编码>& 含组, const std::vector<稳定编码>& 全部组,
    const std::vector<稳定编码>& 成员, 判定函数&& 判定,
    std::vector<稳定编码>& 缺少, std::vector<稳定编码>& 不属于, std::vector<稳定编码>& 未知,
    bool& 不满足) {
    for (const auto C : 含组) {
        bool 有属于 = false, 有未知 = false;
        for (const auto m : 成员) {
            const auto r = 判定(m, C);
            if (r.状态 != 特征概念规则状态::已完成) return r.状态;
            if (r.归属 == 特征成员概念归属::属于) { 有属于 = true; break; }
            if (r.归属 == 特征成员概念归属::未知) 有未知 = true;
        }
        if (有属于) continue;
        if (有未知) 未知.push_back(C);
        else { 缺少.push_back(C); 不满足 = true; }
    }
    for (const auto D : 全部组) {
        bool 有不属于 = false, 有未知 = false;
        for (const auto m : 成员) {
            const auto r = 判定(m, D);
            if (r.状态 != 特征概念规则状态::已完成) return r.状态;
            if (r.归属 == 特征成员概念归属::不属于) { 有不属于 = true; break; }
            if (r.归属 == 特征成员概念归属::未知) 有未知 = true;
        }
        if (有不属于) { 不属于.push_back(D); 不满足 = true; }
        else if (有未知) 未知.push_back(D);
    }
    return 特征概念规则状态::已完成;
}

集合三态 需求约束蕴含(const 特征概念需求集合值域& 强,
    const 特征概念需求集合值域& 弱) {
    const bool 强非空 = 强.至少一个需求 || !强.必含需求节点组.empty() || !强.含概念成员组.empty();
    const bool 旧 = (!弱.至少一个需求 || 强非空)
        && std::includes(强.必含需求节点组.begin(), 强.必含需求节点组.end(),
            弱.必含需求节点组.begin(), 弱.必含需求节点组.end());
    return 组合蕴含(旧, 强, 强非空, 弱);
}

特征概念规则状态 读取真实任务身份(
    稳定编码 任务, const 特征任务成员读取接口* 接口,
    任务需求身份组& 身份组) {
    if (!接口) return 特征概念规则状态::读取接口未装配;
    if (!有效(任务)) return 特征概念规则状态::入口拒绝;
    const auto 读取 = 接口->读取任务所属需求(任务);
    const auto 状态 = 转换任务成员读取状态(读取.状态);
    if (状态 != 特征概念规则状态::已完成) return 状态;
    if (!读取.需求节点 || !有效(*读取.需求节点)) {
        return 特征概念规则状态::内部不一致;
    }
    身份组.emplace_back(任务, *读取.需求节点);
    // R108：同项成员由同一任务服务；每个服务需求各登记一条身份。
    for (const auto d : 接口->读取任务服务需求组(任务))
        if (d != *读取.需求节点) 身份组.emplace_back(任务, d);
    return 特征概念规则状态::已完成;
}

特征概念规则状态 校验集合目标身份(
    const 特征概念任务集合值域& 目标,
    const 特征任务成员读取接口* 接口,
    任务需求身份组& 指定任务身份) {
    if (!接口) return 特征概念规则状态::读取接口未装配;
    for (const auto 任务 : 目标.必含任务节点组) {
        const auto 状态 = 读取真实任务身份(任务, 接口, 指定任务身份);
        if (状态 != 特征概念规则状态::已完成) return 状态;
    }
    for (const auto 需求 : 目标.必含需求任务组) {
        if (!有效(需求)) return 特征概念规则状态::入口拒绝;
        const auto 状态 = 接口->验证正式需求(需求);
        if (状态 != 特征概念规则状态::已完成) return 状态;
    }
    for (const auto 确认 : 目标.必含服务要求任务组) {
        if (!有效(确认)) return 特征概念规则状态::入口拒绝;
        const auto 状态 = 接口->验证正式服务要求(确认);
        if (状态 != 特征概念规则状态::已完成) return 状态;
    }
    return 特征概念规则状态::已完成;
}

集合三态 任务集合约束蕴含(
    const 特征概念任务集合值域& 强,
    const 任务需求身份组& 强身份,
    const 特征概念任务集合值域& 弱,
    const 任务需求身份组& 弱身份) {
    const auto 包含 = [](const auto& 组, 稳定编码 节点) {
        return std::binary_search(组.begin(), 组.end(), 节点);
    };
    const bool 强非空 = 强.至少一个任务 || !强.必含任务节点组.empty() || !强.必含需求任务组.empty()
        || !强.必含服务要求任务组.empty() || !强.含概念成员组.empty();
    const auto 旧部分 = [&] {
        if (弱.至少一个任务 && !强非空) return false;
        // 正式端口已证明一个需求唯一对应其服务任务，因此需求约束也可证明身份。
        // R108：同一任务可有多条（服务多个需求）——任一条被强约束覆盖即证明该任务。
        std::map<稳定编码, bool> 已证;
        for (const auto& [任务, 需求] : 弱身份) {
            auto& v = 已证[任务];
            if (包含(强.必含任务节点组, 任务) || 包含(强.必含需求任务组, 需求)) v = true;
        }
        for (const auto& [任务, v] : 已证) if (!v) return false;
        for (const auto 需求 : 弱.必含需求任务组) {
            if (!包含(强.必含需求任务组, 需求)
                && !std::any_of(强身份.begin(), 强身份.end(),
                    [&](const auto& 项) { return 项.second == 需求; })) return false;
        }
        for (const auto 确认 : 弱.必含服务要求任务组) {
            if (!包含(强.必含服务要求任务组, 确认)) return false;
        }
        return true;
    };
    return 组合蕴含(旧部分(), 强, 强非空, 弱);
}

// 只展开已经正式采用的身份，不以同义文本或未来可能形成的D证明包含。
// 诊断责任：向上送出；端口只读物理来源，不进入fresh概念语义核验。
特征概念规则状态 展开集合确认来源(
    特征概念任务集合值域& 域, const 特征任务成员读取接口* 接口,
    std::vector<std::pair<稳定编码, 特征任务成员读取结果>>& 本次来源组) {
    if (域.必含服务要求任务组.empty()) return 特征概念规则状态::已完成;
    if (!接口) return 特征概念规则状态::读取接口未装配;
    std::vector<稳定编码> 未采用;
    for (const auto 确认 : 域.必含服务要求任务组) {
        auto 已读 = std::find_if(本次来源组.begin(), 本次来源组.end(),
            [&](const auto& 项) { return 项.first == 确认; });
        if (已读 == 本次来源组.end()) {
            本次来源组.emplace_back(确认, 接口->读取服务要求对应需求(确认));
            已读 = std::prev(本次来源组.end());
        }
        const auto& 来源 = 已读->second;
        const auto 状态 = 转换任务成员读取状态(来源.状态);
        if (状态 != 特征概念规则状态::已完成) return 状态;
        if (来源.需求节点) {
            if (!有效(*来源.需求节点)) return 特征概念规则状态::内部不一致;
            域.必含需求任务组.push_back(*来源.需求节点);
        } else 未采用.push_back(确认);
    }
    域.必含服务要求任务组 = std::move(未采用);
    std::sort(域.必含需求任务组.begin(), 域.必含需求任务组.end());
    域.必含需求任务组.erase(std::unique(域.必含需求任务组.begin(),
        域.必含需求任务组.end()), 域.必含需求任务组.end());
    return 特征概念规则状态::已完成;
}

std::optional<特征概念值域> 规范化待比较值域(特征概念材料物理类型, const 特征概念值域&);
using 需求快照签名组 = std::map<std::vector<稳定编码>, 稳定编码>;
特征概念规则状态 规范需求快照(const std::vector<稳定编码>& 材料,
    const 新_特征值类* 值服务, const 特征需求成员读取接口* 接口, 需求快照签名组& out) {
    if (!值服务) return 特征概念规则状态::读取接口未装配;
    for (const auto n : 材料) {
        std::vector<稳定编码> 签名;
        const auto s = 读取需求集合材料(n, *值服务, 接口, 签名);
        if (s != 特征概念规则状态::已完成) return s;
        const auto [i, 新] = out.emplace(std::move(签名), n);
        if (!新 && n < i->second) i->second = n;
    }
    return 特征概念规则状态::已完成;
}
特征概念值域比较结果 需求规则域关系(const 特征概念定义& 定义,
    const 特征概念值域& 左域, const 特征概念值域& 右域,
    const 新_特征值类* 值服务, const 特征需求成员读取接口* 接口) {
    特征概念值域比较结果 r;
    if (定义.比较规则 != 特征概念比较规则::需求集合身份判等
        || 定义.材料类型 != 特征概念材料物理类型::U64数组) return r;
    const auto l = 规范化待比较值域(定义.材料类型, 左域);
    const auto z = 规范化待比较值域(定义.材料类型, 右域);
    if (!l || !z) { r.状态 = 特征概念规则状态::材料类型不相容; return r; }
    const auto* lf = std::get_if<std::vector<稳定编码>>(&*l);
    const auto* rf = std::get_if<std::vector<稳定编码>>(&*z);
    const auto* lc = std::get_if<特征概念需求集合值域>(&*l);
    const auto* rc = std::get_if<特征概念需求集合值域>(&*z);
    const bool lu = std::holds_alternative<特征概念全材料值域>(*l);
    const bool ru = std::holds_alternative<特征概念全材料值域>(*z);
    if ((!lf && !lc && !lu) || (!rf && !rc && !ru)) { r.状态 = 特征概念规则状态::材料类型不相容; return r; }
    需求快照签名组 a, b;
    for (const auto& pair : {std::pair{lf, &a}, std::pair{rf, &b}}) if (pair.first) {
        r.状态 = 规范需求快照(*pair.first, 值服务, 接口, *pair.second);
        if (r.状态 != 特征概念规则状态::已完成) return r;
    }
    for (const auto* c : {lc, rc}) if (c) {
        r.状态 = 校验需求成员(c->必含需求节点组, 接口);
        if (r.状态 != 特征概念规则状态::已完成) return r;
    }
    特征概念规则状态 依赖状态 = 特征概念规则状态::已完成;
    const auto 满足 = [&](const auto& 签名, const 特征概念需求集合值域& c) -> 集合三态 {
        if (!((!c.至少一个需求 || !签名.empty())
            && std::includes(签名.begin(), 签名.end(), c.必含需求节点组.begin(), c.必含需求节点组.end())))
            return 集合三态::不成立;
        if (!有概念项(c)) return 集合三态::成立;
        if (!接口) { 依赖状态 = 特征概念规则状态::读取接口未装配; return 集合三态::未能判定; }
        std::vector<稳定编码> 缺, 不, 未; bool 不满足 = false;
        const auto s = 核验概念成员项(c.含概念成员组, c.全部属于概念组, 签名,
            [&](稳定编码 m, 稳定编码 C) { return 接口->判定需求集合成员概念(m, C); }, 缺, 不, 未, 不满足);
        if (s != 特征概念规则状态::已完成) { 依赖状态 = s; return 集合三态::未能判定; }
        return 不满足 ? 集合三态::不成立 : 未.empty() ? 集合三态::成立 : 集合三态::未能判定;
    };
    bool 左含右 = false, 右含左 = false, 相交 = true;
    if (lf && rf) {
        左含右 = std::all_of(b.begin(), b.end(), [&](const auto& x) { return a.contains(x.first); });
        右含左 = std::all_of(a.begin(), a.end(), [&](const auto& x) { return b.contains(x.first); });
        相交 = std::any_of(a.begin(), a.end(), [&](const auto& x) { return b.contains(x.first); });
    } else if (lf || rf) {
        const auto& f = lf ? a : b;
        const auto* c = lf ? rc : lc;
        std::size_t 命中 = 0, 未命中 = 0, 未知 = 0;
        for (const auto& x : f) {
            const auto t = c ? 满足(x.first, *c) : 集合三态::成立;
            if (依赖状态 != 特征概念规则状态::已完成) { r.状态 = 依赖状态; return r; }
            (t == 集合三态::成立 ? 命中 : t == 集合三态::不成立 ? 未命中 : 未知)++;
        }
        if (未知 && !(命中 && 未命中)) { r.状态 = 特征概念规则状态::成员归属未知; return r; }
        相交 = 命中 != 0;
        if (lf) 右含左 = 命中 == f.size(); else 左含右 = 命中 == f.size();
    } else {
        const 特征概念需求集合值域 空约束{};
        const auto& a域 = lc ? *lc : 空约束;
        const auto& b域 = rc ? *rc : 空约束;
        const auto 非空 = [](const 特征概念需求集合值域& x) {
            return x.至少一个需求 || !x.必含需求节点组.empty() || !x.含概念成员组.empty(); };
        const auto 可相交 = 约束联合可满足(并集(a域.必含需求节点组, b域.必含需求节点组),
            并集(a域.含概念成员组, b域.含概念成员组), 并集(a域.全部属于概念组, b域.全部属于概念组),
            非空(a域) || 非空(b域), false,
            [&](稳定编码 m, 稳定编码 D) { return 接口 ? 接口->判定需求集合成员概念(m, D) : 特征成员概念归属结果{}; },
            依赖状态);
        if (依赖状态 != 特征概念规则状态::已完成) { r.状态 = 依赖状态; return r; }
        const auto 关系 = 组合约束关系(需求约束蕴含(b域, a域), 需求约束蕴含(a域, b域), 可相交);
        if (!关系) { r.状态 = 特征概念规则状态::成员归属未知; return r; }
        r.关系 = *关系; r.状态 = 特征概念规则状态::已完成; return r;
    }
    r.关系 = 左含右 && 右含左 ? 特征概念值域关系::相等
        : 左含右 ? 特征概念值域关系::左包含右 : 右含左 ? 特征概念值域关系::右包含左
        : 相交 ? 特征概念值域关系::相交 : 特征概念值域关系::分离;
    r.状态 = 特征概念规则状态::已完成; return r;
}

struct 存在保护读取 final {
    std::optional<基础联合节点快照> 快照;
    std::vector<基础字段关系> 成员字段;
};
存在保护读取 读取存在保护(稳定编码 来源) {
    const auto 引用 = 全局基础数据集.查询目标字段(来源, 存在集合保护来源字段);
    if (引用.empty()) return {};
    if (引用.size() != 1) throw std::logic_error("duplicate existence-set protection");
    auto b = 全局基础数据集.查询节点组完整结构({引用.front().所属节点});
    if (b.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (b.状态 != 基础结构操作状态::已完成 || b.节点组.size() != 1 || !b.节点组[0].快照)
        throw std::logic_error("unreadable existence-set protection");
    存在保护读取 out{std::move(*b.节点组[0].快照), {}};
    unsigned 类型数 = 0, 来源数 = 0;
    std::set<稳定编码> 成员;
    for (const auto& f : out.快照->结构.字段组) {
        const auto* n = std::get_if<稳定编码>(&f.内容);
        if (!n || !有效(*n)) throw std::logic_error("invalid protection field");
        if (f.字段节点 == 节点类型字段 && *n == 存在集合保护节点类型) ++类型数;
        else if (f.字段节点 == 存在集合保护来源字段 && *n == 来源) ++来源数;
        else if (f.字段节点 == 存在集合成员保护键 && 成员.insert(*n).second) out.成员字段.push_back(f);
        else throw std::logic_error("unknown or duplicate protection field");
    }
    if (类型数 != 1 || 来源数 != 1 || !out.快照->入向字段组.empty()
        || !out.快照->入向外部关系组.empty() || !out.快照->出向外部关系组.empty())
        throw std::logic_error("invalid protection structure");
    return out;
}

std::vector<稳定编码> 保护成员组(const 存在保护读取& g) {
    std::vector<稳定编码> out;
    for (const auto& f : g.成员字段) out.push_back(std::get<稳定编码>(f.内容));
    std::sort(out.begin(), out.end());
    return out;
}
std::vector<稳定编码> 存在材料成员(稳定编码 n, const 新_特征值类& v) {
    const auto m = v.获取特征值(n);
    const auto* a = m ? std::get_if<std::vector<std::uint64_t>>(&m->材料) : nullptr;
    if (!a || m->物理类型 != 材料物理类型::U64数组)
        throw std::logic_error("existence-set source material invalid");
    std::vector<稳定编码> out;
    for (const auto x : *a) {
        if (!有效(稳定编码{x})) throw std::logic_error("zero existence member");
        out.push_back(稳定编码{x});
    }
    std::sort(out.begin(), out.end());
    out.erase(std::unique(out.begin(), out.end()), out.end());
    return out;
}
std::vector<基础联合节点快照> 查找存在成员保护来源(
    稳定编码 e, const 新_特征值类* v) {
    if (!v) return {};
    for (const auto& f : 全局基础数据集.查询目标字段(e, 存在集合成员保护键)) {
        const auto 来源 = 读取唯一节点字段(f.所属节点, 存在集合保护来源字段);
        if (!来源) throw std::logic_error("existence-set proof has no source");
        const auto g = 读取存在保护(*来源);
        if (!g.快照 || g.快照->结构.节点.编码 != f.所属节点
            || std::find(g.成员字段.begin(), g.成员字段.end(), f) == g.成员字段.end())
            throw std::logic_error("existence-set source proof mismatch");
        const auto b = 全局基础数据集.查询节点组完整结构({*来源});
        if (b.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
        if (b.状态 != 基础结构操作状态::已完成 || b.节点组.size()!=1 || !b.节点组[0].快照)
            throw std::logic_error("existence-set source unreadable");
        std::vector<稳定编码> 成员;
        if (v->获取特征值(*来源)) 成员 = 存在材料成员(*来源, *v);
        else {
            const auto& fields = b.节点组[0].快照->结构.字段组;
            const auto 单项 = [&](稳定编码 key) -> const 基础字段关系& {
                const 基础字段关系* found = nullptr;
                for (const auto& x : fields) if (x.字段节点 == key) {
                    if (found) throw std::logic_error("duplicate domain proof field");
                    found = &x;
                }
                if (!found) throw std::logic_error("missing domain proof field");
                return *found;
            };
            const auto 数 = [&](稳定编码 key) {
                const auto* value = std::get_if<基础值>(&单项(key).内容);
                const auto* n = value ? std::get_if<std::int64_t>(&value->材料) : nullptr;
                if (!n) throw std::logic_error("invalid domain proof scalar");
                return *n;
            };
            if (std::get<稳定编码>(单项(节点类型字段).内容) != 特征概念节点类型
                || 数(材料类型字段) != static_cast<std::int64_t>(特征概念材料物理类型::U64数组)
                || 数(比较规则字段) != static_cast<std::int64_t>(特征概念比较规则::存在集合身份判等)
                || 数(存在集合值域字段) != 1)
                throw std::logic_error("existence-set domain proof invalid");
            const auto nonempty = 数(至少一个存在字段);
            if (nonempty != 0 && nonempty != 1) throw std::logic_error("invalid domain nonempty");
            特征概念定义 definition;
            definition.材料类型 = 特征概念材料物理类型::U64数组;
            definition.比较规则 = 特征概念比较规则::存在集合身份判等;
            definition.聚合规则 = static_cast<特征概念聚合规则>(数(聚合规则字段));
            if (数(当前引用实例数字段) < 0) throw std::logic_error("invalid domain reference count");
            for (const auto& x : fields) {
                if (x.字段节点 == 必含存在字段) {
                    const auto* member = std::get_if<稳定编码>(&x.内容);
                    if (!member || !有效(*member)) throw std::logic_error("invalid domain member");
                    成员.push_back(*member);
                } else if (x.字段节点 == 名称关系字段) {
                    const auto* name = std::get_if<稳定编码>(&x.内容);
                    if (!name || !有效(*name)) throw std::logic_error("invalid domain name");
                    definition.名称关系.push_back(*name);
                } else if (x.字段节点 != 节点类型字段 && x.字段节点 != 材料类型字段
                    && x.字段节点 != 比较规则字段 && x.字段节点 != 聚合规则字段
                    && x.字段节点 != 存在集合值域字段 && x.字段节点 != 至少一个存在字段
                    && x.字段节点 != 当前引用实例数字段)
                    throw std::logic_error("mixed or unknown domain proof field");
            }
            std::sort(成员.begin(), 成员.end());
            if (std::adjacent_find(成员.begin(), 成员.end()) != 成员.end())
                throw std::logic_error("duplicate domain member");
            definition.值域 = 特征概念存在集合值域{成员, nonempty != 0};
            const auto normalized = 规范化定义(definition);
            if (!normalized || normalized->值域 != definition.值域
                || normalized->名称关系.size() != definition.名称关系.size())
                throw std::logic_error("invalid domain proof definition");
        }
        if (成员 != 保护成员组(g) || !std::binary_search(成员.begin(), 成员.end(), e))
            throw std::logic_error("existence-set source membership mismatch");
        // 来源V不可变；D由本FC锁保护。身份持续性只需冻结G，
        // 不把V/D无关入向引用变化重新引入成员接纳。
        return {*g.快照};
    }
    return {};
}
特征概念规则状态 校验存在成员(
    const std::vector<稳定编码>& 成员, const 特征存在成员读取接口* 接口,
    const 新_特征值类* 值服务 = nullptr) {
    for (const auto 节点 : 成员) {
        if (!有效(节点)) return 特征概念规则状态::入口拒绝;
        if (!查找存在成员保护来源(节点, 值服务).empty()) continue;
        if (!接口) return 特征概念规则状态::读取接口未装配;
        const auto 读取 = 接口->读取存在集合成员身份(节点);
        if (读取.状态 != 特征概念规则状态::已完成) return 读取.状态;
        if (读取.存在节点 != 节点 || 读取.身份保护.size() != 2
            || 读取.身份保护.front().结构.节点.编码 != 节点
            || 读取.身份保护.back().结构.节点.编码 == 节点) {
            return 特征概念规则状态::内部不一致;
        }
    }
    return 特征概念规则状态::已完成;
}

特征概念规则状态 读取存在集合材料(
    const 特征概念准确值& 值, const 新_特征值类& 值服务,
    const 特征存在成员读取接口* 接口, std::vector<稳定编码>& 成员) {
    const auto* 节点 = std::get_if<稳定编码>(&值);
    if (!节点 || !有效(*节点)) return 特征概念规则状态::材料类型不相容;
    const auto 信息 = 值服务.获取特征值(*节点);
    if (!信息) return 特征概念规则状态::值不存在;
    const auto* 数组 = std::get_if<std::vector<std::uint64_t>>(&信息->材料);
    if (!数组 || 信息->物理类型 != 材料物理类型::U64数组)
        return 特征概念规则状态::材料类型不相容;
    成员.reserve(数组->size());
    for (const auto 编码 : *数组) 成员.push_back(稳定编码{编码});
    std::sort(成员.begin(), 成员.end());
    成员.erase(std::unique(成员.begin(), 成员.end()), 成员.end());
    const auto g = 读取存在保护(*节点);
    if (g.快照) return 保护成员组(g) == 成员
        ? 特征概念规则状态::已完成 : 特征概念规则状态::内部不一致;
    return 校验存在成员(成员, 接口, &值服务);
}

特征概念规则状态 读取消息集合材料(
    const 特征概念准确值& 值, const 新_特征值类& 值服务,
    std::vector<稳定编码>& 输出, std::vector<基础联合节点快照>* 保护 = nullptr) {
    using S = 特征概念规则状态;
    if (!消息成员读取器) return S::读取接口未装配;
    const auto* n = std::get_if<稳定编码>(&值);
    if (!n || !有效(*n)) return S::材料类型不相容;
    const auto v = 值服务.获取特征值(*n);
    if (!v) return S::值不存在;
    const auto* a = std::get_if<std::vector<std::uint64_t>>(&v->材料);
    if (!a || v->物理类型 != 材料物理类型::U64数组) return S::材料类型不相容;
    std::vector<稳定编码> 成员;
    std::vector<基础联合节点快照> 快照;
    for (const auto x : *a) 成员.push_back(稳定编码{x});
    std::sort(成员.begin(), 成员.end());
    成员.erase(std::unique(成员.begin(), 成员.end()), 成员.end());
    for (const auto m : 成员) {
        if (!有效(m)) return S::入口拒绝;
        const auto r = 消息成员读取器->读取消息集合成员身份(m);
        if (r.状态 != S::已完成) return r.状态;
        if (r.消息节点 != m || r.身份保护.empty()) return S::内部不一致;
        bool 有自身 = false;
        for (const auto& s : r.身份保护) {
            if (s.结构.节点.编码 == m) 有自身 = true;
            const auto i = std::find_if(快照.begin(), 快照.end(), [&](const auto& x) {
                return x.结构.节点.编码 == s.结构.节点.编码;
            });
            if (i == 快照.end()) 快照.push_back(s);
            else if (i->结构.节点 != s.结构.节点 || i->结构.字段组 != s.结构.字段组
                || i->入向字段组 != s.入向字段组 || i->入向外部关系组 != s.入向外部关系组
                || i->出向外部关系组 != s.出向外部关系组) return S::前提已变化;
        }
        if (!有自身) return S::内部不一致;
    }
    输出 = std::move(成员);
    if (保护) *保护 = std::move(快照);
    return S::已完成;
}

集合三态 存在约束蕴含(const 特征概念存在集合值域& 强,
    const 特征概念存在集合值域& 弱) {
    const bool 强非空 = 强.至少一个存在 || !强.必含存在节点组.empty() || !强.含概念成员组.empty();
    const bool 旧 = (!弱.至少一个存在 || 强非空)
        && std::includes(强.必含存在节点组.begin(), 强.必含存在节点组.end(),
            弱.必含存在节点组.begin(), 弱.必含存在节点组.end());
    return 组合蕴含(旧, 强, 强非空, 弱);
}


using 存在快照签名组 = std::map<std::vector<稳定编码>, 稳定编码>;
特征概念规则状态 规范存在快照(const std::vector<稳定编码>& 材料,
    const 新_特征值类* 值服务, const 特征存在成员读取接口* 接口, 存在快照签名组& out) {
    if (!值服务) return 特征概念规则状态::读取接口未装配;
    for (const auto n : 材料) {
        std::vector<稳定编码> 签名;
        const auto s = 读取存在集合材料(n, *值服务, 接口, 签名);
        if (s != 特征概念规则状态::已完成) return s;
        const auto [i, 新] = out.emplace(std::move(签名), n);
        if (!新 && n < i->second) i->second = n;
    }
    return 特征概念规则状态::已完成;
}
特征概念值域比较结果 存在规则域关系(const 特征概念定义& 定义,
    const 特征概念值域& 左域, const 特征概念值域& 右域,
    const 新_特征值类* 值服务, const 特征存在成员读取接口* 接口) {
    特征概念值域比较结果 r;
    if (定义.比较规则 != 特征概念比较规则::存在集合身份判等
        || 定义.材料类型 != 特征概念材料物理类型::U64数组) return r;
    const auto l = 规范化待比较值域(定义.材料类型, 左域);
    const auto z = 规范化待比较值域(定义.材料类型, 右域);
    if (!l || !z) { r.状态 = 特征概念规则状态::材料类型不相容; return r; }
    const auto* lf = std::get_if<std::vector<稳定编码>>(&*l);
    const auto* rf = std::get_if<std::vector<稳定编码>>(&*z);
    const auto* lc = std::get_if<特征概念存在集合值域>(&*l);
    const auto* rc = std::get_if<特征概念存在集合值域>(&*z);
    const bool lu = std::holds_alternative<特征概念全材料值域>(*l);
    const bool ru = std::holds_alternative<特征概念全材料值域>(*z);
    if ((!lf && !lc && !lu) || (!rf && !rc && !ru)) { r.状态 = 特征概念规则状态::材料类型不相容; return r; }
    存在快照签名组 a, b;
    for (const auto& pair : {std::pair{lf, &a}, std::pair{rf, &b}}) if (pair.first) {
        r.状态 = 规范存在快照(*pair.first, 值服务, 接口, *pair.second);
        if (r.状态 != 特征概念规则状态::已完成) return r;
    }
    for (const auto* c : {lc, rc}) if (c) {
        r.状态 = 校验存在成员(c->必含存在节点组, 接口, 值服务);
        if (r.状态 != 特征概念规则状态::已完成) return r;
    }
    特征概念规则状态 依赖状态 = 特征概念规则状态::已完成;
    const auto 满足 = [&](const auto& 签名, const 特征概念存在集合值域& c) -> 集合三态 {
        if (!((!c.至少一个存在 || !签名.empty())
            && std::includes(签名.begin(), 签名.end(), c.必含存在节点组.begin(), c.必含存在节点组.end())))
            return 集合三态::不成立;
        if (!有概念项(c)) return 集合三态::成立;
        if (!接口) { 依赖状态 = 特征概念规则状态::读取接口未装配; return 集合三态::未能判定; }
        std::vector<稳定编码> 缺, 不, 未; bool 不满足 = false;
        const auto s = 核验概念成员项(c.含概念成员组, c.全部属于概念组, 签名,
            [&](稳定编码 m, 稳定编码 C) { return 接口->判定存在集合成员概念(m, C); }, 缺, 不, 未, 不满足);
        if (s != 特征概念规则状态::已完成) { 依赖状态 = s; return 集合三态::未能判定; }
        return 不满足 ? 集合三态::不成立 : 未.empty() ? 集合三态::成立 : 集合三态::未能判定;
    };
    bool 左含右 = false, 右含左 = false, 相交 = true;
    if (lf && rf) {
        左含右 = std::all_of(b.begin(), b.end(), [&](const auto& x) { return a.contains(x.first); });
        右含左 = std::all_of(a.begin(), a.end(), [&](const auto& x) { return b.contains(x.first); });
        相交 = std::any_of(a.begin(), a.end(), [&](const auto& x) { return b.contains(x.first); });
    } else if (lf || rf) {
        const auto& f = lf ? a : b;
        const auto* c = lf ? rc : lc;
        std::size_t 命中 = 0, 未命中 = 0, 未知 = 0;
        for (const auto& x : f) {
            const auto t = c ? 满足(x.first, *c) : 集合三态::成立;
            if (依赖状态 != 特征概念规则状态::已完成) { r.状态 = 依赖状态; return r; }
            (t == 集合三态::成立 ? 命中 : t == 集合三态::不成立 ? 未命中 : 未知)++;
        }
        // 有未知时：仅当同时有命中与未命中才能证明相交，其余未能判定（设计v0.2 §5.3）。
        if (未知 && !(命中 && 未命中)) { r.状态 = 特征概念规则状态::成员归属未知; return r; }
        相交 = 命中 != 0;
        if (lf) 右含左 = 命中 == f.size(); else 左含右 = 命中 == f.size();
    } else {
        const 特征概念存在集合值域 空约束{};
        const auto& a域 = lc ? *lc : 空约束;
        const auto& b域 = rc ? *rc : 空约束;
        const auto 非空 = [](const 特征概念存在集合值域& x) {
            return x.至少一个存在 || !x.必含存在节点组.empty() || !x.含概念成员组.empty(); };
        const auto 可相交 = 约束联合可满足(并集(a域.必含存在节点组, b域.必含存在节点组),
            并集(a域.含概念成员组, b域.含概念成员组), 并集(a域.全部属于概念组, b域.全部属于概念组),
            非空(a域) || 非空(b域), false,
            [&](稳定编码 m, 稳定编码 D) { return 接口 ? 接口->判定存在集合成员概念(m, D) : 特征成员概念归属结果{}; },
            依赖状态);
        if (依赖状态 != 特征概念规则状态::已完成) { r.状态 = 依赖状态; return r; }
        const auto 关系 = 组合约束关系(存在约束蕴含(b域, a域), 存在约束蕴含(a域, b域), 可相交);
        if (!关系) { r.状态 = 特征概念规则状态::成员归属未知; return r; }
        r.关系 = *关系; r.状态 = 特征概念规则状态::已完成; return r;
    }
    r.关系 = 左含右 && 右含左 ? 特征概念值域关系::相等
        : 左含右 ? 特征概念值域关系::左包含右 : 右含左 ? 特征概念值域关系::右包含左
        : 相交 ? 特征概念值域关系::相交 : 特征概念值域关系::分离;
    r.状态 = 特征概念规则状态::已完成; return r;
}

struct 存在保护前提变化 final {};
struct 特征运算技术拒绝 final { 特征概念规则状态 状态; };
void 要求运算完成(特征概念规则状态 s) {
    if (s != 特征概念规则状态::已完成) throw 特征运算技术拒绝{s};
}
bool 存在域已经保护(const 特征概念值域& 域, const 新_特征值类& v) {
    if (const auto* c = std::get_if<特征概念存在集合值域>(&域)) {
        for (const auto e : c->必含存在节点组)
            if (查找存在成员保护来源(e, &v).empty()) return false;
        return true;
    }
    if (const auto* a = std::get_if<std::vector<稳定编码>>(&域)) {
        for (const auto n : *a) {
            const auto g = 读取存在保护(n);
            if (!g.快照) return false;
            if (保护成员组(g) != 存在材料成员(n, v))
                throw std::logic_error("persistent existence material proof mismatch");
        }
        return true;
    }
    return std::holds_alternative<特征概念全材料值域>(域);
}
void 合并存在保护预期(基础节点组追加请求& 请求, const 基础联合节点快照& s) {
    for (const auto& old : 请求.预期联合节点组) if (old.结构.节点.编码 == s.结构.节点.编码) {
        if (old.结构.字段组 != s.结构.字段组 || old.入向字段组 != s.入向字段组
            || old.入向外部关系组 != s.入向外部关系组 || old.出向外部关系组 != s.出向外部关系组)
            throw 存在保护前提变化{};
        return;
    }
    请求.预期联合节点组.push_back(s);
}
特征概念规则状态 追加存在集合保护写集(
    基础节点组追加请求& 请求,
    const std::variant<稳定编码, 基础组内节点引用>& 来源,
    const std::vector<稳定编码>& 成员,
    const 特征存在成员读取接口& 接口, const 新_特征值类& 值服务) noexcept {
    try {
        // 封存要求每个稳定编码引用目标均有联合快照；已有保护不能替代成员自身。
        const auto 补齐引用预期 = [&](稳定编码 n) {
            for (const auto& s : 请求.预期联合节点组)
                if (s.结构.节点.编码 == n) return 特征概念规则状态::已完成;
            const auto b = 全局基础数据集.查询节点组完整结构({n});
            if (b.状态 == 基础结构操作状态::资源失败) return 特征概念规则状态::资源失败;
            if (b.状态 != 基础结构操作状态::已完成 || b.节点组.size() != 1 || !b.节点组[0].快照)
                return 特征概念规则状态::内部不一致;
            合并存在保护预期(请求, *b.节点组[0].快照);
            return 特征概念规则状态::已完成;
        };
        for (const auto e : 成员) {
            const auto 来源保护 = 查找存在成员保护来源(e, &值服务);
            if (!来源保护.empty()) {
                for (const auto& s : 来源保护) 合并存在保护预期(请求, s);
                const auto s = 补齐引用预期(e);
                if (s != 特征概念规则状态::已完成) return s;
                continue;
            }
            const auto r = 接口.读取存在集合成员身份(e);
            if (r.状态 != 特征概念规则状态::已完成) return r.状态;
            if (r.存在节点 != e || r.身份保护.size() != 2
                || r.身份保护[0].结构.节点.编码 != e
                || r.身份保护[1].结构.节点.编码 == e) return 特征概念规则状态::内部不一致;
            for (const auto& s : r.身份保护) 合并存在保护预期(请求, s);
        }
        存在保护读取 旧;
        if (const auto* n = std::get_if<稳定编码>(&来源)) {
            const auto b = 全局基础数据集.查询节点组完整结构({*n});
            if (b.状态 == 基础结构操作状态::资源失败) return 特征概念规则状态::资源失败;
            if (b.状态 != 基础结构操作状态::已完成 || b.节点组.size() != 1 || !b.节点组[0].快照)
                return 特征概念规则状态::内部不一致;
            合并存在保护预期(请求, *b.节点组[0].快照);
            旧 = 读取存在保护(*n);
        }
        if (旧.快照) {
            合并存在保护预期(请求, *旧.快照);
            std::vector<稳定编码> 原;
            for (const auto& f : 旧.成员字段) 原.push_back(std::get<稳定编码>(f.内容));
            std::sort(原.begin(), 原.end());
            if (原 != 成员) {
                for (const auto& f : 旧.成员字段) 请求.删除字段关系组.push_back(f.编码);
                for (const auto e : 成员)
                    请求.追加字段组.push_back({旧.快照->结构.节点.编码, 存在集合成员保护键, e});
            }
        } else {
            const auto s = 补齐引用预期(存在集合保护节点类型);
            if (s != 特征概念规则状态::已完成) return s;
            基础组内新节点 g;
            g.字段组.push_back({节点类型字段, 存在集合保护节点类型});
            std::visit([&](const auto& n) { g.字段组.push_back({存在集合保护来源字段, n}); }, 来源);
            for (const auto e : 成员) g.字段组.push_back({存在集合成员保护键, e});
            请求.新节点组.push_back(std::move(g));
        }
        return 特征概念规则状态::已完成;
    } catch (const 存在保护前提变化&) { return 特征概念规则状态::前提已变化; }
    catch (const std::bad_alloc&) { return 特征概念规则状态::资源失败; }
    catch (...) { return 特征概念规则状态::内部不一致; }
}

特征概念规则状态 确保存在材料保护内部(稳定编码 v, const 新_特征值类& 值服务,
    const 特征存在成员读取接口* 接口) {
    std::vector<稳定编码> 成员;
    const auto s = 读取存在集合材料(v, 值服务, 接口, 成员);
    if (s != 特征概念规则状态::已完成) return s;
    const auto g = 读取存在保护(v);
    if (g.快照) {
        std::vector<稳定编码> 原;
        for (const auto& f : g.成员字段) 原.push_back(std::get<稳定编码>(f.内容));
        std::sort(原.begin(), 原.end());
        return 原 == 成员 ? 特征概念规则状态::已完成 : 特征概念规则状态::内部不一致;
    }
    基础节点组追加请求 q;
    const auto p = 追加存在集合保护写集(q, v, 成员, *接口, 值服务);
    if (p != 特征概念规则状态::已完成) return p;
    const auto seal = 全局基础数据集.封存原子追加片段(q);
    if (seal.状态 != 基础节点组追加状态::已完成 || !seal.片段)
        return 特征概念规则状态::资源失败;
    const auto r = 全局基础数据集.原子追加封存片段组({*seal.片段});
    if (r.状态 == 基础节点组追加状态::预期不符) return 特征概念规则状态::前提已变化;
    if (r.状态 != 基础节点组追加状态::已完成) return 特征概念规则状态::资源失败;
    if (!读取存在保护(v).快照) throw std::logic_error("existence material protection readback failed");
    return 特征概念规则状态::已完成;
}
template<class 签名读取函数>
特征概念值域比较结果 比较消息规则签名域(const 特征概念值域& 左,
    const 特征概念值域& 右, 签名读取函数&& 读取签名) {
    特征概念值域比较结果 r;
    const bool 左全 = std::holds_alternative<特征概念全材料值域>(左);
    const bool 右全 = std::holds_alternative<特征概念全材料值域>(右);
    std::set<std::vector<稳定编码>> a, b;
    const auto 读 = [&](const 特征概念值域& d, auto& out) {
        if (std::holds_alternative<特征概念全材料值域>(d)) return 特征概念规则状态::已完成;
        const auto* v = std::get_if<std::vector<稳定编码>>(&d);
        if (!v || v->empty()) return 特征概念规则状态::入口拒绝;
        for (const auto n : *v) {
            std::vector<稳定编码> m;
            const auto s = 读取签名(n, m);
            if (s != 特征概念规则状态::已完成) return s;
            out.insert(std::move(m));
        }
        return 特征概念规则状态::已完成;
    };
    r.状态 = 读(左, a); if (r.状态 != 特征概念规则状态::已完成) return r;
    r.状态 = 读(右, b); if (r.状态 != 特征概念规则状态::已完成) return r;
    if (左全 || 右全) r.关系 = 左全 && 右全 ? 特征概念值域关系::相等
        : 左全 ? 特征概念值域关系::左包含右 : 特征概念值域关系::右包含左;
    else if (a == b) r.关系 = 特征概念值域关系::相等;
    else if (std::includes(a.begin(), a.end(), b.begin(), b.end())) r.关系 = 特征概念值域关系::左包含右;
    else if (std::includes(b.begin(), b.end(), a.begin(), a.end())) r.关系 = 特征概念值域关系::右包含左;
    else {
        r.关系 = 特征概念值域关系::分离;
        for (const auto& m : a) if (b.contains(m)) { r.关系 = 特征概念值域关系::相交; break; }
    }
    return r;
}

特征概念值域比较结果 消息规则域关系(const 特征概念值域& 左,
    const 特征概念值域& 右, const 新_特征值类* 值服务) {
    if (!消息成员读取器 || !值服务) return {特征概念规则状态::读取接口未装配};
    return 比较消息规则签名域(左, 右, [&](稳定编码 值, std::vector<稳定编码>& 签名) {
        return 读取消息集合材料(值, *值服务, 签名);
    });
}

std::vector<基础组内初始字段> 编码存在集合域(const 特征概念值域& 域) {
    std::vector<基础组内初始字段> out;
    if (const auto* c = std::get_if<特征概念存在集合值域>(&域)) {
        out.push_back({存在集合值域字段, 基础值{std::int64_t{1}}});
        out.push_back({至少一个存在字段, 基础值{std::int64_t{c->至少一个存在 ? 1 : 0}}});
        for (const auto e : c->必含存在节点组) out.push_back({必含存在字段, e});
        for (const auto C : c->含概念成员组) out.push_back({集合含概念成员字段, C});
        for (const auto C : c->全部属于概念组) out.push_back({集合全部属于概念字段, C});
    } else if (std::holds_alternative<特征概念全材料值域>(域))
        out.push_back({全材料值域字段, 基础值{std::int64_t{1}}});
    else if (const auto* v = std::get_if<std::vector<稳定编码>>(&域))
        for (const auto n : *v) out.push_back({非I64值域字段, n});
    else throw std::logic_error("invalid existence-set domain");
    return out;
}


[[noreturn]] void 概念集合结构故障(const wchar_t* 原因) noexcept {
    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"概念引用集合", 原因);
}
std::vector<稳定编码> 读概念集合签名(const 特征概念准确值& value,const 新_特征值类& values) {
    const auto* n=std::get_if<稳定编码>(&value);
    if (!n) throw 特征运算技术拒绝{特征概念规则状态::材料类型不相容};
    const auto m=values.获取特征值(*n);
    if (!m) throw 特征运算技术拒绝{特征概念规则状态::值不存在};
    const auto* raw=std::get_if<std::vector<std::uint64_t>>(&m->材料);
    if (!raw || m->物理类型!=材料物理类型::U64数组)
        throw 特征运算技术拒绝{特征概念规则状态::材料类型不相容};
    std::vector<稳定编码> members;
    for (const auto x:*raw) members.push_back(稳定编码{x});
    std::sort(members.begin(),members.end());
    members.erase(std::unique(members.begin(),members.end()),members.end());
    return members;
}
void 概念集合发布状态(基础节点组追加状态 s) {
    if(s==基础节点组追加状态::已完成)return;
    if(s==基础节点组追加状态::资源失败)throw std::bad_alloc{};
    if(s==基础节点组追加状态::预期不符 || s==基础节点组追加状态::节点不存在
        || s==基础节点组追加状态::引用不存在)
        throw 特征运算技术拒绝{特征概念规则状态::前提已变化};
    概念集合结构故障(L"L1拒绝概念集合写入。");
}
void 保护概念集合材料(稳定编码 n,const 新_特征值类& values) {
    // 查找与创建由现有owner锁串行；成员引用的当前存活由L1原子写入裁决。
    std::lock_guard lock(特征概念树互斥);
    if(!全局基础数据集.查询目标字段(n,概念集合保护来源字段).empty())return;
    const auto members=读概念集合签名(n,values);
    基础节点组追加请求 q;
    基础组内新节点 g;
    g.字段组.push_back({节点类型字段,概念集合保护节点类型});
    g.字段组.push_back({概念集合保护来源字段,n});
    for(const auto member:members)g.字段组.push_back({概念集合成员保护键,member});
    q.新节点组.push_back(std::move(g));
    概念集合发布状态(全局基础数据集.原子追加节点组(q).状态);
}
using 概念集合签名组=std::map<std::vector<稳定编码>,稳定编码>;
概念集合签名组 规范概念集合有限域(const std::vector<稳定编码>& nodes,const 新_特征值类* values) {
    if(!values) throw 特征运算技术拒绝{特征概念规则状态::读取接口未装配};
    if(nodes.empty()) throw 特征运算技术拒绝{特征概念规则状态::入口拒绝};
    概念集合签名组 out;
    for(const auto n:nodes) {
        const auto signature=读概念集合签名(n,*values);
        const auto [it,added]=out.emplace(signature,n);
        if(!added && n<it->second) it->second=n;
    }
    return out;
}
void 准备概念集合域(特征概念定义& d,const 新_特征值类& values) {
    if(d.比较规则!=特征概念比较规则::概念集合身份判等) return;
    if(auto* f=std::get_if<std::vector<稳定编码>>(&d.值域)) {
        for(const auto n:*f) 保护概念集合材料(n,values);
        const auto signatures=规范概念集合有限域(*f,&values);
        f->clear();for(const auto& [s,n]:signatures){(void)s;f->push_back(n);}
        std::sort(f->begin(),f->end());
    }
}
特征概念值域比较结果 概念集合域关系(const 特征概念值域& left,const 特征概念值域& right,
    const 新_特征值类* values) {
    const auto finite=[&](const 特征概念值域& d)->std::optional<概念集合签名组>{
        if(const auto* f=std::get_if<std::vector<稳定编码>>(&d))return 规范概念集合有限域(*f,values);
        return {};
    };
    const auto constraint=[&](const 特征概念值域& d){
        if(std::holds_alternative<特征概念全材料值域>(d))return 特征概念概念集合值域{};
        const auto* c=std::get_if<特征概念概念集合值域>(&d);
        if(!c)throw 特征运算技术拒绝{特征概念规则状态::材料类型不相容};
        auto out=*c;
        std::sort(out.必含概念节点组.begin(),out.必含概念节点组.end());
        out.必含概念节点组.erase(std::unique(out.必含概念节点组.begin(),out.必含概念节点组.end()),out.必含概念节点组.end());
        return out;
    };
    const auto l=finite(left),r=finite(right);
    bool lc=false,rc=false,overlap=false;
    if(l&&r){
        const auto contains=[](const auto& a,const auto& b){return std::all_of(b.begin(),b.end(),[&](const auto& x){return a.contains(x.first);});};
        lc=contains(*l,*r);rc=contains(*r,*l);
        overlap=std::any_of(l->begin(),l->end(),[&](const auto& x){return r->contains(x.first);});
    }else if(!l&&!r){
        const auto a=constraint(left),b=constraint(right);
        const auto implies=[](const auto& strong,const auto& weak){
            return std::includes(strong.必含概念节点组.begin(),strong.必含概念节点组.end(),weak.必含概念节点组.begin(),weak.必含概念节点组.end())
                &&(!weak.至少一个概念||strong.至少一个概念||!strong.必含概念节点组.empty());};
        lc=implies(b,a);rc=implies(a,b);overlap=true;
    }else{
        const auto c = constraint(l ? right : left);
        const auto& f = l ? *l : *r;
        std::size_t hits=0;
        for(const auto& [s,n]:f){(void)n;if((!c.至少一个概念||!s.empty())
            &&std::includes(s.begin(),s.end(),c.必含概念节点组.begin(),c.必含概念节点组.end()))++hits;}
        if(l)rc=hits==f.size();else lc=hits==f.size();overlap=hits!=0;
    }
    特征概念值域比较结果 out;out.状态=特征概念规则状态::已完成;
    out.关系 = lc && rc ? 特征概念值域关系::相等
        : lc ? 特征概念值域关系::左包含右
        : rc ? 特征概念值域关系::右包含左
        : overlap ? 特征概念值域关系::相交 : 特征概念值域关系::分离;
    return out;
}
std::vector<基础组内初始字段> 编码概念集合域(const 特征概念值域& d) {
    std::vector<基础组内初始字段> out;
    if(std::holds_alternative<特征概念全材料值域>(d))out.push_back({全材料值域字段,基础值{std::int64_t{1}}});
    else if(const auto* f=std::get_if<std::vector<稳定编码>>(&d))for(const auto n:*f)out.push_back({非I64值域字段,n});
    else if(const auto* c=std::get_if<特征概念概念集合值域>(&d)){
        out.push_back({概念集合值域字段,基础值{std::int64_t{1}}});
        out.push_back({至少一个概念字段,基础值{static_cast<std::int64_t>(c->至少一个概念)}});
        for(const auto n:c->必含概念节点组)out.push_back({必含概念字段,n});
    }else throw 特征运算技术拒绝{特征概念规则状态::材料类型不相容};
    return out;
}

bool 结构定义相同(
    const 特征概念定义& 左,
    const 特征概念定义& 右, const 新_特征值类* 值服务 = nullptr,
    const 特征需求成员读取接口* 接口 = nullptr,
    const 特征存在成员读取接口* 存在接口 = nullptr) {
    // 不同材料不可能是同一定义，不能借候选的类别核验另一侧的成员。
    if (左.材料类型 != 右.材料类型) return false;
    if (左.比较规则 == 特征概念比较规则::概念集合身份判等) {
        if(左.材料类型!=右.材料类型 || 左.单位!=右.单位 || 左.比较规则!=右.比较规则 || 左.聚合规则!=右.聚合规则)return false;
        return 概念集合域关系(左.值域,右.值域,值服务).关系==特征概念值域关系::相等;
    }
    if (左.材料类型 == 特征概念材料物理类型::需求节点引用) {
        for (const auto* 定义 : {&左, &右})
            if (const auto* 组 = std::get_if<std::vector<稳定编码>>(&定义->值域))
                要求运算完成(校验需求引用组(*组, 接口));
    }
    if (左.比较规则 == 特征概念比较规则::消息集合身份判等) {
        if (左.材料类型 != 右.材料类型 || 左.单位 != 右.单位
            || 左.比较规则 != 右.比较规则 || 左.聚合规则 != 右.聚合规则) return false;
        const auto r = 消息规则域关系(左.值域, 右.值域, 值服务);
        要求运算完成(r.状态); return r.关系 == 特征概念值域关系::相等;
    }
    if (左.比较规则 == 特征概念比较规则::存在集合身份判等) {
        if (左.材料类型 != 右.材料类型 || 左.单位 != 右.单位
            || 左.比较规则 != 右.比较规则 || 左.聚合规则 != 右.聚合规则) return false;
        const auto r = 存在规则域关系(左, 左.值域, 右.值域, 值服务, 存在接口);
        要求运算完成(r.状态);
        return r.关系 == 特征概念值域关系::相等;
    }
    if (左.比较规则 == 特征概念比较规则::需求集合身份判等) {
        if (左.材料类型 != 右.材料类型 || 左.单位 != 右.单位
            || 左.比较规则 != 右.比较规则 || 左.聚合规则 != 右.聚合规则) return false;
        const auto r = 需求规则域关系(左, 左.值域, 右.值域, 值服务, 接口);
        return r.状态 == 特征概念规则状态::已完成 && r.关系 == 特征概念值域关系::相等;
    }
    return 左.材料类型 == 右.材料类型
        && 左.值域 == 右.值域
        && 左.单位 == 右.单位
        && 左.比较规则 == 右.比较规则
        && 左.聚合规则 == 右.聚合规则;
}

bool I64值域包含(
    const std::vector<特征概念I64闭区间>& 父域,
    const std::vector<特征概念I64闭区间>& 子域) noexcept {
    return std::all_of(子域.begin(), 子域.end(),
        [&](const 特征概念I64闭区间& 子区间) {
            return std::any_of(父域.begin(), 父域.end(),
                [&](const 特征概念I64闭区间& 父区间) {
                    return 父区间.下界 <= 子区间.下界
                        && 父区间.上界 >= 子区间.上界;
                });
        });
}

bool I64父域严格包含已知集合(const 特征概念值域& 父域, const 特征概念I64已知值集& 子域) {
    const auto* 父 = std::get_if<std::vector<特征概念I64闭区间>>(&父域);
    if (!父) return false;
    std::vector<特征概念I64闭区间> 点集;
    点集.reserve(子域.成员组.size());
    for (const auto& 项 : 子域.成员组) 点集.push_back({项.值, 项.值});
    return 规范化I64区间组(点集) && I64值域包含(*父, 点集) && *父 != 点集;
}

bool 节点集合包含(
    const std::vector<稳定编码>& 父域,
    const std::vector<稳定编码>& 子域) noexcept {
    return std::all_of(子域.begin(), 子域.end(), [&](稳定编码 子项) {
        return std::binary_search(父域.begin(), 父域.end(), 子项);
    });
}

bool 有限材料节点受定义包含(
    const 特征概念定义& 父,
    const 特征概念定义& 子,
    const 新_特征值类& 特征值服务) noexcept {
    if (父.比较规则 == 特征概念比较规则::概念集合身份判等
        || 父.比较规则 == 特征概念比较规则::需求集合身份判等
        || 父.比较规则 == 特征概念比较规则::存在集合身份判等
        || 父.比较规则 == 特征概念比较规则::消息集合身份判等) return false;
    const auto* 子节点组 = std::get_if<std::vector<稳定编码>>(&子.值域);
    if (!子节点组 || 子节点组->empty()
        || 父.材料类型 != 子.材料类型 || 父.单位 != 子.单位) {
        return false;
    }
    if (std::holds_alternative<特征概念全材料值域>(父.值域)) return true;
    if (const auto* 父节点组 = std::get_if<std::vector<稳定编码>>(&父.值域)) {
        return 节点集合包含(*父节点组, *子节点组);
    }
    const auto* 父结构 = std::get_if<特征概念结构化I64值域>(&父.值域);
    if (!父结构 || 父.材料类型 != 特征概念材料物理类型::I64数组) {
        return false;
    }
    for (const auto 值节点 : *子节点组) {
        const auto 信息 = 特征值服务.获取特征值(值节点);
        const auto* 数组 = 信息
            ? std::get_if<std::vector<std::int64_t>>(&信息->材料) : nullptr;
        if (!数组 || 数组->size() != 父结构->分量.size()) return false;
        for (std::size_t i = 0; i < 数组->size(); ++i) {
            const bool 命中 = std::any_of(
                父结构->分量[i].值域.begin(), 父结构->分量[i].值域.end(),
                [&](const auto& 区间) {
                    return 区间.下界 <= (*数组)[i] && (*数组)[i] <= 区间.上界;
                });
            if (!命中) return false;
        }
    }
    return true;
}

bool 是严格子值域(
    const 特征概念定义& 父,
    const 特征概念定义& 子,
    const 概念_特征类* 概念服务 = nullptr, const 新_特征值类* 值服务 = nullptr,
    const 特征需求成员读取接口* 接口 = nullptr,
    const 特征存在成员读取接口* 存在接口 = nullptr) {
    if (父.材料类型 != 子.材料类型 || 父.单位 != 子.单位) {
        return false;
    }
    if (父.比较规则 == 特征概念比较规则::概念集合身份判等) {
        if(父.比较规则!=子.比较规则 || 父.聚合规则!=子.聚合规则)return false;
        return 概念集合域关系(父.值域,子.值域,值服务).关系==特征概念值域关系::左包含右;
    }
    if (父.比较规则 == 特征概念比较规则::消息集合身份判等) {
        if (父.比较规则 != 子.比较规则 || 父.聚合规则 != 子.聚合规则) return false;
        const auto r = 消息规则域关系(父.值域, 子.值域, 值服务);
        要求运算完成(r.状态); return r.关系 == 特征概念值域关系::左包含右;
    }
    if (父.比较规则 == 特征概念比较规则::存在集合身份判等) {
        if (父.比较规则 != 子.比较规则 || 父.聚合规则 != 子.聚合规则) return false;
        const auto r = 存在规则域关系(父, 父.值域, 子.值域, 值服务, 存在接口);
        要求运算完成(r.状态);
        return r.关系 == 特征概念值域关系::左包含右;
    }
    if (父.比较规则 == 特征概念比较规则::需求集合身份判等) {
        if (父.比较规则 != 子.比较规则 || 父.聚合规则 != 子.聚合规则) return false;
        const auto r = 需求规则域关系(父, 父.值域, 子.值域, 值服务, 接口);
        return r.状态 == 特征概念规则状态::已完成 && r.关系 == 特征概念值域关系::左包含右;
    }
    if (std::holds_alternative<特征概念需求集合值域>(父.值域)
        || std::holds_alternative<特征概念需求集合值域>(子.值域)
        || std::holds_alternative<特征概念任务集合值域>(父.值域)
        || std::holds_alternative<特征概念任务集合值域>(子.值域)) {
        if (!概念服务 || 父.比较规则 != 子.比较规则
            || 父.聚合规则 != 子.聚合规则) return false;
        const auto 比较 = 概念服务->比较值域(父.材料类型, 父.值域, 子.值域);
        return 比较.状态 == 特征概念规则状态::已完成
            && 比较.关系 == 特征概念值域关系::左包含右;
    }
    if (父.材料类型 == 特征概念材料物理类型::存在节点引用) {
        return false;
    }
    if (const auto* 父I64 =
        std::get_if<std::vector<特征概念I64闭区间>>(&父.值域)) {
        const auto* 子I64 =
            std::get_if<std::vector<特征概念I64闭区间>>(&子.值域);
        if (!子I64) return false;
        return *父I64 != *子I64 && I64值域包含(*父I64, *子I64);
    }
    if (std::holds_alternative<特征概念全材料值域>(父.值域)) {
        return std::holds_alternative<std::vector<稳定编码>>(子.值域);
    }
    if (const auto* 父节点组 = std::get_if<std::vector<稳定编码>>(&父.值域)) {
        const auto* 子节点组 = std::get_if<std::vector<稳定编码>>(&子.值域);
        return 子节点组 && *父节点组 != *子节点组
            && 节点集合包含(*父节点组, *子节点组);
    }
    const auto* 父结构 = std::get_if<特征概念结构化I64值域>(&父.值域);
    const auto* 子结构 = std::get_if<特征概念结构化I64值域>(&子.值域);
    if (!父结构 || !子结构
        || 父结构->分量.size() != 子结构->分量.size()) {
        return false;
    }
    bool 存在严格收缩 = false;
    for (std::size_t i = 0; i < 父结构->分量.size(); ++i) {
        const auto& 父分量 = 父结构->分量[i];
        const auto& 子分量 = 子结构->分量[i];
        if (父分量.角色 != 子分量.角色 || 父分量.单位 != 子分量.单位
            || !I64值域包含(父分量.值域, 子分量.值域)) {
            return false;
        }
        存在严格收缩 = 存在严格收缩 || 父分量.值域 != 子分量.值域;
    }
    return 存在严格收缩;
}

bool I64值域相交(
    const std::vector<特征概念I64闭区间>& 左域,
    const std::vector<特征概念I64闭区间>& 右域) noexcept {
    return std::any_of(左域.begin(), 左域.end(), [&](const auto& 左区间) {
        return std::any_of(右域.begin(), 右域.end(), [&](const auto& 右区间) {
            return 左区间.下界 <= 右区间.上界
                && 右区间.下界 <= 左区间.上界;
        });
    });
}

bool 节点集合相交(
    const std::vector<稳定编码>& 左域,
    const std::vector<稳定编码>& 右域) noexcept {
    return std::any_of(左域.begin(), 左域.end(), [&](稳定编码 左项) {
        return std::binary_search(右域.begin(), 右域.end(), 左项);
    });
}

std::optional<特征概念值域> 规范化待比较值域(
    特征概念材料物理类型 材料类型,
    const 特征概念值域& 值域) {
    特征概念定义 定义;
    定义.材料类型 = 材料类型;
    定义.值域 = 值域;
    if (材料类型 == 特征概念材料物理类型::I64标量) {
        定义.比较规则 = 特征概念比较规则::I64数值;
        定义.聚合规则 = 特征概念聚合规则::不自动聚合;
    } else if (材料类型 == 特征概念材料物理类型::存在节点引用) {
        定义.比较规则 = 特征概念比较规则::存在身份精确;
        定义.聚合规则 = 特征概念聚合规则::不自动聚合;
    } else if (材料类型 == 特征概念材料物理类型::需求节点引用) {
        定义.比较规则 = 特征概念比较规则::需求身份精确;
        定义.聚合规则 = 特征概念聚合规则::不自动聚合;
    } else if (材料类型 == 特征概念材料物理类型::信息节点引用) {
        定义.比较规则 = 特征概念比较规则::信息引用身份精确;
        定义.聚合规则 = 特征概念聚合规则::不自动聚合;
    } else if (std::holds_alternative<特征概念概念集合值域>(值域)) {
        定义.比较规则 = 特征概念比较规则::概念集合身份判等;
        定义.聚合规则 = 特征概念聚合规则::完整材料精确集合;
    } else if (std::holds_alternative<特征概念存在集合值域>(值域)) {
        定义.比较规则 = 特征概念比较规则::存在集合身份判等;
        定义.聚合规则 = 特征概念聚合规则::完整材料精确集合;
    } else if (std::holds_alternative<特征概念需求集合值域>(值域)) {
        定义.比较规则 = 特征概念比较规则::需求集合身份判等;
        定义.聚合规则 = 特征概念聚合规则::完整材料精确集合;
    } else if (std::holds_alternative<特征概念任务集合值域>(值域)) {
        定义.比较规则 = 特征概念比较规则::服务任务集合身份判等;
        定义.聚合规则 = 特征概念聚合规则::不自动聚合;
    } else {
        定义.比较规则 = 特征概念比较规则::完整材料精确;
        定义.聚合规则 = 特征概念聚合规则::完整材料精确集合;
    }
    auto 规范定义 = 规范化定义(定义);
    return 规范定义
        ? std::optional<特征概念值域>{std::move(规范定义->值域)}
        : std::nullopt;
}

struct 单概念路径 final {
    std::vector<稳定编码> 从自身到根;
    稳定编码 根;
};

std::optional<单概念路径> 读取单概念路径(
    稳定编码 概念节点, const 基础数据集& 数据 = 全局基础数据集) {
    if (!有效(概念节点)) return std::nullopt;
    单概念路径 结果;
    稳定编码 当前 = 概念节点;
    while (当前 != 特征概念树) {
        if (std::find(结果.从自身到根.begin(), 结果.从自身到根.end(), 当前)
            != 结果.从自身到根.end()) {
            return std::nullopt;
        }
        const auto 类型 = 读取唯一节点字段(当前, 节点类型字段, 数据);
        if (!类型 || *类型 != 特征概念节点类型) return std::nullopt;
        结果.从自身到根.push_back(当前);
        const auto 上位 = 数据.查询目标关系(
            当前, 基础外部关系类型::父子);
        if (上位.size() != 1) return std::nullopt;
        当前 = 上位.front().源节点;
    }
    if (结果.从自身到根.empty()) return std::nullopt;
    结果.根 = 结果.从自身到根.back();
    return 结果;
}

std::optional<std::uint64_t> I64命中区间宽度(
    const std::vector<特征概念I64闭区间>& 值域,
    std::int64_t 值) noexcept {
    std::optional<std::uint64_t> 最小宽度;
    for (const auto& 区间 : 值域) {
        if (值 < 区间.下界 || 值 > 区间.上界) continue;
        const auto 宽度 = 计算I64绝对差(区间.下界, 区间.上界);
        if (!最小宽度 || 宽度 < *最小宽度) 最小宽度 = 宽度;
    }
    return 最小宽度;
}

std::optional<std::uint64_t> 值域匹配尺度(
    const 特征概念信息& 概念,
    const 特征概念准确值& 值,
    const 新_特征值类& 特征值服务,
    const 特征存在引用读取接口* 存在读取接口,
    const 特征需求成员读取接口* 需求接口 = nullptr,
    const 特征存在成员读取接口* 存在接口 = nullptr) {
    if (概念.材料类型 == 特征概念材料物理类型::信息节点引用) return std::nullopt;
    if (概念.比较规则 == 特征概念比较规则::概念集合身份判等) {
        const auto* n=std::get_if<稳定编码>(&值);if(!n)return {};
        const auto r=概念集合域关系(概念.值域,std::vector<稳定编码>{*n},&特征值服务);
        if(r.关系!=特征概念值域关系::相等 && r.关系!=特征概念值域关系::左包含右)return {};
        if(const auto* f=std::get_if<std::vector<稳定编码>>(&概念.值域))return 规范概念集合有限域(*f,&特征值服务).size();
        return (std::numeric_limits<std::uint64_t>::max)();
    }
    if (概念.比较规则 == 特征概念比较规则::消息集合身份判等) {
        const auto* n = std::get_if<稳定编码>(&值);
        if (!n) return {};
        const auto r = 消息规则域关系(概念.值域, std::vector<稳定编码>{*n}, &特征值服务);
        要求运算完成(r.状态);
        if (r.关系 != 特征概念值域关系::相等 && r.关系 != 特征概念值域关系::左包含右) return {};
        if (const auto* f = std::get_if<std::vector<稳定编码>>(&概念.值域)) return f->size();
        return (std::numeric_limits<std::uint64_t>::max)();
    }
    if (概念.比较规则 == 特征概念比较规则::存在集合身份判等) {
        const auto* n = std::get_if<稳定编码>(&值);
        if (!n) return {};
        const auto r = 存在规则域关系(转为定义(概念), 概念.值域,
            std::vector<稳定编码>{*n}, &特征值服务, 存在接口);
        要求运算完成(r.状态);
        if (r.关系 != 特征概念值域关系::相等 && r.关系 != 特征概念值域关系::左包含右) return {};
        if (const auto* f = std::get_if<std::vector<稳定编码>>(&概念.值域)) {
            存在快照签名组 签名;
            要求运算完成(规范存在快照(*f, &特征值服务, 存在接口, 签名));
            return 签名.size();
        }
        return (std::numeric_limits<std::uint64_t>::max)();
    }
    if (概念.比较规则 == 特征概念比较规则::需求集合身份判等) {
        const auto* n = std::get_if<稳定编码>(&值);
        if (!n) return {};
        const auto r = 需求规则域关系(转为定义(概念), 概念.值域,
            std::vector<稳定编码>{*n}, &特征值服务, 需求接口);
        if (r.状态 != 特征概念规则状态::已完成
            || (r.关系 != 特征概念值域关系::相等 && r.关系 != 特征概念值域关系::左包含右)) return {};
        if (const auto* f = std::get_if<std::vector<稳定编码>>(&概念.值域)) {
            需求快照签名组 签名;
            if (规范需求快照(*f, &特征值服务, 需求接口, 签名) != 特征概念规则状态::已完成) return {};
            return 签名.size();
        }
        return (std::numeric_limits<std::uint64_t>::max)();
    }
    if (概念.材料类型 == 特征概念材料物理类型::I64标量) {
        const auto* I64 = std::get_if<std::int64_t>(&值);
        if (!I64) return std::nullopt;
        const auto* 区间 = std::get_if<std::vector<特征概念I64闭区间>>(&概念.值域);
        if (!区间) return std::nullopt; // 开放已知集合使用具名三态读取。
        return I64命中区间宽度(*区间, *I64);
    }

    const auto* 值节点 = std::get_if<稳定编码>(&值);
    if (概念.材料类型 == 特征概念材料物理类型::需求节点引用) {
        if (!值节点) return {};
        要求运算完成(校验需求引用组({*值节点}, 需求接口));
        if (std::holds_alternative<特征概念全材料值域>(概念.值域))
            return (std::numeric_limits<std::uint64_t>::max)();
        const auto* 域 = std::get_if<std::vector<稳定编码>>(&概念.值域);
        return 域 && std::binary_search(域->begin(), 域->end(), *值节点)
            ? std::optional<std::uint64_t>{域->size()} : std::nullopt;
    }
    if (概念.材料类型 == 特征概念材料物理类型::存在节点引用) {
        const auto* 引用域 = std::get_if<特征概念存在引用值域>(&概念.值域);
        return 存在读取接口 && 值节点 && 引用域
            && 存在读取接口->存在节点属于概念(
                *值节点, 引用域->存在概念节点)
            ? std::optional<std::uint64_t>{0}
            : std::nullopt;
    }
    const auto 期望类型 = 转换特征值材料类型(概念.材料类型);
    if (!期望类型 || !值节点 || !有效(*值节点)) return std::nullopt;
    const auto 值信息 = 特征值服务.获取特征值(*值节点);
    if (!值信息 || 值信息->物理类型 != *期望类型) return std::nullopt;
    if (std::holds_alternative<特征概念全材料值域>(概念.值域)) {
        return (std::numeric_limits<std::uint64_t>::max)();
    }
    if (const auto* 值域 = std::get_if<std::vector<稳定编码>>(&概念.值域)) {
        return std::binary_search(值域->begin(), 值域->end(), *值节点)
            ? std::optional<std::uint64_t>{static_cast<std::uint64_t>(值域->size())}
            : std::nullopt;
    }
    const auto* 结构化 = std::get_if<特征概念结构化I64值域>(&概念.值域);
    const auto* I64组 = std::get_if<std::vector<std::int64_t>>(&值信息->材料);
    if (!结构化 || !I64组 || I64组->size() != 结构化->分量.size()) {
        return std::nullopt;
    }
    for (std::size_t i = 0; i < I64组->size(); ++i) {
        if (!I64命中区间宽度(结构化->分量[i].值域, (*I64组)[i])) {
            return std::nullopt;
        }
    }
    // 结构化概念的具体性由已建立的严格子值域层级裁决；维度数量不作为尺度。
    return (std::numeric_limits<std::uint64_t>::max)();
}

std::optional<std::int64_t> 读取唯一I64字段(
    稳定编码 节点, 稳定编码 字段, const 基础数据集& 数据 = 全局基础数据集) {
    const auto 字段组 = 数据.查询字段(节点, 字段);
    if (字段组.size() != 1) return std::nullopt;
    const auto* 值 = std::get_if<基础值>(&字段组.front().内容);
    if (!值) return std::nullopt;
    return std::get_if<std::int64_t>(&值->材料)
        ? std::optional<std::int64_t>{std::get<std::int64_t>(值->材料)}
        : std::nullopt;
}

std::optional<std::vector<std::int64_t>> 读取唯一I64组字段(
    稳定编码 节点, 稳定编码 字段) {
    const auto 字段组 = 全局基础数据集.查询字段(节点, 字段);
    if (字段组.size() != 1) return std::nullopt;
    const auto* 值 = std::get_if<基础值>(&字段组.front().内容);
    if (!值) return std::nullopt;
    const auto* 数组 = std::get_if<std::vector<std::int64_t>>(&值->材料);
    return 数组 ? std::optional<std::vector<std::int64_t>>{*数组} : std::nullopt;
}

std::optional<稳定编码> 读取唯一节点字段(
    稳定编码 节点, 稳定编码 字段, const 基础数据集& 数据) {
    const auto 字段组 = 数据.查询字段(节点, 字段);
    if (字段组.size() != 1) return std::nullopt;
    const auto* 目标 = std::get_if<稳定编码>(&字段组.front().内容);
    return 目标 ? std::optional<稳定编码>{*目标} : std::nullopt;
}

std::vector<稳定编码> 读取多节点字段(稳定编码 节点, 稳定编码 字段) {
    std::vector<稳定编码> 结果;
    for (const auto& 关系 : 全局基础数据集.查询字段(节点, 字段)) {
        const auto* 目标 = std::get_if<稳定编码>(&关系.内容);
        if (!目标) return {};
        结果.push_back(*目标);
    }
    std::sort(结果.begin(), 结果.end());
    结果.erase(std::unique(结果.begin(), 结果.end()), 结果.end());
    return 结果;
}

void 回滚字段和节点(
    稳定编码 节点, const std::vector<稳定编码>& 字段关系组) noexcept {
    for (auto 位置 = 字段关系组.rbegin(); 位置 != 字段关系组.rend(); ++位置) {
        全局基础数据集.删除字段(*位置);
    }
    全局基础数据集.删除节点(节点);
}

enum class 零引用概念清理结果 : std::uint8_t {
    无须删除 = 0,
    已删除 = 1,
    失败 = 2
};

零引用概念清理结果 尝试删除零引用叶概念(
    稳定编码 概念节点) noexcept {
    try {
    const auto 当前数量 = 读取唯一I64字段(
        概念节点, 当前引用实例数字段);
    if (!当前数量 || *当前数量 != 0) {
        return 当前数量 ? 零引用概念清理结果::无须删除
                         : 零引用概念清理结果::失败;
    }

    const auto 子关系 = 全局基础数据集.查询源关系(
        概念节点, 基础外部关系类型::父子);
    if (!子关系.empty()) return 零引用概念清理结果::无须删除;
    const auto 自有保护 = 读取存在保护(概念节点);
    const auto 完整 = 全局基础数据集.查询节点组完整结构({概念节点});
    if (完整.状态 != 基础结构操作状态::已完成 || 完整.节点组.size() != 1 || !完整.节点组[0].快照)
        return 零引用概念清理结果::失败;
    if (std::ranges::any_of(完整.节点组[0].快照->结构.字段组, [](const auto& 字段) {
        return 字段.字段节点 == I64已知成员字段;
    })) return 零引用概念清理结果::无须删除;
    for (const auto& f : 完整.节点组[0].快照->入向字段组)
        if (!自有保护.快照 || f.所属节点 != 自有保护.快照->结构.节点.编码
            || f.字段节点 != 存在集合保护来源字段)
            return 零引用概念清理结果::无须删除;

    // 名称关系节点会反向引用本概念。只要名称仍存在，概念就仍是
    // 自然语言可召回的正式概念，不能在实例引用归零时物理删除。
    if (!全局基础数据集.查询字段(
        概念节点, 名称关系字段).empty()) {
        return 零引用概念清理结果::无须删除;
    }

    const auto 父关系 = 全局基础数据集.查询目标关系(
        概念节点, 基础外部关系类型::父子);
    if (父关系.size() != 1) return 零引用概念清理结果::失败;
    if (父关系.front().源节点 == 特征概念树) return 零引用概念清理结果::无须删除;
    std::vector<稳定编码> 分量节点组;
    for (const auto& 字段 : 全局基础数据集.查询字段(
        概念节点, 结构化分量字段)) {
        const auto* 分量节点 = std::get_if<稳定编码>(&字段.内容);
        if (!分量节点) return 零引用概念清理结果::失败;
        分量节点组.push_back(*分量节点);
    }

    const std::vector<稳定编码> 概念字段类型{
        节点类型字段,
        材料类型字段,
        I64值域字段,
        全材料值域字段,
        非I64值域字段,
        存在引用值域字段,
        任务集合值域字段,
        至少一个任务字段,
        必含任务字段,
        必含需求任务字段,
        必含服务要求任务字段,
        需求集合值域字段,
        至少一个需求字段,
        必含需求字段,
        存在集合值域字段, 至少一个存在字段, 必含存在字段,
        概念集合值域字段, 至少一个概念字段, 必含概念字段,
        集合含概念成员字段, 集合全部属于概念字段,
        结构化分量字段,
        单位字段,
        比较规则字段,
        聚合规则字段,
        名称关系字段,
        当前引用实例数字段, 需求域引用保护键, 信息引用语义字段, 信息引用内容概念字段};
    std::vector<稳定编码> 概念字段关系;
    for (const auto 字段类型 : 概念字段类型) {
        for (const auto& 字段 : 全局基础数据集.查询字段(
            概念节点, 字段类型)) {
            概念字段关系.push_back(字段.编码);
        }
    }

    struct 分量清理材料 final {
        稳定编码 节点;
        std::vector<稳定编码> 字段关系;
    };
    std::vector<分量清理材料> 分量材料;
    const std::vector<稳定编码> 分量字段类型{
        节点类型字段,
        分量顺序字段,
        分量角色字段,
        分量材料类型字段,
        分量I64值域字段,
        分量单位字段};
    for (const auto 分量节点 : 分量节点组) {
        分量清理材料 材料{分量节点, {}};
        for (const auto 字段类型 : 分量字段类型) {
            for (const auto& 字段 : 全局基础数据集.查询字段(
                分量节点, 字段类型)) {
                材料.字段关系.push_back(字段.编码);
            }
        }
        分量材料.push_back(std::move(材料));
    }

    auto 兄弟关系 = 全局基础数据集.查询源关系(
        概念节点, 基础外部关系类型::兄弟);
    const auto 指向本节点的兄弟关系 = 全局基础数据集.查询目标关系(
        概念节点, 基础外部关系类型::兄弟);
    兄弟关系.insert(
        兄弟关系.end(), 指向本节点的兄弟关系.begin(), 指向本节点的兄弟关系.end());
    std::sort(兄弟关系.begin(), 兄弟关系.end(), [](const auto& 左, const auto& 右) {
        return 左.编码.值 < 右.编码.值;
    });
    兄弟关系.erase(std::unique(
        兄弟关系.begin(), 兄弟关系.end(), [](const auto& 左, const auto& 右) {
            return 左.编码 == 右.编码;
        }), 兄弟关系.end());

    std::vector<稳定编码> 删除节点组{概念节点};
    std::vector<稳定编码> 删除字段组 = 概念字段关系;
    if (自有保护.快照) {
        删除节点组.push_back(自有保护.快照->结构.节点.编码);
        for (const auto& f : 自有保护.快照->结构.字段组) 删除字段组.push_back(f.编码);
    }
    std::vector<稳定编码> 删除关系组{父关系.front().编码};
    for (const auto& 关系 : 兄弟关系) {
        删除关系组.push_back(关系.编码);
    }
    for (const auto& 分量 : 分量材料) {
        删除节点组.push_back(分量.节点);
        删除字段组.insert(删除字段组.end(), 分量.字段关系.begin(), 分量.字段关系.end());
    }
    const auto 删除结果 = 全局基础数据集.原子删除节点结构(删除节点组, 删除字段组, 删除关系组);
    if (删除结果 == 基础结构操作状态::引用仍存在) return 零引用概念清理结果::无须删除;
    if (删除结果 != 基础结构操作状态::已完成)
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"删除零引用特征概念", L"完整结构删除失败。");
    if (先天概念.三维空间坐标 == 概念节点) 先天概念.三维空间坐标 = {};
    if (先天概念.三维空间尺寸 == 概念节点) 先天概念.三维空间尺寸 = {};
    if (先天概念.RGB颜色 == 概念节点) 先天概念.RGB颜色 = {};
    if (先天概念.二维轮廓 == 概念节点) 先天概念.二维轮廓 = {};
    if (先天概念.三维体素 == 概念节点) 先天概念.三维体素 = {};
    if (先天概念.服务任务集合 == 概念节点) 先天概念.服务任务集合 = {};
    if (先天概念.服务对象需求集合 == 概念节点) 先天概念.服务对象需求集合 = {};
    if (先天概念.交互对象集合 == 概念节点) 先天概念.交互对象集合 = {};
    if (先天概念.需求 == 概念节点) 先天概念.需求 = {};
    return 零引用概念清理结果::已删除;
    } catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"删除零引用特征概念", L"收集删除结构失败。", 异常.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"删除零引用特征概念", L"未知工程异常。");
    }
}

bool 是I64类型(特征概念材料物理类型 类型) noexcept {
    return 类型 == 特征概念材料物理类型::I64标量;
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

std::uint64_t 计算I64绝对差(std::int64_t 左值, std::int64_t 右值) noexcept {
    constexpr auto 符号位 = std::uint64_t{1} << 63;
    const auto 左有序值 = static_cast<std::uint64_t>(左值) ^ 符号位;
    const auto 右有序值 = static_cast<std::uint64_t>(右值) ^ 符号位;
    return 左有序值 >= 右有序值
        ? 左有序值 - 右有序值 : 右有序值 - 左有序值;
}

bool 相邻或重叠(
    const 特征概念I64闭区间& 左, const 特征概念I64闭区间& 右) noexcept {
    if (右.下界 <= 左.上界) return true;
    return 左.上界 != (std::numeric_limits<std::int64_t>::max)()
        && 右.下界 == 左.上界 + 1;
}

} // namespace

namespace {
[[noreturn]] void 信息引用定义故障(const wchar_t* why) noexcept {
    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"信息引用特征类型", why);
}
特征概念值域关系 比较概念范围投影(const 概念身份范围投影& 左,
    const 概念身份范围投影& 右) noexcept {
    if (左.单点概念 == 右.单点概念) return 特征概念值域关系::相等;
    if (!左.单点概念) return 特征概念值域关系::左包含右;
    if (!右.单点概念) return 特征概念值域关系::右包含左;
    return 特征概念值域关系::分离;
}
bool 信息定义快照相同(const 基础联合节点快照& a, const 基础联合节点快照& b) noexcept {
    return a.结构.节点 == b.结构.节点 && a.结构.字段组 == b.结构.字段组
        && a.入向字段组 == b.入向字段组 && a.入向外部关系组 == b.入向外部关系组 && a.出向外部关系组 == b.出向外部关系组;
}
bool 信息定义保护仍相同(const std::vector<基础联合节点快照>& expected) {
    if(expected.empty())信息引用定义故障(L"定义保护核验缺少预期快照。");
    std::map<稳定编码,const 基础联合节点快照*> ordered;
    for(const auto& s:expected) {
        if(!有效(s.结构.节点.编码))信息引用定义故障(L"定义保护核验存在无效身份。");
        const auto [it,added]=ordered.emplace(s.结构.节点.编码,&s);
        if(!added&&!信息定义快照相同(*it->second,s))return false;
    }
    std::vector<稳定编码> ids;ids.reserve(ordered.size());
    for(const auto& [id,s]:ordered)ids.push_back(id);
    // 一次共享锁读取全部当前快照；不把仅核预期伪装为追加写入。
    const auto current=全局基础数据集.查询节点组完整结构(ids);
    if(current.状态!=基础结构操作状态::已完成||current.节点组.size()!=ordered.size())
        信息引用定义故障(L"定义完整保护批量读回工程故障。");
    auto it=ordered.begin();
    bool unchanged=true;
    for(const auto& n:current.节点组) {
        if(it==ordered.end()||n.查询节点!=it->first)
            信息引用定义故障(L"定义完整保护批量读回身份不一致。");
        if(!n.快照)unchanged=false; // 无悬挂引用的合法消失，由底层明确返回空快照。
        else if(n.快照->结构.节点.编码!=n.查询节点)
            信息引用定义故障(L"定义完整保护快照身份损坏。");
        else if(!信息定义快照相同(*it->second,*n.快照))unchanged=false;
        ++it;
    }
    return unchanged;
}
std::optional<基础联合节点快照> 信息定义快照(稳定编码 n) {
    auto q = 全局基础数据集.查询节点组完整结构({n});
    if (q.状态 == 基础结构操作状态::节点不存在) return {};
    if (q.状态 != 基础结构操作状态::已完成 || q.节点组.size() != 1 || q.节点组.front().查询节点 != n)
        信息引用定义故障(L"定义完整快照读取工程故障。");
    return std::move(q.节点组.front().快照);
}
bool 合并正式定义保护(std::vector<基础联合节点快照>&, const std::vector<基础联合节点快照>&);

bool 核指代槽正式类型(const 基础联合节点快照& 概念, 稳定编码 FT, 稳定编码 范围,
    std::vector<基础联合节点快照>* 保护) {
    const auto 根 = 信息定义快照(特征概念树);
    if (!根) 信息引用定义故障(L"指代关系所属特征概念树丢失。");
    std::optional<基础联合节点快照> 槽;
    std::vector<基础联合节点快照> 登记保护{*根};
    const auto 序号 = static_cast<std::int64_t>(先天特征类型槽::指代关系);
    for (const auto& 登记 : 根->结构.字段组) {
        if (登记.字段节点 != 先天类型槽字段) continue;
        const auto* 节点 = std::get_if<稳定编码>(&登记.内容);
        if (!节点 || !有效(*节点)) 信息引用定义故障(L"先天槽登记引用损坏。");
        const auto 候选 = 信息定义快照(*节点);
        if (!候选 || !合并正式定义保护(登记保护,{*候选})) return false;
        const auto& 字段 = 候选->结构.字段组;
        const auto 含 = [&](稳定编码 键, const 基础字段内容& 内容) {
            return std::ranges::count_if(字段,[&](const auto& f) {
                return f.字段节点 == 键 && f.内容 == 内容;
            }) == 1;
        };
        const auto 命中 = std::ranges::any_of(字段,[&](const auto& f) {
            return f.字段节点 == 先天类型槽序号字段 && f.内容 == 基础字段内容{基础值{序号}};
        });
        if (!命中) continue;
        if (槽 || 字段.size() != 3 || !含(节点类型字段,先天类型槽记录类型)
            || !含(先天类型槽序号字段,基础值{序号})
            || !含(先天类型槽根字段,概念.结构.节点.编码))
            信息引用定义故障(L"正式FT绑定仅属于唯一登记的指代关系槽根。");
        槽 = 候选;
    }
    if (!槽) 信息引用定义故障(L"携带正式FT绑定的信息引用定义无指代关系槽。");

    using S = 特征概念规则状态;
    const auto 正式 = 新_特征类::读取正式指代关系特征类型(FT);
    if (正式.状态 == S::资源失败) throw std::bad_alloc{};
    if (正式.状态 == S::前提已变化) return false;
    if (正式.状态 != S::已完成 || !正式.信息 || 正式.信息->内容范围() != 范围)
        信息引用定义故障(L"指代关系所绑定的正式FT身份或内容范围不一致。");

    auto 本次 = std::move(登记保护);
    if (!合并正式定义保护(本次,{概念})) return false;
    const auto& 窄预期 = 正式.信息->窄预期();
    for (const auto& 端点 : 窄预期.节点组) {
        const auto 快照 = 信息定义快照(端点.编码);
        if (!快照 || !合并正式定义保护(本次,{*快照})) return false;
    }
    const auto 键 = 信息定义快照(指代正式类型关联字段);
    if (!键 || !合并正式定义保护(本次,{*键})) return false;
    const auto 复核 = 全局基础数据集.核验只读预期(窄预期);
    if (复核 == 基础节点组追加状态::资源失败) throw std::bad_alloc{};
    if (复核 != 基础节点组追加状态::已完成 || !信息定义保护仍相同(本次)) return false;
    return !保护 || 合并正式定义保护(*保护,本次);
}

std::optional<特征概念信息> 读取信息引用材料定义(稳定编码 n,
    std::vector<基础联合节点快照>* 保护 = nullptr) {
    const auto s = 信息定义快照(n); if (!s) return {};
    const auto ref = [&](稳定编码 key) {
        std::optional<稳定编码> v;
        for (const auto& f : s->结构.字段组) if (f.字段节点 == key) {
            const auto* p = std::get_if<稳定编码>(&f.内容);
            if (!p || !有效(*p) || v) 信息引用定义故障(L"信息引用定义引用字段损坏。"); v = *p;
        }
        if (!v) 信息引用定义故障(L"信息引用定义缺少必需引用。"); return *v;
    };
    const auto num = [&](稳定编码 key) {
        std::optional<std::int64_t> v;
        for (const auto& f : s->结构.字段组) if (f.字段节点 == key) {
            const auto* p = std::get_if<基础值>(&f.内容);
            const auto* i = p ? std::get_if<std::int64_t>(&p->材料) : nullptr;
            if (!i || v) 信息引用定义故障(L"信息引用定义数值字段损坏。"); v = *i;
        }
        if (!v) 信息引用定义故障(L"信息引用定义缺少必需数值。"); return *v;
    };
    if (ref(节点类型字段) != 特征概念节点类型 || num(材料类型字段) != 9)
        信息引用定义故障(L"信息引用定义类别不符。");
    if (num(比较规则字段) != 9 || num(聚合规则字段) != static_cast<std::int64_t>(特征概念聚合规则::不自动聚合))
        信息引用定义故障(L"信息引用定义规则不合法。");
    const auto semantics = num(信息引用语义字段);
    if (semantics != 1 && semantics != 2) 信息引用定义故障(L"信息引用语义非法。");
    const auto content = ref(信息引用内容概念字段);
    if (!信息定义快照(content)) 信息引用定义故障(L"信息引用的正式内容概念丢失。");
    const auto count = num(当前引用实例数字段);
    if (count < 0) 信息引用定义故障(L"信息引用实例计数非法。");
    特征概念信息 out{n, 特征概念材料物理类型::信息节点引用,
        特征概念信息引用值域{static_cast<信息引用语义>(semantics), content}, {},
        特征概念比较规则::信息引用身份精确, 特征概念聚合规则::不自动聚合, {}, count};
    std::optional<稳定编码> 指代FT;
    for (const auto& f : s->结构.字段组) {
        if (f.字段节点 == 名称关系字段) {
            const auto* p = std::get_if<稳定编码>(&f.内容);
            if (!p || !有效(*p) || !信息定义快照(*p)) 信息引用定义故障(L"信息引用名称端点损坏。");
            out.名称关系.push_back(*p);
        } else if (f.字段节点 == 指代正式类型关联字段) {
            const auto* FT = std::get_if<稳定编码>(&f.内容);
            if (!FT || !有效(*FT) || 指代FT || semantics != static_cast<std::int64_t>(信息引用语义::信息对象))
                信息引用定义故障(L"指代关系正式FT引用形状不合法。");
            指代FT = *FT;
        } else if (f.字段节点 != 节点类型字段 && f.字段节点 != 材料类型字段
            && f.字段节点 != 比较规则字段 && f.字段节点 != 聚合规则字段 && f.字段节点 != 当前引用实例数字段
            && f.字段节点 != 信息引用语义字段 && f.字段节点 != 信息引用内容概念字段)
            信息引用定义故障(L"信息引用定义存在非法混合字段。");
    }
    if (指代FT && !核指代槽正式类型(*s,*指代FT,content,保护)) return {};
    std::sort(out.名称关系.begin(), out.名称关系.end());
    if (std::adjacent_find(out.名称关系.begin(), out.名称关系.end()) != out.名称关系.end())
        信息引用定义故障(L"信息引用定义名称重复。");
    return out;
}
bool 合并正式定义保护(std::vector<基础联合节点快照>& target, const std::vector<基础联合节点快照>& source) {
    for (const auto& s : source) {
        const auto p = std::find_if(target.begin(), target.end(), [&](const auto& x) { return x.结构.节点.编码 == s.结构.节点.编码; });
        if (p == target.end()) target.push_back(s);
        else if (!信息定义快照相同(*p, s)) return false;
    }
    return true;
}

std::optional<特征概念I64已知值成员> 解码I64已知成员(const 基础联合节点快照& 成员, 稳定编码 概念) {
    const auto& 结构 = 成员.结构;
    if (结构.字段组.size() != 3 || std::ranges::count_if(成员.入向字段组, [&](const auto& 字段) {
        return 字段.所属节点 == 概念 && 字段.字段节点 == I64已知成员字段;
    }) != 1) return {};
    const auto 找字段 = [&](稳定编码 key) {
        return std::ranges::find(结构.字段组, key, &基础字段关系::字段节点);
    };
    const auto 类型 = 找字段(节点类型字段);
    const auto 数值 = 找字段(I64已知成员数值字段);
    const auto 来源 = 找字段(I64已知成员来源字段);
    if (类型 == 结构.字段组.end() || 类型->内容 != 基础字段内容{I64已知成员节点类型}
        || 数值 == 结构.字段组.end() || 来源 == 结构.字段组.end()) return {};
    const auto* 材料 = std::get_if<基础值>(&数值->内容);
    const auto* 值 = 材料 ? std::get_if<std::int64_t>(&材料->材料) : nullptr;
    const auto* 来源节点 = std::get_if<稳定编码>(&来源->内容);
    if (!值 || !来源节点 || !有效(*来源节点) || *来源节点 == 概念
        || *来源节点 == 结构.节点.编码) return {};
    return 特征概念I64已知值成员{*值, *来源节点};
}

特征概念规则状态 复核I64已知保护(const std::vector<基础联合节点快照>& 保护组) {
    using S = 特征概念规则状态;
    using R = 基础结构操作状态;
    std::vector<稳定编码> 节点组;
    节点组.reserve(保护组.size());
    for (const auto& 项 : 保护组) 节点组.push_back(项.结构.节点.编码);
    const auto 当前 = 全局基础数据集.查询节点组完整结构(节点组);
    if (当前.状态 == R::资源失败) return S::资源失败;
    if (当前.状态 == R::节点不存在 || 当前.状态 == R::引用不存在) return S::前提已变化;
    if (当前.状态 != R::已完成 || 当前.节点组.size() != 保护组.size()) return S::内部不一致;
    for (const auto& 项 : 当前.节点组) {
        const auto 已读 = std::ranges::find(保护组, 项.查询节点,
            [](const auto& 原) { return 原.结构.节点.编码; });
        if (!项.快照 || 已读 == 保护组.end() || !信息定义快照相同(*已读, *项.快照))
            return S::前提已变化;
    }
    return S::已完成;
}

特征概念规则状态 附入I64已知成员(基础节点组追加请求& 请求, 稳定编码 概念,
    const 特征概念I64已知值集& 增量, std::span<const 基础联合节点快照> 采用来源) {
    using S = 特征概念规则状态;
    std::vector<基础联合节点快照> 来源组(采用来源.begin(), 采用来源.end());
    for (const auto& 项 : 增量.成员组)
        if (项.采用来源 == 概念 || std::ranges::none_of(来源组, [&](const auto& 来源) {
            return 来源.结构.节点.编码 == 项.采用来源;
        })) return S::入口拒绝;
    if (!合并正式定义保护(请求.预期联合节点组, 来源组)) return S::前提已变化;
    for (const auto 键 : {节点类型字段, I64已知成员字段, I64已知成员节点类型,
        I64已知成员数值字段, I64已知成员来源字段})
        if (std::ranges::none_of(请求.只读预期.节点组, [&](const auto& n) { return n.编码 == 键; }))
            请求.只读预期.节点组.push_back({键});
    for (const auto& 项 : 增量.成员组) {
        const auto 索引 = 请求.新节点组.size();
        请求.新节点组.push_back({{
            {节点类型字段, I64已知成员节点类型},
            {I64已知成员数值字段, 基础值{项.值}},
            {I64已知成员来源字段, 项.采用来源},
        }});
        请求.追加字段组.push_back({概念, I64已知成员字段, 基础组内节点引用{索引}});
    }
    return S::已完成;
}

// 只核本根登记、定义及其名称端点；不得在身份读取中遍历FT树。
特征类别根读取结果 读取类别根内部() {
    using S = 正式概念读取状态;
    if (!结构已初始化()) return {S::依赖未就绪, {}, {}};
    if (!结构仍存在()) 信息引用定义故障(L"特征类别根schema不完整。");
    特征类别根读取结果 out;
    for (const auto key : {特征概念树, 节点类型字段, 特征类别根节点类型,
        特征类别根登记字段, 名称关系字段}) {
        const auto s = 信息定义快照(key);
        if (!s) 信息引用定义故障(L"特征类别根schema端点丢失。");
        if (!合并正式定义保护(out.完整保护组, {*s}))
            return {S::前提已变化, {}, {}};
    }
    const auto& owner = out.完整保护组.front();
    std::optional<稳定编码> root;
    for (const auto& f : owner.结构.字段组) {
        if (f.字段节点 != 特征类别根登记字段) continue;
        const auto* ref = std::get_if<稳定编码>(&f.内容);
        if (!ref || !有效(*ref) || root) 信息引用定义故障(L"特征类别根登记重复或材料错误。");
        root = *ref;
    }
    if (!root) {
        if (!信息定义保护仍相同(out.完整保护组)) return {S::前提已变化, {}, {}};
        return out;
    }
    const auto snapshot = 信息定义快照(*root);
    if (!snapshot) 信息引用定义故障(L"已登记特征类别根丢失。");
    if (!snapshot->入向外部关系组.empty() || !snapshot->出向外部关系组.empty())
        信息引用定义故障(L"特征类别根不得具有外部父子或组织边。");
    特征类别根信息 info{*root, {}};
    std::size_t typeCount = 0;
    for (const auto& f : snapshot->结构.字段组) {
        const auto* ref = std::get_if<稳定编码>(&f.内容);
        if (!ref || !有效(*ref)) 信息引用定义故障(L"特征类别根只允许类型和名称引用。");
        if (f.字段节点 == 节点类型字段) {
            if (*ref != 特征类别根节点类型 || ++typeCount != 1)
                信息引用定义故障(L"特征类别根类型不符或重复。");
        } else if (f.字段节点 == 名称关系字段) {
            if (std::find(info.名称关系.begin(), info.名称关系.end(), *ref) != info.名称关系.end())
                信息引用定义故障(L"特征类别根名称重复。");
            const auto name = 信息定义快照(*ref);
            if (!name) 信息引用定义故障(L"特征类别根名称端点丢失。");
            if (!合并正式定义保护(out.完整保护组, {*name})) return {S::前提已变化, {}, {}};
            info.名称关系.push_back(*ref);
        } else 信息引用定义故障(L"特征类别根混入材料、值域或未知字段。");
    }
    if (typeCount != 1) 信息引用定义故障(L"特征类别根缺少唯一类型。");
    if (!合并正式定义保护(out.完整保护组, {*snapshot})
        || !信息定义保护仍相同(out.完整保护组)) return {S::前提已变化, {}, {}};
    out.状态 = S::已读取;
    out.信息 = std::move(info);
    return out;
}
}

特征类别根读取结果 概念_特征类::读取特征类别根概念保护() const noexcept {
    try {
        std::lock_guard lock(特征概念树互斥);
        return 读取类别根内部();
    } catch (...) { 信息引用定义故障(L"特征类别根身份读取工程异常。"); }
}

特征概念编码操作结果 概念_特征类::建立或取得特征类别根概念() noexcept {
    using S = 特征概念规则状态;
    try {
        std::lock_guard lock(特征概念树互斥);
        const auto before = 读取类别根内部();
        if (before.状态 == 正式概念读取状态::依赖未就绪) return {S::读取接口未装配, {}};
        if (before.状态 == 正式概念读取状态::前提已变化) return {S::前提已变化, {}};
        if (before.信息) return {S::无变化, before.信息->节点};
        if (before.完整保护组.empty()) 信息引用定义故障(L"类别根创建缺少空登记证明。");
        基础节点组追加请求 request;
        request.预期联合节点组 = before.完整保护组;
        request.新节点组.push_back({{{节点类型字段, 特征类别根节点类型}}});
        request.追加字段组.push_back({特征概念树, 特征类别根登记字段, 基础组内节点引用{0}});
        const auto added = 全局基础数据集.原子追加节点组(request);
        if (added.状态 == 基础节点组追加状态::预期不符) return {S::前提已变化, {}};
        if (added.状态 != 基础节点组追加状态::已完成 || added.新节点组.size() != 1)
            信息引用定义故障(L"类别根原子创建失败。");
        const auto back = 读取类别根内部();
        if (back.状态 == 正式概念读取状态::前提已变化) return {S::前提已变化, {}};
        if (!back.信息 || back.信息->节点 != added.新节点组.front())
            信息引用定义故障(L"类别根发表后读回不符，保留发表结果。");
        return {S::已完成, back.信息->节点};
    } catch (...) { 信息引用定义故障(L"特征类别根创建工程异常。"); }
}

特征分类关系保护结果 概念_特征类::读取特征分类关系保护(稳定编码 n) const noexcept {
    using S = 特征概念规则状态;
    try {
        std::lock_guard lock(特征概念树互斥);
        const auto root = 读取类别根内部();
        if (root.状态 == 正式概念读取状态::依赖未就绪) return {S::读取接口未装配, {}, {}};
        if (root.状态 == 正式概念读取状态::前提已变化) return {S::前提已变化, {}, {}};
        if (!root.信息 || !有效(n)) return {};
        auto protections = root.完整保护组;
        特征分类关系信息 info{n, n == root.信息->节点, {}, {}};
        auto source = n;
        if (info.是类别根) source = 特征概念树;
        else if (!是特征概念节点(n)) return {};

        // 活动集合识别环，完成集合允许多个核验路径汇合到同一FT祖先。
        std::set<稳定编码> active, done;
        std::function<bool(稳定编码)> verify = [&](稳定编码 ft) {
            if (done.count(ft)) return true;
            if (!active.insert(ft).second) 信息引用定义故障(L"FT分类父链成环。");
            const auto def = 读取特征概念定义保护(ft);
            if (def.前提已变化) return false;
            if (def.状态 != 基础结构操作状态::已完成 || !def.信息 || def.预期节点组.empty())
                信息引用定义故障(L"FT分类端点定义不完整。");
            if (!合并正式定义保护(protections, def.预期节点组)) return false;
            const auto s = 信息定义快照(ft);
            if (!s || !合并正式定义保护(protections, {*s})) return false;
            std::optional<稳定编码> parent;
            for (const auto& edge : s->入向外部关系组) {
                if (edge.类型 != 基础外部关系类型::父子) continue;
                if (parent || edge.目标节点 != ft || edge.角色或顺序 != 0)
                    信息引用定义故障(L"FT分类父关系不唯一或角色错误。");
                parent = edge.源节点;
                const auto ps = 信息定义快照(*parent);
                if (!ps) 信息引用定义故障(L"FT分类父端点丢失。");
                if (std::count(ps->出向外部关系组.begin(), ps->出向外部关系组.end(), edge) != 1)
                    信息引用定义故障(L"FT分类父关系正反向不一致。");
                if (!合并正式定义保护(protections, {*ps})) return false;
            }
            if (!parent) 信息引用定义故障(L"FT分类缺少父节点。");
            if (*parent != 特征概念树 && !verify(*parent)) return false;
            active.erase(ft);
            done.insert(ft);
            return true;
        };
        if (!info.是类别根) {
            if (!verify(n)) return {S::前提已变化, {}, {}};
            const auto s = 信息定义快照(n);
            if (!s || !合并正式定义保护(protections, {*s})) return {S::前提已变化, {}, {}};
            for (const auto& edge : s->入向外部关系组) if (edge.类型 == 基础外部关系类型::父子) {
                if (edge.源节点 == 特征概念树) info.直接上位概念组.push_back(root.信息->节点);
                else info.直接上位概念组.push_back(edge.源节点);
            }
        }
        const auto sourceSnapshot = 信息定义快照(source);
        if (!sourceSnapshot || !合并正式定义保护(protections, {*sourceSnapshot})) return {S::前提已变化, {}, {}};
        std::set<稳定编码> children;
        for (const auto& edge : sourceSnapshot->出向外部关系组) {
            if (edge.类型 != 基础外部关系类型::父子) continue;
            if (edge.源节点 != source || edge.角色或顺序 != 0 || !children.insert(edge.目标节点).second)
                信息引用定义故障(L"FT分类子关系重复或角色错误。");
            if (info.是类别根) {
                using R = 基础结构操作状态;
                const auto 读取 = 全局基础数据集.查询节点组完整结构({edge.目标节点});
                if (读取.状态 != R::已完成 || 读取.节点组.size() != 1 || !读取.节点组.front().快照)
                    信息引用定义故障(L"FT分类子端点不可完整读取。");
                const auto& 快照 = *读取.节点组.front().快照;
                const bool 待完善标记 = std::ranges::any_of(快照.结构.字段组, [](const auto& 字段) {
                    return 字段.字段节点 == 节点类型字段
                        && 字段.内容 == 基础字段内容{待完善特征概念节点类型};
                });
                if (待完善标记) {
                    const auto 待完善 = 按节点读取待完善特征概念(edge.目标节点);
                    if (待完善.状态 == S::前提已变化) return {S::前提已变化, {}, {}};
                    if (待完善.状态 != S::已完成 || !待完善.信息 || !待完善.节点快照)
                        信息引用定义故障(L"FT类别根下的待完善子身份不完整。");
                    if (待完善.信息->已完善 || !信息定义快照相同(快照, *待完善.节点快照))
                        return {S::前提已变化, {}, {}};
                    const auto 登记数 = std::ranges::count_if(sourceSnapshot->结构.字段组, [&](const auto& 字段) {
                        return 字段.字段节点 == 待完善特征概念登记字段
                            && 字段.内容 == 基础字段内容{edge.目标节点};
                    });
                    if (登记数 != 1 || std::ranges::count(快照.入向外部关系组, edge) != 1)
                        信息引用定义故障(L"FT类别根待完善子登记或组织边不一致。");
                    if (!合并正式定义保护(protections, {快照})) return {S::前提已变化, {}, {}};
                    continue;
                }
            }
            if (!verify(edge.目标节点)) return {S::前提已变化, {}, {}};
            info.直接下位概念组.push_back(edge.目标节点);
        }
        if (!信息定义保护仍相同(protections)) return {S::前提已变化, {}, {}};
        return {S::已完成, std::move(info), std::move(protections)};
    } catch (...) { 信息引用定义故障(L"特征分类保护读取工程异常。"); }
}

struct 存在集合保护准备凭据::实现 final {
    const 概念_特征类* owner = nullptr;
    const 新_特征值类* 值服务 = nullptr;
    std::thread::id 线程 = std::this_thread::get_id();
    稳定编码 类型根, 材料;
    std::vector<基础联合节点快照> 原依据;
    基础节点组追加请求 写集;
    std::optional<基础封存追加片段> 片段;
    std::optional<基础片段发布回执> 回执;
    bool 已消费 = false;
    ~实现() {
        if (线程 != std::this_thread::get_id())
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"存在集合保护凭据", L"凭据必须在创建线程释放。");
    }
};
存在集合保护准备凭据::存在集合保护准备凭据(std::unique_ptr<实现> p)
    : 实现_(std::move(p)) {}
存在集合保护准备凭据::~存在集合保护准备凭据() = default;
存在集合保护准备凭据::存在集合保护准备凭据(存在集合保护准备凭据&&) noexcept = default;
存在集合保护准备凭据& 存在集合保护准备凭据::operator=(存在集合保护准备凭据&&) noexcept = default;

bool 特征概念比较结果::成功() const noexcept {
    return 状态 == 特征概念规则状态::已完成 && 相等.has_value();
}

bool 特征概念聚合结果::成功() const noexcept {
    return (状态 == 特征概念规则状态::已完成
        || 状态 == 特征概念规则状态::无变化)
        && 值域.has_value();
}

bool 先天特征概念集合::完整() const noexcept {
    return 有效(毫米单位) && 有效(摄氏度单位) && 有效(三维空间坐标)
        && 有效(三维空间尺寸) && 有效(RGB颜色)
        && 有效(二维轮廓) && 有效(三维体素) && 有效(服务任务集合)
        && 有效(服务对象需求集合) && 有效(交互对象集合) && 有效(需求);
}

稳定编码 概念_特征类::概念集合成员保护字段() const noexcept {
    return 概念集合成员保护键;
}
特征概念规则状态 概念_特征类::读取概念集合成员(const 特征概念准确值& value,
    const 新_特征值类& values,std::vector<稳定编码>& out) const noexcept {
    try { auto signature=读概念集合签名(value,values);out=std::move(signature);return 特征概念规则状态::已完成; }
    catch(const 特征运算技术拒绝& e){return e.状态;}
    catch(const std::bad_alloc&){return 特征概念规则状态::资源失败;}
    catch(...){概念集合结构故障(L"读取集合材料发生内部错误。");}
}
特征概念规则状态 概念_特征类::确保概念集合材料保护(稳定编码 root,稳定编码 value,
    const 新_特征值类& values) noexcept {
    try {
        std::lock_guard lock(特征概念树互斥);
        const auto d=获取特征概念(root);
        if(!d)return 特征概念规则状态::入口拒绝;
        if(d->比较规则!=特征概念比较规则::概念集合身份判等)return 特征概念规则状态::规则不支持;
        保护概念集合材料(value,values);return 特征概念规则状态::已完成;
    }catch(const 特征运算技术拒绝& e){return e.状态;}
    catch(const std::bad_alloc&){return 特征概念规则状态::资源失败;}
    catch(...){概念集合结构故障(L"集合引用发布发生内部错误。");}
}

void 概念_特征类::装配存在引用读取接口(
    const 特征存在引用读取接口& 读取接口) noexcept {
    std::lock_guard 锁(特征概念树互斥);
    存在引用读取接口_ = &读取接口;
}

void 概念_特征类::装配任务成员读取接口(
    const 特征任务成员读取接口* 接口) noexcept {
    std::lock_guard 锁(特征概念树互斥);
    任务成员读取接口_ = 接口;
}

void 概念_特征类::装配需求成员读取接口(
    const 特征需求成员读取接口* 接口) noexcept {
    std::lock_guard 锁(特征概念树互斥);
    需求成员读取接口_ = 接口;
}

void 概念_特征类::装配存在成员读取接口(const 特征存在成员读取接口* 接口) noexcept {
    std::lock_guard 锁(特征概念树互斥);
    if (!接口 || (存在成员读取接口_ && 存在成员读取接口_ != 接口))
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"存在成员接口装配", L"不可替换运行中的存在成员提供者。");
    存在成员读取接口_ = 接口;
}
稳定编码 概念_特征类::存在集合成员保护字段() const noexcept {
    return 存在集合成员保护键;
}
稳定编码 概念_特征类::需求引用保护字段() const noexcept { return 需求引用保护键; }
稳定编码 概念_特征类::需求域引用保护字段() const noexcept { return 需求域引用保护键; }
void 概念_特征类::装配消息成员读取接口(const 特征消息成员读取接口* 接口) noexcept {
    std::lock_guard 锁(特征概念树互斥);
    if (!接口 || (消息成员读取器 && 消息成员读取器 != 接口)) std::terminate();
    消息成员读取接口_ = 接口;
    消息成员读取器 = 接口;
}
namespace {

constexpr std::array<std::string_view, 2> 消息集合保持扩展标记{
    "HY-Ego/7160/消息集合保持记录类型/v1", "HY-Ego/7160/消息集合保持材料来源字段/v1"};

struct 持久消息集合保持键 final {
    基础结构操作状态 状态 = 基础结构操作状态::内部不一致;
    稳定编码 类型字段, 记录类型, 来源字段, 成员字段;
};

持久消息集合保持键 读取持久消息集合保持键(const 基础持久视图& 视图) {
    using B = 基础结构操作状态;
    const auto 基础键 = 读取恢复特征概念结构(视图);
    if (基础键.状态 == B::资源失败) return {B::资源失败};
    if (基础键.状态 != B::已完成 || 基础键.键数 != 特征概念自键组.size()) return {};
    const auto 取键 = [&](const 稳定编码* 位置) {
        const auto 项 = std::ranges::find(特征概念自键组, 位置, &特征概念自键位置::节点);
        return 项 == 特征概念自键组.end() ? 稳定编码{}
            : 基础键.结构键[static_cast<std::size_t>(项 - 特征概念自键组.begin())];
    };
    const auto 类型字段 = 取键(&节点类型字段), 成员字段 = 取键(&消息集合成员保护键);
    if (!有效(类型字段) || !有效(成员字段) || 类型字段 == 成员字段) return {};

    std::array<稳定编码, 2> 扩展{};
    std::size_t 缺失 = 0;
    for (std::size_t i = 0; i < 扩展.size(); ++i) {
        const auto 读回 = 读取基础结构自键(视图, std::span{消息集合保持扩展标记}.subspan(i, 1));
        if (读回.状态 == B::资源失败) return {B::资源失败};
        if (读回.状态 == B::节点不存在) {
            ++缺失;
            continue;
        }
        if (读回.状态 != B::已完成 || 读回.节点组.size() != 1) return {};
        扩展[i] = 读回.节点组.front();
        if (!有效(扩展[i]) || std::ranges::find(基础键.结构键, 扩展[i]) != 基础键.结构键.end()) return {};
        const auto 节点 = 视图.结构().查询完整节点结构(扩展[i]);
        if (节点.状态 == B::资源失败) return {B::资源失败};
        if (节点.状态 != B::已完成 || !节点.结构 || 节点.结构->节点.编码 != 扩展[i]
            || 节点.结构->字段组.size() != 1) return {};
    }
    if (缺失 == 扩展.size()) return {B::节点不存在};
    if (缺失 || 扩展[0] == 扩展[1]) return {};
    return {B::已完成, 类型字段, 扩展[0], 扩展[1], 成员字段};
}

基础节点结构 读取消息保持基线节点(const 基础持久视图& 视图, 稳定编码 节点) {
    auto 读回 = 视图.结构().查询完整节点结构(节点);
    if (读回.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (读回.状态 != 基础结构操作状态::已完成 || !读回.结构 || 读回.结构->节点.编码 != 节点)
        throw std::logic_error("message retention baseline node unavailable");
    return std::move(*读回.结构);
}

基础节点结构 读取消息保持候选节点(const 基础持久运行包& 会话, const 基础持久追加候选& 候选, 稳定编码 节点) {
    auto [状态, 读回] = 会话.读取候选节点组(候选, {节点});
    if (状态 == 基础持久状态::资源失败) throw std::bad_alloc{};
    if (状态 != 基础持久状态::已读取 || 读回.状态 != 基础结构操作状态::已完成 || 读回.节点组.size() != 1
        || !读回.节点组.front().快照 || 读回.节点组.front().快照->结构.节点.编码 != 节点)
        throw std::logic_error("message retention candidate node unavailable");
    return std::move(读回.节点组.front().快照->结构);
}

std::vector<基础字段关系> 读取消息保持候选记录引用(const 基础持久运行包& 会话,
    const 基础持久追加候选& 候选, 稳定编码 值, 稳定编码 来源字段) {
    auto [状态, 反查] = 会话.读取候选目标字段(候选, 值, 来源字段);
    if (状态 == 基础持久状态::资源失败) throw std::bad_alloc{};
    if (状态 != 基础持久状态::已读取) throw std::logic_error("message retention candidate lookup failed");
    return 反查;
}

std::vector<稳定编码> 解码消息保持原始成员(const 基础节点结构& 结构, const 新特征值快照解码结构& 键) {
    if (结构.字段组.size() != 3) throw std::logic_error("message retention material field count invalid");
    const auto 值 = 新_特征值类::解码特征值快照(结构, 键);
    if (值.状态 != 新特征值快照解码状态::已解码 || !值.信息
        || 值.信息->节点 != 结构.节点.编码 || 值.信息->物理类型 != 材料物理类型::U64数组)
        throw std::logic_error("message retention material type invalid");
    const auto& 原始 = std::get<std::vector<std::uint64_t>>(值.信息->材料);
    std::vector<稳定编码> 成员;
    成员.reserve(原始.size());
    for (const auto 码 : 原始) {
        if (!码 || (!成员.empty() && 成员.back().值 >= 码)) throw std::logic_error("message retention members not canonical");
        成员.push_back({码});
    }
    return 成员;
}

bool 消息保持记录相合(const 基础节点结构& 记录, const 持久消息集合保持键& 键,
    const 基础字段关系& 来源, 稳定编码 值, std::span<const 稳定编码> 成员) {
    const auto 节点 = 记录.节点.编码;
    if (!有效(节点) || 成员.empty() || 记录.字段组.size() != 成员.size() + 2 || 来源.所属节点 != 节点
        || 来源.字段节点 != 键.来源字段 || 来源.内容 != 基础字段内容{值}) return false;
    bool 类型匹配 = false, 来源匹配 = false;
    std::set<稳定编码> 实际成员;
    for (const auto& 字段 : 记录.字段组) {
        if (字段.所属节点 != 节点) return false;
        const auto* 目标 = std::get_if<稳定编码>(&字段.内容);
        if (!目标 || !有效(*目标)) return false;
        if (字段.字段节点 == 键.类型字段) {
            if (类型匹配 || *目标 != 键.记录类型) return false;
            类型匹配 = true;
        } else if (字段.字段节点 == 键.来源字段) {
            if (来源匹配 || 字段 != 来源) return false;
            来源匹配 = true;
        } else if (字段.字段节点 != 键.成员字段 || !实际成员.insert(*目标).second) {
            return false;
        }
    }
    return 类型匹配 && 来源匹配 && std::ranges::equal(实际成员, 成员);
}

std::optional<新候选消息集合保持状态> 核验消息保持候选基线(const 概念_特征类* 所有者,
    const std::shared_ptr<基础持久运行包>& 会话, const std::shared_ptr<const 基础持久视图>& 原视图,
    const 基础持久追加候选& 候选) noexcept {
    using S = 新候选消息集合保持状态;
    using P = 基础持久状态;
    try {
        if (!会话 || !原视图) return S::结构不一致;
        std::lock_guard 锁(特征概念树互斥);
        if (基础持久运行包::读取已绑定会话(全局基础数据集) != 会话) return S::前提已变化;
        if (恢复概念持有者 != 所有者) return S::结构不一致;
        const auto 绑定 = 会话->核验候选基线(候选, 原视图);
        if (绑定 == P::已读取) return std::nullopt;
        return 绑定 == P::前提已变化 ? S::前提已变化 : S::结构不一致;
    } catch (...) { return S::结构不一致; }
}

基础候选节点凭据 重签消息保持前段(const 基础持久运行包& 会话, const 基础持久追加候选& 候选,
    const 基础持久视图& 原视图, 稳定编码 节点, const 新候选保持节点来源& 来源) {
    using B = 基础结构操作状态;
    using A = 基础节点组追加状态;
    const auto 原 = 原视图.结构().查询完整节点结构(节点);
    if (原.状态 == B::资源失败) throw std::bad_alloc{};
    if (原.状态 != B::节点不存在) throw std::logic_error("message retention staged identity already exists");
    const auto [状态, 凭据] = 会话.读取候选新节点(候选, 来源.片段, 来源.槽);
    if (状态 == A::资源失败) throw std::bad_alloc{};
    if (状态 != A::已完成 || !凭据 || 凭据->编码() != 节点)
        throw std::logic_error("message retention staged identity mismatch");
    return *凭据;
}

} // namespace

新持久消息集合保持键安装状态 概念_特征类::确认或登记持久消息集合保持键() const noexcept {
    using S = 新持久消息集合保持键安装状态;
    using P = 基础持久状态;
    using B = 基础结构操作状态;
    using A = 基础节点组追加状态;
    bool 已提交 = false;
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        const auto 原视图 = 会话 ? 会话->读取() : nullptr;
        if (!原视图) return S::未绑定;
        {
            std::lock_guard 锁(特征概念树互斥);
            if (恢复概念持有者 != this) return S::未绑定;
        }
        const auto 仍当前 = [&](const auto& 视图) {
            return 基础持久运行包::读取已绑定会话(全局基础数据集) == 会话 && 会话->读取() == 视图;
        };
        const auto 键 = 读取持久消息集合保持键(*原视图);
        if (!仍当前(原视图)) return S::前提已变化;
        if (键.状态 == B::已完成) return S::已存在;
        if (键.状态 == B::资源失败) return S::资源失败;
        if (键.状态 != B::节点不存在) return S::结构冲突;

        基础节点组追加请求 请求;
        for (const auto 标记 : 消息集合保持扩展标记) 请求.新节点组.push_back({{}, std::string(标记)});
        const auto 封存 = 会话->封存追加(请求);
        if (封存.状态 == A::资源失败) return S::资源失败;
        if (封存.状态 != A::已完成 || !封存.片段) return S::结构冲突;
        if (!仍当前(原视图)) return S::前提已变化;
        const auto 提交 = 会话->提交追加(原视图, {*封存.片段});
        if (提交.持久状态 == P::发布结果未知) return S::发布结果未知;
        if (提交.持久状态 == P::提交占用) return S::提交占用;
        if (提交.持久状态 == P::前提已变化) return S::前提已变化;
        if (提交.持久状态 == P::资源失败) return S::资源失败;
        if (提交.持久状态 != P::已提交) return S::结构冲突;
        已提交 = true;

        const auto 后视图 = 会话->读取();
        if (!后视图 || 后视图 == 原视图 || !仍当前(后视图) || 提交.回执组.size() != 1
            || !提交.回执组.front().对应片段(*封存.片段)) return S::发布后内部不一致;
        const auto 后键 = 读取持久消息集合保持键(*后视图);
        const auto& 回执 = 提交.回执组.front();
        const std::array 节点组{后键.记录类型, 后键.来源字段};
        if (后键.状态 != B::已完成 || !std::ranges::equal(节点组, 回执.新节点组())
            || 回执.新节点初始字段关系组().size() != 节点组.size()) return S::发布后内部不一致;
        for (std::size_t i = 0; i < 节点组.size(); ++i) {
            const auto 字段组 = 后视图->结构().查询字段(节点组[i], 节点组[i]);
            const auto& 字段回执 = 回执.新节点初始字段关系组()[i];
            if (字段组.size() != 1 || 字段回执.size() != 1 || 字段组.front().编码 != 字段回执.front())
                return S::发布后内部不一致;
        }
        return 仍当前(后视图) ? S::已登记 : S::发布后内部不一致;
    } catch (const std::bad_alloc&) { return 已提交 ? S::发布后内部不一致 : S::资源失败; }
    catch (const std::length_error&) { return 已提交 ? S::发布后内部不一致 : S::资源失败; }
    catch (...) { return 已提交 ? S::发布后内部不一致 : S::结构冲突; }
}

新候选消息集合保持准备结果 概念_特征类::准备候选消息集合保持(
    const std::shared_ptr<const 基础持久视图>& 原视图,
    const 基础持久追加候选& 候选, const 新候选消息集合保持输入& 输入) const noexcept {
    using S = 新候选消息集合保持状态;
    using B = 基础结构操作状态;
    using A = 基础节点组追加状态;
    using V = 新特征值保护读取状态;
    std::shared_ptr<基础持久运行包> 会话;
    const auto 完成 = [&](新候选消息集合保持准备结果 结果) noexcept -> 新候选消息集合保持准备结果 {
        if (会话) {
            if (const auto 错误 = 核验消息保持候选基线(this, 会话, 原视图, 候选)) return {*错误};
        }
        return 结果;
    };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (const auto 错误 = 核验消息保持候选基线(this, 会话, 原视图, 候选)) return {*错误};
        if (!有效(输入.原集合值) || !有效(输入.新集合值) || !有效(输入.新消息)
            || 输入.原集合值 == 输入.新集合值 || 输入.完整成员.empty()) return 完成({S::结构不一致});
        const auto M = 重签消息保持前段(*会话, 候选, *原视图, 输入.新消息, 输入.新消息来源);
        const auto 值键 = 读取恢复特征值结构(*原视图);
        if (值键.状态 == V::资源失败) return 完成({S::资源失败});
        if (值键.状态 != V::已读取) return 完成({S::结构不一致});
        const auto 解码键 = 值键.解码结构();
        auto 原成员 = 解码消息保持原始成员(读取消息保持基线节点(*原视图, 输入.原集合值), 解码键);

        const auto 键 = 读取持久消息集合保持键(*原视图);
        if (键.状态 == B::资源失败) return 完成({S::资源失败});
        if (键.状态 == B::节点不存在 && 原成员.empty()) return 完成({S::未安装});
        if (键.状态 != B::已完成) return 完成({S::结构不一致});
        const auto 原引用 = 原视图->结构().查询目标字段(输入.原集合值, 键.来源字段);
        if (原成员.empty()) {
            if (!原引用.empty()) return 完成({S::结构不一致});
        } else if (原引用.size() != 1 || !消息保持记录相合(
                读取消息保持基线节点(*原视图, 原引用.front().所属节点), 键,
                原引用.front(), 输入.原集合值, 原成员)) {
            return 完成({S::结构不一致});
        }

        const auto 插入点 = std::lower_bound(原成员.begin(), 原成员.end(), 输入.新消息);
        if (插入点 != 原成员.end() && *插入点 == 输入.新消息) return 完成({S::结构不一致});
        原成员.insert(插入点, 输入.新消息);
        const auto 新值结构 = 读取消息保持候选节点(*会话, 候选, 输入.新集合值);
        const auto 新成员 = 解码消息保持原始成员(新值结构, 解码键);
        if (原成员 != 新成员 || !std::ranges::equal(新成员, 输入.完整成员)) return 完成({S::结构不一致});
        std::vector<基础候选节点凭据> 凭据{M};
        if (输入.新集合来源) {
            凭据.push_back(重签消息保持前段(*会话, 候选, *原视图, 输入.新集合值, *输入.新集合来源));
        } else if (读取消息保持基线节点(*原视图, 输入.新集合值).字段组 != 新值结构.字段组) {
            return 完成({S::结构不一致});
        }

        const auto 反查 = 读取消息保持候选记录引用(*会话, 候选, 输入.新集合值, 键.来源字段);
        if (反查.size() > 1) return 完成({S::结构不一致});
        if (!反查.empty()) {
            const auto 已有 = 反查.front().所属节点;
            const auto 记录 = 读取消息保持候选节点(*会话, 候选, 已有);
            if (!消息保持记录相合(记录, 键, 反查.front(), 输入.新集合值, 新成员)
                || 读取消息保持基线节点(*原视图, 已有).字段组 != 记录.字段组)
                return 完成({S::结构不一致});
            return 完成({S::已复用基线, 已有});
        }

        基础节点组追加请求 请求;
        auto& 记录 = 请求.新节点组.emplace_back();
        记录.字段组.reserve(新成员.size() + 2);
        记录.字段组.push_back({键.类型字段, 键.记录类型});
        记录.字段组.push_back({键.来源字段, 输入.新集合值});
        std::set<稳定编码> 引用{键.记录类型, 输入.新集合值};
        for (const auto 成员 : 新成员) {
            记录.字段组.push_back({键.成员字段, 成员});
            引用.insert(成员);
        }
        for (const auto 节点 : 引用) 请求.只读预期.节点组.push_back({节点});
        auto [封存状态, 片段] = 会话->封存候选片段(候选, 请求, 凭据);
        if (封存状态 == A::资源失败) return 完成({S::资源失败});
        if (封存状态 != A::已完成 || !片段) return 完成({S::结构不一致});
        return 完成({S::已封存, {}, std::move(片段)});
    } catch (const std::bad_alloc&) { return 完成({S::资源失败}); }
    catch (const std::length_error&) { return 完成({S::资源失败}); }
    catch (...) { return 完成({S::结构不一致}); }
}

新候选消息集合保持读回结果 概念_特征类::读取候选消息集合保持(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    稳定编码 新集合值, std::span<const 稳定编码> 完整成员, const 基础候选封存片段& 新记录片段) const noexcept {
    using S = 新候选消息集合保持状态;
    using B = 基础结构操作状态;
    using A = 基础节点组追加状态;
    using V = 新特征值保护读取状态;
    std::shared_ptr<基础持久运行包> 会话;
    const auto 完成 = [&](新候选消息集合保持读回结果 结果) noexcept -> 新候选消息集合保持读回结果 {
        if (会话) {
            if (const auto 错误 = 核验消息保持候选基线(this, 会话, 原视图, 候选)) return {*错误};
        }
        return 结果;
    };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (const auto 错误 = 核验消息保持候选基线(this, 会话, 原视图, 候选)) return {*错误};
        const auto [读回, 凭据] = 会话->读取候选新节点(候选, 新记录片段, 0);
        if (读回 == A::资源失败) return 完成({S::资源失败});
        if (读回 != A::已完成 || !凭据 || !有效(凭据->编码())) return 完成({S::结构不一致});
        const auto 键 = 读取持久消息集合保持键(*原视图);
        if (键.状态 == B::资源失败) return 完成({S::资源失败});
        if (键.状态 != B::已完成) return 完成({S::结构不一致});
        const auto 值键 = 读取恢复特征值结构(*原视图);
        if (值键.状态 == V::资源失败) return 完成({S::资源失败});
        if (值键.状态 != V::已读取) return 完成({S::结构不一致});
        const auto 新值 = 读取消息保持候选节点(*会话, 候选, 新集合值);
        if (!std::ranges::equal(解码消息保持原始成员(新值, 值键.解码结构()), 完整成员))
            return 完成({S::结构不一致});
        const auto 反查 = 读取消息保持候选记录引用(*会话, 候选, 新集合值, 键.来源字段);
        if (反查.size() != 1 || 反查.front().所属节点 != 凭据->编码()
            || !消息保持记录相合(读取消息保持候选节点(*会话, 候选, 凭据->编码()), 键,
                反查.front(), 新集合值, 完整成员)) return 完成({S::结构不一致});
        return 完成({S::已读取, *凭据});
    } catch (const std::bad_alloc&) { return 完成({S::资源失败}); }
    catch (const std::length_error&) { return 完成({S::资源失败}); }
    catch (...) { return 完成({S::结构不一致}); }
}

稳定编码 概念_特征类::消息集合成员保护字段() const noexcept {
    return 消息集合成员保护键;
}

struct 新消息集合保持材料::实现 final {
    const 概念_特征类* owner = nullptr;
    std::thread::id 线程 = std::this_thread::get_id();
    稳定编码 值, 保护键;
    std::vector<稳定编码> 成员;
    std::set<稳定编码> 既有保持;
    基础联合节点快照 宿主;
    std::vector<基础节点> 成员身份;
};
新消息集合保持材料::新消息集合保持材料(std::unique_ptr<实现> p) noexcept : 实现_(std::move(p)) {}
新消息集合保持材料::~新消息集合保持材料() = default;
新消息集合保持材料::新消息集合保持材料(新消息集合保持材料&&) noexcept = default;
新消息集合保持材料& 新消息集合保持材料::operator=(新消息集合保持材料&&) noexcept = default;

新消息集合保持读取结果 概念_特征类::读取消息集合保持材料(
    稳定编码 value, const 新_特征值类& values) const noexcept {
    using S = 特征概念规则状态;
    try {
        if (!有效(value)) return {S::入口拒绝, {}};
        auto p = std::make_unique<新消息集合保持材料::实现>();
        p->owner = this; p->值 = value;
        {
            std::lock_guard lock(特征概念树互斥);
            if (!有效(消息集合成员保护键)) return {S::读取接口未装配, {}};
            p->保护键 = 消息集合成员保护键;
        }
        // V的物理材料只经值owner读取；本owner仅解析自己的保持字段。
        const auto v = values.获取特征值(value);
        if (!v) return {S::值不存在, {}};
        const auto* ids = std::get_if<std::vector<std::uint64_t>>(&v->材料);
        if (v->物理类型 != 材料物理类型::U64数组 || !ids
            || !std::is_sorted(ids->begin(), ids->end())
            || std::adjacent_find(ids->begin(), ids->end()) != ids->end()) return {S::材料类型不相容, {}};
        p->成员.reserve(ids->size());
        std::set<稳定编码> nodes{value};
        for (const auto id : *ids) {
            if (!有效(稳定编码{id}) || id == value.值) return {S::材料类型不相容, {}};
            p->成员.push_back(稳定编码{id}); nodes.insert(稳定编码{id});
        }
        const auto batch = 全局基础数据集.查询节点组完整结构({nodes.begin(), nodes.end()});
        if (batch.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
        if (batch.状态 != 基础结构操作状态::已完成 || batch.节点组.size() != nodes.size())
            return {S::内部不一致, {}};
        for (const auto& n : batch.节点组) {
            if (!n.快照) return {S::值不存在, {}};
            if (n.查询节点 == value) p->宿主 = *n.快照;
            else p->成员身份.push_back(n.快照->结构.节点);
        }
        for (const auto& f : p->宿主.结构.字段组) if (f.字段节点 == p->保护键) {
            const auto* m = std::get_if<稳定编码>(&f.内容);
            if (!m || !std::binary_search(p->成员.begin(), p->成员.end(), *m)
                || !p->既有保持.insert(*m).second) return {S::内部不一致, {}};
        }
        return {S::已完成, 新消息集合保持材料{std::move(p)}};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (const std::length_error&) { return {S::资源失败, {}}; }
    catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取消息集合保持材料", L"保持材料读取发生工程异常");
    }
}
基础节点组追加请求 概念_特征类::构造消息集合成员保持(
    新消息集合保持材料&& material, const 新消息待发表凭据& pending) const {
    if (!material.实现_ || material.实现_->owner != this
        || material.实现_->线程 != std::this_thread::get_id() || pending.已采用
        || pending.消息节点组.empty()) throw std::logic_error("message retention preparation or credential is not usable");
    // 移走一次资格；后续分配失败亦不能再次构造，零发表由记录owner重签本轮材料。
    auto p = std::move(material.实现_);
    std::set<稳定编码> batch;
    for (const auto m : pending.消息节点组) {
        if (!有效(m) || !batch.insert(m).second
            || !std::binary_search(p->成员.begin(), p->成员.end(), m))
            throw std::logic_error("pending message batch is not contained in the collection");
        const auto i = std::find_if(pending.完整前提.begin(), pending.完整前提.end(),
            [&](const auto& n) { return n.结构.节点.编码 == m; });
        if (i == pending.完整前提.end() || !i->结构.字段组.empty() || !i->入向字段组.empty()
            || !i->入向外部关系组.empty() || !i->出向外部关系组.empty() || p->既有保持.contains(m))
            throw std::logic_error("pending message has no private empty identity");
    }
    基础节点组追加请求 out;
    out.预期联合节点组.push_back(std::move(p->宿主));
    out.只读预期.节点组 = std::move(p->成员身份);
    for (const auto m : p->成员) if (!p->既有保持.contains(m))
        out.追加字段组.push_back({p->值, p->保护键, m});
    return out;
}
新消息集合退出来源::新消息集合退出来源(基础封存追加片段 part,
    std::vector<稳定编码> fields,std::vector<稳定编码> edges)
    :片段_(std::move(part)),删除字段_(std::move(fields)),删除关系_(std::move(edges)) {}
struct 新消息集合保持退出准备::实现 final {
    const 概念_特征类* owner;
    const std::thread::id thread=std::this_thread::get_id();
    新消息集合退出来源 source;
    std::optional<基础封存追加片段> protection;
    std::shared_ptr<基础片段组合结果> receipt=std::make_shared<基础片段组合结果>();
    bool submitted=false;
    实现(const 概念_特征类* o,新消息集合退出来源&& s):owner(o),source(std::move(s)){}
};
新消息集合保持退出准备::新消息集合保持退出准备(std::unique_ptr<实现> p) noexcept:实现_(std::move(p)){}
新消息集合保持退出准备::~新消息集合保持退出准备()=default;
新消息集合保持退出准备::新消息集合保持退出准备(新消息集合保持退出准备&&) noexcept=default;
新消息集合保持退出准备& 新消息集合保持退出准备::operator=(新消息集合保持退出准备&&) noexcept=default;
新消息集合保持退出准备结果 概念_特征类::准备消息集合保持退出(
    const std::vector<稳定编码>& materials,const 新_特征值类& values,新消息集合退出来源&& source) const noexcept {
    using S=基础节点组追加状态;
    try {
        if(materials.empty())return {S::入口拒绝,{}};
        稳定编码 key;
        {std::lock_guard lock(特征概念树互斥);key=消息集合成员保护键;}
        if(!有效(key))throw std::logic_error("message retention schema unavailable");
        const std::set<稳定编码> fields(source.删除字段_.begin(),source.删除字段_.end());
        const std::set<稳定编码> edges(source.删除关系_.begin(),source.删除关系_.end());
        const std::set<稳定编码> distinct(materials.begin(),materials.end());
        std::set<稳定编码> 旧消息目标;
        基础节点组追加请求 q;
        for(const auto V:distinct) {
            if(!有效(V))return {S::入口拒绝,{}};
            const auto value=values.获取特征值(V);
            if(!value) {
                if(!全局基础数据集.查询节点(V))return {S::预期不符,{}};
                throw std::logic_error("message retention value is unreadable");
            }
            const auto* ids=std::get_if<std::vector<std::uint64_t>>(&value->材料);
            if(value->物理类型!=材料物理类型::U64数组||!ids
                ||!std::is_sorted(ids->begin(),ids->end())||std::adjacent_find(ids->begin(),ids->end())!=ids->end())
                throw std::logic_error("message retention value is not canonical message material");
            const auto batch=全局基础数据集.查询节点组完整结构({V});
            if(batch.状态==基础结构操作状态::资源失败)return {S::资源失败,{}};
            if(batch.状态!=基础结构操作状态::已完成||batch.节点组.size()!=1)
                throw std::logic_error("message retention exit snapshot unavailable");
            if(!batch.节点组.front().快照)return {S::预期不符,{}};
            const auto& snapshot=*batch.节点组.front().快照;
            // 来源的每一项都属于同次必须提交的world片段，不能仅凭caller声明退出。
            for(const auto& f:snapshot.入向字段组)if(!fields.contains(f.编码))return {S::引用仍存在,{}};
            for(const auto& e:snapshot.入向外部关系组)if(!edges.contains(e.编码))return {S::引用仍存在,{}};
            std::set<std::uint64_t> held;
            for(const auto& f:snapshot.结构.字段组)if(f.字段节点==key) {
                const auto* M=std::get_if<稳定编码>(&f.内容);
                if(!M||!有效(*M)||!std::binary_search(ids->begin(),ids->end(),M->值)||!held.insert(M->值).second)
                    throw std::logic_error("message retention exit protection corrupt");
                q.删除字段关系组.push_back(f.编码);
                if(!distinct.contains(*M))旧消息目标.insert(*M);
            }
            if(held.size()!=ids->size())throw std::logic_error("message retention exit lacks complete protection");
            q.预期联合节点组.push_back(snapshot);
        }
        if(!旧消息目标.empty()) {
            // 解除保持需要保护旧消息端点，消息的删除仍由记录所有者负责。
            auto targets=全局基础数据集.查询节点组完整结构({旧消息目标.begin(),旧消息目标.end()});
            if(targets.状态==基础结构操作状态::资源失败)return {S::资源失败,{}};
            if(targets.状态!=基础结构操作状态::已完成||targets.节点组.size()!=旧消息目标.size())
                throw std::logic_error("message retention exit targets unavailable");
            for(auto& n:targets.节点组) {
                if(!n.快照)return {S::预期不符,{}};
                q.预期联合节点组.push_back(std::move(*n.快照));
            }
        }
        const auto sealed=全局基础数据集.封存原子追加片段(q);
        if(!sealed.片段)return {sealed.状态,{}};
        auto p=std::make_unique<新消息集合保持退出准备::实现>(this,std::move(source));
        p->protection=*sealed.片段;
        return {S::已完成,std::unique_ptr<新消息集合保持退出准备>(new 新消息集合保持退出准备(std::move(p)))};
    }catch(const std::bad_alloc&){return {S::资源失败,{}};}
    catch(const std::length_error&){return {S::资源失败,{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"准备隔离消息集合保持退出",L"当前材料或语义来源结构损坏。");}
}
新消息集合保持退出提交结果 概念_特征类::提交消息集合保持联合退出(
    新消息集合保持退出准备& preparation,const std::vector<基础封存追加片段>& other) noexcept {
    using S=基础节点组追加状态;
    try {
        auto* p=preparation.实现_.get();
        if(!p||p->owner!=this||p->thread!=std::this_thread::get_id()||p->submitted||!p->protection)
            throw std::logic_error("message retention exit preparation consumed or foreign");
        p->submitted=true;
        std::vector<基础封存追加片段> parts;
        parts.reserve(other.size()+2);parts.push_back(p->source.片段_);parts.push_back(*p->protection);
        parts.insert(parts.end(),other.begin(),other.end());
        // 与普通F/FC类型化采用共用此锁；锁内不回调其它owner。
        std::lock_guard lock(特征概念树互斥);
        auto published=全局基础数据集.原子追加封存片段组(parts);
        if(published.状态!=S::已完成)return {published.状态,{}};
        p->receipt->片段回执组.swap(published.片段回执组);
        p->receipt->状态=S::已完成;
        return {S::已完成,p->receipt};
    }catch(const std::bad_alloc&){return {S::资源失败,{}};}
    catch(const std::length_error&){return {S::资源失败,{}};}
    catch(...){工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"提交隔离消息集合保持退出",L"同组退出提交异常，保留正式发表回执。");}
}
特征概念规则状态 概念_特征类::读取消息成员身份(
    稳定编码 节点, std::vector<基础联合节点快照>* 保护) const noexcept {
    using S = 特征概念规则状态;
    try {
        std::lock_guard 锁(特征概念树互斥);
        if (!消息成员读取器) return S::读取接口未装配;
        if (!有效(节点)) return S::入口拒绝;
        const auto r = 消息成员读取器->读取消息集合成员身份(节点);
        if (r.状态 != S::已完成) return r.状态;
        if (r.消息节点 != 节点 || r.身份保护.empty()
            || std::none_of(r.身份保护.begin(), r.身份保护.end(), [&](const auto& s) {
                return s.结构.节点.编码 == 节点;
            })) return S::内部不一致;
        if (保护) *保护 = r.身份保护;
        return S::已完成;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (...) { return S::内部不一致; }
}
特征概念规则状态 概念_特征类::读取消息集合成员(
    const 特征概念准确值& 值, const 新_特征值类& 值服务,
    std::vector<稳定编码>& 输出, std::vector<基础联合节点快照>* 保护) const noexcept {
    try {
        std::lock_guard 锁(特征概念树互斥);
        return 读取消息集合材料(值, 值服务, 输出, 保护);
    } catch (const std::bad_alloc&) { return 特征概念规则状态::资源失败; }
    catch (...) { return 特征概念规则状态::内部不一致; }
}
特征概念规则状态 概念_特征类::核验存在集合材料保护(
    稳定编码 类型根, 稳定编码 材料, const 新_特征值类& 值服务) const noexcept {
    using S = 特征概念规则状态;
    try {
        std::lock_guard 锁(特征概念树互斥);
        const auto d = 获取特征概念(类型根);
        const auto path = 读取单概念路径(类型根);
        if (!d || !path || path->根 != 类型根
            || d->比较规则 != 特征概念比较规则::存在集合身份判等)
            return S::入口拒绝;
        const auto value = 值服务.获取特征值(材料);
        if (!value) return S::值不存在;
        if (value->物理类型 != 材料物理类型::U64数组
            || !std::holds_alternative<std::vector<std::uint64_t>>(value->材料))
            return S::材料类型不相容;
        const auto members = 存在材料成员(材料, 值服务);
        const auto g = 读取存在保护(材料);
        return g.快照 && 保护成员组(g) == members ? S::已完成 : S::内部不一致;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (...) { return S::内部不一致; }
}
存在集合保护准备结果 概念_特征类::准备存在集合材料保护(
    稳定编码 类型根, 稳定编码 材料, const 新_特征值类& 值服务,
    const std::vector<基础联合节点快照>& 旧依据) noexcept {
    using S = 特征概念规则状态;
    try {
        std::lock_guard 锁(特征概念树互斥);
        const auto d = 获取特征概念(类型根);
        const auto path = 读取单概念路径(类型根);
        if (!d || !path || path->根 != 类型根
            || d->比较规则 != 特征概念比较规则::存在集合身份判等)
            return {S::入口拒绝, {}};
        if (!存在成员读取接口_) return {S::读取接口未装配, {}};
        auto p = std::make_unique<存在集合保护准备凭据::实现>();
        p->owner = this; p->值服务 = &值服务; p->类型根 = 类型根; p->材料 = 材料;
        std::vector<稳定编码> nodes;
        for (const auto& s : 旧依据) {
            if (!有效(s.结构.节点.编码)
                || std::find(nodes.begin(), nodes.end(), s.结构.节点.编码) != nodes.end())
                return {S::入口拒绝, {}};
            nodes.push_back(s.结构.节点.编码);
        }
        p->原依据 = 旧依据;
        if (!nodes.empty()) {
            const auto b = 全局基础数据集.查询节点组完整结构(nodes);
            if (b.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
            if (b.状态 != 基础结构操作状态::已完成 || b.节点组.size() != nodes.size())
                return {S::内部不一致, {}};
            for (std::size_t i = 0; i < nodes.size(); ++i) {
                const auto found = std::find_if(b.节点组.begin(), b.节点组.end(),
                    [&](const auto& item) { return item.查询节点 == nodes[i]; });
                if (found == b.节点组.end()) return {S::内部不一致, {}};
                const auto& current = *found;
                const auto& old = 旧依据[i];
                if (!current.快照 || current.快照->结构.字段组 != old.结构.字段组
                    || current.快照->入向字段组 != old.入向字段组
                    || current.快照->入向外部关系组 != old.入向外部关系组
                    || current.快照->出向外部关系组 != old.出向外部关系组)
                    return {S::前提已变化, {}};
            }
        }
        std::vector<稳定编码> members;
        const auto read = 读取存在集合材料(材料, 值服务, 存在成员读取接口_, members);
        if (read != S::已完成) return {read, {}};
        const auto oldG = 读取存在保护(材料);
        if (oldG.快照) {
            if (保护成员组(oldG) != members) return {S::内部不一致, {}};
        } else {
            p->写集.预期联合节点组 = 旧依据;
            const auto ready = 追加存在集合保护写集(
                p->写集, 材料, members, *存在成员读取接口_, 值服务);
            if (ready != S::已完成) return {ready, {}};
            // 本凭据仅允许追加；禁止以后将删除/替换混入追加依据推进。
            if (!p->写集.替换字段组.empty() || !p->写集.删除字段关系组.empty())
                return {S::内部不一致, {}};
            const auto seal = 全局基础数据集.封存原子追加片段(p->写集);
            if (seal.状态 != 基础节点组追加状态::已完成 || !seal.片段)
                return {seal.状态 == 基础节点组追加状态::资源失败 ? S::资源失败 : S::内部不一致, {}};
            p->片段 = *seal.片段;
            const auto result = 全局基础数据集.原子追加封存片段组({*p->片段});
            if (result.状态 == 基础节点组追加状态::预期不符) return {S::前提已变化, {}};
            if (result.状态 != 基础节点组追加状态::已完成)
                return {result.状态 == 基础节点组追加状态::资源失败 ? S::资源失败 : S::内部不一致, {}};
            if (result.片段回执组.size() != 1 || !result.片段回执组.front().对应片段(*p->片段))
                throw std::logic_error("existence protection receipt mismatch");
            p->回执 = result.片段回执组.front();
        }
        存在集合保护准备结果 result;
        result.状态 = S::已完成;
        result.凭据 = 存在集合保护准备凭据{std::move(p)};
        return result;
    } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (...) { return {S::内部不一致, {}}; }
}
存在集合依据推进结果 概念_特征类::消费存在集合保护依据(
    存在集合保护准备凭据&& token) const noexcept {
    using S = 特征概念规则状态;
    if (!token.实现_ || token.实现_->owner != this || token.实现_->已消费
        || token.实现_->线程 != std::this_thread::get_id())
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"消费存在集合保护依据",
            L"凭据owner、线程或消费阶段错误。");
    auto& p = *token.实现_;
    p.已消费 = true;
    try {
        std::lock_guard 锁(特征概念树互斥);
        auto advanced = p.原依据;
        if (p.片段.has_value() != p.回执.has_value()) throw std::logic_error("missing protection receipt");
        if (p.回执) {
            const auto& r = *p.回执;
            const auto& q = p.写集;
            if (!r.对应片段(*p.片段) || r.新节点组().size() != q.新节点组.size()
                || r.新节点初始字段关系组().size() != q.新节点组.size()
                || r.追加字段关系组().size() != q.追加字段组.size()
                || r.追加外部关系组().size() != q.追加外部关系组.size()
                || !q.删除字段关系组.empty() || !q.替换字段组.empty())
                throw std::logic_error("protection receipt shape invalid");
            const auto node = [&](const auto& ref) -> 稳定编码 {
                if (const auto* n = std::get_if<稳定编码>(&ref)) return *n;
                const auto index = std::get<基础组内节点引用>(ref).索引;
                if (index >= r.新节点组().size()) throw std::logic_error("protection local reference invalid");
                return r.新节点组()[index];
            };
            const auto value = [&](const 基础组内字段内容& input) -> 基础字段内容 {
                if (const auto* direct = std::get_if<基础值>(&input)) return *direct;
                if (const auto* n = std::get_if<稳定编码>(&input)) return *n;
                const auto index = std::get<基础组内节点引用>(input).索引;
                if (index >= r.新节点组().size()) throw std::logic_error("protection field reference invalid");
                return r.新节点组()[index];
            };
            const auto addField = [&](const 基础字段关系& field) {
                if (!有效(field.编码)) throw std::logic_error("protection field code missing");
                for (auto& old : advanced) {
                    if (old.结构.节点.编码 == field.所属节点) old.结构.字段组.push_back(field);
                    const auto* target = std::get_if<稳定编码>(&field.内容);
                    if (target && *target == old.结构.节点.编码) old.入向字段组.push_back(field);
                }
            };
            for (std::size_t i = 0; i < q.新节点组.size(); ++i) {
                const auto& fields = q.新节点组[i].字段组;
                if (r.新节点初始字段关系组()[i].size() != fields.size())
                    throw std::logic_error("protection initial field receipt mismatch");
                for (std::size_t j = 0; j < fields.size(); ++j)
                    addField({r.新节点初始字段关系组()[i][j], r.新节点组()[i],
                        fields[j].字段节点, value(fields[j].内容)});
            }
            for (std::size_t i = 0; i < q.追加字段组.size(); ++i) {
                const auto& f = q.追加字段组[i];
                addField({r.追加字段关系组()[i], f.所属节点, f.字段节点, value(f.内容)});
            }
            for (std::size_t i = 0; i < q.追加外部关系组.size(); ++i) {
                const auto& source = q.追加外部关系组[i];
                const 基础外部关系 edge{r.追加外部关系组()[i], node(source.源节点),
                    node(source.目标节点), source.类型, source.角色或顺序};
                for (auto& old : advanced) {
                    if (old.结构.节点.编码 == edge.源节点) old.出向外部关系组.push_back(edge);
                    if (old.结构.节点.编码 == edge.目标节点) old.入向外部关系组.push_back(edge);
                }
            }
        }
        const auto protection = 核验存在集合材料保护(p.类型根, p.材料, *p.值服务);
        if (protection != S::已完成) return {protection, {}};
        std::vector<稳定编码> nodes;
        for (auto& old : advanced) {
            nodes.push_back(old.结构.节点.编码);
            const auto less = [](const auto& a, const auto& b) { return a.编码 < b.编码; };
            std::sort(old.结构.字段组.begin(), old.结构.字段组.end(), less);
            std::sort(old.入向字段组.begin(), old.入向字段组.end(), less);
            std::sort(old.入向外部关系组.begin(), old.入向外部关系组.end(), less);
            std::sort(old.出向外部关系组.begin(), old.出向外部关系组.end(), less);
        }
        if (!nodes.empty()) {
            const auto back = 全局基础数据集.查询节点组完整结构(nodes);
            if (back.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
            if (back.状态 != 基础结构操作状态::已完成 || back.节点组.size() != nodes.size())
                return {S::内部不一致, {}};
            for (std::size_t i = 0; i < nodes.size(); ++i) {
                const auto found = std::find_if(back.节点组.begin(), back.节点组.end(),
                    [&](const auto& item) { return item.查询节点 == nodes[i]; });
                if (found == back.节点组.end()) return {S::内部不一致, {}};
                const auto& current = *found;
                const auto& expected = advanced[i];
                if (!current.快照 || current.快照->结构.字段组 != expected.结构.字段组
                    || current.快照->入向字段组 != expected.入向字段组
                    || current.快照->入向外部关系组 != expected.入向外部关系组
                    || current.快照->出向外部关系组 != expected.出向外部关系组)
                    return {S::前提已变化, {}};
            }
        }
        return {S::已完成, std::move(advanced)};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
    catch (...) { return {S::内部不一致, {}}; }
}
特征概念规则状态 概念_特征类::确保存在集合材料保护(
    稳定编码 类型根, 稳定编码 材料, const 新_特征值类& 值服务) noexcept {
    auto ready = 准备存在集合材料保护(类型根, 材料, 值服务, {});
    if (ready.状态 != 特征概念规则状态::已完成) return ready.状态;
    if (!ready.凭据) return 特征概念规则状态::内部不一致;
    return 消费存在集合保护依据(std::move(*ready.凭据)).状态;
}

特征需求集合条件比较结果 概念_特征类::比较需求集合值域(
    稳定编码 类型根, const 特征概念准确值& 当前,
    const 特征概念需求集合值域& 目标,
    const 新_特征值类& 值服务) const noexcept {
    try {
        std::lock_guard 锁(特征概念树互斥);
        特征需求集合条件比较结果 结果;
        const auto 类型 = 获取特征概念(类型根);
        const auto 路径 = 读取单概念路径(类型根);
        if (!类型 || !路径 || 路径->根 != 类型根
            || 类型->比较规则 != 特征概念比较规则::需求集合身份判等) return 结果;
        const auto 规范域 = 规范化待比较值域(特征概念材料物理类型::U64数组, 目标);
        if (!规范域) return 结果;
        const auto& 域 = std::get<特征概念需求集合值域>(*规范域);
        结果.状态 = 校验需求成员(域.必含需求节点组, 需求成员读取接口_);
        if (结果.状态 != 特征概念规则状态::已完成) return 结果;
        std::vector<稳定编码> 成员;
        结果.状态 = 读取需求集合材料(当前, 值服务, 需求成员读取接口_, 成员);
        if (结果.状态 != 特征概念规则状态::已完成) return 结果;
        std::set_difference(域.必含需求节点组.begin(), 域.必含需求节点组.end(),
            成员.begin(), 成员.end(), std::back_inserter(结果.缺少需求节点组));
        结果.缺少任意需求 = 域.至少一个需求 && 成员.empty();
        bool 概念不满足 = false;
        if (!域.含概念成员组.empty() || !域.全部属于概念组.empty()) {
            if (!需求成员读取接口_) { 结果.状态 = 特征概念规则状态::读取接口未装配; return 结果; }
            结果.状态 = 核验概念成员项(域.含概念成员组, 域.全部属于概念组, 成员,
                [&](稳定编码 m, 稳定编码 C) { return 需求成员读取接口_->判定需求集合成员概念(m, C); },
                结果.缺少概念成员组, 结果.不属于概念组, 结果.未知概念组, 概念不满足);
            if (结果.状态 != 特征概念规则状态::已完成) return 结果;
        }
        结果.满足 = 结果.缺少需求节点组.empty() && !结果.缺少任意需求 && !概念不满足 ? 1 : 0;
        if (结果.满足 && !结果.未知概念组.empty()) { 结果.满足 = 0; 结果.状态 = 特征概念规则状态::成员归属未知; }
        return 结果;
    } catch (...) {
        特征需求集合条件比较结果 结果;
        结果.状态 = 特征概念规则状态::资源失败;
        return 结果;
    }
}

特征存在集合条件比较结果 概念_特征类::比较存在集合值域(
    稳定编码 类型根, const 特征概念准确值& 当前,
    const 特征概念存在集合值域& 目标,
    const 新_特征值类& 值服务) const noexcept {
    try {
        std::lock_guard 锁(特征概念树互斥);
        特征存在集合条件比较结果 结果;
        const auto 类型 = 获取特征概念(类型根);
        const auto 路径 = 读取单概念路径(类型根);
        if (!类型 || !路径 || 路径->根 != 类型根
            || 类型->比较规则 != 特征概念比较规则::存在集合身份判等) return 结果;
        const auto 规范域 = 规范化待比较值域(特征概念材料物理类型::U64数组, 目标);
        if (!规范域) return 结果;
        const auto& 域 = std::get<特征概念存在集合值域>(*规范域);
        结果.状态 = 校验存在成员(域.必含存在节点组, 存在成员读取接口_, &值服务);
        if (结果.状态 != 特征概念规则状态::已完成) return 结果;
        std::vector<稳定编码> 成员;
        结果.状态 = 读取存在集合材料(当前, 值服务, 存在成员读取接口_, 成员);
        if (结果.状态 != 特征概念规则状态::已完成) return 结果;
        std::set_difference(域.必含存在节点组.begin(), 域.必含存在节点组.end(),
            成员.begin(), 成员.end(), std::back_inserter(结果.缺少存在节点组));
        结果.缺少任意存在 = 域.至少一个存在 && 成员.empty();
        bool 概念不满足 = false;
        if (!域.含概念成员组.empty() || !域.全部属于概念组.empty()) {
            if (!存在成员读取接口_) { 结果.状态 = 特征概念规则状态::读取接口未装配; return 结果; }
            结果.状态 = 核验概念成员项(域.含概念成员组, 域.全部属于概念组, 成员,
                [&](稳定编码 m, 稳定编码 C) { return 存在成员读取接口_->判定存在集合成员概念(m, C); },
                结果.缺少概念成员组, 结果.不属于概念组, 结果.未知概念组, 概念不满足);
            if (结果.状态 != 特征概念规则状态::已完成) return 结果;
        }
        结果.满足 = 结果.缺少存在节点组.empty() && !结果.缺少任意存在 && !概念不满足 ? 1 : 0;
        if (结果.满足 && !结果.未知概念组.empty()) { 结果.满足 = 0; 结果.状态 = 特征概念规则状态::成员归属未知; }
        return 结果;
    } catch (...) {
        特征存在集合条件比较结果 结果;
        结果.状态 = 特征概念规则状态::资源失败;
        return 结果;
    }
}

特征任务集合条件比较结果 概念_特征类::比较任务集合值域(
    const 特征概念准确值& 当前值,
    const 特征概念任务集合值域& 目标,
    const 新_特征值类& 特征值服务) const noexcept {
    try {
        std::lock_guard 锁(特征概念树互斥);
        const auto 失败 = [](特征概念规则状态 状态) {
            特征任务集合条件比较结果 结果;
            结果.状态 = 状态;
            return 结果;
        };
        const auto 规范域 = 规范化待比较值域(
            特征概念材料物理类型::U64数组, 特征概念值域{目标});
        if (!规范域) return 失败(特征概念规则状态::入口拒绝);
        const auto& 规范目标 = std::get<特征概念任务集合值域>(*规范域);
        任务需求身份组 目标身份;
        const auto 校验 = 校验集合目标身份(规范目标, 任务成员读取接口_, 目标身份);
        if (校验 != 特征概念规则状态::已完成) return 失败(校验);
        const auto* 材料节点 = std::get_if<稳定编码>(&当前值);
        if (!材料节点) return 失败(特征概念规则状态::材料类型不相容);
        const auto 材料 = 特征值服务.获取特征值(*材料节点);
        if (!材料) return 失败(特征概念规则状态::值不存在);
        const auto* 数组 = std::get_if<std::vector<std::uint64_t>>(&材料->材料);
        if (材料->物理类型 != 材料物理类型::U64数组 || !数组) {
            return 失败(特征概念规则状态::材料类型不相容);
        }
        std::vector<稳定编码> 当前任务;
        当前任务.reserve(数组->size());
        for (const auto 值 : *数组) 当前任务.push_back(稳定编码{值});
        std::sort(当前任务.begin(), 当前任务.end());
        当前任务.erase(std::unique(当前任务.begin(), 当前任务.end()), 当前任务.end());
        任务需求身份组 当前身份;
        for (const auto 任务 : 当前任务) {
            const auto 状态 = 读取真实任务身份(任务, 任务成员读取接口_, 当前身份);
            if (状态 != 特征概念规则状态::已完成) return 失败(状态);
        }
        特征任务集合条件比较结果 结果;
        for (const auto 任务 : 规范目标.必含任务节点组) {
            auto& 组 = std::binary_search(当前任务.begin(), 当前任务.end(), 任务)
                ? 结果.命中任务节点组 : 结果.缺少任务节点组;
            组.push_back(任务);
        }
        for (const auto 需求 : 规范目标.必含需求任务组) {
            const auto 命中 = std::find_if(当前身份.begin(), 当前身份.end(),
                [&](const auto& 项) { return 项.second == 需求; });
            if (命中 == 当前身份.end()) 结果.缺少需求节点组.push_back(需求);
            else 结果.命中任务节点组.push_back(命中->first);
        }
        for (const auto 确认 : 规范目标.必含服务要求任务组) {
            const auto 来源 = 任务成员读取接口_->读取服务要求对应需求(确认);
            const auto 状态 = 转换任务成员读取状态(来源.状态);
            if (状态 != 特征概念规则状态::已完成) return 失败(状态);
            if (来源.需求节点 && !有效(*来源.需求节点))
                return 失败(特征概念规则状态::内部不一致);
            const auto 命中 = std::find_if(当前身份.begin(), 当前身份.end(),
                [&](const auto& 项) { return 来源.需求节点 == 项.second; });
            if (命中 == 当前身份.end()) 结果.缺少服务要求节点组.push_back(确认);
            else 结果.命中任务节点组.push_back(命中->first);
        }
        结果.缺少任意任务 = 规范目标.至少一个任务 && 当前任务.empty();
        if (规范目标.至少一个任务 && !当前任务.empty()) {
            结果.命中任务节点组.push_back(当前任务.front());
        }
        std::sort(结果.命中任务节点组.begin(), 结果.命中任务节点组.end());
        结果.命中任务节点组.erase(std::unique(结果.命中任务节点组.begin(),
            结果.命中任务节点组.end()), 结果.命中任务节点组.end());
        bool 概念不满足 = false;
        if (!规范目标.含概念成员组.empty() || !规范目标.全部属于概念组.empty()) {
            const auto s = 核验概念成员项(规范目标.含概念成员组, 规范目标.全部属于概念组, 当前任务,
                [&](稳定编码 m, 稳定编码 C) { return 任务成员读取接口_->判定任务集合成员概念(m, C); },
                结果.缺少概念成员组, 结果.不属于概念组, 结果.未知概念组, 概念不满足);
            if (s != 特征概念规则状态::已完成) return 失败(s);
        }
        结果.比较值 = 结果.缺少任务节点组.empty() && 结果.缺少需求节点组.empty()
            && 结果.缺少服务要求节点组.empty() && !结果.缺少任意任务 && !概念不满足 ? 1 : 0;
        结果.状态 = 特征概念规则状态::已完成;
        if (*结果.比较值 == 1 && !结果.未知概念组.empty()) {
            结果.比较值.reset(); 结果.状态 = 特征概念规则状态::成员归属未知;
        }
        return 结果;
    } catch (...) {
        特征任务集合条件比较结果 结果;
        结果.状态 = 特征概念规则状态::资源失败;
        return 结果;
    }
}

bool 概念_特征类::初始化(const 新_特征值类& 特征值服务) noexcept {
    try {
        std::lock_guard 锁(特征概念树互斥);
        if (基础持久运行包::读取已绑定会话(全局基础数据集))
            return 恢复概念持有者 == this && 特征值读取服务_ == &特征值服务 && 结构仍存在();
        if (特征值读取服务_ && 特征值读取服务_ != &特征值服务) return false;
        if (结构已初始化() && !结构仍存在()) return false;
        if (有效(特征概念树) && !节点仍存在(特征概念树)) return false;
        if (!有效(特征概念树)) {
            特征概念树 = 全局基础数据集.新建节点();
            if (!有效(特征概念树)) return false;
        }

        auto 建立 = [](稳定编码& 节点) {
            if (有效(节点)) return 节点仍存在(节点);
            节点 = 新建结构节点();
            return 有效(节点);
        };
        if (!(建立(节点类型字段)
            && 建立(特征概念节点类型)
            && 建立(特征类别根节点类型) && 建立(特征类别根登记字段)
            && 建立(材料类型字段)
            && 建立(I64值域字段)
            && 建立(I64已知成员字段) && 建立(I64已知成员节点类型)
            && 建立(I64已知成员数值字段) && 建立(I64已知成员来源字段)
            && 建立(全材料值域字段)
            && 建立(非I64值域字段)
            && 建立(存在引用值域字段)
            && 建立(任务集合值域字段)
            && 建立(至少一个任务字段)
            && 建立(必含任务字段)
            && 建立(必含需求任务字段)
            && 建立(必含服务要求任务字段)
            && 建立(存在集合值域字段)
            && 建立(至少一个存在字段) && 建立(必含存在字段)
            && 建立(集合含概念成员字段) && 建立(集合全部属于概念字段)
            && 建立(存在集合保护节点类型) && 建立(存在集合保护来源字段)
            && 建立(存在集合成员保护键)
            && 建立(消息集合成员保护键)
            && 建立(概念集合值域字段) && 建立(至少一个概念字段) && 建立(必含概念字段)
            && 建立(概念集合保护节点类型) && 建立(概念集合保护来源字段) && 建立(概念集合成员保护键)
            && 建立(需求引用保护键) && 建立(需求域引用保护键)
            && 建立(需求集合值域字段)
            && 建立(至少一个需求字段)
            && 建立(必含需求字段)
            && 建立(结构化分量字段)
            && 建立(结构化分量节点类型)
            && 建立(分量顺序字段)
            && 建立(分量角色字段)
            && 建立(分量材料类型字段)
            && 建立(分量I64值域字段)
            && 建立(分量单位字段)
            && 建立(单位字段)
            && 建立(比较规则字段)
            && 建立(聚合规则字段)
            && 建立(名称关系字段) && 建立(正式I64类型关联字段) && 建立(指代正式类型关联字段)
            && 建立(待完善特征概念节点类型)
            && 建立(待完善特征概念登记字段)
            && 建立(待完善特征概念来源字段)
            && 建立(待完善特征概念词条字段)
            && 建立(待完善特征概念构式字段) && 建立(待完善特征概念原文范围字段) && 建立(待完善I64声明上位字段)
            && 建立(子类型适用存在概念字段)
            && 建立(子类型定义来源字段)
            && 建立(当前引用实例数字段))) {
            return false;
        }

        if (!(建立(信息引用语义字段) && 建立(信息引用内容概念字段) && 建立(先天类型槽记录类型)
            && 建立(先天类型槽字段) && 建立(先天类型槽序号字段) && 建立(先天类型槽根字段)))
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"信息引用类型初始化", L"引用域及先天槽schema建立或读取失败。");

        if (!(建立(先天概念.毫米单位) && 建立(先天概念.摄氏度单位)
            && 建立(三维坐标X角色)
            && 建立(三维坐标Y角色)
            && 建立(三维坐标Z角色)
            && 建立(三维尺寸X跨度角色)
            && 建立(三维尺寸Y跨度角色)
            && 建立(三维尺寸Z跨度角色)
            && 建立(RGB红色角色)
            && 建立(RGB绿色角色)
            && 建立(RGB蓝色角色))) {
            return false;
        }

        if (发表特征概念键组(特征概念自键组) != 基础结构操作状态::已完成) return false;

        const auto 确保根概念 = [&](稳定编码& 节点, const 特征概念定义& 定义) {
            if (有效(节点)) {
                const auto 信息 = 获取特征概念(节点);
                const auto 规范定义 = 规范化定义(定义);
                if (!信息 || !规范定义
                    || !结构定义相同(转为定义(*信息), *规范定义, &特征值服务, 需求成员读取接口_, 存在成员读取接口_)) {
                    return false;
                }
                const auto 上位 = 全局基础数据集.查询目标关系(
                    节点, 基础外部关系类型::父子);
                return 上位.size() == 1 && 上位.front().源节点 == 特征概念树;
            }
            节点 = 建立或取得特征概念(定义, 特征值服务);
            return 有效(节点);
        };

        const auto 定义组 = 构造先天概念根定义(先天概念.毫米单位,
            {三维坐标X角色, 三维坐标Y角色, 三维坐标Z角色,
             三维尺寸X跨度角色, 三维尺寸Y跨度角色, 三维尺寸Z跨度角色,
             RGB红色角色, RGB绿色角色, RGB蓝色角色});
        for (std::size_t i = 0; i < 定义组.size(); ++i) {
            if (!确保根概念(*先天概念自键组[i].节点, 定义组[i])) return false;
        }
        if (发表特征概念键组(先天概念自键组) != 基础结构操作状态::已完成) return false;
        特征值读取服务_ = &特征值服务;
        return true;
    } catch (...) {
        return false;
    }
}

概念_特征类::~概念_特征类() noexcept {
    if (!已安装恢复引用_) return;
    std::lock_guard 锁(特征概念树互斥);
    if (恢复概念持有者 == this) 清空恢复概念引用(特征值读取服务_);
}

特征概念规则状态 概念_特征类::恢复当前权威(const 新_特征值类& 值服务,
    const 基础持久视图& 视图, bool 核同冷建实例) noexcept {
    using S = 特征概念规则状态;
    using B = 基础结构操作状态;
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话 || !值服务.读取快照解码结构()) return S::读取接口未装配;
        if (会话->读取().get() != &视图) return S::前提已变化;
        const auto 候选 = 读取恢复特征概念结构(视图);
        if (候选.状态 == B::资源失败) return S::资源失败;
        if (候选.状态 == B::节点不存在) return S::值不存在;
        if (候选.状态 != B::已完成) return S::内部不一致;

        std::lock_guard 锁(特征概念树互斥);
        if (会话->读取().get() != &视图) return S::前提已变化;
        if (恢复概念持有者) {
            if (恢复概念持有者 != this || 特征值读取服务_ != &值服务 || 先天概念 != 候选.先天)
                return S::内部不一致;
            for (std::size_t i = 0; i < 特征概念自键组.size(); ++i)
                if (*特征概念自键组[i].节点 != 候选.结构键[i]) return S::内部不一致;
            return S::无变化;
        }
        if (核同冷建实例) {
            if (特征值读取服务_ != &值服务 || 先天概念 != 候选.先天) return S::内部不一致;
            for (std::size_t i = 0; i < 特征概念自键组.size(); ++i)
                if (*特征概念自键组[i].节点 != 候选.结构键[i]) return S::内部不一致;
        } else if (特征值读取服务_
            || std::ranges::any_of(特征概念自键组, [](const auto& 项) { return 有效(*项.节点); })
            || std::ranges::any_of(先天概念自键组, [](const auto& 项) { return 有效(*项.节点); })) {
            return S::内部不一致;
        }

        struct 未提交恢复 final {
            const 新_特征值类*& 值;
            bool 需回收;
            bool 已安装 = false;
            ~未提交恢复() { if (需回收 && !已安装) 清空恢复概念引用(值); }
        } 清理{特征值读取服务_, !核同冷建实例};
        if (!核同冷建实例) {
            for (std::size_t i = 0; i < 特征概念自键组.size(); ++i)
                *特征概念自键组[i].节点 = 候选.结构键[i];
            先天概念 = 候选.先天;
            特征值读取服务_ = &值服务;
        }
        const auto 先天 = 获取先天特征概念();
        if (!先天 || *先天 != 候选.先天) return S::内部不一致;
        const auto 定义 = 构造先天概念根定义(先天概念.毫米单位,
            {三维坐标X角色, 三维坐标Y角色, 三维坐标Z角色, 三维尺寸X跨度角色, 三维尺寸Y跨度角色,
                三维尺寸Z跨度角色, RGB红色角色, RGB绿色角色, RGB蓝色角色});
        for (std::size_t i = 0; i < 定义.size(); ++i) {
            const auto 节点 = *先天概念自键组[i].节点;
            const auto 正式 = 读取特征概念定义保护(节点);
            if (正式.前提已变化) return S::前提已变化;
            if (正式.状态 == B::资源失败) return S::资源失败;
            if (正式.状态 != B::已完成 || !正式.信息) return S::内部不一致;
            const auto& 读回 = 正式.信息->定义;
            if (读回.节点 != 节点 || 读回.材料类型 != 定义[i].材料类型 || 读回.值域 != 定义[i].值域
                || 读回.单位 != 定义[i].单位 || 读回.比较规则 != 定义[i].比较规则
                || 读回.聚合规则 != 定义[i].聚合规则) return S::内部不一致;
            const auto 父证据 = std::ranges::find_if(正式.预期节点组, [&](const auto& 项) {
                return 项.结构.节点.编码 == 节点 && std::ranges::any_of(项.入向外部关系组, [&](const auto& 边) {
                    return 边.类型 == 基础外部关系类型::父子 && 边.角色或顺序 == 0
                        && 边.源节点 == 候选.根 && 边.目标节点 == 节点;
                });
            });
            if (父证据 == 正式.预期节点组.end()) return S::内部不一致;
        }
        if (会话->读取().get() != &视图) return S::前提已变化;
        恢复概念持有者 = this;
        已安装恢复引用_ = true;
        清理.已安装 = true;
        return S::已完成;
    } catch (const std::bad_alloc&) {
        return S::资源失败;
    } catch (const std::length_error&) {
        return S::资源失败;
    } catch (...) {
        信息引用定义故障(L"恢复当前特征概念权威发生未预期工程异常。");
    }
}

std::optional<先天特征概念集合> 概念_特征类::获取先天特征概念() const noexcept {
    try {
        std::lock_guard 锁(特征概念树互斥);
        if (!结构仍存在() || !先天概念.完整()
            || !节点仍存在(先天概念.毫米单位) || !节点仍存在(先天概念.摄氏度单位)
            || !是特征概念节点(先天概念.三维空间坐标)
            || !是特征概念节点(先天概念.三维空间尺寸)
            || !是特征概念节点(先天概念.RGB颜色)
            || !是特征概念节点(先天概念.二维轮廓)
            || !是特征概念节点(先天概念.三维体素)
            || !是特征概念节点(先天概念.服务任务集合)
            || !是特征概念节点(先天概念.服务对象需求集合)
            || !是特征概念节点(先天概念.交互对象集合)
            || !是特征概念节点(先天概念.需求)) {
            return std::nullopt;
        }
        return 先天概念;
    } catch (...) {
        return std::nullopt;
    }
}

特征概念编码操作结果 概念_特征类::建立或取得特征概念强类型(
    const 特征概念定义& d, const 新_特征值类& v, std::optional<稳定编码> p) noexcept {
    try {
        const auto n = 建立特征概念内部(d, v, p);
        return 有效(n) ? 特征概念编码操作结果{特征概念规则状态::已完成, n}
            : 特征概念编码操作结果{};
    } catch (const 特征运算技术拒绝& e) { return {e.状态, {}}; }
    catch (const std::bad_alloc&) { return {特征概念规则状态::资源失败, {}}; }
    catch (...) { return {特征概念规则状态::内部不一致, {}}; }
}
稳定编码 概念_特征类::建立或取得特征概念(
    const 特征概念定义& d, const 新_特征值类& v, std::optional<稳定编码> p) noexcept {
    try {
        std::lock_guard 锁(特征概念树互斥);
        if (d.比较规则 == 特征概念比较规则::存在集合身份判等 && !存在域已经保护(d.值域, v))
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"建立特征概念旧入口", L"未保护存在集合必须使用强类型入口。");
        const auto r = 建立或取得特征概念强类型(d, v, p);
        if (r.状态 == 特征概念规则状态::前提已变化)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"建立特征概念旧入口", L"已保护内部路径出现未隔离的技术竞争。");
        return r.概念节点.value_or(稳定编码{});
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"建立特征概念旧入口", L"保护结构读取异常。"); }
}
bool 概念_特征类::是待完善特征概念节点(稳定编码 节点) const noexcept {
    try {
        return 有效(节点) && 有效(待完善特征概念节点类型)
            && 读取唯一节点字段(节点, 节点类型字段) == 待完善特征概念节点类型;
    } catch (...) {
        return false;
    }
}

待完善特征概念结果 概念_特征类::按节点读取待完善特征概念(稳定编码 节点) const noexcept {
    using S = 特征概念规则状态;
    using R = 基础结构操作状态;
    try {
        if (!结构已初始化()) return {S::读取接口未装配};
        if (!有效(节点)) return {S::入口拒绝};
        auto 读取 = 全局基础数据集.查询节点组完整结构({节点});
        if (读取.状态 == R::节点不存在) return {S::值不存在};
        if (读取.状态 == R::资源失败) return {S::资源失败};
        if (读取.状态 != R::已完成 || 读取.节点组.size() != 1
            || 读取.节点组.front().查询节点 != 节点) return {S::内部不一致};
        auto& 快照 = 读取.节点组.front().快照;
        if (!快照) return {S::值不存在};
        const auto& 字段组 = 快照->结构.字段组;
        const auto 标签 = std::find_if(字段组.begin(), 字段组.end(), [](const auto& 字段) {
            return 字段.字段节点 == 节点类型字段;
        });
        const auto* 类型 = 标签 == 字段组.end() ? nullptr : std::get_if<稳定编码>(&标签->内容);
        if (!类型 || (*类型 != 待完善特征概念节点类型 && *类型 != 特征概念节点类型))
            return {S::值不存在};
        if (std::any_of(std::next(标签), 字段组.end(), [](const auto& 字段) {
            return 字段.字段节点 == 节点类型字段;
        })) return {S::内部不一致};

        待完善特征概念信息 信息{节点};
        信息.已完善 = *类型 == 特征概念节点类型;
        稳定编码 构式{};
        const std::vector<std::uint64_t>* 范围 = nullptr;
        for (const auto& 字段 : 字段组) {
            if (字段.字段节点 == 待完善I64声明上位字段) {
                const auto* 上位 = std::get_if<稳定编码>(&字段.内容);
                if (!上位 || !有效(*上位) || *上位 == 节点 || 信息.I64声明上位)
                    return {S::内部不一致};
                信息.I64声明上位 = *上位;
                continue;
            }
            if (字段.字段节点 == 待完善特征概念原文范围字段) {
                if (范围) return {S::内部不一致};
                const auto* 原始 = std::get_if<基础值>(&字段.内容);
                范围 = 原始 ? std::get_if<std::vector<std::uint64_t>>(&原始->材料) : nullptr;
                if (!范围 || 范围->size() != 2 || 范围->front() >= 范围->back()) return {S::内部不一致};
                continue;
            }
            if (字段.字段节点 != 待完善特征概念来源字段
                && 字段.字段节点 != 待完善特征概念词条字段
                && 字段.字段节点 != 待完善特征概念构式字段
                && 字段.字段节点 != 名称关系字段) continue;
            const auto* 引用 = std::get_if<稳定编码>(&字段.内容);
            if (!引用 || !有效(*引用)) return {S::内部不一致};
            if (字段.字段节点 == 名称关系字段) {
                信息.名称关系.push_back(*引用);
                continue;
            }
            auto& 目标 = 字段.字段节点 == 待完善特征概念来源字段 ? 信息.采用来源
                : 字段.字段节点 == 待完善特征概念词条字段 ? 信息.来源词条 : 构式;
            if (有效(目标)) return {S::内部不一致};
            目标 = *引用;
        }
        if (有效(构式) != (范围 != nullptr)) return {S::内部不一致};
        if (范围) 信息.原文用法 = 待完善特征概念原文用法{构式, 范围->front(), 范围->back()};
        if (信息.已完善 && !有效(信息.采用来源) && !有效(信息.来源词条) && !信息.原文用法)
            return {S::值不存在};
        if (!有效(信息.采用来源) || !有效(信息.来源词条)) return {S::内部不一致};
        if (!信息.已完善) {
            const auto& 边组 = 快照->入向外部关系组;
            const auto 是父边 = [](const auto& 边) { return 边.类型 == 基础外部关系类型::父子; };
            const auto 父边 = std::find_if(边组.begin(), 边组.end(), 是父边);
            if (父边 == 边组.end() || 父边->源节点 != 特征概念树 || 父边->目标节点 != 节点
                || std::any_of(std::next(父边), 边组.end(), 是父边)) return {S::内部不一致};
        }
        return {S::已完成, std::move(信息), std::move(快照)};
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (const std::length_error&) {
        return {S::资源失败};
    } catch (...) {
        return {S::内部不一致};
    }
}

namespace {
待完善特征概念结果 读取来源待完善特征概念(const 概念_特征类& 概念, 稳定编码 来源,
    std::optional<稳定编码> 词条, const std::optional<待完善特征概念原文用法>& 原文用法) {
    using S = 特征概念规则状态;
    if (!有效(来源)) return {S::入口拒绝};
    if (!结构已初始化()) return {S::读取接口未装配};
    待完善特征概念结果 结果{S::值不存在};
    for (const auto& 引用 : 全局基础数据集.查询目标字段(来源, 待完善特征概念来源字段)) {
        auto 项 = 概念.按节点读取待完善特征概念(引用.所属节点);
        if (项.状态 == S::值不存在 || (项.信息 && 项.信息->采用来源 != 来源))
            return {S::前提已变化};
        if (!项.信息) return 项;
        if (项.信息->原文用法 != 原文用法 || (词条 && 项.信息->来源词条 != *词条)) continue;
        if (结果.信息) return {S::内部不一致};
        结果 = std::move(项);
    }
    return 结果;
}
} // namespace

待完善特征概念结果 概念_特征类::按来源读取待完善特征概念(稳定编码 来源) const noexcept {
    using S = 特征概念规则状态;
    try {
        return 读取来源待完善特征概念(*this, 来源, {}, {});
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (const std::length_error&) {
        return {S::资源失败};
    } catch (...) {
        return {S::内部不一致};
    }
}

待完善特征概念结果 概念_特征类::建立或取得待完善特征概念(
    稳定编码 来源, 稳定编码 词条, std::optional<待完善特征概念原文用法> 原文用法,
    std::optional<稳定编码> I64声明上位) noexcept {
    using S = 特征概念规则状态;
    using A = 基础节点组追加状态;
    try {
        if (!有效(来源) || !有效(词条)
            || (I64声明上位 && (!有效(*I64声明上位) || 原文用法))
            || (原文用法 && (!有效(原文用法->构式) || 原文用法->起始标量 >= 原文用法->结束标量)))
            return {S::入口拒绝};
        std::lock_guard 锁(特征概念树互斥);
        auto 既有 = 读取来源待完善特征概念(*this, 来源, 原文用法 ? std::optional{词条} : std::nullopt, 原文用法);
        if (既有.信息) {
            if (既有.信息->来源词条 != 词条 || 既有.信息->I64声明上位 != I64声明上位)
                return {S::入口拒绝};
            既有.状态 = S::无变化;
            return 既有;
        }
        if (既有.状态 != S::值不存在) return 既有;

        基础节点组追加请求 请求;
        请求.只读预期.节点组 = {{来源}, {词条}, {特征概念树}, {节点类型字段}, {待完善特征概念节点类型},
            {待完善特征概念来源字段}, {待完善特征概念词条字段}, {待完善特征概念登记字段}};
        请求.窄关系端点组.push_back(特征概念树);
        请求.追加外部关系组.push_back(
            {特征概念树, 基础组内节点引用{0}, 基础外部关系类型::父子, 0});
        请求.新节点组.push_back({{{节点类型字段, 待完善特征概念节点类型},
            {待完善特征概念来源字段, 来源}, {待完善特征概念词条字段, 词条}}});
        if (原文用法) {
            请求.只读预期.节点组.insert(请求.只读预期.节点组.end(),
                {{待完善特征概念构式字段}, {待完善特征概念原文范围字段}, {原文用法->构式}});
            auto& 字段组 = 请求.新节点组.front().字段组;
            字段组.push_back({待完善特征概念构式字段, 原文用法->构式});
            字段组.push_back({待完善特征概念原文范围字段,
                基础值{std::vector<std::uint64_t>{原文用法->起始标量, 原文用法->结束标量}}});
        }
        if (I64声明上位) {
            using R = 基础结构操作状态;
            auto 父 = 读取特征概念定义保护(*I64声明上位);
            if (父.状态 == R::资源失败) return {S::资源失败};
            if (父.前提已变化 || 父.状态 == R::节点不存在 || 父.状态 == R::引用不存在)
                return {S::前提已变化};
            if (父.状态 != R::已完成 || !父.信息) return {S::内部不一致};
            if (父.信息->定义.材料类型 != 特征概念材料物理类型::I64标量
                || !读取唯一节点字段(父.信息->类型根, 正式I64类型关联字段))
                return {S::入口拒绝};
            请求.预期联合节点组 = std::move(父.预期节点组);
            请求.只读预期.节点组.push_back({待完善I64声明上位字段});
            请求.新节点组.front().字段组.push_back({待完善I64声明上位字段, *I64声明上位});
        }
        请求.当前追加字段键组.push_back({特征概念树, 待完善特征概念登记字段});
        请求.追加字段组.push_back({特征概念树, 待完善特征概念登记字段, 基础组内节点引用{0}});
        const auto 发布 = 全局基础数据集.原子追加节点组(请求);
        if (发布.状态 == A::资源失败) return {S::资源失败};
        if (发布.状态 == A::预期不符 || 发布.状态 == A::节点不存在 || 发布.状态 == A::引用不存在)
            return {S::前提已变化};
        if (发布.状态 != A::已完成 || 发布.新节点组.size() != 1) return {S::内部不一致};
        return 按节点读取待完善特征概念(发布.新节点组.front());
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (const std::length_error&) {
        return {S::资源失败};
    } catch (...) {
        return {S::内部不一致};
    }
}

bool 概念_特征类::是限定I64子类型(稳定编码 概念) const noexcept {
    try {
        return 有效(子类型适用存在概念字段)
            && 读取唯一节点字段(概念, 子类型适用存在概念字段).has_value();
    } catch (...) {
        return false;
    }
}

std::optional<稳定编码> 概念_特征类::读取实例所属特征类型(稳定编码 概念) const noexcept {
    try {
        const auto 路径 = 读取单概念路径(概念);
        if (!路径) return std::nullopt;
        if (读取唯一节点字段(路径->根, 正式I64类型关联字段)) {
            for (const auto 当前 : 路径->从自身到根)
                if (是限定I64子类型(当前)) return 当前;
        }
        return 路径->根;
    } catch (...) {
        return std::nullopt;
    }
}

std::optional<适用范围I64子类型信息> 概念_特征类::读取适用范围I64子类型(稳定编码 概念) const noexcept {
    try {
        std::lock_guard 锁(特征概念树互斥);
        const auto 适用 = 读取唯一节点字段(概念, 子类型适用存在概念字段);
        const auto 来源 = 读取唯一节点字段(概念, 子类型定义来源字段);
        if (!适用 || !来源) return std::nullopt;
        const auto 路径 = 读取单概念路径(概念);
        if (!路径 || 路径->从自身到根.size() < 2) return std::nullopt;
        const auto FT = 读取唯一节点字段(路径->根, 正式I64类型关联字段);
        if (!FT) return std::nullopt;
        return 适用范围I64子类型信息{概念, 路径->从自身到根[1], *适用, *来源, *FT, 路径->根};
    } catch (...) {
        return std::nullopt;
    }
}

特征概念编码操作结果 概念_特征类::完善适用范围I64子类型(
    稳定编码 C, 稳定编码 父, 稳定编码 适用, 稳定编码 来源, const 特征概念值域& 值域,
    const 新_特征值类&, const 新_存在类& 存在服务, std::span<const 稳定编码> 候选持有者,
    std::span<const 基础联合节点快照> 已采用成员来源) noexcept {
    using S = 特征概念规则状态;
    using A = 基础节点组追加状态;
    try {
        const bool 开放 = std::holds_alternative<特征概念I64已知值集>(值域);
        if (!有效(C) || !有效(父) || C == 父 || !有效(来源)
            || (开放 && !候选持有者.empty())
            || (!开放 && (!已采用成员来源.empty()
                || !std::holds_alternative<std::vector<特征概念I64闭区间>>(值域))))
            return {S::入口拒绝};
        std::optional<基础联合节点快照> 适用保护;
        if (开放) {
            if (!有效(适用)) return {S::入口拒绝};
            const auto 适用读 = 全局基础数据集.查询节点组完整结构({适用});
            if (适用读.状态 == 基础结构操作状态::资源失败) return {S::资源失败};
            if (适用读.状态 != 基础结构操作状态::已完成 || 适用读.节点组.size() != 1
                || !适用读.节点组.front().快照) return {S::前提已变化};
            适用保护 = *适用读.节点组.front().快照;
        }
        if (!存在服务.是存在概念节点(适用)) return {S::入口拒绝};
        const auto 原 = 按节点读取待完善特征概念(C);
        if (!原.信息 || !原.节点快照) return {原.状态};
        if (原.信息->I64声明上位 && 原.信息->I64声明上位 != 父)
            return {S::入口拒绝};
        const auto 父定义 = 读取特征概念定义保护(父);
        if (父定义.前提已变化) return {S::前提已变化};
        if (父定义.状态 == 基础结构操作状态::资源失败) return {S::资源失败};
        if (!父定义.信息 || 父定义.信息->定义.材料类型 != 特征概念材料物理类型::I64标量)
            return {S::材料类型不相容};
        const auto 整树根 = 父定义.信息->类型根;
        if (!读取唯一节点字段(整树根, 正式I64类型关联字段))
            return {S::入口拒绝};

        const auto 基础定义 = 转为定义(父定义.信息->定义);
        auto 子定义 = 基础定义;
        子定义.值域 = 值域;
        子定义.名称关系.clear();
        const auto 规范子定义 = 规范化定义(子定义);
        if (!规范子定义) return {S::入口拒绝};
        const auto* 已知 = std::get_if<特征概念I64已知值集>(&规范子定义->值域);
        if (已知 ? !I64父域严格包含已知集合(基础定义.值域, *已知)
                 : !是严格子值域(基础定义, *规范子定义))
            return {S::入口拒绝};
        if (原.信息->已完善) {
            std::lock_guard 锁(特征概念树互斥);
            const auto 限定 = 读取适用范围I64子类型(C);
            const auto 当前 = 获取特征概念(C);
            if (!限定 || !当前) return {S::前提已变化};
            if (限定->直接上位 != 父 || 限定->适用存在概念 != 适用 || 限定->定义来源 != 来源)
                return {S::入口拒绝};
            if (当前->值域 != 规范子定义->值域) return {S::入口拒绝};
            if (!已知) return {S::无变化, C};
            auto 保护 = 读取特征概念定义保护(C);
            if (保护.状态 == 基础结构操作状态::资源失败) return {S::资源失败};
            if (保护.前提已变化 || !保护.信息) return {S::前提已变化};
            if (保护.信息->定义.值域 != 规范子定义->值域) return {S::前提已变化};
            基础节点组追加请求 复用;
            复用.预期联合节点组 = std::move(保护.预期节点组);
            const auto 附入 = 附入I64已知成员(复用, C, *已知, 已采用成员来源);
            if (附入 != S::已完成) return {附入};
            const auto 复核 = 复核I64已知保护(复用.预期联合节点组);
            return 复核 == S::已完成 ? 特征概念编码操作结果{S::无变化, C}
                : 特征概念编码操作结果{复核};
        }

        基础节点组追加请求 请求;
        请求.预期联合节点组 = 父定义.预期节点组;
        if (!合并正式定义保护(请求.预期联合节点组, {*原.节点快照}))
            return {S::前提已变化};
        if (已知) {
            if (!合并正式定义保护(请求.预期联合节点组, {*适用保护}))
                return {S::前提已变化};
            const auto 附入 = 附入I64已知成员(请求, C, *已知, 已采用成员来源);
            if (附入 != S::已完成) return {附入};
        }
        std::int64_t 实例数 = 0;
        // 先收集存在所有者的正式归属和成员，持概念锁时只做本次底层发布。
        const auto 实例 = 新_特征类::附入待完善实例补全字段(请求, *原.节点快照,
            规范子定义->单位, 整树根, 适用, 候选持有者, 存在服务, *this, 实例数);
        if (实例 != S::已完成) return {实例};
        std::lock_guard 锁(特征概念树互斥);
        const auto 根 = 信息定义快照(特征概念树);
        if (!根 || !合并正式定义保护(请求.预期联合节点组, {*根}))
            return {S::前提已变化};
        const auto& 旧 = *原.节点快照;
        const auto 类型 = std::find_if(旧.结构.字段组.begin(), 旧.结构.字段组.end(), [](const auto& 字段) {
            return 字段.字段节点 == 节点类型字段;
        });
        const auto 父边 = std::find_if(旧.入向外部关系组.begin(), 旧.入向外部关系组.end(), [](const auto& 边) {
            return 边.类型 == 基础外部关系类型::父子 && 边.源节点 == 特征概念树;
        });
        if (类型 == 旧.结构.字段组.end() || 父边 == 旧.入向外部关系组.end())
            return {S::内部不一致};
        for (const auto n : {节点类型字段, 待完善特征概念节点类型, 特征概念节点类型,
                子类型适用存在概念字段, 子类型定义来源字段, 材料类型字段, 比较规则字段,
                聚合规则字段, I64值域字段, 当前引用实例数字段, 适用, 来源}) {
            if (std::none_of(请求.只读预期.节点组.begin(), 请求.只读预期.节点组.end(),
                [&](const auto& 项) { return 项.编码 == n; })) 请求.只读预期.节点组.push_back({n});
        }
        const auto* 原类型 = std::get_if<稳定编码>(&类型->内容);
        if (!原类型 || *原类型 != 待完善特征概念节点类型)
            return {S::内部不一致};
        const auto 原类型保护 = 信息定义快照(*原类型);
        const auto 新类型保护 = 信息定义快照(特征概念节点类型);
        if (!原类型保护 || !新类型保护 || !合并正式定义保护(
                请求.预期联合节点组, {*原类型保护, *新类型保护}))
            return {S::前提已变化};
        请求.替换字段组.push_back({类型->编码, 特征概念节点类型});
        请求.删除外部关系组.push_back(父边->编码);
        请求.追加外部关系组.push_back({父, C, 基础外部关系类型::父子, 父边->角色或顺序});
        请求.追加字段组.insert(请求.追加字段组.end(), {
            {C, 子类型适用存在概念字段, 适用},
            {C, 子类型定义来源字段, 来源},
            {C, 材料类型字段, 基础值{static_cast<std::int64_t>(规范子定义->材料类型)}},
            {C, 比较规则字段, 基础值{static_cast<std::int64_t>(规范子定义->比较规则)}},
            {C, 聚合规则字段, 基础值{static_cast<std::int64_t>(规范子定义->聚合规则)}},
            {C, 当前引用实例数字段, 基础值{实例数}},
        });
        if (!已知) {
            std::vector<std::int64_t> 区间材料;
            for (const auto& 区间 : std::get<std::vector<特征概念I64闭区间>>(规范子定义->值域)) {
                区间材料.push_back(区间.下界);
                区间材料.push_back(区间.上界);
            }
            请求.追加字段组.push_back({C, I64值域字段, 基础值{基础原始值{std::move(区间材料)}}});
        }
        if (规范子定义->单位) {
            if (std::none_of(请求.只读预期.节点组.begin(), 请求.只读预期.节点组.end(),
                [](const auto& 项) { return 项.编码 == 单位字段; })) 请求.只读预期.节点组.push_back({单位字段});
            请求.追加字段组.push_back({C, 单位字段, *规范子定义->单位});
        }
        const auto 发布 = 全局基础数据集.原子追加节点组(请求);
        if (发布.状态 == A::已完成) return {S::已完成, C};
        if (发布.状态 == A::资源失败) return {S::资源失败};
        if (发布.状态 == A::预期不符 || 发布.状态 == A::节点不存在 || 发布.状态 == A::引用不存在)
            return {S::前提已变化};
        return {S::内部不一致};
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (const std::length_error&) {
        return {S::资源失败};
    } catch (const 特征运算技术拒绝& 异常) {
        return {异常.状态};
    } catch (...) {
        return {S::内部不一致};
    }
}

特征概念编码操作结果 概念_特征类::追加适用范围I64已知值(稳定编码 C,
    const 特征概念I64已知值集& 当前预期, const 特征概念I64已知值集& 增量,
    std::span<const 基础联合节点快照> 已采用成员来源) noexcept {
    using S = 特征概念规则状态;
    using A = 基础节点组追加状态;
    using R = 基础结构操作状态;
    try {
        if (!有效(C)) return {S::入口拒绝};
        auto 预期 = 当前预期;
        auto 新成员 = 增量;
        if (!规范化I64已知成员(预期) || !规范化I64已知成员(新成员)) return {S::入口拒绝};
        std::lock_guard 锁(特征概念树互斥);
        auto 当前 = 读取特征概念定义保护(C);
        if (当前.状态 == R::资源失败) return {S::资源失败};
        if (当前.前提已变化 || 当前.状态 == R::节点不存在 || 当前.状态 == R::引用不存在)
            return {S::前提已变化};
        if (当前.状态 != R::已完成 || !当前.信息) return {S::内部不一致};
        const auto* 已知 = std::get_if<特征概念I64已知值集>(&当前.信息->定义.值域);
        if (!已知) return {S::材料类型不相容};
        if (*已知 != 预期) return {S::前提已变化};

        std::erase_if(新成员.成员组, [&](const auto& 项) {
            return std::ranges::find(已知->成员组, 项) != 已知->成员组.end();
        });
        if (新成员.成员组.empty()) return {S::无变化, C};
        auto 合计 = *已知;
        合计.成员组.insert(合计.成员组.end(), 新成员.成员组.begin(), 新成员.成员组.end());
        if (!规范化I64已知成员(合计)) return {S::入口拒绝};

        const auto 限定 = 读取适用范围I64子类型(C);
        if (!限定) return {S::内部不一致};
        const auto 父 = 读取特征概念定义保护(限定->直接上位);
        if (父.状态 == R::资源失败) return {S::资源失败};
        if (父.前提已变化 || 父.状态 == R::节点不存在 || 父.状态 == R::引用不存在)
            return {S::前提已变化};
        if (父.状态 != R::已完成 || !父.信息) return {S::内部不一致};
        if (父.信息->定义.单位 != 当前.信息->定义.单位
            || !I64父域严格包含已知集合(父.信息->定义.值域, 合计)) return {S::入口拒绝};
        基础节点组追加请求 请求;
        请求.预期联合节点组 = std::move(当前.预期节点组);
        if (!合并正式定义保护(请求.预期联合节点组, 父.预期节点组)) return {S::前提已变化};
        const auto 附入 = 附入I64已知成员(请求, C, 新成员, 已采用成员来源);
        if (附入 != S::已完成) return {附入};
        const auto 发布 = 全局基础数据集.原子追加节点组(请求);
        if (发布.状态 == A::已完成) return {S::已完成, C};
        if (发布.状态 == A::资源失败) return {S::资源失败};
        if (发布.状态 == A::预期不符 || 发布.状态 == A::节点不存在 || 发布.状态 == A::引用不存在)
            return {S::前提已变化};
        return {S::内部不一致};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (...) { return {S::内部不一致}; }
}

I64已知值成员读取结果 概念_特征类::读取适用范围I64已知值成员状态(
    稳定编码 C, std::optional<std::int64_t> 值, std::optional<稳定编码> 单位) const noexcept {
    using S = 特征概念规则状态;
    using R = 基础结构操作状态;
    using M = I64已知值成员状态;
    const auto 核读取 = [](const 特征概念定义保护结果& 读) {
        if (读.状态 == R::资源失败) return S::资源失败;
        if (读.前提已变化 || 读.状态 == R::节点不存在 || 读.状态 == R::引用不存在)
            return S::前提已变化;
        return 读.状态 == R::已完成 && 读.信息 ? S::已完成 : S::内部不一致;
    };
    try {
        if (!有效(C)) return {};
        std::lock_guard 锁(特征概念树互斥);
        auto 当前 = 读取特征概念定义保护(C);
        if (const auto 状态 = 核读取(当前); 状态 != S::已完成) return {状态};
        const auto* 已知 = std::get_if<特征概念I64已知值集>(&当前.信息->定义.值域);
        if (!已知 || ((值 || 单位) && 单位 != 当前.信息->定义.单位)) return {S::材料类型不相容};
        单位 = 当前.信息->定义.单位;
        const auto 限定 = 读取适用范围I64子类型(C);
        if (!限定) return {S::内部不一致};
        const auto 父 = 读取特征概念定义保护(限定->直接上位);
        if (const auto 状态 = 核读取(父); 状态 != S::已完成) return {状态};
        const auto* 区间 = std::get_if<std::vector<特征概念I64闭区间>>(&父.信息->定义.值域);
        if (!区间 || 父.信息->定义.单位 != 单位
            || !I64父域严格包含已知集合(父.信息->定义.值域, *已知)) return {S::内部不一致};
        if (!合并正式定义保护(当前.预期节点组, 父.预期节点组)) return {S::前提已变化};
        if (const auto 状态 = 复核I64已知保护(当前.预期节点组); 状态 != S::已完成) return {状态};
        const auto 定义快照 = std::ranges::find_if(当前.预期节点组,
            [C](const auto& 项) { return 项.结构.节点.编码 == C; });
        if (定义快照 == 当前.预期节点组.end()) return {S::内部不一致};
        std::vector<稳定编码> 版本;
        for (const auto& 字段 : 定义快照->结构.字段组)
            if (字段.字段节点 == I64已知成员字段) 版本.push_back(std::get<稳定编码>(字段.内容));
        std::ranges::sort(版本,{}, &稳定编码::值);
        if (版本.empty() || 版本.size() != 已知->成员组.size()
            || std::ranges::adjacent_find(版本) != 版本.end()) return {S::内部不一致};

        I64已知值成员读取结果 结果{S::已完成, {}, {}, std::move(当前.预期节点组),
            限定->定义来源, 单位, std::move(版本)};
        if (!值) return 结果;
        const auto 命中 = std::ranges::lower_bound(已知->成员组, *值, {}, &特征概念I64已知值成员::值);
        if (命中 != 已知->成员组.end() && 命中->值 == *值) {
            结果.成员状态 = M::已收录;
            结果.依据 = 命中->采用来源;
        } else if (!I64命中区间宽度(*区间, *值)) {
            结果.成员状态 = M::父域明确排除;
            结果.依据 = 限定->直接上位;
        } else {
            结果.成员状态 = M::未覆盖;
        }
        return 结果;
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (...) { return {S::内部不一致}; }
}

特征概念编码操作结果 概念_特征类::修订适用范围I64子类型值域(
    const 适用范围I64值域修订请求& 请求, const 新_特征值类& 值服务) noexcept {
    using S = 特征概念规则状态;
    using R = 基础结构操作状态;
    const auto& 预期 = 请求.预期;
    const auto C = 预期.概念;
    try {
        if (!有效(C) || !有效(预期.直接上位) || !有效(预期.适用存在概念) || !有效(预期.定义来源)
            || !有效(预期.正式特征类型) || !有效(预期.整树根)
            || !有效(请求.新定义来源) || 请求.新定义来源 == C)
            return {S::入口拒绝};
        using 区间组 = std::vector<特征概念I64闭区间>;
        if (!std::holds_alternative<区间组>(请求.预期值域) || !std::holds_alternative<区间组>(请求.新值域))
            return {S::材料类型不相容};

        std::lock_guard 锁(特征概念树互斥);
        const auto 当前 = 读取特征概念定义保护(C);
        if (当前.状态 == R::资源失败) return {S::资源失败};
        if (当前.前提已变化 || 当前.状态 == R::节点不存在 || 当前.状态 == R::引用不存在)
            return {S::前提已变化};
        if (!当前.信息 || 当前.状态 != R::已完成) return {S::内部不一致};
        const auto& 定义 = 当前.信息->定义;
        if (定义.材料类型 != 特征概念材料物理类型::I64标量 || 定义.单位 != 请求.单位)
            return {S::材料类型不相容};
        const auto 限定 = 读取适用范围I64子类型(C);
        if (!限定) return {S::入口拒绝};
        if (限定->直接上位 != 预期.直接上位 || 限定->适用存在概念 != 预期.适用存在概念
            || 限定->正式特征类型 != 预期.正式特征类型 || 限定->整树根 != 预期.整树根)
            return {S::前提已变化};

        const auto 规范 = 规范化待比较值域(定义.材料类型, 请求.新值域);
        if (!规范) return {S::入口拒绝};
        if (限定->定义来源 == 请求.新定义来源)
            return 定义.值域 == *规范 ? 特征概念编码操作结果{S::无变化, C}
                                      : 特征概念编码操作结果{S::入口拒绝};
        if (限定->定义来源 != 预期.定义来源 || 定义.值域 != 请求.预期值域)
            return {S::前提已变化};

        if (更新特征概念值域内部(C, *规范, 值服务, &请求)) return {S::已完成, C};
        return {S::入口拒绝};
    } catch (const 特征运算技术拒绝& 异常) {
        return {异常.状态};
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (const std::length_error&) {
        return {S::资源失败};
    } catch (...) {
        return {S::内部不一致};
    }
}

特征概念编码操作结果 概念_特征类::读取正式I64类型完整域(稳定编码 FT) const noexcept {
    using S = 特征概念规则状态;
    try {
        std::lock_guard 锁(特征概念树互斥);
        if (!有效(正式I64类型关联字段)) return {S::读取接口未装配};
        if (!有效(FT)) return {S::入口拒绝};
        const auto 引用 = 全局基础数据集.查询目标字段(FT, 正式I64类型关联字段);
        if (引用.empty()) return {S::值不存在};
        if (引用.size() != 1) return {S::内部不一致};
        const auto C = 引用.front().所属节点;
        if (读取唯一节点字段(C, 正式I64类型关联字段) != FT)
            return {S::内部不一致};
        return {S::已完成, C};
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (...) {
        return {S::内部不一致};
    }
}

特征概念规则状态 概念_特征类::核关系特征概念身份(const 基础联合节点快照& 快照) const noexcept {
    using S = 特征概念规则状态;
    try {
        std::lock_guard 锁(特征概念树互斥);
        if (!结构已初始化()) return S::读取接口未装配;
        std::optional<稳定编码> 类型;
        for (const auto& 字段 : 快照.结构.字段组) {
            if (字段.字段节点 != 节点类型字段) continue;
            const auto* 引用 = std::get_if<稳定编码>(&字段.内容);
            if (类型 || !引用 || !有效(*引用)) return S::内部不一致;
            类型 = *引用;
        }
        // 待完善概念仍可被真实实例引用；只有正式类型读取要求其已完善。
        return 类型 == 特征概念节点类型 || 类型 == 待完善特征概念节点类型
            ? S::已完成 : S::内部不一致;
    } catch (...) { return S::内部不一致; }
}

正式I64类型路径保护结果 概念_特征类::读取正式I64类型路径保护(
    const 基础持久视图& 视图, std::optional<稳定编码> FC, std::optional<稳定编码> FT) const noexcept {
    using S = 特征概念规则状态;
    using B = 基础结构操作状态;
    try {
        std::lock_guard 锁(特征概念树互斥);
        if (!结构已初始化() || !有效(正式I64类型关联字段)) return {S::读取接口未装配};
        if (FC.has_value() == FT.has_value()) return {S::入口拒绝};
        const auto& 数据 = 视图.结构();
        if (FT) {
            const auto 反向 = 数据.查询目标字段(*FT, 正式I64类型关联字段);
            if (反向.empty()) return {S::读取接口未装配};
            if (反向.size() != 1) return {S::内部不一致};
            FC = 反向.front().所属节点;
        } else if (读取唯一节点字段(*FC, 节点类型字段, 数据) == 待完善特征概念节点类型) {
            return {S::读取接口未装配};
        }
        const auto 路径 = 读取单概念路径(*FC, 数据);
        if (!路径) return {S::内部不一致};
        if (FT && 路径->根 != *FC) return {S::内部不一致};
        for (const auto 节点 : 路径->从自身到根) {
            const auto 适用 = 数据.查询字段(节点, 子类型适用存在概念字段);
            const auto 来源 = 数据.查询字段(节点, 子类型定义来源字段);
            if (适用.empty() && 来源.empty()) continue;
            if (!读取唯一节点字段(节点, 子类型适用存在概念字段, 数据)
                || !读取唯一节点字段(节点, 子类型定义来源字段, 数据)) return {S::内部不一致};
            return {S::规则不支持};
        }
        const auto 根 = 路径->根;
        const auto 材料 = 读取唯一I64字段(根, 材料类型字段, 数据);
        if (!材料) return {S::内部不一致};
        if (*材料 != static_cast<std::int64_t>(特征概念材料物理类型::I64标量)) return {S::规则不支持};
        const auto 引用 = 数据.查询字段(根, 正式I64类型关联字段);
        if (引用.empty()) return {S::读取接口未装配};
        const auto 独立类型 = 读取唯一节点字段(根, 正式I64类型关联字段, 数据);
        if (!独立类型 || !有效(*独立类型) || *独立类型 == 根 || *独立类型 == *FC
            || (FT && *FT != *独立类型)) return {S::内部不一致};
        const auto 反查 = 数据.查询目标字段(*独立类型, 正式I64类型关联字段);
        if (反查.size() != 1 || 反查.front().所属节点 != 根) return {S::内部不一致};

        std::optional<特征概念定义> 域;
        std::vector<基础联合节点快照> 保护;
        if (FT) {
            auto 定义 = 读取特征概念定义保护内部(根, 数据);
            if (定义.状态 == B::资源失败) return {S::资源失败};
            if (定义.状态 != B::已完成 || 定义.前提已变化 || !定义.信息
                || 定义.信息->类型根 != 根 || 定义.预期节点组.empty()) return {S::内部不一致};
            域 = 转为定义(定义.信息->定义);
            域->名称关系.clear(); // 正式关联的 I64 结构比较不使用名称。
            保护 = std::move(定义.预期节点组);
        }
        std::vector<稳定编码> 范围 = 路径->从自身到根;
        for (const auto 节点 : {特征概念树, 正式I64类型关联字段, *独立类型})
            范围.push_back(节点);
        const auto 批 = 数据.查询节点组完整结构(范围);
        if (批.状态 == B::资源失败) return {S::资源失败};
        if (批.状态 != B::已完成 || 批.节点组.size() != 范围.size()) return {S::内部不一致};
        for (const auto& 项 : 批.节点组) {
            if (!项.快照) return {S::内部不一致};
            保护.push_back(*项.快照);
        }
        return {S::已完成, 正式I64类型路径保护信息{*FC, 根, *独立类型, std::move(域)}, std::move(保护)};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::内部不一致}; }
}

特征概念编码操作结果 概念_特征类::关联正式I64特征类型(
    稳定编码 C, 稳定编码 FT, const 新_特征类& 特征服务) noexcept {
    using S = 特征概念规则状态;
    using A = 基础节点组追加状态;
    using R = 基础结构操作状态;
    try {
        const auto 类型 = 特征服务.读取正式I64特征类型(FT);
        if (!类型.信息) return {类型.状态};
        std::lock_guard 锁(特征概念树互斥);
        if (!有效(正式I64类型关联字段)) return {S::读取接口未装配};
        const auto 反向 = 读取正式I64类型完整域(FT);
        if (反向.状态 != S::已完成 && 反向.状态 != S::值不存在) return 反向;
        if (反向.概念节点 && *反向.概念节点 != C) return {S::入口拒绝};

        auto 当前 = 读取特征概念定义保护(C);
        if (当前.前提已变化) return {S::前提已变化};
        if (当前.状态 == R::资源失败) return {S::资源失败};
        if (!当前.信息 || 当前.信息->类型根 != C
            || !结构定义相同(转为定义(当前.信息->定义), 类型.信息->完整域))
            return {S::入口拒绝};
        const auto 既有 = 全局基础数据集.查询字段(C, 正式I64类型关联字段);
        if (!既有.empty()) {
            if (反向.概念节点 == C) return {S::无变化, C};
            return {S::入口拒绝};
        }

        基础节点组追加请求 请求;
        请求.容许新增入向预期组 = std::move(当前.预期节点组);
        请求.只读预期.节点组 = {{FT}, {C}, {正式I64类型关联字段}};
        请求.只读预期.字段集合组.push_back({C, 正式I64类型关联字段, {}, 既有});
        请求.窄写字段键组.push_back({C, 正式I64类型关联字段});
        请求.追加字段组.push_back({C, 正式I64类型关联字段, FT});
        const auto 发表 = 全局基础数据集.原子追加节点组(请求);
        if (发表.状态 == A::已完成) return 读取正式I64类型完整域(FT);
        if (发表.状态 == A::预期不符 || 发表.状态 == A::节点不存在 || 发表.状态 == A::引用不存在)
            return {S::前提已变化};
        if (发表.状态 == A::资源失败) return {S::资源失败};
        return {S::内部不一致};
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (...) {
        return {S::内部不一致};
    }
}

特征概念规则状态 概念_特征类::更新特征概念值域强类型(
    稳定编码 n, const 特征概念值域& d, const 新_特征值类& v) noexcept {
    try { return 更新特征概念值域内部(n, d, v) ? 特征概念规则状态::已完成 : 特征概念规则状态::入口拒绝; }
    catch (const 特征运算技术拒绝& e) { return e.状态; }
    catch (const std::bad_alloc&) { return 特征概念规则状态::资源失败; }
    catch (...) { return 特征概念规则状态::内部不一致; }
}
bool 概念_特征类::更新特征概念值域(
    稳定编码 n, const 特征概念值域& d, const 新_特征值类& v) noexcept {
    try {
        std::lock_guard 锁(特征概念树互斥);
        const auto c = 获取特征概念(n);
        if (c && c->比较规则 == 特征概念比较规则::存在集合身份判等 && !存在域已经保护(d, v))
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"更新特征概念旧入口", L"未保护存在集合必须使用强类型入口。");
        const auto r = 更新特征概念值域强类型(n, d, v);
        if (r == 特征概念规则状态::前提已变化)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"更新特征概念旧入口", L"已保护内部路径出现未隔离的技术竞争。");
        return r == 特征概念规则状态::已完成;
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"更新特征概念旧入口", L"保护结构读取异常。"); }
}
特征概念查询操作结果 概念_特征类::查询特征概念强类型(const 特征概念定义& d) const noexcept {
    try { return {特征概念规则状态::已完成, 查询特征概念内部(d)}; }
    catch (const 特征运算技术拒绝& e) { return {e.状态, {}}; }
    catch (const std::bad_alloc&) { return {特征概念规则状态::资源失败, {}}; }
    catch (...) { return {特征概念规则状态::内部不一致, {}}; }
}
std::vector<稳定编码> 概念_特征类::查询特征概念(const 特征概念定义& d) const noexcept {
    try {
        std::lock_guard 锁(特征概念树互斥);
        if (d.比较规则 == 特征概念比较规则::存在集合身份判等
            && (!特征值读取服务_ || !存在域已经保护(d.值域, *特征值读取服务_)))
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"查询特征概念旧入口", L"未保护输入必须使用强类型查询。");
        const auto r = 查询特征概念强类型(d);
        if (r.状态 != 特征概念规则状态::已完成)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"查询特征概念旧入口", L"未完成查询不能折成无匹配。");
        return r.概念节点组;
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"查询特征概念旧入口", L"保护结构读取异常。"); }
}

稳定编码 概念_特征类::建立特征概念内部(
    const 特征概念定义& 定义,
    const 新_特征值类& 特征值服务,
    std::optional<稳定编码> 上位概念) {
    try {
        std::lock_guard 锁(特征概念树互斥);
        if (!结构仍存在()) return {};
        auto 规范定义 = 规范化定义(定义);
        if (!规范定义 || std::holds_alternative<特征概念I64已知值集>(规范定义->值域)) return {};
        准备概念集合域(*规范定义,特征值服务);
        if (规范定义->材料类型 == 特征概念材料物理类型::信息节点引用)
            throw 特征运算技术拒绝{特征概念规则状态::读取接口未装配};
        std::vector<基础联合节点快照> 需求域身份保护;
        if (规范定义->材料类型 == 特征概念材料物理类型::需求节点引用) {
            if (const auto* 域 = std::get_if<std::vector<稳定编码>>(&规范定义->值域))
                要求运算完成(校验需求引用组(*域, 需求成员读取接口_, &需求域身份保护));
        }
        if (规范定义->比较规则 == 特征概念比较规则::消息集合身份判等) {
            if (!消息成员读取器) throw 特征运算技术拒绝{特征概念规则状态::读取接口未装配};
            if (const auto* 材料组 = std::get_if<std::vector<稳定编码>>(&规范定义->值域))
                for (const auto n : *材料组) {
                    std::vector<稳定编码> 成员;
                    要求运算完成(读取消息集合材料(n, 特征值服务, 成员));
                }
        }
        if (const auto* 域 = std::get_if<特征概念存在集合值域>(&规范定义->值域))
            要求运算完成(校验存在成员(域->必含存在节点组, 存在成员读取接口_, &特征值服务));
        if (!集合概念项可建立(规范定义->值域, 存在成员读取接口_, 需求成员读取接口_, 任务成员读取接口_))
            return {};
        if (const auto* 域 = std::get_if<特征概念需求集合值域>(&规范定义->值域)) {
            if (校验需求成员(域->必含需求节点组, 需求成员读取接口_)
                != 特征概念规则状态::已完成) return {};
        }
        if (const auto* 集合域 = std::get_if<特征概念任务集合值域>(&规范定义->值域)) {
            任务需求身份组 身份;
            if (校验集合目标身份(*集合域, 任务成员读取接口_, 身份)
                != 特征概念规则状态::已完成) return {};
        }
        if (const auto* 引用域 =
            std::get_if<特征概念存在引用值域>(&规范定义->值域)) {
            if (!存在引用读取接口_
                || !存在引用读取接口_->是存在概念节点(
                    引用域->存在概念节点)) {
                return {};
            }
        }

        const auto 父节点 = 上位概念.value_or(特征概念树);
        if (父节点 != 特征概念树 && !是特征概念节点(父节点)) return {};
        if (父节点 == 特征概念树 && !节点仍存在(父节点)) return {};
        if (规范定义->单位 && !节点仍存在(*规范定义->单位)) return {};
        for (const auto 名称 : 规范定义->名称关系) {
            if (!节点仍存在(名称)) return {};
        }

        if (const auto* 值节点组 = std::get_if<std::vector<稳定编码>>(&规范定义->值域);
            值节点组 && 规范定义->材料类型 != 特征概念材料物理类型::需求节点引用) {
            if (规范定义->比较规则 == 特征概念比较规则::存在集合身份判等)
                for (const auto v : *值节点组)
                    要求运算完成(确保存在材料保护内部(v, 特征值服务, 存在成员读取接口_));
            if (规范定义->比较规则 == 特征概念比较规则::需求集合身份判等) {
                for (const auto 材料 : *值节点组) {
                    std::vector<稳定编码> 成员;
                    if (读取需求集合材料(材料, 特征值服务, 需求成员读取接口_, 成员)
                        != 特征概念规则状态::已完成) return {};
                }
            }
            const auto 期望类型 = 转换特征值材料类型(规范定义->材料类型);
            if (!期望类型) return {};
            for (const auto 值节点 : *值节点组) {
                const auto 值信息 = 特征值服务.获取特征值(值节点);
                if (!值信息 || 值信息->物理类型 != *期望类型) return {};
            }
        }
        if (const auto* 结构化 =
            std::get_if<特征概念结构化I64值域>(&规范定义->值域)) {
            for (const auto& 分量 : 结构化->分量) {
                if (!节点仍存在(分量.角色)
                    || (分量.单位 && !节点仍存在(*分量.单位))) {
                    return {};
                }
            }
        }

        std::vector<基础联合节点快照> 开放单点保护;
        if (父节点 != 特征概念树) {
            const auto 父信息 = 获取特征概念(父节点);
            if (!父信息) return {};
            const auto 父定义 = 规范化定义(转为定义(*父信息));
            if (父定义 && (规范定义->比较规则 == 特征概念比较规则::需求集合身份判等
                    || 规范定义->比较规则 == 特征概念比较规则::需求身份精确
                    || 规范定义->比较规则 == 特征概念比较规则::概念集合身份判等
                    || 规范定义->比较规则 == 特征概念比较规则::存在集合身份判等)
                && 结构定义相同(*父定义, *规范定义, &特征值服务, 需求成员读取接口_, 存在成员读取接口_))
                return 父节点;
            bool 是合法子域 = 父定义
                && (是严格子值域(*父定义, *规范定义, this, &特征值服务, 需求成员读取接口_, 存在成员读取接口_)
                    || 有限材料节点受定义包含(
                        *父定义, *规范定义, 特征值服务));
            if (父定义 && std::holds_alternative<特征概念I64已知值集>(父定义->值域)) {
                const auto* 子域 = std::get_if<std::vector<特征概念I64闭区间>>(&规范定义->值域);
                if (!子域 || 子域->size() != 1 || 子域->front().下界 != 子域->front().上界
                    || 父定义->材料类型 != 规范定义->材料类型 || 父定义->单位 != 规范定义->单位
                    || 父定义->比较规则 != 规范定义->比较规则 || 父定义->聚合规则 != 规范定义->聚合规则)
                    return {};
                auto 成员 = 读取适用范围I64已知值成员状态(父节点, 子域->front().下界, 规范定义->单位);
                要求运算完成(成员.状态);
                if (成员.成员状态 != I64已知值成员状态::已收录 || !成员.依据) return {};
                开放单点保护 = std::move(成员.保护组);
                是合法子域 = true;
            }
            if (父定义
                && 父定义->材料类型 == 特征概念材料物理类型::存在节点引用
                && 规范定义->材料类型 == 特征概念材料物理类型::存在节点引用) {
                const auto* 父域 =
                    std::get_if<特征概念存在引用值域>(&父定义->值域);
                const auto* 子域 =
                    std::get_if<特征概念存在引用值域>(&规范定义->值域);
                是合法子域 = 存在引用读取接口_ && 父域 && 子域
                    && 父域->存在概念节点 != 子域->存在概念节点
                    && 存在引用读取接口_->存在概念包含(
                        父域->存在概念节点, 子域->存在概念节点);
            }
            if (!是合法子域) {
                return {};
            }
        }

        // 根链节点自身就是不同特征类型的身份。即使物理材料、单位和值域
        // 完全相同，也不能把X/Y/Z坐标等不同根链类型合并成同一节点。
        if (父节点 != 特征概念树) {
            std::vector<稳定编码> 同定义节点;
            const auto* 所求I64域 = std::get_if<std::vector<特征概念I64闭区间>>(
                &规范定义->值域);
            if (规范定义->材料类型 == 特征概念材料物理类型::I64标量 && 所求I64域) {
                const auto 路径 = 读取单概念路径(父节点);
                if (!路径) throw 特征运算技术拒绝{特征概念规则状态::内部不一致};

                // 类型根内的完整值域决定身份，直接上位只决定新节点的落点。
                const auto 查重根 = 读取实例所属特征类型(父节点).value_or(路径->根);
                std::vector<std::pair<稳定编码, 稳定编码>> 待查{{查重根, 特征概念树}};
                std::set<稳定编码> 已查;
                稳定编码 同定义上位{};
                while (!待查.empty()) {
                    const auto [节点, 直接上位] = 待查.back();
                    待查.pop_back();
                    if (!已查.insert(节点).second)
                        throw 特征运算技术拒绝{特征概念规则状态::内部不一致};
                    const auto 信息 = 获取特征概念(节点);
                    const auto* 候选域 = 信息
                        ? std::get_if<std::vector<特征概念I64闭区间>>(&信息->值域)
                        : nullptr;
                    if (!开放单点保护.empty() && 节点 == 父节点 && 信息
                        && std::holds_alternative<特征概念I64已知值集>(信息->值域)) {
                        for (const auto& 关系 : 全局基础数据集.查询源关系(节点, 基础外部关系类型::父子))
                            if (!是限定I64子类型(关系.目标节点)) 待查.emplace_back(关系.目标节点, 节点);
                        continue;
                    }
                    if (!候选域 || 信息->材料类型 != 规范定义->材料类型
                        || 信息->单位 != 规范定义->单位)
                        throw 特征运算技术拒绝{特征概念规则状态::内部不一致};
                    if (!I64值域包含(*候选域, *所求I64域)) continue;
                    if (*候选域 == *所求I64域) {
                        if (!同定义节点.empty() || 信息->比较规则 != 规范定义->比较规则
                            || 信息->聚合规则 != 规范定义->聚合规则)
                            throw 特征运算技术拒绝{特征概念规则状态::内部不一致};
                        同定义节点.push_back(节点);
                        同定义上位 = 直接上位;
                    }
                    for (const auto& 关系 :
                        全局基础数据集.查询源关系(节点, 基础外部关系类型::父子)) {
                        if (!是限定I64子类型(关系.目标节点))
                            待查.emplace_back(关系.目标节点, 节点);
                    }
                }
                if (!同定义节点.empty() && 父节点 != 查重根 && 同定义上位 != 父节点)
                    return {};
            } else {
                for (const auto& 关系 : 全局基础数据集.查询源关系(
                    父节点, 基础外部关系类型::父子)) {
                    const auto 子信息 = 获取特征概念(关系.目标节点);
                    if (!子信息) continue;
                    const auto 子定义 = 规范化定义(转为定义(*子信息));
                    if (子定义 && 结构定义相同(*子定义, *规范定义,
                            &特征值服务, 需求成员读取接口_, 存在成员读取接口_)) {
                        同定义节点.push_back(关系.目标节点);
                    }
                }
                std::sort(同定义节点.begin(), 同定义节点.end());
                同定义节点.erase(std::unique(同定义节点.begin(), 同定义节点.end()), 同定义节点.end());
            }
            if (同定义节点.size() > 1) return {};
            if (同定义节点.size() == 1) {
                const auto 节点 = 同定义节点.front();
                const auto 已有信息 = 获取特征概念(节点);
                if (!已有信息) return {};
                std::vector<稳定编码> 本次新增名称字段;
                for (const auto 名称 : 规范定义->名称关系) {
                    if (std::find(已有信息->名称关系.begin(),
                        已有信息->名称关系.end(), 名称)
                        != 已有信息->名称关系.end()) {
                        continue;
                    }
                    const auto 字段关系 = 全局基础数据集.添加字段节点(
                        节点, 名称关系字段, 名称);
                    if (!有效(字段关系)) {
                        for (auto 位置 = 本次新增名称字段.rbegin();
                            位置 != 本次新增名称字段.rend(); ++位置) {
                            全局基础数据集.删除字段(*位置);
                        }
                        return {};
                    }
                    本次新增名称字段.push_back(字段关系);
                }
                return 节点;
            }
        }

        if (规范定义->材料类型 == 特征概念材料物理类型::需求节点引用) {
            基础节点组追加请求 请求;
            基础组内新节点 定义节点;
            定义节点.字段组 = {
                {节点类型字段, 特征概念节点类型},
                {材料类型字段, 基础值{static_cast<std::int64_t>(规范定义->材料类型)}},
                {比较规则字段, 基础值{static_cast<std::int64_t>(规范定义->比较规则)}},
                {聚合规则字段, 基础值{static_cast<std::int64_t>(规范定义->聚合规则)}},
                {当前引用实例数字段, 基础值{std::int64_t{0}}}};
            if (std::holds_alternative<特征概念全材料值域>(规范定义->值域))
                定义节点.字段组.push_back({全材料值域字段, 基础值{std::int64_t{1}}});
            else for (const auto 需求 : std::get<std::vector<稳定编码>>(规范定义->值域)) {
                定义节点.字段组.push_back({非I64值域字段, 需求});
                定义节点.字段组.push_back({需求域引用保护键, 需求});
            }
            for (const auto 名称 : 规范定义->名称关系) 定义节点.字段组.push_back({名称关系字段, 名称});
            请求.新节点组.push_back(std::move(定义节点));
            请求.追加外部关系组.push_back({父节点, 基础组内节点引用{0}, 基础外部关系类型::父子, 0});
            const auto 父快照 = 全局基础数据集.查询节点组完整结构({父节点, 需求域引用保护键});
            if (父快照.状态 == 基础结构操作状态::资源失败)
                throw 特征运算技术拒绝{特征概念规则状态::资源失败};
            if (父快照.状态 != 基础结构操作状态::已完成 || 父快照.节点组.size() != 2)
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求引用概念发布", L"父结构批量读取失败。");
            for (const auto& 项 : 父快照.节点组) {
                if (!项.快照) throw 特征运算技术拒绝{特征概念规则状态::前提已变化};
                请求.预期联合节点组.push_back(*项.快照);
            }
            请求.预期联合节点组.insert(请求.预期联合节点组.end(), 需求域身份保护.begin(), 需求域身份保护.end());
            const auto 发布 = 全局基础数据集.原子追加节点组(请求);
            if (发布.状态 == 基础节点组追加状态::预期不符)
                throw 特征运算技术拒绝{特征概念规则状态::前提已变化};
            if (发布.状态 == 基础节点组追加状态::资源失败)
                throw 特征运算技术拒绝{特征概念规则状态::资源失败};
            if (发布.状态 == 基础节点组追加状态::节点不存在 || 发布.状态 == 基础节点组追加状态::引用不存在)
                throw 特征运算技术拒绝{特征概念规则状态::前提已变化};
            if (发布.状态 != 基础节点组追加状态::已完成 || 发布.新节点组.size() != 1)
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求引用概念发布", L"合法组合发布被拒绝或返回结构损坏。");
            const auto 读回 = 获取特征概念(发布.新节点组.front());
            if (!读回 || 转为定义(*读回) != *规范定义)
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求引用概念发布", L"发布后定义或保护读回不一致。");
            return 发布.新节点组.front();
        }
        if (规范定义->比较规则 == 特征概念比较规则::概念集合身份判等) {
            基础节点组追加请求 q;
            基础组内新节点 d{编码概念集合域(规范定义->值域)};
            d.字段组.push_back({节点类型字段,特征概念节点类型});
            d.字段组.push_back({材料类型字段,基础值{static_cast<std::int64_t>(规范定义->材料类型)}});
            d.字段组.push_back({比较规则字段,基础值{static_cast<std::int64_t>(规范定义->比较规则)}});
            d.字段组.push_back({聚合规则字段,基础值{static_cast<std::int64_t>(规范定义->聚合规则)}});
            d.字段组.push_back({当前引用实例数字段,基础值{std::int64_t{0}}});
            for(const auto n:规范定义->名称关系)d.字段组.push_back({名称关系字段,n});
            q.新节点组.push_back(std::move(d));
            q.追加外部关系组.push_back({父节点,基础组内节点引用{0},基础外部关系类型::父子,0});
            // L1追加组织边要求本次既有端点材料；成员引用无需旧快照。
            const auto parent = 全局基础数据集.查询节点组完整结构({父节点});
            if (parent.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
            if (parent.状态 != 基础结构操作状态::已完成
                || parent.节点组.empty() || !parent.节点组.front().快照)
                throw 特征运算技术拒绝{特征概念规则状态::前提已变化};
            q.预期联合节点组.push_back(*parent.节点组.front().快照);
            const auto r=全局基础数据集.原子追加节点组(q);
            概念集合发布状态(r.状态);
            return r.新节点组.front();
        }
        if (规范定义->比较规则 == 特征概念比较规则::存在集合身份判等) {
            基础节点组追加请求 q;
            基础组内新节点 d{编码存在集合域(规范定义->值域)};
            d.字段组.push_back({节点类型字段, 特征概念节点类型});
            d.字段组.push_back({材料类型字段, 基础值{static_cast<std::int64_t>(规范定义->材料类型)}});
            d.字段组.push_back({比较规则字段, 基础值{static_cast<std::int64_t>(规范定义->比较规则)}});
            d.字段组.push_back({聚合规则字段, 基础值{static_cast<std::int64_t>(规范定义->聚合规则)}});
            d.字段组.push_back({当前引用实例数字段, 基础值{std::int64_t{0}}});
            for (const auto n : 规范定义->名称关系) d.字段组.push_back({名称关系字段, n});
            q.新节点组.push_back(std::move(d));
            q.追加外部关系组.push_back({父节点, 基础组内节点引用{0}, 基础外部关系类型::父子, 0});
            const auto parent = 全局基础数据集.查询节点组完整结构({父节点});
            if (parent.状态 != 基础结构操作状态::已完成 || parent.节点组.size() != 1 || !parent.节点组[0].快照)
                return {};
            q.预期联合节点组.push_back(*parent.节点组[0].快照);
            if (const auto* c = std::get_if<特征概念存在集合值域>(&规范定义->值域)) {
                if (!存在成员读取接口_) throw 特征运算技术拒绝{特征概念规则状态::读取接口未装配};
                要求运算完成(追加存在集合保护写集(q, 基础组内节点引用{0},
                    c->必含存在节点组, *存在成员读取接口_, 特征值服务));
            }
            const auto r = 全局基础数据集.原子追加节点组(q);
            if (r.状态 == 基础节点组追加状态::预期不符) throw 特征运算技术拒绝{特征概念规则状态::前提已变化};
            if (r.状态 != 基础节点组追加状态::已完成 || r.新节点组.empty()) return {};
            const auto n = r.新节点组.front();
            const auto read = 获取特征概念(n);
            if (!read || 转为定义(*read) != *规范定义)
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"存在集合概念发布", L"原子发布后完整定义读回不一致。");
            return n;
        }
        if (!开放单点保护.empty()) {
            const auto 单点 = std::get<std::vector<特征概念I64闭区间>>(规范定义->值域).front().下界;
            基础组内新节点 内容{{
                {节点类型字段, 特征概念节点类型},
                {材料类型字段, 基础值{static_cast<std::int64_t>(规范定义->材料类型)}},
                {比较规则字段, 基础值{static_cast<std::int64_t>(规范定义->比较规则)}},
                {聚合规则字段, 基础值{static_cast<std::int64_t>(规范定义->聚合规则)}},
                {当前引用实例数字段, 基础值{std::int64_t{0}}},
                {I64值域字段, 基础值{std::vector<std::int64_t>{单点, 单点}}}}};
            if (规范定义->单位) 内容.字段组.push_back({单位字段, *规范定义->单位});
            for (const auto 名称 : 规范定义->名称关系) 内容.字段组.push_back({名称关系字段, 名称});
            基础节点组追加请求 请求;
            请求.预期联合节点组 = std::move(开放单点保护);
            请求.新节点组.push_back(std::move(内容));
            请求.追加外部关系组.push_back({父节点, 基础组内节点引用{0}, 基础外部关系类型::父子, 0});
            const auto 发表 = 全局基础数据集.原子追加节点组(请求);
            概念集合发布状态(发表.状态);
            return 发表.新节点组.front();
        }
        const auto 节点 = 全局基础数据集.新建节点();
        if (!有效(节点)) return {};
        std::vector<稳定编码> 已写字段;
        struct 已建分量节点 final {
            稳定编码 节点;
            std::vector<稳定编码> 字段;
        };
        std::vector<已建分量节点> 已建分量;
        const auto 清理本次节点 = [&]() noexcept {
            回滚字段和节点(节点, 已写字段);
            for (auto 分量位置 = 已建分量.rbegin();
                分量位置 != 已建分量.rend(); ++分量位置) {
                回滚字段和节点(分量位置->节点, 分量位置->字段);
            }
        };
        auto 写节点字段 = [&](稳定编码 字段, 稳定编码 目标) {
            const auto 关系 = 全局基础数据集.添加字段节点(节点, 字段, 目标);
            if (有效(关系)) 已写字段.push_back(关系);
            return 有效(关系);
        };
        auto 写I64字段 = [&](稳定编码 字段, std::int64_t 值) {
            const auto 关系 = 全局基础数据集.添加字段值(
                节点, 字段, 基础值{基础原始值{值}});
            if (有效(关系)) 已写字段.push_back(关系);
            return 有效(关系);
        };

        bool 完成 = 写节点字段(节点类型字段, 特征概念节点类型)
            && 写I64字段(材料类型字段, static_cast<std::int64_t>(规范定义->材料类型));

        if (完成) {
            if (const auto* 区间组 =
                std::get_if<std::vector<特征概念I64闭区间>>(&规范定义->值域)) {
                std::vector<std::int64_t> 展平值域;
                展平值域.reserve(区间组->size() * 2);
                for (const auto& 区间 : *区间组) {
                    展平值域.push_back(区间.下界);
                    展平值域.push_back(区间.上界);
                }
                const auto 关系 = 全局基础数据集.添加字段值(
                    节点, I64值域字段, 基础值{基础原始值{std::move(展平值域)}});
                if (有效(关系)) 已写字段.push_back(关系);
                完成 = 有效(关系);
            } else if (std::holds_alternative<特征概念全材料值域>(规范定义->值域)) {
                const auto 关系 = 全局基础数据集.添加字段值(
                    节点, 全材料值域字段, 基础值{基础原始值{std::int64_t{1}}});
                if (有效(关系)) 已写字段.push_back(关系);
                完成 = 有效(关系);
            } else if (const auto* 值节点组 =
                std::get_if<std::vector<稳定编码>>(&规范定义->值域)) {
                for (const auto 值节点 : *值节点组) {
                    if (!写节点字段(非I64值域字段, 值节点)) {
                        完成 = false;
                        break;
                    }
                }
            } else if (const auto* 引用域 =
                std::get_if<特征概念存在引用值域>(&规范定义->值域)) {
                完成 = 写节点字段(
                    存在引用值域字段, 引用域->存在概念节点);
            } else if (const auto* 需求域 =
                std::get_if<特征概念需求集合值域>(&规范定义->值域)) {
                完成 = 写I64字段(需求集合值域字段, 1)
                    && 写I64字段(至少一个需求字段, 需求域->至少一个需求 ? 1 : 0);
                for (const auto 需求 : 需求域->必含需求节点组) {
                    if (完成) 完成 = 写节点字段(必含需求字段, 需求);
                }
                for (const auto C : 需求域->含概念成员组) if (完成) 完成 = 写节点字段(集合含概念成员字段, C);
                for (const auto C : 需求域->全部属于概念组) if (完成) 完成 = 写节点字段(集合全部属于概念字段, C);
            } else if (const auto* 集合域 =
                std::get_if<特征概念任务集合值域>(&规范定义->值域)) {
                完成 = 写I64字段(任务集合值域字段, 1)
                    && 写I64字段(至少一个任务字段, 集合域->至少一个任务 ? 1 : 0);
                for (const auto 任务 : 集合域->必含任务节点组) {
                    if (完成) 完成 = 写节点字段(必含任务字段, 任务);
                }
                for (const auto 需求 : 集合域->必含需求任务组) {
                    if (完成) 完成 = 写节点字段(必含需求任务字段, 需求);
                }
                for (const auto 确认 : 集合域->必含服务要求任务组) {
                    if (完成) 完成 = 写节点字段(必含服务要求任务字段, 确认);
                }
                for (const auto C : 集合域->含概念成员组) if (完成) 完成 = 写节点字段(集合含概念成员字段, C);
                for (const auto C : 集合域->全部属于概念组) if (完成) 完成 = 写节点字段(集合全部属于概念字段, C);
            } else {
                const auto& 结构化 =
                    std::get<特征概念结构化I64值域>(规范定义->值域);
                for (std::size_t 顺序 = 0; 顺序 < 结构化.分量.size(); ++顺序) {
                    const auto& 分量定义 = 结构化.分量[顺序];
                    已建分量.push_back({全局基础数据集.新建节点(), {}});
                    auto& 分量 = 已建分量.back();
                    if (!有效(分量.节点)) {
                        已建分量.pop_back();
                        完成 = false;
                        break;
                    }
                    const auto 写分量节点字段 = [&](稳定编码 字段, 稳定编码 目标) {
                        const auto 关系 = 全局基础数据集.添加字段节点(
                            分量.节点, 字段, 目标);
                        if (有效(关系)) 分量.字段.push_back(关系);
                        return 有效(关系);
                    };
                    const auto 写分量I64字段 = [&](稳定编码 字段, std::int64_t 值) {
                        const auto 关系 = 全局基础数据集.添加字段值(
                            分量.节点, 字段, 基础值{基础原始值{值}});
                        if (有效(关系)) 分量.字段.push_back(关系);
                        return 有效(关系);
                    };
                    std::vector<std::int64_t> 展平分量域;
                    展平分量域.reserve(分量定义.值域.size() * 2);
                    for (const auto& 区间 : 分量定义.值域) {
                        展平分量域.push_back(区间.下界);
                        展平分量域.push_back(区间.上界);
                    }
                    完成 = 写分量节点字段(节点类型字段, 结构化分量节点类型)
                        && 写分量I64字段(分量顺序字段,
                            static_cast<std::int64_t>(顺序))
                        && 写分量节点字段(分量角色字段, 分量定义.角色)
                        && 写分量I64字段(分量材料类型字段,
                            static_cast<std::int64_t>(
                                特征概念材料物理类型::I64标量));
                    if (完成) {
                        const auto 域关系 = 全局基础数据集.添加字段值(
                            分量.节点, 分量I64值域字段,
                            基础值{基础原始值{std::move(展平分量域)}});
                        if (有效(域关系)) 分量.字段.push_back(域关系);
                        完成 = 有效(域关系);
                    }
                    if (完成 && 分量定义.单位) {
                        完成 = 写分量节点字段(
                            分量单位字段, *分量定义.单位);
                    }
                    if (完成) {
                        完成 = 写节点字段(结构化分量字段, 分量.节点);
                    }
                    if (!完成) break;
                }
            }
        }
        if (完成 && 规范定义->单位) {
            完成 = 写节点字段(单位字段, *规范定义->单位);
        }
        if (完成) {
            完成 = 写I64字段(比较规则字段,
                    static_cast<std::int64_t>(规范定义->比较规则))
                && 写I64字段(聚合规则字段,
                    static_cast<std::int64_t>(规范定义->聚合规则))
                && 写I64字段(当前引用实例数字段, 0);
        }
        if (完成) {
            for (const auto 名称 : 规范定义->名称关系) {
                if (!写节点字段(名称关系字段, 名称)) {
                    完成 = false;
                    break;
                }
            }
        }
        if (!完成) {
            清理本次节点();
            return {};
        }

        if (!有效(全局基础数据集.添加关系(
            父节点, 节点, 基础外部关系类型::父子))) {
            清理本次节点();
            return {};
        }
        return 节点;
    } catch (const 特征运算技术拒绝&) { throw; }
    catch (const 存在保护前提变化&) { throw 特征运算技术拒绝{特征概念规则状态::前提已变化}; }
    catch (...) {
        throw;
    }
}

std::optional<特征概念信息> 概念_特征类::获取特征概念(
    稳定编码 特征概念节点) const noexcept {
    bool 已识别需求引用 = false;
    try {
        std::lock_guard 锁(特征概念树互斥);
        if (!结构仍存在() || !节点仍存在(特征概念节点)) return std::nullopt;
        const auto 类型 = 读取唯一节点字段(特征概念节点, 节点类型字段);
        if (!类型 || *类型 != 特征概念节点类型) return std::nullopt;

        const auto 材料 = 读取唯一I64字段(特征概念节点, 材料类型字段);
        if (材料 == static_cast<std::int64_t>(特征概念材料物理类型::信息节点引用))
            return 读取信息引用材料定义(特征概念节点);
        const auto 比较 = 读取唯一I64字段(特征概念节点, 比较规则字段);
        const auto 聚合 = 读取唯一I64字段(特征概念节点, 聚合规则字段);
        if (!材料 || !比较 || !聚合) return std::nullopt;

        特征概念定义 定义;
        定义.材料类型 = static_cast<特征概念材料物理类型>(*材料);
        已识别需求引用 = 定义.材料类型 == 特征概念材料物理类型::需求节点引用;
        定义.比较规则 = static_cast<特征概念比较规则>(*比较);
        定义.聚合规则 = static_cast<特征概念聚合规则>(*聚合);
        const auto I64字段组 = 全局基础数据集.查询字段(
            特征概念节点, I64值域字段);
        const auto I64已知成员组 = 全局基础数据集.查询字段(特征概念节点, I64已知成员字段);
        const auto 全材料字段组 = 全局基础数据集.查询字段(
            特征概念节点, 全材料值域字段);
        const auto 非I64字段组 = 全局基础数据集.查询字段(
            特征概念节点, 非I64值域字段);
        const auto 结构化字段组 = 全局基础数据集.查询字段(
            特征概念节点, 结构化分量字段);
        const auto 存在引用字段组 = 全局基础数据集.查询字段(
            特征概念节点, 存在引用值域字段);
        const auto 集合字段组 = 全局基础数据集.查询字段(特征概念节点, 任务集合值域字段);
        const auto 任意任务字段组 = 全局基础数据集.查询字段(特征概念节点, 至少一个任务字段);
        const auto 指定任务字段组 = 全局基础数据集.查询字段(特征概念节点, 必含任务字段);
        const auto 需求任务字段组 = 全局基础数据集.查询字段(特征概念节点, 必含需求任务字段);
        const auto 服务要求任务字段组 = 全局基础数据集.查询字段(特征概念节点, 必含服务要求任务字段);
        const auto 需求集合字段组 = 全局基础数据集.查询字段(特征概念节点, 需求集合值域字段);
        const auto 任意需求字段组 = 全局基础数据集.查询字段(特征概念节点, 至少一个需求字段);
        const auto 指定需求字段组 = 全局基础数据集.查询字段(特征概念节点, 必含需求字段);
        const auto 存在集合字段组 = 全局基础数据集.查询字段(特征概念节点, 存在集合值域字段);
        const auto 概念集合字段组 = 全局基础数据集.查询字段(特征概念节点, 概念集合值域字段);
        const auto 任意存在字段组 = 全局基础数据集.查询字段(特征概念节点, 至少一个存在字段);
        const auto 指定存在字段组 = 全局基础数据集.查询字段(特征概念节点, 必含存在字段);
        const auto 含概念字段组 = 全局基础数据集.查询字段(特征概念节点, 集合含概念成员字段);
        const auto 全部属于字段组 = 全局基础数据集.查询字段(特征概念节点, 集合全部属于概念字段);
        // R102：概念项只能挂在三种集合值域之一的标记下。
        if ((!含概念字段组.empty() || !全部属于字段组.empty()) && 存在集合字段组.empty()
            && 需求集合字段组.empty() && 集合字段组.empty()) return std::nullopt;
        const auto 读概念组 = [&](auto& 域) {
            域.含概念成员组 = 读取多节点字段(特征概念节点, 集合含概念成员字段);
            域.全部属于概念组 = 读取多节点字段(特征概念节点, 集合全部属于概念字段);
            return 域.含概念成员组.size() == 含概念字段组.size() && 域.全部属于概念组.size() == 全部属于字段组.size();
        };
        if (存在集合字段组.empty() && (!任意存在字段组.empty() || !指定存在字段组.empty()))
            return std::nullopt;
        if (需求集合字段组.empty() && (!任意需求字段组.empty()
            || !指定需求字段组.empty())) return std::nullopt;
        if (集合字段组.empty() && (!任意任务字段组.empty()
            || !指定任务字段组.empty() || !需求任务字段组.empty()
            || !服务要求任务字段组.empty())) return std::nullopt;
        const auto 表示数量 = static_cast<int>(!I64字段组.empty())
            + static_cast<int>(!I64已知成员组.empty())
            + static_cast<int>(!全材料字段组.empty())
            + static_cast<int>(!非I64字段组.empty())
            + static_cast<int>(!结构化字段组.empty())
            + static_cast<int>(!存在引用字段组.empty())
            + static_cast<int>(!集合字段组.empty())
            + static_cast<int>(!需求集合字段组.empty())
            + static_cast<int>(!存在集合字段组.empty())
            + static_cast<int>(!概念集合字段组.empty());
        const bool 空需求有限域 = 定义.材料类型 == 特征概念材料物理类型::需求节点引用
            && 表示数量 == 0;
        if (表示数量 != 1 && !空需求有限域) return std::nullopt;

        if (空需求有限域) {
            定义.值域 = std::vector<稳定编码>{};
        } else if (!I64已知成员组.empty()) {
            if (!是限定I64子类型(特征概念节点)) return std::nullopt;
            特征概念I64已知值集 已知;
            for (const auto& 字段 : I64已知成员组) {
                const auto* 引用 = std::get_if<稳定编码>(&字段.内容);
                const auto 快照 = 引用 ? 信息定义快照(*引用) : std::nullopt;
                const auto 成员 = 快照 ? 解码I64已知成员(*快照, 特征概念节点) : std::nullopt;
                if (!成员 || !节点仍存在(成员->采用来源)) return std::nullopt;
                已知.成员组.push_back(*成员);
            }
            if (!规范化I64已知成员(已知) || 已知.成员组.size() != I64已知成员组.size())
                return std::nullopt;
            定义.值域 = std::move(已知);
        } else if (!I64字段组.empty()) {
            const auto 展平值域 = 读取唯一I64组字段(特征概念节点, I64值域字段);
            if (!展平值域 || 展平值域->empty() || 展平值域->size() % 2 != 0) {
                return std::nullopt;
            }
            std::vector<特征概念I64闭区间> 区间组;
            for (std::size_t i = 0; i < 展平值域->size(); i += 2) {
                区间组.push_back({(*展平值域)[i], (*展平值域)[i + 1]});
            }
            定义.值域 = std::move(区间组);
        } else if (!全材料字段组.empty()) {
            if (全材料字段组.size() != 1) return std::nullopt;
            const auto* 标记值 = std::get_if<基础值>(&全材料字段组.front().内容);
            const auto* 标记 = 标记值
                ? std::get_if<std::int64_t>(&标记值->材料) : nullptr;
            if (!标记 || *标记 != 1) return std::nullopt;
            定义.值域 = 特征概念全材料值域{};
        } else if (!非I64字段组.empty()) {
            auto 值域 = 读取多节点字段(特征概念节点, 非I64值域字段);
            if (值域.empty() || 值域.size() != 非I64字段组.size()) {
                return std::nullopt;
            }
            定义.值域 = std::move(值域);
        } else if (!存在引用字段组.empty()) {
            if (存在引用字段组.size() != 1) return std::nullopt;
            const auto* 存在概念 =
                std::get_if<稳定编码>(&存在引用字段组.front().内容);
            if (!存在概念 || !节点仍存在(*存在概念)) return std::nullopt;
            定义.值域 = 特征概念存在引用值域{*存在概念};
        } else if (!概念集合字段组.empty()) {
            const auto flag=读取唯一I64字段(特征概念节点,至少一个概念字段);
            if(!flag)throw 特征运算技术拒绝{特征概念规则状态::内部不一致};
            定义.值域=特征概念概念集合值域{读取多节点字段(特征概念节点,必含概念字段),*flag!=0};
        } else if (!存在集合字段组.empty()) {
            const auto 标记 = 读取唯一I64字段(特征概念节点, 存在集合值域字段);
            const auto 任意 = 读取唯一I64字段(特征概念节点, 至少一个存在字段);
            if (!标记 || *标记 != 1 || !任意 || (*任意 != 0 && *任意 != 1)) return {};
            特征概念存在集合值域 域{读取多节点字段(特征概念节点, 必含存在字段), *任意 != 0};
            if (域.必含存在节点组.size() != 指定存在字段组.size()) return {};
            if (!读概念组(域)) return {};
            定义.值域 = std::move(域);
        } else if (!需求集合字段组.empty()) {
            const auto 标记 = 读取唯一I64字段(特征概念节点, 需求集合值域字段);
            const auto 任意 = 读取唯一I64字段(特征概念节点, 至少一个需求字段);
            if (!标记 || *标记 != 1 || !任意 || (*任意 != 0 && *任意 != 1))
                return std::nullopt;
            特征概念需求集合值域 域{读取多节点字段(特征概念节点, 必含需求字段), *任意 != 0};
            if (域.必含需求节点组.size() != 指定需求字段组.size()) return std::nullopt;
            if (!读概念组(域)) return std::nullopt;
            定义.值域 = std::move(域);
        } else if (!集合字段组.empty()) {
            const auto 标记 = 读取唯一I64字段(特征概念节点, 任务集合值域字段);
            const auto 任意 = 读取唯一I64字段(特征概念节点, 至少一个任务字段);
            if (!标记 || *标记 != 1 || !任意 || (*任意 != 0 && *任意 != 1)) {
                return std::nullopt;
            }
            特征概念任务集合值域 集合;
            集合.至少一个任务 = *任意 != 0;
            集合.必含任务节点组 = 读取多节点字段(特征概念节点, 必含任务字段);
            集合.必含需求任务组 = 读取多节点字段(特征概念节点, 必含需求任务字段);
            集合.必含服务要求任务组 = 读取多节点字段(特征概念节点, 必含服务要求任务字段);
            if (集合.必含任务节点组.size() != 指定任务字段组.size()
                || 集合.必含需求任务组.size() != 需求任务字段组.size()
                || 集合.必含服务要求任务组.size() != 服务要求任务字段组.size()) return std::nullopt;
            if (!读概念组(集合)) return std::nullopt;
            for (const auto* 组 : {&集合.必含任务节点组, &集合.必含需求任务组,
                    &集合.必含服务要求任务组}) {
                if (std::any_of(组->begin(), 组->end(),
                    [](稳定编码 节点) { return !节点仍存在(节点); })) return std::nullopt;
            }
            定义.值域 = std::move(集合);
        } else {
            std::vector<std::pair<std::size_t, 特征概念I64分量定义>> 有序分量;
            有序分量.reserve(结构化字段组.size());
            for (const auto& 分量字段 : 结构化字段组) {
                const auto* 分量节点 = std::get_if<稳定编码>(&分量字段.内容);
                if (!分量节点 || !节点仍存在(*分量节点)) return std::nullopt;
                const auto 分量类型 = 读取唯一节点字段(*分量节点, 节点类型字段);
                const auto 顺序 = 读取唯一I64字段(*分量节点, 分量顺序字段);
                const auto 角色 = 读取唯一节点字段(*分量节点, 分量角色字段);
                const auto 分量材料 = 读取唯一I64字段(
                    *分量节点, 分量材料类型字段);
                const auto 展平分量域 = 读取唯一I64组字段(
                    *分量节点, 分量I64值域字段);
                if (!分量类型 || *分量类型 != 结构化分量节点类型
                    || !顺序 || *顺序 < 0 || !角色 || !分量材料
                    || *分量材料 != static_cast<std::int64_t>(
                        特征概念材料物理类型::I64标量)
                    || !展平分量域 || 展平分量域->empty()
                    || 展平分量域->size() % 2 != 0) {
                    return std::nullopt;
                }
                特征概念I64分量定义 分量;
                分量.角色 = *角色;
                for (std::size_t i = 0; i < 展平分量域->size(); i += 2) {
                    分量.值域.push_back({
                        (*展平分量域)[i], (*展平分量域)[i + 1]});
                }
                const auto 分量单位组 = 全局基础数据集.查询字段(
                    *分量节点, 分量单位字段);
                if (分量单位组.size() > 1) return std::nullopt;
                if (!分量单位组.empty()) {
                    const auto* 单位节点 =
                        std::get_if<稳定编码>(&分量单位组.front().内容);
                    if (!单位节点) return std::nullopt;
                    分量.单位 = *单位节点;
                }
                有序分量.emplace_back(static_cast<std::size_t>(*顺序), std::move(分量));
            }
            std::sort(有序分量.begin(), 有序分量.end(),
                [](const auto& 左, const auto& 右) { return 左.first < 右.first; });
            特征概念结构化I64值域 结构化;
            结构化.分量.reserve(有序分量.size());
            for (std::size_t i = 0; i < 有序分量.size(); ++i) {
                if (有序分量[i].first != i) return std::nullopt;
                结构化.分量.push_back(std::move(有序分量[i].second));
            }
            定义.值域 = std::move(结构化);
        }

        const auto 单位组 = 全局基础数据集.查询字段(特征概念节点, 单位字段);
        if (单位组.size() > 1) return std::nullopt;
        if (!单位组.empty()) {
            const auto* 单位 = std::get_if<稳定编码>(&单位组.front().内容);
            if (!单位) return std::nullopt;
            定义.单位 = *单位;
        }
        定义.名称关系 = 读取多节点字段(特征概念节点, 名称关系字段);
        if (定义.名称关系.size()
            != 全局基础数据集.查询字段(特征概念节点, 名称关系字段).size()) {
            return std::nullopt;
        }
        const auto 当前引用实例数 = 读取唯一I64字段(
            特征概念节点, 当前引用实例数字段);
        if (!当前引用实例数 || *当前引用实例数 < 0) return std::nullopt;

        auto 规范定义 = 规范化定义(定义);
        if (!规范定义) return std::nullopt;
        if (规范定义->材料类型 == 特征概念材料物理类型::需求节点引用) {
            const auto* 域 = std::get_if<std::vector<稳定编码>>(&规范定义->值域);
            const auto 保护字段 = 全局基础数据集.查询字段(特征概念节点, 需求域引用保护键);
            auto 保护目标 = 读取多节点字段(特征概念节点, 需求域引用保护键);
            if (保护目标.size() != 保护字段.size()
                || 保护目标 != (域 ? *域 : std::vector<稳定编码>{}))
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取需求引用概念", L"有限D域与正式保护不一致。");
            if (域) {
                // 获取只负责取值，不以需求引用核验结果判定是否变化：被引用需求已不存在或
                // 并发变化时仍返回所读定义；结构损坏和资源失败仍终止。
                const auto 状态 = 校验需求引用组(*域, 需求成员读取接口_);
                if (状态 == 特征概念规则状态::读取接口未装配) return {};
                if (状态 != 特征概念规则状态::已完成
                    && 状态 != 特征概念规则状态::值不存在
                    && 状态 != 特征概念规则状态::前提已变化)
                    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取需求引用概念", L"已发布受保护需求域的身份读取失败。");
            }
        }
        if (规范定义->比较规则 == 特征概念比较规则::存在集合身份判等) {
            try {
            if (const auto* values = std::get_if<std::vector<稳定编码>>(&规范定义->值域)) {
                if (!特征值读取服务_ || !存在域已经保护(*values, *特征值读取服务_))
                    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取存在集合概念",
                        L"已发布有限域缺少完整材料保护。");
            } else if (const auto* domain = std::get_if<特征概念存在集合值域>(&规范定义->值域)) {
                const auto g = 读取存在保护(特征概念节点);
                if (!g.快照 || 保护成员组(g) != domain->必含存在节点组)
                    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取存在集合概念",
                        L"已发布正向域与保护不一致。");
            }
            } catch (...) {
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取存在集合概念",
                    L"正式域保护读取异常，不能降格为概念不存在。");
            }
        }
        return 特征概念信息{
            特征概念节点,
            规范定义->材料类型,
            std::move(规范定义->值域),
            规范定义->单位,
            规范定义->比较规则,
            规范定义->聚合规则,
            std::move(规范定义->名称关系),
            *当前引用实例数};
    } catch (...) {
        if (已识别需求引用)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取需求引用概念", L"正式需求引用概念读取期间发生工程异常。");
        return std::nullopt;
    }
}

bool 概念_特征类::更新特征概念值域内部(
    稳定编码 特征概念节点,
    const 特征概念值域& 新值域,
    const 新_特征值类& 特征值服务,
    const 适用范围I64值域修订请求* 修订) {
    try {
        std::lock_guard 锁(特征概念树互斥);
        const auto 原信息 = 获取特征概念(特征概念节点);
        if (!原信息 || std::holds_alternative<特征概念I64已知值集>(原信息->值域)
            || std::holds_alternative<特征概念I64已知值集>(新值域)) return false;
        if (原信息->材料类型 == 特征概念材料物理类型::信息节点引用) {
            const auto 规范 = 规范化待比较值域(原信息->材料类型, 新值域);
            return 规范 && *规范 == 原信息->值域;
        }

        auto 新定义 = 转为定义(*原信息);
        新定义.值域 = 新值域;
        auto 规范新定义 = 规范化定义(新定义);
        const auto 规范原定义 = 规范化定义(转为定义(*原信息));
        if (!规范新定义 || !规范原定义) return false;
        准备概念集合域(*规范新定义,特征值服务);
        std::vector<基础联合节点快照> 需求域身份保护;
        if (规范新定义->材料类型 == 特征概念材料物理类型::需求节点引用) {
            if (const auto* 域 = std::get_if<std::vector<稳定编码>>(&规范新定义->值域))
                要求运算完成(校验需求引用组(*域, 需求成员读取接口_, &需求域身份保护));
        }
        if (规范新定义->比较规则 == 特征概念比较规则::消息集合身份判等) {
            if (!消息成员读取器) throw 特征运算技术拒绝{特征概念规则状态::读取接口未装配};
            if (const auto* 材料组 = std::get_if<std::vector<稳定编码>>(&规范新定义->值域))
                for (const auto n : *材料组) {
                    std::vector<稳定编码> 成员;
                    要求运算完成(读取消息集合材料(n, 特征值服务, 成员));
                }
        }
        if (const auto* c = std::get_if<特征概念存在集合值域>(&规范新定义->值域))
            要求运算完成(校验存在成员(c->必含存在节点组, 存在成员读取接口_, &特征值服务));
        if (!集合概念项可建立(规范新定义->值域, 存在成员读取接口_, 需求成员读取接口_, 任务成员读取接口_))
            return false;
        if (const auto* 域 = std::get_if<特征概念需求集合值域>(&规范新定义->值域)) {
            if (校验需求成员(域->必含需求节点组, 需求成员读取接口_)
                != 特征概念规则状态::已完成) return false;
        }
        if (const auto* 集合域 = std::get_if<特征概念任务集合值域>(&规范新定义->值域)) {
            任务需求身份组 身份;
            if (校验集合目标身份(*集合域, 任务成员读取接口_, 身份)
                != 特征概念规则状态::已完成) return false;
        }
        if (const auto* 引用域 =
            std::get_if<特征概念存在引用值域>(&规范新定义->值域)) {
            if (!存在引用读取接口_
                || !存在引用读取接口_->是存在概念节点(
                    引用域->存在概念节点)) {
                return false;
            }
        }
        if (!修订 && 结构定义相同(*规范新定义, *规范原定义, &特征值服务, 需求成员读取接口_, 存在成员读取接口_)) return true;

        if (const auto* 值节点组 =
            std::get_if<std::vector<稳定编码>>(&规范新定义->值域);
            值节点组 && 规范新定义->材料类型 != 特征概念材料物理类型::需求节点引用) {
            if (规范新定义->比较规则 == 特征概念比较规则::存在集合身份判等)
                for (const auto v : *值节点组)
                    要求运算完成(确保存在材料保护内部(v, 特征值服务, 存在成员读取接口_));
            if (规范新定义->比较规则 == 特征概念比较规则::需求集合身份判等) {
                for (const auto 材料 : *值节点组) {
                    std::vector<稳定编码> 成员;
                    if (读取需求集合材料(材料, 特征值服务, 需求成员读取接口_, 成员)
                        != 特征概念规则状态::已完成) return false;
                }
            }
            const auto 期望类型 = 转换特征值材料类型(
                规范新定义->材料类型);
            if (!期望类型) return false;
            for (const auto 值节点 : *值节点组) {
                const auto 值信息 = 特征值服务.获取特征值(值节点);
                if (!值信息 || 值信息->物理类型 != *期望类型) {
                    return false;
                }
            }
        }

        const auto 父关系 = 全局基础数据集.查询目标关系(
            特征概念节点, 基础外部关系类型::父子);
        if (父关系.size() != 1) return false;
        if (父关系.front().源节点 != 特征概念树) {
            const auto 父信息 = 获取特征概念(父关系.front().源节点);
            const auto 父定义 = 父信息
                ? 规范化定义(转为定义(*父信息)) : std::nullopt;
            bool 合法 = 父定义
                && (是严格子值域(*父定义, *规范新定义, this, &特征值服务, 需求成员读取接口_, 存在成员读取接口_)
                    || 有限材料节点受定义包含(
                        *父定义, *规范新定义, 特征值服务));
            if (父定义
                && 父定义->材料类型 == 特征概念材料物理类型::存在节点引用
                && 规范新定义->材料类型 == 特征概念材料物理类型::存在节点引用) {
                const auto* 父域 =
                    std::get_if<特征概念存在引用值域>(&父定义->值域);
                const auto* 子域 =
                    std::get_if<特征概念存在引用值域>(&规范新定义->值域);
                合法 = 存在引用读取接口_ && 父域 && 子域
                    && 父域->存在概念节点 != 子域->存在概念节点
                    && 存在引用读取接口_->存在概念包含(
                        父域->存在概念节点, 子域->存在概念节点);
            }
            if (!合法) {
                return false;
            }
        }
        const auto 子关系组 = 全局基础数据集.查询源关系(特征概念节点, 基础外部关系类型::父子);
        for (const auto& 子关系 : 子关系组) {
            const auto 子信息 = 获取特征概念(子关系.目标节点);
            const auto 子定义 = 子信息
                ? 规范化定义(转为定义(*子信息)) : std::nullopt;
            bool 合法 = 子定义
                && (是严格子值域(*规范新定义, *子定义, this, &特征值服务, 需求成员读取接口_, 存在成员读取接口_)
                    || 有限材料节点受定义包含(
                        *规范新定义, *子定义, 特征值服务));
            if (子定义) {
                if (const auto* 已知 = std::get_if<特征概念I64已知值集>(&子定义->值域))
                    合法 = 规范新定义->单位 == 子定义->单位
                        && I64父域严格包含已知集合(规范新定义->值域, *已知);
            }
            if (子定义
                && 规范新定义->材料类型 == 特征概念材料物理类型::存在节点引用
                && 子定义->材料类型 == 特征概念材料物理类型::存在节点引用) {
                const auto* 父域 =
                    std::get_if<特征概念存在引用值域>(&规范新定义->值域);
                const auto* 子域 =
                    std::get_if<特征概念存在引用值域>(&子定义->值域);
                合法 = 存在引用读取接口_ && 父域 && 子域
                    && 父域->存在概念节点 != 子域->存在概念节点
                    && 存在引用读取接口_->存在概念包含(
                        父域->存在概念节点, 子域->存在概念节点);
            }
            if (!合法) {
                return false;
            }
        }

        if (规范新定义->材料类型 == 特征概念材料物理类型::需求节点引用) {
            基础节点组追加请求 请求;
            const auto 原结构 = 全局基础数据集.查询节点组完整结构({特征概念节点, 需求域引用保护键});
            if (原结构.状态 == 基础结构操作状态::资源失败)
                throw 特征运算技术拒绝{特征概念规则状态::资源失败};
            if (原结构.状态 != 基础结构操作状态::已完成 || 原结构.节点组.size() != 2)
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求引用概念更新", L"原结构批量读取失败。");
            for (const auto& 项 : 原结构.节点组) {
                if (!项.快照) throw 特征运算技术拒绝{特征概念规则状态::前提已变化};
                请求.预期联合节点组.push_back(*项.快照);
                if (项.查询节点 == 特征概念节点)
                    for (const auto& 字段 : 项.快照->结构.字段组)
                        if (字段.字段节点 == 非I64值域字段 || 字段.字段节点 == 全材料值域字段
                            || 字段.字段节点 == 需求域引用保护键)
                            请求.删除字段关系组.push_back(字段.编码);
            }
            请求.预期联合节点组.insert(请求.预期联合节点组.end(), 需求域身份保护.begin(), 需求域身份保护.end());
            if (std::holds_alternative<特征概念全材料值域>(规范新定义->值域))
                请求.追加字段组.push_back({特征概念节点, 全材料值域字段, 基础值{std::int64_t{1}}});
            else for (const auto 需求 : std::get<std::vector<稳定编码>>(规范新定义->值域)) {
                请求.追加字段组.push_back({特征概念节点, 非I64值域字段, 需求});
                请求.追加字段组.push_back({特征概念节点, 需求域引用保护键, 需求});
            }
            const auto 发布 = 全局基础数据集.原子追加节点组(请求);
            if (发布.状态 == 基础节点组追加状态::预期不符)
                throw 特征运算技术拒绝{特征概念规则状态::前提已变化};
            if (发布.状态 == 基础节点组追加状态::资源失败)
                throw 特征运算技术拒绝{特征概念规则状态::资源失败};
            if (发布.状态 == 基础节点组追加状态::节点不存在 || 发布.状态 == 基础节点组追加状态::引用不存在)
                throw 特征运算技术拒绝{特征概念规则状态::前提已变化};
            if (发布.状态 != 基础节点组追加状态::已完成)
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求引用概念更新", L"合法组合发布被拒绝或返回结构损坏。");
            const auto 读回 = 获取特征概念(特征概念节点);
            if (!读回 || 转为定义(*读回) != *规范新定义)
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"需求引用概念更新", L"更新后完整定义读回不一致。");
            return true;
        }
        if (规范新定义->比较规则 == 特征概念比较规则::概念集合身份判等) {
            基础节点组追加请求 q;
            const auto b=全局基础数据集.查询节点组完整结构({特征概念节点});
            if(b.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
            if(b.状态!=基础结构操作状态::已完成 || b.节点组.empty() || !b.节点组[0].快照)
                throw 特征运算技术拒绝{特征概念规则状态::前提已变化};
            q.预期联合节点组.push_back(*b.节点组[0].快照);
            std::set<稳定编码> targets;
            for(const auto& f:b.节点组[0].快照->结构.字段组)
                if(f.字段节点==概念集合值域字段 || f.字段节点==至少一个概念字段 || f.字段节点==必含概念字段
                    || f.字段节点==全材料值域字段 || f.字段节点==非I64值域字段){
                    q.删除字段关系组.push_back(f.编码);
                    if(const auto* n=std::get_if<稳定编码>(&f.内容))targets.insert(*n);
                }
            for(const auto& f:编码概念集合域(规范新定义->值域)){
                q.追加字段组.push_back({特征概念节点,f.字段节点,f.内容});
                if(const auto* n=std::get_if<稳定编码>(&f.内容))targets.insert(*n);
            }
            targets.erase(特征概念节点);
            if(!targets.empty()){
                const auto reads=全局基础数据集.查询节点组完整结构(std::vector<稳定编码>(targets.begin(),targets.end()));
                if(reads.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
                if(reads.状态!=基础结构操作状态::已完成)throw 特征运算技术拒绝{特征概念规则状态::前提已变化};
                for(const auto& item:reads.节点组){
                    if(!item.快照)throw 特征运算技术拒绝{特征概念规则状态::前提已变化};
                    q.预期联合节点组.push_back(*item.快照);
                }
            }
            概念集合发布状态(全局基础数据集.原子追加节点组(q).状态);
            return true;
        }
        if (规范新定义->比较规则 == 特征概念比较规则::存在集合身份判等) {
            if (!存在成员读取接口_) return false;
            基础节点组追加请求 q;
            const auto before = 全局基础数据集.查询节点组完整结构({特征概念节点});
            if (before.状态 != 基础结构操作状态::已完成 || before.节点组.size() != 1 || !before.节点组[0].快照)
                return false;
            q.预期联合节点组.push_back(*before.节点组[0].快照);
            for (const auto& f : before.节点组[0].快照->结构.字段组)
                if (f.字段节点 == 存在集合值域字段 || f.字段节点 == 至少一个存在字段
                    || f.字段节点 == 必含存在字段 || f.字段节点 == 全材料值域字段 || f.字段节点 == 非I64值域字段
                    || f.字段节点 == 集合含概念成员字段 || f.字段节点 == 集合全部属于概念字段)
                    q.删除字段关系组.push_back(f.编码);
            for (const auto& f : 编码存在集合域(规范新定义->值域))
                q.追加字段组.push_back({特征概念节点, f.字段节点, f.内容});
            const auto* c = std::get_if<特征概念存在集合值域>(&规范新定义->值域);
            const auto p = 追加存在集合保护写集(q, 特征概念节点,
                c ? c->必含存在节点组 : std::vector<稳定编码>{}, *存在成员读取接口_, 特征值服务);
            要求运算完成(p);
            const auto r = 全局基础数据集.原子追加节点组(q);
            if (r.状态 == 基础节点组追加状态::预期不符) throw 特征运算技术拒绝{特征概念规则状态::前提已变化};
            if (r.状态 != 基础节点组追加状态::已完成) return false;
            const auto back = 获取特征概念(特征概念节点);
            const auto g = 读取存在保护(特征概念节点);
            if (!back || 转为定义(*back) != *规范新定义 || !g.快照)
                工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"存在集合域更新", L"提交后定义或保护读回失败。");
            return true;
        }
        if (std::holds_alternative<特征概念需求集合值域>(规范新定义->值域)
            || std::holds_alternative<特征概念需求集合值域>(规范原定义->值域)
            || std::holds_alternative<特征概念任务集合值域>(规范新定义->值域)
            || std::holds_alternative<特征概念任务集合值域>(规范原定义->值域)) {
            // 仅在本owner锁内替换完整域字段，沿用既有失败回滚合同。
            std::vector<基础节点初始字段> 新字段;
            if (const auto* 域 = std::get_if<特征概念需求集合值域>(&规范新定义->值域)) {
                新字段.push_back({需求集合值域字段, 基础值{基础原始值{std::int64_t{1}}}});
                新字段.push_back({至少一个需求字段, 基础值{基础原始值{std::int64_t{域->至少一个需求 ? 1 : 0}}}});
                for (const auto 需求 : 域->必含需求节点组) 新字段.push_back({必含需求字段, 需求});
                for (const auto C : 域->含概念成员组) 新字段.push_back({集合含概念成员字段, C});
                for (const auto C : 域->全部属于概念组) 新字段.push_back({集合全部属于概念字段, C});
            } else if (const auto* 集合 = std::get_if<特征概念任务集合值域>(&规范新定义->值域)) {
                新字段.push_back({任务集合值域字段, 基础值{基础原始值{std::int64_t{1}}}});
                新字段.push_back({至少一个任务字段, 基础值{基础原始值{
                    std::int64_t{集合->至少一个任务 ? 1 : 0}}}});
                for (const auto 任务 : 集合->必含任务节点组) 新字段.push_back({必含任务字段, 任务});
                for (const auto 需求 : 集合->必含需求任务组) 新字段.push_back({必含需求任务字段, 需求});
                for (const auto 确认 : 集合->必含服务要求任务组) 新字段.push_back({必含服务要求任务字段, 确认});
                for (const auto C : 集合->含概念成员组) 新字段.push_back({集合含概念成员字段, C});
                for (const auto C : 集合->全部属于概念组) 新字段.push_back({集合全部属于概念字段, C});
            } else if (std::holds_alternative<特征概念全材料值域>(规范新定义->值域)) {
                新字段.push_back({全材料值域字段, 基础值{基础原始值{std::int64_t{1}}}});
            } else if (const auto* 材料组 = std::get_if<std::vector<稳定编码>>(&规范新定义->值域)) {
                for (const auto 材料 : *材料组) 新字段.push_back({非I64值域字段, 材料});
            } else return false;
            std::vector<基础字段关系> 原字段;
            for (const auto 字段 : {任务集合值域字段, 至少一个任务字段,
                    需求集合值域字段, 至少一个需求字段, 必含需求字段,
                    必含任务字段, 必含需求任务字段, 必含服务要求任务字段,
                    全材料值域字段, 非I64值域字段, 集合含概念成员字段, 集合全部属于概念字段}) {
                const auto 组 = 全局基础数据集.查询字段(特征概念节点, 字段);
                原字段.insert(原字段.end(), 组.begin(), 组.end());
            }
            const auto 写字段 = [&](稳定编码 字段, const 基础字段内容& 内容) {
                if (const auto* 节点 = std::get_if<稳定编码>(&内容)) {
                    return 全局基础数据集.添加字段节点(特征概念节点, 字段, *节点);
                }
                return 全局基础数据集.添加字段值(特征概念节点, 字段, std::get<基础值>(内容));
            };
            std::vector<稳定编码> 新增;
            新增.reserve(新字段.size());
            std::size_t 已删 = 0;
            const auto 回滚 = [&]() {
                for (const auto 字段 : 新增) (void)全局基础数据集.删除字段(字段);
                for (std::size_t i = 0; i < 已删; ++i) {
                    (void)写字段(原字段[i].字段节点, 原字段[i].内容);
                }
            };
            for (const auto& 字段 : 新字段) {
                const auto 编码 = 写字段(字段.字段节点, 字段.内容);
                if (!有效(编码)) { 回滚(); return false; }
                新增.push_back(编码);
            }
            for (const auto& 字段 : 原字段) {
                if (!全局基础数据集.删除字段(字段.编码)) { 回滚(); return false; }
                ++已删;
            }
            const auto 读回 = 获取特征概念(特征概念节点);
            if (读回 && 读回->值域 == 规范新定义->值域) return true;
            回滚();
            return false;
        }

        if (const auto* 新引用域 =
            std::get_if<特征概念存在引用值域>(&规范新定义->值域)) {
            const auto* 原引用域 =
                std::get_if<特征概念存在引用值域>(&规范原定义->值域);
            const auto 字段组 = 全局基础数据集.查询字段(
                特征概念节点, 存在引用值域字段);
            if (!原引用域 || 字段组.size() != 1) return false;
            if (!全局基础数据集.修改字段节点(
                字段组.front().编码, 新引用域->存在概念节点)) {
                return false;
            }
            const auto 读回 = 获取特征概念(特征概念节点);
            if (读回 && 读回->值域 == 规范新定义->值域) return true;
            (void)全局基础数据集.修改字段节点(
                字段组.front().编码, 原引用域->存在概念节点);
            return false;
        }

        if (const auto* 新区间组 =
            std::get_if<std::vector<特征概念I64闭区间>>(
                &规范新定义->值域)) {
            const auto* 原区间组 =
                std::get_if<std::vector<特征概念I64闭区间>>(
                    &规范原定义->值域);
            const auto 字段组 = 全局基础数据集.查询字段(
                特征概念节点, I64值域字段);
            if (!原区间组 || 字段组.size() != 1) return false;
            std::vector<std::int64_t> 新展平;
            新展平.reserve(新区间组->size() * 2);
            for (const auto& 区间 : *新区间组) {
                新展平.push_back(区间.下界);
                新展平.push_back(区间.上界);
            }
            std::vector<std::int64_t> 原展平;
            原展平.reserve(原区间组->size() * 2);
            for (const auto& 区间 : *原区间组) {
                原展平.push_back(区间.下界);
                原展平.push_back(区间.上界);
            }
            if (修订) {
                using S = 特征概念规则状态;
                using R = 基础结构操作状态;
                using A = 基础节点组追加状态;
                const auto C = 特征概念节点;
                const auto 旧来源 = 修订->预期.定义来源;
                const auto 新来源 = 修订->新定义来源;
                const auto 来源字段组 = 全局基础数据集.查询字段(C, 子类型定义来源字段);
                if (来源字段组.size() != 1 || 来源字段组.front().内容 != 基础字段内容{旧来源}
                    || 字段组.front().内容 != 基础字段内容{基础值{基础原始值{std::move(原展平)}}})
                    throw 特征运算技术拒绝{S::前提已变化};

                std::vector<稳定编码> 层级节点组{父关系.front().源节点};
                for (const auto& 子 : 子关系组) 层级节点组.push_back(子.目标节点);
                const auto 层级 = 全局基础数据集.查询节点组完整结构(层级节点组);
                if (层级.状态 == R::资源失败) throw 特征运算技术拒绝{S::资源失败};
                if (层级.状态 == R::节点不存在 || 层级.状态 == R::引用不存在)
                    throw 特征运算技术拒绝{S::前提已变化};
                if (层级.状态 != R::已完成 || 层级.节点组.size() != 层级节点组.size())
                    throw 特征运算技术拒绝{S::内部不一致};

                基础节点组追加请求 发表请求;
                for (const auto& 项 : 层级.节点组) {
                    if (!项.快照) throw 特征运算技术拒绝{S::前提已变化};
                    发表请求.预期既有节点组.push_back(项.快照->结构);
                }
                const std::set<稳定编码> 只读节点{C, I64值域字段, 子类型定义来源字段, 旧来源, 新来源};
                for (const auto n : 只读节点) 发表请求.只读预期.节点组.push_back({n});
                发表请求.只读预期.外部关系集合组 = {
                    {C, false, 基础外部关系类型::父子, {}, {}, 父关系},
                    {C, true, 基础外部关系类型::父子, {}, {}, 子关系组},
                };
                发表请求.只读预期.字段集合组 = {
                    {C, I64值域字段, {}, 字段组},
                    {C, 子类型定义来源字段, {}, 来源字段组},
                };
                发表请求.窄写字段键组.push_back({C, 子类型定义来源字段});
                发表请求.替换字段组.push_back({来源字段组.front().编码, 新来源});
                if (*新区间组 != *原区间组) {
                    发表请求.窄写字段键组.push_back({C, I64值域字段});
                    发表请求.替换字段组.push_back({字段组.front().编码, 基础值{基础原始值{std::move(新展平)}}});
                }
                const auto 发表 = 全局基础数据集.原子追加节点组(发表请求);
                if (发表.状态 == A::已完成) return true;
                if (发表.状态 == A::资源失败) throw 特征运算技术拒绝{S::资源失败};
                if (发表.状态 == A::预期不符 || 发表.状态 == A::节点不存在 || 发表.状态 == A::引用不存在)
                    throw 特征运算技术拒绝{S::前提已变化};
                throw 特征运算技术拒绝{S::内部不一致};
            }
            if (!全局基础数据集.修改字段值(
                字段组.front().编码,
                基础值{基础原始值{std::move(新展平)}})) {
                return false;
            }
            const auto 读回 = 获取特征概念(特征概念节点);
            if (读回 && 读回->值域 == 规范新定义->值域) return true;
            (void)全局基础数据集.修改字段值(
                字段组.front().编码,
                基础值{基础原始值{std::move(原展平)}});
            return false;
        }

        const auto* 新节点组 =
            std::get_if<std::vector<稳定编码>>(&规范新定义->值域);
        const auto* 原节点组 =
            std::get_if<std::vector<稳定编码>>(&规范原定义->值域);
        if (!新节点组 || !原节点组) return false;

        const auto 原字段组 = 全局基础数据集.查询字段(
            特征概念节点, 非I64值域字段);
        if (原字段组.size() != 原节点组->size()) return false;
        std::vector<稳定编码> 新增字段;
        for (const auto 节点 : *新节点组) {
            if (std::binary_search(原节点组->begin(), 原节点组->end(), 节点)) {
                continue;
            }
            const auto 关系 = 全局基础数据集.添加字段节点(
                特征概念节点, 非I64值域字段, 节点);
            if (!有效(关系)) {
                for (const auto 已增 : 新增字段) {
                    (void)全局基础数据集.删除字段(已增);
                }
                return false;
            }
            新增字段.push_back(关系);
        }

        std::vector<稳定编码> 已删原节点;
        for (const auto& 字段 : 原字段组) {
            const auto* 节点 = std::get_if<稳定编码>(&字段.内容);
            if (!节点) return false;
            if (std::binary_search(新节点组->begin(), 新节点组->end(), *节点)) {
                continue;
            }
            if (!全局基础数据集.删除字段(字段.编码)) {
                for (const auto 已删节点 : 已删原节点) {
                    (void)全局基础数据集.添加字段节点(
                        特征概念节点, 非I64值域字段, 已删节点);
                }
                for (const auto 已增 : 新增字段) {
                    (void)全局基础数据集.删除字段(已增);
                }
                return false;
            }
            已删原节点.push_back(*节点);
        }

        const auto 读回 = 获取特征概念(特征概念节点);
        return 读回 && 读回->值域 == 规范新定义->值域;
    } catch (const 特征运算技术拒绝&) { throw; }
    catch (const 存在保护前提变化&) { throw 特征运算技术拒绝{特征概念规则状态::前提已变化}; }
    catch (...) {
        throw;
    }
}

namespace {
基础节点组追加状态 准备新增概念实例计数(稳定编码 概念, std::int64_t 数量,
    const std::vector<基础联合节点快照>& 保护组, 基础节点组追加请求& 请求) {
    using A = 基础节点组追加状态;
    const auto 是目标 = [概念](const auto& 快照) { return 快照.结构.节点.编码 == 概念; };
    const auto 找到 = std::ranges::find_if(保护组, 是目标);
    if (找到 == 保护组.end() || std::find_if(std::next(找到), 保护组.end(), 是目标) != 保护组.end())
        return A::内部不一致;
    const 基础字段关系* 计数 = nullptr;
    for (const auto& 字段 : 找到->结构.字段组) {
        if (字段.字段节点 != 当前引用实例数字段) continue;
        if (计数 || 字段.所属节点 != 概念 || !有效(字段.编码)) return A::内部不一致;
        计数 = &字段;
    }
    const auto* 原值 = 计数 ? std::get_if<基础值>(&计数->内容) : nullptr;
    const auto* 原数量 = 原值 ? std::get_if<std::int64_t>(&原值->材料) : nullptr;
    if (!原数量 || *原数量 < 0 || *原数量 > (std::numeric_limits<std::int64_t>::max)() - 数量)
        return A::内部不一致;
    请求.预期联合节点组 = 保护组;
    请求.替换字段组.push_back({计数->编码, 基础值{*原数量 + 数量}});
    return A::已完成;
}
}

基础片段封存结果 概念_特征类::封存新增指代关系实例计数(
    稳定编码 C, std::size_t 数量) const {
    return 封存新增先天实例计数(先天特征类型槽::指代关系, C, 数量);
}

基础片段封存结果 概念_特征类::封存新增先天实例计数(
    std::uint32_t 槽号, 稳定编码 C, std::size_t 数量) const {
    using A = 基础节点组追加状态;
    if (!有效(C) || !数量 || 数量 > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)()))
        return {A::入口拒绝, {}};
    std::lock_guard 锁(特征概念树互斥);
    const auto 槽 = 读取先天特征类型槽(槽号);
    const auto 取 = 槽.状态;
    if (取 == 特征概念规则状态::资源失败) return {A::资源失败, {}};
    if (取 == 特征概念规则状态::前提已变化) return {A::预期不符, {}};
    if (取 != 特征概念规则状态::已完成 || 槽.类型根 != C
        || (槽号 == 先天特征类型槽::指代关系 && !槽.指代正式类型))
        return {A::入口拒绝, {}};
    基础节点组追加请求 请求;
    const auto 状态 = 准备新增概念实例计数(C, static_cast<std::int64_t>(数量), 槽.完整保护组, 请求);
    if (状态 != A::已完成) return {状态, {}};
    return 全局基础数据集.封存原子追加片段(请求);
}

基础片段封存结果 概念_特征类::封存新增既有概念实例计数(
    const 基础持久视图& 视图, 稳定编码 概念, std::size_t 数量) const {
    using A = 基础节点组追加状态;
    using R = 基础结构操作状态;
    if (!有效(概念) || !数量 || 数量 > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)()))
        return {A::入口拒绝, {}};
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {A::入口拒绝, {}};
        std::lock_guard 锁(特征概念树互斥);
        if (恢复概念持有者 != this || !结构已初始化()) return {A::入口拒绝, {}};
        if (会话->读取().get() != &视图) return {A::预期不符, {}};
        const auto 定义 = 读取特征概念定义保护(概念);
        if (定义.前提已变化 || 会话->读取().get() != &视图) return {A::预期不符, {}};
        if (定义.状态 == R::资源失败) return {A::资源失败, {}};
        if (定义.状态 == R::节点不存在) return {A::节点不存在, {}};
        if (定义.状态 != R::已完成 || !定义.信息 || 定义.信息->定义.节点 != 概念)
            return {A::内部不一致, {}};

        基础节点组追加请求 请求;
        const auto 状态 = 准备新增概念实例计数(概念, static_cast<std::int64_t>(数量), 定义.预期节点组, 请求);
        if (状态 != A::已完成) return {状态, {}};
        auto 封存 = 会话->封存追加(请求);
        if (会话->读取().get() != &视图) return {A::预期不符, {}};
        if (封存.状态 != A::已完成) return {封存.状态, {}};
        if (!封存.片段) return {A::内部不一致, {}};
        return 封存;
    } catch (const std::bad_alloc&) { return {A::资源失败, {}}; }
    catch (const std::length_error&) { return {A::资源失败, {}}; }
}

基础持久状态 概念_特征类::准备任务初建I64单值概念(const 基础持久视图& 视图,
    稳定编码 类型根, 稳定编码 上位, std::int64_t 首值, 基础节点组追加请求& 请求,
    基础组内节点引用& 概念槽) const {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    if (!有效(类型根) || !有效(上位)) return S::入口拒绝;
    try {
        const auto 会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return S::入口拒绝;
        std::lock_guard 锁(特征概念树互斥);
        if (恢复概念持有者 != this || !结构已初始化()) return S::入口拒绝;
        if (会话->读取().get() != &视图) return S::前提已变化;

        const std::vector<特征概念I64闭区间> 单值域{{首值, 首值}};
        const auto 核对端点 = [&](const 特征概念定义保护结果& 读回, 稳定编码 节点) {
            if (读回.前提已变化 || 会话->读取().get() != &视图) return S::前提已变化;
            if (读回.状态 == B::资源失败) return S::资源失败;
            if (读回.状态 != B::已完成 || !读回.信息 || 读回.信息->定义.节点 != 节点
                || 读回.信息->类型根 != 类型根 || 读回.信息->实例所属特征类型 != 类型根)
                return S::结构冲突;
            const auto 找到 = std::ranges::find_if(读回.预期节点组,
                [节点](const auto& 项) { return 项.结构.节点.编码 == 节点; });
            if (找到 == 读回.预期节点组.end()) return S::结构冲突;
            const auto 是父边 = [](const auto& 边) { return 边.类型 == 基础外部关系类型::父子; };
            const auto& 入向 = 找到->入向外部关系组;
            const auto 父边 = std::ranges::find_if(入向, 是父边);
            if (父边 == 入向.end() || 父边->角色或顺序 != 0
                || (节点 == 类型根 && 父边->源节点 != 特征概念树)
                || std::find_if(std::next(父边), 入向.end(), 是父边) != 入向.end()
                || std::ranges::any_of(找到->结构.字段组, [](const auto& 字段) {
                    return 字段.字段节点 == 子类型适用存在概念字段 || 字段.字段节点 == 子类型定义来源字段;
                })) return S::结构冲突;
            const auto& 定义 = 读回.信息->定义;
            const auto* 值域 = std::get_if<std::vector<特征概念I64闭区间>>(&定义.值域);
            if (定义.材料类型 != 特征概念材料物理类型::I64标量 || 定义.单位
                || 定义.比较规则 != 特征概念比较规则::I64数值
                || 定义.聚合规则 != 特征概念聚合规则::不自动聚合 || !值域)
                return S::结构冲突;
            return *值域 != 单值域 && I64值域包含(*值域, 单值域) ? S::已读取 : S::入口拒绝;
        };

        const auto 根读回 = 读取特征概念定义保护(类型根);
        if (const auto 状态 = 核对端点(根读回, 类型根); 状态 != S::已读取) return 状态;
        特征概念定义保护结果 上位读回;
        if (上位 != 类型根) {
            上位读回 = 读取特征概念定义保护(上位);
            if (const auto 状态 = 核对端点(上位读回, 上位); 状态 != S::已读取) return 状态;
        }
        if (会话->读取().get() != &视图) return S::前提已变化;
        if (!合并正式定义保护(请求.预期联合节点组, 根读回.预期节点组)
            || !合并正式定义保护(请求.预期联合节点组, 上位读回.预期节点组))
            return S::前提已变化;

        请求.只读预期.节点组.push_back({特征概念节点类型});
        const 基础组内节点引用 槽{请求.新节点组.size()};
        请求.新节点组.push_back({{{节点类型字段, 特征概念节点类型},
            {材料类型字段, 基础值{static_cast<std::int64_t>(特征概念材料物理类型::I64标量)}},
            {比较规则字段, 基础值{static_cast<std::int64_t>(特征概念比较规则::I64数值)}},
            {聚合规则字段, 基础值{static_cast<std::int64_t>(特征概念聚合规则::不自动聚合)}},
            {当前引用实例数字段, 基础值{std::int64_t{1}}},
            {I64值域字段, 基础值{std::vector<std::int64_t>{首值, 首值}}}}});
        请求.追加外部关系组.push_back({上位, 槽, 基础外部关系类型::父子, 0});
        if (会话->读取().get() != &视图) return S::前提已变化;
        概念槽 = 槽;
        return S::已读取;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
}

基础片段组合结果 概念_特征类::联合发布新增空实例引用(
    稳定编码 特征概念,
    const 基础封存追加片段& 空实例片段) noexcept {
    using S = 基础节点组追加状态;
    bool 已提交 = false;
    try {
        std::lock_guard 锁(特征概念树互斥);
        if (!结构已初始化()) 信息引用定义故障(L"空实例联合发布的概念结构未初始化。");
        if (!有效(特征概念)) return {S::入口拒绝, {}};

        const auto 读取 = 全局基础数据集.查询节点组完整结构({特征概念});
        if (读取.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
        if (读取.状态 == 基础结构操作状态::节点不存在) return {S::节点不存在, {}};
        if (读取.状态 != 基础结构操作状态::已完成 || 读取.节点组.size() != 1
            || 读取.节点组.front().查询节点 != 特征概念)
            信息引用定义故障(L"空实例联合发布的概念完整读取不合法。");
        if (!读取.节点组.front().快照) return {S::节点不存在, {}};
        const auto& 快照 = *读取.节点组.front().快照;
        if (快照.结构.节点.编码 != 特征概念)
            信息引用定义故障(L"空实例联合发布的概念身份读回不符。");

        // 只解本owner的信息引用schema；不调用会将资源失败折成缺失的旧getter。
        const auto 单项 = [&](稳定编码 键) -> const 基础字段关系& {
            const 基础字段关系* 项 = nullptr;
            for (const auto& f : 快照.结构.字段组) if (f.字段节点 == 键) {
                if (f.所属节点 != 特征概念 || 项)
                    信息引用定义故障(L"空实例联合发布的概念字段归属或基数损坏。");
                项 = &f;
            }
            if (!项) 信息引用定义故障(L"空实例联合发布的概念缺少必需字段。");
            return *项;
        };
        const auto 数值 = [&](稳定编码 键) {
            const auto* 值 = std::get_if<基础值>(&单项(键).内容);
            const auto* n = 值 ? std::get_if<std::int64_t>(&值->材料) : nullptr;
            if (!n) 信息引用定义故障(L"空实例联合发布的概念数值字段损坏。");
            return *n;
        };
        const auto 引用 = [&](稳定编码 键) {
            const auto* n = std::get_if<稳定编码>(&单项(键).内容);
            if (!n || !有效(*n)) 信息引用定义故障(L"空实例联合发布的概念引用字段损坏。");
            return *n;
        };
        if (引用(节点类型字段) != 特征概念节点类型
            || 数值(材料类型字段) != static_cast<std::int64_t>(特征概念材料物理类型::信息节点引用))
            return {S::入口拒绝, {}};
        const auto 比较 = 数值(比较规则字段);
        const auto 聚合 = 数值(聚合规则字段);
        const auto 语义 = 数值(信息引用语义字段);
        if (比较 != static_cast<std::int64_t>(特征概念比较规则::信息引用身份精确)
            || 聚合 != static_cast<std::int64_t>(特征概念聚合规则::不自动聚合)
            || (语义 != 1 && 语义 != 2))
            信息引用定义故障(L"空实例联合发布的信息引用规则损坏。");
        (void)引用(信息引用内容概念字段);
        std::set<稳定编码> 名称组;
        for (const auto& f : 快照.结构.字段组) {
            if (f.所属节点 != 特征概念)
                信息引用定义故障(L"空实例联合发布的概念字段宿主损坏。");
            if (f.字段节点 == 名称关系字段) {
                const auto* n = std::get_if<稳定编码>(&f.内容);
                if (!n || !有效(*n) || !名称组.insert(*n).second)
                    信息引用定义故障(L"空实例联合发布的概念名称引用损坏。");
            } else if (f.字段节点 != 节点类型字段 && f.字段节点 != 材料类型字段
                && f.字段节点 != 比较规则字段 && f.字段节点 != 聚合规则字段
                && f.字段节点 != 信息引用语义字段 && f.字段节点 != 信息引用内容概念字段
                && f.字段节点 != 当前引用实例数字段)
                信息引用定义故障(L"空实例联合发布的概念混入未支持字段。");
        }
        const auto 当前数量 = 数值(当前引用实例数字段);
        if (当前数量 < 0 || 当前数量 == (std::numeric_limits<std::int64_t>::max)())
            信息引用定义故障(L"空实例联合发布的引用计数非法或溢出。");
        const auto 新数量 = 当前数量 + 1;
        基础节点组追加请求 请求;
        请求.预期联合节点组.push_back(快照);
        请求.替换字段组.push_back({单项(当前引用实例数字段).编码, 基础值{新数量}});
        const auto 封存 = 全局基础数据集.封存原子追加片段(请求);
        if (封存.状态 != S::已完成) {
            if (封存.状态 == S::资源失败 || 封存.状态 == S::节点不存在
                || 封存.状态 == S::引用不存在 || 封存.状态 == S::预期不符)
                return {封存.状态, {}};
            信息引用定义故障(L"空实例联合发布的合法计数片段封存失败。");
        }
        if (!封存.片段) 信息引用定义故障(L"空实例联合发布的计数封存回执缺失。");
        auto 发布 = 全局基础数据集.原子追加封存片段组({空实例片段, *封存.片段});
        if (发布.状态 != S::已完成) {
            if (发布.状态 == S::资源失败 || 发布.状态 == S::节点不存在
                || 发布.状态 == S::引用不存在 || 发布.状态 == S::预期不符)
                return {发布.状态, {}};
            信息引用定义故障(L"空实例及计数的合法联合发布失败。");
        }
        已提交 = true;
        if (发布.片段回执组.size() != 2 || !发布.片段回执组[0].对应片段(空实例片段)
            || !发布.片段回执组[1].对应片段(*封存.片段)
            || !发布.片段回执组[1].新节点组().empty()
            || !发布.片段回执组[1].追加字段关系组().empty()
            || !发布.片段回执组[1].追加外部关系组().empty())
            信息引用定义故障(L"空实例联合发布成功回执与原片段不符，保留已发布事实。");
        return 发布;
    } catch (const std::bad_alloc&) {
        if (已提交) 信息引用定义故障(L"空实例联合发布成功后资源失败，保留事实并中止。");
        return {S::资源失败, {}};
    } catch (const std::length_error&) {
        if (已提交) 信息引用定义故障(L"空实例联合发布成功后长度分配失败，保留事实并中止。");
        return {S::资源失败, {}};
    } catch (...) {
        信息引用定义故障(L"空实例联合发布发生工程异常；已提交事实不得补偿重建。");
    }
}

bool 概念_特征类::增加当前实例引用(
    稳定编码 特征概念节点) noexcept {
    try {
        std::lock_guard 锁(特征概念树互斥);
        if (!结构仍存在() || !是特征概念节点(特征概念节点)) return false;
        const auto 字段组 = 全局基础数据集.查询字段(
            特征概念节点, 当前引用实例数字段);
        const auto 当前数量 = 读取唯一I64字段(
            特征概念节点, 当前引用实例数字段);
        if (字段组.size() != 1 || !当前数量 || *当前数量 < 0
            || *当前数量 == (std::numeric_limits<std::int64_t>::max)()) {
            return false;
        }
        const auto 新数量 = *当前数量 + 1;
        if (!全局基础数据集.修改字段值(
            字段组.front().编码, 基础值{基础原始值{新数量}})) {
            return false;
        }
        const auto 读回 = 读取唯一I64字段(
            特征概念节点, 当前引用实例数字段);
        if (读回 && *读回 == 新数量) return true;
        (void)全局基础数据集.修改字段值(
            字段组.front().编码, 基础值{基础原始值{*当前数量}});
        return false;
    } catch (...) {
        return false;
    }
}

bool 概念_特征类::减少当前实例引用(
    稳定编码 特征概念节点) noexcept {
    try {
        std::lock_guard 锁(特征概念树互斥);
        if (!结构仍存在() || !是特征概念节点(特征概念节点)) return false;
        const auto 字段组 = 全局基础数据集.查询字段(
            特征概念节点, 当前引用实例数字段);
        const auto 当前数量 = 读取唯一I64字段(
            特征概念节点, 当前引用实例数字段);
        if (字段组.size() != 1 || !当前数量 || *当前数量 <= 0) return false;
        const auto 新数量 = *当前数量 - 1;
        if (!全局基础数据集.修改字段值(
            字段组.front().编码, 基础值{基础原始值{新数量}})) {
            return false;
        }
        const auto 读回 = 读取唯一I64字段(
            特征概念节点, 当前引用实例数字段);
        if (读回 && *读回 == 新数量) {
            if (新数量 != 0) return true;
            return 尝试删除零引用叶概念(特征概念节点)
                != 零引用概念清理结果::失败;
        }
        (void)全局基础数据集.修改字段值(
            字段组.front().编码, 基础值{基础原始值{*当前数量}});
        return false;
    } catch (...) {
        return false;
    }
}





特征概念直接子查询结果 概念_特征类::查询直接子特征概念(
    稳定编码 直接父概念, const 特征概念定义& 完整定义) const {
    try {
    std::lock_guard 锁(特征概念树互斥);
    if (!有效(直接父概念)) return {};
    const auto 规范定义 = 规范化定义(完整定义);
    if (!规范定义) return {};
    if (!结构仍存在()) {
        return {特征概念直接子查询状态::工程未完成, {}};
    }
    const auto 父信息 = 获取特征概念(直接父概念);
    if (!父信息) {
        return {特征概念直接子查询状态::工程未完成, {}};
    }
    if (父信息->节点 != 直接父概念) {
        return {特征概念直接子查询状态::内部不一致, {}};
    }

    const auto 直接子关系 = 全局基础数据集.查询源关系(
        直接父概念, 基础外部关系类型::父子);
    std::vector<稳定编码> 已核对子节点;
    已核对子节点.reserve(直接子关系.size());
    std::vector<稳定编码> 匹配节点组;
    for (const auto& 关系 : 直接子关系) {
        if (!有效(关系.编码) || 关系.源节点 != 直接父概念
            || !有效(关系.目标节点) || 关系.目标节点 == 直接父概念
            || 关系.类型 != 基础外部关系类型::父子 || 关系.角色或顺序 != 0
            || std::find(已核对子节点.begin(), 已核对子节点.end(), 关系.目标节点)
                != 已核对子节点.end()) {
            return {特征概念直接子查询状态::内部不一致, {}};
        }
        已核对子节点.push_back(关系.目标节点);
        const auto 反向父关系 = 全局基础数据集.查询目标关系(
            关系.目标节点, 基础外部关系类型::父子);
        if (反向父关系.size() != 1 || 反向父关系.front() != 关系) {
            return {特征概念直接子查询状态::内部不一致, {}};
        }
        const auto 子信息 = 获取特征概念(关系.目标节点);
        if (!子信息) {
            return {特征概念直接子查询状态::工程未完成, {}};
        }
        if (子信息->节点 != 关系.目标节点) {
            return {特征概念直接子查询状态::内部不一致, {}};
        }
        const auto 子定义 = 规范化定义(转为定义(*子信息));
        if (!子定义) {
            return {特征概念直接子查询状态::内部不一致, {}};
        }
        if (结构定义相同(*子定义, *规范定义, 特征值读取服务_, 需求成员读取接口_, 存在成员读取接口_)) {
            匹配节点组.push_back(关系.目标节点);
        }
    }
    std::sort(匹配节点组.begin(), 匹配节点组.end());
    return {特征概念直接子查询状态::已完成, std::move(匹配节点组)};
    } catch (const 特征运算技术拒绝& e) {
        return {e.状态 == 特征概念规则状态::前提已变化
            ? 特征概念直接子查询状态::前提已变化 : 特征概念直接子查询状态::工程未完成, {}};
    }
}

std::vector<稳定编码> 概念_特征类::查询特征概念内部(
    const 特征概念定义& 定义) const {
    try {
        std::lock_guard 锁(特征概念树互斥);
        const auto 规范定义 = 规范化定义(定义);
        if (!结构仍存在() || !规范定义) return {};

        std::vector<稳定编码> 待查{特征概念树};
        std::vector<稳定编码> 已查;
        std::vector<稳定编码> 结果;
        while (!待查.empty()) {
            const auto 父节点 = 待查.back();
            待查.pop_back();
            if (std::find(已查.begin(), 已查.end(), 父节点) != 已查.end()) continue;
            已查.push_back(父节点);
            for (const auto& 关系 : 全局基础数据集.查询源关系(
                父节点, 基础外部关系类型::父子)) {
                const auto 子节点 = 关系.目标节点;
                if (规范定义->材料类型 == 特征概念材料物理类型::I64标量
                    && 是限定I64子类型(子节点)) continue;
                待查.push_back(子节点);
                const auto 信息 = 获取特征概念(子节点);
                if (!信息) continue;
                const auto 候选 = 规范化定义(转为定义(*信息));
                if (候选 && 结构定义相同(*候选, *规范定义, 特征值读取服务_, 需求成员读取接口_, 存在成员读取接口_)) {
                    结果.push_back(子节点);
                }
            }
        }
        std::sort(结果.begin(), 结果.end());
        结果.erase(std::unique(结果.begin(), 结果.end()), 结果.end());
        return 结果;
    } catch (const 特征运算技术拒绝&) { throw; }
    catch (const 存在保护前提变化&) { throw 特征运算技术拒绝{特征概念规则状态::前提已变化}; }
    catch (...) {
        throw;
    }
}

特征概念按值查找结果 概念_特征类::查找值对应的最具体概念(
    稳定编码 特征类型概念,
    const 特征概念准确值& 特征值,
    std::optional<稳定编码> 单位,
    const 新_特征值类& 特征值服务) const noexcept {
    特征概念按值查找结果 结果;
    try {
        std::lock_guard 锁(特征概念树互斥);
        if (!结构仍存在() || !是特征概念节点(特征类型概念)) return 结果;

        const auto 根链关系 = 全局基础数据集.查询目标关系(
            特征类型概念, 基础外部关系类型::父子);
        if (根链关系.size() != 1
            || 根链关系.front().源节点 != 特征概念树) {
            结果.状态 = 特征概念查找状态::结构不一致;
            return 结果;
        }

        const auto 根信息 = 获取特征概念(特征类型概念);
        if (!根信息) {
            结果.状态 = 特征概念查找状态::结构不一致;
            return 结果;
        }
        if (根信息->单位 != 单位) {
            结果.状态 = 特征概念查找状态::单位不相容;
            return 结果;
        }
        if (根信息->材料类型 == 特征概念材料物理类型::I64标量) {
            if (!std::holds_alternative<std::int64_t>(特征值)) {
                结果.状态 = 特征概念查找状态::材料类型不相容;
                return 结果;
            }
        } else if (根信息->材料类型 == 特征概念材料物理类型::需求节点引用) {
            const auto* 需求 = std::get_if<稳定编码>(&特征值);
            if (!需求) { 结果.状态 = 特征概念查找状态::材料类型不相容; return 结果; }
            const auto 状态 = 校验需求引用组({*需求}, 需求成员读取接口_);
            if (状态 != 特征概念规则状态::已完成) throw 特征运算技术拒绝{状态};
        } else if (根信息->材料类型
            == 特征概念材料物理类型::存在节点引用) {
            const auto* 值节点 = std::get_if<稳定编码>(&特征值);
            const auto* 引用域 =
                std::get_if<特征概念存在引用值域>(&根信息->值域);
            if (!值节点 || !引用域) {
                结果.状态 = 特征概念查找状态::材料类型不相容;
                return 结果;
            }
            // CONCEPT-INFO-MEMBERSHIP R-2：只核对调用前提“值是该特征类型的值”。特征类型包含全部可能的值，
            // 不属于为材料类型不相容；无法判定是调用者传入了未确认的值，属代码逻辑错误。
            if (存在成员读取接口_) {
                const auto 归属 = 存在成员读取接口_->判定存在集合成员概念(*值节点, 引用域->存在概念节点);
                if (归属.状态 == 特征概念规则状态::资源失败) { 结果.状态 = 特征概念查找状态::资源失败; return 结果; }
                if (归属.状态 == 特征概念规则状态::前提已变化) { 结果.状态 = 特征概念查找状态::前提已变化; return 结果; }
                if (归属.状态 != 特征概念规则状态::已完成) { 结果.状态 = 特征概念查找状态::结构不一致; return 结果; }
                if (归属.归属 == 特征成员概念归属::不属于) { 结果.状态 = 特征概念查找状态::材料类型不相容; return 结果; }
                if (归属.归属 == 特征成员概念归属::未知)
                    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"概念_特征类::查找值对应的最具体概念",
                        L"按值查找特征概念时无法判定值是否属于该特征类型；特征类型应包含全部可能的值，调用前须确认值合法。");
            } else if (!存在引用读取接口_ || !存在引用读取接口_->存在节点属于概念(
                    *值节点, 引用域->存在概念节点)) {
                结果.状态 = 特征概念查找状态::材料类型不相容;
                return 结果;
            }
        } else {
            const auto 期望类型 = 转换特征值材料类型(根信息->材料类型);
            const auto* 值节点 = std::get_if<稳定编码>(&特征值);
            const auto 值信息 = 值节点
                ? 特征值服务.获取特征值(*值节点) : std::nullopt;
            if (!期望类型 || !值信息 || 值信息->物理类型 != *期望类型) {
                结果.状态 = 特征概念查找状态::材料类型不相容;
                return 结果;
            }
        }

        if (根信息->比较规则 == 特征概念比较规则::概念集合身份判等)
            (void)读概念集合签名(特征值,特征值服务);
        if (根信息->比较规则 == 特征概念比较规则::消息集合身份判等) {
            std::vector<稳定编码> 成员;
            const auto s = 读取消息集合材料(特征值, 特征值服务, 成员);
            if (s != 特征概念规则状态::已完成) throw 特征运算技术拒绝{s};
        }
        if (根信息->比较规则 == 特征概念比较规则::需求集合身份判等
            || 根信息->比较规则 == 特征概念比较规则::存在集合身份判等) {
            std::vector<稳定编码> 成员;
            const auto 状态 = 根信息->比较规则 == 特征概念比较规则::存在集合身份判等
                ? 读取存在集合材料(特征值, 特征值服务, 存在成员读取接口_, 成员)
                : 读取需求集合材料(特征值, 特征值服务, 需求成员读取接口_, 成员);
            if (状态 != 特征概念规则状态::已完成) {
                结果.状态 = 状态 == 特征概念规则状态::资源失败
                    ? 特征概念查找状态::资源失败 : 状态 == 特征概念规则状态::前提已变化
                        ? 特征概念查找状态::前提已变化 : 特征概念查找状态::结构不一致;
                return 结果;
            }
        }
        struct 待查项 final {
            稳定编码 节点;
            std::vector<稳定编码> 路径;
        };
        struct 命中项 final {
            稳定编码 节点;
            std::uint64_t 尺度 = 0;
            std::vector<稳定编码> 路径;
        };
        std::vector<待查项> 待查{{特征类型概念, {特征类型概念}}};
        std::vector<稳定编码> 已查;
        std::vector<命中项> 命中组;

        while (!待查.empty()) {
            auto 当前 = std::move(待查.back());
            待查.pop_back();
            if (std::find(已查.begin(), 已查.end(), 当前.节点) != 已查.end()) {
                结果.状态 = 特征概念查找状态::结构不一致;
                return 结果;
            }
            已查.push_back(当前.节点);

            const auto 当前信息 = 获取特征概念(当前.节点);
            if (!当前信息 || 当前信息->材料类型 != 根信息->材料类型
                || 当前信息->单位 != 根信息->单位) {
                结果.状态 = 特征概念查找状态::结构不一致;
                return 结果;
            }
            std::optional<std::uint64_t> 当前尺度;
            if (const auto* 存在域 = std::get_if<特征概念存在集合值域>(&当前信息->值域)) {
                const auto 比较 = 比较存在集合值域(特征类型概念, 特征值, *存在域, 特征值服务);
                // R102：归属未知不算命中该概念，也不是结构错误。
                if (比较.状态 != 特征概念规则状态::已完成 && 比较.状态 != 特征概念规则状态::成员归属未知) {
                    结果.状态 = 比较.状态 == 特征概念规则状态::资源失败
                        ? 特征概念查找状态::资源失败 : 比较.状态 == 特征概念规则状态::前提已变化
                            ? 特征概念查找状态::前提已变化 : 特征概念查找状态::结构不一致;
                    return 结果;
                }
                if (比较.满足 == 1)
                    当前尺度 = (std::numeric_limits<std::uint64_t>::max)() - 1;
            } else if (const auto* 需求域 = std::get_if<特征概念需求集合值域>(&当前信息->值域)) {
                const auto 比较 = 比较需求集合值域(特征类型概念, 特征值, *需求域, 特征值服务);
                if (比较.状态 != 特征概念规则状态::已完成 && 比较.状态 != 特征概念规则状态::成员归属未知) {
                    结果.状态 = 比较.状态 == 特征概念规则状态::资源失败
                        ? 特征概念查找状态::资源失败 : 特征概念查找状态::结构不一致;
                    return 结果;
                }
                if (比较.满足 == 1)
                    当前尺度 = (std::numeric_limits<std::uint64_t>::max)() - 1;
            } else if (const auto* 集合域 = std::get_if<特征概念任务集合值域>(&当前信息->值域)) {
                const auto 比较 = 比较任务集合值域(特征值, *集合域, 特征值服务);
                if (比较.状态 == 特征概念规则状态::成员归属未知) {
                } else if (比较.状态 != 特征概念规则状态::已完成 || !比较.比较值) {
                    结果.状态 = 比较.状态 == 特征概念规则状态::资源失败
                        ? 特征概念查找状态::资源失败
                        : 比较.状态 == 特征概念规则状态::读取接口未装配
                            ? 特征概念查找状态::入口拒绝
                            : 特征概念查找状态::结构不一致;
                    return 结果;
                }
                if (比较.比较值 && *比较.比较值 == 1) {
                    // 开放集合约束不以成员数量当作域宽度；严格子链裁决具体性。
                    当前尺度 = (std::numeric_limits<std::uint64_t>::max)() - 1;
                }
            } else {
                当前尺度 = 值域匹配尺度(
                    *当前信息, 特征值, 特征值服务, 存在引用读取接口_, 需求成员读取接口_, 存在成员读取接口_);
            }
            // CONCEPT-INFO-MEMBERSHIP R-2：调用前提成立后类型根固定命中，查找结果至少是类型根。
            if (!当前尺度 && 当前.节点 == 特征类型概念)
                当前尺度 = (std::numeric_limits<std::uint64_t>::max)();
            if (!当前尺度) continue;
            命中组.push_back({
                当前.节点, *当前尺度, 当前.路径});

            const auto 当前定义 = 规范化定义(转为定义(*当前信息));
            if (!当前定义) {
                结果.状态 = 特征概念查找状态::结构不一致;
                return 结果;
            }
            for (const auto& 关系 : 全局基础数据集.查询源关系(
                当前.节点, 基础外部关系类型::父子)) {
                if (std::find(当前.路径.begin(), 当前.路径.end(), 关系.目标节点)
                    != 当前.路径.end()) {
                    结果.状态 = 特征概念查找状态::结构不一致;
                    return 结果;
                }
                if (是限定I64子类型(关系.目标节点)) continue;
                const auto 子信息 = 获取特征概念(关系.目标节点);
                if (!子信息) {
                    结果.状态 = 特征概念查找状态::结构不一致;
                    return 结果;
                }
                const auto 子定义 = 规范化定义(转为定义(*子信息));
                bool 合法子域 = 子定义
                    && (是严格子值域(*当前定义, *子定义, this, &特征值服务, 需求成员读取接口_, 存在成员读取接口_)
                        || 有限材料节点受定义包含(
                            *当前定义, *子定义, 特征值服务));
                if (子定义
                    && 当前定义->材料类型
                        == 特征概念材料物理类型::存在节点引用
                    && 子定义->材料类型
                        == 特征概念材料物理类型::存在节点引用) {
                    const auto* 父域 =
                        std::get_if<特征概念存在引用值域>(&当前定义->值域);
                    const auto* 子域 =
                        std::get_if<特征概念存在引用值域>(&子定义->值域);
                    合法子域 = 存在引用读取接口_ && 父域 && 子域
                        && 父域->存在概念节点 != 子域->存在概念节点
                        && 存在引用读取接口_->存在概念包含(
                            父域->存在概念节点, 子域->存在概念节点);
                }
                if (!合法子域) {
                    结果.状态 = 特征概念查找状态::结构不一致;
                    return 结果;
                }
                auto 子路径 = 当前.路径;
                子路径.push_back(关系.目标节点);
                待查.push_back({关系.目标节点, std::move(子路径)});
            }
        }

        if (命中组.empty()) {
            结果.状态 = 特征概念查找状态::未找到;
            return 结果;
        }
        const auto 最佳尺度 = std::min_element(
            命中组.begin(), 命中组.end(),
            [](const 命中项& 左, const 命中项& 右) {
                return 左.尺度 < 右.尺度;
            })->尺度;
        std::vector<const 命中项*> 最具体候选;
        for (const auto& 候选 : 命中组) {
            if (候选.尺度 != 最佳尺度) continue;
            const bool 是同尺度候选的祖先 = std::any_of(
                命中组.begin(), 命中组.end(),
                [&](const 命中项& 其它) {
                    return 其它.尺度 == 最佳尺度
                        && 其它.节点 != 候选.节点
                        && std::find(其它.路径.begin(), 其它.路径.end(), 候选.节点)
                            != 其它.路径.end();
                });
            if (!是同尺度候选的祖先) 最具体候选.push_back(&候选);
        }
        // 最精确原则（2026-11-09用户裁决）：同尺度候选中，若某候选的完整值域严格包含另一候选的完整值域，
        // 则更精确的那个（子集）为准，较宽的不用——例如查到单值{1}时，不再用{1,8}。树上是否互为上下位不影响该判断。
        if (最具体候选.size() > 1) {
            std::vector<std::optional<特征概念定义>> 候选定义;
            for (const auto* 候选 : 最具体候选) {
                const auto 信息 = 获取特征概念(候选->节点);
                候选定义.push_back(信息 ? 规范化定义(转为定义(*信息)) : std::nullopt);
            }
            std::vector<const 命中项*> 最精确;
            for (std::size_t i = 0; i < 最具体候选.size(); ++i) {
                bool 更宽 = false;
                for (std::size_t j = 0; j < 最具体候选.size() && !更宽; ++j) {
                    if (i == j || !候选定义[i] || !候选定义[j]) continue;
                    更宽 = 是严格子值域(*候选定义[i], *候选定义[j], this, &特征值服务,
                        需求成员读取接口_, 存在成员读取接口_);
                }
                if (!更宽) 最精确.push_back(最具体候选[i]);
            }
            if (!最精确.empty()) 最具体候选 = std::move(最精确);
        }
        if (最具体候选.size() > 1) {
            std::vector<稳定编码> 冲突候选;
            冲突候选.reserve(最具体候选.size());
            for (const auto* 候选 : 最具体候选) {
                冲突候选.push_back(候选->节点);
            }
            std::sort(冲突候选.begin(), 冲突候选.end());
            结果.状态 = 特征概念查找状态::匹配冲突;
            结果.冲突候选 = std::move(冲突候选);
            return 结果;
        }
        if (最具体候选.size() != 1) {
            结果.状态 = 特征概念查找状态::结构不一致;
            return 结果;
        }
        结果.状态 = 特征概念查找状态::已找到;
        结果.概念节点 = 最具体候选.front()->节点;
        return 结果;
    } catch (const 特征运算技术拒绝& e) {
        结果.状态 = e.状态 == 特征概念规则状态::前提已变化
            ? 特征概念查找状态::前提已变化 : 特征概念查找状态::结构不一致;
        结果.概念节点.reset();
        结果.冲突候选.clear();
        return 结果;
    } catch (...) {
        结果.状态 = 特征概念查找状态::资源失败;
        结果.概念节点.reset();
        结果.冲突候选.clear();
        return 结果;
    }
}

std::optional<bool> 概念_特征类::判定特征概念节点(稳定编码 节点) const noexcept {
    try {
        std::lock_guard 锁(特征概念树互斥);
        if (!结构仍存在()) return std::nullopt;
        if (!节点仍存在(节点)) return false;
        // 特征概念必有本模块唯一类型字段：字段确实缺失即其它模块节点（如存在概念），不是特征概念；
        // 字段重复或内容不是节点引用为结构异常，归入读取未完成；底层查询故障以异常表现，同样未完成。
        const auto 字段组 = 全局基础数据集.查询字段(节点, 节点类型字段);
        if (字段组.empty()) return false;
        if (字段组.size() != 1) return std::nullopt;
        const auto* 类型 = std::get_if<稳定编码>(&字段组.front().内容);
        if (!类型) return std::nullopt;
        return *类型 == 特征概念节点类型;
    } catch (...) {
        return std::nullopt;
    }
}

bool 概念_特征类::是特征概念节点(稳定编码 节点) const noexcept {
    try {
        std::lock_guard 锁(特征概念树互斥);
        if (!结构仍存在() || !节点仍存在(节点)) return false;
        const auto 类型 = 读取唯一节点字段(节点, 节点类型字段);
        return 类型 && *类型 == 特征概念节点类型;
    } catch (...) {
        return false;
    }
}

特征概念比较结果 概念_特征类::执行比较规则(
    特征概念材料物理类型 材料类型,
    特征概念比较规则 规则,
    const 特征概念准确值& 左值,
    const 特征概念准确值& 右值,
    const 新_特征值类& 特征值服务) const noexcept {
    特征概念比较结果 结果;
    try {
        if (规则 == 特征概念比较规则::概念集合身份判等) {
            if(材料类型!=特征概念材料物理类型::U64数组){结果.状态=特征概念规则状态::材料类型不相容;return 结果;}
            结果.相等=读概念集合签名(左值,特征值服务)==读概念集合签名(右值,特征值服务);
            if(*结果.相等)结果.次序=特征概念比较次序::相等;
            结果.状态=特征概念规则状态::已完成;return 结果;
        }
        if (规则 == 特征概念比较规则::信息引用身份精确) {
            const auto* l = std::get_if<稳定编码>(&左值); const auto* r = std::get_if<稳定编码>(&右值);
            if (材料类型 != 特征概念材料物理类型::信息节点引用 || !l || !r || !有效(*l) || !有效(*r)) {
                结果.状态 = 特征概念规则状态::材料类型不相容; return 结果;
            }
            结果.状态 = 特征概念规则状态::已完成; 结果.相等 = *l == *r;
            if (*结果.相等) 结果.次序 = 特征概念比较次序::相等;
            return 结果;
        }
        if (规则 == 特征概念比较规则::I64数值) {
            if (!是I64类型(材料类型)) {
                结果.状态 = 特征概念规则状态::材料类型不相容;
                return 结果;
            }
            const auto* 左 = std::get_if<std::int64_t>(&左值);
            const auto* 右 = std::get_if<std::int64_t>(&右值);
            if (!左 || !右) {
                结果.状态 = 特征概念规则状态::材料类型不相容;
                return 结果;
            }
            结果.次序 = *左 < *右 ? 特征概念比较次序::小于
                : *左 > *右 ? 特征概念比较次序::大于
                : 特征概念比较次序::相等;
            结果.相等 = *左 == *右;
            结果.I64绝对差 = 计算I64绝对差(*左, *右);
            结果.状态 = 特征概念规则状态::已完成;
            return 结果;
        }

        if (规则 == 特征概念比较规则::需求身份精确) {
            const auto* 左 = std::get_if<稳定编码>(&左值);
            const auto* 右 = std::get_if<稳定编码>(&右值);
            if (材料类型 != 特征概念材料物理类型::需求节点引用 || !左 || !右) {
                结果.状态 = 特征概念规则状态::材料类型不相容; return 结果;
            }
            结果.状态 = 校验需求引用组({*左, *右}, 需求成员读取接口_);
            if (结果.状态 != 特征概念规则状态::已完成) return 结果;
            结果.相等 = *左 == *右;
            if (*结果.相等) 结果.次序 = 特征概念比较次序::相等;
            return 结果;
        }
        if (规则 == 特征概念比较规则::存在身份精确) {
            if (材料类型 != 特征概念材料物理类型::存在节点引用) {
                结果.状态 = 特征概念规则状态::材料类型不相容;
                return 结果;
            }
            const auto* 左节点 = std::get_if<稳定编码>(&左值);
            const auto* 右节点 = std::get_if<稳定编码>(&右值);
            if (!左节点 || !右节点 || !有效(*左节点) || !有效(*右节点)) {
                结果.状态 = 特征概念规则状态::材料类型不相容;
                return 结果;
            }
            结果.相等 = *左节点 == *右节点;
            if (*结果.相等) 结果.次序 = 特征概念比较次序::相等;
            结果.状态 = 特征概念规则状态::已完成;
            return 结果;
        }

        if (规则 == 特征概念比较规则::消息集合身份判等) {
            if (材料类型 != 特征概念材料物理类型::U64数组) {
                结果.状态 = 特征概念规则状态::材料类型不相容; return 结果;
            }
            std::vector<稳定编码> 左, 右;
            结果.状态 = 读取消息集合材料(左值, 特征值服务, 左);
            if (结果.状态 != 特征概念规则状态::已完成) return 结果;
            结果.状态 = 读取消息集合材料(右值, 特征值服务, 右);
            if (结果.状态 != 特征概念规则状态::已完成) return 结果;
            结果.相等 = 左 == 右;
            if (*结果.相等) 结果.次序 = 特征概念比较次序::相等;
            return 结果;
        }
        if (规则 == 特征概念比较规则::需求集合身份判等
            || 规则 == 特征概念比较规则::存在集合身份判等) {
            if (材料类型 != 特征概念材料物理类型::U64数组) {
                结果.状态 = 特征概念规则状态::材料类型不相容;
                return 结果;
            }
            std::vector<稳定编码> 左成员, 右成员;
            结果.状态 = 规则 == 特征概念比较规则::存在集合身份判等
                ? 读取存在集合材料(左值, 特征值服务, 存在成员读取接口_, 左成员)
                : 读取需求集合材料(左值, 特征值服务, 需求成员读取接口_, 左成员);
            if (结果.状态 != 特征概念规则状态::已完成) return 结果;
            结果.状态 = 规则 == 特征概念比较规则::存在集合身份判等
                ? 读取存在集合材料(右值, 特征值服务, 存在成员读取接口_, 右成员)
                : 读取需求集合材料(右值, 特征值服务, 需求成员读取接口_, 右成员);
            if (结果.状态 != 特征概念规则状态::已完成) return 结果;
            结果.相等 = 左成员 == 右成员;
            if (*结果.相等) 结果.次序 = 特征概念比较次序::相等;
            return 结果;
        }
        const bool 服务集合判等 = 规则 == 特征概念比较规则::服务任务集合身份判等;
        if (服务集合判等 && 材料类型 != 特征概念材料物理类型::U64数组) {
            结果.状态 = 特征概念规则状态::材料类型不相容;
            return 结果;
        }
        if ((!服务集合判等 && 规则 != 特征概念比较规则::完整材料精确)
            || 是I64类型(材料类型)) {
            结果.状态 = 特征概念规则状态::规则不支持;
            return 结果;
        }
        const auto 期望类型 = 转换特征值材料类型(材料类型);
        const auto* 左节点 = std::get_if<稳定编码>(&左值);
        const auto* 右节点 = std::get_if<稳定编码>(&右值);
        if (!期望类型 || !左节点 || !右节点
            || !有效(*左节点) || !有效(*右节点)) {
            结果.状态 = 特征概念规则状态::材料类型不相容;
            return 结果;
        }
        const auto 左信息 = 特征值服务.获取特征值(*左节点);
        const auto 右信息 = 特征值服务.获取特征值(*右节点);
        if (!左信息 || !右信息) {
            结果.状态 = 特征概念规则状态::值不存在;
            return 结果;
        }
        if (左信息->物理类型 != *期望类型 || 右信息->物理类型 != *期望类型) {
            结果.状态 = 特征概念规则状态::材料类型不相容;
            return 结果;
        }
        if (服务集合判等) {
            const auto* 左材料 = std::get_if<std::vector<std::uint64_t>>(&左信息->材料);
            const auto* 右材料 = std::get_if<std::vector<std::uint64_t>>(&右信息->材料);
            if (!左材料 || !右材料) {
                结果.状态 = 特征概念规则状态::材料类型不相容;
                return 结果;
            }
            auto 左成员 = *左材料;
            auto 右成员 = *右材料;
            const auto 规范成员 = [](auto& 成员) {
                std::sort(成员.begin(), 成员.end());
                return (成员.empty() || 成员.front() != 0)
                    && std::adjacent_find(成员.begin(), 成员.end()) == 成员.end();
            };
            if (!规范成员(左成员) || !规范成员(右成员)) {
                结果.状态 = 特征概念规则状态::内部不一致;
                return 结果;
            }
            结果.相等 = 左成员 == 右成员;
        } else {
            结果.相等 = 左信息->材料 == 右信息->材料;
        }
        if (*结果.相等) 结果.次序 = 特征概念比较次序::相等;
        结果.状态 = 特征概念规则状态::已完成;
        return 结果;
    } catch (const 特征运算技术拒绝& e) {
        结果={};结果.状态=e.状态;return 结果;
    } catch (...) {
        结果.状态 = 特征概念规则状态::资源失败;
        结果.相等.reset();
        结果.次序.reset();
        结果.I64绝对差.reset();
        return 结果;
    }
}

特征概念值域比较结果 概念_特征类::比较当前权威消息集合值域(const 基础持久视图& 视图,
    const 特征概念值域& 左, const 特征概念值域& 右, const 特征消息成员读取接口& 成员读取器) noexcept {
    using S = 特征概念规则状态;
    using B = 基础结构操作状态;
    using P = 新特征值保护读取状态;
    using D = 新特征值快照解码状态;
    std::shared_ptr<基础持久运行包> 会话;
    const auto 核同 = [&](特征概念值域比较结果 结果) -> 特征概念值域比较结果 {
        if (会话 && 会话->读取().get() != &视图) return {S::前提已变化};
        return 结果;
    };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::读取接口未装配};
        if (会话->读取().get() != &视图) return {S::前提已变化};

        std::optional<新特征值恢复结构读回> 值键;
        std::map<稳定编码, std::vector<稳定编码>> 已读签名;
        std::set<稳定编码> 已核成员;
        const auto 读取签名 = [&](稳定编码 值, std::vector<稳定编码>& 签名) {
            if (!有效(值)) return S::入口拒绝;
            if (const auto 已有 = 已读签名.find(值); 已有 != 已读签名.end()) {
                签名 = 已有->second;
                return S::已完成;
            }
            if (!值键) 值键 = 读取恢复特征值结构(视图);
            if (值键->状态 == P::资源失败) return S::资源失败;
            if (值键->状态 != P::已读取) return S::内部不一致;
            const auto 读回 = 视图.结构().查询完整节点结构(值);
            if (读回.状态 == B::节点不存在) return S::值不存在;
            if (读回.状态 == B::资源失败) return S::资源失败;
            if (读回.状态 != B::已完成 || !读回.结构 || 读回.结构->节点.编码 != 值)
                return S::内部不一致;
            const auto 解码 = 新_特征值类::解码特征值快照(*读回.结构, 值键->解码结构());
            if (解码.状态 == D::非本类节点) return S::材料类型不相容;
            if (解码.状态 != D::已解码 || !解码.信息 || 解码.信息->节点 != 值) return S::内部不一致;
            const auto* 材料 = std::get_if<std::vector<std::uint64_t>>(&解码.信息->材料);
            if (!材料 || 解码.信息->物理类型 != 材料物理类型::U64数组) return S::材料类型不相容;

            签名.reserve(材料->size());
            for (const auto 编码 : *材料) 签名.push_back(稳定编码{编码});
            std::sort(签名.begin(), 签名.end());
            签名.erase(std::unique(签名.begin(), 签名.end()), 签名.end());
            for (const auto 成员 : 签名) {
                if (!有效(成员)) return S::入口拒绝;
                if (已核成员.contains(成员)) continue;
                const auto 读 = 成员读取器.读取消息集合成员身份(成员);
                if (读.状态 != S::已完成) return 读.状态;
                if (读.消息节点 != 成员 || std::ranges::none_of(读.身份保护, [&](const auto& 快照) {
                        return 快照.结构.节点.编码 == 成员;
                    })) return S::内部不一致;
                已核成员.insert(成员);
            }
            已读签名.emplace(值, 签名);
            return S::已完成;
        };
        return 核同(比较消息规则签名域(左, 右, 读取签名));
    } catch (const std::bad_alloc&) { return 核同({S::资源失败}); }
    catch (const std::length_error&) { return 核同({S::资源失败}); }
    catch (...) { return 核同({S::内部不一致}); }
}

新开窗特征概念准备结果 概念_特征类::准备开窗首值所属概念(const 基础持久视图& 视图,
    const std::array<稳定编码, 9>& 类型, const std::array<特征概念定义, 9>& 预期,
    const 新开窗值准备材料& 值, const 特征消息成员读取接口& 成员, 基础节点组追加请求& 请求) const noexcept {
    using S = 新开窗特征概念准备状态;
    using B = 基础结构操作状态;
    using A = 基础节点组追加状态;
    using M = 特征概念材料物理类型;
    using V = 材料物理类型;
    using R = 特征概念值域关系;
    using 区间组 = std::vector<特征概念I64闭区间>;
    using 引用组 = std::vector<稳定编码>;
    std::shared_ptr<基础持久运行包> 会话;
    const auto 失败 = [&](S 状态) -> 新开窗特征概念准备结果 {
        return {会话 && 会话->读取().get() != &视图 ? S::前提已变化 : 状态};
    };
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::未绑定};
        if (会话->读取().get() != &视图) return {S::前提已变化};
        struct 概念键组 final {
            稳定编码 类别根, 类型字段, 类型, 材料, 单位, 比较, 聚合, 整数域, 材料域, 计数;
            稳定编码 适用范围, 定义来源, 正式整数关联;
        } 键;
        {
            std::lock_guard 锁(特征概念树互斥);
            if (恢复概念持有者 != this) return 失败(S::未绑定);
            键 = {特征概念树, 节点类型字段, 特征概念节点类型, 材料类型字段, 单位字段,
                比较规则字段, 聚合规则字段, I64值域字段, 非I64值域字段, 当前引用实例数字段,
                子类型适用存在概念字段, 子类型定义来源字段, 正式I64类型关联字段};
        }
        if (std::set<稳定编码>(类型.begin(), 类型.end()).size() != 类型.size()
            || std::ranges::any_of(类型, [](auto 节点) { return !有效(节点); })) return 失败(S::输入拒绝);

        const auto& 数据 = 视图.结构();
        const auto 值结构 = 读取恢复特征值结构(视图);
        if (值结构.状态 == 新特征值保护读取状态::资源失败) return 失败(S::资源失败);
        if (值结构.状态 != 新特征值保护读取状态::已读取) return 失败(S::结构不一致);
        const auto 值键 = 值结构.解码结构();
        const auto 读原值 = [&](稳定编码 节点) -> 新特征值信息 {
            const auto 读 = 数据.查询完整节点结构(节点);
            if (读.状态 == B::资源失败) throw S::资源失败;
            if (读.状态 != B::已完成 || !读.结构) throw S::结构不一致;
            auto 解码 = 新_特征值类::解码特征值快照(*读.结构, 值键);
            if (解码.状态 != 新特征值快照解码状态::已解码 || !解码.信息 || 解码.信息->节点 != 节点)
                throw S::结构不一致;
            return std::move(*解码.信息);
        };
        const auto 空材料 = 读原值(值.空U64);
        const auto* 空组 = std::get_if<std::vector<std::uint64_t>>(&空材料.材料);
        if (空材料.物理类型 != V::U64数组 || !空组 || !空组->empty()) return 失败(S::输入拒绝);
        std::map<稳定编码, V> 已读类型{{值.空U64, V::U64数组}};
        for (const auto& 身份 : 值.身份值) {
            if (const auto* 节点 = std::get_if<稳定编码>(&身份)) {
                const auto 文本 = 读原值(*节点);
                if (文本.物理类型 != V::UTF8字符串 || std::get<std::string>(文本.材料).empty())
                    return 失败(S::输入拒绝);
                已读类型.emplace(*节点, V::UTF8字符串);
            } else {
                const auto 槽 = std::get<基础组内节点引用>(身份).索引;
                if (槽 >= 请求.新节点组.size()) return 失败(S::输入拒绝);
                const auto& 字段 = 请求.新节点组[槽].字段组;
                const auto 有内容 = [&](稳定编码 字段键, const auto& 内容) {
                    return std::ranges::count_if(字段, [&](const auto& 项) {
                        const auto* 实际 = std::get_if<std::decay_t<decltype(内容)>>(&项.内容);
                        return 项.字段节点 == 字段键 && 实际 && *实际 == 内容;
                    }) == 1;
                };
                if (字段.size() != 3 || !有内容(值键.节点类型字段, 值键.特征值类型节点)
                    || !有内容(值键.材料物理类型字段, 基础值{static_cast<std::int64_t>(V::UTF8字符串)}))
                    return 失败(S::输入拒绝);
                const auto 正文 = std::ranges::find(字段, 值键.原始材料字段, &基础组内初始字段::字段节点);
                const auto* 内容 = 正文 == 字段.end() ? nullptr : std::get_if<基础值>(&正文->内容);
                const auto* 文本 = 内容 ? std::get_if<std::string>(&内容->材料) : nullptr;
                if (!文本 || 文本->empty()) return 失败(S::输入拒绝);
            }
        }

        const auto 取联合 = [&](稳定编码 节点) {
            auto 批 = 数据.查询节点组完整结构({节点});
            if (批.状态 == B::资源失败) throw S::资源失败;
            if (批.状态 != B::已完成 || 批.节点组.size() != 1 || !批.节点组.front().快照
                || 批.节点组.front().快照->结构.节点.编码 != 节点) throw S::结构不一致;
            return std::move(*批.节点组.front().快照);
        };
        const auto 取定义 = [&](稳定编码 节点, 稳定编码 根, const 特征概念定义& 根定义) {
            if (会话->读取().get() != &视图) throw S::前提已变化;
            auto 读 = 读取特征概念定义保护(节点);
            if (会话->读取().get() != &视图 || 读.前提已变化) throw S::前提已变化;
            if (读.状态 == B::资源失败) throw S::资源失败;
            if (读.状态 != B::已完成 || !读.信息 || 读.信息->定义.节点 != 节点
                || 读.信息->类型根 != 根 || 读.信息->实例所属特征类型 != 根) throw S::结构不一致;
            auto& 定义 = 读.信息->定义;
            if (定义.材料类型 != 根定义.材料类型 || 定义.单位 != 根定义.单位
                || 定义.比较规则 != 根定义.比较规则 || 定义.聚合规则 != 根定义.聚合规则)
                throw S::结构不一致;
            if (定义.材料类型 == M::I64标量) {
                if (!std::holds_alternative<区间组>(定义.值域)) throw S::结构不一致;
            } else if (!std::holds_alternative<特征概念全材料值域>(定义.值域)) {
                const auto* 组 = std::get_if<引用组>(&定义.值域);
                if (!组 || 组->empty()) throw S::结构不一致;
                const auto 值类型 = 定义.材料类型 == M::UTF8字符串 ? V::UTF8字符串 : V::U64数组;
                for (auto 材料 : *组) {
                    if (!已读类型.contains(材料)) 已读类型.emplace(材料, 读原值(材料).物理类型);
                    if (已读类型.at(材料) != 值类型) throw S::结构不一致;
                }
            }
            return std::move(定义.值域);
        };

        auto 候选请求 = 请求;
        基础节点组追加请求 计数请求;
        新开窗特征概念准备材料 材料{};
        const auto 保留引用 = [&](稳定编码 节点) {
            auto& 组 = 候选请求.只读预期.节点组;
            if (std::ranges::find(组, 节点, &基础节点::编码) == 组.end()) 组.push_back({节点});
        };
        const auto 增加既有计数 = [&](稳定编码 节点) {
            auto 快照 = 取联合(节点);
            const auto 同键 = [&](const auto& 字段) { return 字段.字段节点 == 键.计数; };
            const auto 字段 = std::ranges::find_if(快照.结构.字段组, 同键);
            if (字段 == 快照.结构.字段组.end() || 字段->所属节点 != 节点
                || std::find_if(std::next(字段), 快照.结构.字段组.end(), 同键) != 快照.结构.字段组.end())
                throw S::结构不一致;
            const auto* 原值 = std::get_if<基础值>(&字段->内容);
            const auto* 数 = 原值 ? std::get_if<std::int64_t>(&原值->材料) : nullptr;
            if (!数 || *数 < 0 || *数 == (std::numeric_limits<std::int64_t>::max)()) throw S::结构不一致;
            计数请求.替换字段组.push_back({字段->编码, 基础值{*数 + 1}});
            计数请求.预期联合节点组.push_back(std::move(快照));
            保留引用(节点);
        };

        for (std::size_t i = 0; i < 类型.size(); ++i) {
            const auto 根 = 类型[i];
            const auto& 规则 = 预期[i];
            const auto 父边 = 数据.查询目标关系(根, 基础外部关系类型::父子);
            if (父边.size() != 1 || 父边.front().源节点 != 键.类别根 || 父边.front().角色或顺序 != 0)
                throw S::结构不一致;
            auto 根域 = 取定义(根, 根, 规则);
            if (根域 != 规则.值域) throw S::结构不一致;
            if (i == 3 || i == 5) {
                材料.最终概念[i] = 根;
                增加既有计数(根);
                continue;
            }
            const bool 整数 = 规则.材料类型 == M::I64标量;
            const bool 消息 = 规则.比较规则 == 特征概念比较规则::消息集合身份判等;
            const auto 原值引用 = i < 2 ? 值.身份值[i] : decltype(值.身份值)::value_type{值.空U64};
            const auto* 既有值 = std::get_if<稳定编码>(&原值引用);
            特征概念值域 首域 = 整数 ? 特征概念值域{区间组{{0, 0}}}
                : 特征概念值域{既有值 ? 引用组{*既有值} : 引用组{}};
            const auto 比较域 = [&](const 特征概念值域& 左, const 特征概念值域& 右) {
                if (消息) {
                    const auto 关系 = 比较当前权威消息集合值域(视图, 左, 右, 成员);
                    if (关系.状态 == 特征概念规则状态::前提已变化) throw S::前提已变化;
                    if (关系.状态 == 特征概念规则状态::资源失败) throw S::资源失败;
                    if (关系.状态 == 特征概念规则状态::读取接口未装配) throw S::未绑定;
                    if (关系.状态 != 特征概念规则状态::已完成 || !关系.关系) throw S::结构不一致;
                    return *关系.关系;
                }
                if (左 == 右) return R::相等;
                if (整数) return I64值域包含(std::get<区间组>(左), std::get<区间组>(右)) ? R::左包含右 : R::分离;
                if (std::holds_alternative<特征概念全材料值域>(左)) return R::左包含右;
                if (std::holds_alternative<特征概念全材料值域>(右)) return R::右包含左;
                const auto& a = std::get<引用组>(左);
                const auto& b = std::get<引用组>(右);
                return std::includes(a.begin(), a.end(), b.begin(), b.end()) ? R::左包含右 : R::分离;
            };
            struct 概念候选 final {
                稳定编码 节点;
                特征概念值域 域;
                std::optional<std::size_t> 父;
            };
            std::vector<概念候选> 组{{根, std::move(根域), {}}};
            std::set<稳定编码> 已见{根};
            std::optional<std::size_t> 准确;
            std::vector<std::size_t> 最小尺度项;
            auto 最小尺度 = (std::numeric_limits<std::uint64_t>::max)();
            for (std::size_t j = 0; j < 组.size(); ++j) {
                const auto 节点 = 组[j].节点;
                const auto 关系 = 整数 || 既有值 ? 比较域(组[j].域, 首域) : j == 0 ? R::左包含右 : R::分离;
                if (关系 == R::相等) {
                    if (准确) throw S::匹配冲突;
                    准确 = j;
                } else if (关系 == R::左包含右) {
                    auto 尺度 = (std::numeric_limits<std::uint64_t>::max)();
                    if (整数) {
                        const auto 宽度 = I64命中区间宽度(std::get<区间组>(组[j].域), 0);
                        if (!宽度) throw S::结构不一致;
                        尺度 = *宽度;
                    } else if (const auto* 引用 = std::get_if<引用组>(&组[j].域)) 尺度 = 引用->size();
                    if (尺度 < 最小尺度) { 最小尺度 = 尺度; 最小尺度项.clear(); }
                    if (尺度 == 最小尺度) 最小尺度项.push_back(j);
                }
                for (const auto& 边 : 数据.查询源关系(节点, 基础外部关系类型::父子)) {
                    if (边.角色或顺序 != 0 || !有效(边.目标节点) || !已见.insert(边.目标节点).second)
                        throw S::结构不一致;
                    const auto 反向 = 数据.查询目标关系(边.目标节点, 基础外部关系类型::父子);
                    if (反向.size() != 1 || 反向.front() != 边) throw S::结构不一致;
                    const auto 适用 = 数据.查询字段(边.目标节点, 键.适用范围);
                    const auto 来源 = 数据.查询字段(边.目标节点, 键.定义来源);
                    if (!适用.empty() || !来源.empty()) {
                        if (!整数 || 适用.size() != 1 || 来源.size() != 1
                            || !读取唯一节点字段(边.目标节点, 键.适用范围, 数据)
                            || !读取唯一节点字段(边.目标节点, 键.定义来源, 数据)
                            || !读取唯一节点字段(根, 键.正式整数关联, 数据)) throw S::结构不一致;
                        continue;
                    }
                    auto 子域 = 取定义(边.目标节点, 根, 规则);
                    if (比较域(组[j].域, 子域) != R::左包含右) throw S::结构不一致;
                    组.push_back({边.目标节点, std::move(子域), j});
                }
            }
            if (准确) {
                const auto 节点 = 组[*准确].节点;
                材料.最终概念[i] = 节点;
                增加既有计数(节点);
                continue;
            }
            std::vector<std::size_t> 同级候选;
            for (auto j : 最小尺度项) {
                const auto 有后代 = std::ranges::any_of(最小尺度项, [&](std::size_t k) {
                    for (auto 父 = 组[k].父; 父; 父 = 组[*父].父) if (*父 == j) return true;
                    return false;
                });
                if (!有后代) 同级候选.push_back(j);
            }
            std::optional<稳定编码> 上位;
            for (auto j : 同级候选) {
                if (std::ranges::any_of(同级候选, [&](std::size_t k) {
                        return j != k && 比较域(组[j].域, 组[k].域) == R::左包含右;
                    })) continue;
                if (上位) throw S::匹配冲突;
                上位 = 组[j].节点;
            }
            if (!上位) throw S::结构不一致;

            const 基础组内节点引用 槽{候选请求.新节点组.size()};
            基础组内新节点 新概念{{{键.类型字段, 键.类型},
                {键.材料, 基础值{static_cast<std::int64_t>(规则.材料类型)}},
                {键.比较, 基础值{static_cast<std::int64_t>(规则.比较规则)}},
                {键.聚合, 基础值{static_cast<std::int64_t>(规则.聚合规则)}},
                {键.计数, 基础值{std::int64_t{1}}}}};
            if (整数) 新概念.字段组.push_back({键.整数域, 基础值{std::vector<std::int64_t>{0, 0}}});
            else 新概念.字段组.push_back({键.材料域, std::visit([](auto x) -> 基础组内字段内容 { return x; }, 原值引用)});
            if (规则.单位) { 新概念.字段组.push_back({键.单位, *规则.单位}); 保留引用(*规则.单位); }
            if (!整数 && 既有值) 保留引用(*既有值);
            保留引用(键.类型);
            保留引用(*上位);
            // 底座要求本片段明确持有既有父边端点。
            if (std::ranges::find(候选请求.窄关系端点组, *上位) == 候选请求.窄关系端点组.end())
                候选请求.窄关系端点组.push_back(*上位);
            候选请求.新节点组.push_back(std::move(新概念));
            候选请求.追加外部关系组.push_back({*上位, 槽, 基础外部关系类型::父子, 0});
            材料.最终概念[i] = 槽;
        }

        auto 封存 = 会话->封存追加(计数请求);
        if (封存.状态 == A::资源失败) return 失败(S::资源失败);
        if (封存.状态 != A::已完成 || !封存.片段) return 失败(S::结构不一致);
        材料.既有计数 = std::move(封存.片段);
        std::lock_guard 锁(特征概念树互斥);
        if (恢复概念持有者 != this || 会话->读取().get() != &视图) return {S::前提已变化};
        std::swap(请求, 候选请求);
        return {S::已准备, std::move(材料)};
    } catch (S 状态) { return 失败(状态); }
    catch (const std::bad_alloc&) { return 失败(S::资源失败); }
    catch (const std::length_error&) { return 失败(S::资源失败); }
    catch (...) { return 失败(S::结构不一致); }
}

namespace {
using 正文概念候选状态 = 基础持久状态;
using 正文概念节点组 = std::vector<稳定编码>;

class 首次正文概念候选读取 final {
public:
    首次正文概念候选读取(const 基础持久运行包& 会话, const 基础持久视图& 视图,
        const 基础持久追加候选& 候选) : 会话_(会话), 视图_(视图), 候选_(候选) {}

    const 基础联合节点快照& 原(稳定编码 节点) {
        if (const auto 项 = 原节点_.find(节点); 项 != 原节点_.end()) return 项->second;
        return 原节点_.emplace(节点, 取节点(视图_.结构().查询节点组完整结构({节点}), 节点)).first->second;
    }

    const 基础联合节点快照& 实际(稳定编码 节点) {
        if (const auto 项 = 候选节点_.find(节点); 项 != 候选节点_.end()) return 项->second;
        auto [状态, 批] = 会话_.读取候选节点组(候选_, {节点});
        if (状态 == 正文概念候选状态::资源失败) throw 状态;
        if (状态 != 正文概念候选状态::已读取) throw 正文概念候选状态::结构冲突;
        return 候选节点_.emplace(节点, 取节点(std::move(批), 节点)).first->second;
    }

    void 清除候选缓存() { 候选节点_.clear(); }

private:
    static 基础联合节点快照 取节点(基础联合节点查询结果&& 批, 稳定编码 节点) {
        using B = 基础结构操作状态;
        if (批.状态 == B::资源失败) throw 正文概念候选状态::资源失败;
        if (批.状态 != B::已完成 || 批.节点组.size() != 1 || 批.节点组[0].查询节点 != 节点
            || !批.节点组[0].快照 || 批.节点组[0].快照->结构.节点.编码 != 节点)
            throw 正文概念候选状态::结构冲突;
        return std::move(*批.节点组[0].快照);
    }
    const 基础持久运行包& 会话_;
    const 基础持久视图& 视图_;
    const 基础持久追加候选& 候选_;
    std::map<稳定编码, 基础联合节点快照> 原节点_, 候选节点_;
};

const 基础字段关系* 首次正文概念字段(const 基础联合节点快照& 快照, 稳定编码 键) {
    const 基础字段关系* 结果 = nullptr;
    for (const auto& 字段 : 快照.结构.字段组) {
        if (字段.字段节点 != 键) continue;
        if (结果 || !有效(字段.编码) || 字段.所属节点 != 快照.结构.节点.编码)
            throw 正文概念候选状态::结构冲突;
        结果 = &字段;
    }
    return 结果;
}

std::pair<稳定编码, std::int64_t> 首次正文概念计数(const 基础联合节点快照& 快照) {
    const auto* 字段 = 首次正文概念字段(快照, 当前引用实例数字段);
    const auto* 值 = 字段 ? std::get_if<基础值>(&字段->内容) : nullptr;
    const auto* 数 = 值 ? std::get_if<std::int64_t>(&值->材料) : nullptr;
    if (!数 || *数 < 0) throw 正文概念候选状态::结构冲突;
    return {字段->编码, *数};
}

const 基础外部关系& 首次正文概念父边(const 基础联合节点快照& 子, const 基础联合节点快照& 父) {
    const 基础外部关系* 父边 = nullptr;
    for (const auto& 边 : 子.入向外部关系组) {
        if (边.类型 != 基础外部关系类型::父子) continue;
        if (父边 || !有效(边.编码) || 边.角色或顺序 != 0 || 边.源节点 != 父.结构.节点.编码
            || 边.目标节点 != 子.结构.节点.编码) throw 正文概念候选状态::结构冲突;
        父边 = &边;
    }
    if (!父边 || std::ranges::count(父.出向外部关系组, *父边) != 1) throw 正文概念候选状态::结构冲突;
    return *父边;
}

void 核首次正文具体概念(首次正文概念候选读取& 读, const 新候选首次正文具体概念材料& 概念,
    std::int64_t 类型计数) {
    using S = 正文概念候选状态;
    if (!有效(概念.类型根) || !有效(概念.正文值) || !有效(概念.具体概念)
        || !有效(概念.具体概念父) || 概念.具体概念 == 概念.类型根
        || 概念.原类型引用数 <= 0 || 概念.具体概念采用前引用数 < 0
        || 概念.具体概念采用前引用数 == (std::numeric_limits<std::int64_t>::max)()
        || 概念.具体概念采用后引用数 != 概念.具体概念采用前引用数 + 1)
        throw S::结构冲突;
    const auto& 原根 = 读.原(概念.类型根);
    const auto& 根 = 读.实际(概念.类型根);
    const auto& 具体 = 读.实际(概念.具体概念);
    const auto& 父 = 读.实际(概念.具体概念父);
    const auto [原根字段, 原根数] = 首次正文概念计数(原根);
    const auto [根字段, 根数] = 首次正文概念计数(根);
    const auto [具体字段, 具体数] = 首次正文概念计数(具体);
    if (根字段 != 原根字段 || 原根数 != 概念.原类型引用数 || 根数 != 类型计数
        || 具体数 != 概念.具体概念采用后引用数) throw S::结构冲突;
    (void)首次正文概念父边(根, 读.实际(特征概念树));
    const auto& 实际父边 = 首次正文概念父边(具体, 父);
    const auto* 域 = 首次正文概念字段(具体, 非I64值域字段);
    if (!域 || 域->内容 != 基础字段内容{概念.正文值} || 首次正文概念字段(具体, 全材料值域字段))
        throw S::结构冲突;
    for (const auto 键 : {节点类型字段, 材料类型字段, 单位字段, 比较规则字段, 聚合规则字段}) {
        const auto* 根值 = 首次正文概念字段(根, 键);
        const auto* 具体值 = 首次正文概念字段(具体, 键);
        if ((!根值 && (键 != 单位字段 || 具体值)) || (根值 && (!具体值 || 具体值->内容 != 根值->内容)))
            throw S::结构冲突;
    }
    if (概念.新概念凭据) {
        const auto 单位数 = 首次正文概念字段(具体, 单位字段) ? 1u : 0u;
        if (概念.新概念凭据->编码() != 概念.具体概念 || 概念.具体概念采用前引用数 != 0
            || 具体.结构.字段组.size() != 6 + 单位数 || !具体.出向外部关系组.empty())
            throw S::结构冲突;
    } else {
        const auto& 原 = 读.原(概念.具体概念);
        const auto [原计数关系, 原计数] = 首次正文概念计数(原);
        if (具体字段 != 原计数关系 || 原计数 != 概念.具体概念采用前引用数
            || 首次正文概念父边(原, 读.原(概念.具体概念父)) != 实际父边
            || 具体.结构.字段组.size() != 原.结构.字段组.size()) throw S::结构冲突;
        for (const auto& 字段 : 原.结构.字段组)
            if (字段.编码 != 原计数关系
                && std::ranges::find(具体.结构.字段组, 字段) == 具体.结构.字段组.end())
                throw S::结构冲突;
    }
}
} // namespace

新候选首次正文具体概念结果 概念_特征类::采用候选首次正文具体概念(
    const std::shared_ptr<const 基础持久视图>& 原视图, 基础持久追加候选& 候选,
    稳定编码 类型根, const std::variant<稳定编码, 基础候选节点凭据>& 正文值) const noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    using A = 基础节点组追加状态;
    using M = 特征概念材料物理类型;
    using C = 特征概念比较规则;
    using G = 特征概念聚合规则;
    using V = 材料物理类型;
    if (!原视图 || !有效(类型根)) return {S::入口拒绝};
    const auto* 正文凭据 = std::get_if<基础候选节点凭据>(&正文值);
    const auto 正文 = 正文凭据 ? 正文凭据->编码() : std::get<稳定编码>(正文值);
    if (!有效(正文)) return {S::入口拒绝};
    std::shared_ptr<基础持久运行包> 会话;
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::入口拒绝};
        std::lock_guard 锁(特征概念树互斥);
        if (恢复概念持有者 != this) return {S::入口拒绝};
        const auto 核候选 = [&] {
            const auto 状态 = 会话->核验候选基线(候选, 原视图);
            if (状态 != S::已读取) throw 状态;
        };
        核候选();
        首次正文概念候选读取 读(*会话, *原视图, 候选);
        const auto 值结构 = 读取恢复特征值结构(*原视图);
        if (值结构.状态 == 新特征值保护读取状态::资源失败) throw S::资源失败;
        if (值结构.状态 != 新特征值保护读取状态::已读取) throw S::结构冲突;
        const auto 解码正文 = [&](const 基础联合节点快照& 快照) {
            auto 值 = 新_特征值类::解码特征值快照(快照.结构, 值结构.解码结构());
            if (快照.结构.字段组.size() != 3 || 值.状态 != 新特征值快照解码状态::已解码 || !值.信息
                || 值.信息->节点 != 快照.结构.节点.编码 || 值.信息->物理类型 != V::UTF8字符串)
                throw S::结构冲突;
            auto* 文本 = std::get_if<std::string>(&值.信息->材料);
            if (!文本 || 文本->empty()) throw S::结构冲突;
            return std::move(*文本);
        };
        const auto 正文材料 = 解码正文(读.实际(正文));
        if (!正文凭据 && 读.原(正文).结构.字段组 != 读.实际(正文).结构.字段组) throw S::结构冲突;
        const auto 取定义 = [&](稳定编码 节点) {
            auto 定义 = 读取特征概念定义保护(节点);
            核候选();
            if (定义.前提已变化) throw S::前提已变化;
            if (定义.状态 == B::资源失败) throw S::资源失败;
            if (定义.状态 != B::已完成 || !定义.信息 || 定义.信息->定义.节点 != 节点
                || 定义.信息->类型根 != 类型根 || 定义.信息->实例所属特征类型 != 类型根)
                throw S::结构冲突;
            for (const auto& 快照 : 定义.预期节点组)
                if (!信息定义快照相同(快照, 读.原(快照.结构.节点.编码))) throw S::前提已变化;
            auto& 数据 = 定义.信息->定义;
            if (数据.材料类型 != M::UTF8字符串 || 数据.比较规则 != C::完整材料精确
                || 数据.聚合规则 != G::完整材料精确集合) throw S::结构冲突;
            return std::move(数据);
        };
        const auto 根定义 = 取定义(类型根);
        if (!std::holds_alternative<特征概念全材料值域>(根定义.值域)) throw S::结构冲突;
        const auto 根计数 = 首次正文概念计数(读.原(类型根)).second;
        if (根计数 <= 0) throw S::结构冲突;
        struct 结点 final { 稳定编码 编码, 父; std::optional<正文概念节点组> 域; };
        std::vector<结点> 树{{类型根, 特征概念树, {}}};
        std::set<稳定编码> 已见{类型根};
        std::map<稳定编码, std::string> 文本缓存;
        std::map<std::string_view, 稳定编码> 材料编码;
        材料编码.emplace(std::string_view{正文材料}, 正文);
        std::optional<std::size_t> 准确;
        std::vector<std::size_t> 覆盖{0};
        for (std::size_t i = 0; i < 树.size(); ++i) {
            const auto 编码 = 树[i].编码, 父 = 树[i].父;
            const auto& 快照 = 读.原(编码);
            if (!信息定义快照相同(快照, 读.实际(编码))) throw S::结构冲突;
            (void)首次正文概念父边(快照, 读.原(父));
            for (const auto& 边 : 快照.出向外部关系组) {
                if (边.类型 != 基础外部关系类型::父子) continue;
                if (边.角色或顺序 != 0 || 边.源节点 != 编码 || !有效(边.目标节点)
                    || !已见.insert(边.目标节点).second) throw S::结构冲突;
                auto 子定义 = 取定义(边.目标节点);
                auto* 子域 = std::get_if<正文概念节点组>(&子定义.值域);
                if (!子域 || 子域->empty() || 子定义.单位 != 根定义.单位) throw S::结构冲突;
                const auto& 父域 = 树[i].域;
                if (父域 && (父域->size() <= 子域->size()
                    || !std::includes(父域->begin(), 父域->end(), 子域->begin(), 子域->end()))) throw S::结构冲突;
                for (const auto 值 : *子域) {
                    if (文本缓存.contains(值)) continue;
                    const auto& 原 = 读.原(值);
                    if (原.结构.字段组 != 读.实际(值).结构.字段组) throw S::结构冲突;
                    const auto 项 = 文本缓存.emplace(值, 解码正文(原)).first;
                    const auto [等值, 新增] = 材料编码.emplace(std::string_view{项->second}, 值);
                    if (!新增 && 等值->second != 值) throw S::结构冲突;
                }
                const auto 子索引 = 树.size();
                if (std::binary_search(子域->begin(), 子域->end(), 正文)) {
                    if (子域->size() == 1) {
                        if (准确) throw S::结构冲突;
                        准确 = 子索引;
                    } else 覆盖.push_back(子索引);
                }
                树.push_back({边.目标节点, 编码, std::move(*子域)});
            }
        }

        新候选首次正文具体概念材料 结果{类型根, 正文, {}, {}, 根计数, 0, 1, {}};
        基础节点组追加请求 请求;
        std::span<const 基础候选节点凭据> 凭据;
        if (准确) {
            if (正文凭据) throw S::结构冲突;
            结果.具体概念 = 树[*准确].编码;
            结果.具体概念父 = 树[*准确].父;
            const auto& 实际 = 读.实际(结果.具体概念);
            const auto [关系, 数] = 首次正文概念计数(实际);
            if (数 == (std::numeric_limits<std::int64_t>::max)()) throw S::结构冲突;
            结果.具体概念采用前引用数 = 数;
            结果.具体概念采用后引用数 = 数 + 1;
            请求.预期联合节点组.push_back(实际);
            请求.替换字段组.push_back({关系, 基础值{数 + 1}});
        } else {
            std::optional<std::size_t> 唯一父;
            for (const auto 项 : 覆盖) {
                const auto& 域 = 树[项].域;
                const bool 有更小 = std::ranges::any_of(覆盖, [&](std::size_t 其它) {
                    const auto& 其它域 = 树[其它].域;
                    return 其它域 && (!域 || (其它域->size() < 域->size()
                        && std::includes(域->begin(), 域->end(), 其它域->begin(), 其它域->end())));
                });
                if (有更小) continue;
                if (唯一父) throw S::结构冲突;
                唯一父 = 项;
            }
            if (!唯一父) throw S::结构冲突;
            结果.具体概念父 = 树[*唯一父].编码;
            基础组内新节点 具体{{{节点类型字段, 特征概念节点类型},
                {材料类型字段, 基础值{static_cast<std::int64_t>(根定义.材料类型)}},
                {比较规则字段, 基础值{static_cast<std::int64_t>(根定义.比较规则)}},
                {聚合规则字段, 基础值{static_cast<std::int64_t>(根定义.聚合规则)}},
                {非I64值域字段, 正文}, {当前引用实例数字段, 基础值{std::int64_t{1}}}}};
            if (根定义.单位) 具体.字段组.push_back({单位字段, *根定义.单位});
            请求.新节点组.push_back(std::move(具体));
            请求.预期联合节点组.push_back(读.实际(结果.具体概念父));
            请求.预期联合节点组.push_back(读.实际(正文));
            请求.追加外部关系组.push_back({结果.具体概念父, 基础组内节点引用{0}, 基础外部关系类型::父子, 0});
            if (正文凭据) 凭据 = std::span{正文凭据, 1};
        }
        核候选();
        auto [封存, 片段] = 会话->封存候选片段(候选, 请求, 凭据);
        if (封存 == A::资源失败) throw S::资源失败;
        if (封存 != A::已完成 || !片段) throw S::结构冲突;
        const auto 应用 = 会话->追加候选阶段(候选, std::span{&*片段, 1});
        if (应用 == A::资源失败) throw S::资源失败;
        if (应用 != A::已完成) throw S::结构冲突;
        if (!准确) {
            auto [状态, 实际] = 会话->读取候选新节点(候选, *片段, 0);
            if (状态 == A::资源失败) throw S::资源失败;
            if (状态 != A::已完成 || !实际 || !有效(实际->编码())) throw S::结构冲突;
            结果.具体概念 = 实际->编码();
            结果.新概念凭据 = std::move(实际);
        }
        读.清除候选缓存();
        核首次正文具体概念(读, 结果, 根计数);
        if (解码正文(读.实际(正文)) != 正文材料) throw S::结构冲突;
        核候选();
        return {S::已读取, std::move(结果)};
    } catch (S 状态) { return {会话 && 会话->读取() != 原视图 ? S::前提已变化 : 状态}; }
    catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::结构冲突}; }
}

新候选首次正文封存结果 概念_特征类::封存候选首次正文类型引用减少(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选首次正文具体概念材料& 概念) const noexcept {
    using S = 基础持久状态;
    using A = 基础节点组追加状态;
    if (!原视图 || 概念.原类型引用数 <= 0) return {S::入口拒绝};
    std::shared_ptr<基础持久运行包> 会话;
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::入口拒绝};
        std::lock_guard 锁(特征概念树互斥);
        if (恢复概念持有者 != this) return {S::入口拒绝};
        const auto 核验 = 会话->核验候选基线(候选, 原视图);
        if (核验 != S::已读取) return {核验};
        首次正文概念候选读取 读(*会话, *原视图, 候选);
        核首次正文具体概念(读, 概念, 概念.原类型引用数);
        const auto& 根 = 读.实际(概念.类型根);
        const auto [关系, 当前] = 首次正文概念计数(根);
        基础节点组追加请求 请求;
        请求.预期联合节点组.push_back(根);
        请求.替换字段组.push_back({关系, 基础值{当前 - 1}});
        auto [封存, 片段] = 会话->封存候选片段(候选, 请求);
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

基础持久状态 概念_特征类::读取候选首次正文概念绑定计数(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选首次正文具体概念材料& 概念) const noexcept {
    using S = 基础持久状态;
    if (!原视图 || 概念.原类型引用数 <= 0) return S::入口拒绝;
    std::shared_ptr<基础持久运行包> 会话;
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return S::入口拒绝;
        std::lock_guard 锁(特征概念树互斥);
        if (恢复概念持有者 != this) return S::入口拒绝;
        const auto 核验 = 会话->核验候选基线(候选, 原视图);
        if (核验 != S::已读取) return 核验;
        首次正文概念候选读取 读(*会话, *原视图, 候选);
        核首次正文具体概念(读, 概念, 概念.原类型引用数 - 1);
        return 会话->核验候选基线(候选, 原视图);
    } catch (S 状态) { return 会话 && 会话->读取() != 原视图 ? S::前提已变化 : 状态; }
    catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::结构冲突; }
}

namespace {
using 数量概念区间组 = std::vector<特征概念I64闭区间>;
constexpr std::array<特征概念I64闭区间, 3> 首次数量概念区间{{{0, 1}, {0, 0}, {1, 1}}};

const 基础字段关系& 读取正规数量域字段(const 基础联合节点快照& 项) {
    using S = 基础持久状态;
    const auto 有值 = [&](稳定编码 键, const 基础字段内容& 预期) {
        const auto* 字段 = 首次正文概念字段(项, 键);
        return 字段 && 字段->内容 == 预期;
    };
    const auto* 域 = 首次正文概念字段(项, I64值域字段);
    if (!域 || !有值(节点类型字段, 特征概念节点类型)
        || !有值(材料类型字段, 基础值{static_cast<std::int64_t>(特征概念材料物理类型::I64标量)})
        || !有值(比较规则字段, 基础值{static_cast<std::int64_t>(特征概念比较规则::I64数值)})
        || !有值(聚合规则字段, 基础值{static_cast<std::int64_t>(特征概念聚合规则::I64连续值归组)})
        || 首次正文概念字段(项, 单位字段)) throw S::结构冲突;
    return *域;
}

void 核首次接收数量概念读回(首次正文概念候选读取& 读,
    const 新候选首次数量概念输入& 输入, const 新候选首次数量概念材料& 概念) {
    using S = 基础持久状态;
    const auto& 组 = 概念.具体概念组;
    if (概念.类型根 != 输入.类型根 || 概念.原零概念 != 输入.原零概念
        || 概念.原位扩大 != (组[0].节点 == 输入.原零概念)
        || (!概念.原位扩大 && 组[1].节点 != 输入.原零概念)) throw S::结构冲突;
    std::set<稳定编码> 身份;
    for (std::size_t i = 0; i < 组.size(); ++i) {
        const auto& 计划 = 组[i];
        const auto 节点 = 计划.节点;
        if (!有效(节点) || !有效(计划.直属概念父) || 节点 == 输入.类型根 || !身份.insert(节点).second)
            throw S::结构冲突;
        const auto& 实际 = 读.实际(节点);
        const auto& 父边 = 首次正文概念父边(实际, 读.实际(计划.直属概念父));
        const auto& 域 = 读取正规数量域字段(实际);
        const auto 区间 = 首次数量概念区间[i];
        if (域.内容 != 基础字段内容{基础值{std::vector<std::int64_t>{区间.下界, 区间.上界}}})
            throw S::结构冲突;
        const auto [计数字段, 计数] = 首次正文概念计数(实际);
        const bool 净零 = 节点 == 输入.原零概念;
        if (计划.原引用数 < 0 || (净零 && 计划.原引用数 == 0)
            || (!净零 && 计划.原引用数 == (std::numeric_limits<std::int64_t>::max)())
            || 计数 != 计划.最终引用数 || 计数 != 计划.原引用数 + (净零 ? 0 : 1))
            throw S::结构冲突;
        if (计划.新节点凭据) {
            if (i == 0 || 净零 || 计划.新节点凭据->编码() != 节点 || 计划.原引用数 != 0
                || 实际.结构.字段组.size() != 6 || !实际.出向外部关系组.empty()) throw S::结构冲突;
            continue;
        }
        const auto& 原 = 读.原(节点);
        const auto [原计数字段, 原数] = 首次正文概念计数(原);
        if (原计数字段 != 计数字段 || 原数 != 计划.原引用数
            || 读取正规数量域字段(原).编码 != 域.编码
            || 首次正文概念父边(原, 读.原(计划.直属概念父)) != 父边
            || 实际.结构.字段组.size() != 原.结构.字段组.size()) throw S::结构冲突;
        for (const auto& 字段 : 原.结构.字段组) {
            if (字段.编码 == 计数字段 || (概念.原位扩大 && i == 0 && 字段.编码 == 域.编码)) continue;
            if (std::ranges::find(实际.结构.字段组, 字段) == 实际.结构.字段组.end()) throw S::结构冲突;
        }
    }
}
} // namespace

新候选首次数量概念结果 概念_特征类::采用候选首次接收数量概念(
    const std::shared_ptr<const 基础持久视图>& 原视图, 基础持久追加候选& 候选,
    const 新候选首次数量概念输入& 输入) const noexcept {
    using S = 基础持久状态;
    using B = 基础结构操作状态;
    using A = 基础节点组追加状态;
    if (!原视图 || !有效(输入.类型根) || !有效(输入.原零概念) || 输入.类型根 == 输入.原零概念
        || !有效(输入.父特征) || !有效(输入.窗口) || !有效(输入.原父特征概念关系)
        || !有效(输入.本窗数量EC项概念关系) || 输入.原父特征概念关系 == 输入.本窗数量EC项概念关系)
        return {S::入口拒绝};
    std::shared_ptr<基础持久运行包> 会话;
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::入口拒绝};
        std::lock_guard 锁(特征概念树互斥);
        if (恢复概念持有者 != this) return {S::入口拒绝};
        const auto 核候选 = [&] {
            const auto 状态 = 会话->核验候选基线(候选, 原视图);
            if (状态 != S::已读取) throw 状态;
        };
        const auto 待接续 = [&]() -> 新候选首次数量概念结果 {
            核候选();
            return {S::已读取, true, {}};
        };
        核候选();
        首次正文概念候选读取 读(*会话, *原视图, 候选);
        struct 概念项 final { 稳定编码 父; 数量概念区间组 域; };
        std::map<稳定编码, 概念项> 树;
        std::vector<std::pair<稳定编码, 稳定编码>> 待查{{输入.类型根, 特征概念树}};
        std::set<稳定编码> 已见{输入.类型根}, 限定父;
        for (std::size_t i = 0; i < 待查.size(); ++i) {
            const auto [节点, 父] = 待查[i];
            const auto& 原 = 读.原(节点);
            if (!信息定义快照相同(原, 读.实际(节点))) throw S::结构冲突;
            (void)首次正文概念父边(原, 读.原(父));
            const auto* 限定 = 首次正文概念字段(原, 子类型适用存在概念字段);
            const auto* 来源 = 首次正文概念字段(原, 子类型定义来源字段);
            if (限定 || 来源) {
                if (节点 == 输入.类型根 || !限定 || !来源
                    || !首次正文概念字段(读.原(输入.类型根), 正式I64类型关联字段)) throw S::结构冲突;
                限定父.insert(父);
                continue;
            }
            auto 定义 = 读取特征概念定义保护(节点);
            核候选();
            if (定义.前提已变化) throw S::前提已变化;
            if (定义.状态 == B::资源失败) throw S::资源失败;
            if (定义.状态 != B::已完成 || !定义.信息 || 定义.信息->定义.节点 != 节点
                || 定义.信息->类型根 != 输入.类型根 || 定义.信息->实例所属特征类型 != 输入.类型根)
                throw S::结构冲突;
            for (const auto& 快照 : 定义.预期节点组)
                if (!信息定义快照相同(快照, 读.原(快照.结构.节点.编码))) throw S::前提已变化;
            (void)读取正规数量域字段(原);
            const auto* 域 = std::get_if<数量概念区间组>(&定义.信息->定义.值域);
            if (!域 || 域->empty()) throw S::结构冲突;
            auto 规范 = *域;
            if (!规范化I64区间组(规范) || 规范 != *域) throw S::结构冲突;
            if (节点 == 输入.类型根) {
                if (*域 != 数量概念区间组{{0, (std::numeric_limits<std::int64_t>::max)()}}) throw S::结构冲突;
            } else if (*域 == 树.at(父).域 || !I64值域包含(树.at(父).域, *域)) throw S::结构冲突;
            树.emplace(节点, 概念项{父, std::move(规范)});
            for (const auto& 边 : 原.出向外部关系组) {
                if (边.类型 != 基础外部关系类型::父子) continue;
                if (!有效(边.目标节点) || 边.源节点 != 节点 || 边.角色或顺序 != 0
                    || !已见.insert(边.目标节点).second) throw S::结构冲突;
                待查.emplace_back(边.目标节点, 节点);
            }
        }
        const 数量概念区间组 父域{首次数量概念区间[0]};
        const 数量概念区间组 零域{首次数量概念区间[1]};
        const auto 原零 = 树.find(输入.原零概念);
        if (原零 == 树.end() || 原零->second.域 != 零域) throw S::结构冲突;
        const auto& 原快照 = 读.原(输入.原零概念);
        const auto 有入向 = [&](稳定编码 关系, std::optional<稳定编码> 主体) {
            return std::ranges::count_if(原快照.入向字段组, [&](const auto& 项) {
                return 项.编码 == 关系 && (!主体 || 项.所属节点 == *主体)
                    && 项.内容 == 基础字段内容{输入.原零概念};
            }) == 1;
        };
        if (!有入向(输入.原父特征概念关系, 输入.父特征) || !有入向(输入.本窗数量EC项概念关系, {}))
            throw S::结构冲突;
        const auto 零计数 = 首次正文概念计数(原快照).second;
        if (零计数 <= 0) throw S::结构冲突;
        const auto 查准确 = [&](const 数量概念区间组& 域) {
            稳定编码 准确{};
            for (const auto& [节点, 项] : 树) {
                if (项.域 != 域) continue;
                if (有效(准确)) throw S::结构冲突;
                准确 = 节点;
            }
            return 准确;
        };
        const auto 查严格父 = [&](const 数量概念区间组& 域) {
            std::vector<稳定编码> 覆盖;
            for (const auto& [节点, 项] : 树)
                if (项.域 != 域 && I64值域包含(项.域, 域)) 覆盖.push_back(节点);
            稳定编码 父{};
            for (const auto 节点 : 覆盖) {
                if (std::ranges::any_of(覆盖, [&](稳定编码 其它) {
                    return 树.at(节点).域 != 树.at(其它).域 && I64值域包含(树.at(节点).域, 树.at(其它).域);
                })) continue;
                if (有效(父)) throw S::结构冲突;
                父 = 节点;
            }
            if (!有效(父)) throw S::结构冲突;
            return 父;
        };

        基础节点组追加请求 请求;
        std::set<稳定编码> 已保护;
        const auto 保护 = [&](稳定编码 节点) {
            if (已保护.insert(节点).second) 请求.预期联合节点组.push_back(读.实际(节点));
        };
        const auto 已有父概念 = 查准确(父域);
        if (查准确(零域) != 输入.原零概念) throw S::结构冲突;
        新候选首次数量概念材料 结果{输入.类型根, 输入.原零概念, !有效(已有父概念), {}};
        const auto 最终父概念 = 结果.原位扩大 ? 输入.原零概念 : 已有父概念;
        const auto 原零父 = 原零->second.父;
        if (结果.原位扩大) {
            if (零计数 != 1 || 原快照.结构.字段组.size() != 6 || 限定父.contains(原零父)) return 待接续();
            const auto& 原父边 = 首次正文概念父边(原快照, 读.原(原零父));
            std::vector<稳定编码> 字段组;
            for (const auto& 项 : 原快照.结构.字段组) 字段组.push_back(项.编码);
            const auto 闭包 = 原视图->结构().检查节点结构引用闭包({输入.原零概念}, 字段组,
                {原父边.编码}, {输入.原父特征概念关系, 输入.本窗数量EC项概念关系});
            if (闭包 == B::资源失败) throw S::资源失败;
            if (闭包 == B::引用仍存在) return 待接续();
            if (闭包 != B::已完成) throw S::结构冲突;
            if (查严格父(父域) != 原零父) return 待接续();
            for (const auto& [节点, 项] : 树)
                if (节点 != 输入.原零概念 && 项.父 == 原零父
                    && (I64值域包含(父域, 项.域) || I64值域包含(项.域, 父域))) return 待接续();
            原零->second.域 = 父域;
            const auto& 旧域 = 读取正规数量域字段(原快照);
            保护(输入.原零概念);
            请求.替换字段组.push_back({旧域.编码, 基础值{std::vector<std::int64_t>{0, 1}}});
        } else if (原零父 != 最终父概念) {
            return 待接续();
        }

        std::array<std::optional<std::size_t>, 3> 新槽;
        for (std::size_t i = 0; i < 结果.具体概念组.size(); ++i) {
            auto& 项 = 结果.具体概念组[i];
            const auto 区间 = 首次数量概念区间[i];
            const 数量概念区间组 域{区间};
            项.节点 = i == 0 ? 最终父概念 : 查准确(域);
            if (有效(项.节点)) {
                项.直属概念父 = 树.at(项.节点).父;
                const auto [关系, 数] = 首次正文概念计数(读.实际(项.节点));
                项.原引用数 = 数;
                if (项.节点 == 输入.原零概念) 项.最终引用数 = 数;
                else {
                    if (数 == (std::numeric_limits<std::int64_t>::max)()) throw S::结构冲突;
                    项.最终引用数 = 数 + 1;
                    保护(项.节点);
                    请求.替换字段组.push_back({关系, 基础值{项.最终引用数}});
                }
                continue;
            }
            项.直属概念父 = 查严格父(域);
            项.最终引用数 = 1;
            新槽[i] = 请求.新节点组.size();
            保护(项.直属概念父);
            请求.新节点组.push_back({{{节点类型字段, 特征概念节点类型},
                {材料类型字段, 基础值{static_cast<std::int64_t>(特征概念材料物理类型::I64标量)}},
                {比较规则字段, 基础值{static_cast<std::int64_t>(特征概念比较规则::I64数值)}},
                {聚合规则字段, 基础值{static_cast<std::int64_t>(特征概念聚合规则::I64连续值归组)}},
                {I64值域字段, 基础值{std::vector<std::int64_t>{区间.下界, 区间.上界}}},
                {当前引用实例数字段, 基础值{std::int64_t{1}}}}});
            请求.追加外部关系组.push_back({项.直属概念父, 基础组内节点引用{*新槽[i]}, 基础外部关系类型::父子, 0});
        }
        核候选();
        const auto [封存, 片段] = 会话->封存候选片段(候选, 请求);
        if (封存 == A::资源失败) throw S::资源失败;
        if (封存 != A::已完成 || !片段) throw S::结构冲突;
        const auto 应用 = 会话->追加候选阶段(候选, std::span{&*片段, 1});
        if (应用 == A::资源失败) throw S::资源失败;
        if (应用 != A::已完成) throw S::结构冲突;
        for (std::size_t i = 0; i < 新槽.size(); ++i) {
            if (!新槽[i]) continue;
            auto [状态, 凭据] = 会话->读取候选新节点(候选, *片段, *新槽[i]);
            if (状态 == A::资源失败) throw S::资源失败;
            if (状态 != A::已完成 || !凭据 || !有效(凭据->编码())) throw S::结构冲突;
            结果.具体概念组[i].节点 = 凭据->编码();
            结果.具体概念组[i].新节点凭据 = std::move(凭据);
        }
        读.清除候选缓存();
        核首次接收数量概念读回(读, 输入, 结果);
        核候选();
        return {S::已读取, false, std::move(结果)};
    } catch (S 状态) { return {会话 && 会话->读取() != 原视图 ? S::前提已变化 : 状态}; }
    catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::结构冲突}; }
}

基础持久状态 概念_特征类::读取候选首次接收数量概念(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选首次数量概念输入& 输入, const 新候选首次数量概念材料& 概念) const noexcept {
    using S = 基础持久状态;
    if (!原视图) return S::入口拒绝;
    std::shared_ptr<基础持久运行包> 会话;
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return S::入口拒绝;
        std::lock_guard 锁(特征概念树互斥);
        if (恢复概念持有者 != this) return S::入口拒绝;
        const auto 核验 = 会话->核验候选基线(候选, 原视图);
        if (核验 != S::已读取) return 核验;
        首次正文概念候选读取 读(*会话, *原视图, 候选);
        核首次接收数量概念读回(读, 输入, 概念);
        return 会话->核验候选基线(候选, 原视图);
    } catch (S 状态) { return 会话 && 会话->读取() != 原视图 ? S::前提已变化 : 状态; }
    catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::结构冲突; }
}

namespace {
using 首收集合状态 = 基础持久状态;

std::optional<基础候选节点凭据> 核首收集合来源(const 基础持久运行包& 会话, const 基础持久视图& 视图,
    const 基础持久追加候选& 候选, 首次正文概念候选读取& 读, const 新候选首收集合事实& 事实) {
    using A = 基础节点组追加状态;
    using B = 基础结构操作状态;
    using V = 新特征值保护读取状态;
    const auto 核槽 = [&](const 新候选保持节点来源& 来源, 稳定编码 节点) {
        auto [状态, 凭据] = 会话.读取候选新节点(候选, 来源.片段, 来源.槽);
        if (状态 == A::资源失败) throw 首收集合状态::资源失败;
        if (状态 != A::已完成 || !凭据 || 凭据->编码() != 节点 || 视图.结构().查询节点(节点))
            throw 首收集合状态::结构冲突;
        return *凭据;
    };
    (void)核槽(事实.消息来源, 事实.原消息);
    (void)核槽(事实.保持来源, 事实.保持记录);
    std::optional<基础候选节点凭据> 新值;
    if (事实.新值来源) 新值 = 核槽(*事实.新值来源, 事实.V1);
    else if (读.原(事实.V1).结构.字段组 != 读.实际(事实.V1).结构.字段组)
        throw 首收集合状态::结构冲突;
    const auto 键 = 读取持久消息集合保持键(视图);
    const auto 值键 = 读取恢复特征值结构(视图);
    if (键.状态 == B::资源失败 || 值键.状态 == V::资源失败) throw 首收集合状态::资源失败;
    if (键.状态 != B::已完成 || 值键.状态 != V::已读取) throw 首收集合状态::结构冲突;
    const std::array 成员{事实.原消息};
    if (!解码消息保持原始成员(读.原(事实.V0).结构, 值键.解码结构()).empty()
        || 读.原(事实.V0).结构.字段组 != 读.实际(事实.V0).结构.字段组
        || !std::ranges::equal(解码消息保持原始成员(读.实际(事实.V1).结构, 值键.解码结构()), 成员)
        || !读取消息保持候选记录引用(会话, 候选, 事实.V0, 键.来源字段).empty())
        throw 首收集合状态::结构冲突;
    const auto 保持 = 读取消息保持候选记录引用(会话, 候选, 事实.V1, 键.来源字段);
    if (保持.size() != 1 || 保持.front().所属节点 != 事实.保持记录
        || !消息保持记录相合(读.实际(事实.保持记录).结构, 键, 保持.front(), 事实.V1, 成员))
        throw 首收集合状态::结构冲突;
    return 新值;
}

特征概念值域 读取首收集合概念域(const 基础联合节点快照& 概念) {
    const auto 核字段 = [&](稳定编码 键, const 基础字段内容& 内容) {
        const auto* 字段 = 首次正文概念字段(概念, 键);
        if (!字段 || 字段->内容 != 内容) throw 首收集合状态::结构冲突;
    };
    核字段(节点类型字段, 特征概念节点类型);
    核字段(材料类型字段, 基础值{static_cast<std::int64_t>(特征概念材料物理类型::U64数组)});
    核字段(比较规则字段, 基础值{static_cast<std::int64_t>(特征概念比较规则::消息集合身份判等)});
    核字段(聚合规则字段, 基础值{static_cast<std::int64_t>(特征概念聚合规则::完整材料精确集合)});
    if (首次正文概念字段(概念, 单位字段) || 首次正文概念字段(概念, I64值域字段))
        throw 首收集合状态::结构冲突;
    std::vector<稳定编码> 材料;
    for (const auto& 字段 : 概念.结构.字段组) {
        if (字段.字段节点 != 非I64值域字段) continue;
        const auto* 节点 = std::get_if<稳定编码>(&字段.内容);
        if (!节点 || !有效(*节点) || !有效(字段.编码) || 字段.所属节点 != 概念.结构.节点.编码)
            throw 首收集合状态::结构冲突;
        材料.push_back(*节点);
    }
    if (首次正文概念字段(概念, 全材料值域字段)) {
        核字段(全材料值域字段, 基础值{std::int64_t{1}});
        if (!材料.empty()) throw 首收集合状态::结构冲突;
        return 特征概念全材料值域{};
    }
    std::sort(材料.begin(), 材料.end());
    if (材料.empty() || std::ranges::adjacent_find(材料) != 材料.end()) throw 首收集合状态::结构冲突;
    return 材料;
}
} // namespace

新候选首收集合FC层级结果 概念_特征类::准备候选首收集合FC层级(
    const std::shared_ptr<const 基础持久视图>& 原视图, 基础持久追加候选& 候选,
    const 新候选首收集合事实& 事实, const 新候选首收集合F证明& 特征,
    const 新候选首收集合EC项保护& 原EC项) const noexcept {
    using S = 基础持久状态;
    using A = 基础节点组追加状态;
    using B = 基础结构操作状态;
    using V = 新特征值保护读取状态;
    using R = 特征概念值域关系;
    using W = 新候选首收集合FC方式;
    using D = 新候选首收集合未闭合原因;
    if (!原视图 || !有效(特征.类型根) || !有效(特征.原概念) || 事实.V0 == 事实.V1
        || 特征.原概念字段.所属节点 != 特征.特征 || 原EC项.原具体概念字段.所属节点 != 原EC项.集合项)
        return {S::入口拒绝};
    std::shared_ptr<基础持久运行包> 会话;
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::入口拒绝};
        std::lock_guard 锁(特征概念树互斥);
        if (恢复概念持有者 != this) return {S::入口拒绝};
        const auto 核基线 = [&] {
            const auto 状态 = 会话->核验候选基线(候选, 原视图);
            if (状态 != S::已读取) throw 状态;
        };
        核基线();
        首次正文概念候选读取 读(*会话, *原视图, 候选);
        const auto 新值凭据 = 核首收集合来源(*会话, *原视图, 候选, 读, 事实);
        const auto 值键 = 读取恢复特征值结构(*原视图);
        const auto 保持键 = 读取持久消息集合保持键(*原视图);
        const auto 特征键 = 读取恢复服务特征结构(*原视图);
        const auto EC键 = 读取恢复存在概念结构(*原视图);
        if (值键.状态 == V::资源失败 || 保持键.状态 == B::资源失败
            || 特征键.状态 == B::资源失败 || EC键.状态 == B::资源失败) throw S::资源失败;
        if (值键.状态 != V::已读取 || 保持键.状态 != B::已完成
            || 特征键.状态 != B::已完成 || 特征键.节点组.size() < 3 || EC键.状态 != B::已完成
            || 特征.原概念字段.字段节点 != 特征键.节点组[2] || 原EC项.原具体概念字段.字段节点 != EC键.键[8])
            throw S::结构冲突;
        std::map<稳定编码, std::vector<稳定编码>> 签名组;
        const auto 比较 = [&](const 特征概念值域& 左, const 特征概念值域& 右) {
            const auto 结果 = 比较消息规则签名域(左, 右, [&](稳定编码 值, std::vector<稳定编码>& 签名) {
                if (!签名组.contains(值)) {
                    auto 成员 = 解码消息保持原始成员(读.实际(值).结构, 值键.解码结构());
                    const auto 保持 = 读取消息保持候选记录引用(*会话, 候选, 值, 保持键.来源字段);
                    if (成员.empty() ? !保持.empty() : 保持.size() != 1
                        || !消息保持记录相合(读.实际(保持.front().所属节点).结构, 保持键, 保持.front(), 值, 成员))
                        throw S::结构冲突;
                    签名组.emplace(值, std::move(成员));
                }
                签名 = 签名组.at(值);
                return 特征概念规则状态::已完成;
            });
            if (!结果.关系) throw S::结构冲突;
            return *结果.关系;
        };
        struct 树项 final { 基础外部关系 父边; 特征概念值域 域; };
        std::map<稳定编码, 树项> 树;
        const auto FT = 特征.类型根;
        const auto C0 = 特征.原概念;
        const 特征概念值域 首收域 = std::vector<稳定编码>{事实.V0, 事实.V1};
        std::vector<std::pair<稳定编码, 稳定编码>> 待查{{FT, 特征概念树}};
        std::set<稳定编码> 已见{FT};
        for (std::size_t i = 0; i < 待查.size(); ++i) {
            const auto [节点, 父] = 待查[i];
            const auto& 原 = 读.原(节点);
            if (!信息定义快照相同(原, 读.实际(节点))) throw S::结构冲突;
            const auto& 边 = 首次正文概念父边(原, 读.原(父));
            if (首次正文概念字段(原, 子类型适用存在概念字段)
                || 首次正文概念字段(原, 子类型定义来源字段)) return {S::材料不完整, D::换挂范围待接续};
            auto 域 = 读取首收集合概念域(原);
            (void)首次正文概念计数(原);
            if (节点 == FT ? !std::holds_alternative<特征概念全材料值域>(域)
                           : 比较(树.at(父).域, 域) != R::左包含右) throw S::结构冲突;
            树.emplace(节点, 树项{边, std::move(域)});
            for (const auto& 子 : 原.出向外部关系组) {
                if (子.类型 != 基础外部关系类型::父子) continue;
                if (子.角色或顺序 != 0 || 子.源节点 != 节点 || !有效(子.目标节点)
                    || !已见.insert(子.目标节点).second) throw S::结构冲突;
                待查.emplace_back(子.目标节点, 节点);
            }
        }
        if (!树.contains(C0) || C0 == FT
            || 树.at(C0).域 != 特征概念值域{std::vector<稳定编码>{事实.V0}}) throw S::结构冲突;
        const auto& 原空 = 读.实际(C0);
        if (std::ranges::count(原空.入向字段组, 特征.原概念字段) != 1
            || std::ranges::count(原空.入向字段组, 原EC项.原具体概念字段) != 1) throw S::结构冲突;
        std::vector<稳定编码> 自有字段, 外边, 外部入向;
        for (const auto& 字段 : 原空.结构.字段组) 自有字段.push_back(字段.编码);
        for (const auto& 边 : 原空.入向外部关系组) 外边.push_back(边.编码);
        for (const auto& 边 : 原空.出向外部关系组) 外边.push_back(边.编码);
        for (const auto& 字段 : 原空.入向字段组) 外部入向.push_back(字段.编码);
        const auto 闭包 = 原视图->结构().检查节点结构引用闭包({C0}, 自有字段, 外边, 外部入向);
        if (闭包 == B::资源失败) throw S::资源失败;
        if (闭包 == B::引用仍存在) return {S::材料不完整, D::保留引用未核齐};
        if (闭包 != B::已完成) throw S::结构冲突;
        const auto 原数 = 首次正文概念计数(原空).second;
        const auto 实际实例数 = [&](const 基础联合节点快照& 概念) {
            return std::ranges::count(概念.入向字段组, 特征.原概念字段.字段节点, &基础字段关系::字段节点);
        };
        if (原数 <= 0 || 原数 != 实际实例数(原空)) throw S::结构冲突;
        const auto 取字段 = [](const 基础联合节点快照& 快照, 稳定编码 键) {
            const auto* 字段 = 首次正文概念字段(快照, 键);
            return 字段 ? 字段->内容 : 基础字段内容{};
        };
        std::map<稳定编码, 基础联合节点快照> 保留宿主;
        for (const auto& 引用 : 原空.入向字段组) {
            if (引用 == 特征.原概念字段 || 引用 == 原EC项.原具体概念字段) continue;
            const auto& 原 = 读.原(引用.所属节点);
            const auto& 实际 = 读.实际(引用.所属节点);
            if (!信息定义快照相同(原, 实际) || std::ranges::count(实际.结构.字段组, 引用) != 1
                || 引用.内容 != 基础字段内容{C0}) return {S::材料不完整, D::保留引用未核齐};
            if (引用.字段节点 == 特征键.节点组[2]) {
                const auto 父 = std::ranges::find_if(实际.入向外部关系组, [](const auto& 项) {
                    return 项.类型 == 基础外部关系类型::父子 && 项.角色或顺序 == 0;
                });
                if (取字段(实际, 特征键.节点组[0]) != 基础字段内容{特征键.节点组[1]}
                    || 父 == 实际.入向外部关系组.end()) return {S::材料不完整, D::保留引用未核齐};
                const auto& 持有者 = 读.实际(父->源节点);
                (void)首次正文概念父边(实际, 持有者);
                if (!信息定义快照相同(读.原(父->源节点), 持有者))
                    return {S::材料不完整, D::保留引用未核齐};
                保留宿主.emplace(父->源节点, 持有者);
            } else if (引用.字段节点 == EC键.键[8]) {
                const auto 持有 = std::ranges::find(实际.入向字段组, EC键.键[5], &基础字段关系::字段节点);
                if (取字段(实际, EC键.键[1]) != 基础字段内容{EC键.键[6]}
                    || 取字段(实际, EC键.键[7]) != 基础字段内容{FT}
                    || 持有 == 实际.入向字段组.end()
                    || std::ranges::count(实际.入向字段组, EC键.键[5], &基础字段关系::字段节点) != 1)
                    return {S::材料不完整, D::保留引用未核齐};
                const auto& EC = 读.实际(持有->所属节点);
                const auto 主体 = 取字段(EC, EC键.键[4]);
                const auto* E = std::get_if<稳定编码>(&主体);
                if (!E || !有效(*E) || 取字段(EC, EC键.键[1]) != 基础字段内容{EC键.键[2]}
                    || 持有->内容 != 基础字段内容{引用.所属节点}
                    || std::ranges::count(EC.结构.字段组, *持有) != 1)
                    return {S::材料不完整, D::保留引用未核齐};
                const auto& 实际E = 读.实际(*E);
                if (!信息定义快照相同(读.原(*E), 实际E)
                    || !信息定义快照相同(读.原(持有->所属节点), EC))
                    return {S::材料不完整, D::保留引用未核齐};
                保留宿主.emplace(*E, 实际E);
                保留宿主.emplace(持有->所属节点, EC);
            }
            保留宿主.emplace(引用.所属节点, 实际);
        }
        稳定编码 H{};
        std::vector<稳定编码> 上位组;
        for (const auto& [节点, 项] : 树) {
            const auto 关系 = 比较(项.域, 首收域);
            if (关系 == R::相等) {
                if (有效(H)) throw S::结构冲突;
                H = 节点;
            } else if (关系 == R::左包含右) 上位组.push_back(节点);
        }
        const bool C0有子 = std::ranges::any_of(树, [&](const auto& 项) { return 项.second.父边.源节点 == C0; });
        const bool 额外关系 = 原空.入向外部关系组.size() != 1 || !原空.出向外部关系组.empty();
        const bool 扩大 = !有效(H) && 原数 == 1 && 原空.入向字段组.size() == 2 && !额外关系
            && 原空.结构.字段组.size() == 6;
        if (!扩大 && 原数 == 1 && 原空.入向字段组.size() == 2 && !C0有子 && !额外关系)
            return {S::材料不完整, D::零引用叶待退出};
        稳定编码 U{};
        if (有效(H)) {
            U = 树.at(H).父边.源节点;
        } else {
            for (const auto 节点 : 上位组) {
                if (std::ranges::any_of(上位组, [&](稳定编码 其它) {
                    return 其它 != 节点 && 比较(树.at(节点).域, 树.at(其它).域) == R::左包含右;
                })) continue;
                if (有效(U)) return {S::材料不完整, D::最具体上位未定};
                U = 节点;
            }
        }
        if (!树.contains(U)) throw S::结构冲突;
        const auto 方式 = 扩大 ? W::原位扩大 : 有效(H) ? W::复用已有 : W::前段新建;
        if (扩大) H = C0;
        std::vector<基础外部关系> 待移;
        bool C0已覆盖 = 扩大;
        const auto 位于 = [&](稳定编码 子, 稳定编码 上位) {
            for (; 树.contains(子); 子 = 树.at(子).父边.源节点)
                if (子 == 上位) return true;
            return false;
        };
        if (有效(H) && !扩大) C0已覆盖 = 位于(C0, H);
        for (const auto& [节点, 项] : 树) {
            if (节点 == H || 项.父边.源节点 != U || 比较(首收域, 项.域) != R::左包含右) continue;
            if (扩大 && 位于(U, 节点)) return {S::材料不完整, D::换挂范围待接续};
            待移.push_back(项.父边);
            C0已覆盖 = C0已覆盖 || 位于(C0, 节点);
        }
        if (!C0已覆盖) return {S::材料不完整, D::换挂范围待接续};
        const auto 原H计数 = 有效(H) ? std::optional{首次正文概念计数(读.实际(H)).second} : std::nullopt;
        if (!扩大 && 原H计数 && (*原H计数 != 实际实例数(读.实际(H))
            || *原H计数 == (std::numeric_limits<std::int64_t>::max)())) throw S::结构冲突;
        新候选首收集合FC材料 结果{方式, FT, C0, H, U, {}, 原数, 原数 - (扩大 ? 0 : 1), 原H计数,
            扩大 ? 原数 : 原H计数.value_or(0) + 1, {}, {}, false};
        核基线();
        if (方式 == W::前段新建) {
            基础节点组追加请求 出生;
            出生.预期联合节点组.push_back(读.实际(U));
            for (const auto 端点 : {特征概念节点类型, 事实.V0, 事实.V1})
                出生.只读预期.节点组.push_back(读.实际(端点).结构.节点);
            出生.新节点组.push_back({{{节点类型字段, 特征概念节点类型},
                {材料类型字段, 基础值{static_cast<std::int64_t>(特征概念材料物理类型::U64数组)}},
                {比较规则字段, 基础值{static_cast<std::int64_t>(特征概念比较规则::消息集合身份判等)}},
                {聚合规则字段, 基础值{static_cast<std::int64_t>(特征概念聚合规则::完整材料精确集合)}},
                {非I64值域字段, 事实.V0}, {非I64值域字段, 事实.V1}}});
            出生.追加外部关系组.push_back({U, 基础组内节点引用{0}, 基础外部关系类型::父子, 0});
            const auto 凭据 = 新值凭据 ? std::span{&*新值凭据, 1} : std::span<const 基础候选节点凭据>{};
            const auto [封存, 片段] = 会话->封存候选片段(候选, 出生, 凭据);
            if (封存 == A::资源失败) throw S::资源失败;
            if (封存 != A::已完成 || !片段) throw S::结构冲突;
            const auto 应用 = 会话->追加候选阶段(候选, std::span{&*片段, 1});
            if (应用 == A::资源失败) throw S::资源失败;
            if (应用 != A::已完成) throw S::结构冲突;
            auto [状态, H凭据] = 会话->读取候选新节点(候选, *片段, 0);
            if (状态 == A::资源失败) throw S::资源失败;
            if (状态 != A::已完成 || !H凭据 || !有效(H凭据->编码())) throw S::结构冲突;
            H = H凭据->编码();
            读.清除候选缓存();
            const auto& 实际 = 读.实际(H);
            if (实际.结构.字段组.size() != 6 || 首次正文概念字段(实际, 当前引用实例数字段)
                || 比较(读取首收集合概念域(实际), 首收域) != R::相等) throw S::结构冲突;
            (void)首次正文概念父边(实际, 读.实际(U));
            结果.最终概念 = H;
            结果.最终概念凭据 = std::move(H凭据);
            结果.已应用层级阶段 = true;
        }
        const auto 换挂 = [&](const 基础外部关系& 边, 稳定编码 新父) {
            const 基础候选角色零换父请求 请求{边, 新父,
                {读.实际(边.源节点), 读.实际(边.目标节点), 读.实际(新父)}};
            const auto 凭据 = 结果.最终概念凭据 && 新父 == H
                ? std::span<const 基础候选节点凭据>{&*结果.最终概念凭据, 1} : std::span<const 基础候选节点凭据>{};
            auto [状态, 实际] = 会话->换挂候选角色零父边(候选, 原视图, 请求, 凭据);
            if (状态 != S::已读取) throw 状态;
            if (!实际 || 实际->编码 != 边.编码 || 实际->目标节点 != 边.目标节点 || 实际->源节点 != 新父)
                throw S::结构冲突;
            结果.实际同码换挂结果.push_back(*实际);
            结果.已应用层级阶段 = true;
            读.清除候选缓存();
        };
        if (扩大 && 树.at(C0).父边.源节点 != U) 换挂(树.at(C0).父边, U);
        for (const auto& 边 : 待移) 换挂(边, H);
        for (const auto& [节点, 保护] : 保留宿主) {
            if (!信息定义快照相同(保护, 读.实际(节点))) throw S::结构冲突;
            结果.保留宿主.push_back(保护);
        }
        核基线();
        return {S::已读取, D::无, std::move(结果)};
    } catch (S 状态) { return {会话 && 会话->读取() != 原视图 ? S::前提已变化 : 状态}; }
    catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
    catch (...) { return {S::结构冲突}; }
}

基础持久状态 概念_特征类::准备候选首收集合FC定稿(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选首收集合事实& 事实, const 新候选首收集合F证明& 特征,
    const 新候选首收集合EC项保护& 原EC项, const 新候选首收集合FC材料& 概念,
    基础节点组追加请求& 请求, std::vector<基础候选节点凭据>& 凭据) const noexcept {
    return 核验候选首收集合FC定稿(原视图, 候选, 事实, 特征, 原EC项, 概念, &请求, &凭据);
}

基础持久状态 概念_特征类::读取候选首收集合FC定稿(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选首收集合事实& 事实, const 新候选首收集合F证明& 特征,
    const 新候选首收集合EC项保护& 原EC项, const 新候选首收集合FC材料& 概念) const noexcept {
    return 核验候选首收集合FC定稿(原视图, 候选, 事实, 特征, 原EC项, 概念, nullptr, nullptr);
}

bool 概念_特征类::核验候选首收集合FC合组请求(
    const 新候选首收集合FC材料& 概念, const 基础节点组追加请求& 请求) const noexcept {
    using W = 新候选首收集合FC方式;
    const auto 核计数替换 = [&](稳定编码 节点, std::int64_t 计数) {
        return std::ranges::any_of(请求.预期联合节点组, [&](const auto& 预期) {
            return 预期.结构.节点.编码 == 节点
                && std::ranges::any_of(预期.结构.字段组, [&](const auto& 字段) {
                    return 字段.字段节点 == 当前引用实例数字段
                        && std::ranges::count_if(请求.替换字段组, [&](const auto& 写入) {
                            return 写入.字段关系 == 字段.编码 && 写入.新内容 == 基础字段内容{基础值{计数}};
                        }) == 1;
                });
        });
    };
    if (概念.方式 == W::原位扩大) {
        return std::ranges::count_if(请求.追加字段组, [&](const auto& 项) {
            return 项.所属节点 == 概念.最终概念 && 项.字段节点 == 非I64值域字段
                && std::holds_alternative<稳定编码>(项.内容);
        }) == 1;
    }
    if (!核计数替换(概念.原空概念, 概念.最终原空实例数)) return false;
    if (概念.方式 == W::复用已有) return 核计数替换(概念.最终概念, 概念.最终概念实例数);
    return std::ranges::count_if(请求.追加字段组, [&](const auto& 项) {
        const auto* 值 = std::get_if<基础值>(&项.内容);
        const auto* 计数 = 值 ? std::get_if<std::int64_t>(&值->材料) : nullptr;
        return 项.所属节点 == 概念.最终概念 && 项.字段节点 == 当前引用实例数字段
            && 计数 && *计数 == 概念.最终概念实例数;
    }) == 1;
}

基础持久状态 概念_特征类::核验候选首收集合FC定稿(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    const 新候选首收集合事实& 事实, const 新候选首收集合F证明& 特征,
    const 新候选首收集合EC项保护& 原EC项, const 新候选首收集合FC材料& 概念,
    基础节点组追加请求* 请求, std::vector<基础候选节点凭据>* 凭据) const noexcept {
    using S = 基础持久状态;
    using W = 新候选首收集合FC方式;
    using V = 新特征值保护读取状态;
    const bool 原位 = 概念.方式 == W::原位扩大;
    const bool 新建 = 概念.方式 == W::前段新建;
    if (!原视图 || !有效(概念.最终概念) || !有效(概念.合法上位) || 特征.类型根 != 概念.类型根
        || 特征.原概念 != 概念.原空概念 || 原位 != (概念.原空概念 == 概念.最终概念)
        || 新建 != 概念.最终概念凭据.has_value() || 新建 == 概念.原最终概念实例数.has_value()
        || 概念.原空实例数 <= 0 || 概念.最终原空实例数 != 概念.原空实例数 - (原位 ? 0 : 1))
        return S::入口拒绝;
    std::shared_ptr<基础持久运行包> 会话;
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return S::入口拒绝;
        std::lock_guard 锁(特征概念树互斥);
        if (恢复概念持有者 != this) return S::入口拒绝;
        const auto 基线 = 会话->核验候选基线(候选, 原视图);
        if (基线 != S::已读取) return 基线;
        首次正文概念候选读取 读(*会话, *原视图, 候选);
        const auto 新值凭据 = 核首收集合来源(*会话, *原视图, 候选, 读, 事实);
        const auto& C0 = 读.实际(概念.原空概念);
        const auto& H = 读.实际(概念.最终概念);
        const auto [旧数关系, 旧数] = 首次正文概念计数(C0);
        if (旧数 != (请求 ? 概念.原空实例数 : 概念.最终原空实例数)) throw S::结构冲突;
        const auto 空域 = 特征概念值域{std::vector<稳定编码>{事实.V0}};
        const auto 首收域 = 特征概念值域{std::vector<稳定编码>{事实.V0, 事实.V1}};
        (void)首次正文概念父边(H, 读.实际(概念.合法上位));
        const auto 值键 = 读取恢复特征值结构(*原视图);
        if (值键.状态 == V::资源失败) throw S::资源失败;
        if (值键.状态 != V::已读取) throw S::结构冲突;
        const auto 核域 = [&](const 基础联合节点快照& 节点, const 特征概念值域& 期望) {
            const auto 实际 = 读取首收集合概念域(节点);
            const auto 比较 = 比较消息规则签名域(实际, 期望, [&](稳定编码 值, std::vector<稳定编码>& 签名) {
                签名 = 解码消息保持原始成员(读.实际(值).结构, 值键.解码结构());
                return 特征概念规则状态::已完成;
            });
            if (比较.关系 != 特征概念值域关系::相等) throw S::结构冲突;
        };
        核域(C0, 原位 && !请求 ? 首收域 : 空域);
        if (!原位) 核域(H, 首收域);
        const auto 计实例 = [&](const 基础联合节点快照& 节点) {
            return std::ranges::count(节点.入向字段组, 特征.原概念字段.字段节点, &基础字段关系::字段节点);
        };
        if (计实例(C0) != 旧数) throw S::结构冲突;
        const auto 核当前引用 = [&](const 基础联合节点快照& 节点, 基础字段关系 关系) {
            关系.内容 = 节点.结构.节点.编码;
            if (std::ranges::count(节点.入向字段组, 关系) != 1) throw S::结构冲突;
        };
        const auto& 当前引用目标 = 请求 ? C0 : H;
        核当前引用(当前引用目标, 特征.原概念字段);
        核当前引用(当前引用目标, 原EC项.原具体概念字段);
        for (const auto& 保留 : 概念.保留宿主)
            if (!信息定义快照相同(保留, 读.实际(保留.结构.节点.编码))) throw S::结构冲突;
        for (const auto& 边 : 概念.实际同码换挂结果)
            if (首次正文概念父边(读.实际(边.目标节点), 读.实际(边.源节点)) != 边) throw S::结构冲突;

        if (!请求) {
            if (首次正文概念计数(H).second != 概念.最终概念实例数 || 计实例(H) != 概念.最终概念实例数)
                throw S::结构冲突;
            const auto& 原C0 = 读.原(概念.原空概念);
            for (const auto& 字段 : 原C0.结构.字段组)
                if (字段.字段节点 != 当前引用实例数字段
                    && std::ranges::count(C0.结构.字段组, 字段) != 1) throw S::结构冲突;
            if (C0.结构.字段组.size() != 原C0.结构.字段组.size() + (原位 ? 1u : 0u))
                throw S::结构冲突;
            auto 应留入向 = 原C0.入向字段组;
            if (!原位) {
                if (std::erase(应留入向, 特征.原概念字段) != 1
                    || std::erase(应留入向, 原EC项.原具体概念字段) != 1) throw S::结构冲突;
            }
            if (C0.入向字段组 != 应留入向) throw S::结构冲突;
            if (新建 && H.结构.字段组.size() != 7) throw S::结构冲突;
        } else {
            请求->预期联合节点组.push_back(读.实际(事实.V1));
            请求->预期联合节点组.push_back(C0);
            if (新值凭据) 凭据->push_back(*新值凭据);
            for (const auto& 保留 : 概念.保留宿主) 请求->预期联合节点组.push_back(保留);
            if (原位) {
                请求->追加字段组.push_back({概念.原空概念, 非I64值域字段, 事实.V1});
            } else {
                请求->预期联合节点组.push_back(H);
                请求->替换字段组.push_back({旧数关系, 基础值{概念.最终原空实例数}});
                if (新建) {
                    if (概念.最终概念凭据->编码() != 概念.最终概念 || H.结构.字段组.size() != 6
                        || 首次正文概念字段(H, 当前引用实例数字段) || 计实例(H) != 0
                        || 概念.最终概念实例数 != 1) throw S::结构冲突;
                    请求->追加字段组.push_back({概念.最终概念, 当前引用实例数字段, 基础值{std::int64_t{1}}});
                    凭据->push_back(*概念.最终概念凭据);
                } else {
                    const auto [计数关系, 原数] = 首次正文概念计数(H);
                    if (概念.原最终概念实例数 != 原数 || 计实例(H) != 原数
                        || 原数 == (std::numeric_limits<std::int64_t>::max)()
                        || 概念.最终概念实例数 != 原数 + 1) throw S::结构冲突;
                    请求->替换字段组.push_back({计数关系, 基础值{概念.最终概念实例数}});
                }
            }
        }
        return 会话->核验候选基线(候选, 原视图);
    } catch (S 状态) { return 会话 && 会话->读取() != 原视图 ? S::前提已变化 : 状态; }
    catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::结构冲突; }
}

std::pair<基础持久状态, bool> 概念_特征类::核验候选同类型概念上位(
    const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
    稳定编码 类型根, 稳定编码 上位, 稳定编码 下位,
    std::vector<基础联合节点快照>& 保护) const noexcept {
    using S = 基础持久状态;
    if (!原视图 || !有效(类型根) || !有效(上位) || !有效(下位)) return {S::入口拒绝, false};
    std::shared_ptr<基础持久运行包> 会话;
    try {
        会话 = 基础持久运行包::读取已绑定会话(全局基础数据集);
        if (!会话) return {S::入口拒绝, false};
        std::lock_guard 锁(特征概念树互斥);
        if (恢复概念持有者 != this) return {S::入口拒绝, false};
        const auto 初始 = 会话->核验候选基线(候选, 原视图);
        if (初始 != S::已读取) return {初始, false};

        首次正文概念候选读取 读(*会话, *原视图, 候选);
        const auto& 类别根 = 读.实际(特征概念树);
        std::set<稳定编码> 证据节点{特征概念树};
        const auto 读到类型根 = [&](稳定编码 起点) {
            std::set<稳定编码> 路径;
            for (auto 当前 = 起点; 当前 != 特征概念树;) {
                if (!路径.insert(当前).second) throw S::结构冲突;
                const auto& 节点 = 读.实际(当前);
                const auto* 类型 = 首次正文概念字段(节点, 节点类型字段);
                if (!类型 || 类型->内容 != 基础字段内容{特征概念节点类型}) throw S::结构冲突;
                证据节点.insert(当前);
                const 基础外部关系* 父边 = nullptr;
                for (const auto& 边 : 节点.入向外部关系组) {
                    if (边.类型 != 基础外部关系类型::父子) continue;
                    if (父边 || 边.角色或顺序 != 0 || 边.目标节点 != 当前
                        || !有效(边.源节点) || !有效(边.编码)) throw S::结构冲突;
                    父边 = &边;
                }
                if (!父边 || (当前 == 类型根) != (父边->源节点 == 特征概念树))
                    throw S::结构冲突;
                const auto& 父 = 父边->源节点 == 特征概念树 ? 类别根 : 读.实际(父边->源节点);
                if (std::ranges::count(父.出向外部关系组, *父边) != 1) throw S::结构冲突;
                当前 = 父边->源节点;
            }
            if (!路径.contains(类型根)) throw S::结构冲突;
            return 路径;
        };
        const auto 下位路径 = 读到类型根(下位);
        const bool 覆盖 = 下位路径.contains(上位);
        if (!覆盖) (void)读到类型根(上位);
        const auto 末次 = 会话->核验候选基线(候选, 原视图);
        if (末次 != S::已读取) return {末次, false};

        std::vector<基础联合节点快照> 本次保护;
        本次保护.reserve(证据节点.size());
        for (const auto 节点 : 证据节点) 本次保护.push_back(读.实际(节点));
        保护.reserve(保护.size() + 本次保护.size());
        保护.insert(保护.end(), std::make_move_iterator(本次保护.begin()),
            std::make_move_iterator(本次保护.end()));
        return {S::已读取, 覆盖};
    } catch (S 状态) { return {会话 && 会话->读取() != 原视图 ? S::前提已变化 : 状态, false}; }
    catch (const std::bad_alloc&) { return {S::资源失败, false}; }
    catch (const std::length_error&) { return {S::资源失败, false}; }
    catch (...) { return {S::结构冲突, false}; }
}

特征概念值域比较结果 概念_特征类::比较值域(
    稳定编码 根, const 特征概念值域& 左, const 特征概念值域& 右) const noexcept {
    try {
        std::lock_guard 锁(特征概念树互斥);
        const auto 定义 = 获取特征概念(根);
        const auto 父 = 全局基础数据集.查询目标关系(根, 基础外部关系类型::父子);
        if (!定义 || 父.size() != 1 || 父.front().源节点 != 特征概念树) return {};
        if (定义->比较规则 == 特征概念比较规则::概念集合身份判等)
            return 概念集合域关系(左,右,特征值读取服务_);
        if (定义->比较规则 == 特征概念比较规则::消息集合身份判等)
            return 消息规则域关系(左, 右, 特征值读取服务_);
        if (定义->比较规则 == 特征概念比较规则::需求集合身份判等)
            return 需求规则域关系(转为定义(*定义), 左, 右, 特征值读取服务_, 需求成员读取接口_);
        if (定义->比较规则 == 特征概念比较规则::存在集合身份判等)
            return 存在规则域关系(转为定义(*定义), 左, 右, 特征值读取服务_, 存在成员读取接口_);
        return 比较值域(定义->材料类型, 左, 右);
    } catch (const 特征运算技术拒绝& e) { 特征概念值域比较结果 r; r.状态=e.状态; return r;
    } catch (...) { 特征概念值域比较结果 r; r.状态 = 特征概念规则状态::资源失败; return r; }
}

特征概念值域比较结果 概念_特征类::比较值域(
    特征概念材料物理类型 材料类型,
    const 特征概念值域& 左值域,
    const 特征概念值域& 右值域) const noexcept {
    特征概念值域比较结果 结果;
    try {
        std::lock_guard 锁(特征概念树互斥);
        const auto 左 = 规范化待比较值域(材料类型, 左值域);
        const auto 右 = 规范化待比较值域(材料类型, 右值域);
        if (!左 || !右) {
            结果.状态 = 特征概念规则状态::材料类型不相容;
            return 结果;
        }
        if (std::holds_alternative<特征概念I64已知值集>(*左)
            || std::holds_alternative<特征概念I64已知值集>(*右))
            return {特征概念规则状态::规则不支持, {}};
        if (材料类型 == 特征概念材料物理类型::信息节点引用) {
            const auto* 左域 = std::get_if<特征概念信息引用值域>(&*左);
            const auto* 右域 = std::get_if<特征概念信息引用值域>(&*右);
            if (左域 && 右域 && 左域->语义 == 信息引用语义::概念定义
                && 右域->语义 == 信息引用语义::概念定义) {
                const auto 左范围 = 读取概念身份范围(左域->内容概念);
                const auto 右范围 = 读取概念身份范围(右域->内容概念);
                if (左范围.状态 != 特征概念规则状态::已完成) return {左范围.状态, {}};
                if (右范围.状态 != 特征概念规则状态::已完成) return {右范围.状态, {}};
                if (!左范围.范围 || !右范围.范围) 信息引用定义故障(L"值域比较缺少概念范围投影。");
                return {特征概念规则状态::已完成, 比较概念范围投影(*左范围.范围, *右范围.范围)};
            }
            结果.状态 = *左 == *右 ? 特征概念规则状态::已完成 : 特征概念规则状态::规则不支持;
            if (*左 == *右) 结果.关系 = 特征概念值域关系::相等;
            return 结果;
        }
        if (材料类型 == 特征概念材料物理类型::需求节点引用) {
            for (const auto* 域 : {&*左, &*右})
                if (const auto* 组 = std::get_if<std::vector<稳定编码>>(域)) {
                    结果.状态 = 校验需求引用组(*组, 需求成员读取接口_);
                    if (结果.状态 != 特征概念规则状态::已完成) return 结果;
                }
        }
        if (std::holds_alternative<特征概念概念集合值域>(*左)
            || std::holds_alternative<特征概念概念集合值域>(*右))
            return 概念集合域关系(*左,*右,特征值读取服务_);
        if (std::holds_alternative<特征概念存在集合值域>(*左)
            || std::holds_alternative<特征概念存在集合值域>(*右)) {
            特征概念定义 d;
            d.材料类型 = 材料类型;
            d.比较规则 = 特征概念比较规则::存在集合身份判等;
            return 存在规则域关系(d, *左, *右, 特征值读取服务_, 存在成员读取接口_);
        }
        const auto* 左需求 = std::get_if<特征概念需求集合值域>(&*左);
        const auto* 右需求 = std::get_if<特征概念需求集合值域>(&*右);
        if (左需求 || 右需求) {
            for (const auto* 域 : {左需求, 右需求}) {
                if (!域) continue;
                结果.状态 = 校验需求成员(域->必含需求节点组, 需求成员读取接口_);
                if (结果.状态 != 特征概念规则状态::已完成) return 结果;
            }
            if (左需求 && 右需求) {
                // R102（v0.2 §5.3）：约束对约束按三态蕴含与联合可满足性组合，无法定论返回成员归属未知。
                const auto 非空 = [](const 特征概念需求集合值域& x) {
                    return x.至少一个需求 || !x.必含需求节点组.empty() || !x.含概念成员组.empty(); };
                特征概念规则状态 依赖 = 特征概念规则状态::已完成;
                const auto 可相交 = 约束联合可满足(并集(左需求->必含需求节点组, 右需求->必含需求节点组),
                    并集(左需求->含概念成员组, 右需求->含概念成员组), 并集(左需求->全部属于概念组, 右需求->全部属于概念组),
                    非空(*左需求) || 非空(*右需求), false,
                    [&](稳定编码 m, 稳定编码 D) { return 需求成员读取接口_ ? 需求成员读取接口_->判定需求集合成员概念(m, D) : 特征成员概念归属结果{}; },
                    依赖);
                if (依赖 != 特征概念规则状态::已完成) { 结果.状态 = 依赖; return 结果; }
                const auto 关系 = 组合约束关系(需求约束蕴含(*右需求, *左需求), 需求约束蕴含(*左需求, *右需求), 可相交);
                if (!关系) { 结果.状态 = 特征概念规则状态::成员归属未知; return 结果; }
                结果.关系 = *关系;
            } else {
                const auto& 域 = 左需求 ? *左需求 : *右需求;
                const auto& 另一域 = 左需求 ? *右 : *左;
                if (std::holds_alternative<特征概念全材料值域>(另一域)) {
                    结果.关系 = !域.至少一个需求 && 域.必含需求节点组.empty()
                        ? 特征概念值域关系::相等
                        : 左需求 ? 特征概念值域关系::右包含左 : 特征概念值域关系::左包含右;
                } else if (const auto* 材料组 = std::get_if<std::vector<稳定编码>>(&另一域)) {
                    if (!特征值读取服务_) {
                        结果.状态 = 特征概念规则状态::读取接口未装配;
                        return 结果;
                    }
                    std::size_t 命中 = 0, 未命中 = 0, 未知 = 0;
                    for (const auto 材料 : *材料组) {
                        std::vector<稳定编码> 成员;
                        结果.状态 = 读取需求集合材料(材料, *特征值读取服务_, 需求成员读取接口_, 成员);
                        if (结果.状态 != 特征概念规则状态::已完成) return 结果;
                        if (!((!域.至少一个需求 || !成员.empty())
                            && std::includes(成员.begin(), 成员.end(),
                                域.必含需求节点组.begin(), 域.必含需求节点组.end()))) { ++未命中; continue; }
                        if (!有概念项(域)) { ++命中; continue; }
                        std::vector<稳定编码> 缺, 不, 未; bool 不满足 = false;
                        const auto s = 核验概念成员项(域.含概念成员组, 域.全部属于概念组, 成员,
                            [&](稳定编码 m, 稳定编码 C) { return 需求成员读取接口_ ? 需求成员读取接口_->判定需求集合成员概念(m, C) : 特征成员概念归属结果{}; },
                            缺, 不, 未, 不满足);
                        if (s != 特征概念规则状态::已完成) { 结果.状态 = s; return 结果; }
                        (不满足 ? 未命中 : 未.empty() ? 命中 : 未知)++;
                    }
                    if (未知 && !(命中 && 未命中)) { 结果.状态 = 特征概念规则状态::成员归属未知; return 结果; }
                    结果.关系 = 命中 == 材料组->size()
                        ? (左需求 ? 特征概念值域关系::左包含右 : 特征概念值域关系::右包含左)
                        : 命中 ? 特征概念值域关系::相交 : 特征概念值域关系::分离;
                } else {
                    结果.状态 = 特征概念规则状态::材料类型不相容;
                    return 结果;
                }
            }
            结果.状态 = 特征概念规则状态::已完成;
            return 结果;
        }
        const auto* 左集合 = std::get_if<特征概念任务集合值域>(&*左);
        const auto* 右集合 = std::get_if<特征概念任务集合值域>(&*右);
        if (左集合 || 右集合) {
            任务需求身份组 左身份, 右身份;
            for (const auto& 项 : {std::pair{左集合, &左身份}, std::pair{右集合, &右身份}}) {
                if (!项.first) continue;
                结果.状态 = 校验集合目标身份(*项.first, 任务成员读取接口_, *项.second);
                if (结果.状态 != 特征概念规则状态::已完成) return 结果;
            }
            if (左集合 && 右集合) {
                auto 左展开 = *左集合;
                auto 右展开 = *右集合;
                std::vector<std::pair<稳定编码, 特征任务成员读取结果>> 本次来源组;
                for (auto* 域 : {&左展开, &右展开}) {
                    结果.状态 = 展开集合确认来源(*域, 任务成员读取接口_, 本次来源组);
                    if (结果.状态 != 特征概念规则状态::已完成) return 结果;
                }
                const auto 非空 = [](const 特征概念任务集合值域& x) {
                    return x.至少一个任务 || !x.必含任务节点组.empty() || !x.必含需求任务组.empty()
                        || !x.必含服务要求任务组.empty() || !x.含概念成员组.empty(); };
                // 需求任务、服务要求要求无法逐成员判定归属：有概念子集时视为未判身份要求。
                const bool 有未判 = !左展开.必含需求任务组.empty() || !右展开.必含需求任务组.empty()
                    || !左展开.必含服务要求任务组.empty() || !右展开.必含服务要求任务组.empty();
                特征概念规则状态 依赖 = 特征概念规则状态::已完成;
                const auto 可相交 = 约束联合可满足(并集(左展开.必含任务节点组, 右展开.必含任务节点组),
                    并集(左展开.含概念成员组, 右展开.含概念成员组), 并集(左展开.全部属于概念组, 右展开.全部属于概念组),
                    非空(左展开) || 非空(右展开), 有未判,
                    [&](稳定编码 m, 稳定编码 D) { return 任务成员读取接口_ ? 任务成员读取接口_->判定任务集合成员概念(m, D) : 特征成员概念归属结果{}; },
                    依赖);
                if (依赖 != 特征概念规则状态::已完成) { 结果.状态 = 依赖; return 结果; }
                const auto 关系 = 组合约束关系(任务集合约束蕴含(右展开, 右身份, 左展开, 左身份),
                    任务集合约束蕴含(左展开, 左身份, 右展开, 右身份), 可相交);
                if (!关系) { 结果.状态 = 特征概念规则状态::成员归属未知; return 结果; }
                结果.关系 = *关系;
            } else {
                const auto& 另一域 = 左集合 ? *右 : *左;
                if (std::holds_alternative<特征概念全材料值域>(另一域)) {
                    结果.关系 = 左集合 ? 特征概念值域关系::右包含左
                        : 特征概念值域关系::左包含右;
                } else if (const auto* 材料组 = std::get_if<std::vector<稳定编码>>(&另一域)) {
                    if (!特征值读取服务_) {
                        结果.状态 = 特征概念规则状态::读取接口未装配;
                        return 结果;
                    }
                    std::size_t 命中数 = 0, 未命中数 = 0, 未知数 = 0;
                    for (const auto 材料 : *材料组) {
                        const auto 比较 = 比较任务集合值域(特征概念准确值{材料},
                            左集合 ? *左集合 : *右集合, *特征值读取服务_);
                        if (比较.状态 == 特征概念规则状态::成员归属未知) { ++未知数; continue; }
                        if (比较.状态 != 特征概念规则状态::已完成 || !比较.比较值) {
                            结果.状态 = 比较.状态 == 特征概念规则状态::已完成
                                ? 特征概念规则状态::内部不一致 : 比较.状态;
                            return 结果;
                        }
                        (*比较.比较值 == 1 ? 命中数 : 未命中数)++;
                    }
                    // R102（v0.2 §5.3）：有未知时仅当命中与未命中并存才能证明相交。
                    if (未知数 && !(命中数 && 未命中数)) { 结果.状态 = 特征概念规则状态::成员归属未知; return 结果; }
                    结果.关系 = 命中数 == 材料组->size()
                        ? (左集合 ? 特征概念值域关系::左包含右 : 特征概念值域关系::右包含左)
                        : 命中数 != 0 ? 特征概念值域关系::相交 : 特征概念值域关系::分离;
                } else {
                    结果.状态 = 特征概念规则状态::材料类型不相容;
                    return 结果;
                }
            }
            结果.状态 = 特征概念规则状态::已完成;
            return 结果;
        }
        if (*左 == *右) {
            结果.状态 = 特征概念规则状态::已完成;
            结果.关系 = 特征概念值域关系::相等;
            return 结果;
        }

        bool 左包含右 = false;
        bool 右包含左 = false;
        bool 相交 = false;
        if (std::holds_alternative<特征概念全材料值域>(*左)) {
            左包含右 = true;
            相交 = true;
        } else if (std::holds_alternative<特征概念全材料值域>(*右)) {
            右包含左 = true;
            相交 = true;
        } else if (const auto* 左I64 =
            std::get_if<std::vector<特征概念I64闭区间>>(&*左)) {
            const auto* 右I64 =
                std::get_if<std::vector<特征概念I64闭区间>>(&*右);
            if (!右I64) {
                结果.状态 = 特征概念规则状态::规则不支持;
                return 结果;
            }
            左包含右 = I64值域包含(*左I64, *右I64);
            右包含左 = I64值域包含(*右I64, *左I64);
            相交 = I64值域相交(*左I64, *右I64);
        } else if (const auto* 左节点组 =
            std::get_if<std::vector<稳定编码>>(&*左)) {
            const auto* 右节点组 = std::get_if<std::vector<稳定编码>>(&*右);
            if (!右节点组) {
                结果.状态 = 特征概念规则状态::规则不支持;
                return 结果;
            }
            左包含右 = 节点集合包含(*左节点组, *右节点组);
            右包含左 = 节点集合包含(*右节点组, *左节点组);
            相交 = 节点集合相交(*左节点组, *右节点组);
        } else if (const auto* 左引用 =
            std::get_if<特征概念存在引用值域>(&*左)) {
            const auto* 右引用 =
                std::get_if<特征概念存在引用值域>(&*右);
            if (!右引用 || !存在引用读取接口_) {
                结果.状态 = 特征概念规则状态::规则不支持;
                return 结果;
            }
            左包含右 = 存在引用读取接口_->存在概念包含(
                左引用->存在概念节点, 右引用->存在概念节点);
            右包含左 = 存在引用读取接口_->存在概念包含(
                右引用->存在概念节点, 左引用->存在概念节点);
            相交 = 存在引用读取接口_->存在概念相交(
                左引用->存在概念节点, 右引用->存在概念节点);
        } else {
            const auto* 左结构 = std::get_if<特征概念结构化I64值域>(&*左);
            const auto* 右结构 = std::get_if<特征概念结构化I64值域>(&*右);
            if (!左结构 || !右结构
                || 左结构->分量.size() != 右结构->分量.size()) {
                结果.状态 = 特征概念规则状态::规则不支持;
                return 结果;
            }
            左包含右 = true;
            右包含左 = true;
            相交 = true;
            for (std::size_t i = 0; i < 左结构->分量.size(); ++i) {
                const auto& 左分量 = 左结构->分量[i];
                const auto& 右分量 = 右结构->分量[i];
                if (左分量.角色 != 右分量.角色
                    || 左分量.单位 != 右分量.单位) {
                    结果.状态 = 特征概念规则状态::材料类型不相容;
                    return 结果;
                }
                左包含右 = 左包含右
                    && I64值域包含(左分量.值域, 右分量.值域);
                右包含左 = 右包含左
                    && I64值域包含(右分量.值域, 左分量.值域);
                相交 = 相交 && I64值域相交(左分量.值域, 右分量.值域);
            }
        }

        结果.关系 = 左包含右 ? 特征概念值域关系::左包含右
            : 右包含左 ? 特征概念值域关系::右包含左
            : 相交 ? 特征概念值域关系::相交
            : 特征概念值域关系::分离;
        结果.状态 = 特征概念规则状态::已完成;
        return 结果;
    } catch (const 特征运算技术拒绝& e) {
        结果={};结果.状态=e.状态;return 结果;
    } catch (...) {
        结果.状态 = 特征概念规则状态::资源失败;
        结果.关系.reset();
        return 结果;
    }
}

std::tuple<基础结构操作状态, 稳定编码, bool> 概念_特征类::读取恢复特征类型头(
    const 基础持久视图& 视图, 稳定编码 FC) const noexcept {
    using 状态 = 基础结构操作状态;
    try {
        std::lock_guard 锁(特征概念树互斥);
        if (恢复概念持有者 != this) return {状态::入口拒绝, {}, false};
        const auto& 数据 = 视图.结构();
        const auto 路径 = 读取单概念路径(FC, 数据);
        if (!路径) return {状态::内部不一致, {}, false};
        const auto 材料 = 读取唯一I64字段(路径->根, 材料类型字段, 数据);
        if (!材料) return {状态::内部不一致, {}, false};
        const auto 类型 = static_cast<特征概念材料物理类型>(*材料);
        if (!是支持的材料类型(类型)) return {状态::内部不一致, {}, false};
        return {状态::已完成, 路径->根, 类型 == 特征概念材料物理类型::存在节点引用};
    } catch (const std::bad_alloc&) {
        return {状态::资源失败, {}, false};
    } catch (const std::length_error&) {
        return {状态::资源失败, {}, false};
    } catch (...) {
        return {状态::内部不一致, {}, false};
    }
}

单特征概念关系结果 概念_特征类::比较单特征概念(
    稳定编码 左概念节点,
    稳定编码 右概念节点) const noexcept {
    单特征概念关系结果 结果;
    try {
        std::lock_guard 锁(特征概念树互斥);
        if (!结构仍存在() || !有效(左概念节点) || !有效(右概念节点)) {
            return 结果;
        }
        if (!节点仍存在(左概念节点) || !节点仍存在(右概念节点)) {
            结果.状态 = 特征概念规则状态::值不存在;
            return 结果;
        }
        const auto 左路径 = 读取单概念路径(左概念节点);
        const auto 右路径 = 左概念节点 == 右概念节点
            ? 左路径 : 读取单概念路径(右概念节点);
        if (!左路径 || !右路径) {
            结果.状态 = 特征概念规则状态::内部不一致;
            return 结果;
        }
        if (左路径->根 != 右路径->根) {
            结果.状态 = 特征概念规则状态::已完成;
            结果.关系 = 单特征概念关系::无可比关系;
            return 结果;
        }
        结果.特征类型根 = 左路径->根;
        if (左概念节点 == 右概念节点) {
            结果.状态 = 特征概念规则状态::已完成;
            结果.关系 = 单特征概念关系::同一;
            结果.最近共同上位 = 左概念节点;
            return 结果;
        }
        if (std::find(右路径->从自身到根.begin(),
            右路径->从自身到根.end(), 左概念节点)
            != 右路径->从自身到根.end()) {
            结果.状态 = 特征概念规则状态::已完成;
            结果.关系 = 单特征概念关系::左为上位;
            结果.最近共同上位 = 左概念节点;
            return 结果;
        }
        if (std::find(左路径->从自身到根.begin(),
            左路径->从自身到根.end(), 右概念节点)
            != 左路径->从自身到根.end()) {
            结果.状态 = 特征概念规则状态::已完成;
            结果.关系 = 单特征概念关系::右为上位;
            结果.最近共同上位 = 右概念节点;
            return 结果;
        }
        for (const auto 左上位 : 左路径->从自身到根) {
            if (std::find(右路径->从自身到根.begin(),
                右路径->从自身到根.end(), 左上位)
                != 右路径->从自身到根.end()) {
                结果.状态 = 特征概念规则状态::已完成;
                结果.关系 = 单特征概念关系::具有共同上位;
                结果.最近共同上位 = 左上位;
                return 结果;
            }
        }
        结果.状态 = 特征概念规则状态::内部不一致;
        return 结果;
    } catch (...) {
        结果.状态 = 特征概念规则状态::资源失败;
        结果.关系.reset();
        结果.特征类型根.reset();
        结果.最近共同上位.reset();
        return 结果;
    }
}

特征概念聚合结果 概念_特征类::执行聚合规则(
    稳定编码 根, const std::vector<特征概念准确值>& 历史, const 新_特征值类& 值服务) const noexcept {
    try {
        std::lock_guard 锁(特征概念树互斥);
        const auto d = 获取特征概念(根);
        const auto 父 = 全局基础数据集.查询目标关系(根, 基础外部关系类型::父子);
        if (!d || 父.size() != 1 || 父.front().源节点 != 特征概念树) return {};
        if(d->比较规则==特征概念比较规则::概念集合身份判等){
            std::vector<稳定编码> nodes;
            for(const auto& v:历史){
                const auto* n=std::get_if<稳定编码>(&v);
                if(!n)throw 特征运算技术拒绝{特征概念规则状态::材料类型不相容};
                nodes.push_back(*n);
            }
            const auto signatures=规范概念集合有限域(nodes,&值服务);
            nodes.clear();for(const auto& [s,n]:signatures){(void)s;nodes.push_back(n);}
            std::sort(nodes.begin(),nodes.end());
            特征概念聚合结果 r;r.状态=特征概念规则状态::已完成;r.值域=std::move(nodes);return r;
        }
        if (d->比较规则 == 特征概念比较规则::消息集合身份判等) {
            特征概念聚合结果 r;
            if (历史.empty()) return r;
            std::map<std::vector<稳定编码>, 稳定编码> 签名;
            for (const auto& v : 历史) {
                const auto* n = std::get_if<稳定编码>(&v);
                if (!n) { r.状态 = 特征概念规则状态::材料类型不相容; return r; }
                std::vector<稳定编码> 成员;
                r.状态 = 读取消息集合材料(v, 值服务, 成员);
                if (r.状态 != 特征概念规则状态::已完成) return r;
                const auto [i, 新] = 签名.emplace(std::move(成员), *n);
                if (!新 && *n < i->second) i->second = *n;
            }
            std::vector<稳定编码> 材料;
            for (const auto& [s, n] : 签名) { (void)s; 材料.push_back(n); }
            std::sort(材料.begin(), 材料.end());
            r.值域 = std::move(材料); r.状态 = 特征概念规则状态::已完成; return r;
        }
        if (d->比较规则 != 特征概念比较规则::需求集合身份判等
            && d->比较规则 != 特征概念比较规则::存在集合身份判等)
            return 执行聚合规则(d->材料类型, d->聚合规则, 历史, 值服务);
        特征概念聚合结果 r;
        if (历史.empty()) return r;
        std::vector<稳定编码> 材料;
        for (const auto& v : 历史) {
            const auto* n = std::get_if<稳定编码>(&v);
            if (!n) { r.状态 = 特征概念规则状态::材料类型不相容; return r; }
            材料.push_back(*n);
        }
        需求快照签名组 签名;
        r.状态 = d->比较规则 == 特征概念比较规则::存在集合身份判等
            ? 规范存在快照(材料, &值服务, 存在成员读取接口_, 签名)
            : 规范需求快照(材料, &值服务, 需求成员读取接口_, 签名);
        if (r.状态 != 特征概念规则状态::已完成) return r;
        材料.clear();
        for (const auto& [s, n] : 签名) { (void)s; 材料.push_back(n); }
        std::sort(材料.begin(), 材料.end());
        r.值域 = std::move(材料); return r;
    } catch (const 特征运算技术拒绝& e) { 特征概念聚合结果 r; r.状态=e.状态; return r;
    } catch (...) { 特征概念聚合结果 r; r.状态 = 特征概念规则状态::资源失败; return r; }
}

特征概念聚合结果 概念_特征类::执行聚合规则(
    特征概念材料物理类型 材料类型,
    特征概念聚合规则 规则,
    const std::vector<特征概念准确值>& 历史不同值,
    const 新_特征值类& 特征值服务) const noexcept {
    特征概念聚合结果 结果;
    try {
        if (历史不同值.empty()) return 结果;

        if (材料类型 == 特征概念材料物理类型::需求节点引用) {
            if (规则 != 特征概念聚合规则::不自动聚合) return 结果;
            std::vector<稳定编码> 需求组;
            for (const auto& 值 : 历史不同值) {
                const auto* 需求 = std::get_if<稳定编码>(&值);
                if (!需求) { 结果.状态 = 特征概念规则状态::材料类型不相容; return 结果; }
                需求组.push_back(*需求);
            }
            结果.状态 = 校验需求引用组(需求组, 需求成员读取接口_);
            if (结果.状态 != 特征概念规则状态::已完成) return 结果;
            std::sort(需求组.begin(), 需求组.end());
            需求组.erase(std::unique(需求组.begin(), 需求组.end()), 需求组.end());
            结果.值域 = std::move(需求组);
            return 结果;
        }

        if (规则 == 特征概念聚合规则::不自动聚合) {
            if (是I64类型(材料类型)) {
                std::vector<特征概念I64闭区间> 域;
                for (const auto& 值 : 历史不同值) {
                    const auto* I64 = std::get_if<std::int64_t>(&值);
                    if (!I64) {
                        结果.状态 = 特征概念规则状态::材料类型不相容;
                        return 结果;
                    }
                    域.push_back({*I64, *I64});
                }
                std::sort(域.begin(), 域.end(), [](const auto& 左, const auto& 右) {
                    return 左.下界 < 右.下界;
                });
                域.erase(std::unique(域.begin(), 域.end()), 域.end());
                结果.值域 = std::move(域);
            } else {
                std::vector<稳定编码> 域;
                const auto 期望类型 = 转换特征值材料类型(材料类型);
                if (!期望类型) {
                    结果.状态 = 特征概念规则状态::材料类型不相容;
                    return 结果;
                }
                for (const auto& 值 : 历史不同值) {
                    const auto* 节点 = std::get_if<稳定编码>(&值);
                    if (!节点 || !有效(*节点)) {
                        结果.状态 = 特征概念规则状态::材料类型不相容;
                        return 结果;
                    }
                    const auto 信息 = 特征值服务.获取特征值(*节点);
                    if (!信息) {
                        结果.状态 = 特征概念规则状态::值不存在;
                        return 结果;
                    }
                    if (信息->物理类型 != *期望类型) {
                        结果.状态 = 特征概念规则状态::材料类型不相容;
                        return 结果;
                    }
                    域.push_back(*节点);
                }
                std::sort(域.begin(), 域.end(), [](稳定编码 左, 稳定编码 右) {
                    return 左.值 < 右.值;
                });
                域.erase(std::unique(域.begin(), 域.end()), 域.end());
                结果.值域 = std::move(域);
            }
            结果.状态 = 特征概念规则状态::无变化;
            return 结果;
        }

        if (规则 == 特征概念聚合规则::I64连续值归组) {
            if (!是I64类型(材料类型)) {
                结果.状态 = 特征概念规则状态::材料类型不相容;
                return 结果;
            }
            std::vector<std::int64_t> 值组;
            值组.reserve(历史不同值.size());
            for (const auto& 值 : 历史不同值) {
                const auto* I64 = std::get_if<std::int64_t>(&值);
                if (!I64) {
                    结果.状态 = 特征概念规则状态::材料类型不相容;
                    return 结果;
                }
                值组.push_back(*I64);
            }
            std::sort(值组.begin(), 值组.end());
            值组.erase(std::unique(值组.begin(), 值组.end()), 值组.end());
            std::vector<特征概念I64闭区间> 域;
            for (const auto 值 : 值组) {
                const 特征概念I64闭区间 单值{值, 值};
                if (域.empty() || !相邻或重叠(域.back(), 单值)) {
                    域.push_back(单值);
                } else {
                    域.back().上界 = 值;
                }
            }
            结果.值域 = std::move(域);
            结果.状态 = 特征概念规则状态::已完成;
            return 结果;
        }

        if (规则 == 特征概念聚合规则::完整材料精确集合) {
            if (是I64类型(材料类型)) {
                结果.状态 = 特征概念规则状态::材料类型不相容;
                return 结果;
            }
            std::vector<稳定编码> 域;
            const auto 期望类型 = 转换特征值材料类型(材料类型);
            if (!期望类型) {
                结果.状态 = 特征概念规则状态::材料类型不相容;
                return 结果;
            }
            for (const auto& 值 : 历史不同值) {
                const auto* 节点 = std::get_if<稳定编码>(&值);
                if (!节点 || !有效(*节点)) {
                    结果.状态 = 特征概念规则状态::材料类型不相容;
                    return 结果;
                }
                const auto 信息 = 特征值服务.获取特征值(*节点);
                if (!信息) {
                    结果.状态 = 特征概念规则状态::值不存在;
                    return 结果;
                }
                if (信息->物理类型 != *期望类型) {
                    结果.状态 = 特征概念规则状态::材料类型不相容;
                    return 结果;
                }
                域.push_back(*节点);
            }
            std::sort(域.begin(), 域.end(), [](稳定编码 左, 稳定编码 右) {
                return 左.值 < 右.值;
            });
            域.erase(std::unique(域.begin(), 域.end()), 域.end());
            结果.值域 = std::move(域);
            结果.状态 = 特征概念规则状态::已完成;
            return 结果;
        }

        结果.状态 = 特征概念规则状态::规则不支持;
        return 结果;
    } catch (...) {
        结果.状态 = 特征概念规则状态::资源失败;
        结果.值域.reset();
        return 结果;
    }
}

特征概念定义保护结果 概念_特征类::读取特征概念定义保护(稳定编码 节点) const noexcept {
    return 读取特征概念定义保护内部(节点, 全局基础数据集);
}

特征概念定义保护结果 概念_特征类::读取特征概念定义保护内部(
    稳定编码 节点, const 基础数据集& 数据) const noexcept {
    try {
        std::lock_guard 锁(特征概念树互斥);
        std::set<稳定编码> 编码组;
        std::map<稳定编码, 基础联合节点快照> 枚举;
        std::vector<稳定编码> 路径;
        稳定编码 根{};
        auto 当前 = 节点;
        for (;;) {
            if (!编码组.insert(当前).second) return {基础结构操作状态::内部不一致, {}, {}, false};
            const auto b = 数据.查询节点组完整结构({当前});
            if (b.状态 != 基础结构操作状态::已完成) return {b.状态, {}, {}, false};
            if (b.节点组.size() != 1 || !b.节点组.front().快照)
                return {基础结构操作状态::节点不存在, {}, {}, false};
            const auto& s = *b.节点组.front().快照;
            枚举.emplace(当前, s);
            路径.push_back(当前);
            std::vector<稳定编码> 父;
            for (const auto& r : s.入向外部关系组)
                if (r.类型 == 基础外部关系类型::父子) 父.push_back(r.源节点);
            if (父.size() != 1) return {基础结构操作状态::内部不一致, {}, {}, false};
            const bool 有已知成员 = std::ranges::any_of(s.结构.字段组, [](const auto& f) {
                return f.字段节点 == I64已知成员字段;
            });
            if (有已知成员) for (const auto& 字段 : s.结构.字段组) {
                if (字段.字段节点 == 子类型适用存在概念字段 || 字段.字段节点 == 子类型定义来源字段) {
                    const auto* 引用 = std::get_if<稳定编码>(&字段.内容);
                    if (!引用 || !有效(*引用)) return {基础结构操作状态::内部不一致, {}, {}, false};
                    编码组.insert(*引用);
                }
                if (字段.字段节点 != I64已知成员字段) continue;
                const auto* 引用 = std::get_if<稳定编码>(&字段.内容);
                if (!引用 || !有效(*引用)) return {基础结构操作状态::内部不一致, {}, {}, false};
                const auto 成员读 = 数据.查询节点组完整结构({*引用});
                if (成员读.状态 == 基础结构操作状态::资源失败)
                    return {成员读.状态, {}, {}, false};
                if (成员读.状态 != 基础结构操作状态::已完成 || 成员读.节点组.size() != 1
                    || !成员读.节点组.front().快照)
                    return {基础结构操作状态::内部不一致, {}, {}, false};
                const auto& 快照 = *成员读.节点组.front().快照;
                const auto 成员 = 解码I64已知成员(快照, 当前);
                if (!成员 || !枚举.emplace(*引用, 快照).second)
                    return {基础结构操作状态::内部不一致, {}, {}, false};
                编码组.insert(*引用);
                编码组.insert(成员->采用来源);
            }
            // 只沿owner定义边取得分量、单位、有限材料；不沿名称或实例入向引用。
            for (const auto& f : s.结构.字段组)
                if (f.字段节点 == 结构化分量字段 || f.字段节点 == 非I64值域字段
                    || f.字段节点 == 单位字段 || f.字段节点 == 存在引用值域字段
                    || f.字段节点 == 信息引用内容概念字段 || f.字段节点 == 名称关系字段
                    || f.字段节点 == 必含需求字段 || f.字段节点 == 必含任务字段
                    || f.字段节点 == 必含需求任务字段 || f.字段节点 == 必含服务要求任务字段
                    || f.字段节点 == 集合含概念成员字段 || f.字段节点 == 集合全部属于概念字段) {
                    const auto* n = std::get_if<稳定编码>(&f.内容);
                    if (!n || !有效(*n)) return {基础结构操作状态::内部不一致, {}, {}, false};
                    编码组.insert(*n);
                }
            if (父.front() == 特征概念树) { 根 = 当前; break; }
            当前 = 父.front();
        }
        const auto 批 = 数据.查询节点组完整结构({编码组.begin(), 编码组.end()});
        if (批.状态 != 基础结构操作状态::已完成) return {批.状态, {}, {}, false};
        std::map<稳定编码, const 基础联合节点快照*> 图;
        特征概念定义保护结果 out;
        for (const auto& x : 批.节点组) {
            if (!x.快照) return {基础结构操作状态::内部不一致, {}, {}, false};
            图.emplace(x.查询节点, &*x.快照);
            if (const auto i = 枚举.find(x.查询节点); i != 枚举.end()) {
                const auto& a = i->second; const auto& b = *x.快照;
                if (a.结构.字段组 != b.结构.字段组 || a.结构.节点 != b.结构.节点
                    || a.入向外部关系组 != b.入向外部关系组
                    || a.出向外部关系组 != b.出向外部关系组 || a.入向字段组 != b.入向字段组)
                    return {基础结构操作状态::已完成, {}, {}, true};
            }
            out.预期节点组.push_back(*x.快照);
        }
        const auto 字段组 = [&](稳定编码 n, 稳定编码 key) {
            std::vector<基础字段内容> v;
            for (const auto& f : 图.at(n)->结构.字段组) if (f.字段节点 == key) v.push_back(f.内容);
            return v;
        };
        const auto 单项 = [&](稳定编码 n, 稳定编码 key) {
            const auto v = 字段组(n, key);
            if (v.size() != 1) throw std::logic_error("feature definition cardinality");
            return v.front();
        };
        const auto 数 = [&](稳定编码 n, 稳定编码 key) {
            return std::get<std::int64_t>(std::get<基础值>(单项(n, key)).材料);
        };
        const auto 引用组 = [&](稳定编码 n, 稳定编码 key) {
            std::vector<稳定编码> v;
            for (const auto& x : 字段组(n, key)) v.push_back(std::get<稳定编码>(x));
            std::sort(v.begin(), v.end());
            if (std::adjacent_find(v.begin(), v.end()) != v.end()) throw std::logic_error("duplicate definition reference");
            return v;
        };
        const auto 区间 = [&](稳定编码 n, 稳定编码 key) {
            const auto v = std::get<std::vector<std::int64_t>>(std::get<基础值>(单项(n, key)).材料);
            if (v.empty() || v.size() % 2) throw std::logic_error("invalid interval");
            std::vector<特征概念I64闭区间> r;
            for (std::size_t i = 0; i < v.size(); i += 2) r.push_back({v[i], v[i + 1]});
            return r;
        };
        if (std::get<稳定编码>(单项(节点, 节点类型字段)) != 特征概念节点类型)
            return {基础结构操作状态::内部不一致, {}, {}, false};
        特征概念定义 d;
        d.材料类型 = static_cast<特征概念材料物理类型>(数(节点, 材料类型字段));
        d.比较规则 = static_cast<特征概念比较规则>(数(节点, 比较规则字段));
        d.聚合规则 = static_cast<特征概念聚合规则>(数(节点, 聚合规则字段));
        unsigned 表示 = 0;
        for (const auto key : {I64值域字段, I64已知成员字段, 全材料值域字段, 非I64值域字段,
            结构化分量字段, 存在引用值域字段, 任务集合值域字段, 需求集合值域字段, 存在集合值域字段, 概念集合值域字段, 信息引用内容概念字段})
            表示 += !字段组(节点, key).empty();
        const bool 空需求域 = d.材料类型 == 特征概念材料物理类型::需求节点引用 && 表示 == 0;
        if (表示 != 1 && !空需求域) throw std::logic_error("multiple domain representations");
        if (d.材料类型 == 特征概念材料物理类型::信息节点引用) {
            d.值域 = 特征概念信息引用值域{static_cast<信息引用语义>(数(节点, 信息引用语义字段)),
                std::get<稳定编码>(单项(节点, 信息引用内容概念字段))};
        }
        else if (空需求域) d.值域 = std::vector<稳定编码>{};
        else if (!字段组(节点, I64已知成员字段).empty()) {
            if (字段组(节点, 子类型适用存在概念字段).size() != 1
                || 字段组(节点, 子类型定义来源字段).size() != 1)
                throw std::logic_error("known domain must be a formal subtype");
            特征概念I64已知值集 已知;
            const auto 成员引用组 = 引用组(节点, I64已知成员字段);
            for (const auto n : 成员引用组) {
                const auto 成员 = 解码I64已知成员(*图.at(n), 节点);
                if (!成员 || !图.contains(成员->采用来源))
                    throw std::logic_error("known domain member source missing");
                已知.成员组.push_back(*成员);
            }
            if (!规范化I64已知成员(已知) || 已知.成员组.size() != 成员引用组.size())
                throw std::logic_error("known domain members invalid");
            d.值域 = std::move(已知);
        }
        else if (!字段组(节点, I64值域字段).empty()) d.值域 = 区间(节点, I64值域字段);
        else if (!字段组(节点, 全材料值域字段).empty()) {
            if (数(节点, 全材料值域字段) != 1) throw std::logic_error("invalid universe");
            d.值域 = 特征概念全材料值域{};
        } else if (!字段组(节点, 非I64值域字段).empty()) d.值域 = 引用组(节点, 非I64值域字段);
        else if (!字段组(节点, 存在引用值域字段).empty())
            d.值域 = 特征概念存在引用值域{std::get<稳定编码>(单项(节点, 存在引用值域字段))};
        else if (!字段组(节点, 概念集合值域字段).empty())
            d.值域=特征概念概念集合值域{引用组(节点,必含概念字段),数(节点,至少一个概念字段)!=0};
        else if (!字段组(节点, 存在集合值域字段).empty()) {
            const auto b = 数(节点, 至少一个存在字段);
            if (数(节点, 存在集合值域字段) != 1 || (b != 0 && b != 1)) throw std::logic_error("invalid existence domain");
            特征概念存在集合值域 v{引用组(节点, 必含存在字段), b != 0};
            v.含概念成员组 = 引用组(节点, 集合含概念成员字段); v.全部属于概念组 = 引用组(节点, 集合全部属于概念字段);
            d.值域 = std::move(v);
        } else if (!字段组(节点, 需求集合值域字段).empty()) {
            const auto b = 数(节点, 至少一个需求字段);
            if (数(节点, 需求集合值域字段) != 1 || (b != 0 && b != 1)) throw std::logic_error("invalid demand domain");
            特征概念需求集合值域 v{引用组(节点, 必含需求字段), b != 0};
            v.含概念成员组 = 引用组(节点, 集合含概念成员字段); v.全部属于概念组 = 引用组(节点, 集合全部属于概念字段);
            d.值域 = std::move(v);
        } else if (!字段组(节点, 任务集合值域字段).empty()) {
            特征概念任务集合值域 v;
            const auto b = 数(节点, 至少一个任务字段);
            if (数(节点, 任务集合值域字段) != 1 || (b != 0 && b != 1)) throw std::logic_error("invalid task domain");
            v.至少一个任务 = b != 0; v.必含任务节点组 = 引用组(节点, 必含任务字段);
            v.必含需求任务组 = 引用组(节点, 必含需求任务字段);
            v.必含服务要求任务组 = 引用组(节点, 必含服务要求任务字段);
            v.含概念成员组 = 引用组(节点, 集合含概念成员字段); v.全部属于概念组 = 引用组(节点, 集合全部属于概念字段);
            d.值域 = std::move(v);
        } else {
            std::map<std::int64_t, 特征概念I64分量定义> 组;
            for (const auto n : 引用组(节点, 结构化分量字段)) {
                if (std::get<稳定编码>(单项(n, 节点类型字段)) != 结构化分量节点类型
                    || 数(n, 分量材料类型字段) != static_cast<std::int64_t>(特征概念材料物理类型::I64标量))
                    throw std::logic_error("invalid component");
                特征概念I64分量定义 v;
                v.角色 = std::get<稳定编码>(单项(n, 分量角色字段)); v.值域 = 区间(n, 分量I64值域字段);
                if (!字段组(n, 分量单位字段).empty()) v.单位 = std::get<稳定编码>(单项(n, 分量单位字段));
                if (!组.emplace(数(n, 分量顺序字段), v).second) throw std::logic_error("duplicate component order");
            }
            特征概念结构化I64值域 v;
            for (const auto& [i, x] : 组) {
                if (i != static_cast<std::int64_t>(v.分量.size())) throw std::logic_error("component order gap");
                v.分量.push_back(x);
            }
            d.值域 = std::move(v);
        }
        if (!字段组(节点, 单位字段).empty()) d.单位 = std::get<稳定编码>(单项(节点, 单位字段));
        d.名称关系 = 引用组(节点, 名称关系字段);
        const auto 命中 = 数(节点, 当前引用实例数字段);
        const auto 规范 = 规范化定义(d);
        if (!规范 || 命中 < 0) throw std::logic_error("invalid feature definition");
        if (d.材料类型 == 特征概念材料物理类型::信息节点引用) {
            const auto strict = 读取信息引用材料定义(节点,&out.预期节点组);
            if (!strict) return {基础结构操作状态::已完成, {}, {}, true};
            if (转为定义(*strict) != *规范 || strict->当前引用实例数量 != 命中)
                return {基础结构操作状态::已完成, {}, {}, true};
        }
        if (d.材料类型 == 特征概念材料物理类型::需求节点引用) {
            const auto* 域 = std::get_if<std::vector<稳定编码>>(&规范->值域);
            if (引用组(节点, 需求域引用保护键) != (域 ? *域 : std::vector<稳定编码>{}))
                throw std::logic_error("invalid demand domain protection");
            if (域) {
                std::vector<基础联合节点快照> 需求快照;
                const auto 状态 = 校验需求引用组(*域, 需求成员读取接口_, &需求快照);
                if (状态 == 特征概念规则状态::资源失败) return {基础结构操作状态::资源失败, {}, {}, false};
                if (状态 != 特征概念规则状态::已完成) return {基础结构操作状态::内部不一致, {}, {}, false};
                for (const auto& 快照 : 需求快照) {
                    const auto 位置 = 图.find(快照.结构.节点.编码);
                    if (位置 == 图.end()
                        || 位置->second->结构.节点 != 快照.结构.节点
                        || 位置->second->结构.字段组 != 快照.结构.字段组
                        || 位置->second->入向外部关系组 != 快照.入向外部关系组
                        || 位置->second->出向外部关系组 != 快照.出向外部关系组
                        || 位置->second->入向字段组 != 快照.入向字段组)
                        return {基础结构操作状态::已完成, {}, {}, true};
                }
            }
        }
        auto 实例类型 = 根;
        if (有效(正式I64类型关联字段) && 有效(子类型适用存在概念字段)
            && !字段组(根, 正式I64类型关联字段).empty()) {
            for (const auto 祖先 : 路径) {
                if (字段组(祖先, 子类型适用存在概念字段).empty()) continue;
                const auto 适用 = std::get<稳定编码>(单项(祖先, 子类型适用存在概念字段));
                if (!有效(适用)) throw std::logic_error("invalid applicable existence concept");
                实例类型 = 祖先;
                break;
            }
        }
        out.信息 = 特征概念定义保护信息{{节点, 规范->材料类型, 规范->值域, 规范->单位,
            规范->比较规则, 规范->聚合规则, 规范->名称关系, 命中}, 根, 实例类型};
        out.状态 = 基础结构操作状态::已完成;
        return out;
    } catch (const std::bad_alloc&) { return {基础结构操作状态::资源失败, {}, {}, false}; }
    catch (const std::length_error&) { return {基础结构操作状态::资源失败, {}, {}, false}; }
    catch (...) { return {基础结构操作状态::内部不一致, {}, {}, false}; }
}

namespace {
bool 是固定先天槽(std::uint32_t n) noexcept {
    return (n >= 1001 && n <= 1018) || (n >= 1101 && n <= 1107)
        || (n >= 1201 && n <= 1213) || (n >= 1301 && n <= 1304)
        || (n >= 1311 && n <= 1313) || (n >= 1401 && n <= 1405)
        || n == 先天特征类型槽::概念名称挂接 || n == 先天特征类型槽::词典材料
        || n == 先天特征类型槽::词典来源批次
        || n == 先天特征类型槽::归类目标词条 || n == 先天特征类型槽::归类采用概念
        || n == 先天特征类型槽::分词候选材料 || n == 先天特征类型槽::分界依据
        || n == 先天特征类型槽::有效分界结果 || n == 先天特征类型槽::词条准入结果
        || n == 先天特征类型槽::指代消解结果
        || n == 先天特征类型槽::指代关系
        || n == 先天特征类型槽::所属整体 || n == 先天特征类型槽::服务权限
        || n == 先天特征类型槽::需求目标取值位置;
}
bool 固定槽定义相容(std::uint32_t n, const 特征概念定义& d) {
    using namespace 先天特征类型槽;
    if (n == 服务权限)
        return d.材料类型 == 特征概念材料物理类型::U64数组
            && d.比较规则 == 特征概念比较规则::完整材料精确
            && d.聚合规则 == 特征概念聚合规则::不自动聚合
            && !d.单位 && std::holds_alternative<特征概念全材料值域>(d.值域);
    if (n == 所属整体)
        return d.材料类型 == 特征概念材料物理类型::存在节点引用
            && d.比较规则 == 特征概念比较规则::存在身份精确
            && d.聚合规则 == 特征概念聚合规则::不自动聚合
            && !d.单位 && std::holds_alternative<特征概念存在引用值域>(d.值域);
    if (n == 词典来源批次)
        return d.材料类型 == 特征概念材料物理类型::UTF8字符串
            && d.比较规则 == 特征概念比较规则::完整材料精确
            && d.聚合规则 == 特征概念聚合规则::不自动聚合
            && std::holds_alternative<特征概念全材料值域>(d.值域);
    if (n == 概念名称挂接) {
        const auto* 范围 = std::get_if<特征概念信息引用值域>(&d.值域);
        return d.材料类型 == 特征概念材料物理类型::信息节点引用
            && d.比较规则 == 特征概念比较规则::信息引用身份精确
            && d.聚合规则 == 特征概念聚合规则::不自动聚合
            && !d.单位 && 范围 && 范围->语义 == 信息引用语义::概念定义;
    }
    std::optional<特征概念I64闭区间> expected;
    switch (n) {
    case 需求执行域: case 需求目标形式: case 目标方向: case 需求根角色:
    case 方法作用域: case 方法实现方式: case 方法行为: case 需求目标取值位置:
        expected = 特征概念I64闭区间{1, 2}; break;
    case 需求活动: expected = 特征概念I64闭区间{1, 4}; break;
    case 需求权重: case 方法运行次数: case 方法成功次数: expected = 特征概念I64闭区间{0, (std::numeric_limits<std::int64_t>::max)()}; break;
    case 方法可靠度: expected = 特征概念I64闭区间{0, 10000}; break;
    case 参数序号: expected = 特征概念I64闭区间{1, static_cast<std::int64_t>(UINT32_MAX)}; break;
    }
    if (expected) {
        const auto* intervals = std::get_if<std::vector<特征概念I64闭区间>>(&d.值域);
        return d.材料类型 == 特征概念材料物理类型::I64标量 && d.比较规则 == 特征概念比较规则::I64数值
            && intervals && *intervals == std::vector<特征概念I64闭区间>{*expected};
    }
    const auto* r = std::get_if<特征概念信息引用值域>(&d.值域);
    if (n == 指代消解结果 || n == 指代关系)
        return d.材料类型 == 特征概念材料物理类型::信息节点引用
            && r && r->语义 == 信息引用语义::信息对象
            && d.比较规则 == 特征概念比较规则::信息引用身份精确
            && d.聚合规则 == 特征概念聚合规则::不自动聚合 && !d.单位;
    if(n==引用内容需求)return d.材料类型==特征概念材料物理类型::需求节点引用
        &&d.比较规则==特征概念比较规则::需求身份精确&&std::holds_alternative<特征概念全材料值域>(d.值域);
    const bool conceptRef = n == 需求目标FT || n == 目标域 || n == 目标比较 || n == 参数信息类型 || n == 参数范围 || n == 引用内容项 || n == 归类采用概念;
    return d.材料类型 == 特征概念材料物理类型::信息节点引用 && r
        && r->语义 == (conceptRef ? 信息引用语义::概念定义 : 信息引用语义::信息对象);
}
}

bool 概念_特征类::装配概念身份范围读取(const 概念_存在类* owner) noexcept {
    std::lock_guard 锁(特征概念树互斥);
    if (owner && 概念身份范围读取_ && owner != 概念身份范围读取_) return false;
    概念身份范围读取_ = owner;
    return true;
}

概念身份范围读取结果 概念_特征类::读取概念身份范围(稳定编码 内容范围) const {
    std::lock_guard 锁(特征概念树互斥);
    if (!概念身份范围读取_) return {特征概念规则状态::读取接口未装配, {}, {}};
    // 此只读入口只取得L1锁，避免与本owner形成跨业务锁回路。
    return 概念身份范围读取_->读取概念身份范围投影(内容范围);
}

特征概念编码操作结果 概念_特征类::建立或取得概念引用子值域(
    稳定编码 父概念, 稳定编码 内容范围) noexcept {
    using S = 特征概念规则状态;
    for (;;) {
        try {
            std::lock_guard 锁(特征概念树互斥);
            const auto 子域 = 读取概念身份范围(内容范围);
            if (子域.状态 != S::已完成) return {子域.状态, {}};
            const auto 父 = 获取特征概念(父概念);
            if (!父) return {S::值不存在, {}};
            const auto* 父范围 = std::get_if<特征概念信息引用值域>(&父->值域);
            if (父->材料类型 != 特征概念材料物理类型::信息节点引用
                || 父->比较规则 != 特征概念比较规则::信息引用身份精确
                || 父->聚合规则 != 特征概念聚合规则::不自动聚合 || 父->单位
                || !父范围 || 父范围->语义 != 信息引用语义::概念定义) return {S::材料类型不相容, {}};
            const auto 父域 = 读取概念身份范围(父范围->内容概念);
            if (父域.状态 != S::已完成) return {父域.状态, {}};
            if (!子域.范围 || !父域.范围) 信息引用定义故障(L"概念引用范围成功但缺少投影。");
            const auto 关系 = 比较概念范围投影(*父域.范围, *子域.范围);
            if (关系 == 特征概念值域关系::相等) return {S::无变化, 父概念};
            if (关系 != 特征概念值域关系::左包含右) return {S::入口拒绝, {}};
            for (const auto& 边 : 全局基础数据集.查询源关系(父概念, 基础外部关系类型::父子)) {
                const auto 子 = 获取特征概念(边.目标节点);
                const auto* 域 = 子 ? std::get_if<特征概念信息引用值域>(&子->值域) : nullptr;
                if (!域 || 域->语义 != 信息引用语义::概念定义) continue;
                const auto 读取 = 读取概念身份范围(域->内容概念);
                if (读取.状态 != S::已完成) return {读取.状态, {}};
                if (!读取.范围) 信息引用定义故障(L"子概念范围缺少正式投影。");
                if (比较概念范围投影(*读取.范围, *子域.范围) == 特征概念值域关系::相等)
                    return {S::无变化, 边.目标节点};
            }
            基础节点组追加请求 请求;
            const auto 父快照 = 信息定义快照(父概念);
            if (!父快照) return {S::值不存在, {}};
            请求.预期联合节点组.push_back(*父快照);
            if (!合并正式定义保护(请求.预期联合节点组, 子域.完整保护)
                || !合并正式定义保护(请求.预期联合节点组, 父域.完整保护)) continue;
            请求.新节点组.push_back({{
                {节点类型字段, 特征概念节点类型},
                {材料类型字段, 基础值{static_cast<std::int64_t>(特征概念材料物理类型::信息节点引用)}},
                {比较规则字段, 基础值{static_cast<std::int64_t>(特征概念比较规则::信息引用身份精确)}},
                {聚合规则字段, 基础值{static_cast<std::int64_t>(特征概念聚合规则::不自动聚合)}},
                {当前引用实例数字段, 基础值{std::int64_t{0}}},
                {信息引用语义字段, 基础值{static_cast<std::int64_t>(信息引用语义::概念定义)}},
                {信息引用内容概念字段, 内容范围}}});
            请求.追加外部关系组.push_back({父概念, 基础组内节点引用{0}, 基础外部关系类型::父子, 0});
            const auto 发布 = 全局基础数据集.原子追加节点组(请求);
            if (发布.状态 == 基础节点组追加状态::预期不符) continue;
            if (发布.状态 == 基础节点组追加状态::资源失败) return {S::资源失败, {}};
            if (发布.状态 == 基础节点组追加状态::节点不存在 || 发布.状态 == 基础节点组追加状态::引用不存在)
                return {S::值不存在, {}};
            if (发布.状态 != 基础节点组追加状态::已完成 || 发布.新节点组.size() != 1)
                信息引用定义故障(L"单概念引用子值域发布回执不完整。");
            return {S::已完成, 发布.新节点组.front()};
        } catch (const std::bad_alloc&) { return {S::资源失败, {}}; }
        catch (const std::length_error&) { return {S::资源失败, {}}; }
        catch (...) { 信息引用定义故障(L"单概念引用子值域建立异常。"); }
    }
}

特征概念规则状态 概念_特征类::尝试回收零引用值域(稳定编码 概念) noexcept {
    using S = 特征概念规则状态;
    try {
        std::lock_guard 锁(特征概念树互斥);
        if (!节点仍存在(概念)) return S::值不存在;
        if (!获取特征概念(概念)) return S::入口拒绝;
        const auto 父组 = 全局基础数据集.查询目标关系(概念, 基础外部关系类型::父子);
        if (父组.size() != 1 || 父组.front().源节点 == 特征概念树) return S::无变化;
        const auto 结果 = 尝试删除零引用叶概念(概念);
        if (结果 == 零引用概念清理结果::已删除) return S::已完成;
        if (结果 == 零引用概念清理结果::无须删除) return S::无变化;
        信息引用定义故障(L"零引用值域退出未完成，保留现场。");
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { 信息引用定义故障(L"零引用值域回收异常，保留现场。"); }
}

正式概念身份读取结果 概念_特征类::读取正式概念身份保护(稳定编码 n) const noexcept {
    try {
        // 本owner的定义读取不调用提供者组；不得在此形成跨owner递归回调。
        if (!结构已初始化()) return {正式概念读取状态::依赖未就绪, {}};
        const auto start = 信息定义快照(n); if (!start) return {};
        std::optional<稳定编码> type;
        for (const auto& f : start->结构.字段组) if (f.字段节点 == 节点类型字段) {
            const auto* v = std::get_if<稳定编码>(&f.内容);
            if (!v || type) 信息引用定义故障(L"正式概念类型标记损坏。"); type = *v;
        }
        if (type == 待完善特征概念节点类型) {
            auto 当前 = 按节点读取待完善特征概念(n);
            if (当前.状态 == 特征概念规则状态::值不存在 || 当前.状态 == 特征概念规则状态::前提已变化
                || (当前.信息 && 当前.信息->已完善))
                return {正式概念读取状态::前提已变化, {}};
            if (!当前.信息 || !当前.节点快照)
                信息引用定义故障(L"待完善特征概念身份不可读。");
            if (!信息定义快照相同(*start, *当前.节点快照)) return {正式概念读取状态::前提已变化, {}};
            return {正式概念读取状态::已读取, 正式概念身份保护{n, {std::move(*当前.节点快照)}, true}};
        }
        if (type != 特征概念节点类型) {
            const auto root = 读取特征类别根概念保护();
            if (root.状态 == 正式概念读取状态::前提已变化)
                return {正式概念读取状态::前提已变化, {}};
            if (root.状态 != 正式概念读取状态::已读取 || !root.信息 || root.信息->节点 != n) {
                if (type == 特征类别根节点类型)
                    信息引用定义故障(L"特征类别根类型节点不是owner唯一登记根。");
                return {};
            }
            const auto it = std::find_if(root.完整保护组.begin(), root.完整保护组.end(),
                [&](const auto& s) { return s.结构.节点.编码 == n; });
            if (it == root.完整保护组.end()) 信息引用定义故障(L"类别根完整保护缺少目标。");
            if (!信息定义快照相同(*start, *it) || !信息定义保护仍相同(root.完整保护组))
                return {正式概念读取状态::前提已变化, {}};
            return {正式概念读取状态::已读取, 正式概念身份保护{n, root.完整保护组}};
        }
        const auto p = 读取特征概念定义保护(n);
        if (p.前提已变化) return {正式概念读取状态::前提已变化, {}};
        if (p.状态 != 基础结构操作状态::已完成 || !p.信息 || p.预期节点组.empty())
            信息引用定义故障(L"正式材料概念已识别但完整保护读取失败。");
        if (p.信息->定义.节点 != n) 信息引用定义故障(L"正式材料概念身份与请求不一致。");
        auto snapshot = std::find_if(p.预期节点组.begin(), p.预期节点组.end(), [&](const auto& x) { return x.结构.节点.编码 == n; });
        if (snapshot == p.预期节点组.end()) 信息引用定义故障(L"正式概念完整保护漏目标。");
        if (!信息定义快照相同(*start, *snapshot)) return {正式概念读取状态::前提已变化, {}};
        if(!信息定义保护仍相同(p.预期节点组))return {正式概念读取状态::前提已变化,{}};
        return {正式概念读取状态::已读取, 正式概念身份保护{n, p.预期节点组}};
    } catch (...) { 信息引用定义故障(L"正式材料概念身份读取工程异常。"); }
}

新名称挂接概念批次结果 概念_特征类::解码名称挂接概念批次(
    稳定编码 概念,std::span<const 基础联合节点读取项> 批次) const {
    const auto keys=读取名称挂接解码结构();
    if(!keys)return {新名称挂接概念批次状态::未初始化};
    return 解码名称挂接概念批次(概念,批次,*keys);
}

std::optional<新名称挂接概念解码结构> 概念_特征类::读取名称挂接解码结构() const {
    std::lock_guard 锁(特征概念树互斥);
    if(!结构已初始化())return {};
    return 新名称挂接概念解码结构{特征概念树, 先天类型槽字段, 节点类型字段, 先天类型槽序号字段, 先天类型槽根字段, 先天类型槽记录类型, 特征概念节点类型, 材料类型字段, 比较规则字段, 聚合规则字段, 单位字段, 全材料值域字段, 概念集合值域字段, 至少一个概念字段, 非I64值域字段, 必含概念字段, I64值域字段, 结构化分量字段, 存在引用值域字段, 任务集合值域字段, 需求集合值域字段, 存在集合值域字段, 信息引用内容概念字段, 信息引用语义字段};
}

新名称挂接概念批次结果 概念_特征类::解码名称挂接概念批次(
    稳定编码 概念,std::span<const 基础联合节点读取项> 批次,const 新名称挂接概念解码结构& keys) {
    using 状态=新名称挂接概念批次状态;
    const auto& [特征概念树, 先天类型槽字段, 节点类型字段, 先天类型槽序号字段, 先天类型槽根字段, 先天类型槽记录类型, 特征概念节点类型, 材料类型字段, 比较规则字段, 聚合规则字段, 单位字段, 全材料值域字段, 概念集合值域字段, 至少一个概念字段, 非I64值域字段, 必含概念字段, I64值域字段, 结构化分量字段, 存在引用值域字段, 任务集合值域字段, 需求集合值域字段, 存在集合值域字段, 信息引用内容概念字段, 信息引用语义字段]=keys;
    if(!有效(概念))return {状态::信息不存在};
    std::set<稳定编码> 缺少,依赖;
    const auto find=[&](稳定编码 id)->const 基础联合节点读取项* {
        const auto it=std::find_if(批次.begin(),批次.end(),[&](const auto& item){return item.查询节点==id;});
        return it==批次.end() ? nullptr : &*it;
    };
    const auto root=find(特征概念树);
    if(!root)return {状态::需补快照,{},{},{特征概念树},{}};
    if(!root->快照 || root->快照->结构.节点.编码!=特征概念树)return {状态::信息不存在};
    bool bad=false;
    const auto single=[&](const 基础节点结构& node,稳定编码 key)->const 基础字段关系* {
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
    const auto number=[](const 基础字段关系* field)->std::optional<std::int64_t> {
        const auto* raw=field ? std::get_if<基础值>(&field->内容) : nullptr;
        const auto* value=raw ? std::get_if<std::int64_t>(&raw->材料) : nullptr;
        return value ? std::optional{*value} : std::nullopt;
    };
    std::optional<稳定编码> 槽根;
    std::vector<稳定编码> 槽记录;
    for(const auto& field:root->快照->结构.字段组)if(field.字段节点==先天类型槽字段) {
        const auto id=ref(&field);if(!id)return {状态::结构不可解码};
        槽记录.push_back(*id);
        const auto item=find(*id);
        if(!item){缺少.insert(*id);continue;}
        if(!item->快照 || item->快照->结构.节点.编码!=*id)return {状态::结构不可解码};
        const auto& node=item->快照->结构;
        const auto type=ref(single(node,节点类型字段));
        const auto ordinal=number(single(node,先天类型槽序号字段));
        const auto target=ref(single(node,先天类型槽根字段));
        if(bad || type!=先天类型槽记录类型 || !ordinal || *ordinal<0 || !target)
            return {状态::结构不可解码};
        if(*ordinal==static_cast<std::int64_t>(先天特征类型槽::概念名称挂接)) {
            if(槽根)return {状态::结构不可解码};
            槽根=*target;
        }
    }
    if(!缺少.empty())return {状态::需补快照,{},{},{缺少.begin(),缺少.end()},{}};
    if(!槽根)return {状态::槽未建立};
    std::set<稳定编码> visited;
    auto current=概念;
    const 基础联合节点快照* leaf=nullptr;
    稳定编码 类型根{};
    while(current!=特征概念树) {
        if(!visited.insert(current).second)return {状态::结构不可解码};
        const auto item=find(current);
        if(!item)return {状态::需补快照,{},{},{current},{}};
        if(!item->快照)return current==概念 ? 新名称挂接概念批次结果{状态::信息不存在}
            : 新名称挂接概念批次结果{状态::结构不可解码};
        if(item->快照->结构.节点.编码!=current)return {状态::结构不可解码};
        const auto type=ref(single(item->快照->结构,节点类型字段));
        if(bad || type!=特征概念节点类型)return {状态::结构不可解码};
        if(!leaf)leaf=&*item->快照;
        std::optional<稳定编码> parent;
        for(const auto& edge:item->快照->入向外部关系组)if(edge.类型==基础外部关系类型::父子) {
            if(parent || !有效(edge.源节点) || edge.目标节点!=current)return {状态::结构不可解码};
            parent=edge.源节点;
        }
        if(!parent)return {状态::结构不可解码};
        类型根=current;current=*parent;
    }
    if(!leaf || !有效(类型根))return {状态::结构不可解码};
    if(类型根!=*槽根)return {状态::不相容};
    const auto& node=leaf->结构;
    const auto material=number(single(node,材料类型字段));
    const auto compare=number(single(node,比较规则字段));
    const auto aggregate=number(single(node,聚合规则字段));
    if(bad || !material || !compare || !aggregate)return {状态::结构不可解码};
    if(*material!=static_cast<std::int64_t>(特征概念材料物理类型::信息节点引用)
        || *compare!=static_cast<std::int64_t>(特征概念比较规则::信息引用身份精确)
        || *aggregate!=static_cast<std::int64_t>(特征概念聚合规则::不自动聚合))return {状态::能力未支持};
    const auto 内容=ref(single(node,信息引用内容概念字段));
    const auto 语义=number(single(node,信息引用语义字段));
    if(bad || !内容 || 语义!=static_cast<std::int64_t>(信息引用语义::概念定义)
        || single(node,单位字段))return {状态::结构不可解码};
    特征概念定义 definition;
    definition.材料类型=特征概念材料物理类型::信息节点引用;
    definition.比较规则=特征概念比较规则::信息引用身份精确;
    definition.聚合规则=特征概念聚合规则::不自动聚合;
    definition.值域=特征概念信息引用值域{信息引用语义::概念定义,*内容};
    依赖.insert(*内容);
    for(const auto id:依赖) {
        const auto item=find(id);
        if(!item)缺少.insert(id);
        else if(!item->快照 || item->快照->结构.节点.编码!=id)return {状态::结构不可解码};
    }
    if(!缺少.empty())return {状态::需补快照,{},{},{缺少.begin(),缺少.end()},{依赖.begin(),依赖.end()}};
    基础只读预期 预期;
    const auto protectNode=[&](稳定编码 id) { 预期.节点组.push_back(基础节点{id}); };
    const auto protectField=[&](const 基础联合节点快照& snapshot,稳定编码 key) {
        protectNode(key);
        基础只读字段集合预期 item{snapshot.结构.节点.编码,key,{},{}};
        for(const auto& field:snapshot.结构.字段组)if(field.字段节点==key)item.字段组.push_back(field);
        预期.字段集合组.push_back(std::move(item));
    };
    protectNode(特征概念树);
    protectField(*root->快照,先天类型槽字段);
    for(const auto id:槽记录) {
        const auto item=find(id); // 上方已确认该批次包含每个槽。
        protectNode(id);
        for(const auto key:{节点类型字段,先天类型槽序号字段,先天类型槽根字段})
            protectField(*item->快照,key);
    }
    for(const auto id:visited) {
        const auto item=find(id); // 上位链完全来自同一批次。
        protectNode(id);
        protectField(*item->快照,节点类型字段);
        基础只读外部关系集合预期 edges{id,false,基础外部关系类型::父子,{},{},{}};
        for(const auto& edge:item->快照->入向外部关系组)
            if(edge.类型==基础外部关系类型::父子)edges.关系组.push_back(edge);
        预期.外部关系集合组.push_back(std::move(edges));
    }
    for(const auto key:{材料类型字段,比较规则字段,聚合规则字段,单位字段,全材料值域字段,
        概念集合值域字段,至少一个概念字段,非I64值域字段,必含概念字段,I64值域字段,
        结构化分量字段,存在引用值域字段,任务集合值域字段,需求集合值域字段,
        存在集合值域字段,信息引用内容概念字段,信息引用语义字段}) protectField(*leaf,key);
    for(const auto id:依赖)protectNode(id);
    return {状态::已解码,类型根,std::move(definition),{}, {依赖.begin(),依赖.end()},std::move(预期)};
}

先天特征类型槽结果 概念_特征类::读取当前先天特征类型槽(std::uint32_t number) const noexcept {
    using S = 特征概念规则状态;
    try {
        std::lock_guard 锁(特征概念树互斥);
        if (!是固定先天槽(number)) return {};
        if (!结构已初始化()) return {S::读取接口未装配, {}, {}};
        const auto 登记组 = 全局基础数据集.查询字段(特征概念树, 先天类型槽字段);
        for (const auto& 登记 : 登记组) {
            const auto* n = std::get_if<稳定编码>(&登记.内容);
            if (!n) 信息引用定义故障(L"当前先天槽登记不是引用。");
            const auto 读 = 全局基础数据集.查询节点组完整结构({*n});
            if (读.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}, {}};
            if (读.状态 != 基础结构操作状态::已完成 || 读.节点组.size() != 1 || !读.节点组[0].快照)
                信息引用定义故障(L"当前先天槽记录不可读。");
            const auto& 字段组 = 读.节点组[0].快照->结构.字段组;
            std::optional<std::int64_t> 序号;
            std::optional<稳定编码> 类型根;
            for (const auto& f : 字段组) {
                if (f.字段节点 == 先天类型槽序号字段) {
                    const auto* v = std::get_if<基础值>(&f.内容);
                    const auto* i = v ? std::get_if<std::int64_t>(&v->材料) : nullptr;
                    if (!i) 信息引用定义故障(L"当前先天槽序号不能解码。");
                    序号 = *i;
                } else if (f.字段节点 == 先天类型槽根字段) {
                    const auto* r = std::get_if<稳定编码>(&f.内容);
                    if (!r) 信息引用定义故障(L"当前先天槽类型不能解码。");
                    类型根 = *r;
                }
            }
            if (!序号 || !类型根) 信息引用定义故障(L"当前先天槽缺少定位字段。");
            if (*序号 == static_cast<std::int64_t>(number)) return {S::已完成, 类型根, {}};
        }
        return {S::值不存在, {}, {}};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}, {}}; }
    catch (const std::length_error&) { return {S::资源失败, {}, {}}; }
    catch (...) { 信息引用定义故障(L"当前先天槽定位读取异常。"); }
}

先天特征类型槽结果 概念_特征类::读取先天特征类型槽(std::uint32_t number) const noexcept {
    try {
        std::lock_guard 锁(特征概念树互斥);
        using S = 特征概念规则状态;
        if (!是固定先天槽(number)) return {};
        if (!结构已初始化()) return {S::读取接口未装配, {}, {}};
        if (!结构仍存在()) 信息引用定义故障(L"先天槽schema不完整。");
        const auto root = 信息定义快照(特征概念树); if (!root) 信息引用定义故障(L"先天槽组织根丢失。");
        std::optional<稳定编码> found;
        std::set<std::uint32_t> 已见序号;
        std::vector<基础联合节点快照> protections{*root};
        for (const auto& f : root->结构.字段组) {
            if (f.字段节点 != 先天类型槽字段) continue;
            const auto* id = std::get_if<稳定编码>(&f.内容);
            if (!id || !有效(*id)) 信息引用定义故障(L"先天槽登记引用损坏。");
            const auto record = 信息定义快照(*id); if (!record) 信息引用定义故障(L"先天槽记录丢失。");
            std::optional<稳定编码> type, ft; std::optional<std::int64_t> ordinal;
            for (const auto& field : record->结构.字段组) {
                if (field.字段节点 == 节点类型字段 || field.字段节点 == 先天类型槽根字段) {
                    const auto* p = std::get_if<稳定编码>(&field.内容);
                    auto& dest = field.字段节点 == 节点类型字段 ? type : ft;
                    if (!p || !有效(*p) || dest) 信息引用定义故障(L"先天槽字段损坏或重复。"); dest = *p;
                } else if (field.字段节点 == 先天类型槽序号字段) {
                    const auto* v = std::get_if<基础值>(&field.内容); const auto* p = v ? std::get_if<std::int64_t>(&v->材料) : nullptr;
                    if (!p || ordinal) 信息引用定义故障(L"先天槽序号损坏或重复。"); ordinal = *p;
                } else 信息引用定义故障(L"先天槽包含未知字段。");
            }
            if (type != 先天类型槽记录类型 || !ft || !ordinal || *ordinal < 0 || *ordinal > UINT32_MAX
                || !是固定先天槽(static_cast<std::uint32_t>(*ordinal)) || !已见序号.insert(static_cast<std::uint32_t>(*ordinal)).second)
                信息引用定义故障(L"先天槽记录身份、序号或唯一性不合法。");
            if (static_cast<std::uint32_t>(*ordinal) != number) continue;
            if (found) 信息引用定义故障(L"先天槽存在重复登记。");
            found = *ft; protections.push_back(*record);
        }
        if (!found) {
            const auto now = 信息定义快照(特征概念树);
            if (!now || !信息定义快照相同(*root, *now)) return {S::前提已变化, {}, {}};
            return {S::值不存在, {}, {*root}};
        }
        const auto definition = 读取特征概念定义保护(*found);
        if (definition.前提已变化) return {S::前提已变化, {}, {}};
        if (definition.状态 != 基础结构操作状态::已完成 || !definition.信息 || definition.信息->类型根 != *found)
            信息引用定义故障(L"先天槽目标不是正式完整FT根。");
        const auto normalized = 规范化定义(转为定义(definition.信息->定义));
        if (!normalized || normalized->单位
            || (number != 先天特征类型槽::概念名称挂接 && normalized->聚合规则 != 特征概念聚合规则::不自动聚合)
            || !固定槽定义相容(number, *normalized))
            信息引用定义故障(L"先天槽正式定义与固定语义不相容。");
        if (!合并正式定义保护(protections, definition.预期节点组)) return {S::前提已变化, {}, {}};
        if (number == 先天特征类型槽::所属整体) {
            if (!概念身份范围读取_) return {S::读取接口未装配, {}, {}};
            const auto 存在根 = 概念身份范围读取_->读取存在根概念保护();
            if (存在根.状态 == 正式概念读取状态::前提已变化) return {S::前提已变化, {}, {}};
            if (!存在根.信息 || 存在根.状态 != 正式概念读取状态::已读取)
                return {S::读取接口未装配, {}, {}};
            if (std::get<特征概念存在引用值域>(normalized->值域).存在概念节点 != 存在根.信息->节点)
                信息引用定义故障(L"所属整体先天槽未引用正式存在根。");
            if (!合并正式定义保护(protections, 存在根.完整保护组))
                return {S::前提已变化, {}, {}};
        }
        const auto now = 信息定义快照(特征概念树);
        if (!now || !信息定义快照相同(*root, *now)) return {S::前提已变化, {}, {}};
        if(!信息定义保护仍相同(protections))return {S::前提已变化,{},{}};
        std::optional<稳定编码> 正式指代FT;
        if (number == 先天特征类型槽::指代关系) {
            const auto C = std::find_if(protections.begin(), protections.end(), [&](const auto& 快照) {
                return 快照.结构.节点.编码 == *found;
            });
            if (C == protections.end()) 信息引用定义故障(L"指代关系完整域根缺少保护。");
            for (const auto& f : C->结构.字段组) {
                if (f.字段节点 != 指代正式类型关联字段) continue;
                const auto* n = std::get_if<稳定编码>(&f.内容);
                if (!n || !有效(*n) || 正式指代FT) 信息引用定义故障(L"指代关系正式类型绑定损坏。");
                正式指代FT = *n;
            }
            if (!正式指代FT) 信息引用定义故障(L"指代关系完整域根缺少正式类型。");
        }
        return {S::已完成, found, std::move(protections), 正式指代FT};
    } catch (...) { 信息引用定义故障(L"读取先天FT槽工程异常。"); }
}

先天特征类型槽结果 概念_特征类::建立或取得先天特征类型槽(
    const 先天特征类型槽请求& input, const 新_特征值类& values,
    std::span<const 正式概念身份读取接口* const> readers) noexcept {
    try {
        using S = 特征概念规则状态;
        if (!是固定先天槽(input.语义序号)) return {};
        const auto normalized = 规范化定义(input.定义);
        if (!normalized || normalized->单位) return {};
        if (input.语义序号 != 先天特征类型槽::概念名称挂接
            && input.语义序号 != 先天特征类型槽::词典来源批次
            && (normalized->聚合规则 != 特征概念聚合规则::不自动聚合
                || (normalized->材料类型 != 特征概念材料物理类型::I64标量
                    && normalized->材料类型 != 特征概念材料物理类型::信息节点引用
                    && !(input.语义序号 == 先天特征类型槽::服务权限
                        && normalized->材料类型 == 特征概念材料物理类型::U64数组)
                    && !(input.语义序号 == 先天特征类型槽::所属整体
                        && normalized->材料类型 == 特征概念材料物理类型::存在节点引用)
                    && !(input.语义序号 == 先天特征类型槽::引用内容需求
                        && normalized->材料类型 == 特征概念材料物理类型::需求节点引用)))) return {};
        if (!固定槽定义相容(input.语义序号, *normalized)) return {};
        const bool 指代槽 = input.语义序号 == 先天特征类型槽::指代关系;
        if (指代槽 != input.指代正式类型.has_value()) return {};
        if (指代槽) {
            const auto* 域 = std::get_if<特征概念信息引用值域>(&normalized->值域);
            if (!域 || 域->内容概念 != input.指代正式类型->内容范围()) return {};
        }
        // 全部外部身份在取得本owner写锁之前采集；span及reader不存入任何字段或成员。
        std::vector<基础联合节点快照> external;
        if (const auto* domain = std::get_if<特征概念信息引用值域>(&normalized->值域)) {
            bool proved = false, missing = false;
            for (const auto* reader : readers) {
                if (!reader) { missing = true; continue; }
                const auto p = reader->读取正式概念身份保护(domain->内容概念);
                if (p.状态 == 正式概念读取状态::前提已变化) return {S::前提已变化, {}, {}};
                if (p.状态 == 正式概念读取状态::依赖未就绪) { missing = true; continue; }
                if (p.状态 == 正式概念读取状态::非本提供者概念) continue;
                if (p.状态 != 正式概念读取状态::已读取 || !p.身份
                    || p.身份->概念节点 != domain->内容概念 || p.身份->完整保护组.empty())
                    信息引用定义故障(L"正式概念提供者返回无效身份或不完整保护。");
                if (!合并正式定义保护(external, p.身份->完整保护组)) return {S::前提已变化, {}, {}};
                proved = true;
            }
            if (!proved) return {missing || readers.empty() ? S::读取接口未装配 : S::入口拒绝, {}, {}};
        }
        std::lock_guard 锁(特征概念树互斥);
        if (!结构已初始化()) return {S::读取接口未装配, {}, {}};
        if (!结构仍存在() || (特征值读取服务_ && 特征值读取服务_ != &values))
            信息引用定义故障(L"先天槽owner或schema不符。");
        if (input.语义序号 == 先天特征类型槽::所属整体) {
            if (!概念身份范围读取_) return {S::读取接口未装配, {}, {}};
            const auto 存在根 = 概念身份范围读取_->读取存在根概念保护();
            if (存在根.状态 == 正式概念读取状态::前提已变化) return {S::前提已变化, {}, {}};
            if (!存在根.信息 || 存在根.状态 != 正式概念读取状态::已读取)
                return {S::读取接口未装配, {}, {}};
            if (std::get<特征概念存在引用值域>(normalized->值域).存在概念节点 != 存在根.信息->节点)
                return {};
            if (!合并正式定义保护(external, 存在根.完整保护组))
                return {S::前提已变化, {}, {}};
        }
        const auto old = 读取先天特征类型槽(input.语义序号);
        if (old.状态 == S::前提已变化) return old;
        if (old.类型根) {
            const auto d = 获取特征概念(*old.类型根);
            if (!d) 信息引用定义故障(L"先天槽正式定义不可读。");
            if (!结构定义相同(转为定义(*d), *normalized, &values)) return {};
            if (指代槽) {
                if (old.指代正式类型 != input.指代正式类型->节点()) return {};
                const auto 核验 = 全局基础数据集.核验只读预期(input.指代正式类型->窄预期());
                if (核验 == 基础节点组追加状态::资源失败) return {S::资源失败, {}, {}};
                if (核验 != 基础节点组追加状态::已完成) return {S::前提已变化, {}, {}};
            }
            auto out = old;
            if (!合并正式定义保护(out.完整保护组, external)) return {S::前提已变化, {}, {}};
            if(!信息定义保护仍相同(out.完整保护组))return {S::前提已变化,{},{}};
            out.状态 = S::无变化; return out;
        }
        if (old.状态 != S::值不存在 || old.完整保护组.empty()) 信息引用定义故障(L"先天槽缺少明确空槽依据。");
        基础节点组追加请求 请求; 请求.预期联合节点组 = old.完整保护组;
        if (!合并正式定义保护(请求.预期联合节点组, external)) return {S::前提已变化, {}, {}};
        for (const auto n : {节点类型字段, 特征概念节点类型, 材料类型字段, 比较规则字段, 聚合规则字段,
            当前引用实例数字段, I64值域字段, 信息引用语义字段, 信息引用内容概念字段,全材料值域字段, 存在引用值域字段,
            先天类型槽记录类型, 先天类型槽字段, 先天类型槽序号字段, 先天类型槽根字段}) {
            const auto s = 信息定义快照(n); if (!s) 信息引用定义故障(L"先天FT槽schema端点丢失。");
            if (!合并正式定义保护(请求.预期联合节点组, {*s})) return {S::前提已变化, {}, {}};
        }
        基础组内新节点 ft;
        ft.字段组 = {{节点类型字段, 特征概念节点类型}, {材料类型字段, 基础值{static_cast<std::int64_t>(normalized->材料类型)}},
            {比较规则字段, 基础值{static_cast<std::int64_t>(normalized->比较规则)}},
            {聚合规则字段, 基础值{static_cast<std::int64_t>(normalized->聚合规则)}}, {当前引用实例数字段, 基础值{std::int64_t{0}}}};
        if (const auto* i = std::get_if<std::vector<特征概念I64闭区间>>(&normalized->值域)) {
            std::vector<std::int64_t> flat; for (const auto& v : *i) { flat.push_back(v.下界); flat.push_back(v.上界); }
            ft.字段组.push_back({I64值域字段, 基础值{基础原始值{std::move(flat)}}});
        } else if (const auto* r = std::get_if<特征概念信息引用值域>(&normalized->值域)) {
            ft.字段组.push_back({信息引用语义字段, 基础值{static_cast<std::int64_t>(r->语义)}});
            ft.字段组.push_back({信息引用内容概念字段, r->内容概念});
        } else if (const auto* 范围 = std::get_if<特征概念存在引用值域>(&normalized->值域)) {
            ft.字段组.push_back({存在引用值域字段, 范围->存在概念节点});
        } else if((input.语义序号==先天特征类型槽::引用内容需求
                || input.语义序号==先天特征类型槽::概念名称挂接
                || input.语义序号==先天特征类型槽::词典来源批次
                || input.语义序号==先天特征类型槽::服务权限)
            &&std::holds_alternative<特征概念全材料值域>(normalized->值域)) {
            ft.字段组.push_back({全材料值域字段,基础值{std::int64_t{1}}});
        } else return {};
        for (const auto name : normalized->名称关系) {
            const auto s = 信息定义快照(name); if (!s) return {};
            if (!合并正式定义保护(请求.预期联合节点组, {*s})) return {S::前提已变化, {}, {}};
            ft.字段组.push_back({名称关系字段, name});
        }
        if (指代槽) {
            请求.只读预期 = input.指代正式类型->窄预期();
            请求.只读预期.节点组.push_back({指代正式类型关联字段});
            ft.字段组.push_back({指代正式类型关联字段, input.指代正式类型->节点()});
        }
        请求.新节点组.push_back(std::move(ft));
        请求.新节点组.push_back({{{节点类型字段, 先天类型槽记录类型},
            {先天类型槽序号字段, 基础值{static_cast<std::int64_t>(input.语义序号)}}, {先天类型槽根字段, 基础组内节点引用{0}}}});
        请求.追加字段组.push_back({特征概念树, 先天类型槽字段, 基础组内节点引用{1}});
        请求.追加外部关系组.push_back({特征概念树, 基础组内节点引用{0}, 基础外部关系类型::父子, 0});
        const auto q = 全局基础数据集.原子追加节点组(请求);
        if (q.状态 == 基础节点组追加状态::预期不符) return {S::前提已变化, {}, {}};
        if (q.状态 != 基础节点组追加状态::已完成 || q.新节点组.size() != 2)
            信息引用定义故障(L"先天FT根及槽同批发布失败。");
        const auto result = 读取先天特征类型槽(input.语义序号);
        if (result.状态 != S::已完成 || result.类型根 != q.新节点组[0])
            信息引用定义故障(L"先天FT槽已发表但读回不符，保留已发表定义。");
        return result;
    } catch (...) { 信息引用定义故障(L"先天FT槽创建出现工程异常，已发表定义保留。"); }
}


基础片段封存结果 概念_特征类::封存建立名称参与(
    const 基础节点组追加请求& 名称请求, std::size_t 名称槽, 稳定编码 概念) const {
    std::lock_guard 锁(特征概念树互斥);
    auto 请求 = 名称请求;
    const auto 读取 = 全局基础数据集.查询节点组完整结构({概念});
    if (读取.状态 == 基础结构操作状态::资源失败)
        return {基础节点组追加状态::资源失败, {}};
    if (读取.状态 == 基础结构操作状态::节点不存在
        || (读取.状态 == 基础结构操作状态::已完成 && 读取.节点组.size() == 1
            && !读取.节点组.front().快照)) return {基础节点组追加状态::节点不存在, {}};
    if (读取.状态 != 基础结构操作状态::已完成 || 读取.节点组.size() != 1)
        throw std::logic_error("concept name publication host read failed");
    请求.预期联合节点组.push_back(*读取.节点组.front().快照);
    请求.追加字段组.push_back({概念, 名称关系字段, 基础组内节点引用{名称槽}});
    return 全局基础数据集.封存原子追加片段(请求);
}

基础片段封存结果 概念_特征类::封存删除名称参与(稳定编码 概念, 稳定编码 名称) const {
    std::lock_guard 锁(特征概念树互斥);
    const auto 读取 = 全局基础数据集.查询节点组完整结构({概念, 名称});
    if (读取.状态 == 基础结构操作状态::资源失败)
        return {基础节点组追加状态::资源失败, {}};
    if (读取.状态 == 基础结构操作状态::节点不存在)
        return {基础节点组追加状态::节点不存在, {}};
    if (读取.状态 != 基础结构操作状态::已完成 || 读取.节点组.size() != 2)
        throw std::logic_error("concept name removal host read failed");
    基础节点组追加请求 请求;
    for (const auto& 项 : 读取.节点组) {
        if (!项.快照) return {基础节点组追加状态::节点不存在, {}};
        请求.预期联合节点组.push_back(*项.快照);
        if (项.查询节点 != 概念) continue;
        for (const auto& 字段 : 项.快照->结构.字段组)
            if (字段.字段节点 == 名称关系字段
                && std::get<稳定编码>(字段.内容) == 名称)
                请求.删除字段关系组.push_back(字段.编码);
    }
    if (请求.删除字段关系组.size() != 1)
        throw std::logic_error("concept name removal requires its current backlink");
    return 全局基础数据集.封存原子追加片段(请求);
}
特征概念恢复读回结果 读取恢复特征概念结构(const 基础持久视图& 视图) noexcept {
    using S = 基础结构操作状态;
    try {
        std::array<std::string_view, 特征概念自键组.size()> 标记{};
        for (std::size_t i = 0; i < 标记.size(); ++i) 标记[i] = 特征概念自键组[i].标记;
        const auto 键组 = 读取基础结构自键(视图, 标记);
        if (键组.状态 != S::已完成) return {键组.状态};
        if (键组.节点组.size() != 标记.size()) return {S::内部不一致};

        // 这里只用表内地址识别槽位，不读取运行期的结构编码。
        const auto 键 = [&](const 稳定编码* 位置) {
            const auto 项 = std::ranges::find(特征概念自键组, 位置, &特征概念自键位置::节点);
            return 项 == 特征概念自键组.end()
                ? 稳定编码{} : 键组.节点组[static_cast<std::size_t>(项 - 特征概念自键组.begin())];
        };

        const auto& 数据 = 视图.结构();
        const auto 根 = 键(&特征概念树);
        const auto 类型字段 = 键(&节点类型字段);
        const auto 槽字段 = 键(&先天类型槽字段);
        const auto 槽类型 = 键(&先天类型槽记录类型);
        const auto 槽序号 = 键(&先天类型槽序号字段);
        const auto 槽根字段 = 键(&先天类型槽根字段);
        std::set<std::uint32_t> 已见序号;
        稳定编码 批次FT, 权限FT;
        for (const auto& 引用 : 数据.查询字段(根, 槽字段)) {
            const auto* 槽 = std::get_if<稳定编码>(&引用.内容);
            if (!槽) return {S::内部不一致};
            const auto 记录 = 数据.查询完整节点结构(*槽);
            if (记录.状态 == S::资源失败) return {S::资源失败};
            if (记录.状态 != S::已完成 || !记录.结构 || 记录.结构->字段组.size() != 3)
                return {S::内部不一致};
            const auto& 字段组 = 记录.结构->字段组;
            const auto 找 = [&](稳定编码 k) {
                return std::ranges::find(字段组, k, &基础字段关系::字段节点);
            };
            const auto 类型 = 找(类型字段);
            const auto 序号 = 找(槽序号);
            const auto 类型根 = 找(槽根字段);
            if (类型 == 字段组.end() || 类型->内容 != 基础字段内容{槽类型}
                || 序号 == 字段组.end() || 类型根 == 字段组.end())
                return {S::内部不一致};
            const auto* 序号值 = std::get_if<基础值>(&序号->内容);
            const auto* 数 = 序号值 ? std::get_if<std::int64_t>(&序号值->材料) : nullptr;
            const auto* FT = std::get_if<稳定编码>(&类型根->内容);
            if (!数 || *数 < 0 || *数 > (std::numeric_limits<std::uint32_t>::max)() || !FT)
                return {S::内部不一致};
            const auto 语义序号 = static_cast<std::uint32_t>(*数);
            if (!是固定先天槽(语义序号) || !已见序号.insert(语义序号).second)
                return {S::内部不一致};
            if (语义序号 == 先天特征类型槽::词典来源批次) 批次FT = *FT;
            if (语义序号 == 先天特征类型槽::服务权限) 权限FT = *FT;
        }
        if (!有效(批次FT) || !有效(权限FT)) return {S::节点不存在};
        if (批次FT == 权限FT) return {S::内部不一致};

        const auto 核对槽定义 = [&](稳定编码 FT, 特征概念材料物理类型 物理类型) {
            const auto 保护 = 数据.查询完整节点结构(FT);
            if (保护.状态 == S::资源失败) return S::资源失败;
            if (保护.状态 != S::已完成 || !保护.结构) return S::内部不一致;
            const auto 父边 = 数据.查询目标关系(FT, 基础外部关系类型::父子);
            if (父边.size() != 1 || 父边.front().源节点 != 根 || 父边.front().角色或顺序 != 0)
                return S::内部不一致;

            const auto 整数 = [](auto 值) -> 基础字段内容 {
                return 基础值{static_cast<std::int64_t>(值)};
            };
            const std::array<std::pair<稳定编码, 基础字段内容>, 5> 预期{{
                {类型字段, 键(&特征概念节点类型)},
                {键(&材料类型字段), 整数(物理类型)},
                {键(&比较规则字段), 整数(特征概念比较规则::完整材料精确)},
                {键(&聚合规则字段), 整数(特征概念聚合规则::不自动聚合)},
                {键(&全材料值域字段), 整数(1)}
            }};
            const auto 计数字段 = 键(&当前引用实例数字段);
            const auto 名称字段 = 键(&名称关系字段);
            std::array<bool, 预期.size()> 已见{};
            bool 已见计数 = false;
            for (const auto& 字段 : 保护.结构->字段组) {
                if (字段.字段节点 == 计数字段) {
                    const auto* 值 = std::get_if<基础值>(&字段.内容);
                    const auto* 数 = 值 ? std::get_if<std::int64_t>(&值->材料) : nullptr;
                    if (已见计数 || !数 || *数 < 0) return S::内部不一致;
                    已见计数 = true;
                    continue;
                }
                if (字段.字段节点 == 名称字段) {
                    if (!std::holds_alternative<稳定编码>(字段.内容)) return S::内部不一致;
                    continue;
                }
                const auto 项 = std::ranges::find(预期, 字段.字段节点,
                    &std::pair<稳定编码, 基础字段内容>::first);
                if (项 == 预期.end() || 项->second != 字段.内容) return S::内部不一致;
                const auto i = static_cast<std::size_t>(项 - 预期.begin());
                if (已见[i]) return S::内部不一致;
                已见[i] = true;
            }
            if (!已见计数 || !std::ranges::all_of(已见, [](bool 值) { return 值; }))
                return S::内部不一致;
            return S::已完成;
        };
        const auto 批次状态 = 核对槽定义(批次FT, 特征概念材料物理类型::UTF8字符串);
        if (批次状态 != S::已完成) return {批次状态};
        const auto 权限状态 = 核对槽定义(权限FT, 特征概念材料物理类型::U64数组);
        if (权限状态 != S::已完成) return {权限状态};

        std::array<std::string_view, 先天概念自键组.size()> 角色标记{};
        for (std::size_t i = 0; i < 角色标记.size(); ++i) 角色标记[i] = 先天概念自键组[i].标记;
        const auto 角色组 = 读取基础结构自键(视图, 角色标记);
        if (角色组.状态 != S::已完成) return {角色组.状态};
        if (角色组.节点组.size() != 角色标记.size()) return {S::内部不一致};
        for (const auto 节点 : 角色组.节点组) {
            if (节点 == 批次FT || 节点 == 权限FT || std::ranges::find(键组.节点组, 节点) != 键组.节点组.end())
                return {S::内部不一致};
        }

        const auto I64 = [](auto 值) -> 基础字段内容 { return 基础值{static_cast<std::int64_t>(值)}; };
        const auto 唯一字段 = [](const 基础节点结构& 结构, 稳定编码 字段) -> const 基础字段关系* {
            if (std::ranges::count(结构.字段组, 字段, &基础字段关系::字段节点) != 1) return nullptr;
            return &*std::ranges::find(结构.字段组, 字段, &基础字段关系::字段节点);
        };
        const auto 相等 = [&](const 基础节点结构& 结构, 稳定编码 字段, const 基础字段内容& 内容) {
            const auto* 项 = 唯一字段(结构, 字段);
            return 项 && 项->内容 == 内容;
        };
        const auto 整数值 = [&](const 基础节点结构& 结构, 稳定编码 字段) {
            const auto* 项 = 唯一字段(结构, 字段);
            const auto* 值 = 项 ? std::get_if<基础值>(&项->内容) : nullptr;
            return 值 ? std::get_if<std::int64_t>(&值->材料) : nullptr;
        };
        const auto 毫米 = 键(&先天概念.毫米单位);
        const auto 定义组 = 构造先天概念根定义(毫米, {键(&三维坐标X角色), 键(&三维坐标Y角色), 键(&三维坐标Z角色),
            键(&三维尺寸X跨度角色), 键(&三维尺寸Y跨度角色), 键(&三维尺寸Z跨度角色),
            键(&RGB红色角色), 键(&RGB绿色角色), 键(&RGB蓝色角色)});
        for (std::size_t i = 0; i < 定义组.size(); ++i) {
            const auto 节点 = 角色组.节点组[i];
            const auto& 定义 = 定义组[i];
            const auto 读 = 数据.查询完整节点结构(节点);
            if (读.状态 == S::资源失败) return {S::资源失败};
            if (读.状态 != S::已完成 || !读.结构 || 读.结构->节点.编码 != 节点) return {S::内部不一致};
            const auto 父边 = 数据.查询目标关系(节点, 基础外部关系类型::父子);
            if (父边.size() != 1 || 父边.front().源节点 != 根 || 父边.front().角色或顺序 != 0)
                return {S::内部不一致};

            const auto& 结构 = *读.结构;
            const auto* 计数 = 整数值(结构, 键(&当前引用实例数字段));
            if (!计数 || *计数 < 0 || !相等(结构, 类型字段, 键(&特征概念节点类型))
                || !相等(结构, 键(&材料类型字段), I64(定义.材料类型))
                || !相等(结构, 键(&比较规则字段), I64(定义.比较规则))
                || !相等(结构, 键(&聚合规则字段), I64(定义.聚合规则))) return {S::内部不一致};

            const auto 分量字段 = 键(&结构化分量字段);
            const auto 全域字段 = 键(&全材料值域字段);
            const auto* 结构域 = std::get_if<特征概念结构化I64值域>(&定义.值域);
            std::set<稳定编码> 分量节点;
            std::set<std::int64_t> 分量顺序;
            for (const auto& 字段 : 结构.字段组) {
                if (字段.字段节点 == 键(&名称关系字段)) {
                    const auto* 引用 = std::get_if<稳定编码>(&字段.内容);
                    if (!引用 || !数据.查询节点(*引用)) return {S::内部不一致};
                    continue;
                }
                if (字段.字段节点 == 节点 || 字段.字段节点 == 类型字段
                    || 字段.字段节点 == 键(&材料类型字段) || 字段.字段节点 == 键(&比较规则字段)
                    || 字段.字段节点 == 键(&聚合规则字段) || 字段.字段节点 == 键(&当前引用实例数字段)) continue;
                if (!结构域 && 字段.字段节点 == 全域字段) continue;
                if (!结构域 || 字段.字段节点 != 分量字段) return {S::内部不一致};
                const auto* 分量 = std::get_if<稳定编码>(&字段.内容);
                if (!分量 || !分量节点.insert(*分量).second) return {S::内部不一致};
                const auto 子 = 数据.查询完整节点结构(*分量);
                if (子.状态 == S::资源失败) return {S::资源失败};
                if (子.状态 != S::已完成 || !子.结构 || 子.结构->节点.编码 != *分量) return {S::内部不一致};
                const auto* 顺序 = 整数值(*子.结构, 键(&分量顺序字段));
                if (!顺序 || *顺序 < 0 || static_cast<std::size_t>(*顺序) >= 结构域->分量.size()
                    || !分量顺序.insert(*顺序).second) return {S::内部不一致};
                const auto& 预期 = 结构域->分量[static_cast<std::size_t>(*顺序)];
                std::vector<std::int64_t> 区间;
                for (const auto& 项 : 预期.值域) {
                    区间.push_back(项.下界);
                    区间.push_back(项.上界);
                }
                if (子.结构->字段组.size() != (预期.单位 ? 6u : 5u)
                    || !相等(*子.结构, 类型字段, 键(&结构化分量节点类型))
                    || !相等(*子.结构, 键(&分量角色字段), 预期.角色)
                    || !相等(*子.结构, 键(&分量材料类型字段), I64(特征概念材料物理类型::I64标量))
                    || !相等(*子.结构, 键(&分量I64值域字段), 基础值{std::move(区间)})
                    || (预期.单位 && !相等(*子.结构, 键(&分量单位字段), *预期.单位))) return {S::内部不一致};
            }
            if (结构域 ? 分量顺序.size() != 结构域->分量.size() : !相等(结构, 全域字段, I64(1)))
                return {S::内部不一致};
        }

        const auto& 角色 = 角色组.节点组;
        特征概念恢复读回结果 结果{S::已完成, 根, 批次FT, 键组.节点组.size(), 权限FT};
        std::ranges::copy(键组.节点组, 结果.结构键.begin());
        结果.先天 = {毫米, 键(&先天概念.摄氏度单位), 角色[0], 角色[1], 角色[2], 角色[3], 角色[4],
            角色[5], 角色[6], 角色[7], 角色[8]};
        return 结果;
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (const std::length_error&) {
        return {S::资源失败};
    } catch (...) {
        信息引用定义故障(L"恢复特征概念结构只读复核发生未预期工程异常。");
    }
}

} // namespace 海中鱼巣
