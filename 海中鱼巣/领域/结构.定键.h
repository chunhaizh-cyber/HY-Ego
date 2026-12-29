#pragma once

#include "结构.特征值.h"
#include <new>
#include <span>
#include <stdexcept>

namespace 海中鱼巣 {
enum class 重构_结构结论 {
    就绪, 已读, 新建, 复用, 未初始化, 输入非法, 未找到, 非本类, 材料缺失,
    重复, 损坏, 前提变化, 引用冲突, 并发冲突, 资源失败, 停门, 保存故障,
    发布未定, 已发表读回失败, 内部不一致, 范围未开放
};
enum class 重构_结构步骤 { 输入, 定位, 核验, 封存, 发布, 独读, 交付 };
struct 重构_结构回执 {
    重构_结构结论 状态 = 重构_结构结论::内部不一致;
    重构_结构步骤 步骤 = 重构_结构步骤::输入;
    std::optional<基础数据::回执> 底座;
    std::optional<基础数据::发布结果> 发表;
    std::optional<重构_结构结论> 读回原因;
};

namespace 定键内部 {
using 判 = 重构_结构结论;
using 步 = 重构_结构步骤;
using 答 = 重构_结构回执;
inline constexpr auto 类型标记 = "HY-Ego/4110/节点类型字段节点/v1";
判 映射失败(基础数据::结论) noexcept;
void 失败(答&, 判) noexcept;
template<class 结果, class 操作>
结果 受理(操作 执行) noexcept {
    结果 回;
    try { 执行(回); }
    catch (const std::bad_alloc&) { 失败(回, 判::资源失败); }
    catch (const std::length_error&) { 失败(回, 判::资源失败); }
    catch (...) { 失败(回, 判::内部不一致); }
    return 回;
}

基础数据::读取项 标记项(const char*);
bool 正确标记(const std::vector<基础数据::命中>&, const char*, const 基础数据::稳定码&, 答&);
bool 取(新_基础数据集&, const 基础数据::读取请求&, 基础数据::读取结果&, 答&);
bool 取保护(新_基础数据集&, const 基础数据::读取请求&, 基础数据::读取结果&,
    基础数据::变化组&, 答&);
bool 初始化键(新_基础数据集&, 重构_引导方式, std::span<const char* const>,
    std::span<基础数据::稳定码>, 答&, std::span<const std::size_t> 类型位 = {});
bool 核引用(const std::vector<基础数据::命中>&, const 基础数据::稳定码& 宿主,
    const 基础数据::稳定码& 键, const 基础数据::稳定码& 目标, 答&);
bool 同根复核(新_基础数据集&, const 基础数据::变化组&, 答&);
bool 核发表(基础数据::发布结果&&, std::size_t, 答&);
} // namespace 定键内部
} // namespace 海中鱼巣
