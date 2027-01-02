#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <variant>
#include <vector>

#include "../核心/新_基础数据集.数据.h"

namespace 海中鱼巣 {

// 这里只区分材料的物理形状，不承载业务特征类型、单位、区间或概念。
enum class 材料物理类型 : std::int64_t {
    U64数组 = 1,
    I64数组 = 2,
    UTF8字符串 = 3,
    二维二值格 = 4,
    三维二值格 = 5
};



using 新特征值材料 = std::variant<
    std::vector<std::uint64_t>,
    std::vector<std::int64_t>,
    std::string>;

struct 新特征值信息 final {
    基础数据::稳定码 节点;
    材料物理类型 物理类型 = 材料物理类型::U64数组;
    新特征值材料 材料;
    friend bool operator==(const 新特征值信息&, const 新特征值信息&) = default;
};
} // namespace 海中鱼巣
