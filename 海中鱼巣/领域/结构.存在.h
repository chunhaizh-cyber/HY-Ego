#pragma once
#include "结构.状态.h"
#include "结构.特征概念.h"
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

struct 重构_尝试绑定;
struct 重构_组成服务 {
    const 重构_场景类& 场景;
    const 重构_特征概念类& 类型;
    const 重构_特征类& 特征;
    const 重构_状态类& 状态;
};
struct 重构_组成信息 {
    重构_存在身份 父, 子;
    基础数据::稳定码 关系;
    重构_特征身份 所属整体;
    重构_概念身份 准确, 专属;
    重构_固定投影 首态;
};
struct 重构_组成结果 : 重构_结构回执 { std::optional<重构_组成信息> 信息; };

enum class 重构_存在连接 : std::int64_t { 直接组成 = 1, 直接持有 };
enum class 重构_关系参数类 : std::int64_t { 存在 = 1, 实例特征 };
enum class 重构_关系参数位 : std::int64_t { 整体 = 1, 部分, 持有者, 所持特征 };
enum class 重构_连接约束 : std::int64_t { 同场不同体且唯一父 = 1, 唯一持有且同类型唯一 };
struct 重构_连接参数 {
    重构_关系参数位 角色;
    重构_关系参数类 类型;
    基础数据::稳定码 范围;
    std::int64_t 必要数 = 1;
};
struct 重构_存在签名 {
    重构_存在连接 选择;
    重构_连接参数 源, 目标;
    基础数据::边类 边;
    std::int64_t 角色;
    重构_连接约束 约束;
};

class 重构_存在类 final {
    friend class 重构_关系概念类;
    bool 签发连接(重构_存在连接, 重构_存在签名&, 基础数据::变化组&, 重构_结构回执&) const;
    std::array<基础数据::稳定码,4> 组成键_{};
    bool 组成就绪_ = false;
    重构_组成结果 组成(const 重构_尝试绑定&, const 重构_组成服务&, 重构_存在身份,
        std::optional<重构_存在身份>) const noexcept;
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
    重构_结构回执 初始化组成(重构_引导方式) noexcept;
    重构_组成结果 建立首次组成(const 重构_尝试绑定&, const 重构_组成服务&,
        重构_存在身份 父, 重构_存在身份 子) noexcept;
    重构_组成结果 读取直接组成(const 重构_尝试绑定&, const 重构_组成服务&, 重构_存在身份 子) const noexcept;
    重构_零特征结果 核零特征身份(const 重构_存在身份&) const noexcept;
};
} // namespace 海中鱼巣
