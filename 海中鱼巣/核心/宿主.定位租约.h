#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace 海中鱼巣::宿主定位 {

using 字节组 = std::vector<std::uint8_t>;
using 文件标识 = std::array<std::uint8_t, 16>;
using 摘要值 = std::array<std::uint8_t, 32>;

摘要值 摘要(std::span<const std::uint8_t> 内容);
文件标识 新标识();

// 宿主授权目录，数据集串行调度。析构只释放资源，正常关闭须显式核收。
class 目录租约 final {
public:
    目录租约(const std::wstring& 绝对路径, bool 首建);
    ~目录租约();
    目录租约(const 目录租约&) = delete;
    目录租约& operator=(const 目录租约&) = delete;

    字节组 读取定位(std::uint64_t 最大字节);
    // 抛出时若可能已切换，调用方必须停门，按原目录独占重开核实。
    void 首次发布定位(std::span<const std::uint8_t> 内容, bool& 可能已切换);
    void 关闭();

private:
    struct 资源;
    std::unique_ptr<资源> 资源_;
    const std::wstring& 目录() const;
};

} // namespace 海中鱼巣::宿主定位
