#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace 海中鱼巣::持久存储 {

using 字节组 = std::vector<std::uint8_t>;
using 文件标识 = std::array<std::uint8_t, 16>;
using 摘要值 = std::array<std::uint8_t, 32>;

摘要值 摘要(std::span<const std::uint8_t> 内容);
文件标识 新标识();
std::wstring 文件名(bool 快照, const 文件标识& 标识);

// 宿主授权目录，数据集串行调度。析构只释放资源，正常关闭须显式核收。
class 目录租约 final {
public:
    目录租约(const std::wstring& 绝对路径, bool 首建);
    ~目录租约();
    目录租约(const 目录租约&) = delete;
    目录租约& operator=(const 目录租约&) = delete;

    // 提供尾部标志时只读精确的已提交前缀，未确认字节不分配、不解析。
    字节组 读取(const std::wstring& 名, std::uint64_t 最大字节, bool* 有尾部 = nullptr);
    std::uint64_t 长度(const std::wstring& 名);
    void 新建(const std::wstring& 名, std::span<const std::uint8_t> 内容);
    void 追加(const std::wstring& 名, std::uint64_t 预期长度, std::span<const std::uint8_t> 内容);
    // 抛出时若可能已切换，调用方必须停门，按原目录独占重开核实。
    void 发布头(std::span<const std::uint8_t> 内容, bool 首建, bool& 可能已切换);
    void 关闭();

private:
    struct 资源;
    std::unique_ptr<资源> 资源_;
    const std::wstring& 目录() const;
};

} // namespace 海中鱼巣::持久存储
