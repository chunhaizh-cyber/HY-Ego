#pragma once
#include "结构.特征.h"
#include "结构.存在概念引用.h"

namespace 海中鱼巣 {
struct 重构_存在身份 { 基础数据::稳定码 编码; };
struct 重构_零特征身份 {
    重构_存在身份 存在;
    基础数据::稳定码 存在根;
};
struct 重构_零特征结果 : 重构_结构回执 {
    std::optional<重构_零特征身份> 信息;
};

class 重构_存在类 final {
    bool 参加颜色(struct 重构_颜色参与&) const;
    friend class 重构_因果类;
    friend class 重构_场景类;
    新_基础数据集& 库_;
    const 重构_存在概念引用类& 概念_;
    std::array<基础数据::稳定码, 2> 键_{};
    bool 就绪_ = false;
    bool 核子身份(const 基础数据::读取结果&, std::size_t, 基础数据::稳定码,
        基础数据::稳定码&, 重构_结构回执&) const;
    bool 可用() const noexcept;
    bool 同组建立(基础数据::变化组&, 基础数据::本片位置, 重构_结构回执&) const;
    void 取证(基础数据::读取请求&, const 基础数据::稳定码&, bool 已取根 = false) const;
    bool 核验(const 基础数据::读取结果&, std::size_t, const 基础数据::稳定码&,
        重构_零特征身份&, 重构_结构回执&, bool 已核根 = false) const;
public:
    重构_存在类(新_基础数据集& 库, const 重构_存在概念引用类& 概念) noexcept : 库_(库), 概念_(概念) {}
    重构_存在类(const 重构_存在类&) = delete;
    重构_存在类& operator=(const 重构_存在类&) = delete;
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_直接特征结果 读取直接特征身份(重构_存在身份) const noexcept;
    重构_零特征结果 核零特征身份(const 重构_存在身份&) const noexcept;
};
} // namespace 海中鱼巣
