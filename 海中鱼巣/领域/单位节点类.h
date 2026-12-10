#pragma once

#include "../核心/基础数据集.h"

namespace 海中鱼巣 {


struct 先天单位节点集合 final {
    稳定编码 毫米;
    稳定编码 摄氏度;
    friend bool operator==(const 先天单位节点集合&, const 先天单位节点集合&) = default;
};

class 单位节点类 final {
public:
    bool 初始化() noexcept;
    std::optional<先天单位节点集合> 获取先天单位() const noexcept;

private:
    先天单位节点集合 先天单位_;
};

}
