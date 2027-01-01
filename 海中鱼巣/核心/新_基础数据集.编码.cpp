#include "新_基础数据集.编码.h"

#include <algorithm>
#include <bit>
#include <charconv>
#include <new>
#include <stdexcept>
#include <limits>
#include <type_traits>

namespace 海中鱼巣::基础数据 {
namespace {
constexpr std::uint64_t 十进制组基 = 1'000'000'000;
constexpr std::size_t 十进制组宽 = 9;

void 写字(字节串& 输出, std::uint64_t 字) {
    for (int 位 = 56; 位 >= 0; 位 -= 8) 输出.push_back(static_cast<std::uint8_t>(字 >> 位));
}

std::uint8_t 取字节(字节段& 输入) {
    if (输入.empty()) throw 结论::材料不完整;
    const auto 值 = 输入.front();
    输入 = 输入.subspan(1);
    return 值;
}

std::uint64_t 读字(字节段& 输入) {
    if (输入.size() < 8) throw 结论::材料不完整;
    std::uint64_t 字{};
    for (auto 值 : 输入.first(8)) 字 = (字 << 8) | 值;
    输入 = 输入.subspan(8);
    return 字;
}

稳定码 读正码(字节段& 输入) {
    auto 码 = 编码器::编码读入(输入);
    if (码 == 稳定码{}) throw 结论::恢复证据冲突;
    return 码;
}

template<class 元素>
std::vector<元素> 读序列(字节段& 输入) {
    const auto 长度 = 编码器::编码读入计数(输入);
    if (长度 > 输入.size() / 8) throw 结论::材料不完整;
    std::vector<元素> 值;
    值.reserve(长度);
    for (std::size_t 位 = 0; 位 < 长度; ++位) 值.push_back(std::bit_cast<元素>(读字(输入)));
    return 值;
}
}

std::strong_ordering 稳定码::operator<=>(const 稳定码& 右) const noexcept {
    return 编码器::全码比较(*this, 右);
}

bool 稳定码::operator==(const 稳定码& 右) const noexcept {
    return 编码器::全码比较(*this, 右) == 0;
}

std::variant<std::string, 结论> 稳定码::转十进制(std::size_t 字符预算) const noexcept {
    if (!高字 && !低字) return 结论::空编码;
    if (!字符预算) return 结论::资源失败;
    try {
        if (!高字) {
            char 文[20];
            const auto 末 = std::to_chars(文, 文 + sizeof 文, 低字).ptr;
            if (static_cast<std::size_t>(末 - 文) > 字符预算) return 结论::资源失败;
            return std::string(文, 末);
        }
        // n 个高字的值至少为 2^(64n)，必有 19n + 1 位或更多。
        if (高字->size() > (字符预算 - 1) / 19) return 结论::资源失败;
        auto 字列 = *高字;
        字列.push_back(低字);
        std::string 文;
        std::size_t 首 = 0;
        while (首 < 字列.size()) {
            std::uint64_t 余 = 0;
            for (auto 位 = 首; 位 < 字列.size(); ++位) {
                auto& 字 = 字列[位];
                const auto 上 = (余 << 32) | (字 >> 32);
                const auto 下 = ((上 % 十进制组基) << 32) | static_cast<std::uint32_t>(字);
                字 = ((上 / 十进制组基) << 32) | (下 / 十进制组基);
                余 = 下 % 十进制组基;
            }
            if (!字列[首]) ++首;
            // 从最低组起逆写。中间组即使为零也占满九位。
            for (std::size_t 位 = 0; 位 < 十进制组宽; ++位) {
                if (文.size() == 字符预算) return 结论::资源失败;
                文.push_back(static_cast<char>('0' + 余 % 10));
                余 /= 10;
                if (!余 && 首 == 字列.size()) break;
            }
        }
        std::reverse(文.begin(), 文.end());
        return 文;
    } catch (const std::bad_alloc&) {
        return 结论::资源失败;
    } catch (const std::length_error&) {
        return 结论::资源失败;
    }
}

std::variant<稳定码, 结论> 稳定码::解析十进制(std::string_view 文本, std::size_t 字符预算) noexcept {
    if (文本.size() > 字符预算) return 结论::资源失败;
    if (文本 == "0") return 结论::空编码;
    if (文本.empty() || 文本.front() == '0' ||
        !std::all_of(文本.begin(), 文本.end(), [](char 字) { return 字 >= '0' && 字 <= '9'; }))
        return 结论::入口非法;

    稳定码 码;
    if (文本.size() <= 20) {
        const auto 读 = std::from_chars(文本.data(), 文本.data() + 文本.size(), 码.低字);
        if (读.ec == std::errc{}) return 码;
    }
    try {
        std::vector<std::uint64_t> 高位;
        码.低字 = 0;
        auto 宽 = (文本.size() - 1) % 十进制组宽 + 1;
        while (!文本.empty()) {
            std::uint64_t 进位 = 0;
            for (const char 字 : 文本.substr(0, 宽)) 进位 = 进位 * 10 + (字 - '0');
            文本.remove_prefix(宽);
            宽 = 十进制组宽;
            // 低位在前做乘加。每个半字的中间结果小于 2^32 × 10^9。
            auto 乘加 = [&进位](std::uint64_t& 字) {
                const auto 下 = static_cast<std::uint32_t>(字) * 十进制组基 + 进位;
                const auto 上 = (字 >> 32) * 十进制组基 + (下 >> 32);
                字 = (上 << 32) | static_cast<std::uint32_t>(下);
                进位 = 上 >> 32;
            };
            乘加(码.低字);
            for (auto& 字 : 高位) 乘加(字);
            if (进位) 高位.push_back(进位);
        }
        std::reverse(高位.begin(), 高位.end());
        码.高字 = std::make_shared<const std::vector<std::uint64_t>>(std::move(高位));
        return 码;
    } catch (const std::bad_alloc&) {
        return 结论::资源失败;
    } catch (const std::length_error&) {
        return 结论::资源失败;
    }
}

std::strong_ordering 编码器::全码比较(const 稳定码& 甲, const 稳定码& 乙) noexcept {
    if (甲.高字 != 乙.高字) {
        const auto 左 = 甲.高字 ? 甲.高字->size() : 0;
        const auto 右 = 乙.高字 ? 乙.高字->size() : 0;
        if (左 != 右) return 左 <=> 右;
        if (左) {
            auto 比 = *甲.高字 <=> *乙.高字;
            if (比 != 0) return 比;
        }
    }
    return 甲.低字 <=> 乙.低字;
}

稳定码 编码器::扩展界(const 稳定码& 起点, std::uint64_t 增量) {
    稳定码 结果 = 起点;
    结果.低字 += 增量;
    if (结果.低字 >= 起点.低字) return 结果;
    auto 高 = std::make_shared<std::vector<std::uint64_t>>();
    if (起点.高字) *高 = *起点.高字;
    auto 位 = 高->rbegin();
    while (位 != 高->rend() && ++*位 == 0) ++位;
    if (位 == 高->rend()) 高->insert(高->begin(), 1);
    结果.高字 = std::move(高);
    return 结果;
}

void 编码器::编码写出(字节串& 输出, std::uint64_t 长度) {
    while (长度 >= 128) {
        输出.push_back(static_cast<std::uint8_t>((长度 & 127) | 128));
        长度 >>= 7;
    }
    输出.push_back(static_cast<std::uint8_t>(长度));
}

void 编码器::编码写出(字节串& 输出, const 稳定码& 码) {
    if (码 == 稳定码{}) { 输出.push_back(0); return; }
    编码写出(输出, 码.高字 ? 码.高字->size() + 1 : 1);
    if (码.高字) for (const auto 字 : *码.高字) 写字(输出, 字);
    写字(输出, 码.低字);
}

// 页键共用一个型别字节。每分量为空、8 字节单字或规范长码，非规范表示拒收。
void 编码器::编码写出(字节串& 输出, const 稳定码& 首, const 稳定码& 次, const 稳定码& 码) {
    const auto 标 = 输出.size();
    输出.push_back(0);
    unsigned 移位{};
    for (const auto* 项 : {&首, &次, &码}) {
        if (项->高字) {
            输出[标] |= static_cast<std::uint8_t>(2u << 移位);
            编码写出(输出, *项);
        } else if (项->低字) {
            输出[标] |= static_cast<std::uint8_t>(1u << 移位);
            写字(输出, 项->低字);
        }
        移位 += 2;
    }
}

void 编码器::编码读入(字节段& 输入, 稳定码& 首, 稳定码& 次, 稳定码& 码) {
    auto 标 = 取字节(输入);
    for (auto* 项 : {&首, &次, &码}) {
        switch (标 & 3u) {
        case 0: *项 = {}; break;
        case 1:
            *项 = {};
            项->低字 = 读字(输入);
            if (!项->低字) throw 结论::恢复证据冲突;
            break;
        case 2:
            *项 = 编码读入(输入);
            if (!项->高字) throw 结论::恢复证据冲突;
            break;
        default: throw 结论::格式不支持;
        }
        标 >>= 2;
    }
    if (标) throw 结论::格式不支持;
}

void 编码器::编码写出(字节串& 输出, const 记录& 项) {
    输出.push_back(static_cast<std::uint8_t>(项.index() + 1));
    std::visit([&](const auto& 值) { 编码写出(输出, 值.编码); }, 项);
    if (const auto* 边 = std::get_if<外部关系>(&项)) {
        编码写出(输出, 边->源);
        编码写出(输出, 边->目标);
        输出.push_back(static_cast<std::uint8_t>(边->类型));
        写字(输出, static_cast<std::uint64_t>(边->角色));
    } else if (const auto* 字段 = std::get_if<字段关系>(&项)) {
        编码写出(输出, 字段->宿主);
        编码写出(输出, 字段->键);
        if (const auto* 引用 = std::get_if<稳定码>(&字段->内容)) {
            输出.push_back(5);
            编码写出(输出, *引用);
            return;
        }
        const auto& 原值 = std::get<直接值>(字段->内容);
        输出.push_back(static_cast<std::uint8_t>(原值.index() + 1));
        std::visit([&](const auto& 值) {
            using 类型 = std::decay_t<decltype(值)>;
            if constexpr (std::is_same_v<类型, std::int64_t>) 写字(输出, static_cast<std::uint64_t>(值));
            else {
                编码写出(输出, 值.size());
                if constexpr (std::is_same_v<类型, std::string>) 输出.insert(输出.end(), 值.begin(), 值.end());
                else for (const auto 字 : 值) 写字(输出, static_cast<std::uint64_t>(字));
            }
        }, 原值);
    }
}

// 只计实际规范序列长度。分页读不得为了计量反复拷贝大字符串或向量。
namespace {
std::uint64_t 计数长度(std::uint64_t 数) noexcept {
    std::uint64_t 长{1};
    while (数 >= 128) { ++长; 数 >>= 7; }
    return 长;
}
}
std::uint64_t 编码器::编码长度(const 稳定码& 码, bool 页键) noexcept {
    if (!码.高字) return (页键 ? 0 : 1) + (码.低字 ? 8 : 0);
    const auto 字数 = 码.高字->size() + 1;
    return 计数长度(字数) + 8 * 字数;
}
std::uint64_t 编码器::编码长度(const 字段关系& 值) {
    const auto 固定 = 2 + 编码长度(值.编码) + 编码长度(值.宿主) + 编码长度(值.键);
    if (auto* 引 = std::get_if<稳定码>(&值.内容)) return 固定 + 编码长度(*引);
    return 固定 + std::visit([](const auto& 项) -> std::uint64_t {
        if constexpr (std::is_integral_v<std::decay_t<decltype(项)>>) return 8;
        else return 计数长度(项.size()) + 项.size() * sizeof(项.front());
    }, std::get<直接值>(值.内容));
}
std::uint64_t 编码器::编码长度(const 记录& 值) {
    if (auto* 字段 = std::get_if<字段关系>(&值)) return 编码长度(*字段);
    if (auto* 边 = std::get_if<外部关系>(&值))
        return 10 + 编码长度(边->编码) + 编码长度(边->源) + 编码长度(边->目标);
    return 1 + 编码长度(std::get<节点>(值).编码);
}

std::uint64_t 编码器::编码读入计数(字节段& 输入) {
    std::uint64_t 数量{};
    for (unsigned 移位 = 0; 移位 <= 63; 移位 += 7) {
        const auto 字 = 取字节(输入);
        if (移位 == 63 && 字 > 1) throw 结论::格式不支持;
        数量 |= static_cast<std::uint64_t>(字 & 127) << 移位;
        if (!(字 & 128)) {
            if (移位 && !字) throw 结论::格式不支持;
            return 数量;
        }
    }
    throw 结论::格式不支持;
}

稳定码 编码器::编码读入(字节段& 输入) {
    稳定码 值;
    const auto 长度 = 编码读入计数(输入);
    if (长度 == 0) return 值;
    if (长度 > 输入.size() / 8) throw 结论::材料不完整;
    if (长度 > 1) {
        auto 高 = std::make_shared<std::vector<std::uint64_t>>();
        高->reserve(长度 - 1);
        for (std::size_t 位 = 1; 位 < 长度; ++位) 高->push_back(读字(输入));
        if (!高->front()) throw 结论::格式不支持;
        值.高字 = std::move(高);
    }
    值.低字 = 读字(输入);
    if (!值.低字 && !值.高字) throw 结论::格式不支持;
    return 值;
}

记录 编码器::编码读入(字节段& 输入, 种类 预期) {
    if (取字节(输入) != static_cast<std::uint8_t>(预期)) throw 结论::恢复证据冲突;
    auto 码 = 读正码(输入);
    if (预期 == 种类::节点) return 节点{码};
    const auto 左 = 读正码(输入);
    const auto 右 = 读正码(输入);
    if (预期 == 种类::边) {
        const auto 类 = static_cast<边类>(取字节(输入));
        if (类 != 边类::父子 && 类 != 边类::兄弟) throw 结论::格式不支持;
        return 外部关系{码, 左, 右, 类, std::bit_cast<std::int64_t>(读字(输入))};
    }
    if (预期 != 种类::字段) throw 结论::格式不支持;
    字段关系 字段{码, 左, 右, {}};
    switch (取字节(输入)) {
    case 1: 字段.内容 = 直接值{std::bit_cast<std::int64_t>(读字(输入))}; break;
    case 2: 字段.内容 = 直接值{读序列<std::int64_t>(输入)}; break;
    case 3: 字段.内容 = 直接值{读序列<std::uint64_t>(输入)}; break;
    case 4: {
        const auto 长度 = 编码读入计数(输入);
        if (长度 > 输入.size()) throw 结论::材料不完整;
        字段.内容 = 直接值{std::string(reinterpret_cast<const char*>(输入.data()), 长度)};
        输入 = 输入.subspan(长度);
        break;
    }
    case 5: 字段.内容 = 读正码(输入); break;
    default: throw 结论::格式不支持;
    }
    return 字段;
}
}
