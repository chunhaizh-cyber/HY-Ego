#pragma once

#include "新_基础数据集.编码.h"

namespace 海中鱼巣::基础数据 {
using 校验值 = std::array<std::uint8_t, 32>;
enum class 文件族 : std::uint8_t { 页 = 1, 溢出, 日志, 清单, 生效 };
struct 帧位 {
    文件族 族{};
    稳定码 段, 组, 帧序;
    std::uint32_t 偏移{}, 长度{};
    校验值 校验{};
    bool operator==(const 帧位&) const = default;
};
struct 介质 final {
    struct 会话;
    std::unique_ptr<会话> 文件;
    介质();
    ~介质();
    void 领取独占(const 打开请求& 请求);
    // 一个读者限定在一次遍历或一轮刷新后的独立核读内，页与溢出各留一个句柄。
    class 页核读 {
        friend struct 介质;
        struct 段读口 { 稳定码 段; std::shared_ptr<void> 句; };
        const 会话* 所属{};
        段读口 首, 续;
    public:
        页核读() = default;
        页核读(const 页核读&) = delete;
        页核读& operator=(const 页核读&) = delete;
    };
    字节串 读完整帧(const 帧位& 位, 页核读* 本批 = nullptr) const;
    字节串 读完整帧(unsigned 槽, unsigned 副本) const;
    帧位 写完整帧(文件族 族, const 稳定码& 组, const 稳定码& 序, 字节段 内容);
    void 写完整帧(unsigned 槽, unsigned 副本, 字节段 内容);
    void 刷新并核实();
    static void 写定位(字节串& 出, const 帧位& 位);
    static 帧位 读定位(字节段& 段);
    static 校验值 摘要(字节段 内容);
private:
    friend class 页树;
    friend class 存储器;
    // 仅独占恢复期，备用根销毁、当前根尚未开始重放时封存本轮私有临时页。
    void 回收页();
    // 只有本会话的存储执行者能登记物理退役或推进安全界。
    void 回收页(const 帧位& 地址, const 稳定码& 替换序);
    bool 回收页(const 稳定码& 安全界);
};
}
