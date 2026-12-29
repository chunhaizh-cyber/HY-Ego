#include "结构.关系实例.h"
#include <algorithm>

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
namespace {
bool 包含(const 重构_句界& 外, const 重构_句界& 内) {
    return 外.起始 <= 内.起始 && 内.起始 < 内.结束 && 内.结束 <= 外.结束;
}
bool 指称合法(const 重构_出现绑定& 参) {
    using 类 = 重构_关系参数类;
    const auto& 值 = 参.指称;
    if (std::holds_alternative<重构_明确未知>(值)) return true;
    if (auto* 求 = std::get_if<重构_待求>(&值)) return 求->指代实例 != 稳定码{};
    if (auto* 量 = std::get_if<重构_受限变量>(&值)) return 量->局部号 > 0 && 量->限制域 != 稳定码{};
    auto 合 = [&](auto 身份) {
        auto* 实 = std::get_if<decltype(身份)>(&值);
        return 实 && 实->编码 != 稳定码{};
    };
    switch (参.类型) {
    case 类::存在: return 合(重构_存在身份{});
    case 类::场景: return 合(重构_场景身份{});
    case 类::实例特征: return 合(重构_特征身份{});
    case 类::存在概念:
    case 类::特征概念: return 合(重构_概念身份{});
    case 类::状态: return 合(重构_状态身份{});
    case 类::动态: return 合(重构_动态身份{});
    default: return false;
    }
    return false;
}
}
答 重构_关系实例类::核绑定布局(const 重构_签发服务& 主, const 重构_本次定义实例& 入) const noexcept {
    return 受理<答>([&](答& 回) {
        if (&解析_.库_ != &关系_.签发库()) { 回.状态 = 判::输入非法; return; }
        if (入.出现号 <= 0 || 入.定义.编码 == 稳定码{} || 入.用途 < 重构_表达用途::陈述
            || 入.用途 > 重构_表达用途::招呼) { 回.状态 = 判::输入非法; return; }
        auto 定 = 关系_.按码获取基础定义(主, 入.定义);
        if (!定.信息) { 回 = std::move(static_cast<答&>(定)); return; }
        if (std::holds_alternative<重构_定义层>(定.信息->签名.连接)) { 回.状态=判::范围未开放; return; }
        if (入.原文范围.empty() || 入.所用知识.empty() || 入.绑定.empty()) { 回.状态 = 判::材料缺失; return; }
        for (auto 点 : {入.句.编码, 入.原文.编码, 入.解析, 入.子句, 入.语言出现, 入.语言场景, 入.来源})
            if (点 == 稳定码{}) { 回.状态 = 判::材料缺失; return; }
        for (auto 点 : 入.所用知识) if (点 == 稳定码{}) { 回.状态 = 判::材料缺失; return; }
        if (!解析_.就绪_) { 回.状态 = 判::未初始化; return; }
        auto 实 = 解析_.读取当前解析(入.句);
        if (!实.信息) { 回 = std::move(static_cast<答&>(实)); return; }
        const auto& 析 = *实.信息;
        if (析.编码 != 入.解析 || 析.内容.原文.编码 != 入.原文.编码) { 回.状态 = 判::前提变化; return; }
        auto 子 = std::find_if(析.子句.begin(), 析.子句.end(), [&](auto& 项) { return 项.编码 == 入.子句; });
        if (子 == 析.子句.end()) { 回.状态 = 判::未找到; return; }
        if (子->局部词序.empty()) { 回.状态 = 判::材料缺失; return; }
        const 重构_句界 界{子->局部词序.front().原文范围.起始, 子->局部词序.back().原文范围.结束};
        for (auto 范围 : 入.原文范围) if (!包含(界, 范围)) { 回.状态 = 判::输入非法; return; }
        const auto& 槽 = 定.信息->签名.参数;
        std::vector<std::int64_t> 数(槽.size());
        for (const auto& 参 : 入.绑定) {
            if (参.位置 < 1 || static_cast<std::size_t>(参.位置) > 槽.size() || !指称合法(参)) {
                回.状态 = 判::输入非法; return;
            }
            const auto i = static_cast<std::size_t>(参.位置-1);
            if (参.角色 != 槽[i].角色 || 参.类型 != 槽[i].类型) { 回.状态 = 判::非本类; return; }
            ++数[i];
            if (槽[i].最多 != -1 && 数[i] > 槽[i].最多) { 回.状态 = 判::重复; return; }
            if (参.原文范围.empty()) { 回.状态 = 判::材料缺失; return; }
            for (auto 范围 : 参.原文范围)
                if (std::none_of(入.原文范围.begin(), 入.原文范围.end(), [&](auto& 外) { return 包含(外, 范围); })) {
                    回.状态 = 判::输入非法; return;
                }
        }
        for (std::size_t i = 0; i < 数.size(); ++i)
            if (数[i] < 槽[i].最少) { 回.状态 = 判::材料缺失; return; }
        // 本次引用必须真实存在。适用的知识、语境和指称采信由各自所有者独立负责。
        读取请求 求;
        auto 加 = [&](稳定码 点) { 求.项.push_back(读取项{按码项{种类::节点, 点}}); };
        for (auto 点 : {入.语言出现, 入.语言场景, 入.来源}) 加(点);
        for (auto 点 : 入.所用知识) 加(点);
        for (const auto& 参 : 入.绑定) std::visit([&](const auto& 值) {
            if constexpr (requires { 值.编码; }) 加(值.编码);
            else if constexpr (requires { 值.指代实例; }) 加(值.指代实例);
            else if constexpr (requires { 值.限制域; }) 加(值.限制域);
        }, 参.指称);
        读取结果 读;
        if (!取(解析_.库_, 求, 读, 回)) return;
        for (auto& 命中组 : 读.逐项) {
            if (命中组.empty()) { 回.状态 = 判::材料缺失; return; }
            if (命中组.size() != 1 || !命中组[0].全项 || !std::holds_alternative<节点>(*命中组[0].全项)) {
                回.状态 = 判::损坏; return;
            }
        }
        回.步骤 = 步::交付;
        回.状态 = 判::已读;
    });
}
} // namespace 海中鱼巣
