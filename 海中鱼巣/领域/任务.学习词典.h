#pragma once
#include "任务.学习来源.h"
#include "词典.数据.h"
#include <map>

namespace 海中鱼巣 {
class 新本能词典任务参数工厂;
// 材料所有者由装配者持有至全部线程归还。按次取得的词头和查询仅供该次取材。
struct 新学习词典依赖 final {
    稳定编码 组织, 正式范围, 来源存在, 释义语言;
    // 本次查阅已独读的词头及原查询键。复用 W 时不得覆盖或借用其它创建来源。
    稳定编码 可信词头;
    新词典查询键 本次查询;
    std::string 批次, 原包;
};
struct 新学习词典取材 final {
    稳定编码 词条, 材料类型;
    std::optional<稳定编码> 材料特征, 当前引用;
    std::shared_ptr<const 新词典材料信息> 词典材料;
};
// 输入为已核对的同一 W 保护。非成功抛回原学习取材状态，由最外层统一复核。
新学习词典取材 读取学习词典参数(std::map<稳定编码,基础联合节点快照>&,
    std::stop_token,稳定编码,const 新_词类&,const 概念_特征类&,const 新_特征类&,
    const 新学习词典依赖*,const 新本能词典任务参数工厂*);
} // namespace 海中鱼巣

namespace 海中鱼巣 {
bool 核对查阅学习来源(const struct 重构_查词绑定&,const struct 重构_查阅回执&,
    const struct 重构_内部词典材料&) noexcept;
}
