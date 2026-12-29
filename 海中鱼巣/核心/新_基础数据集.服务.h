#pragma once

#include "新_基础数据集.数据.h"

namespace 海中鱼巣 {
class 新_基础数据集 final {
    struct 实现;
    std::unique_ptr<实现> 内部;
public:
    新_基础数据集() noexcept;
    ~新_基础数据集();
    新_基础数据集(const 新_基础数据集&) = delete;
    新_基础数据集& operator=(const 新_基础数据集&) = delete;
    新_基础数据集(新_基础数据集&&) = delete;
    新_基础数据集& operator=(新_基础数据集&&) = delete;

    基础数据::打开结果 打开(const 基础数据::打开请求& 输入) noexcept;
    基础数据::核收引导结果 核收引导(const 基础数据::核收引导请求& 输入) noexcept;
    基础数据::读取结果 读取(const 基础数据::读取请求& 输入) const noexcept;
    基础数据::核对结果 核对(const 基础数据::核对请求& 输入) const noexcept;
    基础数据::封存结果 封存(const 基础数据::封存请求& 输入) const noexcept;
    基础数据::发布结果 发布(const 基础数据::发布请求& 输入) noexcept;
    基础数据::保存屏障结果 保存屏障(const 基础数据::保存屏障请求& 输入) noexcept;
    基础数据::形成检查点结果 形成检查点(const 基础数据::形成检查点请求& 输入) noexcept;
    基础数据::关闭结果 关闭(const 基础数据::关闭请求& 输入) noexcept;
};
}
