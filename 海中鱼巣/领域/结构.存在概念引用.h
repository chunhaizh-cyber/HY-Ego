#pragma once
#include "结构.定键取证.h"

namespace 海中鱼巣 {
// 只由概念服务构造。场景与存在模块无需依赖完整概念服务的定义。
class 重构_存在概念引用类 final {
    friend class 重构_世界树引用组合;
    friend class 重构_世界树变化组合;

    friend class 重构_任务承接;
    friend class 重构_方法登记;
    bool 参加方法(struct 重构_治理参与&) const;
    bool 参加颜色(struct 重构_颜色参与&) const;
    friend class 重构_因果类;
    bool 核共同根(基础数据::稳定码, 基础数据::稳定码, 基础数据::变化组&,
        基础数据::稳定码&, 重构_结构回执&) const;
    friend class 重构_概念类;
    friend class 重构_存在类;
    friend class 重构_特征概念类;
    bool 具名类别(std::int64_t,const char*,const std::array<基础数据::稳定码,10>&,
        基础数据::稳定码,基础数据::稳定码&,基础数据::端点&,基础数据::变化组&,重构_结构回执&) const;
    bool 计量类别(const std::array<基础数据::端点,2>&, const std::array<基础数据::稳定码,10>&,
        基础数据::稳定码, const char*, bool 纳秒, bool, 基础数据::端点&, 基础数据::变化组&, 重构_结构回执&) const;
    bool 核专属目标(基础数据::稳定码, 基础数据::稳定码, 基础数据::变化组&, 重构_结构回执&,
        基础数据::稳定码* 目标存在=nullptr) const;
    bool 持有专属(基础数据::端点, std::span<const 基础数据::端点>,
        const std::array<基础数据::稳定码,4>&, 基础数据::端点&,
        基础数据::变化组&, 重构_结构回执&,基础数据::稳定码 临时类别={}) const;
    bool 整体专属(基础数据::稳定码, 基础数据::端点, const std::array<基础数据::稳定码,4>&,
        基础数据::端点&, 基础数据::变化组&, 重构_结构回执&) const;
    新_基础数据集& 库_;
    std::array<基础数据::稳定码, 1> 键_{};
    基础数据::稳定码 根_, 根类_, 类型键_;
    bool 就绪_ = false;
    explicit 重构_存在概念引用类(新_基础数据集& 库) noexcept : 库_(库) {}
    void 停用() noexcept {就绪_=false;}
    void 绑定(重构_引导方式,基础数据::稳定码,基础数据::稳定码,基础数据::稳定码,重构_结构回执&);
    bool 同类型字段(基础数据::稳定码 字段) const noexcept {return 类型键_==字段;}
    基础数据::稳定码 引用字段() const noexcept {return 键_[0];}
    bool 允许直属类别(基础数据::稳定码 父,基础数据::稳定码 类) const noexcept {return 父==根_ || 父==类;}
    bool 取专属引用(const std::vector<基础数据::命中>&,基础数据::稳定码,基础数据::稳定码&,重构_结构回执&) const;
    bool 签发(基础数据::变化组&, 基础数据::本片位置, 重构_结构回执&) const;
    void 取同根引用(基础数据::读取请求&, const 基础数据::稳定码&) const;
    bool 核同根引用(const 基础数据::读取结果&, std::size_t, const 基础数据::稳定码&, 重构_结构回执&) const;
    void 取证(基础数据::读取请求&, const 基础数据::稳定码&) const;
    bool 核验(const 基础数据::读取结果&, std::size_t, const 基础数据::稳定码&, 重构_结构回执&) const;
public:
    重构_存在概念引用类(const 重构_存在概念引用类&) = delete;
    重构_存在概念引用类& operator=(const 重构_存在概念引用类&) = delete;
};
} // namespace 海中鱼巣
