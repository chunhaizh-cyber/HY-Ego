#pragma once

#include "装配.普通应用.h"
#include "业务/新_外设世界树类.h"
#include "领域/接收认知来源.数据.h"
#include "领域/本能字段询问.运行接口.h"
#include <array>
#include <functional>
#include <memory>
#include <optional>
#include <string_view>
#include <string>
#include <vector>

namespace 海中鱼巣 {
class 新_学习类;
struct 新世界事实服务引用;
class 新_需求类;
class 新_任务类;
class 结构化服务要求服务;
class 新_外设世界树类;
class 新_自然语言世界树类;
class 新_方法类;
class 新_内部治理世界类;
class 新_世界树类;
class 正式信息参数读取服务;
class 接收需求认知服务;
class 模拟学习服务;

class 关系概念类;
class 关系处理服务;
struct 新场景成员建立结果;
struct 统一关系带单位I64;

namespace 句型隔离验收内部 {
std::vector<std::array<std::string,4>> 读取隔离计量种子();
// 仅供具名隔离夹具借用；不取得装配所有权，不延长上下文生命周期。
struct 已装配句型夹具借用 final {
    新_学习类& 学习治理;
    新世界事实服务引用& 世界事实;
    新_需求类& 需求服务;
    新_任务类& 任务服务;
    结构化服务要求服务& 服务要求;
    新_外设世界树类& 外设世界树;
    新_自然语言世界树类& 自然语言世界树;
    新_方法类& 方法服务;
    新_内部治理世界类& 内部治理世界;
    新_世界树类& 世界树;
    const std::unique_ptr<正式信息参数读取服务>& 正式信息读取;
    接收需求认知服务& 接收认知;
    模拟学习服务& 模拟学习;
    const std::optional<稳定编码>& 服务任务特征概念节点;
    const std::optional<稳定编码>& 确认结果概念;
    const std::optional<稳定编码>& 人类存在概念节点;
    const std::optional<稳定编码>& 外设场景标识类型;
    const std::optional<稳定编码>& 无法确认结果概念;
    const std::optional<稳定编码>& 英文语言节点;
    const std::optional<稳定编码>& 语言语义差异二次特征类型根;
    const std::optional<稳定编码>& 中文语言节点;
    std::function<稳定编码()> 读取第三方指代;
    std::function<std::optional<稳定编码>(std::string_view, bool)> 读取具名概念;
    std::function<新补问同窗副本读回(稳定编码)> 读取补问同窗副本;
};

std::optional<已装配句型夹具借用> 取得已装配句型夹具借用();

struct 隔离有源需求 final {
    稳定编码 D;
    新接收认知来源 来源;
};
std::optional<std::array<隔离有源需求,2>> 准备隔离有源需求对(
    const 已装配句型夹具借用* 当前, const 普通应用装配结果& 装配,
    const 新场景成员建立结果& 值体, const 新场景成员建立结果& 非部分, 稳定编码 ft,
    bool (*核)(bool, const char*));

std::optional<bool> 验证句型语言路径(
    const 已装配句型夹具借用* 当前, const 普通应用装配结果& 装配,
    关系概念类& 所有者, 关系处理服务& 关系,
    const 新场景成员建立结果& 整体, const 新场景成员建立结果& 部分,
    const 新场景成员建立结果& 非部分, const 新场景成员建立结果& 值体,
    std::optional<稳定编码> 直接上位概念,
    稳定编码 E, 稳定编码 部, 稳定编码 非, 稳定编码 宿主,
    稳定编码 ft, 稳定编码 单位, 稳定编码 人, const 统一关系带单位I64& V,
    bool (*核)(bool, const char*),
    const std::function<std::optional<新外设消息信息>(std::string_view, std::string_view, std::uint64_t)>& 建消息,
    std::uint64_t 语言定向, bool 定向B003主张, bool 定向B003接收, bool 定向B003出站, bool 定向有源需求准备, bool 定向多句型, std::string_view 单关系验收);
}
}
