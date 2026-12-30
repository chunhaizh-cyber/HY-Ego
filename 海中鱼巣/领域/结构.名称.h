#pragma once
#include "结构.词条.h"

namespace 海中鱼巣 {
enum class 重构_名称角色 { 别名 = 2 };
struct 重构_名称裁决 {
    重构_概念身份 概念;
    重构_词条身份 词条;
    重构_语言身份 语言;
    重构_名称角色 角色;
    重构_条文来源 来源;
};
struct 重构_名称身份 { 基础数据::稳定码 编码; };
struct 重构_名称信息 {
    重构_名称身份 身份;
    重构_名称裁决 裁决;
};
struct 重构_名称结果 : 重构_结构回执 { std::optional<重构_名称信息> 信息; };
struct 重构_名称列表 : 重构_结构回执 { std::optional<std::vector<重构_名称信息>> 项; };
class 重构_名称类 final {
    friend class 重构_名称初始化;
    friend class 重构_解析类;
    struct 已核词 {
        const 重构_词条信息& 词;
        const 重构_条文来源& 来源;
        基础数据::变化组& 保护;
        std::map<基础数据::稳定码,重构_非标量类型信息>& 非标量目标;
    };
    重构_名称结果 读名称(重构_名称身份,const 已核词*) const noexcept;
    重构_名称结果 首次绑定(const 重构_名称裁决&) noexcept;
    const 重构_词条类& 词_;
    const 重构_状态类& 状态_;
    std::array<基础数据::稳定码,7> 键_{};
    bool 就绪_ = false, 首建_ = false;
    重构_名称列表 列出(基础数据::稳定码, bool,const 已核词* =nullptr) const noexcept;
public:
    重构_名称类(const 重构_词条类& 词, const 重构_状态类& 状态) noexcept : 词_(词), 状态_(状态) {}
    重构_名称类(const 重构_名称类&) = delete;
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_名称结果 获取名称(重构_名称身份) const noexcept;
    重构_名称列表 按词条(重构_词条身份 词) const noexcept { return 列出(词.编码, false); }
    重构_名称列表 按概念(重构_概念身份 类) const noexcept { return 列出(类.编码, true); }
};
} // namespace 海中鱼巣
