#pragma once
#include "结构.词条.h"
#include "结构.指代.h"

namespace 海中鱼巣 {
enum class 重构_名称角色 { 首选名称 = 1, 别名 = 2 };
struct 重构_指代命名依据 {
    重构_指代身份 定义;
    重构_先天来源身份 出处;
    std::int64_t 起始{},结束{};
    bool operator==(const 重构_指代命名依据&) const = default;
};
struct 重构_名称裁决 {
    std::variant<重构_概念身份,重构_指代命名依据> 目标;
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
struct 重构_名称退出结果 : 重构_结构回执 {
    bool 已退出=false;
    std::optional<重构_状态身份> 未知状态;
};
struct 重构_名称列表 : 重构_结构回执 { std::optional<std::vector<重构_名称信息>> 项; };
class 重构_名称类 final {
    friend class 重构_世界树引用组合;
    friend class 重构_名称初始化;
    friend class 重构_指代初始化;
    friend class 重构_词序取材;
    struct 已核词 {
        const 重构_词条信息& 词;
        const 重构_条文来源& 来源;
        std::string_view 词面;
        基础数据::变化组& 保护;
        std::map<基础数据::稳定码,重构_非标量类型信息>& 非标量目标;
        std::map<基础数据::稳定码,重构_指代定义>& 指代目标;
        重构_名称投影* 投影=nullptr;
    };
    struct 已核名称 {
        重构_词条信息 词;
        重构_词条类::挂接摘要 挂接;
        std::array<基础数据::稳定码,7> 直属{};
        bool 存在专属{};
    };
    重构_名称结果 读名称(重构_名称身份,const 已核词*,基础数据::变化组* = nullptr,已核名称* = nullptr) const noexcept;
    bool 准备退出(基础数据::稳定码,const 已核名称&,基础数据::稳定码,基础数据::变化组&,重构_结构回执&) const;
    bool 核退出(基础数据::稳定码,const 重构_名称裁决&,基础数据::稳定码,基础数据::变化组&,重构_结构回执&) const;
    bool 准备名称(const 重构_名称裁决&,const 重构_词条信息&,基础数据::变化组&,重构_名称结果&,
        基础数据::稳定码&,std::optional<重构_名称身份>&,bool&) const;
    重构_名称结果 核关系(重构_名称身份,const 重构_名称裁决&,基础数据::变化组&,已核名称&,基础数据::稳定码&) const noexcept;
    const 重构_词条类& 词_;
    const 重构_状态类& 状态_;
    const 重构_指代类* 指代_{};
    std::optional<重构_加工服务> 加工_;
    std::array<基础数据::稳定码,9> 键_{};
    bool 核指代(const 重构_指代命名依据&,const 重构_词条信息&,重构_条文来源&,
        基础数据::变化组&,重构_结构回执&,bool,const 已核词* = nullptr) const;
    bool 就绪_ = false, 首建_ = false;
    重构_名称列表 列出(基础数据::稳定码, bool,const 已核词* =nullptr) const noexcept;
public:
    重构_名称类(const 重构_词条类& 词, const 重构_状态类& 状态) noexcept : 词_(词), 状态_(状态) {}
    重构_名称类(const 重构_词条类& 词,const 重构_状态类& 状态,const 重构_指代类& 指代) noexcept
        : 词_(词),状态_(状态),指代_(&指代) {}
    重构_名称类(const 重构_词条类& 词,const 重构_状态类& 状态,重构_加工服务 服务) noexcept
        : 词_(词),状态_(状态),加工_(服务) {}
    重构_名称类(const 重构_名称类&) = delete;
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_名称结果 获取名称(重构_名称身份) const noexcept;
    重构_名称列表 按词条(重构_词条身份 词) const noexcept { return 列出(词.编码, false); }
    重构_名称列表 按指代(重构_指代身份) const noexcept;
    重构_名称列表 按概念(重构_概念身份 类) const noexcept { return 列出(类.编码, true); }
};
} // namespace 海中鱼巣
