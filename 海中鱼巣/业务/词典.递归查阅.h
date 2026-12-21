#pragma once
#include <functional>
#include <memory>
#include "../领域/数据服务.外设词典记录类.h"

namespace 海中鱼巣 {
class 离线词典数据源;
struct 新词典任务执行依赖;

// 仅真实本能调用，在原 X 首持后办理。false 表示停止或需要按原同源事实续接。
bool 解释本次词典材料(新词典任务执行依赖&, 外设词典记录类&,
    const std::shared_ptr<const 离线词典数据源>&, const std::shared_ptr<新词典接收场景提供接口>&,
    稳定编码 主动作, 稳定编码 词条, 稳定编码 材料, 稳定编码 外设场景, 稳定编码 说话者, 稳定编码 交互场景,
    const std::function<bool()>& 已停止,const std::function<void()>& 根词有进展);
}
