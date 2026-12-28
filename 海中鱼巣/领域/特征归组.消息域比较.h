#pragma once
#include "概念_特征类.h"
#include <map>

namespace 海中鱼巣::特征归组内部 {
// 调用者持有存在特征锁，只复用本轮只读比较中由正式值服务、消息所有者
// 已经核实的材料签名。不保存概念归属或关系结论，不作写入保护凭据。
struct 消息域比较批 final {
    const 新_特征值类& 值服务;
    std::map<稳定编码, std::vector<稳定编码>> 已读;
    特征概念值域比较结果 比较(const 特征概念值域& 左, const 特征概念值域& 右);
};
}
