#include "结构.词出现.h"

namespace 海中鱼巣 {
using namespace 定键内部;
bool 重构_词出现类::核序列(const 重构_自然句信息& 句, std::span<const 重构_分段> 列,
    const 重构_不可变材料类& 材料, const 重构_词条类& 词条, 答& 回) {
    auto 据 = 材料.获取材料(句.原文);
    if (!据.信息) { 回 = std::move(static_cast<答&>(据)); return false; }
    const std::string_view 文 = 据.信息->原文;
    std::size_t 字节 = 0;
    std::int64_t 标量 = 0;
    // 已核严格 UTF-8，只前行一次，不改写原字节或跳过分隔。
    auto 到 = [&](std::int64_t 末) {
        while (标量 < 末 && 字节 < 文.size()) {
            ++标量;
            do { ++字节; }
            while (字节 < 文.size() && (static_cast<unsigned char>(文[字节]) & 0xc0) == 0x80);
        }
        return 标量 == 末;
    };
    if (!到(句.范围.起始)) { 回.状态 = 判::损坏; return false; }
    bool 有词 = false;
    for (const auto& 项 : 列) {
        const auto 首 = 字节;
        const auto& 界 = 项.原文范围;
        if (界.起始 != 标量 || 界.结束 <= 标量 || 界.结束 > 句.范围.结束 || !到(界.结束)) {
            回.状态 = 判::输入非法; return false;
        }
        if (!项.词条) continue;
        auto 词 = 词条.获取词条(*项.词条);
        if (!词.信息) { 回 = std::move(static_cast<答&>(词)); return false; }
        auto 面 = 材料.获取材料(词.信息->词面);
        if (!面.信息) { 回 = std::move(static_cast<答&>(面)); return false; }
        if (词.信息->语言.编码 != 句.语言.编码 || 面.信息->原文 != 文.substr(首, 字节-首)) {
            回.状态 = 判::引用冲突; return false;
        }
        有词 = true;
    }
    if (!有词 || 标量 != 句.范围.结束) { 回.状态 = 判::材料缺失; return false; }
    return true;
}
} // namespace 海中鱼巣
