#include "结构.子句.h"

namespace 海中鱼巣 {
using namespace 定键内部;
bool 重构_子句类::核子句(const 重构_子句输入& 项, std::size_t 词数,
    const 重构_不可变材料类& 材料, const 重构_场景类& 场景, 答& 回) {
    if (项.起始词 < 0 || 项.起始词 >= 项.结束词 || static_cast<std::size_t>(项.结束词) > 词数) {
        回.状态 = 判::输入非法; return false;
    }
    auto 核 = [&](重构_材料身份 码) {
        auto 据 = 材料.获取材料(码);
        if (!据.信息) { 回 = std::move(static_cast<答&>(据)); return false; }
        if (据.信息->用途 != 重构_条款::接入原文 || 据.信息->原文.empty()) {
            回.状态 = 判::材料缺失; return false;
        }
        return true;
    };
    if (!核(项.原子结构定义)) return false;
    if (!项.候选) return true;
    if (项.候选->来源.编码 == 项.原子结构定义.编码) { 回.状态 = 判::引用冲突; return false; }
    if (!核(项.候选->来源)) return false;
    auto 查 = 场景.读取世界根(项.候选->目标);
    if (!查.信息) { 回 = std::move(static_cast<答&>(查)); return false; }
    return true;
}
} // namespace 海中鱼巣
