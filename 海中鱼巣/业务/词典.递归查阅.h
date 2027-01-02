#pragma once
#include "世界树.词典组合.h"
#include <functional>
#include <memory>
#include "../领域/数据服务.外设词典记录类.h"

namespace 海中鱼巣 {
class 离线词典数据源;
struct 新词典任务执行依赖;
// 递归的根取材只交正式同源 Q 和原序 I/M；不把根 A 当作任何子查阅来源。
重构_内部词典结果 核递归根材料(const 重构_词典读口&,const 重构_词典材料类&,
    基础数据::稳定码 主动作,基础数据::稳定码 Q,基础数据::稳定码 内部来源,
    const 重构_词条键&,const 离线词典数据源&) noexcept;

// 仅真实本能调用，在原 X 首持后办理。false 表示停止或需要按原同源事实续接。
bool 解释本次词典材料(新词典任务执行依赖&, 外设词典记录类&,
    const std::shared_ptr<const 离线词典数据源>&, const std::shared_ptr<新词典接收场景提供接口>&,
    稳定编码 主动作, 稳定编码 词条, 稳定编码 材料, 稳定编码 外设场景, 稳定编码 说话者, 稳定编码 交互场景,
    const std::function<bool()>& 已停止,const std::function<void()>& 根词有进展);
}
