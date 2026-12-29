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

// DATA-L1-01 §4.3。仅受控 DLL，未启用时不保留记录、时钟或参数求值。
#ifdef HY_EGO_DEBUG_LOG_L1_COST
#include <atomic>
#include <chrono>
#include <new>

namespace 海中鱼巣::基础数据::观测 {
using 数 = std::uint64_t;
inline 数 此刻() noexcept {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}
数 线程号() noexcept;
enum 列 : unsigned {
    线程, 操作, 开始, 结束, 尝试, 退让, 根漂移, 号漂移, 换根冲突,
    准备时, 构页时, 预留时, 复核时, 重办排队时, 保护申请时, 保护持有时, 保护次数, 换根时,
    门内文件调用, 页驻留, 在途复用, 解页, 解页时, 换出, 淘汰忙, 新页, 新页项,
    复制旧项, 分裂叶, 分裂枝, 新兄弟, 增层, 写页, 落位页, 脏页预算, 额组峰,
    额字节峰, 等额时, 等额次数, 等额超时, 条件等待时, 入列序, 入列时, 待组, 待字节,
    待净字节, 队龄, 取批时, 批首序, 批末序, 批组, 批字节, 批净字节, 批帧字节,
    最老待写时, 最老确认时, 生效时, 通知前时, 回收后占组, 回收后占字节, 批类, 读次数, 读字节,
    读时, 写次数, 写字节, 写时, 刷次数, 刷时, 传输失败, 短传输,
    列数
};
enum 门 : unsigned { 寿命, 取根, 发布, 号段, 队门, 登记, 页门, 页额, 门数 };
struct 区间 { 数 次, 等, 持, 最长等, 最长持; };
struct 记录 { 数 值[列数]; 区间 锁[门数]; };
struct 账 {
    static constexpr unsigned 上限 = 8192;
    std::unique_ptr<记录[]> 行{new(std::nothrow) 记录[上限]};
    std::atomic<数> 总{};
    ~账() noexcept;
};
struct 采集;
inline thread_local 采集* 现{};
struct 采集 {
    记录 项{};
    账* 归属;
    采集* 前;
    unsigned 在发布门{};
    采集(账* 表, 数 入口) noexcept : 归属(表), 前(现) {
        现 = this;
        项.值[线程] = 线程号();
        项.值[操作] = 入口;
        项.值[开始] = 此刻();
    }
    ~采集() noexcept {
        项.值[结束] = 此刻();
        现 = 前;
        if (!归属) return;
        auto 号 = 归属->总.fetch_add(1, std::memory_order_relaxed);
        if (号 < 账::上限 && 归属->行) 归属->行[号] = 项;
    }
};
inline void 加(列 项, 数 增 = 1) noexcept { if (现) 现->项.值[项] += 增; }
inline void 置(列 项, 数 值) noexcept { if (现) 现->项.值[项] = 值; }
inline void 峰(列 项, 数 值) noexcept {
    if (现 && 值 > 现->项.值[项]) 现->项.值[项] = 值;
}
struct 分段 {
    列 名;
    数 起{此刻()};
    ~分段() noexcept { 加(名, 此刻() - 起); }
};
// 先声明观察对象，再声明原锁。原锁析构后才结束计量。
// 条件等待整体（含谓词和复锁）单列，不把让锁期间算作持有。
struct 门段 {
    门 名;
    数 起{此刻()}, 得{}, 中断{}, 待{};
    void 取得() noexcept {
        得 = 此刻();
        if (现 && 名 == 发布) ++现->在发布门;
    }
    void 暂停() noexcept { 中断 = 此刻(); }
    void 恢复() noexcept {
        auto 时 = 此刻() - 中断;
        待 += 时;
        中断 = 0;
        加(条件等待时, 时);
    }
    void 结束() noexcept {
        if (!得 || !现) return;
        if (中断) 恢复();
        auto 等 = 得 - 起, 持 = 此刻() - 得 - 待;
        auto& 段 = 现->项.锁[名];
        ++段.次;
        段.等 += 等;
        段.持 += 持;
        if (等 > 段.最长等) 段.最长等 = 等;
        if (持 > 段.最长持) 段.最长持 = 持;
        if (名 == 发布) --现->在发布门;
        得 = 0;
    }
    ~门段() noexcept { 结束(); }
};
}
#define HY_L1_OBS(...) __VA_ARGS__
#else
#define HY_L1_OBS(...)
#endif
