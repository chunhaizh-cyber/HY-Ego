#pragma once

#include <chrono>
#include <filesystem>
#include <memory>
#include <optional>
#include <stop_token>
#include <string>

#include "../核心/基础数据集.h"

namespace 海中鱼巣 {
class 新_任务类;
class 新_需求类;
class 新_词类;
class 新_特征类;
class 新_语言类;
class 词典材料类;
class 新_自然语言世界树类;
class 离线词典数据源;
class 概念_名称关系类;

enum class 新词典释义处理状态 : std::uint8_t { 转换已停用 = 1 };

// 由self单线程调用，所有owner及只读源在最终join后才退出。
class 词典语言学习服务 final {
public:
    词典语言学习服务(新_任务类&, 新_需求类&, 新_词类&, 新_特征类&,
        新_语言类&, 词典材料类&, 新_自然语言世界树类&, const 概念_名称关系类&,
        std::filesystem::path 词典根, std::shared_ptr<const 离线词典数据源> 启动源,
        std::string 原包标识, 稳定编码 材料特征类型, std::chrono::milliseconds 重试间隔);
    ~词典语言学习服务();
    词典语言学习服务(const 词典语言学习服务&) = delete;
    词典语言学习服务& operator=(const 词典语言学习服务&) = delete;
    新词典释义处理状态 接纳当前任务(稳定编码 T) const noexcept;
    新词典释义处理状态 接纳执行材料(稳定编码 T, 稳定编码 X) const noexcept;
};
} // namespace 海中鱼巣
